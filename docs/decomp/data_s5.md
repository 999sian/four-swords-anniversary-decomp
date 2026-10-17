# Slice s5: 0x0208f29c..0x0208ffec (131 functions)

Sources: `src/carve/C6B_Pool.cpp` (3 functions), `src/carve/C6B_Values.cpp` (108 Value functions), `src/data/s5_Text.{h,cpp}` (19 Cursor/encoding functions), and `src/carve/C6B_Utf32Decode.cpp` (the 0x0208ffec decode entry). TSV: `docs/decomp/data_s5.tsv`.
Result: 131 MATCH, 0 NEAR, 0 TODO; all 131 unique addresses verified by `tools/verify_matches.py`.

## Recovered classes
**Value nodes** (17 kinds, vtables 0x0211ad34..0x0211af54 step 0x20, each `[0,0,slot0..slot5]`): `struct Value { virtual vf00() /*nop*/; virtual Value* vf01() /*FreeIfNonNull(this); return this*/; virtual int vf02(); vf03(); int vf04(Cursor*); int vf05(Visitor*, int) }`.
Each concrete class carries `int val` at +4 and `vf05` (accept) calls exactly one `Visitor` slot with `val` (or none / `&val`) and returns 1. `vf02..04` are "is-kind" style queries returning constants (only ae74/ae54 vf02 = 1, ae14/ad54 vf03 = 1). Visitor slot per class is in the tsv notes; `Visitor` has 18 virtual slots (v0..v17, offsets 0..0x44), v0 takes a `Cursor*`.
Class `Cls_0211ad74` (string node): `Cursor cur` at +4, `int count` at +0x10; vf05(visitor, n) copies the cursor, skips n chars, calls `visitor->v0(&cursor)`; fails if n<0 or n>=count.
Classes are named by vtable address (`Cls_0211xxxx`, matching dsd_names); the visitor/value semantics (a tagged-argument/"variant" list for a message formatter) are proposals only.

**Cursor** `{Encoding* enc; const char* ptr; int len}`: default ctor (zero), UTF-16 ctor (enc = 0x021770b4, len = wcslen*2 via 0x0200a3ac), `set`, `peek/next(int* consumed)`, `count()`, `encodeTo(dst,n,Encoding*)` (measure when dst==null), free `encodeFullwidth` (chars passed through `toFullwidth`, ASCII→u16 table at 0x020dd9d4).
**Encoding** (vtable 0x0211b010 = `{decode, countChars(0x0208fb94, shared), encode, bytesToChars}`): `Utf32Encoding` implemented in this slice. Instances are bss singletons 0x021770ac (byte encoding x9 in `getEncoding` table 0x0211b050), 0x021770b4 (UTF-16), 0x021770b8 (UTF-32).
**Pool** (class of vtable 0x0211af74, other methods belong to another slice): arena `{base@20, cap@24, used@28, Value** objs@32, count@36, flag@56}`; `alloc` bump-allocates from the top, `clear` calls each registered Value's vf00, memsets and resets.
**Number formatting**: `formatInt(dst, n, enc, lang, value)` builds digits as 32-bit chars in a local `int buf[32]` (right to left), inserts `thousandsSeparator(lang,value)` every `digitGroupSize()`(=3) digits, then encodes via UTF-32 cursor (`lang==0` = Japanese → fullwidth path). `isPlural(lang,n)`, `thousandsSeparator(lang,n)` are per-language (index 0..9) switches.

## Idioms
- Virtuals must be defined out-of-line (inline virtuals are not emitted without a key function); one class per vtable.
- `isPlural`: `if (n==1||n==-1) return 0; return 1;` / `if (n>=-1 && n<=1) return 0; return 1;` (ternaries or `||` returns give a different layout).
- `Utf32Encoding::encode` compares room as unsigned; `Pool::alloc` unsigned compare on available bytes.
- `value *= -1` (not `-value`) yields the ROM's `mvn/mul` sequence in `formatInt`.
- `int cnt` in `countChars` must be declared after the null check.

## Match status

The TSV has 131 MATCH rows and no NEAR/TODO; `tools/verify_matches.py` verified all 131 unique addresses.

## Proposed names
0x0208f2a8 `copyText` (`Pool::alloc` semantics), 0x0208f32c `reset` (`Pool::clear` semantics), 0x0208f29c `Pool::setFlag`; 0x0208fa54 `Cursor::next`; 0x0208fc6c/78 `getUtf16Encoding/getUtf32Encoding`; 0x0208fc14 `getEncoding`; 0x0208fd50 `formatInt`; 0x0208fea4 `isPlural`; 0x0208ff18 `thousandsSeparator`; 0x0208ffb4 `digitGroupSize`; 0x0208fc84 `toFullwidth`; `FreeIfNonNull` = 0x0200c748 (cross-slice, declared `extern "C"` in `s5_Values.h`).
