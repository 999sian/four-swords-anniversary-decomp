#!/usr/bin/env python3
"""Keep one checkout-wide fcntl lock for the lifetime of each Make process."""
import fcntl
import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOCK = ROOT / "build/.make.lock"
OWNER = ROOT / "build/.make.owner"


def process_info(pid):
    try:
        os.kill(pid, 0)
    except (ProcessLookupError, PermissionError):
        return None
    proc = Path(f"/proc/{pid}/stat")
    comm = Path(f"/proc/{pid}/comm")
    if comm.is_file() and "make" not in comm.read_text(errors="ignore").lower():
        return None
    if proc.is_file():
        fields = proc.read_text().rsplit(")", 1)[1].split()
        if fields[0] == "Z":
            return None
        return fields[19]
    try:
        info = subprocess.check_output(["ps", "-o", "lstart=,stat=", "-p", str(pid)], text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        return str(pid)
    if not info or info.split()[-1].startswith("Z"):
        return None
    return " ".join(info.split()[:-1])


def read_owner():
    try:
        return json.loads(OWNER.read_text())
    except (OSError, ValueError):
        return None


def owner_alive(record):
    if not record:
        return False
    return process_info(int(record["pid"])) == record["identity"]


def hold_lock(pid, identity):
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    fd = os.open(LOCK, os.O_CREAT | os.O_RDWR, 0o666)
    fcntl.flock(fd, fcntl.LOCK_EX)
    if process_info(pid) != identity:
        os.close(fd)
        return 1
    record = {"pid": pid, "identity": identity}
    temporary = OWNER.with_name(f"{OWNER.name}.{pid}.tmp")
    temporary.write_text(json.dumps(record))
    os.replace(temporary, OWNER)
    print("locked", flush=True)
    try:
        while process_info(pid) == identity:
            time.sleep(0.2)
        current = read_owner()
        if current == record:
            OWNER.unlink(missing_ok=True)
    finally:
        fcntl.flock(fd, fcntl.LOCK_UN)
        os.close(fd)
    return 0


def acquire():
    make_pid = os.getppid()
    inherited_pid = os.environ.get("K4S_LOCK_OWNER_PID")
    record = read_owner()
    if record and owner_alive(record) and str(record["pid"]) in (str(make_pid), inherited_pid):
        return int(record["pid"])
    identity = process_info(make_pid)
    if identity is None:
        raise RuntimeError(f"cannot identify make process {make_pid}")
    process = subprocess.Popen(
        [sys.executable, str(Path(__file__).resolve()), "--hold", str(make_pid), identity],
        stdout=subprocess.PIPE,
        text=True,
        start_new_session=True,
    )
    ready = process.stdout.readline()
    process.stdout.close()
    if ready.strip() != "locked":
        status = process.wait()
        raise RuntimeError(f"lock holder exited before acquiring the build lock (status {status})")
    return make_pid


def main():
    if len(sys.argv) == 4 and sys.argv[1] == "--hold":
        return hold_lock(int(sys.argv[2]), sys.argv[3])
    if len(sys.argv) < 3 or sys.argv[1] != "-c":
        print("locked_shell.py must be invoked by GNU make with -c", file=sys.stderr)
        return 2
    try:
        owner_pid = acquire()
    except (OSError, RuntimeError) as exc:
        print(f"make lock: {exc}", file=sys.stderr)
        return 1
    env = os.environ.copy()
    env["K4S_LOCK_OWNER_PID"] = str(owner_pid)
    command = ["/bin/bash", "-c", sys.argv[2], *sys.argv[3:]]
    return subprocess.call(command, env=env)


if __name__ == "__main__":
    raise SystemExit(main())
