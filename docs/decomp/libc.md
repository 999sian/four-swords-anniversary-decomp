# libc slice — `src/libc/**` (MSL C runtime + CodeWarrior support routines)

Status: **72 functions byte-verified** (`tools/verify_matches.py docs/decomp/libc.tsv` →
`VERIFIED 72/72`, every claim backed by its own `src/libc/*.c`, no address claimed twice).
All are listed in `docs/decomp/libc.tsv`.  Sweep tool: `tools/libc_sweep.py`
(compiles each `src/libc/*.c` once and matches every object function against every ROM
function in an address window — `python3 tools/libc_sweep.py --lo 0x02005470 --hi 0x0200b110`).

Two units are **new since the previous round** and are not yet in `dsd/arm9/delinks.txt`
(that file is the integrator's): see "New units" below for the exact runs.

The translation units below are the ones TuSplit2 carved in `dsd/arm9/delinks.txt`; the
per-unit ranges match the ones in this document exactly (that file is authoritative, this
table documents *why*).

## Verified counts by area

| area | n | functions |
|---|---|---|
| CRT / exit / atexit / assert | 10 | `func_02005470`(Thumb), `func_02005484`(Thumb), `abort`, `exit`, `__exit`, `free`, `__dl__FPv`, `__flush_all`, `abs`, `__msl_assertion_failed` |
| string (`string.h`) | 3 | `strlen`, `strncpy`, `strchr` |
| wide string | 3 | `wcslen`, `wcscpy`, `wcschr` |
| memory | 6 | `memcpy`, `memset`, `memchr`, `__memrchr`, `memcmp`, `__fill_mem` |
| stdio core | 8 | `__convert_from_newlines`, `__prep_buffer`, `__flush_buffer`, `__fwrite`, `fflush`, `fwide`, `wmemcpy`, `wmemchr` |
| printf family | 13 | `long_num2str`, `longlong_num2str`, `__round_decimal`, `__file_put`, `__string_put`, `sprintf`, `vsnprintf`, `long2str`, `longlong2str`, `round_decimal`, `__wide_put`, `swprintf`, `vswprintf` |
| num2dec / math | 8 | `__must_round`, `__dorounddecup`, `__rounddec`, `__ull2dec`, `__str2dec`, `copysign`, `fabs`, `frexp` |
| multibyte ↔ wide (locale) | 6 | `mbtowc`, `__mbtowc_noconv`, `__wctomb_noconv`, `wctomb`, `mbstowcs`, `wcstombs` |
| float classify | 3 | `__msl_generic_count_bits64`, `__signbitd`, `__fpclassifyd` |
| signal | 3 | `__msl_runtime_constraint_violation_s`, `ignore_handler_s`, `raise` |
| semihosting stubs (`f_crtstub.c`, another agent) | 5 | 0x0200b118, 0x0200b11c, 0x0200b120, 0x0200b128, 0x0200b1c0 |
| C++ runtime (`f_cxxrt.c`, another agent) | 4 | 0x0200c4a8, 0x0200c4d0, 0x0200c544, 0x0200c55c |

## Translation units (as carved, function-aligned and contiguous)

| source | `.text` | `.data` | functions |
|---|---|---|---|
| `src/libc/a_crt.c` | 0x02005470–0x020056e8 | 0x020df5dc–0x020df6f8 | 10 — the carve folds the old `assert.c` in: the first two functions are **Thumb** (`func_02005470`, `func_02005484`), and `__msl_assertion_failed` (0x020056ac) sits between `abs` and the end. |
| `src/libc/a_newline.c` | 0x020056e8–0x020056ec | — | `__convert_from_newlines` (empty, 4 bytes).  Its own unit so mwcc cannot inline it into `__fwrite`; the original is probably the head of `stdio.c` with `#pragma dont_inline on`. |
| `src/libc/a_stdio.c` | 0x020056ec–0x02005b1c | — | `__prep_buffer`, `__flush_buffer`, `__fwrite`, `fflush` |
| `src/libc/a_float.c` | 0x02005b1c–0x02005c3c | — | `__msl_generic_count_bits64`, `__signbitd`, `__fpclassifyd` |
| `src/libc/a_wcs.c` | 0x02005c3c–0x02005dc0 | 0x020df6f8–0x020df914 | `mbtowc`, `wctomb`, `__mbtowc_noconv`, `__wctomb_noconv`, `mbstowcs`, `wcstombs` |
| `src/libc/a_mem.c` | 0x02005dc0–0x02005f38 | — | `memcpy`, `memset`, `memchr`, `__memrchr`, `memcmp`, `__fill_mem` |
| `src/libc/b_printf.c` | 0x02005f38–0x02007ee8 | 0x020df914–0x020df94c | narrow printf engine (4 of 7 matched — see below) |
| `src/libc/printf_pub.c` | 0x02007ee8–0x02008110 | — | `__file_put`, `__string_put`, `vsnprintf`, `sprintf`, `printf`(unmatched) |
| `src/libc/raise.c` | 0x02008110–0x02008264 | — | `__msl_runtime_constraint_violation_s`, `ignore_handler_s`, `raise` |
| `src/libc/libc_string.c` | 0x02008264–0x020083d0 | — | `strlen`, `strncpy`, `strchr`, `strcpy`(unmatched) |
| `src/libc/wchar_io.c` | 0x020083d0–0x02008478 | — | `fwide`, `wmemcpy`, `wmemchr` |
| `src/libc/d_wprintf.c` | 0x02008478–0x0200a3ac | 0x020df94c–0x020df9cc | wide printf engine + the three wide front-ends |
| `src/libc/wstring.c` | 0x0200a3ac–0x0200a41c | — | `wcslen`, `wcscpy`, `wcschr` |
| `src/libc/e_num2dec.c` | 0x0200a41c–0x0200aeac | 0x020df9cc–0x020dfaa0 | 12 — the num2dec engine **and** the double bit helpers `copysign`/`fabs`/`frexp` (0x0200ada4–0x0200aeac) |

### New units (this round; not yet in `delinks.txt`)

| source | `.text` runs | functions | notes |
|---|---|---|---|
| `src/libc/f_crtstub.c` | 0x0200b118–0x0200b12c, plus 0x0200b1c0–0x0200b1c8 | 5 | the stubbed semihosting / console entry points.  0x0200b10c (`_ExitProcess`, 0x0C) is **not** in this unit: it is a `ldr ip,=0x0200b128; bx ip` veneer to a function in the same run, and mwcc inlines the empty target instead of emitting the veneer.  It has to sit in the unit *before* 0x0200b118. |
| `src/libc/f_cxxrt.c` | 0x0200c4a8–0x0200c574 | 6 | `__end_catch`, `__call_static_initializers`, `__destroy_global_chain`, `dthandler`, `duhandler`, `terminate`.  `duhandler` (0x0200c550) is a transcribed `ldr r12,=terminate; bx r12` veneer: mwcc would branch to or inline a callee defined in the same unit.  `make link-src` byte-identical. |

`src/libc/sdk_protos.h` is headers only (409 unprototyped `extern "C" int name();`
declarations for the SDK/CARD entry points, with the identified SDK name in a comment).
It has no `.text` and no link effect; see the file header for why the declarations are
deliberately unprototyped.

There is no `src/libc/assert.c` and no `src/libc/a_math.c` unit: the carve folded them into
`a_crt.c` and `e_num2dec.c` respectively, and those two sources were merged to match.

### Not yet reconstructed (blocks `make link-src` for these units)

* `.data` for `a_crt.c` is reconstructed (`__files[3]` + the assert format literal); the
  exit state at 0x02127280 sits in the uncarved runtime area, so `a_crt.c` declares it as
  one extern object `__exit_state` (and transcribes `__exit`, whose C only matches while that
  state is defined in the unit).  `make link-src` byte-identical.
* `.data` for `a_wcs.c` (0x020df6f8–0x020df914): the C locale object reached through
  0x020df74c (mb/wc conversion vectors + the Metrowerks C-locale time table).
* `.data` for `b_printf.c` (0x020df914–0x020df94c).  `d_wprintf.c` and `e_num2dec.c` own
  theirs (`__wprintf_strings`, `__two_exp_digits`: one object each, because mwcc orders
  separate .data variables by size) and are `make link-src` byte-identical.

### Ordering caveat for relink

In `src/libc/a_wcs.c` `wctomb` is defined *before* the two `*_noconv` bodies, so that file
does **not** reproduce the ROM's intra-TU function order.  The reason is tooling:
`tools/verify_matches.py` resolves an object symbol with a *substring* test (`sym in s[0]`),
so `wctomb` would resolve to `__wctomb_noconv`.  Re-order it (and re-check with `objdiff`)
before swapping it into a link.

## Not matched, with the reason

| addr | size | what | reason |
|---|---|---|---|
| 0x02005f38 | 0x50c | `parse_format` (narrow) | `b_printf.c`'s reconstruction is not the ROM body (first diff at +0x9); needs a rewrite from the disassembly.  Sets up a `print_format` on the stack and scans for `'%'`. |
| 0x02006968 | 0x4ac | `double2hex` (narrow) | `b_printf.c`'s version agrees only for the first 13 of 1192 bytes — wrong body. |
| 0x02006f28 | 0x710 | `float2str` (narrow) | `b_printf.c`'s version agrees only for the first 16 of 1812 bytes — wrong body. |
| 0x02007638 | 0x8b0 | `__pformatter` (narrow engine) | not written.  Signature recovered from all three call sites: `__pformatter(put_fn, ref, fmt, va_list)` where `put_fn(ref, buf, n)`; `printf` passes `__file_put`/`stdout`, `vsnprintf` passes `__string_put`/`&state.buf`. |
| 0x02007f58 | 0x128 | `printf` | 20-byte near miss: instruction-for-instruction identical apart from the varargs frame.  The ROM pushes an extra `r3` and does `sub sp,#4` + `mov r1,#0; str r1,[sp]` (one 4-byte zeroed local), mine has neither.  Same shape as `vsnprintf`, which *was* fixed by giving the output state a leading zeroed `mode` word — `printf` has no such state, so a 4-byte local that mwcc will not delete is still needed.  **TU context is ruled out as the cause**: compiling `b_printf.c` + `printf_pub.c` as one translation unit (all 10 narrow-engine functions, the ROM has 12 in this run) still produces `push {r4,r5,r6,lr}` and no `str r1,[sp]`.  `b_printf.c` and `printf_pub.c` are therefore safe to keep as separate carved units. |
| 0x02008280 | 0xc8 | `strcpy` | **one word from exact — 199 of 200 bytes, first diff at +0x8C.**  The whole structure now reproduces at the ROM's exact size: the `(dst&3)==(src&3)` test, the byte-align loop, the `0xfefefeff`/`0x80808080` zero-detect, the word loop and the byte tail.  Reaching the ROM's word-loop shape needed a non-obvious source — `d = (unsigned char*)((unsigned int*)d - 1);` (that `unsigned int*` cast is what stops mwcc folding `d -= 4` into the store) then `do { d += 4; *(unsigned int*)d = w; s += 4; w = *(const unsigned int*)s; } while (!HASZERO(w)); d += 4;`.  That is what produces `sub r2,r2,#4` / `str r5,[r2,#4]!` / `add r2,r2,#4` with `r2` loop-invariant; every other spelling tried gives either the folded `str r5,[r2]` (no bias, 192 bytes) or the post-indexed `str r5,[r2],#4`.  The remaining word is the `and` of the loop's zero test: the ROM writes it into the register holding `~w` (`and lr,r4,lr`), mine into the register holding `w+0xfefefeff` (`and r4,r4,lr`).  Ten spellings (both associations of the three-way `&`, the `~w & (w+C) & M` form, a named temporary, `w ^ 0xffffffffu`, `for(;;)` vs `do/while`, a `(u16)` load) all land on the same pair, and the *first* zero test in the same function does match — so this is a one-register allocation tie, not a missing call or a cast.  The reconstruction is kept in `src/libc/libc_string.c` and is the reason that file's row count is 3, not 4. |
| 0x0200a4d4 | 0x4 | — | **not a function** — bogus dsd split, see below. |
| 0x0200aeac | 0x260 | unidentified | calls `__fpclassifyd` (0x02005bcc), 0x0200d5e0 and 0x0200d1e0; a `ldexp`/`modf`-class double helper.  It is the first function *after* the last carved libc unit, so it currently falls into the gap. |
| 0x0200b10c | 0x0C | `_ExitProcess` | **not written, and it cannot live beside its target.**  The body is `ldr ip,=0x0200b128; bx ip` — a tail-call veneer to `sys_exit` (0x0200b128, an empty `bx lr`).  mwcc only emits that veneer when the callee is *external*; with `func_0200b128` defined in the same translation unit it inlines the empty body and the function collapses to 4 bytes.  The carve must put 0x0200b10c in the unit **before** `f_crtstub.c`. |

### dsd boundary bug

**0x0200a4d4 (`func_0200a4d4`, 4 bytes) is not a function.**  It is the trailing `bx lr` of
`__dorounddecup` (0x0200a488): that function's true size is **0x50**, so it ends at
0x0200a4d8 where `__rounddec` starts.  The tsv row for 0x0200a488 carries
`(true start 0x0200a488, size 0x50)` in its *name* column — `verify_matches.resolve()`
only looks at the name column (see tooling notes) and honours that override.

### Byte-equal duplicates outside this slice (do not carve them here)

`verify_matches.py` matches by bytes, so several libc-shaped functions also reproduce
addresses that belong to other translation units.  Those rows were deliberately **left out**
of `libc.tsv`:

* `memset` (0x14) also equals 0x0200c8c8, 0x0200c8f8, 0x0200c90c.
* `__dl__FPv` (0x14) also equals 0x0200c748 (`operator delete`).
* an empty `bx lr` body also equals 0x020056e8, 0x02008138, 0x0200a4d4, 0x0200c8c4,
  0x0200de04.  (0x0200b118, 0x0200b11c and 0x0200b128 used to be in this list; they are
  now claimed by `f_crtstub.c`, one address each.)
* a `mov r0,#0; bx lr` body also equals 0x0200b120 and 0x0200b1c0 — both now claimed by
  `f_crtstub.c`.

### Files this slice added outside the original carve

`src/libc/f_crtstub.c`, `src/libc/f_cxxrt.c` and `src/libc/sdk_protos.h` are new.  The two
`.c` files are **not yet in `dsd/arm9/delinks.txt`** (the integrator owns that file) and the
integrator has been told the exact runs; their 9 MATCH rows are in `libc.tsv` and verify.
`f_cxxrt.c` also *defines* 0x0200c574 (`__register_global_object`), which is one word from
exact and is therefore **not** claimed in the tsv.

**Naming:** per the project convention, new *game* sources belong under `src/regions/` with a
cluster prefix.  These three are inside `src/libc/` because they are library code, which is
this slice's own directory, and `f_` is the unit-name prefix the carve uses.

**Collision, resolved:** `src/libc/string.c` was at one point overwritten with a copy of
`f_cxxrt.c` (a concurrent write through a shared scratch path).  It has been restored from
git and re-verified: `strlen`, `strncpy` and `strchr` all match again.  The file was also
renamed by TuSplit2 to `src/libc/libc_string.c`; if that rename stands, this slice's three
string rows and the `strcpy` reconstruction move with it.

### Cross-check against the dsd inventory defect list

`docs/decomp/dsd_inventory_defects.tsv` lists the 161 dsd entries that are not self-contained
(`branch_out` / `no_prolog` / `unsaved_cs`) and therefore cannot be matched by any C.  **None of
this slice's 18 unmatched addresses is on that list**, so every one of them is genuinely
matchable in principle — no category errors.  The 11 defects inside 0x02005000-0x02010000
(0x0200b334, 0x0200cab0, 0x0200cafc, 0x0200ce2c, and the Thumb cluster 0x0200de08-0x0200dec0)
are all outside the carved libc units.

The list does **not** catch the one boundary bug this slice found: 0x0200a4d4 is a bare `bx lr`,
so the CFG walk sees a clean self-contained entry, while it is really the tail of
`__dorounddecup` at 0x0200a488 (true size 0x50).  A defect classifier that only looks for
branches out cannot see a split that lands on a one-instruction function.

### Soft-float / kernel helpers used implicitly

mwcc inserts calls to the soft-float block (0x0200cafc–0x0200de04, not this slice) with no
declaration in the source: `0x0200d1e0` (`__muldf3`, from `x *= 2^54` in `frexp`) and
`0x0200d900`/`0x0200d90c` (64-bit modulo/quotient, from `val % 10` and `val /= 10` in
`__ull2dec`).  They are listed with their addresses in `src/libc/msl_runtime.h`.

### Out of scope for this slice

`0x0200aeac`–`0x0200b10c` (unidentified double helper + `_ExitProcess`), `0x0200b12c`–
`0x0200c4a8` and `0x0200c594`–`0x0200c9xx` (C++ runtime: allocation, `operator new`/
`delete`, `__cxa_*`-style helpers — `f_crtstub.c` and `f_cxxrt.c` now take the two small
runs inside that span), `0x0200cafc`–`0x0200de04` (soft-float kernels: `__muldf3` at
0x0200d1e0, 0x0200d5e0, `__divdf3`, …), `0x0200de08`–`0x0200dec0` (**Thumb** cluster) and
`0x0200dedc`–`0x0200ef6c` (unidentified, probably SDK) are inside the address window but are
not MSL C library code.

## Shared headers

`src/libc/msl_stdio.h` — `FILE` (0x4c bytes, bit-fields LSB-first), `__files[3]` at
0x020df5dc, `__mem_state {buf,cap,len}` (the printf engines' `ref` layout).
`src/libc/msl_runtime.h` — `OSMutex`/`OS_*` externs, `__cs[]` (0x021273d8), `__cs_owner[]`
(0x02127390) and `__cs_count[]` (0x021273b4), `OSi_ThreadInfo` (0x02129938).
`src/libc/a_locale.h`, `b_printf.h`, `d_wprintf.h`, `e_decimal.h` — per-area private types.
All of them are self-contained (they include each other only via `msl_stdio.h`).

### The `__cs_*` recursive lock

`exit` (`__cs[0]`), `printf` (`__cs[3]`) and `raise` (`__cs[7]`) each run the same
owner/count lock inline.  The ROM's stores prove the model: `str rX,[rY]` in `__exit`,
`str rX,[rY,#0xc]` in `printf`, `str rX,[rY,#0x1c]` in `raise` — i.e. two parallel
9-entry `int` arrays indexed by the mutex index, 0x24 bytes apart.  `__exit` and `raise`
each have their own inlined copy in their own TU, so the two arrays are `extern` in
`msl_runtime.h` and used by all three.

## Tooling notes

* `tools/verify_matches.py` **ignores the `notes` column**: `main()` builds the row dict
  without it, so `resolve()`'s documented `true start 0x…, size 0x…` note mechanism only
  works through the **name** column (that is why the 0x0200a488 row spells the override in
  its name, like `docs/decomp/data_s1.tsv` does).  Fixing `main()` to pass
  `'notes': f[6]` would make the mechanism work as documented.
* The same tool resolves object symbols with `sym in s[0]` (substring), so a short name that
  is a substring of a longer one in the same object (`wctomb` ⊂ `__wctomb_noconv`,
  `swprintf` ⊂ `vswprintf`) resolves to the wrong body — hence the definition-order workaround
  noted above.
* Disassembly dump used throughout:
  `arm-none-eabi-objdump -D -b binary -marmv5te --adjust-vma=0x2004000 --start-address=0x2005488 --stop-address=0x200f000 extract/arm9/arm9.bin`
  (Thumb ranges need `-Mforce-thumb`).
* Recipes learned here:
  * Thumb `bl` to a far target is masked by `codegen_matrix.masked()` through its `else`
    branch (the object's reloc type is not `R_ARM_THM_PC22`), so Thumb rows *do* verify.
  * `#pragma dont_inline on/off` is needed for tiny empty bodies that the ROM calls with
    `bl` (e.g. `free`, `__dl__FPv`).
  * A `wchar_t*`/`char*` tail-call wrapper is written as `return memcpy(dst, src, n * 2);`
    (no local) to get the ROM's `bx ip` tail call.
  * `va_start` must be `(char*)(((unsigned int)&(last) & ~3u) + sizeof(last))` — the `& ~3`
    is what produces the ROM's `bic rX, rX, #3` in `printf`/`sprintf`/`swprintf`.
  * `strncpy`/`strchr`/`memcmp`-style byte loops need `unsigned char`, not `char`: the ROM
    uses `ldrb`, and `-char signed` would emit `ldrsb`.
  * **The scratch register mwcc picks for an indirect call reveals the callee's arity.**
    0x02008110 is byte-exact only when the hook is declared with **three** forwarded
    arguments: with 0 args mwcc uses `r0` (`blx r0`), 1 -> `r1`, 2 -> `r2`, 3 -> `r3` — and the
    ROM has `blx r3`.  So when the prologue already matches and only the register holding the
    call target differs, count the ROM's outgoing arguments before touching anything else.
  * Signed vs unsigned locals decide the comparison encoding: `frexp` only matches with
    `int hi` (`bge`, `add rX,rY,asr #20`) rather than `unsigned int` (`bcs`, `lsr #20`).
  * The printf front-ends' `ref` block has a **leading zeroed `mode` word**
    (`struct { size_t mode; buf; cap; len; }`, passing `&st.buf`); without it `vsnprintf`
    and `vswprintf` do not match.  `s[n-1] = 0` must be written `*(s + n - 1) = 0` to get
    the ROM's `add rX,rY,rZ; strb/strh rW,[rX,#-1/-2]`.
