#!/usr/bin/env python3
"""Real header-bearing sound TU must detect a wrong resolved literal base."""
from pathlib import Path

import pool_check as pc


def main():
    source = Path(__file__).resolve().parent.parent / "src/regions/w4_sound_players.cpp"
    addresses = ["0x020c1a7c"]
    assert pc.selfcheck(source, addresses, {})
    _, mismatches, unresolved = pc.check(source, addresses, {"g_sndStreamPlayers_02184920": 0x02184924})
    assert mismatches == 1 and unresolved == 0
    assert not pc.selfcheck(source, addresses, {"g_sndStreamPlayers_02184920": 0x02184924})
    print("PASS: real-header pool perturbation and corrupt-baseline rejection")


if __name__ == "__main__":
    main()
