// Main-mode 5, slice A: the file-slot icon object, its palette upload, the BG-control
// shadow writer, the mode-5 phase driver and the screen bring-up.
//
// Data recovered here:
//   0x0216F020  u16[22][32] palette source table (cleared by FileIcon_Create, 0x800 bytes)
//   0x02116720  +0x6C u32 base pointer, +0x78 u32, +0x7C u16, +0x7E u8, +0xA0 ptr
//   0x0211678C  u32 slot pointer handed to func_020A1A30
//   0x021349C0  +0x00 u16 table index, +0x04 u16 timer, +0x06 u16 step, +0x0A/+0x0B u8
//               pair, +0x20 u16, +0x26 u16
//   0x0212C648  +0x20 s16 cursor, +0x22 s16 smoothed cursor
//   0x0212C75C  sparse mirror of the hardware BG registers (see the DISP_xx shorthands)
//   0x0212C9A8  +0x3C u32, 0x34-stride records whose +0xA4 u32 is tested against 1
//   0x02171D58  UI/widget block: +0x00 u8, +0x01/+0x02 u8, +0x08 u32, +0x0C u32,
//               +0x10 u32, +0x14 u32, +0x18 u32, +0x1C u32
#define EXTERN_C_DECL extern "C"

#include "mm5.h"
#include "s3_Context.h"
#include "../region.h"

extern "C" void func_02029b38(...);
extern "C" void func_02015c28(void*, int, int);
extern "C" void func_020a1a30(...);
extern "C" void func_020a2138(...);
extern "C" void func_020a1a88(...);

extern "C" void* data_0211678c;
extern "C" void* data_02116728;
extern "C" u8 data_020dc668[];

extern "C" void func_02029fe8(...);
extern "C" void func_0202a60c(...);

extern "C" void func_02029d0c(...);
extern "C" void Actor_SpawnSlot58(...);

extern "C" void func_0204bb9c(...);
extern "C" void F_02076858(...);

extern "C" void func_0204bbb8(...);
extern "C" void func_020830ec(...);

extern "C" void func_0204a048(...);
extern "C" u8 g_frameCounter[];

extern "C" void Msg_ClearBank(...);
extern "C" u8 Mode2_FaceCount(void);

extern "C" void func_020827a8(...);
extern "C" void func_02076f40(...);

extern "C" void func_020280d0(...);
extern "C" void a5_sound(...);

extern "C" void _Z11Game_IsBusyv(...);
extern "C" void WmManager_instance(...);

extern "C" void func_02028fe8(...);
extern "C" void Actor_Actor(...);

typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile s16 vs16;

// --- symbols mm5.h does not declare, or declares with a type the ROM contradicts ---------
// mm5.h gives the next group as `u8*`; the ROM uses the address itself, so they are arrays.
extern "C" u8   MM5_PAL[];      // 0x0216F020  palette source table
extern "C" u8   MM5_TBL[];      // 0x02116720  tile-bank table
extern "C" u8   MM5_SCRATCH[];  // 0x0211678C  u32 handed to func_020A1A30
extern "C" u8   MM5_OBJ[];      // 0x02171D7C  file-icon object
extern "C" u8   MM5_BG[];       // 0x021349C0  BG/tile descriptor block
extern "C" u8   MM5_UI[];       // 0x02171D58  UI/widget block
extern "C" u8   MM5_REC[];      // 0x0212C7C8  per-file records, 8 bytes each
extern "C" u32  MM5_FLAGS[];    // 0x0212C7F0  per-file flag words, 8 bytes each
extern "C" u8   MM5_DISP[];     // 0x0212C75C  display-control shadow
extern "C" u8   MM5_CUR[];      // 0x0212C648  cursor block
extern "C" u8   MM5_NAME[];    // 0x0212C9A8  name-entry state block

extern "C" void func_02028078(int);           // 0x02028078
extern "C" u8   func_02048EE4(void);         // 0x02048EE4
extern "C" void func_02076858(int, int, int); // 0x02076858
extern "C" void* getDataSize(...);
extern "C" int MI_UncompressLZ16(...);
extern "C" void func_02076F40(void);          // 0x02076F40
extern "C" void func_02076FE0(u32);           // 0x02076FE0
extern "C" void (*g_0212C564_v)(void);  // 0x0212C564  current per-frame update fn
extern "C" void  f_02016528(void *, void *);   // 0x02016528  mm5.h says one arg; the ROM passes two
extern "C" int  f_020280D0(void);             // 0x020280D0  mm5.h says void(int); callers test it
extern "C" int  f_02028FE8(void);             // 0x02028FE8  mm5.h says void; callers test it

// --- field shorthands, same spelling as the other slices of this cluster -------------------
#define CUR_TBL  (*(u16 *)(MM5_BG + 0x00))
#define CUR_SUB  (*(u16 *)(MM5_BG + 0x04))
#define CUR_STEP (*(u16 *)(MM5_BG + 0x06))
#define CUR_FLAG (MM5_BG[0x0A])
#define CUR_ID   (MM5_BG[0x0B])
#define CUR_OBJ  (*(u32 *)(MM5_BG + 0x20))
#define CUR_ORG  (*(u16 *)(MM5_BG + 0x26))

#define CUR_Y    (*(vs16 *)(MM5_CUR + 0x20))
#define CUR_YS   (*(vs16 *)(MM5_CUR + 0x22))

// 0x0212C75C: display-control shadow.  Only the words main mode 5 writes are named.
#define DISP_00  (*(u16 *)(MM5_DISP + 0x00))
#define DISP_08  (*(u16 *)(MM5_DISP + 0x08))
#define DISP_0A  (*(u16 *)(MM5_DISP + 0x0A))
#define DISP_0C  (*(u16 *)(MM5_DISP + 0x0C))
#define DISP_14  (*(u16 *)(MM5_DISP + 0x14))
#define DISP_16  (*(u16 *)(MM5_DISP + 0x16))
#define DISP_18  (*(u16 *)(MM5_DISP + 0x18))
#define DISP_20  (*(u16 *)(MM5_DISP + 0x20))
#define DISP_22  (*(u16 *)(MM5_DISP + 0x22))
#define DISP_24  (*(u16 *)(MM5_DISP + 0x24))
#define DISP_2C  (*(u16 *)(MM5_DISP + 0x2C))
#define DISP_2E  (*(u16 *)(MM5_DISP + 0x2E))
#define DISP_30  (*(u16 *)(MM5_DISP + 0x30))
#define DISP_66  (*(u16 *)(MM5_DISP + 0x66))
#define DISP_68  (*(u16 *)(MM5_DISP + 0x68))

// 0x05000000: the BG/palette descriptor block the display engine reads.  The ROM addresses
// it with byte offsets off a common base register, so the macros take byte offsets.
#define DESC(off) (*(vu16 *)(desc + (off)))

#define MM5_PALTBL ((u16*)&g_0216F020)   // 0x0216F020 palette source table (mm5.h types it as a pointer)
// rom: 0x020783D8 FileIcon_Create
extern "C" u8 data_02171d7c[];   // file-icon object
void FileIcon_Create(int arg0, int arg1, int arg2, int arg3)
{
    vu16* desc;
    u16 c;
    func_02015c28(MM5_PALTBL, 0, 0x800);
    *(u16*)((u8*)&g_02116720 + 0x7c) = 0x1091;
    *(u32*)((u8*)&g_02116720 + 0x6c) = (u32)MM5_PALTBL;
    *(u32*)((u8*)&g_02116720 + 0xa0) = (u32)GetGlobalContext() + 0x1bc;
    *((u8*)&g_02116720 + 0x7e) = 0x17;
    c = 0xe5f;
    *(u32*)((u8*)&g_02116720 + 0x78) = 0;
    desc = (vu16*)0x5000000;
    desc[0x8c / 2] = c;
    desc[0x8e / 2] = c + 0xa0;
    desc[0x90 / 2] = c + 0x140;
    desc[0x9e / 2] = c - 0x1fc;
    func_020a1a30(data_02171d7c, &data_0211678c);
    data_02171d7c[0x6a] = 4;
    GetGlobalContext();
    if (Game_IsBusy() && *(u8*)REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4) != 0)
        func_020a2138(data_02171d7c, 0);
    else
        func_020a2138(data_02171d7c, 1);
    func_020a1a88(data_02171d7c, (u16)arg0, arg1, arg2, 0);
}
// rom: 0x020784D8 FileIcon_LoadPalette
int FileIcon_LoadPalette(void)
{
    u16* pal = MM5_PALTBL;
    u32 i, j;
    for (i = 4; i < 0x16; i++) {
        for (j = 1; j < 0x1f; j++)
            ((u16*)0x6000000)[i * 32 + j] = pal[i * 32 + j];
    }
    return 0;
}
// rom: 0x0207852c MainMode05
asm void MainMode05(void)
{
 stmfd sp!, {r3, r4, r5, r6, r7, lr}
 ldr r4, =g_mode500
 ldr r0, =data_02116728
 ldrb r1, [r4]
 ldr r0, [r0, r1, lsl #2]
 blx r0
 ldrb r0, [r4]
 cmp r0, #6
 blo _L2078560
 cmp r0, #8
 ldrls r0, =REGW(0x0212c9a8, 0x0212c988, 0x0212ca68)
 movls r1, #1
 strls r1, [r0, #0x3c]
_L2078560:
 ldr r0, =REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
 ldr r1, =REGW(0x02171e1c, 0x02171dfc, 0x02171edc)
 ldrb r0, [r0]
 ldr r3, =REGW(0x0212c9a8, 0x0212c988, 0x0212ca68)
 ldr r1, [r1]
 subs r2, r0, #2
 ldr r0, =data_020dc668
 ldr r4, [r3, #0xd0]
 ldrb r6, [r0]
 ldrb r5, [r0, #1]
 ldrb lr, [r0, #2]
 ldrb ip, [r0, #3]
 movmi r2, #0
 strb r5, [sp, #1]
 ldr r7, [r1, #0x1a8]
 strb r6, [sp]
 add r0, sp, #0
 strb lr, [sp, #2]
 strb ip, [sp, #3]
 mov r4, r4, lsl #0x1e
 ldrb r4, [r0, r4, lsr #30]
 add r6, r1, r7
 add r5, r2, #0x34
 ldr r5, [r6, r5, lsl #2]
 orr r4, r4, #0x80
 add r1, r1, r5
 strb r4, [r1, #0x14]
 cmp r2, #1
 ldreq r3, [r3, #0x104]
 moveq r3, r3, lsl #0x1e
 ldreqb r0, [r0, r3, lsr #30]
 orreq r0, r0, #0x80
 streqb r0, [r1, #0x2d]
 cmp r2, #2
 ldmnefd sp!, {r3, r4, r5, r6, r7, pc}
 ldr r0, =REGW(0x0212c9a8, 0x0212c988, 0x0212ca68)
 add r3, sp, #0
 ldr r2, [r0, #0x104]
 mov r2, r2, lsl #0x1e
 ldrb r2, [r3, r2, lsr #30]
 orr r2, r2, #0x80
 strb r2, [r1, #0x2d]
 ldr r0, [r0, #0x138]
 mov r0, r0, lsl #0x1e
 ldrb r0, [r3, r0, lsr #30]
 orr r0, r0, #0x80
 strb r0, [r1, #0x32]
 ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x02078638 FileIcon_WriteBgCtrl
int FileIcon_WriteBgCtrl(int arg0, int arg1)
{
    u32 size;
    struct { u32 id; u32 dst; u32 pad; } req = { 0, 0, 0 };
    req.id = (arg0 & ~0x7f000000) | 0xa000000;
    req.dst = arg1 + 0x6000000;
    return MI_UncompressLZ16(getDataSize(GetGlobalContext(), &size, req.id & 0xffffff), req.dst);
}
// rom: 0x0207868C Mm5_PhaseStep
struct Mm5Flag { u32 lo; u32 hi; };
struct Mm5Files { u8 count; u8 pad[0x27]; Mm5Flag file[4]; };
struct Mm5Ui { u8 f0; u8 f1; u8 f2; u8 pad[0xd]; s32 f10; u32 f14; u32 f18; };
struct Mm5Bg { u16 f0; u16 f2; u16 timer; u16 step; };
extern "C" Mm5Files data_0212c7c8;  // 0x0212C7C8  file records
extern "C" Mm5Flag data_0212c7f0[]; // 0x0212C7F0  the same flag records
extern "C" Mm5Ui   data_02171d58;   // 0x02171D58  UI/widget block
extern "C" Mm5Bg   data_021349c0[]; // 0x021349C0  BG/tile descriptor block
extern "C" u8  g_0212c9a8[];     // 0x0212C9A8  name-entry state block
extern "C" u8  g_0212C504;       // 0x0212C504  current file index
void Mm5_PhaseStep(void)
{
    switch (g_0212C4DC) {
    case 0:
        func_0202a60c();
        func_02029b38(0xf);
        func_02029fe8(0x14);
        data_02171d58.f10 = -1;
        func_02078A90(*((u8*)GetGlobalContext() + 0xcb0));
        func_02029d0c(0, 0x6739);
        func_0204bb9c();
        func_0204bbb8();
        func_0204a048();
        g_0212C4DC++;
        data_02171d58.f14 = 0;
        data_02171d58.f18 = 0;
        data_021349c0[0].timer = 0xa;
        data_021349c0[0].step = 0;
        data_02171d58.f1 = 0;
        data_02171d58.f2 = 0;
        Msg_ClearBank(4);
        if (g_subMode != 5)
            func_020827a8(5);
        break;
    case 1:
        if (((int (*)(void))func_020280d0)() != 1)
            break;
        GetGlobalContext();
        if (Game_IsBusy()) {
            data_021349c0[0].timer = 0;
            g_0212C4DC++;
            Msg_ClearBank(5);
        } else {
            g_0212C4DC = 0;
            g_mode500++;
        }
        break;
    case 2: {
        int i;
        if (((int (*)(void))func_02028fe8)() == 0)
            break;
        if (data_0212c7f0[g_0212C504].lo & 0x1000)
            *(u32*)(g_0212c9a8 + 0x3c) = 1;
        for (i = 0; i < data_0212c7c8.count; i++) {
            if (*(u32*)(g_0212c9a8 + i * 0x34 + 0xa4) == 1)
                data_0212c7c8.file[i].lo |= 0x1000;
        }
        if (data_021349c0[0].timer++ > 8) {
            data_021349c0[0].timer = 0;
            g_mode500++;
            g_0212C4DC = 0;
        }
        break;
    }
    }
}

extern "C" u8 data_0212c4f8;   // 0x0212C4F8
#define BU_DISP(off) (*(vu16*)((u8*)&g_0212C75C + (off)))
#define BU_BG ((u8*)data_021349c0)
#define BU_CUR(off) (*(vs16*)((u8*)&g_0212C648 + (off)))
#define BU_UI ((u8*)&data_02171d58)
// rom: 0x02078878 Mm5_ScreenBringUp
void Mm5_ScreenBringUp(void)
{
    vu16* desc;
    u16 y;

    if (g_0212C5AC != 0)
        return;
    func_0202a60c();
    func_02029d0c(0, 0x6739);
    BU_DISP(0x00) = 0x1d40;
    BU_DISP(0x08) = 0x10;
    BU_DISP(0x14) = 0x209;
    BU_DISP(0x20) = 0x40a;
    BU_DISP(0x2c) = 0x60b;
    *(u16*)(BU_BG + 0x26) = 0x60;
    *(vs16*)((u8*)&g_0212C75C + 0x16) = -*(u16*)(BU_BG + 0x26);
    BU_DISP(0x0a) = 0;
    BU_DISP(0x2e) = 0xfff8;
    BU_DISP(0x22) = BU_DISP(0x2e);
    BU_DISP(0x0c) = 0;
    BU_DISP(0x30) = 0xfff8;
    y = BU_DISP(0x30);
    BU_DISP(0x24) = y;
    BU_DISP(0x18) = y;
    BU_CUR(0x22) = -8;
    BU_CUR(0x20) = BU_CUR(0x22);
    *(u32*)(BU_UI + 0x0c) = 0;
    *(u32*)(BU_UI + 0x1c) = 0;
    *(u32*)(BU_UI + 0x08) = 0;
    BU_DISP(0x66) = 0x3fbf;
    BU_DISP(0x68) = 0x70c;
    Actor_SpawnSlot58(0, 1);
    F_02076858(0x46, 0, 0);
    F_02076858(0x46, 1, 0);
    g_0212C564_v();
    func_020830ec();
    g_mode500++;
    *(u16*)(BU_BG + 0x04) = 0x6a;
    *(u32*)(BU_BG + 0x20) = 8;
    *(vu8*)&g_frameCounter[5] = 1;
    *(vu8*)&BU_UI[0] = 0;
    BU_BG[0xa] = Mode2_FaceCount();
    BU_BG[0xb] = BU_BG[0xa] ? 6 : 5;
    ((u8*)&data_0212c7c8)[3] = 0;
    data_0212c4f8 = 0;
    func_02076f40();
    a5_sound(0x80010000);
    a5_sound(0x58);
    WmManager_instance();
    Actor_Actor();
    desc = (vu16*)0x05000000;
    desc[0x22 / 2] = 0x4863;
    desc[0x24 / 2] = 0x6524;
    desc[0x26 / 2] = 0x7e44;
    desc[0x28 / 2] = 0x7f25;
    desc[0x2a / 2] = 0x7fb5;
    desc[0x3c / 2] = 0x7fff;
    desc[0x3e / 2] = 0xc63;
}
