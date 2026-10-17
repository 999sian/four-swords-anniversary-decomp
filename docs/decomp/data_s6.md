# data_s6 (0x0208ffec .. 0x02090c88) — 32/32 MATCH

The slice is not the data loader itself; it is four unrelated units glued in address order.

Sources: `src/data/s6_TextCodec.{h,cpp}`, `s6_SoundChannel.{h,cpp}`, `s6_WmBeacon.{h,cpp}`, `s6_WmManager.{h,cpp}`.

## Classes
- **Text codecs** (0x0208ffec–0x020904a0). Five vtables in data: UTF-16 `0x0211afe8`, UTF-8 `0x0211affc`, UTF-32 `0x0211b010`, Latin-1 `0x0211b028`, ASCII `0x0211b040`. Layout `{+0 decode(buf,size,int* used), +4 0x0208fb94 (shared, other slice), +8 encode(buf,size,cp), +C usedSize(buf,size)}`. `decode` returns the code point, writes consumed bytes to `*used` (a null `used` is redirected to a stack slot), and returns 0 on failure. `encode` returns bytes written, 0 on failure. The UTF-32 encode/usedSize (0x0208ffbc/0x0208ffdc) are in the neighbouring slice. Modelled as plain member functions (identical bodies to virtuals).
- **SndVoice** (0x020904b0–0x02090700), vtable `0x0211b080` (dsd name `Cls_0211b078`), 32-byte object derived from `Cls_0211ab5c` (vtable `0x0211ab64`, ctor `0x0208beac`, other slice). Fields: `+10 u16 pos88`, `+14 u8 vol8`, `+18 u16 pan88`, `+22 u8 pan8` (base fields written by open), `+24 SndChan* chan`, `+28 u16 volume`, `+30 u8 type`, `+31 u8 muted`. It wraps the SDK sound-channel calls at 0x020bf4e4..0x020bf750 (alloc, setup(format,data,loop + 6 stack words), stop, setVolume, setArg, isActive, release, free). Vtable slots: 0 dtor, 1 deleting dtor, 2 isOpen, 3 setVolume, 4 setArg, 5 stop, 6 setMute. 2 instances are used at 0x0208c554 (loop over stride 0x20).
- **WmBssEntry** (0x02090708–0x020909c4): 208-byte scan-result record. `+0 u32`, `+4 WMBssDesc` (NitroSDK layout, 192 bytes, `gameInfoLength` at +64, `gameInfo.userGameInfoLength` at +78, userGameInfo at +84), `+196 empty`, `+200 owner`, `+204 ttl` (reset to 180 by `set`, decremented by `tick`). Four Swords' user game info starts with `"KNF\0"` (0x464e4b), followed by u16 a, u16 b, then the payload.
- **WmManager** (0x02090a1c, ctor 0x02092334 and dtor 0x020923b4 are other slices): singleton via `getWmManager()` (function-local static, instance 0x021770e0). `init(WmHeap*, arg)` allocates 0xf00 (bufA) and 0x400 (bufB) bytes via heap vtable slot 0 (`alloc(size, align=32)`), frees via slot 1, loads through `0x0201e94c` (returns 0 on success), zeroes sub-areas, resets 16 beacons at +0xd04 and 15 40-byte slots at +0x1a04 (reset = 0x0209a854).

## Source-shape notes
- `Utf16Codec::decode`: `unsigned short hi/lo` locals and a nested `if ((hi&0xfc00)==0xd800) {...} *used=2; return hi;` — an early-return chain used a different register for the zero.
- `SndVoice::open`: the volume argument is `int` (word passed through, masked later with a `u16` local); `pos88 = vol8 << 8` reading the byte field back avoids the CSE that changes register allocation.
- `WmBssEntry::isValid`: two inline helpers (`a()` = length/magic sane returning via `return true; return false;`, `b()` = a() and length check) and `if (empty || !b()) return false;` (early-return variants predicated the returns).
- `getWmManager`: native code checks guard word 1 through `g_wmLocalGuards`, constructs the manager, registers its destructor through `g_wmLocalDtor`, and sets the guard bit. Both aliases resolve to the existing BSS owner; no placeholder function or duplicate BSS is emitted.
- `WmBssEntry::set` uses plain struct assignment `bss = *src` (SDK layout produces the ldrb/strb/ldm copy).
- Encoders: signed `int cp` for UTF-16/UTF-8, `unsigned cp` for Latin-1/ASCII (comparison signedness in ROM).

## Remaining
None. Proposed further names: `WmBssEntry::getNumA/B` are probably player-count / capacity fields of the lobby beacon; `WmManager` ≈ wireless lobby/session manager.
