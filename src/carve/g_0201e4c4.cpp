#include "../arm9i/arm9_runtime_abi.h"
// Carved unit 0x0201e4c4-0x02020fbc: every function of the range in ROM order.
// Bodies were moved here from their slice sources (each keeps its ledger history);
// trivial lifts are link-ready asm transcriptions of the ROM.
#include "region.h"
#define EXTERN_C_DECL extern "C"
#include "r1.h"
struct WMNativePortCallback {
    u16 command, error, state, port;
    u32 receiveBuffer, receiveSize;
    u16 reason, aid;
    u8 mac[6];
    u16 myAid;
    void* argument;
    u16 connectedAid, ssidSize;
    u8 tail[32];
};
typedef char WMNativePortCallback_size_check[(sizeof(WMNativePortCallback)==68)?1:-1];
struct WMNativeConnectCommand {
    u16 command, reserved02;
    void* descriptor;
    u8 info[24];
    u32 powerSave;
    u16 reserved24, authentication;
};
typedef char WMNativeConnectCommand_size_check[(sizeof(WMNativeConnectCommand) == 40) ? 1 : -1];

// ===== callees of the asm transcriptions =====
extern "C" s32 Vram_TryLock(...);
extern "C" s32 _Z11R1c_CallPtrPv(...);
extern "C" void _Z12R1b_SetBlendjj(...);
extern "C" s32 _Z16R1b_WriteDispCntjjjjj(...);
extern "C" void _Z16R1h_DCFlushRangeii(...);
extern "C" u32 func_02015528(...);
extern "C" void func_02015d0c(const void*, void*, u32);
extern "C" void func_02017ffc(...);
extern "C" void func_02019dd4(...);
extern "C" void func_0201d6dc(...);
extern "C" s32 func_0201e94c(void*, u32);
extern "C" s32 func_0201ebd8(void);
extern "C" void func_0201ec48(unsigned int id, void* callback);
extern "C" s32 func_0201ed6c(const void*, u32);
extern "C" void* func_0201eddc(void);
extern "C" int func_0201edec(void);
extern "C" s32 func_0201ee08(void);
extern "C" u32 func_0201f2e8(void);
extern "C" u16 func_0201f318(void);
extern "C" void func_0201f37c(void);
extern "C" void func_0201f390(void);
extern "C" s32 func_0201f39c(void);
extern "C" u32 func_0201f49c(void);
extern "C" u32 func_0201f5d8(void);
extern "C" s32 WM_Enable(void* callback);
extern "C" s32 WM_Disable(void* callback);
extern "C" s32 WM_PowerOn(void* callback);
extern "C" s32 WM_PowerOff(void* callback);
extern "C" s32 WM_Reset(void* callback);
extern "C" s32 func_0201faac(const void* parameter);
extern "C" s32 func_0201fafc(void* callback, u32 powerSave);
extern "C" s32 WM_StartParent(void* callback);
extern "C" s32 WM_EndParent(void* callback);
extern "C" s32 WM_EndScan(void* callback);
extern "C" s32 WM_EndMP(void* callback);
extern "C" void* func_02020df8(char*, u32, char*, u32);
extern "C" s32 WM_SetEntry(void* callback, s32 enable);

// ===== declarations from src/regions/w5_f2.cpp =====
#define func_0201ebd8 W5_F2_func_0201ebd8
#define func_0201ec48 W5_F2_func_0201ec48
#define func_0201ed6c W5_F2_func_0201ed6c
#define func_0201eddc W5_F2_func_0201eddc
#define func_0201edec W5_F2_func_0201edec
#define func_0201f2e8 W5_F2_func_0201f2e8
#define func_0201f318 W5_F2_func_0201f318
#define func_0201f37c W5_F2_func_0201f37c
#define func_0201f39c W5_F2_func_0201f39c
#define func_02020df8 W5_F2_func_02020df8
extern "C" {

extern "C" int func_02020fbc(...);

extern "C" int func_02018bec(...);

extern "C" int func_02018bd0(...);

extern "C" void func_0201a064(...);

extern "C" int func_0201a1b8(...);

extern "C" void func_02015588(...);

extern "C" void func_02017fd4(...);

extern "C" void func_0204fd40(...);

extern "C" void func_02019dd4(...);
extern "C" void GetGlobalContext(...);

extern "C" void func_0201f37c(...);

extern "C" void func_0201ebd8(...);
extern "C" s32 func_0201f39c(...);
extern "C" void* func_02020df8(char*, u32, char*, u32);
extern "C" void func_02076a20(...);

struct SjisUnicodeRange { u32 begin; int count; };     // STD unicode->sjis range table
extern "C" const SjisUnicodeRange data_020cd658[];    // 0x020CD658, 5 ranges
extern "C" s32 func_02018090(void*, void*, s32);
extern "C" s32 func_0201a1dc(u32, void*, u32);
extern "C" int func_0201edec(void);
extern "C" void func_0201f2c4(...);
extern "C" u16 func_0201f318(void);
extern "C" void* func_0201eddc(void);
extern "C" void func_02015d0c(const void*, void*, u32);
extern "C" void MI_CpuFill8(...);
extern "C" void MIi_CpuClear16(...);

extern "C" const u16* data_020dfbf0;                  // -> sjis->unicode table
extern "C" const u8* data_020dfbec[];                  // -> unicode->sjis byte pairs
extern "C" void func_0201a16c(...);
extern "C" void func_02018130(...);
extern "C" void func_02017ffc(...);
extern "C" void func_0201849c(...);
extern "C" u32 func_0201f2e8(void);
extern "C" void func_02019848(...);
extern "C" s32 func_0201ed6c(...);
extern "C" void func_0201ec48(unsigned int id, void* callback);
extern "C" void func_02015ac8(...);
extern "C" s32 func_02020128(...);
extern "C" void func_0204c178(...);
// w5_f2: fresh NitroSDK WM-library functions 0x0201e4c4-0x0202203c (PAL canonical),
// transcribed from the ROM as top-level mwcc asm functions.
#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;
typedef volatile u16 vu16;

s32 func_0201e4c4(u16* dst, int* dst_len, const char* src, int* src_len, s32 (*callback)(u16*, int*, const char*, int*));
s32 func_0201e6f8(char* dst, int* dst_len, const u16* src, int* src_len, s32 (*callback)(char*, int*, const u16*, int*));
s32 func_0201e974(void* buf, u32 dmaNo, u32 size);
void* func_0201ec60(void);
s32 func_0201ecc0(u32 command, u16 count, ...);
s32 func_0201ee4c(u32 count, ...);
void func_0201eedc(u32 tag, u32 data, int err);
s32 func_0201f3c4(u32 port, void (*callback)(WMNativePortCallback*), void* argument);
u32 func_0201f50c(void);
u32 func_0201f69c(void);
u32 func_0201f730(void);
s32 WM_StartScanEx(void* callback, const void* p);
s32 WM_StartConnectEx(void* callback, void* descriptor, const void* info, u32 powerSave, u16 authentication);
s32 WM_Disconnect(void* callback, u32 aid);
int WM_StepDataSharing(struct DS*, const unsigned short*, unsigned short*);
void func_02020894(void* arg);
void func_0202096c(void* arg);
void func_02020aa0(char* event);
void func_02020b84(char*, u32, const void*);
void func_02020c54(char*, u32);
s32 WM_SetGameInfo(void* callback, const void* info, u32 size, u32 groupId, u16 entryId, u8 attributes);
s32 WM_MeasureChannel(void* callback, u16 ccaMode, u16 edThreshold, u16 channel, u16 measureTime);
void func_02021a94(u32, u32, int);
void func_02021c28(void);

}
#undef func_0201ebd8
#undef func_0201ec48
#undef func_0201ed6c
#undef func_0201eddc
#undef func_0201edec
#undef func_0201f2e8
#undef func_0201f318
#undef func_0201f37c
#undef func_0201f39c
#undef func_02020df8
// (forward declarations: ROM order differs from the old file order)
extern "C" {
s32 func_0201e4c4(u16* dst, int* dst_len, const char* src, int* src_len, s32 (*callback)(u16*, int*, const char*, int*));
s32 func_0201e6f8(char* dst, int* dst_len, const u16* src, int* src_len, s32 (*callback)(char*, int*, const u16*, int*));
s32 func_0201e974(void* buf, u32 dmaNo, u32 size);
void* func_0201ec60(void);
s32 func_0201ecc0(u32 command, u16 count, ...);
s32 func_0201ee4c(u32 count, ...);
void func_0201eedc(u32 tag, u32 data, int err);
s32 func_0201f3c4(u32 port, void (*callback)(WMNativePortCallback*), void* argument);
u32 func_0201f50c(void);
u32 func_0201f69c(void);
u32 func_0201f730(void);
s32 WM_StartScanEx(void* callback, const void* p);
s32 WM_StartConnectEx(void* callback, void* descriptor, const void* info, u32 powerSave, u16 authentication);
s32 WM_Disconnect(void* callback, u32 aid);
int WM_StepDataSharing(struct DS*, const unsigned short*, unsigned short*);
void func_02020894(void* arg);
void func_0202096c(void* arg);
void func_02020aa0(char* event);
void func_02020b84(char*, u32, const void*);
void func_02020c54(char*, u32);
s32 WM_SetGameInfo(void* callback, const void* info, u32 size, u32 groupId, u16 entryId, u8 attributes);
s32 WM_MeasureChannel(void* callback, u16 ccaMode, u16 edThreshold, u16 channel, u16 measureTime);
}

// ===== declarations from src/regions/r1h.cpp =====
// Slice r1, unit H: 0x020106D8..0x0201F730 (SDK block: FS / GX / MI / OS / PXI / SND / TP / WM).
#define EXTERN_C_DECL extern "C"

#include "r1h.h"



// (declarations found between functions in src/regions/r1h.cpp)
extern u8 R1h_OsListHead[];
EXTERN_C_DECL void F_0201d6b8(void*, u32, void*);
#if defined(REGION_USA)
#else
#endif
extern u32 R1h_GxExt[];
struct R1hPxi { u32 f0, busy, b, a, f10, c, sent, cnt; };
extern R1hPxi R1h_Pxi;
struct R1hNode { R1hNode* next; };
struct R1hSndQ { R1hNode* first; void* f4; u32 flag; u32 f0c; R1hNode* tail; u32 pad[3]; void* b; };
extern R1hSndQ R1h_SndQ;
extern u16 R1h_Patch[];
struct R1hW2 { u32 f0, f4, f8, fc; };
extern R1hW2 R1h_WmB960;
extern u32 R1h_WmB968;
EXTERN_C_DECL void R1h_Cb390();
// (forward declarations: ROM order differs from the old file order)
void R1h_Wm2c4(void);
void R1h_Wm348(void);

// ===== declarations from src/regions/r1e.cpp =====
#define func_0201ec48 R1E_func_0201ec48
#define func_0201ecc0 R1E_func_0201ecc0
#define func_0201ed6c R1E_func_0201ed6c
#define func_0201eddc R1E_func_0201eddc
#define func_0201edec R1E_func_0201edec
#define func_0201ee4c R1E_func_0201ee4c
#define func_0201f49c R1E_func_0201f49c
#define func_0201f50c R1E_func_0201f50c
// Slice r1, unit E: 0x02010374..0x0201ff40 (49 functions, 6744 bytes).
// Card/system side of the ARM9 image.  See docs/archive/r1_brief.md.
#define EXTERN_C_DECL extern "C"

#include "r1e.h"

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_02015d0c(const void*, void*, u32);

extern "C" void func_0201a064(...);

extern "C" u32 func_0201f50c(...);

extern "C" u32 func_0201f49c(...);

extern "C" void func_02015ae4(...);

extern "C" s32 func_0201ed6c(...);

extern "C" s32 func_0201a1dc(u32, void*, u32);

extern "C" void func_0201aff8(...);

extern "C" void func_0201b00c(...);

extern "C" void func_0201849c(...);

extern "C" void func_02015ac8(...);

extern "C" void data_020dfb80(...);

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void func_02015af8(...);

EXTERN_C_DECL s32 func_0201ee4c(...);

EXTERN_C_DECL void func_0201ec48(unsigned int id, void* callback);

EXTERN_C_DECL void func_0201f348(...);

EXTERN_C_DECL void* func_0201eddc(void);
EXTERN_C_DECL int func_0201edec(void);

EXTERN_C_DECL void func_0200f69c(...);
EXTERN_C_DECL s32 func_0201ecc0(...);

// ---------------------------------------------------------------- trivial leaves

// (declarations found between functions in src/regions/r1e.cpp)
void R1e_ResetIndex(void);
void R1e_ResetIndex(void);  // 0x02019988: body moved to src/carve/g_02018fac.cpp
#undef func_0201ec48
#undef func_0201ecc0
#undef func_0201ed6c
#undef func_0201eddc
#undef func_0201edec
#undef func_0201ee4c
#undef func_0201f49c
#undef func_0201f50c
// (forward declarations: ROM order differs from the old file order)
u32 R1e_ChannelTag(void);
s32 R1e_ChannelUp(register void* self, register u32 arg);
u32 R1e_SubmitFrame(u32 handle, u32 recvBuf, u16 recvBufSize, u32 sendBuf, u16 sendBufSize, const void* tmpParam);

// ===== declarations from src/regions/r1b.cpp =====
// Slice r1, unit B.  Card/system side of the ARM9 image: IME, VCOUNT, DISPSTAT,
// CP15 cache maintenance, the vsnprintf shims, and the EWRAM flag records.
//
// Conventions fixed by measurement on this unit's own bytes (see docs/decomp/r1b.tsv):
//   * `OS_RestoreInterrupts` is a varargs NO-ARG call.  A typed parameter makes mwcc
//     materialise the argument and costs 4 bytes on every function in the band.
//   * The `x = (w & m) != 0` predicate is written DIRECTLY into the consuming test.
//     Bound to a helper or a named local, mwcc materialises a `movne/moveq` pair.
//   * CP15 and CPSR moves are unreachable from C; `__asm { mcr/mrc }` emits them
//     byte-exact (verified at 0x020184dc / 0x02018ca0 / 0x02018ce0).
#define EXTERN_C_DECL extern "C"

#include "r1b.h"

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void data_020dfb80(...);

extern "C" void func_02015af8(...);

extern "C" u32 data_020f24c0;

extern "C" void func_0201a354(void);

struct WMSeedTime { u32 hour, minute, second; };
extern "C" int func_0201a430(WMSeedTime*);

extern "C" void MI_CpuFill8(...);

extern "C" void func_0200f69c(...);

EXTERN_C_DECL void func_0201aff8(...);

EXTERN_C_DECL void func_0201b00c(...);

static inline s32 R1b_bit(u32 w, u32 m) { return (w & m) != 0; }

// (forward declarations: ROM order differs from the old file order)
u16 R1b_FrameTick(void);

// ===== declarations from src/regions/r1c.cpp =====
#define F_0200f69c R1C_F_0200f69c
#define F_020102d4 R1C_F_020102d4
#define F_020110cc R1C_F_020110cc
#define F_020119c4 R1C_F_020119c4
#define F_02012488 R1C_F_02012488
#define F_020124c8 R1C_F_020124c8
#define F_0201560c R1C_F_0201560c
#define F_02015758 R1C_F_02015758
#define F_02015af8 R1C_F_02015af8
#define F_020175ac R1C_F_020175ac
#define F_02017e4c R1C_F_02017e4c
#define F_021893a0 R1C_F_021893a0
#define F_021893f8 R1C_F_021893f8
#define g_04000248 R1C_g_04000248
#define g_04000249 R1C_g_04000249
#define func_0201ec48 R1C_func_0201ec48
#define func_0201ecc0 R1C_func_0201ecc0
#define func_0201ee4c R1C_func_0201ee4c
#define func_0201f39c R1C_func_0201f39c
#define func_0201faac R1C_func_0201faac
// Slice r1, unit C: 0x02010300-0x0201faac (48 functions / 6744 bytes) from chunk_c.txt.
//
// This chunk is the card / heap / event-queue half of the band, not the word-flagged status
// block the seed unit walks.  What the bytes actually show:
//
//   * a 12-byte heap-pool entry table cleared in a stride loop (0x0201b700),
//   * halfword flag words poked with ldrh/strh (0x02012de8, 0x0201c7b0, 0x0201c798),
//   * a two-word bitmap setter with a hand-rolled index fold (0x02017434),
//   * three CPU-control-register stubs that need inline asm (0x020184e8/0x02018ca8/0x02018ce8),
//   * a `switch`-shaped physical-address decoder (0x020131b8) and an event-key decoder
//     (0x0201c958) - both plain C `switch`, both with the ROM's `add pc,pc,rX,lsl #2`.
//
// Every callee is declared varargs-no-arg where the ROM passes no argument setup, because a
// typed parameter makes mwcc materialise the register and the function loses its exact size.
#define EXTERN_C_DECL extern "C"

#include "r1c.h"

extern "C" void FSi_TranslateCommand(...);

extern "C" s32 func_0201ee4c(...);

extern "C" s32 func_0201f39c(...);

extern "C" void func_0201faac(...);

extern "C" void func_0201ec48(unsigned int id, void* callback);

extern "C" void func_0201849c(...);

extern "C" s32 func_0201ecc0(...);


#undef F_0200f69c
#undef F_020102d4
#undef F_020110cc
#undef F_020119c4
#undef F_02012488
#undef F_020124c8
#undef F_0201560c
#undef F_02015758
#undef F_02015af8
#undef F_020175ac
#undef F_02017e4c
#undef F_021893a0
#undef F_021893f8
#undef g_04000248
#undef g_04000249
#undef func_0201ec48
#undef func_0201ecc0
#undef func_0201ee4c
#undef func_0201f39c
#undef func_0201faac
// (forward declarations: ROM order differs from the old file order)
extern "C" s32 WM_SetParentParameter(void* p, struct R1cBox* o);

// ===== declarations from src/regions/w3_b2020_a.cpp =====
#undef F
#include "w3_b2020_a.h"

// Data-sharing block: four 512-byte buffers (u16 bitmap, u16 received bitmap, payload), then the
// bookkeeping words at +0x800.
struct DS {
    u16 buf[4][256];
    u16 seq[4];
    u16 writeIdx, sendIdx, readIdx, aidBitmap, dataLength, aidCount, dataSetLen, port, doubleMode,
        curSeq, state;
};

struct PortCb {
    u16 apiid, errcode, cmd, r6, r8, port;
    u16 pad[10];
    u16 aid18, r20, r22, r24, seqr;
    // (only the fields the two callbacks read are named; offsets checked against the ROM)
};

extern "C" {
int WM_SetMPDataToPortEx(void* callback, void* arg, u16* sendData, u16 size, u16 dest, u16 port, u16 prio);
void Ds_SendDone(u8* cb);    // 0x02020894 (pool slot +0x234 of WM_StartDataSharing)
void Ds_RecvParent(u8* cb);  // 0x0202096c (pool slot +0x230, parent-port receive)
void Ds_RecvChild(u8* cb);   // 0x02020aa0 (pool slot +0x23c, child-port receive)
}

// (forward declarations: ROM order differs from the old file order)
extern "C" int WM_StartMPEx(int callback, int recvBuf, int recvBufSize, int sendBuf, u16 sendBufSize, u16 mpFreq);
extern "C" int WM_SetMPDataToPortEx(void* callback, void* arg, u16* sendData, u16 size, u16 dest, u16 port, u16 prio);
extern "C" int WM_StartDataSharing(DS* ds, u16 port, u16 aidBitmap, u16 dataLength, int doubleMode);
extern "C" int WM_EndDataSharing(DS* ds);

// ===== declarations from src/regions/w6_g20.cpp =====
#undef F
#define func_02021c28 W6_G20_func_02021c28
#define GetGlobalContext W6_G20_GetGlobalContext
#define func_0204fd40 W6_G20_func_0204fd40
#define func_0204c178 W6_G20_func_0204c178
#define func_02076a20 W6_G20_func_02076a20
#include "regiona20.h"
#include "s1_ent.h"
#include "wm_codes.h"
#include "std_unicode.h"

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

// --- NitroSDK WM data sharing (wm_ds.c) --------------------------------------------------------
struct WMDataSet {
    u16 aidBitmap;
    u16 receivedBitmap;
    u16 data[254];
};

struct WMDataSharingInfo {
    WMDataSet ds[4];
    u16 seqNum[4];
    u16 writeIndex, sendIndex, readIndex, aidBitmap, dataLength, stationNumber, dataSetLength, port,
        doubleMode, currentSeqNum, state, reserved;
};

extern "C" u16* WMi_GetSharedDataAddress(WMDataSharingInfo* dsInfo, u32 aidBitmap, u16* receiveBuf, u32 aid); // 0x02020df8

// (declarations found between functions in src/regions/w6_g20.cpp)
extern "C" u16 data_020cd724[]; // 0x020cd724
static inline u8 centre_of(u8 raw)
{
    return (u8)(raw & 0x80 ? -16 - (s8)raw : (s8)raw + 16);
}
#undef func_02021c28
#undef GetGlobalContext
#undef func_0204fd40
#undef func_0204c178
#undef func_02076a20
// (forward declarations: ROM order differs from the old file order)
extern "C" u16* WM_GetSharedDataAddress(WMDataSharingInfo* dsInfo, WMDataSet* receiveData, u16 aid);

// ===== bodies =====

extern "C" {
// STD_ConvertStringSjisToUnicode: convert Shift-JIS to UTF-16, up to a 0 character or either length limit.
// *dst_len and *src_len are the limits (none if NULL or negative) and get the lengths used; with dst NULL
// it only counts. `callback` converts the characters Unicode doesn't have; without it they're an error.
s32 func_0201e4c4(u16* dst, int* dst_len, const char* src, int* src_len, s32 (*callback)(u16*, int*, const char*, int*))
{
    s32 result = STD_RESULT_SUCCESS;
    int src_pos, dst_pos, src_max, dst_max;
    int i;
    if (src == 0) return STD_RESULT_INVALID_PARAM;
    src_pos = 0;
    dst_pos = 0;
    src_max = (src_len && *src_len >= 0) ? *src_len : STD_LENGTH_UNLIMITED;
    dst_max = (dst && dst_len && *dst_len >= 0) ? *dst_len : STD_LENGTH_UNLIMITED;
    while (dst_pos < dst_max && src_pos < src_max) {
        u16 unicode[UNICODE_CHAR_BUFFER];
        int unicode_len = 0;
        int src_used;
        char first = src[src_pos];
        u32 code = first & 0xff;
        if (code == 0) break;
        if (code <= SJIS_ASCII_LAST) {
            unicode[0] = code;
            src_used = 1;
            unicode_len = 1;
        } else if (code >= SJIS_KATAKANA_FIRST && code <= SJIS_KATAKANA_LAST) {
            unicode[0] = code + SJIS_KATAKANA_TO_UNICODE;
            src_used = 1;
            unicode_len = 1;
        } else {
            int is_two_bytes = 0;
            // The first test is for a lead byte: 0x81-0x9F or 0xE0-0xFC
            if ((u32)(((u8)first ^ 0x20) - 0xa1) < 0x3c && src[src_pos + 1] != 0x7f && (u8)(src[src_pos + 1] - SJIS_TRAIL_BYTE) <= 0xbc)
                is_two_bytes = 1;
            if (is_two_bytes) {
                src_used = 2;
                if (src_pos + 2 <= src_max) {
                    u32 trail = (u8)src[src_pos + 1];
                    unicode[0] = sSjisToUnicodeTable[(code - ((code >= SJIS_LEAD_HIGH_FIRST ? SJIS_LEAD_GAP : 0) + SJIS_LEAD_FIRST)) * SJIS_TABLE_ROW + trail - SJIS_TRAIL_BYTE];
                    unicode_len = (unicode[0] != 0) ? 1 : 0;
                }
            }
        }
        if (unicode_len == 0) {
            if (callback == 0) {
                result = STD_RESULT_INVALID_CHARACTER;
            } else {
                src_used = src_max - src_pos;
                unicode_len = UNICODE_CHAR_BUFFER;
                result = callback(unicode, &unicode_len, &src[src_pos], &src_used);
            }
            if (result != STD_RESULT_SUCCESS) break;
        }
        if (src_pos + src_used > src_max || dst_pos + unicode_len > dst_max) break;
        if (dst) {
            // Byte by byte: dst may be unaligned
            for (i = 0; i < unicode_len; i++) {
                u8* dst_bytes = (u8*)&dst[dst_pos + i];
                u16 value = unicode[i];
                dst_bytes[0] = value;
                dst_bytes[1] = value >> 8;
            }
        }
        dst_pos += unicode_len;
        src_pos += src_used;
    }
    if (src_len) *src_len = src_pos;
    if (dst_len) *dst_len = dst_pos;
    return result;
}
}

extern "C" {
// rom: 0x201e6f8 func_0201e6f8
// STD_ConvertStringUnicodeToSjis: convert UTF-16 to Shift-JIS, up to a 0 character or either length limit.
// *dst_len and *src_len are the limits (none if NULL or negative) and get the lengths used; with dst NULL
// it only counts. `callback` converts the characters Shift-JIS doesn't have; without it they're an error.
s32 func_0201e6f8(char* dst, int* dst_len, const u16* src, int* src_len, s32 (*callback)(char*, int*, const u16*, int*))
{
    s32 result = STD_RESULT_SUCCESS;
    int src_pos, dst_pos, src_max, dst_max;
    u32 code;
    int i;
    if (src == 0) return STD_RESULT_INVALID_PARAM;
    src_pos = 0;
    dst_pos = 0;
    src_max = (src_len && *src_len >= 0) ? *src_len : STD_LENGTH_UNLIMITED;
    dst_max = (dst && dst_len && *dst_len >= 0) ? *dst_len : STD_LENGTH_UNLIMITED;
    while (dst_pos < dst_max && src_pos < src_max) {
        char sjis[SJIS_CHAR_BUFFER];
        int sjis_len = 0;
        int src_used = 1;
        const u8* src_bytes = (const u8*)&src[src_pos];
        code = (u16)(src_bytes[0] | (src_bytes[1] << 8));
        if (code == 0) break;
        if (code >= UNICODE_PRIVATE_BEGIN && code < UNICODE_PRIVATE_END) {
            u32 user_char = code - UNICODE_PRIVATE_BEGIN;
            u32 lead = user_char / SJIS_TRAILS_PER_LEAD;
            u32 trail = user_char - lead * SJIS_TRAILS_PER_LEAD;
            sjis[0] = lead + SJIS_USER_LEAD_BYTE;
            trail += (trail < SJIS_TRAILS_BEFORE_7F) ? SJIS_TRAIL_BYTE : SJIS_TRAIL_BYTE + 1;
            sjis[1] = trail;
            sjis_len = 2;
        } else {
            u32 range_start = 0;
            for (i = 0; i < UNICODE_RANGES; i++) {
                int index = code - sUnicodeRanges[i].begin;
                if (index < 0) break;
                if (index < sUnicodeRanges[i].count) {
                    index = range_start + index;
                    sjis[0] = sUnicodeToSjisTable[0][index * 2];
                    if (sjis[0] == 0) break;
                    sjis[1] = sUnicodeToSjisTable[0][index * 2 + 1];
                    sjis_len = (sjis[1] != 0) ? 2 : 1;
                    break;
                }
                range_start += sUnicodeRanges[i].count;
            }
        }
        if (sjis_len == 0) {
            if (callback == 0) {
                result = STD_RESULT_INVALID_CHARACTER;
            } else {
                src_used = src_max - src_pos;
                sjis_len = SJIS_CHAR_BUFFER;
                result = callback(sjis, &sjis_len, &src[src_pos], &src_used);
            }
            if (result != STD_RESULT_SUCCESS) break;
        }
        if (src_pos + src_used > src_max || dst_pos + sjis_len > dst_max) break;
        if (dst) {
            for (i = 0; i < sjis_len; i++) dst[(u32)(dst_pos + i)] = sjis[i];
        }
        dst_pos += sjis_len;
        src_pos += src_used;
    }
    if (src_len) *src_len = src_pos;
    if (dst_len) *dst_len = dst_pos;
    return result;
}
}

// rom: 0x0201e94c func_0201e94c
extern "C" s32 func_0201e94c(void* buffer, u32 mode)
{
    s32 result = func_0201e974(buffer, mode, 0xf00);
    if (!result) *(u16*)(R1h_WmB960.f4 + 0x16) = 0;
    return result;
}

// WM work area (R1h_WmB960.f4): command/indication callbacks and the buffers shared with the ARM7.
struct WmWork {
    u32 f0;                     // +0x000: buf + 0x200
    u16* status;                // +0x004: 0x800-byte status block (f0 + 0x300)
    u32 pad8;
    u32 fc;                     // +0x00c: status + 0x800
    void* fifoBuf;              // +0x010: 0x100-byte FIFO receive buffer
    u16 dmaNo;                  // +0x014
    u16 f16;                    // +0x016
    void (*cmdCb[0x2c])(void*); // +0x018: per-command result callbacks
    void (*indCb)(void*);       // +0x0c8: 0x80 indication callback
    void (*portCb[16])(void*);  // +0x0cc: per-port receive callbacks
    void* portArg[16];          // +0x10c
    u32 connMask;               // +0x14c
    u16 f150;                   // +0x150
};

// 0x44-byte message: the ARM7's 0x82 port notification; the same layout is built in R1h_WmB9C0.
struct WmPortMsg {
    u16 cmd, result, state, port;
    void* data;
    u32 fc;
    u16 f10, aid;
    u8 mac[6];
    u16 f1a;
    void* arg;
    u16 f20, connMask;
    u8 info[0x18];
    u16 f3c, f3e, f40, f42;
};
extern "C" WmPortMsg R1h_WmB9C0;
#define WM_MSG(a) ((WmPortMsg*)(a))

extern "C" {
extern "C" u8 data_0212b978[];         // FIFO receive-buffer message queue
extern "C" void* data_0212b998[10];     // its message slots
extern "C" u16 data_0212ba20[10][0x80]; // 10 x 0x100-byte command buffers
// rom: 0x201e974 func_0201e974
// WM init: validates the work buffer/DMA channel, lays out the shared areas inside buf, primes the
// command-buffer queue and installs the FIFO handler. Built at optimization level 2 (the loops keep
// their entry branch and the zero constant shares the first loop's counter register).
#pragma optimization_level 2
// WmInitCore of the NitroSDK: start the wireless library with the caller's work buffer (32-byte aligned, in
// memory the ARM7 can see too) and DMA channel. Clears and lays out the buffer, fills the queue of free command
// buffers and starts listening to the ARM7. Returns a WMErrCode.
// Built at optimization level 2: the loops keep their entry branch and the zero constant shares the first
// loop's counter register.
s32 func_0201e974(void* buf, u32 dmaNo, u32 size)
{
    // R1h_WmB960: f0 (a halfword) is set once the library is initialized, f4 is the work buffer.
    // WmWork: f0 is the ARM7's work area, fc a FIFO buffer like fifoBuf, f150 this console's AID.
    u32 irq = OS_DisableInterrupts();
    int port;
    int i;
    if (func_02020fbc() != 3) {
        OS_RestoreInterrupts(irq);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (*(u16*)&R1h_WmB960.f0 != 0) {
        OS_RestoreInterrupts(irq);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (buf == 0) {
        OS_RestoreInterrupts(irq);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (IsVideoMemory(buf) || IsAddress0Dxxxxxx(buf)) {
        OS_RestoreInterrupts(irq);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (dmaNo > WM_DMA_MAX_NUM) {
        OS_RestoreInterrupts(irq);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if ((u32)buf & 0x1f) {
        OS_RestoreInterrupts(irq);
        return WM_ERRCODE_INVALID_PARAM;
    }
    PXI_Init();
    if (!PXI_IsCallbackReady(PXI_FIFO_TAG_WM, PXI_PROC_ARM7)) {
        OS_RestoreInterrupts(irq);
        return WM_ERRCODE_WM_DISABLE;
    }
    DC_InvalidateRange(buf, size);
    MI_DmaFill32(dmaNo, buf, 0, size, 1);
    R1h_WmB960.f4 = (u32)buf;
    ((WmWork*)buf)->f0 = (u32)buf + WM_ARM9_BUF_SIZE;
    ((WmWork*)R1h_WmB960.f4)->status = (u16*)(((WmWork*)R1h_WmB960.f4)->f0 + WM_ARM7_BUF_SIZE);
    ((WmWork*)R1h_WmB960.f4)->fc = (u32)((WmWork*)R1h_WmB960.f4)->status + WM_STATUS_BUF_SIZE;
    ((WmWork*)R1h_WmB960.f4)->fifoBuf = (void*)(((WmWork*)R1h_WmB960.f4)->fc + WM_FIFO_BUF_SIZE);
    WmClearFifoRecvFlag();
    ((WmWork*)R1h_WmB960.f4)->dmaNo = dmaNo;
    ((WmWork*)R1h_WmB960.f4)->connMask = 0;
    ((WmWork*)R1h_WmB960.f4)->f150 = 0;
    for (port = 0; port < WM_NUM_PORTS; port++) {
        ((WmWork*)R1h_WmB960.f4)->portCb[port] = 0;
        ((WmWork*)R1h_WmB960.f4)->portArg[port] = 0;
    }
    // The queue holds the command buffers that are free: all of them, marked as handled.
    OS_InitMessageQueue(data_0212b978, data_0212b998, WM_FIFO_BUF_NUM);
    for (i = 0; i < WM_FIFO_BUF_NUM; i++) {
        data_0212ba20[i][0] = WM_FIFO_DONE;
        DC_StoreRange(data_0212ba20[i], 2);
        OS_SendMessage(data_0212b978, data_0212ba20[i], OS_MESSAGE_BLOCK);
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_WM, WmReceiveFifo);
    *(u16*)&R1h_WmB960.f0 = 1;
    OS_RestoreInterrupts(irq);
    return WM_ERRCODE_SUCCESS;
}
#pragma optimization_level reset
}

// rom: 0x0201ebd8 func_0201ebd8
extern "C" s32 func_0201ebd8(void)
{
    u32 irq = func_02019704();
    if (func_0201edec()) {
        R1h_EnableIrq(irq);
        return 3;
    }
    s32 result = func_0201ee4c(1, 0);
    if (result) return result;
    R1h_Wm2c4();
    _Z12R1b_SetBlendjj(10, 0);
    R1h_WmB960.f4 = 0;
    *(u16*)&R1h_WmB960.f0 = 0;
    R1h_EnableIrq(irq);
    return 0;
}

// rom: 0x0201ec48 func_0201ec48
extern "C" void func_0201ec48(unsigned int id, void* callback)
{ ((void**)(R1h_WmB960.f4 + 24))[id] = callback; }

extern "C" {
// rom: 0x201ec60 func_0201ec60
extern "C" void* func_0201ec60(void)
{
    void* buffer;
    void* queue = (void*)REGW(0x0212b978, 0x0212b958, 0x0212ba38);
    if (!func_02018090(queue, &buffer, 0)) return 0;
    R1g_CacheRange(buffer, 2);
    if (*(u16*)buffer & 0x8000) return buffer;
    func_02018130(queue, buffer, 1);
    return 0;
}
}

extern "C" {
// rom: 0x201ecc0 func_0201ecc0
s32 func_0201ecc0(u32 command, u16 count, ...)
{
    s32 r;
    char* args;
    int i;
    u32* buf;
    buf = (u32*)func_0201ec60();
    if (!buf) return 8;
    *(u16*)buf = command;
    args = (char*)(((u32)&count & ~3u) + 4);
    for (i = 0; i < count; i++)
        buf[i + 1] = *(u32*)((args += 4) - 4);
    func_0201849c(buf, 0x100);
    r = func_0201a1dc(0xa, buf, 0);
    func_02017ffc((void*)REGW(0x0212b978, 0x0212b958, 0x0212ba38), buf, 1);
    return r < 0 ? 8 : 2;
}
}

// rom: 0x0201ed6c func_0201ed6c
extern "C" s32 func_0201ed6c(const void* command, u32 size)
{
    void* buffer = func_0201ec60();
    if (!buffer) return 8;
    func_02015d0c(command, buffer, size);
    _Z16R1h_DCFlushRangeii(buffer, size);
    s32 sent = _Z16R1b_WriteDispCntjjjjj(10, buffer, 0);
    func_02017ffc((void*)REGW(0x0212b978, 0x0212b958, 0x0212ba38), buffer, 1);
    return sent < 0 ? 8 : 2;
}

// rom: 0x0201eddc func_0201eddc
extern "C" void* func_0201eddc(void)
{ return (void*)R1h_WmB960.f4; }

// rom: 0x0201edec func_0201edec
extern "C" int func_0201edec(void)
{ return *(u16*)&R1h_WmB960.f0 ? 0 : 3; }

// rom: 0x0201ee08 func_0201ee08
extern "C" s32 func_0201ee08(void)
{
    s32 result = func_0201edec();
    if (result) return result;
    R1g_CacheRange(*(void**)(R1h_WmB960.f4 + 4), 2);
    if (**(u16**)(R1h_WmB960.f4 + 4) <= 1) return 3;
    return 0;
}

#define func_0201edec W5_F2_func_0201edec
extern "C" {
// rom: 0x201ee4c func_0201ee4c
s32 func_0201ee4c(u32 count, ...)
{
    s32 result = func_0201edec();
    if (result) return result;
    char* work = (char*)REGW(0x0212b960, 0x0212b940, 0x0212ba20);
    R1g_CacheRange(*(void**)(*(char**)(work + 4) + 4), 2);
    u16 status = **(u16**)(*(char**)(work + 4) + 4);
    char* args = (char*)(((u32)&count & ~3u) + 4);
    result = 3;
    while (count) {
        u32 state = *(u32*)((args += 4) - 4);
        if (state == status) result = 0;
        --count;
    }
    return result;
}
}
#undef func_0201edec

#define func_0201ebd8 W5_F2_func_0201ebd8
#define func_0201f37c W5_F2_func_0201f37c
extern "C" {
// rom: 0x201eedc func_0201eedc
// NitroSDK's WmReceiveFifo: handles a message from the ARM7's wireless driver. Command results go to
// the command's callback, indications and port data to theirs; when a station connects or disconnects,
// every port callback is told. The message buffer is then handed back, marked WM_FIFO_DONE.
void func_0201eedc(u32 tag, u32 data, int err)
{
    WmWork* work = (WmWork*)R1h_WmB960.f4;
    if (err) return;
    // The ARM7 wrote these buffers: drop what the cache holds of them.
    R1g_CacheRange(work->fifoBuf, WM_FIFO_BUF_SIZE);
    if (work->f16 == 0) R1g_CacheRange(work->status, WM_STATUS_BUF_SIZE);
    if ((void*)data != work->fifoBuf) R1g_CacheRange((void*)data, WM_FIFO_BUF_SIZE);
    if (WM_MSG(data)->cmd >= WM_APIID_ASYNC_KIND_MAX) {
        if (WM_MSG(data)->cmd == WM_APIID_INDICATION) {
            if (WM_MSG(data)->result == WM_ERRCODE_FLASH_ERROR) func_02019dd4(); // OS_Terminate
            if (work->indCb) work->indCb((void*)data);
        } else if (WM_MSG(data)->cmd == WM_APIID_PORT_RECV) {
            if (work->portCb[WM_MSG(data)->port]) {
                WM_MSG(data)->arg = work->portArg[WM_MSG(data)->port];
                WM_MSG(data)->connMask = work->connMask;
                R1g_CacheRange(WM_MSG(data)->data, work->status[WM_STATUS_MP_RECV_BUF_SIZE]);
                work->portCb[WM_MSG(data)->port]((void*)data);
            }
        } else if (WM_MSG(data)->cmd == WM_APIID_PORT_SEND) {
            // The end of a WM_SetMPData call; its callback travels in the message.
            WM_MSG(data)->cmd = WM_APIID_SET_MP_DATA;
            if (WM_MSG(data)->arg) ((void (*)(void*))WM_MSG(data)->arg)((void*)data);
        }
    } else {
        if (WM_MSG(data)->cmd == WM_APIID_START_MP) {
            if ((WM_MSG(data)->state == WM_STATECODE_MPEND_IND || WM_MSG(data)->state == WM_STATECODE_MP_IND)
                && WM_MSG(data)->result == WM_ERRCODE_SUCCESS)
                R1g_CacheRange(WM_MSG(data)->data, work->status[WM_STATUS_MP_RECV_BUF_SIZE]);
        }
        // The wireless hardware is off (or never came on): cancel the driver's alarm.
        if (((WM_MSG(data)->cmd == WM_APIID_DISABLE || WM_MSG(data)->cmd == WM_APIID_END)
             && WM_MSG(data)->result == WM_ERRCODE_SUCCESS)
            || ((WM_MSG(data)->cmd == WM_APIID_ENABLE || WM_MSG(data)->cmd == WM_APIID_INITIALIZE)
                && WM_MSG(data)->result != WM_ERRCODE_SUCCESS))
            func_0201f37c();
        if (WM_MSG(data)->cmd == WM_APIID_END && WM_MSG(data)->result == WM_ERRCODE_SUCCESS) {
            // WM_Finish releases the work area, so fetch the callback first.
            void (*callback)(void*) = work->cmdCb[WM_MSG(data)->cmd];
            func_0201ebd8(); // WM_Finish
            if (callback) callback((void*)data);
            return;
        }
        if (work->cmdCb[WM_MSG(data)->cmd]) {
            work->cmdCb[WM_MSG(data)->cmd]((void*)data);
            if (*(u16*)&R1h_WmB960.f0 == 0) return; // the callback shut the library down
        }
        if (WM_MSG(data)->cmd == WM_APIID_START_PARENT || WM_MSG(data)->cmd == WM_APIID_START_CONNECT) {
            u16 reason;
            u8* mac;
            u16 state, childSize, aid, myAid;
            u8* ssid;
            u16 parentSize;
            // The two messages hold the same facts at different offsets.
            if (WM_MSG(data)->cmd == WM_APIID_START_PARENT) {
                mac = (u8*)data + 0xa;
                state = *(u16*)(data + 0x8);
                aid = *(u16*)(data + 0x10);
                reason = *(u16*)(data + 0x12);
                ssid = (u8*)data + 0x14;
                myAid = 0;
                parentSize = *(u16*)(data + 0x2c);
                childSize = *(u16*)(data + 0x2e);
            } else if (WM_MSG(data)->cmd == WM_APIID_START_CONNECT) {
                state = *(u16*)(data + 0x8);
                myAid = *(u16*)(data + 0xa);
                reason = *(u16*)(data + 0xc);
                aid = 0;
                ssid = 0;
                mac = (u8*)data + 0x10;
                parentSize = *(u16*)(data + 0x16);
                childSize = *(u16*)(data + 0x18);
            }
            if (state == WM_STATECODE_CONNECTED || state == WM_STATECODE_DISCONNECTED
                || state == WM_STATECODE_DISCONNECTED_FROM_MYSELF) {
                u16 port;
                if (state == WM_STATECODE_CONNECTED) work->connMask |= 1 << aid;
                else work->connMask &= ~(1 << aid);
                work->f150 = myAid;
                MI_CpuFill8(&R1h_WmB9C0, 0, sizeof(WmPortMsg));
                R1h_WmB9C0.cmd = WM_APIID_PORT_RECV;
                R1h_WmB9C0.result = WM_ERRCODE_SUCCESS;
                R1h_WmB9C0.state = state;
                R1h_WmB9C0.data = 0;
                R1h_WmB9C0.fc = 0;
                R1h_WmB9C0.f10 = 0;
                R1h_WmB9C0.aid = aid;
                R1h_WmB9C0.f20 = myAid;
                R1h_WmB9C0.connMask = work->connMask;
                R1h_WmB9C0.f1a = 0xffff;
                R1h_WmB9C0.f3c = reason;
                func_02015d0c(mac, R1h_WmB9C0.mac, 6);
                if (ssid) func_02015ac8(ssid, R1h_WmB9C0.info, 0x18);
                else MIi_CpuClear16(0, R1h_WmB9C0.info, 0x18);
                // AID 0 is the parent: it sends parentSize and receives childSize, a child the reverse.
                R1h_WmB9C0.f40 = myAid == 0 ? parentSize : childSize;
                R1h_WmB9C0.f42 = myAid == 0 ? childSize : parentSize;
                for (port = 0; port < WM_NUM_PORTS; port++) {
                    R1h_WmB9C0.port = port;
                    if (work->portCb[port]) {
                        R1h_WmB9C0.arg = work->portArg[port];
                        work->portCb[port](&R1h_WmB9C0);
                    }
                }
            }
        }
    }
    R1g_CacheRange(work->fifoBuf, WM_FIFO_BUF_SIZE);
    func_0201f2c4(); // WmClearFifoRecvFlag
    if ((void*)data == work->fifoBuf) return;
    WM_MSG(data)->cmd |= WM_FIFO_DONE;
    func_0201849c((void*)data, WM_FIFO_BUF_SIZE);
}
}
#undef func_0201ebd8
#undef func_0201f37c

// rom: 0x0201f2c4 R1h_Wm2c4
void R1h_Wm2c4(void) {
    u16* p = R1h_Patch;
    u16 v = p[0];
    if (v & 1u) p[0] = v & 0xfffeu;
}

// rom: 0x0201f2e8 func_0201f2e8
extern "C" u32 func_0201f2e8(void)
{u32 irq = func_02019704(); u32 p = R1h_WmB960.f4; u32 result = p ? *(u16*)(p + 0x150) : 0; R1h_EnableIrq(irq); return result;}

// rom: 0x0201f318 func_0201f318
extern "C" u16 func_0201f318(void)
{u32 irq = func_02019704(); u32 p = R1h_WmB960.f4; u32 result = p ? *(u32*)(p + 0x14c) : 0; R1h_EnableIrq(irq); return result;}

// rom: 0x0201f348 R1h_Wm348
void R1h_Wm348(void) {
    R1hW2* q = &R1h_WmB960;
    q->f8 = (u32)R1h_Cb390;
    q->fc = 0;
    F_0201d6b8(&R1h_WmB968, 0x3e8, q);
}

// rom: 0x0201f37c func_0201f37c
extern "C" void func_0201f37c(void)
{
    func_0201d6dc(&R1h_WmB968);
}

// rom: 0x0201f390 func_0201f390
extern "C" void func_0201f390(void)
{
    func_02019dd4();
}

// rom: 0x0201f39c func_0201f39c
extern "C" s32 func_0201f39c(void)
{
    if (Vram_TryLock() == 1) {
        if (_Z11R1c_CallPtrPv() == 0) return 1;
    }
    return 0;
}

#define func_0201eddc W5_F2_func_0201eddc
#define func_0201edec W5_F2_func_0201edec
#define func_0201f2e8 W5_F2_func_0201f2e8
#define func_0201f318 W5_F2_func_0201f318
extern "C" {
// rom: 0x201f3c4 func_0201f3c4
extern "C" s32 func_0201f3c4(u32 port, void (*callback)(WMNativePortCallback*), void* argument)
{
    WMNativePortCallback packet;
    if (callback) {
        MI_CpuFill8(&packet, 0, sizeof(packet));
        packet.command = 0x82;
        packet.error = 0;
        packet.state = 0x19;
        packet.port = port;
        packet.receiveBuffer = 0;
        packet.receiveSize = 0;
        packet.reason = 0;
        packet.myAid = 0xffff;
        packet.argument = argument;
        packet.aid = 0;
        func_02019848(packet.mac);
    }
    u32 irq = func_02019704();
    s32 result = func_0201edec();
    if (result) { R1h_EnableIrq(irq); return result; }
    char* work = (char*)func_0201eddc();
    *(void (**)(WMNativePortCallback*))(work + 0xcc + port * 4) = callback;
    *(void**)(work + 0x10c + port * 4) = argument;
    if (callback) {
        packet.ssidSize = func_0201f318();
        packet.connectedAid = func_0201f2e8();
        callback(&packet);
    }
    R1h_EnableIrq(irq);
    return 0;
}
}
#undef func_0201eddc
#undef func_0201edec
#undef func_0201f2e8
#undef func_0201f318

// rom: 0x0201f49c func_0201f49c
extern "C" u32 func_0201f49c(void)
{
    char* work = (char*)func_0201eddc();
    if (func_0201ee4c(2, 7, 8)) return 0;
    R1g_CacheRange(*(char**)(work + 4) + 0xc, 4);
    char* status = *(char**)(work + 4);
    if (*(u32*)(status + 0xc) == 1) return 0;
    R1g_CacheRange(status + 0x3c, 4);
    return (*(u16*)(*(char**)(work + 4) + 0x3c) + 31) & ~31;
}

#define func_0201eddc W5_F2_func_0201eddc
extern "C" {
// rom: 0x201f50c func_0201f50c
extern "C" u32 func_0201f50c(void)
{
    char* work = (char*)func_0201eddc();
    if (func_0201ee4c(2, 7, 8)) return 0;
    R1g_CacheRange(*(char**)(work + 4) + 0xc, 4);
    char* status = *(char**)(work + 4);
    if (*(u32*)(status + 0xc) == 1) return 0;
    R1g_CacheRange(status + 0x188, 2);
    status = *(char**)(work + 4);
    int parent = 1;
    if (*(u16*)(status + 0x188)) parent = 0;
    R1g_CacheRange(status + 0x3e, 2);
    u32 childSize = *(u16*)(*(char**)(work + 4) + 0x3e);
    if (parent != 1) return ((childSize + 0x51) & ~31) << 1;
    R1g_CacheRange(*(char**)(work + 4) + 0xf8, 2);
    return (((childSize + 12) * *(u16*)(*(char**)(work + 4) + 0xf8) + 0x29) & ~31) << 1;
}
}
#undef func_0201eddc

// rom: 0x0201f5d8 func_0201f5d8
extern "C" u32 func_0201f5d8(void)
{
    if (!func_0201f39c()) return 0;
    if (func_0201edec()) return 0x8000;
    return *(u16*)0x02fffcfa;
}

#define func_0201eddc R1E_func_0201eddc
#define func_0201edec R1E_func_0201edec
// 0x0201f608: read the channel's 16-bit tag and dispatch on it: 9 clears 0x82 and
// reads back 0x100+0x82, 10 and 11 clear 0xbc and read it, anything else returns 0.
// rom: 0x0201f608 R1e_ChannelTag
u32 R1e_ChannelTag(void)
{
    char* work = (char*)func_0201eddc();
    if (func_0201edec()) return 0;
    R1g_CacheRange(*(void**)(work + 4), 2);
    char* status = *(char**)(work + 4);
    switch (*(u16*)status) {
    case 9:
        R1g_CacheRange(status + 0x182, 2);
        status = *(char**)(work + 4);
        if (!*(u16*)(status + 0x182)) return 0;
    case 10:
    case 11:
        R1g_CacheRange(status + 0xbc, 2);
        return *(u16*)(*(char**)(work + 4) + 0xbc);
    default: return 0;
    }
}
#undef func_0201eddc
#undef func_0201edec

extern "C" {
// rom: 0x201f69c func_0201f69c
u32 func_0201f69c(void)
{
    u8 mac[6];
    func_02019848(mac);
    int i = 0; u16 sum = i;
    while (i < 6) { sum += mac[i++]; }
    sum += (u16)*(u32*)0x02fffc3c;
    sum *= 7;
    return (u16)((int)sum % 20 + 200);
}
}

extern "C" {
// rom: 0x201f730 func_0201f730
u32 func_0201f730(void)
{
    u8 mac[6];
    func_02019848(mac);
    int i = 0;
    u16 sum = i;
    for (; i < 6; ++i) sum += mac[i];
    sum += (u16)*(u32*)0x02fffc3c;
    sum *= 13;
    return (u16)((int)sum % 10 + 30);
}
}

// ---------------------------------------------------------------- 0x0201f7c8
// rom: 0x0201f7c8 R1b_FrameTick
u16 R1b_FrameTick(void)
{
    if (data_020f24c0 == 0x10000) {
        WMSeedTime time;
        func_0201a354();
        if (func_0201a430(&time) == 0)
            data_020f24c0 = (u16)(time.second + (time.minute << 8));
    }
    data_020f24c0 = (u16)(data_020f24c0 + 1);
    return data_020f24c0;
}

// rom: 0x0201f838 WM_Enable
extern "C" s32 WM_Enable(void* callback)
{
    return R1e_ChannelUp(callback, 0);
}

#define func_0201ec48 R1E_func_0201ec48
#define func_0201ecc0 R1E_func_0201ecc0
#define func_0201eddc R1E_func_0201eddc
#define func_0201ee4c R1E_func_0201ee4c
// 0x0201f848: bring one output channel up.  Locks, configures it from the channel
// descriptor, kicks the engine and hands the result to the frame submitter.
// rom: 0x0201f848 R1e_ChannelUp
s32 R1e_ChannelUp(void* callback, u32 mode)
{
    s32 result = func_0201ee4c(1, 0);
    if (result) return result;
    func_0201ec48(3, callback);
    func_0201f348();
    u32* work = (u32*)func_0201eddc();
    result = func_0201ecc0(3, 4, work[0], work[1], work[4], mode);
    return result ? result : 2;
}
#undef func_0201ec48
#undef func_0201ecc0
#undef func_0201eddc
#undef func_0201ee4c

// rom: 0x0201f8b4 WM_Disable
extern "C" s32 WM_Disable(void* callback)
{
    s32 result = func_0201ee4c(1, 1);
    if (result)
        return result;
    func_0201ec48(4, callback);
    result = func_0201ecc0(4, 0);
    return result ? result : 2;
}

// rom: 0x0201f8f8 WM_PowerOn
extern "C" s32 WM_PowerOn(void* callback)
{
    s32 result = func_0201ee4c(1, 1);
    if (result)
        return result;
    func_0201ec48(5, callback);
    result = func_0201ecc0(5, 0);
    return result ? result : 2;
}

// rom: 0x0201f93c WM_PowerOff
extern "C" s32 WM_PowerOff(void* callback)
{
    s32 result = func_0201ee4c(1, 2);
    if (result)
        return result;
    func_0201ec48(6, callback);
    result = func_0201ecc0(6, 0);
    return result ? result : 2;
}

// rom: 0x0201f984 WM_Reset
extern "C" s32 WM_Reset(void* callback)
{
    s32 result = func_0201ee08();
    if (result)
        return result;
    func_0201ec48(1, callback);
    result = func_0201ecc0(1, 0);
    return result ? result : 2;
}

#define func_0201ec48 R1C_func_0201ec48
#define func_0201ecc0 R1C_func_0201ecc0
#define func_0201ee4c R1C_func_0201ee4c
#define func_0201f39c R1C_func_0201f39c
#define func_0201faac R1C_func_0201faac
// ---------------------------------------------------------------------------------------
// 0x0201f9c0 - range-check a box and hand it to the transfer path.  Four early exits, each
// returning the value already in r0 rather than a fresh constant, which is why they are
// written as `return r;` on the tested value rather than as bare `return;`.
// ---------------------------------------------------------------------------------------
// rom: 0x0201f9c0 WM_SetParentParameter
extern "C" s32 WM_SetParentParameter(void* callback, struct R1cBox* parameter)
{
    s32 result = func_0201ee4c(1, 2);
    if (result) return result;
    if (!func_0201f39c()) return 4;
    if (!parameter) return 6;
    char* p = (char*)parameter;
    if (*(u16*)(p + 4) && !*(void**)p) return 6;
    u16 keySharing = *(u16*)(p + 0x14);
    int parentSize = *(u16*)(p + 0x34) + (keySharing ? 42 : 0);
    if (parentSize > 512 || *(u16*)(p + 0x36) + (keySharing ? 6 : 0) > 512) return 6;
    func_0201faac(parameter);
    func_0201ec48(7, callback);
    func_0201849c(parameter, 64);
    u16 infoSize = *(u16*)(p + 4);
    if (infoSize) func_0201849c(*(void**)p, infoSize);
    result = func_0201ecc0(7, 1, parameter);
    return result ? result : 2;
}
#undef func_0201ec48
#undef func_0201ecc0
#undef func_0201ee4c
#undef func_0201f39c
#undef func_0201faac

// rom: 0x0201faac func_0201faac
extern "C" s32 func_0201faac(const void* parameter)
{
    const char* p = (const char*)parameter;
    if (*(const u16*)(p + 4) > 0x70) return 0;
    u16 beaconPeriod = *(const u16*)(p + 0x18);
    if (beaconPeriod < 10 || beaconPeriod > 1000) return 0;
    u16 channel = *(const u16*)(p + 0x32);
    if (channel < 1 || channel > 14) return 0;
    return 1;
}

// rom: 0x0201fafc func_0201fafc
extern "C" s32 func_0201fafc(void* callback, u32 powerSave)
{
    s32 result = func_0201ee4c(1, 2);
    if (result) return result;
    if (!func_0201f39c()) return 4;
    char* work = (char*)func_0201eddc();
    *(u16*)(work + 0x150) = 0;
    *(u32*)(work + 0x14c) = 0;
    func_0201ec48(8, callback);
    result = func_0201ecc0(8, 1, powerSave);
    return result ? result : 2;
}

// rom: 0x0201fb74 WM_StartParent
extern "C" s32 WM_StartParent(void* callback)
{
    return func_0201fafc(callback, 1);
}

// rom: 0x0201fb84 WM_EndParent
extern "C" s32 WM_EndParent(void* callback)
{
    s32 result = func_0201ee4c(1, 7);
    if (result)
        return result;
    func_0201ec48(9, callback);
    result = func_0201ecc0(9, 0);
    return result ? result : 2;
}

#define func_0201ec48 W5_F2_func_0201ec48
#define func_0201ed6c W5_F2_func_0201ed6c
#define func_0201f39c W5_F2_func_0201f39c
extern "C" {
struct WMScanExParam {   // WM_StartScanEx argument
    void* scanBuf;          // +0
    u16 scanBufSize;        // +4
    u16 channelList;        // +6
    u16 maxChannelTime;     // +8
    u8 bssid[6];            // +10
    u16 scanType;           // +16
    u16 ssidLength;         // +18
    u8 ssid[32];            // +20
    u16 ssidMatchLength;    // +52
};
struct WMNativeScanExCommand {   // 60-byte request handed to func_0201ed6c
    u16 command;            // +0  38
    u16 channelList;        // +2
    void* scanBuf;          // +4
    u16 scanBufSize;        // +8
    u16 maxChannelTime;     // +10
    u8 bssid[6];            // +12
    u16 scanType;           // +18
    u16 ssidLength;         // +20
    u8 ssid[32];            // +22
    u16 ssidMatchLength;    // +54
    u16 reserved[2];        // +56
};
// rom: 0x201fbc8 WM_StartScanEx
s32 WM_StartScanEx(void* callback, const void* p)
{
    WMNativeScanExCommand cmd;
    const WMScanExParam* param = (const WMScanExParam*)p;
    s32 result = func_0201ee4c(3, 2, 3, 5);
    if (result) return result;
    if (!func_0201f39c()) return 4;
    if (!param) return 6;
    if (!param->scanBuf) return 6;
    if (param->scanBufSize > 1024) return 6;
    if (param->ssidLength > 32) return 6;
    if (param->scanType != 0 && param->scanType != 1 && param->scanType != 2 && param->scanType != 3) return 6;
    if (param->scanType == 2 || param->scanType == 3) {
        if (param->ssidMatchLength > 32) return 6;
    }
    func_0201ec48(38, callback);
    cmd.command = 38;
    cmd.channelList = param->channelList;
    cmd.scanBuf = param->scanBuf;
    cmd.scanBufSize = param->scanBufSize;
    cmd.maxChannelTime = param->maxChannelTime;
    func_02015d0c(param->bssid, cmd.bssid, 6);
    cmd.scanType = param->scanType;
    cmd.ssidMatchLength = param->ssidMatchLength;
    cmd.ssidLength = param->ssidLength;
    func_02015d0c(param->ssid, cmd.ssid, 32);
    result = func_0201ed6c(&cmd, 60);
    return result ? result : 2;
}
}
#undef func_0201ec48
#undef func_0201ed6c
#undef func_0201f39c

// rom: 0x0201fd2c WM_EndScan
extern "C" s32 WM_EndScan(void* callback)
{
    s32 result = func_0201ee4c(1, 5);
    if (result)
        return result;
    func_0201ec48(11, callback);
    result = func_0201ecc0(11, 0);
    return result ? result : 2;
}

#define func_0201ec48 W5_F2_func_0201ec48
#define func_0201ed6c W5_F2_func_0201ed6c
#define func_0201eddc W5_F2_func_0201eddc
#define func_0201f39c W5_F2_func_0201f39c
extern "C" {
// rom: 0x201fd70 WM_StartConnectEx
extern "C" s32 WM_StartConnectEx(void* callback, void* descriptor, const void* info, u32 powerSave, u16 authentication)
{
    WMNativeConnectCommand command;
    s32 result = func_0201ee4c(1, 2);
    if (result) return result;
    if (!func_0201f39c()) return 4;
    if (!descriptor) return 6;
    func_0201849c(descriptor, *(u16*)descriptor * 2);
    char* work = (char*)func_0201eddc();
    *(u16*)(work + 0x150) = 0;
    *(u32*)(work + 0x14c) = 0;
    func_0201ec48(12, callback);
    command.command = 12;
    command.descriptor = descriptor;
    if (info) func_02015d0c(info, command.info, 24);
    else MI_CpuFill8(command.info, 0, 24);
    command.powerSave = powerSave;
    command.authentication = authentication;
    result = func_0201ed6c(&command, sizeof(command));
    return result ? result : 2;
}
}
#undef func_0201ec48
#undef func_0201ed6c
#undef func_0201eddc
#undef func_0201f39c

#define func_0201ec48 W5_F2_func_0201ec48
#define func_0201eddc W5_F2_func_0201eddc
extern "C" {
// rom: 0x201fe50 WM_Disconnect
extern "C" s32 WM_Disconnect(void* callback, u32 aid)
{
    char* work = (char*)func_0201eddc();
    s32 result = func_0201ee4c(5, 7, 9, 8, 10, 11);
    if (result) return result;
    char* status = *(char**)(work + 4);
    u16 state = *(u16*)status;
    if (state == 7 || state == 9) {
        if (aid < 1 || aid > 15) return 6;
        R1g_CacheRange(status + 0x182, 2);
        if (!(*(u16*)(*(char**)(work + 4) + 0x182) & (1u << aid))) return 7;
    } else {
        if (aid != 0) return 6;
    }
    func_0201ec48(13, callback);
    result = func_0201ecc0(13, 1, 1u << aid);
    return result ? result : 2;
}
}
#undef func_0201ec48
#undef func_0201eddc

#define func_0201ec48 R1E_func_0201ec48
#define func_0201ed6c R1E_func_0201ed6c
#define func_0201eddc R1E_func_0201eddc
#define func_0201ee4c R1E_func_0201ee4c
#define func_0201f49c R1E_func_0201f49c
#define func_0201f50c R1E_func_0201f50c
// 0x0201ff40: the frame submitter.  A chain of early returns on descriptor state
// (6 for busy, 3 for a not-ready channel, 2 for success) then the DMA build.
struct WMNativeStartMPCommand {   // 64-byte request handed to func_0201ed6c
    u16 command;            // +0  14
    u16 reserved02;
    u32 recvBuf;            // +4
    u32 recvBufSize;        // +8  in halfwords
    u32 sendBuf;            // +12
    u32 sendBufSize;        // +16
    u8 param[28];           // +20 cleared
    u8 tmpParam[16];        // +48 copied from the caller
};
// rom: 0x0201ff40 R1e_SubmitFrame
u32 R1e_SubmitFrame(u32 handle, u32 recvBuf, u16 recvBufSize, u32 sendBuf, u16 sendBufSize, const void* tmpParam)
{
    WMNativeStartMPCommand cmd;
    char* status = *(char**)((char*)func_0201eddc() + 4);
    s32 result = func_0201ee4c(2, 7, 8);
    if (result) return result;
    R1g_CacheRange(status + 0x188, 2);
    R1g_CacheRange(status + 0xc6, 2);
    if (*(u16*)(status + 0x188) != 0 && *(u16*)(status + 0xc6) != 1) return 3;
    R1g_CacheRange(status + 12, 4);
    if (*(u32*)(status + 12) == 1) return 3;
    if (recvBufSize & 0x3f) return 6;
    if (sendBufSize & 0x1f) return 6;
    R1g_CacheRange(status + 0x9c, 2);
    if (*(u16*)(status + 0x9c) == 0) {
        if (recvBufSize < (s32)func_0201f50c()) return 6;
        if (sendBufSize < (s32)func_0201f49c()) return 6;
    }
    func_0201ec48(14, (void*)handle);
    func_02015ae4(0, &cmd, 64);
    cmd.command = 14;
    cmd.recvBuf = recvBuf;
    cmd.recvBufSize = recvBufSize / 2;
    cmd.sendBuf = sendBuf;
    cmd.sendBufSize = sendBufSize;
    func_02015ae4(0, cmd.param, 28);
    func_02015af8(tmpParam, cmd.tmpParam, 16);
    result = func_0201ed6c(&cmd, 64);
    return result ? result : 2;
}
#undef func_0201ec48
#undef func_0201ed6c
#undef func_0201eddc
#undef func_0201ee4c
#undef func_0201f49c
#undef func_0201f50c

#undef F
#define F(T, p, o) (*(T*)((char*)(p) + (o)))
// rom: 0x020200c0 WM_StartMPEx
extern "C" int WM_StartMPEx(int callback, int recvBuf, int recvBufSize, int sendBuf, u16 sendBufSize, u16 mpFreq)
{
    u32 buf[4];
    fn_02015ae4(0, buf, 16);
    buf[0] = 3;
    ((u16*)buf)[2] = mpFreq;
    ((u16*)buf)[3] = mpFreq;
    return fn_0201ff40(callback, recvBuf, recvBufSize, sendBuf, sendBufSize, (int)buf);
}

#undef F
#define F(T, p, o) (*(T*)((char*)(p) + (o)))
// rom: 0x02020128 WM_SetMPDataToPortEx
extern "C" int WM_SetMPDataToPortEx(void* callback, void* arg, u16* sendData, u16 size, u16 dest, u16 port, u16 prio)
{
    u16 v = 1;
    char* st = F(char*, fn_0201eddc(), 4);
    int r = fn_0201ee4c(2, 9, 10);
    if (r != 0) return r;
    R1g_CacheRange(st + 0x188, 2);
    if (F(u16, st, 0x188) == 0) {
        R1g_CacheRange(st + 0x182, 2);
        v = F(u16, st, 0x182);
        R1g_CacheRange(st + 0x86, 2);
    }
    if (sendData == 0) return 6;
    if (v == 0) return 7;
    R1g_CacheRange(st + 0x7c, 2);
    if (sendData == F(u16*, st, 0x7c)) return 6;
    if (size > 0x200) return 6;
    if (size == 0) return 6;
    fn_0201849c(sendData, size);
    r = fn_0201ecc0(15, 7, sendData, size, dest, port, prio, callback, arg);
    if (r == 0) r = 2;
    return r;
}

// rom: 0x02020260 WM_EndMP
extern "C" s32 WM_EndMP(void* callback)
{
    char* work = (char*)func_0201eddc();
    s32 result = func_0201ee4c(2, 9, 10);
    if (result) return result;
    R1g_CacheRange(*(char**)(work + 4) + 0xc, 4);
    if (!*(u32*)(*(char**)(work + 4) + 0xc)) return 3;
    func_0201ec48(16, callback);
    result = func_0201ecc0(16, 0);
    return result ? result : 2;
}

#undef F
#define F(T, p, o) (*(T*)((char*)(p) + (o)))
// Starts data sharing on `port`: from then on, each console in aidBitmap gets everyone's dataLength bytes on
// every WM_StepDataSharing. The parent collects the data into sets and sends them; with doubleMode, it has
// two on their way at a time. All of the data together has to fit in WM_DS_DATA_MAX bytes.
extern "C" int WM_StartDataSharing(DS* ds, u16 port, u16 aidBitmap, u16 dataLength, int doubleMode)
{
    u32 connectedAids = 1;
    int result = WMi_CheckStateEx(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (result != WM_ERRCODE_SUCCESS) return result;
    if (ds == 0) return WM_ERRCODE_INVALID_PARAM;
    if (port >= WM_NUM_PORTS) return WM_ERRCODE_INVALID_PARAM;
    if (aidBitmap == 0) return WM_ERRCODE_INVALID_PARAM;
    u32 aid = WM_GetAID();
    if (aid == WM_AID_PARENT) connectedAids = WM_GetConnectedAIDs();
    WmClear(0, ds, WM_DS_INFO_SIZE);
    ds->writeIdx = 0;
    ds->sendIdx = 0;
    ds->readIdx = 0;
    ds->aidBitmap = 0;
    ds->dataLength = dataLength;
    ds->port = port;
    ds->doubleMode = (doubleMode != 0) ? 1 : 0;
    // This console always takes part
    u32 sharingAids = aidBitmap | (u16)(1 << aid);
    ds->aidBitmap = sharingAids;
    u32 aidCount = MATH_CountPopulation(sharingAids);
    ds->dataSetLen = dataLength * aidCount;
    ds->aidCount = aidCount;
    if (ds->dataSetLen > WM_DS_DATA_MAX) {
        ds->aidBitmap = 0;
        return WM_ERRCODE_INVALID_PARAM;
    }
    ds->dataSetLen = ds->dataSetLen + WM_DS_HEADER_SIZE;
    ds->state = WM_DATASHARING_STATE_STARTED;
    if (aid == WM_AID_PARENT) {
        int i;
        for (i = 0; i < WM_DS_RING_SIZE; i++) ds->buf[i][0] = ds->aidBitmap & (connectedAids | WM_AID_PARENT_BIT);
        WM_SetPortCallback(port, (void*)Ds_RecvParent, ds);
        // The first sets go out empty, to get the children sending
        for (i = 0; i < (ds->doubleMode == 1 ? 2 : 1); i++) {
            ds->writeIdx = (ds->writeIdx + 1) & WM_DS_RING_MASK;
            result = WM_SetMPDataToPortEx((void*)Ds_SendDone, ds, ds->buf[i], ds->dataSetLen,
                                          (u16)(ds->aidBitmap & connectedAids), ds->port, 1);
            if (result == WM_ERRCODE_NO_CHILD) {
                ds->seq[i] = WM_DS_SEQ_NONE;
                ds->sendIdx = (ds->sendIdx + 1) & WM_DS_RING_MASK;
            } else if (result != WM_ERRCODE_SUCCESS && result != WM_ERRCODE_OPERATING) {
                ds->state = WM_DATASHARING_STATE_ERROR;
                return WM_ERRCODE_FAILED;
            }
        }
    } else {
        ds->sendIdx = 3;
        WM_SetPortCallback(port, (void*)Ds_RecvChild, ds);
    }
    return WM_ERRCODE_SUCCESS;
}

#undef F
#define F(T, p, o) (*(T*)((char*)(p) + (o)))
// rom: 0x02020518 WM_EndDataSharing
extern "C" int WM_EndDataSharing(DS* ds)
{
    if (ds == 0) return 6;
    if (ds->aidBitmap == 0) return 3;
    fn_0201f3c4(ds->port, 0, 0);
    ds->aidBitmap = 0;
    ds->state = 0;
    return 0;
}

#define func_0201f2e8 W5_F2_func_0201f2e8
#define func_0201f318 W5_F2_func_0201f318
extern "C" {
// Advances data sharing by one step: hands out the next complete set of everyone's data and queues
// this console's own data for a following one. Returns WM_ERRCODE_NO_DATASET when there is no set
// to hand out yet.
int WM_StepDataSharing(DS* ds, const u16* sendData, u16* receiveData)
{
    u32 connectedAids;
    int stepped;
    int sendResult;
    int result = WMi_CheckStateEx(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (result != WM_ERRCODE_SUCCESS) return result;
    if (ds == 0) return WM_ERRCODE_INVALID_PARAM;
    if (sendData == 0) return WM_ERRCODE_INVALID_PARAM;
    if (receiveData == 0) return WM_ERRCODE_INVALID_PARAM;
    u32 aid = WM_GetAID();
    if (aid == WM_AID_PARENT) connectedAids = WM_GetConnectedAIDs();
    u16 state = ds->state;
    if (state == WM_DATASHARING_STATE_ERROR) return WM_ERRCODE_FAILED;
    if (state != WM_DATASHARING_STATE_STARTED && state != WM_DATASHARING_STATE_RETRY_SEND) return WM_ERRCODE_ILLEGAL_STATE;
    result = WM_ERRCODE_NO_DATASET;
    if (aid == WM_AID_PARENT) {
        int excludeParent;
        stepped = 0;
        excludeParent = 0;
        if (state == WM_DATASHARING_STATE_RETRY_SEND) {
            ds->state = WM_DATASHARING_STATE_STARTED;
            int last = (ds->writeIdx + 3) & WM_DS_RING_MASK;
            sendResult = WM_SetMPDataToPortEx((void*)Ds_SendDone, ds, ds->buf[last], ds->dataSetLen,
                                              (u16)(ds->aidBitmap & connectedAids), ds->port, 1);
            if (sendResult == WM_ERRCODE_NO_CHILD) {
                ds->seq[last] = WM_DS_SEQ_NONE;
                ds->sendIdx = (ds->sendIdx + 1) & WM_DS_RING_MASK;
            } else if (sendResult != WM_ERRCODE_SUCCESS && sendResult != WM_ERRCODE_OPERATING) {
                ds->state = WM_DATASHARING_STATE_ERROR;
                return WM_ERRCODE_FAILED;
            }
        }
        // The parent reads back the sets it has finished sending.
        if (ds->readIdx != ds->sendIdx) {
            ds->buf[ds->readIdx][0] |= WM_AID_PARENT_BIT;
            WmCopy(ds->buf[ds->readIdx], receiveData, WM_DS_DATASET_SIZE);
            stepped = 1;
            ds->curSeq = ds->seq[ds->readIdx];
            ds->readIdx = (ds->readIdx + 1) & WM_DS_RING_MASK;
            result = WM_ERRCODE_SUCCESS;
            // Only the parent's own data was missing from the set being filled.
            if (ds->doubleMode == 0 && connectedAids != 0 && ds->buf[ds->writeIdx][0] == WM_AID_PARENT_BIT)
                excludeParent = 1;
            else
                excludeParent = 0;
        }
        WmDataSharingSendDataSet((char*)ds, 0);
        if (stepped) {
            WmDataSharingReceiveData((char*)ds, WM_AID_PARENT, sendData);
            if (ds->doubleMode == 0)
                WmDataSharingSendDataSet((char*)ds, excludeParent);
        }
    } else {
        stepped = 0;
        if (state == WM_DATASHARING_STATE_RETRY_SEND) {
            stepped = 1;
            ds->state = WM_DATASHARING_STATE_STARTED;
        } else if (ds->readIdx != ds->writeIdx) {
            u16* dataSet = ds->buf[ds->readIdx];
            // A set sent without the parent's bit is held back for one step.
            if (!(dataSet[0] & WM_AID_PARENT_BIT)) {
                dataSet[0] |= WM_AID_PARENT_BIT;
            } else {
                WmCopy(dataSet, receiveData, WM_DS_DATASET_SIZE);
                stepped = 1;
                result = WM_ERRCODE_SUCCESS;
                ds->curSeq = ds->seq[ds->readIdx];
                ds->readIdx = (ds->readIdx + 1) & WM_DS_RING_MASK;
            }
        }
        if (stepped) {
            u16* sendBuf = ds->buf[ds->sendIdx];
            WmCopy(sendData, sendBuf + WM_DS_CHILD_SEND_OFS, ds->dataLength);
            sendResult = WM_SetMPDataToPortEx((void*)Ds_SendDone, ds, sendBuf + WM_DS_CHILD_SEND_OFS, ds->dataLength, ds->aidBitmap, ds->port, 1);
            ds->sendIdx = (ds->sendIdx + 1) & WM_DS_RING_MASK;
            if (sendResult != WM_ERRCODE_OPERATING && sendResult != WM_ERRCODE_SUCCESS) {
                ds->state = WM_DATASHARING_STATE_ERROR;
                result = WM_ERRCODE_FAILED;
            }
        }
    }
    return result;
}
// rom: 0x2020894 func_02020894
void func_02020894(void* arg)
{
    u8* cb = (u8*)arg;
    u8* sys = (u8*)func_0201eddc();
    u16 port = *(u16*)(cb + 0xa);
    void* fn = *(void**)(sys + port * 4 + 0xcc);
    u8* ctx = *(u8**)(sys + port * 4 + 0x10c);
    if (fn != (void*)func_0202096c && fn != (void*)func_02020aa0)
        return;
    if (ctx == 0)
        return;
    if (ctx != *(u8**)(cb + 0x20))
        return;
    u32 r = func_0201f2e8();
    u16 err = *(u16*)(cb + 2);
    if (err == 0) {
        if (r != 0)
            return;
        *(u16*)(ctx + *(u16*)(ctx + 0x80a) * 2 + 0x800) = *(u16*)(cb + 0x1a) >> 1;
        *(u16*)(ctx + 0x80a) = (*(u16*)(ctx + 0x80a) + 1) & 3;
    } else if (err == 0xa) {
        if (r != 0)
            *(u16*)(ctx + 0x80a) = (*(u16*)(ctx + 0x80a) + 3) & 3;
        *(u16*)(ctx + 0x81c) = 4;
    } else {
        *(u16*)(ctx + 0x81c) = 5;
    }
}
}
#undef func_0201eddc
#undef func_0201f2e8

extern "C" {
// rom: 0x202096c func_0202096c
void func_0202096c(void* arg)
{
    u8* cb = (u8*)arg;
    char* w = *(char**)(cb + 0x1c);
    if (w == 0)
        return;
    if (*(u16*)(cb + 2) == 0) {
        switch (*(u16*)(cb + 4)) {
        case 0x15:
            func_02020b84(w, *(u16*)(cb + 0x12), *(void**)(cb + 0xc));
            func_02020c54(w, 0);
            break;
        case 7:
            func_02020c54(w, 0);
            break;
        case 9:
        case 0x1a: {
            u32 bit = 1U << *(u16*)(cb + 0x12);
            u32 e = func_02019704();
            u16 idx = *(u16*)(w + 0x808);
            *(u16*)(w + idx * 0x200) &= (u16)~bit;
            if (*(u16*)(w + 0x818) == 1)
                *(u16*)(w + (u16)((idx + 1) & 3) * 0x200) &= (u16)~bit;
            R1h_EnableIrq(e);
            func_02020c54(w, 0);
            if (*(u16*)(w + 0x818) == 1)
                func_02020c54(w, 0);
            break;
        }
        case 0x19:
            break;
        }
    } else {
        *(u16*)(w + 0x81c) = 5;
    }
}
}

#define func_0201f2e8 W5_F2_func_0201f2e8
extern "C" {
// rom: 0x2020aa0 func_02020aa0
extern "C" void func_02020aa0(char* event)
{
    char* work = *(char**)(event + 0x1c);
    if (!work) return;
    if (!*(u16*)(event + 2)) {
    switch (*(u16*)(event + 4)) {
    case 7: case 9: case 25: case 26: return;
    case 21: {
        u32 size;
        u16 bitmap;
        char* buffer;
        buffer = *(char**)(event + 0xc);
        size = *(u16*)(event + 0x10);
        bitmap = *(u16*)buffer;
        u32 aid = func_0201f2e8();
        if (size != *(u16*)(work + 0x814) && size > 512) size = 512;
        if (size < 4) return;
        if (!(bitmap & (1u << aid))) return;
        func_02015ac8(buffer, work + (*(u16*)(work + 0x808) << 9), size);
        *(u16*)(work + 0x800 + *(u16*)(work + 0x808) * 2) = *(u16*)(event + 0x1a) >> 1;
        *(u16*)(work + 0x808) = (*(u16*)(work + 0x808) + 1) & 3;
        return;
    }
    default: return;
    }
    } else { *(u16*)(work + 0x81c) = 5; }
}
}
#undef func_0201f2e8

#define func_02020df8 W5_F2_func_02020df8
extern "C" {
// rom: 0x2020b84 func_02020b84
extern "C" void func_02020b84(char* work, u32 aid, const void* source)
{
    u16 bit = 1u << aid;
    u32 bitmap = *(u16*)(work + 0x80e);
    if (!(bitmap & bit)) return;
    u32 index = *(u16*)(work + 0x808);
    if (!(*(u16*)(work + (index << 9)) & bit)) {
        if (*(u16*)(work + 0x818) != 1) return;
        index = (index + 1) & 3;
        if (!(*(u16*)(work + (index << 9)) & bit)) return;
    }
    void* buffer = func_02020df8(work, bitmap, (char*)(((u16*)work) + (index << 8) + 2), aid);
    if (source) func_02015ac8(source, buffer, *(u16*)(work + 0x810));
    else MIi_CpuClear16(0, buffer, *(u16*)(work + 0x810));
    u32 irq = func_02019704();
    index <<= 9;
    *(u16*)(work + index) &= ~bit;
    *(u16*)((work + 2) + index) |= bit;
    R1h_EnableIrq(irq);
}
}
#undef func_02020df8

#define func_0201f318 W5_F2_func_0201f318
extern "C" {
// rom: 0x2020c54 func_02020c54
extern "C" void func_02020c54(char* work, u32 excludeHost)
{
    u32 irq = func_02019704();
    if (!*(u16*)(work + (*(u16*)(work + 0x808) << 9))) {
    u16 connected = func_0201f318();
    u16 index = *(u16*)(work + 0x808);
    u16 next = (index + 1) & 3;
    u32 clearIndex;
    if (*(u16*)(work + 0x818) == 1) clearIndex = (next + 1) & 3;
    else clearIndex = next;
    MIi_CpuClear16(0, (char*)(((u16*)work) + (clearIndex << 8)), 512);
    *(u16*)(work + (clearIndex << 9)) = *(u16*)(work + 0x80e) & (connected | 1);
    *(u16*)(work + 0x808) = next;
    *(u16*)(work + (index << 9)) = *(u16*)(work + 0x80e);
    if (excludeHost == 1) *(u16*)(work + (index << 9)) &= 0xfffe;
    R1h_EnableIrq(irq);
    s32 result = func_02020128(func_02020894, work, (char*)(((u16*)work) + (index << 8)), *(u16*)(work + 0x814), (u16)(*(u16*)(work + 0x80e) & connected), *(u16*)(work + 0x816), 1);
    if (result == 7) {
        *(u16*)(work + 0x800 + index * 2) = 0xffff;
        *(u16*)(work + 0x80a) = (*(u16*)(work + 0x80a) + 1) & 3;
        return;
    }
    if (result != 0 && result != 2) *(u16*)(work + 0x81c) = 5;
    return;
    }
    R1h_EnableIrq(irq);
}
}
#undef func_0201f318

#undef F
#define F(T, p, o) (*(T*)((u8*)(p) + (o)))
// rom: 0x02020da4 WM_GetSharedDataAddress
extern "C" u16* WM_GetSharedDataAddress(WMDataSharingInfo* dsInfo, WMDataSet* receiveData, u16 aid)
{
    u16 aidBitmap;
    u16 receivedBitmap;
    u32 aidBit = 1 << aid;

    if (dsInfo == 0)
        return 0;
    if (receiveData == 0)
        return 0;
    aidBitmap = receiveData->aidBitmap;
    receivedBitmap = receiveData->receivedBitmap;
    if (!(aidBitmap & aidBit))
        return 0;
    if (!(receivedBitmap & aidBit))
        return 0;
    return WMi_GetSharedDataAddress(dsInfo, aidBitmap, receiveData->data, aid);
}

// rom: 0x02020df8 func_02020df8
extern "C" void* func_02020df8(char* work, u32 bitmap, char* buffer, u32 aid)
{
    u32 index = func_02015528(bitmap & ((1u << aid) - 1));
    return buffer + *(u16*)(work + 0x810) * index;
}

#define func_0201ec48 W5_F2_func_0201ec48
extern "C" {
// rom: 0x2020e28 WM_SetGameInfo
extern "C" s32 WM_SetGameInfo(void* callback, const void* info, u32 size, u32 groupId, u16 entryId, u8 attributes)
{
    s32 result = func_0201ee4c(2, 7, 9);
    if (result) return result;
    if (!info) return 6;
    if (size > 0x70) return 6;
    void* staging = (void*)REGW(0x0212c420, 0x0212c400, 0x0212c4e0);
    func_02015ac8(info, staging, size);
    func_0201849c(staging, size);
    func_0201ec48(24, callback);
    result = func_0201ecc0(24, 5, staging, size, groupId, entryId, attributes);
    return result ? result : 2;
}
}
#undef func_0201ec48

#define func_0201ec48 W5_F2_func_0201ec48
#define func_0201ed6c W5_F2_func_0201ed6c
#define func_0201eddc W5_F2_func_0201eddc
extern "C" {
// rom: 0x2020eec WM_MeasureChannel
extern "C" s32 WM_MeasureChannel(void* callback, u16 ccaMode, u16 edThreshold, u16 channel, u16 measureTime)
{
    u16 command[5];
    func_0201eddc();
    s32 result = func_0201ee4c(1, 2);
    if (result) return result;
    func_0201ec48(30, callback);
    command[0] = 30;
    command[1] = ccaMode;
    command[2] = edThreshold;
    command[3] = channel;
    command[4] = measureTime;
    result = func_0201ed6c(command, sizeof(command));
    return result ? result : 2;
}
}
#undef func_0201ec48
#undef func_0201ed6c
#undef func_0201eddc

// rom: 0x02020f68 WM_SetEntry
extern "C" s32 WM_SetEntry(void* callback, s32 enable)
{
    s32 result = func_0201ee4c(2, 7, 9);
    if (result)
        return result;
    func_0201ec48(0x21, callback);
    result = func_0201ecc0(0x21, 1, enable);
    return result ? result : 2;
}
