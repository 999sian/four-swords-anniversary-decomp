# Game structure (first-hand RE of the ARM9)

Everything here was read out of `extract/arm9/arm9.bin` with the Ghidra MCP and dsd's
`symbols.txt`. **[V]** = verified in the decompilation/bytes; **[I]** = inference.

## Startup

`Entry` (`0x02004800`, dsd size `0x228`) is the standard Nitro `crt0` **[V]**:

1. `IME = 0` (`0x04000208`), `FUN_02004a48` cleans the data cache and rewrites the CP15 control
   register.
2. `FUN_02004a34(value, dst, size)` is a word fill (`for (p=dst; p<dst+size; p++) *p = value`);
   used to zero `0x02FFFF80` (`0x68`), `0x02FFFFF0` (`0x10`), `0x02000620` (`0x39E0`),
   `0x02FE0000` (`0x4000`).
3. Ten words of stub code at `0x02005008` (then seven at `0x02004FC8`, six at `0x0200502C`) are
   copied to `0x01FF8000` (the ITCM mirror) and called — the usual crt0 trick.
4. `FUN_02004acc` programs the CP15 protection-unit regions (`0x04000033`, `0x02FE001B`,
   `0x0100002F`, `0xFFFF001D`, `0x02000031`, `0x02F80025`, `0x08000035`, `0x02FFC01B`).
5. Then the SDK-style init chain (`FUN_0200de04`, `FUN_02004ee0`, `FUN_0200c4d0`,
   `FUN_02004dd4`, …) and the call to `main`.

The identity of these as crt0 is high confidence **[V]**; that they match NitroSDK's `crt0.c`
byte-for-byte is **[I]** and is worth testing against pret/pokediamond's decompiled NitroSDK.

## `main` — `0x02005084`, size `0x3EC` (dsd's own `main` detection) **[V]**

- An init prologue, then an infinite `do { ... } while (true)` frame loop.
- `FUN_020561d0()` returns 1 when running in **DSi mode**; that selects different init calls
  (`FUN_02082ee0(0)` / `FUN_020827a8(2)` versus `FUN_02082ee0(0xB)`) **[V]**, so the game has
  separate NTR and TWL start-up paths.
- `FUN_0208DA4C()` is called a dozen times and its result is indexed at large offsets
  (`+0x1F8`, `+0x1000`, `+0xC9C`): a **global singleton accessor** **[V]**. RttiRecovery
  independently found a static singleton initialised by the same function.
- `_DAT_02171e24` is a small state variable (values 0,1,2,4) driving a wireless/link session
  state machine around `FUN_02090c88` / `FUN_02090ea4` / `FUN_02090ecc` **[I]** (those names sit
  next to the `WM_*` strings).
- Each frame runs, in order, among other calls: `FUN_02028140`, `FUN_020828b8`,
  **`PTR_FUN_02117ef0[DAT_0212c4e4]()`**, `FUN_0209bad8`, **`PTR_FUN_02117e6c[DAT_0212c4d0]()`**,
  `FUN_02028184`, `FUN_0204a110`, `FUN_020462c4`, `FUN_0208d004`, `FUN_02017b84`,
  `FUN_02026788`, `FUN_02082dbc` **[V]**.

## The two dispatch tables **[V]**

Both are arrays of ARM function pointers; every entry is a function start in dsd's
`symbols.txt`.

**Main-mode table** `0x02117EF0`, indexed by `DAT_0212C4E4`, **13 entries**:

```
[0] 0202A78C (0x130)  [1] 02047450 (0x4)   [2] 02047454 (0x24)  [3] 0202A968 (0x38)
[4] 02081BA4 (0xAC)   [5] 0207852C (0x10C) [6] 02055170 (0x24)  [7] 02050B08 (0x2C)
[8] 02028B34 (0x24)   [9] 0204437C (0x24)  [10] 02077810 (0x24) [11] 020C83B8 (0x24)
[12] 020C8998 (0x24)
```

**Sub-mode table** `0x02117E6C`, indexed by `DAT_0212C4D0`, **33 entries** (it ends exactly where
the main-mode table starts). The entries cluster in address by `index mod 11`:

```
mode s      : [s]       s=0..10   0209C6C8 0209C770 0209C88C 020C75A4 020B19D8 0209DA28 ...
mode s+11   : [11+s]              0209C6C4 0209C75C 0209C84C 020C754C 020B1920 0209D9CC ...
mode s+22   : [22+s]              0209C6C0 0209C6F4 0209C79C 020C71F0 020B1378 0209D78C ...
```

For example modes 0, 11 and 22 are the adjacent functions `0209C6C8`, `0209C6C4`, `0209C6C0`.
So each of 11 game screens/states has three related handlers laid out next to each other **[V]**,
almost certainly members of one translation unit per state **[I]**. What the three variants mean
(three phases such as enter/update/leave, or three game types) is **not** determined yet: only
one entry per frame is called, chosen by `DAT_0212C4D0`, so the 33 are *modes*, not a per-frame
triple **[V]**.

Address clusters of the states (from the table): `0x0209C6xx–0x0209C8xx`, `0x0209D7xx–0x0209DAxx`,
`0x020A6Dxx–0x020A6Fxx`, `0x020ADAxx–0x020AE1xx`, `0x020B13xx–0x020B19xx`, `0x020C71xx–0x020C75xx`,
`0x020C8Cxx`. These are the best first candidates for translation-unit boundaries.

## Proposed names (not applied)

`docs/names/structure_symbols.txt` lists them in dsd's `symbols.txt` style.
