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
extern "C" void _Z13R1h_EnableIrqj(...);
extern "C" u32 _Z13func_02019704v(...);
extern "C" void _Z14R1g_CacheRangejj(void*, u32);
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
extern "C" u32 func_02019704(...);
extern "C" void MIi_CpuClear16(...);

extern "C" const u16* data_020dfbf0;                  // -> sjis->unicode table
extern "C" const u8* data_020dfbec[];                  // -> unicode->sjis byte pairs
extern "C" void func_0201a16c(...);
extern "C" void func_02018130(...);
extern "C" void func_02017ffc(...);
extern "C" void func_02018480(...);
extern "C" void func_0201849c(...);
extern "C" u32 func_0201f2e8(void);
extern "C" void func_02019848(...);
extern "C" s32 func_0201ed6c(...);
extern "C" void func_0201ec48(unsigned int id, void* callback);
extern "C" void func_02019718(...);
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
void WM_StepDataSharing(void);
void func_02020894(void* arg);
void func_0202096c(void* arg);
void func_02020aa0(char* event);
void func_02020b84(char*, u32, const void*);
void func_02020c54(char*, u32);
s32 WM_SetGameInfo(void* callback, const void* info, u32 size, u32 groupId, u16 entryId, u8 attributes);
s32 WM_MeasureChannel(void* callback, u16 ccaMode, u16 edThreshold, u16 channel, u16 measureTime);
void func_02021a94(void);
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
void WM_StepDataSharing(void);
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

extern "C" u32 func_02019704(...);

extern "C" void func_02019718(...);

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

EXTERN_C_DECL u32 func_02019704(...);
EXTERN_C_DECL void* func_0201eddc(void);
EXTERN_C_DECL int func_0201edec(void);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0200f69c(...);
EXTERN_C_DECL s32 func_0201ecc0(...);
EXTERN_C_DECL void func_02018480(...);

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

EXTERN_C_DECL u32 func_02019704(...);
EXTERN_C_DECL void func_0201aff8(...);

EXTERN_C_DECL void func_02019718(...);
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
#define func_02019704 R1C_func_02019704
#define func_02019718 R1C_func_02019718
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

EXTERN_C_DECL int func_02019704();
EXTERN_C_DECL int func_02019718();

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
#undef func_02019704
#undef func_02019718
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
void func_02021a94(u32, u32, int);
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
// rom: 0x201e4c4 func_0201e4c4
s32 func_0201e4c4(u16* dst, int* dst_len, const char* src, int* src_len, s32 (*callback)(u16*, int*, const char*, int*))
{
    s32 result = 0;
    int src_pos, dst_pos, src_max, dst_max;
    int i;
    if (src == 0) return 2;
    src_pos = 0;
    dst_pos = 0;
    src_max = (src_len && *src_len >= 0) ? *src_len : 0x7fffffff;
    dst_max = (dst && dst_len && *dst_len >= 0) ? *dst_len : 0x7fffffff;
    while (dst_pos < dst_max && src_pos < src_max) {
        u16 buf[4];
        int len = 0;
        int used;
        char ch = src[src_pos];
        u32 c = ch & 0xff;
        if (c == 0) break;
        if (c <= 0x7e) {
            buf[0] = c;
            used = 1;
            len = 1;
        } else if (c >= 0xa1 && c <= 0xdf) {
            buf[0] = c + 0xfec0;
            used = 1;
            len = 1;
        } else {
            int ok = 0;
            if ((u32)(((u8)ch ^ 0x20) - 0xa1) < 0x3c && src[src_pos + 1] != 0x7f && (u8)(src[src_pos + 1] - 0x40) <= 0xbc)
                ok = 1;
            if (ok) {
                used = 2;
                if (src_pos + 2 <= src_max) {
                    u32 t = (u8)src[src_pos + 1];
                    buf[0] = data_020dfbf0[(c - ((c >= 0xe0 ? 0x40 : 0) + 0x81)) * 0xc0 + t - 0x40];
                    len = (buf[0] != 0) ? 1 : 0;
                }
            }
        }
        if (len == 0) {
            if (callback == 0) {
                result = 3;
            } else {
                used = src_max - src_pos;
                len = 4;
                result = callback(buf, &len, &src[src_pos], &used);
            }
            if (result != 0) break;
        }
        if (src_pos + used > src_max || dst_pos + len > dst_max) break;
        if (dst) {
            for (i = 0; i < len; i++) {
                u8* d = (u8*)&dst[dst_pos + i];
                u16 v = buf[i];
                d[0] = v;
                d[1] = v >> 8;
            }
        }
        dst_pos += len;
        src_pos += used;
    }
    if (src_len) *src_len = src_pos;
    if (dst_len) *dst_len = dst_pos;
    return result;
}
}

extern "C" {
// rom: 0x201e6f8 func_0201e6f8
s32 func_0201e6f8(char* dst, int* dst_len, const u16* src, int* src_len, s32 (*callback)(char*, int*, const u16*, int*))
{
    s32 result = 0;
    int src_pos, dst_pos, src_max, dst_max;
    u32 code;
    int i;
    if (src == 0) return 2;
    src_pos = 0;
    dst_pos = 0;
    src_max = (src_len && *src_len >= 0) ? *src_len : 0x7fffffff;
    dst_max = (dst && dst_len && *dst_len >= 0) ? *dst_len : 0x7fffffff;
    while (dst_pos < dst_max && src_pos < src_max) {
        char buf[4];
        int len = 0;
        int used = 1;
        const u8* s = (const u8*)&src[src_pos];
        code = (u16)(s[0] | (s[1] << 8));
        if (code == 0) break;
        if (code >= 0xe000 && code < 0xf8ff) {
            u32 off = code - 0xe000;
            u32 hi = off / 188;
            u32 lo = off - hi * 188;
            buf[0] = hi + 0xf0;
            lo += (lo < 0x3f) ? 0x40 : 0x41;
            buf[1] = lo;
            len = 2;
        } else {
            u32 base = 0;
            for (i = 0; i < 5; i++) {
                int d = code - data_020cd658[i].begin;
                if (d < 0) break;
                if (d < data_020cd658[i].count) {
                    d = base + d;
                    buf[0] = data_020dfbec[0][d * 2];
                    if (buf[0] == 0) break;
                    buf[1] = data_020dfbec[0][d * 2 + 1];
                    len = (buf[1] != 0) ? 2 : 1;
                    break;
                }
                base += data_020cd658[i].count;
            }
        }
        if (len == 0) {
            if (callback == 0) {
                result = 3;
            } else {
                used = src_max - src_pos;
                len = 4;
                result = callback(buf, &len, &src[src_pos], &used);
            }
            if (result != 0) break;
        }
        if (src_pos + used > src_max || dst_pos + len > dst_max) break;
        if (dst) {
            for (i = 0; i < len; i++) dst[(u32)(dst_pos + i)] = buf[i];
        }
        dst_pos += len;
        src_pos += used;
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
s32 func_0201e974(void* buf, u32 dmaNo, u32 size)
{
    u32 irq = func_02019704();
    int i;
    int j;
    if (func_02020fbc() != 3) {
        func_02019718(irq);
        return 3;
    }
    if (*(u16*)&R1h_WmB960.f0 != 0) {
        func_02019718(irq);
        return 3;
    }
    if (buf == 0) {
        func_02019718(irq);
        return 6;
    }
    if (func_02018bec(buf) || func_02018bd0(buf)) {
        func_02019718(irq);
        return 6;
    }
    if (dmaNo > 3) {
        func_02019718(irq);
        return 6;
    }
    if ((u32)buf & 0x1f) {
        func_02019718(irq);
        return 6;
    }
    func_0201a064();
    if (!func_0201a1b8(10, 1)) {
        func_02019718(irq);
        return 4;
    }
    func_02018480(buf, size);
    func_02015588(dmaNo, buf, 0, size, 1);
    R1h_WmB960.f4 = (u32)buf;
    ((WmWork*)buf)->f0 = (u32)buf + 0x200;
    ((WmWork*)R1h_WmB960.f4)->status = (u16*)(((WmWork*)R1h_WmB960.f4)->f0 + 0x300);
    ((WmWork*)R1h_WmB960.f4)->fc = (u32)((WmWork*)R1h_WmB960.f4)->status + 0x800;
    ((WmWork*)R1h_WmB960.f4)->fifoBuf = (void*)(((WmWork*)R1h_WmB960.f4)->fc + 0x100);
    func_0201f2c4();
    ((WmWork*)R1h_WmB960.f4)->dmaNo = dmaNo;
    ((WmWork*)R1h_WmB960.f4)->connMask = 0;
    ((WmWork*)R1h_WmB960.f4)->f150 = 0;
    for (i = 0; i < 16; i++) {
        ((WmWork*)R1h_WmB960.f4)->portCb[i] = 0;
        ((WmWork*)R1h_WmB960.f4)->portArg[i] = 0;
    }
    func_02017fd4(data_0212b978, data_0212b998, 10);
    for (j = 0; j < 10; j++) {
        data_0212ba20[j][0] = 0x8000;
        func_0201849c(data_0212ba20[j], 2);
        func_02017ffc(data_0212b978, data_0212ba20[j], 1);
    }
    func_0201a16c(10, func_0201eedc);
    *(u16*)&R1h_WmB960.f0 = 1;
    func_02019718(irq);
    return 0;
}
#pragma optimization_level reset
}

// rom: 0x0201ebd8 func_0201ebd8
extern "C" s32 func_0201ebd8(void)
{
    u32 irq = _Z13func_02019704v();
    if (func_0201edec()) {
        _Z13R1h_EnableIrqj(irq);
        return 3;
    }
    s32 result = func_0201ee4c(1, 0);
    if (result) return result;
    R1h_Wm2c4();
    _Z12R1b_SetBlendjj(10, 0);
    R1h_WmB960.f4 = 0;
    *(u16*)&R1h_WmB960.f0 = 0;
    _Z13R1h_EnableIrqj(irq);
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
    func_02018480(buffer, 2);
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
    _Z14R1g_CacheRangejj(*(void**)(R1h_WmB960.f4 + 4), 2);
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
    func_02018480(*(void**)(*(char**)(work + 4) + 4), 2);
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
// ARM7 -> ARM9 FIFO receive handler: command results (cmd < 0x2c) go to the per-command callback,
// indications 0x80..0x82 to the indication/port callbacks; the buffer is handed back with bit 15 set.
void func_0201eedc(u32 tag, u32 data, int err)
{
    WmWork* w = (WmWork*)R1h_WmB960.f4;
    if (err) return;
    func_02018480(w->fifoBuf, 0x100);
    if (w->f16 == 0) func_02018480(w->status, 0x800);
    if ((void*)data != w->fifoBuf) func_02018480((void*)data, 0x100);
    if (WM_MSG(data)->cmd >= 0x2c) {
        if (WM_MSG(data)->cmd == 0x80) {
            if (WM_MSG(data)->result == 0x13) func_02019dd4();
            if (w->indCb) w->indCb((void*)data);
        } else if (WM_MSG(data)->cmd == 0x82) {
            if (w->portCb[WM_MSG(data)->port]) {
                WM_MSG(data)->arg = w->portArg[WM_MSG(data)->port];
                WM_MSG(data)->connMask = w->connMask;
                func_02018480(WM_MSG(data)->data, w->status[0x39]);
                w->portCb[WM_MSG(data)->port]((void*)data);
            }
        } else if (WM_MSG(data)->cmd == 0x81) {
            WM_MSG(data)->cmd = 0xf;
            if (WM_MSG(data)->arg) ((void (*)(void*))WM_MSG(data)->arg)((void*)data);
        }
    } else {
        if (WM_MSG(data)->cmd == 0xe) {
            if ((WM_MSG(data)->state == 11 || WM_MSG(data)->state == 12) && WM_MSG(data)->result == 0)
                func_02018480(WM_MSG(data)->data, w->status[0x39]);
        }
        if (((WM_MSG(data)->cmd == 4 || WM_MSG(data)->cmd == 2) && WM_MSG(data)->result == 0)
            || ((WM_MSG(data)->cmd == 3 || WM_MSG(data)->cmd == 0) && WM_MSG(data)->result != 0))
            func_0201f37c();
        if (WM_MSG(data)->cmd == 2 && WM_MSG(data)->result == 0) {
            void (*cb)(void*) = w->cmdCb[WM_MSG(data)->cmd];
            func_0201ebd8();
            if (cb) cb((void*)data);
            return;
        }
        if (w->cmdCb[WM_MSG(data)->cmd]) {
            w->cmdCb[WM_MSG(data)->cmd]((void*)data);
            if (*(u16*)&R1h_WmB960.f0 == 0) return;
        }
        if (WM_MSG(data)->cmd == 8 || WM_MSG(data)->cmd == 0xc) {
            u16 f3c;
            u8* mac;
            u16 state, w42, aid, f20;
            u8* info;
            u16 w40;
            if (WM_MSG(data)->cmd == 8) {
                mac = (u8*)data + 0xa;
                state = *(u16*)(data + 0x8);
                aid = *(u16*)(data + 0x10);
                f3c = *(u16*)(data + 0x12);
                info = (u8*)data + 0x14;
                f20 = 0;
                w40 = *(u16*)(data + 0x2c);
                w42 = *(u16*)(data + 0x2e);
            } else if (WM_MSG(data)->cmd == 0xc) {
                state = *(u16*)(data + 0x8);
                f20 = *(u16*)(data + 0xa);
                f3c = *(u16*)(data + 0xc);
                aid = 0;
                info = 0;
                mac = (u8*)data + 0x10;
                w40 = *(u16*)(data + 0x16);
                w42 = *(u16*)(data + 0x18);
            }
            if (state == 7 || state == 9 || state == 0x1a) {
                u16 i;
                if (state == 7) w->connMask |= 1 << aid;
                else w->connMask &= ~(1 << aid);
                w->f150 = f20;
                MI_CpuFill8(&R1h_WmB9C0, 0, sizeof(WmPortMsg));
                R1h_WmB9C0.cmd = 0x82;
                R1h_WmB9C0.result = 0;
                R1h_WmB9C0.state = state;
                R1h_WmB9C0.data = 0;
                R1h_WmB9C0.fc = 0;
                R1h_WmB9C0.f10 = 0;
                R1h_WmB9C0.aid = aid;
                R1h_WmB9C0.f20 = f20;
                R1h_WmB9C0.connMask = w->connMask;
                R1h_WmB9C0.f1a = 0xffff;
                R1h_WmB9C0.f3c = f3c;
                func_02015d0c(mac, R1h_WmB9C0.mac, 6);
                if (info) func_02015ac8(info, R1h_WmB9C0.info, 0x18);
                else MIi_CpuClear16(0, R1h_WmB9C0.info, 0x18);
                R1h_WmB9C0.f40 = f20 == 0 ? w40 : w42;
                R1h_WmB9C0.f42 = f20 == 0 ? w42 : w40;
                for (i = 0; i < 16; i++) {
                    R1h_WmB9C0.port = i;
                    if (w->portCb[i]) {
                        R1h_WmB9C0.arg = w->portArg[i];
                        w->portCb[i](&R1h_WmB9C0);
                    }
                }
            }
        }
    }
    func_02018480(w->fifoBuf, 0x100);
    func_0201f2c4();
    if ((void*)data == w->fifoBuf) return;
    WM_MSG(data)->cmd |= 0x8000;
    func_0201849c((void*)data, 0x100);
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
{u32 irq = _Z13func_02019704v(); u32 p = R1h_WmB960.f4; u32 result = p ? *(u16*)(p + 0x150) : 0; _Z13R1h_EnableIrqj(irq); return result;}

// rom: 0x0201f318 func_0201f318
extern "C" u16 func_0201f318(void)
{u32 irq = _Z13func_02019704v(); u32 p = R1h_WmB960.f4; u32 result = p ? *(u32*)(p + 0x14c) : 0; _Z13R1h_EnableIrqj(irq); return result;}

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
    if (result) { func_02019718(irq); return result; }
    char* work = (char*)func_0201eddc();
    *(void (**)(WMNativePortCallback*))(work + 0xcc + port * 4) = callback;
    *(void**)(work + 0x10c + port * 4) = argument;
    if (callback) {
        packet.ssidSize = func_0201f318();
        packet.connectedAid = func_0201f2e8();
        callback(&packet);
    }
    func_02019718(irq);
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
    _Z14R1g_CacheRangejj(*(char**)(work + 4) + 0xc, 4);
    char* status = *(char**)(work + 4);
    if (*(u32*)(status + 0xc) == 1) return 0;
    _Z14R1g_CacheRangejj(status + 0x3c, 4);
    return (*(u16*)(*(char**)(work + 4) + 0x3c) + 31) & ~31;
}

#define func_0201eddc W5_F2_func_0201eddc
extern "C" {
// rom: 0x201f50c func_0201f50c
extern "C" u32 func_0201f50c(void)
{
    char* work = (char*)func_0201eddc();
    if (func_0201ee4c(2, 7, 8)) return 0;
    func_02018480(*(char**)(work + 4) + 0xc, 4);
    char* status = *(char**)(work + 4);
    if (*(u32*)(status + 0xc) == 1) return 0;
    func_02018480(status + 0x188, 2);
    status = *(char**)(work + 4);
    int parent = 1;
    if (*(u16*)(status + 0x188)) parent = 0;
    func_02018480(status + 0x3e, 2);
    u32 childSize = *(u16*)(*(char**)(work + 4) + 0x3e);
    if (parent != 1) return ((childSize + 0x51) & ~31) << 1;
    func_02018480(*(char**)(work + 4) + 0xf8, 2);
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
    func_02018480(*(void**)(work + 4), 2);
    char* status = *(char**)(work + 4);
    switch (*(u16*)status) {
    case 9:
        func_02018480(status + 0x182, 2);
        status = *(char**)(work + 4);
        if (!*(u16*)(status + 0x182)) return 0;
    case 10:
    case 11:
        func_02018480(status + 0xbc, 2);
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
        func_02018480(status + 0x182, 2);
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
    func_02018480(status + 0x188, 2);
    func_02018480(status + 0xc6, 2);
    if (*(u16*)(status + 0x188) != 0 && *(u16*)(status + 0xc6) != 1) return 3;
    func_02018480(status + 12, 4);
    if (*(u32*)(status + 12) == 1) return 3;
    if (recvBufSize & 0x3f) return 6;
    if (sendBufSize & 0x1f) return 6;
    func_02018480(status + 0x9c, 2);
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
    fn_02018480(st + 0x188, 2);
    if (F(u16, st, 0x188) == 0) {
        fn_02018480(st + 0x182, 2);
        v = F(u16, st, 0x182);
        fn_02018480(st + 0x86, 2);
    }
    if (sendData == 0) return 6;
    if (v == 0) return 7;
    fn_02018480(st + 0x7c, 2);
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
    _Z14R1g_CacheRangejj(*(char**)(work + 4) + 0xc, 4);
    if (!*(u32*)(*(char**)(work + 4) + 0xc)) return 3;
    func_0201ec48(16, callback);
    result = func_0201ecc0(16, 0);
    return result ? result : 2;
}

#undef F
#define F(T, p, o) (*(T*)((char*)(p) + (o)))
// rom: 0x020202d8 WM_StartDataSharing
extern "C" int WM_StartDataSharing(DS* ds, u16 port, u16 aidBitmap, u16 dataLength, int doubleMode)
{
    u32 mine = 1;
    int r = fn_0201ee4c(2, 9, 10);
    if (r != 0) return r;
    if (ds == 0) return 6;
    if (port >= 16) return 6;
    if (aidBitmap == 0) return 6;
    u32 aid = fn_0201f2e8();
    if (aid == 0) mine = fn_0201f318();
    fn_02015b10(0, ds, 0x820);
    ds->writeIdx = 0;
    ds->sendIdx = 0;
    ds->readIdx = 0;
    ds->aidBitmap = 0;
    ds->dataLength = dataLength;
    ds->port = port;
    ds->doubleMode = (doubleMode != 0) ? 1 : 0;
    u32 bm = aidBitmap | (u16)(1 << aid);
    ds->aidBitmap = bm;
    u32 n = fn_02015528(bm);
    ds->dataSetLen = dataLength * n;
    ds->aidCount = n;
    if (ds->dataSetLen > 508) {
        ds->aidBitmap = 0;
        return 6;
    }
    ds->dataSetLen = ds->dataSetLen + 4;
    ds->state = 1;
    if (aid == 0) {
        int i;
        for (i = 0; i < 4; i++) ds->buf[i][0] = ds->aidBitmap & (mine | 1);
        fn_0201f3c4(port, (void*)Ds_RecvParent, ds);
        for (i = 0; i < (ds->doubleMode == 1 ? 2 : 1); i++) {
            ds->writeIdx = (ds->writeIdx + 1) & 3;
            r = WM_SetMPDataToPortEx((void*)Ds_SendDone, ds, ds->buf[i], ds->dataSetLen,
                                     (u16)(ds->aidBitmap & mine), ds->port, 1);
            if (r == 7) {
                ds->seq[i] = 0xffff;
                ds->sendIdx = (ds->sendIdx + 1) & 3;
            } else if (r != 0 && r != 2) {
                ds->state = 5;
                return 1;
            }
        }
    } else {
        ds->sendIdx = 3;
        fn_0201f3c4(port, (void*)Ds_RecvChild, ds);
    }
    return 0;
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
// rom: 0x2020564 WM_StepDataSharing
asm void WM_StepDataSharing(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov r10, r0
    mov sb, r1
    mov r8, r2
    mov r0, #2
    mov r1, #9
    mov r2, #0xa
    mov r5, #0
    mov r11, #1
    bl func_0201ee4c
    cmp r0, #0
    addne sp, sp, #0x10
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r10, #0
    addeq sp, sp, #0x10
    moveq r0, #6
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp sb, #0
    addeq sp, sp, #0x10
    moveq r0, #6
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r8, #0
    addeq sp, sp, #0x10
    moveq r0, #6
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    bl func_0201f2e8
    movs r6, r0
    bne _L20205e0
    bl func_0201f318
    mov r4, r0
_L20205e0:
    add r0, r10, #0x800
    ldrh r0, [r0, #0x1c]
    cmp r0, #5
    addeq sp, sp, #0x10
    moveq r0, #1
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r0, #1
    cmpne r0, #4
    addne sp, sp, #0x10
    movne r0, #3
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r6, #0
    mov r7, #5
    bne _L2020798
    mov r5, #0
    str r5, [sp, #0xc]
    cmp r0, #4
    bne _L20206b8
    add r2, r10, #0x800
    ldrh r1, [r2, #0xe]
    ldrh r0, [r2, #8]
    strh r11, [r2, #0x1c]
    and r1, r1, r4
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    str r1, [sp]
    ldrh r1, [r2, #0x16]
    add r0, r0, #3
    and r6, r0, #3
    stmib sp, {r1, r11}
    ldrh r3, [r2, #0x14]
    ldr r0, =func_02020894
    mov r1, r10
    add r2, r10, r6, lsl #9
    bl func_02020128
    cmp r0, #7
    bne _L202069c
    add r0, r10, r6, lsl #1
    rsb r1, r11, #0x10000
    add r0, r0, #0x800
    strh r1, [r0]
    add r0, r10, #0x800
    ldrh r1, [r0, #0xa]
    add r1, r1, #1
    and r1, r1, #3
    strh r1, [r0, #0xa]
    b _L20206b8
_L202069c:
    cmp r0, #0
    cmpne r0, #2
    addne r1, r10, #0x800
    addne sp, sp, #0x10
    movne r0, r11
    strneh r7, [r1, #0x1c]
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20206b8:
    add r0, r10, #0x800
    ldrh r2, [r0, #0xc]
    ldrh r1, [r0, #0xa]
    cmp r2, r1
    beq _L2020750
    mov r5, r2, lsl #9
    ldrh r3, [r10, r5]
    mov r1, r8
    mov r2, #0x200
    orr r3, r3, #1
    strh r3, [r10, r5]
    ldrh r0, [r0, #0xc]
    add r0, r10, r0, lsl #9
    bl func_02015ac8
    add r1, r10, #0x800
    ldrh r6, [r1, #0xc]
    ldrh r2, [r1, #0x18]
    mov r5, #1
    add r0, r10, r6, lsl #1
    add r0, r0, #0x800
    ldrh r3, [r0]
    add r0, r6, #1
    and r0, r0, #3
    strh r3, [r1, #0x1a]
    strh r0, [r1, #0xc]
    cmp r2, #0
    mov r7, #0
    bne _L2020748
    cmp r4, #0
    beq _L2020748
    ldrh r0, [r1, #8]
    mov r0, r0, lsl #9
    ldrh r0, [r10, r0]
    cmp r0, #1
    streq r5, [sp, #0xc]
    beq _L2020750
_L2020748:
    mov r0, #0
    str r0, [sp, #0xc]
_L2020750:
    mov r4, #0
    mov r0, r10
    mov r1, r4
    bl func_02020c54
    cmp r5, #0
    beq _L2020884
    mov r0, r10
    mov r1, r4
    mov r2, sb
    bl func_02020b84
    add r0, r10, #0x800
    ldrh r0, [r0, #0x18]
    cmp r0, #0
    bne _L2020884
    ldr r1, [sp, #0xc]
    mov r0, r10
    bl func_02020c54
    b _L2020884
_L2020798:
    cmp r0, #4
    add r0, r10, #0x800
    moveq r5, #1
    streqh r5, [r0, #0x1c]
    beq _L2020810
    ldrh r1, [r0, #0xc]
    ldrh r0, [r0, #8]
    cmp r1, r0
    beq _L2020810
    mov r2, r1, lsl #9
    ldrh r0, [r10, r2]
    tst r0, #1
    orreq r0, r0, #1
    streqh r0, [r10, r2]
    beq _L2020810
    mov r1, r8
    add r0, r10, r2
    mov r2, #0x200
    bl func_02015ac8
    add r1, r10, #0x800
    ldrh r3, [r1, #0xc]
    mov r7, r5
    mov r5, #1
    add r0, r10, r3, lsl #1
    add r0, r0, #0x800
    ldrh r2, [r0]
    add r0, r3, #1
    and r0, r0, #3
    strh r2, [r1, #0x1a]
    strh r0, [r1, #0xc]
_L2020810:
    cmp r5, #0
    beq _L2020884
    add r0, r10, #0x800
    ldrh r1, [r0, #0xa]
    ldrh r2, [r0, #0x10]
    mov r0, sb
    add r5, r10, r1, lsl #9
    add r1, r5, #0x20
    bl func_02015ac8
    add r3, r10, #0x800
    ldrh r1, [r3, #0xe]
    ldr r0, =func_02020894
    add r2, r5, #0x20
    str r1, [sp]
    ldrh r4, [r3, #0x16]
    mov r1, r10
    stmib sp, {r4, r11}
    ldrh r3, [r3, #0x10]
    bl func_02020128
    add r1, r10, #0x800
    ldrh r2, [r1, #0xa]
    cmp r0, #2
    cmpne r0, #0
    add r2, r2, #1
    and r2, r2, #3
    movne r0, #5
    strh r2, [r1, #0xa]
    movne r7, r11
    strneh r0, [r1, #0x1c]
_L2020884:
    mov r0, r7
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
}
#undef func_0201f2e8
#undef func_0201f318

#define func_0201eddc W5_F2_func_0201eddc
#define func_0201f2e8 W5_F2_func_0201f2e8
extern "C" {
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
            func_02019718(e);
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
    func_02019718(irq);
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
    func_02019718(irq);
    s32 result = func_02020128(func_02020894, work, (char*)(((u16*)work) + (index << 8)), *(u16*)(work + 0x814), (u16)(*(u16*)(work + 0x80e) & connected), *(u16*)(work + 0x816), 1);
    if (result == 7) {
        *(u16*)(work + 0x800 + index * 2) = 0xffff;
        *(u16*)(work + 0x80a) = (*(u16*)(work + 0x80a) + 1) & 3;
        return;
    }
    if (result != 0 && result != 2) *(u16*)(work + 0x81c) = 5;
    return;
    }
    func_02019718(irq);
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
