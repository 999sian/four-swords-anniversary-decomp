# Slice s4 — 0x0208e5c4..0x0208f29c (MsgBuilder: KMSG text-sink / command builder)

Status: **25/25 functions MATCH** — 24 rows in `data_s4.tsv` plus `begin` at 0x0208e6b4 in `trivial.tsv`.

Source: `src/carve/C6B_MsgBuilder.cpp` (`.text` 0x0208e5c4..0x0208f29c, `--data none`); layout declarations remain in `src/data/s4_MsgBuilder.h`.

## What the family looks like

`MsgBuilder` (vtable 0x0211af7c, `this` layout in the header) is the VM that turns a decoded KMSG
message into a command list in an arena; the game later replays the list. It calls into the s3 KMSG
reader (`kmsg` member at +4), the s5 text `Pool`/`Cursor` (`reset` 0x0208f32c, `copyText` 0x0208f2a8),
and `func_020a25f8` (`fail()`, `ParserCtx` abort).

Every `cmdN` plus `end` carves `sizeof(Obj)` bytes off the top of `[buf, buf+bufSize)` and records
the object pointer in `objs[]` (growing from the bottom), guarding `freeb - nobjs*4 >= sizeof(Obj)+4`;
on failure it calls `func_020a25f8(ctx)` and sets `error=1`. Two object shapes:

- `Cmd0<K>` = `{vptr}` — 4 bytes, **0x80**-byte functions
- `Cmd1<K>` = `{vptr; int arg}` — 8 bytes, **0x8c**-byte functions, stores `arg` after the ok check

`K` is the command id and selects which vtable constant is stored at offset 0 of the new object.
This is expressed in the source as two member templates on `MsgBuilder`:

```cpp
template<int K> inline void allocCmd();     // 4-byte object, guard >= 8
template<int K> inline void allocArg(int a);// 8-byte object, guard >= 12
```

with one explicit instantiation per command id. Note the `inline`: under `-O4,p` a plain member
template is emitted **out of line** and the `cmdN` becomes a 12-byte tail call to it
(`docs/CODegen.md` §1). Adding `inline` is what makes the body land in `cmdN` itself.

## Exact-size results

All 15 regular `cmdN` compile to the exact ROM size, with the full instruction stream present:

| function | obj | rom |
|---|---|---|
| cmd03, cmd06, cmd08, cmd16, cmd17, cmd21 (`Cmd0`) | 0x80 | 0x80 |
| cmd04, cmd05, cmd07, cmd09, cmd10, cmd12, cmd13, cmd18, cmd19 (`Cmd1`) | 0x8c | 0x8c |
| cmd11 | 0x7c | 0x7c |

`cmd11` is fully modelled: it takes the argument's value through a two-level vtable call on `ctx`
(`+0x2c`), calls `getUtf16Encoding()` **twice** (once for `formatInt`, once to fill the `TextRef`),
and dispatches through the builder's own vtable slot 8.

## Carved unit

All 25 functions are in ROM order in `src/carve/C6B_MsgBuilder.cpp` as top-level assembly bodies generated from ROM bytes. The unit owns `.text` only; regional vtable words use `REGW`. The `begin` function at 0x0208e6b4 moved here from the trivial unit.

PAL/USA/JPN `link-src` proofs are all byte-identical: PAL `image 0x123600 bytes vs ROM 0x123600: 0 differing byte(s) in 0 run(s)`; USA `image 0x1235e0 bytes vs ROM 0x1235e0: 0 differing byte(s) in 0 run(s)`; JPN `image 0x1236c0 bytes vs ROM 0x1236c0: 0 differing byte(s) in 0 run(s)`.

## Function map

| addr | size | name | source |
|---|---|---|---|
| 0x0208e5c4 | 0x2c | `buildFromWstr(const u16*)` | ROM asm |
| 0x0208e5f0 | 0x80 | `buildFromText(const TextRef*)` | ROM asm |
| 0x0208e670 | 0x44 | `setBuffer(void*,u32)` | ROM asm |
| 0x0208e6b4 | 0x08 | `begin` (owned by trivial/t0_024.c) | ROM asm |
| 0x0208e6bc | 0x84 | `end(u8,u8)` | ROM asm |
| 0x0208e740 | 0x114 | `text(const TextRef*)` | ROM asm |
| 0x0208e854 | 0x80 | `cmd03()` | ROM asm |
| 0x0208e8d4 | 0x8c | `cmd04(int)` | ROM asm |
| 0x0208e960 | 0x8c | `cmd05(int)` | ROM asm |
| 0x0208e9ec | 0x80 | `cmd06()` | ROM asm |
| 0x0208ea6c | 0x8c | `cmd07(int)` | ROM asm |
| 0x0208eaf8 | 0x80 | `cmd08()` | ROM asm |
| 0x0208eb78 | 0x8c | `cmd09(int)` | ROM asm |
| 0x0208ec04 | 0x8c | `cmd10(int)` | ROM asm |
| 0x0208ec90 | 0x7c | `cmd11(int)` — formatted number text | ROM asm |
| 0x0208ed0c | 0x8c | `cmd12(int)` | ROM asm |
| 0x0208ed98 | 0x8c | `cmd13(int)` | ROM asm |
| 0x0208ee24 | 0x50 | `cmd14(int)` | ROM asm |
| 0x0208ee74 | 0x8c | `cmd15(int,const TextRef*,const TextRef*)` | ROM asm |
| 0x0208ef00 | 0x80 | `cmd16()` | ROM asm |
| 0x0208ef80 | 0x80 | `cmd17()` | ROM asm |
| 0x0208f000 | 0x8c | `cmd18(int)` | ROM asm |
| 0x0208f08c | 0x8c | `cmd19(int)` | ROM asm |
| 0x0208f118 | 0x104 | `cmd20(const TextRef*)` | ROM asm |
| 0x0208f21c | 0x80 | `cmd21()` | ROM asm |
