// Shared declarations for src/regions/regiona7.cpp (cluster 0x0205069c-0x020531c8).
#pragma once
#include "../slot50.h"
#include "regiona7_intro.h"

struct WirelessAdvert {
    unsigned short name[8];
    union {
        struct {
            unsigned int kind:2;
            unsigned int flag2:1, flag1:1, flag200:1, flag400:1;
            unsigned int flag1000:1;
            unsigned int attr2:2, attr0:2, attr4:2, value:10, mode:7, reserved:2;
        };
                  unsigned int packed;
    };
    unsigned int extra;
};
struct WirelessVideoView {
    unsigned char pad[0x24];
    unsigned int heldFrames;
};

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile u8 vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define EXTERN_C_DECL extern "C"
#define NODE(p) (*(u32*)((u8*)(p) + 0x28))
// The +0x0C word of the video record is used both as a pointer and as one counter byte.
#define CTR(o) (*(vu8*)((u8*)(o) + 0x0c))
#define CAM_OFF(field) ((int)&((Cam*)0)->field)

struct Point2 { u16 x, y; };


// The display-control / camera / sprite record.  Every function in the cluster pokes this same
// blob through one of its shifted views (0x0212C5AC, 0x021349C0, 0x0212C648, the 0x94-stride
// table at 0x0212CEB0), so one layout covers them all.  Offsets are the ones the ROM uses.
struct Cam {
    // +0x00
    u8  state;        // +0x00  state-machine phase
    u8  f1;           // +0x01
    u8  f2;           // +0x02
    u8  f3;           // +0x03  5-bit field (the ROM writes it with bic/orr #31 masks)
    u16 timer;        // +0x04  phase timer, the most-poked field in the cluster
    union {
        u16 counter;  // +0x06 second 16-bit counter
        struct { u8 counterLo, counterHi; };
    };
    u8  flags;        // +0x08
    u8  delay;        // +0x09
    u8  pal;          // +0x0A
    u8  ready;        // +0x0B
    union {
        u32 objptr;
        u32 speed;        // of an object
        struct { u8 phaseCount, event, phaseFlag, unk0f; };
    };       // +0x0C  also read as the single counter byte (see CTR); the state
                      //        machines store 0xFF in its +0x0F byte
    u8  pad10[4];     // +0x10
    u8  pad14;        // +0x14
    u8  f15;          // +0x15  the field ResetIfNoAnim clears to 6
    u8  pad16[6];     // +0x16
    u32 drawFlags;    // +0x1C  of an object: bits 0-1 and bits 30-31 (its layer) are two small fields
    u8  pad20[2];     // +0x20
    s16 scrollY;      // +0x22
    u16 scrollCopy;   // +0x24
    u16 pad26;
    s16 slide;        // +0x28  also read as a u32 node pointer (NODE())
    u8  mode;         // +0x2A
    u8  pad2B[3];
    u8  sub;          // +0x2E
    u8  pad2F;        // +0x2F
    u16 width;        // +0x30  display width in pixels, read by SetupDisplay (occupies +0x30,+0x31)
    s16 posX;         // +0x32
    s16 posPad;       // +0x34
    s16 posY;         // +0x36
    u8  pad38[10];
    u8  pad42[28];
    u8  flip;         // +0x5E
    u8  pad5F[23];
    u8  step;         // +0x76
    u8  total;        // +0x77
    s16 fromX;        // +0x78
    s16 fromY;        // +0x7A
    s16 toX;          // +0x7C
    s16 toY;          // +0x7E
    u8  pad80[20];
    u8  sel;          // +0x94  index ResetIfNoAnim uses on the 0x94-stride records
    u8  pad95[0x4B];
};
#define NODE(p) (*(u32*)((u8*)(p) + 0x28))

#define NODE(p) (*(u32*)((u8*)(p) + 0x28))
#define CTR(o) (*(vu8*)((u8*)(o) + 0x0c))



// The sprites of the intro cutscenes (0x02134D30): the first slots of the script actor table.
// func_0204f994(kind, a, b) spawns an object into the first free slot, func_0204fa70 gives a slot
// its script and func_0204fa78 runs it, returning 1 once the script has ended.
struct CutsceneSprite {
    u8  pad00[2];
    u8  moving;       // +0x02  0 once the move below is done
    u8  pad03;
    u8  moveKind;     // +0x04
    u8  moveLength;   // +0x05
    u8  moveDir;      // +0x06
    u8  pad07;
    u16 wait;         // +0x08  frames until the script goes on
    u8  pad0a[2];
    u32 object;       // +0x0C  the object that draws it
    u32 script;       // +0x10  the next opcode (u16*)
};
#define CUTSCENE_SPRITES ((CutsceneSprite*)g_02134d30)
// Cam::state of the video record and the phase after it.  Counted up as plain bytes: through the
// struct, mwccarm picks other registers.
#define CUTSCENE_STEP      g_021349c0[0]
#define CUTSCENE_COUNTDOWN g_021349c0[0xc]
#define CUTSCENE_PHASE     g_0212c4dc[0]    // which StateMachine_* runs
#define CUTSCENE_NO_SPEAKER 0xff    // Cam::unk0f of the video record, else the sprite that speaks

// The message box (0x0217D384).  func_02049f0c(id) opens one, func_02049eb8() closes it.
struct MessageBox {
    u8 state;         // +0x00  low 7 bits: 0 when closed, or BOX_WAITING
    u8 pad01[2];
    u8 x;             // +0x03  low 5 bits
    u8 y;             // +0x04  low 5 bits
};
#define MESSAGE_BOX    ((MessageBox*)data_0217d384)
#define BOX_POS_MASK   0x1f
#define BOX_STATE_MASK 0x7f
#define BOX_WAITING    6            // all the text was shown

// Layout guard.  mwccarm dsi/1.2p1 has no __builtin_offsetof and no <stddef.h>, but it does
// accept a negative-array-size typedef as a compile-time assertion, and `sizeof` works.  This
// catches a wrong struct SIZE or a wrong field WIDTH; it cannot catch a field that is merely
// SHIFTED, because (&((T*)0)->f - (char*)0) is not a constant expression here and fails to
// compile even when true.  For shifted fields use the out-of-band offset checker.
#define ASSERT_SIZE(T, want) typedef char chk_size_##T[(int)sizeof(T) == (want) ? 1 : -1]
// NB 0x94 is the table's STRIDE, not sizeof(Cam): the record runs to +0xE0.  Writing 0x94 here
// is exactly the mistake the guard exists to catch, and it did.
ASSERT_SIZE(Cam, 0xE0);

// The 0x94-stride record table at 0x0212CEB0 (`g_tblceb0`) is an array of these same records;
// `g_0212ceb5` is the same array viewed one byte further in (the ROM's own base constant).
EXTERN_C_DECL u8   g_0212ceb5[];    // 0x0212CEB5

// --- library / other-TU callees (ROM addresses from dsd/arm9/symbols.txt) -------------------
EXTERN_C_DECL s32  Lerp_Fix(s32 v);                              // 0x0200D948
EXTERN_C_DECL u32  func_02085a88(Cam* c, void* node, int a, int b);// 0x02085A88 (thumb)
EXTERN_C_DECL void func_02049c7c(s32 a, s32 b, s32 n);            // 0x02049C7C
EXTERN_C_DECL void func_020152c8(void);                          // 0x020152C8
EXTERN_C_DECL void func_02015030(int n);                         // 0x02015030
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);   // 0x02015B5C
EXTERN_C_DECL void func_02014c24(int n);                         // 0x02014C24
EXTERN_C_DECL void func_02082c54(void* p);                       // 0x02082C54
EXTERN_C_DECL void func_020152ec(void);                          // 0x020152EC
EXTERN_C_DECL void func_02049c54(void);                          // 0x02049C54
EXTERN_C_DECL u32  Rand32(void);                               // 0x0208455C (thumb) xorshift PRNG
EXTERN_C_DECL int  GameContext_getData(void* self, u32 n);       // 0x0208DDCC
EXTERN_C_DECL void func_02029c60(void* self, int a, int b); // 0x02029C60
EXTERN_C_DECL void func_020463f0(int n);                         // 0x020463F0
EXTERN_C_DECL void* func_02076858(int id, int a, int b);         // 0x02076858
EXTERN_C_DECL void func_02029d0c(int a, u32 b);                  // 0x02029D0C
EXTERN_C_DECL void func_0204625c(int a, int b);                   // 0x0204625C
EXTERN_C_DECL void func_02076fe0(int id);                        // 0x02076FE0
EXTERN_C_DECL void* func_02072554(int id);                       // 0x02072554
EXTERN_C_DECL void func_020725d0(int a, int b, int c);           // 0x020725D0
EXTERN_C_DECL void func_0204f994(int id);                        // 0x0204F994
EXTERN_C_DECL void func_0204fa70(Cam* c);                        // 0x0204FA70
EXTERN_C_DECL int  func_0204fa78(Cam* c);                        // 0x0204FA78
EXTERN_C_DECL void func_0204fa20(int n);                         // 0x0204FA20
EXTERN_C_DECL void func_02049f0c(int n);                         // 0x02049F0C
EXTERN_C_DECL void func_02049eb8(void);                          // 0x02049EB8
EXTERN_C_DECL void func_02012ea8(void);                          // 0x02012EA8
EXTERN_C_DECL void func_02012e68(void);                          // 0x02012E68
EXTERN_C_DECL void func_02029b38(int n);                         // 0x02029B38
EXTERN_C_DECL void func_02029fe8(int n);                         // 0x02029FE8
EXTERN_C_DECL void func_02027ec4(int n);                         // 0x02027EC4
EXTERN_C_DECL void func_02026774(void);                          // 0x02026774
EXTERN_C_DECL void MIi_CpuClear16(u16* p, u8 v);                 // 0x02015AB0
EXTERN_C_DECL void func_0205b700(void);                          // 0x0205B700
EXTERN_C_DECL void func_02049c34(void);                          // 0x02049C34
EXTERN_C_DECL void func_0204bbb8(void);                          // 0x0204BBB8
EXTERN_C_DECL void func_0204bb9c(void);                          // 0x0204BB9C
EXTERN_C_DECL void func_02080e58(void);                          // 0x02080E58
EXTERN_C_DECL void func_02027dc4(void);                          // 0x02027DC4
EXTERN_C_DECL void func_0202a92c(void);                          // 0x0202A92C
EXTERN_C_DECL void func_0204a048(void);                          // 0x0204A048
EXTERN_C_DECL void func_0204f978(void);                          // 0x0204F978
EXTERN_C_DECL void func_02054b64(void);                          // 0x02054B64
EXTERN_C_DECL void func_02054c04(void);                          // 0x02054C04
EXTERN_C_DECL u32  func_0202a754(u32 v);                         // 0x0202A754
EXTERN_C_DECL u32  func_02084600(u32 v);                         // 0x02084600 (thumb)
EXTERN_C_DECL void* func_020909c8(void);                         // 0x020909C8
EXTERN_C_DECL int   func_0208de54(void);                          // 0x0208DE54
EXTERN_C_DECL int   func_0202811c(void);                          // 0x0202811C
EXTERN_C_DECL u32   func_020280e0(void);                          // 0x020280E0
EXTERN_C_DECL void  func_0202809c(void);                          // 0x0202809C
EXTERN_C_DECL s32   Game_MgrCheck(void* wm);                      // 0x02090EA4? see below
EXTERN_C_DECL s32   func_02090ea4(void* wm);                      // 0x02090EA4
EXTERN_C_DECL s32   func_02090ecc(void* wm);                      // 0x02090ECC
EXTERN_C_DECL void func_02090ff4(void* wm); // 0x02090FF4
EXTERN_C_DECL void  func_02090c88(void* wm);                      // 0x02090C88
EXTERN_C_DECL void func_02091184(void* wm); // 0x02091184
EXTERN_C_DECL s32   func_02091d38(void* wm);                      // 0x02091D38
EXTERN_C_DECL s32   func_02091d40(void* wm, int i);               // 0x02091D40
EXTERN_C_DECL void  func_02091d84(void* wm);                      // 0x02091D84
EXTERN_C_DECL int   func_02091870(void* wm, int peer, int n, u8* in, void* out); // 0x02091870
EXTERN_C_DECL void  func_020197b8(void);                          // 0x020197B8
EXTERN_C_DECL void Mem_Fill32(u32 v, void* dst, u32 n);          // 0x02015B10
EXTERN_C_DECL void func_02076804(int n);                         // 0x02076804
EXTERN_C_DECL void func_02082ee0(int n);                         // 0x02082EE0
EXTERN_C_DECL void func_020830ec(void);                          // 0x020830EC
EXTERN_C_DECL void func_02080ed4(void);                          // 0x02080ED4
EXTERN_C_DECL void func_02050910(void);                          // 0x02050910
EXTERN_C_DECL void func_0202a60c(void);                          // 0x0202A60C
EXTERN_C_DECL void Display_RestoreCP15(void);
EXTERN_C_DECL void func_0201070(void);                          // 0x02051070                          // 0x02050910
EXTERN_C_DECL void func_0204be88(void* p);                     // 0x0204BE88                          // 0x02050910

// --- globals this cluster reads/writes ------------------------------------------------------
EXTERN_C_DECL u8   g_0212c7c8;      // 0x0212C7C8  entry count of the 0x94 table
EXTERN_C_DECL Cam  g_tblceb0[4];    // 0x0212CEB0  four 0x94-stride records
EXTERN_C_DECL u8   g_02134d3c[];    // 0x02134D3C
EXTERN_C_DECL u8   g_06896000[];   // 0x06896000  VRAM-C mirror
EXTERN_C_DECL u8   g_02134d30[];
EXTERN_C_DECL u8   g_0212ceb0[];
EXTERN_C_DECL u8   g_0212c564[];    // 0x0212C564
EXTERN_C_DECL u8   g_0212c5ac[];    // 0x0212C5AC  the camera block
EXTERN_C_DECL u8   g_0212c5bc[];    // 0x0212C5BC
EXTERN_C_DECL u8   g_0212c4dc[];    // 0x0212C4DC
EXTERN_C_DECL u8   g_0212c504[];    // 0x0212C504
EXTERN_C_DECL u8   g_0212c618[];    // 0x0212C618
EXTERN_C_DECL u8   g_0212c75c[];    // 0x0212C75C  the background control block
EXTERN_C_DECL u8   g_0212c594[];    // 0x0212C594
EXTERN_C_DECL u8   g_0212c648[];    // 0x0212C648
EXTERN_C_DECL u8   g_0212c58c[];    // 0x0212C58C
EXTERN_C_DECL u8   g_0212c584[];    // 0x0212C584
EXTERN_C_DECL u8   g_0212c9a8[];    // 0x0212C9A8
EXTERN_C_DECL u8   g_0212c514[];    // 0x0212C514
EXTERN_C_DECL u8   g_0212c510[];    // 0x0212C510
EXTERN_C_DECL u8   g_0212c4e0[];    // 0x0212C4E0
EXTERN_C_DECL u8   g_0212c4c8[];    // 0x0212C4C8
EXTERN_C_DECL u8   g_0212c56c[];    // 0x0212C56C
EXTERN_C_DECL u8   g_0212c570[];    // 0x0212C570
EXTERN_C_DECL u8   g_0212c528[];    // 0x0212C528
EXTERN_C_DECL u8   g_0212c530[];    // 0x0212C530
EXTERN_C_DECL u8   g_0212c500[];    // 0x0212C500
EXTERN_C_DECL u8   g_0212c4bc[];    // 0x0212C4BC
EXTERN_C_DECL u8   g_0212c4b8x[];   // 0x02104A20 view (RestoreRegs second arg)
EXTERN_C_DECL u8   g_0212c4f8[];    // 0x0212C4F8
EXTERN_C_DECL u8   g_0212c6b0[];
EXTERN_C_DECL u8   g_0212c6ef[];    // 0x0212C6B0
EXTERN_C_DECL u8   g_0212c6f0[];    // 0x0212C6F0
EXTERN_C_DECL u8   g_0212dd90[];    // 0x0212DD90
EXTERN_C_DECL u8   g_0212ccb0[];    // 0x0212CCB0
EXTERN_C_DECL u8   g_021349c0[];    // 0x021349C0  the main video state record
EXTERN_C_DECL u8   g_02134924[];    // 0x02134924
EXTERN_C_DECL u8   g_02134914[];    // 0x02134914
EXTERN_C_DECL u8   g_0217d384[];    // 0x0217D384
EXTERN_C_DECL u8   g_02104a20[];    // 0x02104A20
EXTERN_C_DECL u8   g_02104a24[];    // 0x02104A24
EXTERN_C_DECL u8   g_02104a30[];    // 0x02104A30
EXTERN_C_DECL u8   g_02104a40[];    // 0x02104A40
EXTERN_C_DECL u8   g_02104a58[];    // 0x02104A58
EXTERN_C_DECL u8   g_02104a74[];    // 0x02104A74
EXTERN_C_DECL u8   g_02104a90[];    // 0x02104A90
EXTERN_C_DECL u8   g_02104ab0[];    // 0x02104AB0
EXTERN_C_DECL u8   g_021350b0[];    // 0x021350B0
#define g_021350b5 (g_021350b0 + 0x05)
#define g_021350b6 (g_021350b0 + 0x06)
#define g_021350f8 (g_021350b0 + 0x48)
#define g_021350c8 (g_021350b0 + 0x18)
EXTERN_C_DECL u8   g_020d80d8[];    // 0x020D80D8
EXTERN_C_DECL u8   g_020ce4d0[];    // 0x020CE4D0
EXTERN_C_DECL u8   g_0211df8[];     // 0x02171DF8
EXTERN_C_DECL u8   g_0216fd04[];    // 0x0216FD04  palette A (u16[])
EXTERN_C_DECL u8   g_02170104[];    // 0x02170104  palette B (u16[])
EXTERN_C_DECL u8   g_0216fcf8[];    // 0x0216FCF8
struct VideoDisplayRegs { u32 control; };
struct VideoPointerSlot { u8* value; };
struct VideoWordSlot { u32 value; };
struct VideoCursorInit { u8 pad[0x20]; u16 unk20, unk22; };
struct VideoBgInit {
    u16 unk00; u8 pad02[6]; u16 unk08, unk0a, unk0c, unk0e;
    u32 tiles; u16 unk14, unk16, unk18; u8 pad1a[8];
    u16 unk22, unk24; u8 pad26[8]; u16 unk2e, unk30;
    u8 pad32[0x34]; u16 unk66;
};
extern "C" u8 data_0212c4e0[], data_0212c4c8[], data_0212c56c[], a26_c570[], a26_c528[];