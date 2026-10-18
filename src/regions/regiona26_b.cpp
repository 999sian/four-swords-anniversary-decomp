// Band B of cluster 0x0202A128-0x02030F8C: the carved unit 0x0202ABFC-0x0202BDB0.
//
// This band is the mode handshake proper (the three-way switch on 0x0212C4DC and its follow-up
// pollers), the 0x0202B620/0x0202B72C rasteriser pair, and the entity entry/tick trio the
// 0x0202BE54 scene states build on. Every function sits in ROM order under its dsd symbol name
// (the descriptive name follows in its `// rom:` line), so the object links in place of its
// delinked twin. ARM->Thumb call sites are the ROM's `blx` words (`dcd 0xFA......`): mwldarm
// does not turn `bl` into `blx` for Thumb targets defined by the dsd gap objects.
#define EXTERN_C_DECL extern "C"

#include "regiona26.h"
#include "../region.h"

// --- the 0x94-byte entity the 0x0202BB90-0x0202BD6C trio drive ---------------------------------
struct Ent26B {
    u8    pad00[0x0c];
    u8    f0c;       // +0x0C
    u8    pad0d[7];
    u8    state;     // +0x14  the state byte the 0x020859E0 pair is called with
    u8    pad15[2];
    u8    timer;     // +0x17
    u8    timer2;    // +0x18
    u8    pad19[3];
    u32   flags;     // +0x1C
    u8    pad20[9];
    u8    f29;       // +0x29
    u8    f2a;       // +0x2A
    u8    f2b;       // +0x2B
    u8    pad2c[2];
    u8    f2e;       // +0x2E
    u8    pad2f[3];
    s16   x;         // +0x32
    u8    pad34[2];
    s16   y;         // +0x36
    u8    f38;       // +0x38
    u8    pad39[0x0f];
    void* draw;      // +0x48
    u8    pad4c[0x48];
};
struct A26Stage7c8 {
    u8 count;        // +0x00
    u8 type;         // +0x01
    u8 b2;           // +0x02
    u8 mode;         // +0x03
    u8 pad04[0x44];
    u8 roomId;       // +0x48
};
struct A26LineBuf {
    union {
        u16 firstPair;
        u8  bytes[0x180];
    };
};

// --- data (ROM addresses) ---------------------------------------------------------------------
extern "C" u16 data_0212c584[];      // 0x0212C584
extern "C" u16 g_pflagB[];            // 0x0212C58C
extern "C" u8 data_0212c59c[];        // 0x0212C59C
extern "C" u16 g_0212c75c[];          // 0x0212C75C
extern "C" u8 data_0212c4dc;          // 0x0212C4DC
extern "C" u8 data_0212c7c8[];        // 0x0212C7C8
extern "C" Hub149C0 data_021349c0;    // 0x021349C0
extern "C" u16 g_021355a0;            // 0x021355A0
extern "C" u8 data_0212c4c8;          // 0x0212C4C8
extern "C" u8 data_021352a0[];        // 0x021352A0  two 0x180-byte line buffers
extern "C" s16 data_021387a0[];       // 0x021387A0
extern "C" u8 g_mode500;                // 0x0212C500
extern "C" void En_table(...);          // 0x0212CEB0  0x94-byte scene-entity array
extern "C" const u8 data_020cfc6c[];    // 0x020CFC6C
extern "C" const u8 data_020cfc70[];    // 0x020CFC70
extern "C" u8 data_020cfc74[];          // 0x020CFC74  its own address is stored into the entity
extern "C" const s8 data_020cfc7c[];    // 0x020CFC7C  read as ldrsb
extern "C" u8 data_020cfcac[];          // 0x020CFCAC  per-state handler table
extern "C" char data_020cfd14[];        // 0x020CFD14
extern "C" const s16 data_020d7e58[];  // 0x020D7E58  y table
extern "C" const s16 data_020d7ed8[];  // 0x020D7ED8  x table
extern "C" const u8 data_020f25ec[];    // 0x020F25EC  byte table indexed by the hub's +0x02
extern "C" u16 data_020f260c[];         // 0x020F260C  the table 0x0202ABB8 indexes

// --- callees ------------------------------------------------------------------------------------
EXTERN_C_DECL void  a5_alloc(...);                                    // 0x0200D948
EXTERN_C_DECL void  MIi_CpuClear16(...);                              // 0x02015AB0
EXTERN_C_DECL void  DC_FlushRange(...);
EXTERN_C_DECL void  F_02076858(...);
EXTERN_C_DECL void* func_02045bd4(void* p, int a, int b);            // 0x02045BD4
EXTERN_C_DECL s32   func_02028fe8(void);                             // 0x02028FE8
EXTERN_C_DECL void  func_02029650(void);                             // 0x02029650
EXTERN_C_DECL void  func_0202903c(void);                             // 0x0202903C
EXTERN_C_DECL s32   func_0205b6f0(void);                             // 0x0205B6F0
EXTERN_C_DECL void  Actor_ClearSlotFlags(void);                      // 0x0205B700
EXTERN_C_DECL void  func_0204bbb8(void);                             // 0x0204BBB8
EXTERN_C_DECL void  func_0204bb9c(void);                             // 0x0204BB9C
EXTERN_C_DECL void  func_0202809c(void);                             // 0x0202809C
EXTERN_C_DECL void  func_02082ee0(int id);                           // 0x02082EE0
EXTERN_C_DECL void  func_02029a50(void* p, u32 size);                // 0x02029A50
EXTERN_C_DECL void  func_02029b38(int id);                           // 0x02029B38
EXTERN_C_DECL void  a5_sound(int id);                                // 0x02076FE0
EXTERN_C_DECL void* func_0202abb8(u8* tab, s32 idx);                 // 0x0202ABB8
EXTERN_C_DECL void* En_spawnKind86(u8 n);                            // 0x02072554
EXTERN_C_DECL void  En_setKindFlags(u8 a, u8 b, u8 c);               // 0x020725D0
EXTERN_C_DECL void  Msg_ClearBank(int id);                           // 0x02028078
EXTERN_C_DECL void  func_020158b0(int a);                            // 0x020158B0
EXTERN_C_DECL void  Pad_SetBlend(int a, int b);                      // 0x0204625C
EXTERN_C_DECL void  func_0202a60c(void);                             // 0x0202A60C
EXTERN_C_DECL int   Thumb_02084a7c(int, int);                        // 0x02084A7D (Thumb)
EXTERN_C_DECL int   Thumb_020849f4(int, int);                        // 0x020849F5 (Thumb)

EXTERN_C_DECL u32   Rand32(void);                                    // 0x0208455C (Thumb)
EXTERN_C_DECL void  Obj_SetTile(void* e, u8 tile);                   // 0x020859E0 (Thumb)
EXTERN_C_DECL void  L_020847a0(void* e);                             // 0x020847A0 (Thumb)
EXTERN_C_DECL void  Obj_Commit(void* e);                             // 0x02085980 (Thumb)
EXTERN_C_DECL void  Ent_PlaySfx(int id);                             // 0x02085F80 (Thumb)

// --- this unit, used before their definitions ---------------------------------------------------
EXTERN_C_DECL void  func_0202aee4(void);
EXTERN_C_DECL void  func_0202b54c(void);
EXTERN_C_DECL void  func_0202b72c(s16 x, s16 j, s16 n);
EXTERN_C_DECL void  func_0202ba58(s16 x0, s16 y0, s16 x1, s16 y1, s16 col);
EXTERN_C_DECL void  func_0202bd6c(Ent26B* p);

struct E86Flags { u32 sel : 2; u32 b2 : 4; u32 b6 : 2; u32 b8 : 6; u32 b14 : 2; u32 b16 : 14; u32 b30 : 2; };
struct E86Sel { u8 lo : 2; u8 sel : 2; u8 hi : 4; };
struct E86 {
    u8       pad00[0x1c];
    E86Flags flags;    // +0x1C
    u8       f20;      // +0x20
    u8       pad21[9];
    u8       f2a;      // +0x2A
    u8       pad2b[3];
    u8       f2e;      // +0x2E
    u8       pad2f[3];
    s16      x;        // +0x32
    u8       pad34[2];
    s16      y;        // +0x36
    u8       pad38[0x26];
    E86Sel   f5e;      // +0x5E
};

// rom: 0x0202abfc func_0202abfc (Mode_Step)
extern "C" void func_0202abfc(void)
{
    switch (data_0212c4dc) {
    case 0:
        for (u8 i = 0; i < data_0212c7c8[0]; i++) {
            s16* pos = (s16*)func_0202abb8((u8*)data_020f260c, i);
            E86* e = (E86*)En_spawnKind86(i);
            e->flags.sel = 2;
            e->x = pos[0] + 8;
            e->y = pos[1] + 0x10;
            e->f2a = 0;
            e->f2e = 3;
            e->f5e.sel = 1;
            e->f20 = i * 0x20 + 0x80;
            e->flags.b14 = 0;
            e->flags.b30 = 0;
            e->flags.b6 = 2;
        }
        data_0212c4dc++;
        data_021349c0.timer = 0x40;
        break;
    case 1:
        for (u8 i = 0; i < data_0212c7c8[0]; i++)
            En_setKindFlags(i, 0x40, 0);
        data_0212c4dc++;
        break;
    case 2:
        if (--data_021349c0.timer != 0)
            break;
        data_0212c4dc = 0;
        switch (data_021349c0.state) {
        case 1:
        default:
            func_0202b54c();
            g_mode500 = 5;
            break;
        case 2:
            func_0202b54c();
            g_mode500 = 4;
            break;
        case 3:
            g_mode500 = 3;
            break;
        }
        break;
    }
}
// rom: 0x0202adc8 func_0202adc8 (Mode_Next)
extern "C" void func_0202adc8(void)
{
    switch (data_0212c4dc) {
    case 0:
        data_021349c0.timer = 0x1e;
        data_0212c4dc++;
        break;
    case 1:
        if (--data_021349c0.timer != 0)
            break;
        data_0212c4dc++;
        func_0202b54c();
        data_021349c0.timer = 0;
        a5_sound(0x7c);
        break;
    case 2:
        if (func_02028fe8() == 0)
            break;
        func_02029650();
        if (++data_021349c0.timer & 1)
            g_0212c75c[0xc]++;
        if (g_pflagB[0] & 1)
            g_0212c75c[0xc] = 0x60;
        if (g_0212c75c[0xc] > 0x60) {
            g_mode500++;
            data_0212c4dc = 0;
            a5_sound(0x7d);
        }
        func_0202903c();
        break;
    }
}
// rom: 0x0202aee4 func_0202aee4 (Mode_Poll)
extern "C" void func_0202aee4(void)
{
    u16 f = g_pflagB[0];
    if (f & 1) {
        g_mode500 = 5;
        data_0212c4dc = 0;
        data_021349c0.f8 = 1;
        return;
    }
    if (!(f & 2))
        return;
    data_0212c4dc++;
    Actor_ClearSlotFlags();
    a5_sound(0x3f);
    Pad_SetBlend(3, 8);
    data_021349c0.timer = 0x3c;
}
// rom: 0x0202af70 func_0202af70 (Mode_Update)
extern "C" u8 data_0212c504;
extern "C" void func_0202af70(void)
{
    Hub149C0* h = &data_021349c0;
    switch (data_0212c4dc) {
    case 0:
        data_0212c4dc++;
        if (h->state == 3)
            g_0212c75c[0] &= 0xfdff;
        F_02076858(0x31, 3, 0);
        F_02076858(0x31, 3, 2);
        F_02076858(0x31, 3, 1);
        if (data_0212c504) {
            F_02076858(0x31, 0xe, 0);
        } else {
            F_02076858(0x31, 0xc, 0);
            F_02076858(0x31, 0xd, 0);
            F_02076858(0x31, 0xf, 0);
            F_02076858(0x31, 0x10, 0);
            F_02076858(0x31, 0x10, 1);
            F_02076858(0x31, 0x10, 2);
        }
        func_0202b54c();
        break;
    case 1:
        if (func_02028fe8() == 0)
            break;
        func_02029650();
        {
            u8 st = h->state;
            int v;
            if (st >= 2) {
                if (g_pflagB[0] & 0x20) {
                    u8 f = h->f2;
                    if (st == 2) {
                        v = 2;
                        if (f != 0)
                            v = 0;
                    } else {
                        v = f + 1;
                        if (f >= 2)
                            v = 0;
                    }
                    h->f2 = v;
                    a5_sound(0x3d);
                } else if (g_pflagB[0] & 0x10) {
                    u8 f = h->f2;
                    if (st == 2) {
                        v = 2;
                        if (f != 0)
                            v = 0;
                    } else {
                        v = f - 1;
                        if (f == 0)
                            v = 2;
                    }
                    h->f2 = v;
                    a5_sound(0x3d);
                } else {
                    func_0202aee4();
                }
            } else {
                func_0202aee4();
            }
        }
        func_0202903c();
        break;
    case 2:
        if (func_02028fe8() == 0)
            break;
        func_02029650();
        if (--h->timer == 0) {
            func_0202a60c();
            func_0202809c();
            func_02082ee0(5);
            break;
        }
        func_0202903c();
        break;
    }
}
// rom: 0x0202b18c func_0202b18c (Scene_Update)
// One step of the 0x0212C4DC intro sequencer per frame, then the shared message pump; the last
// state hands over to func_0202b54c and skips the pump. The hub is addressed as a global, not
// through a local pointer: that keeps each constant's `mov` next to its store, as in the ROM.
struct Hub26B { u8 f0, f1, f2, state; u16 timer; u8 f6, f7, f8, f9, fA; };  // view of Hub149C0
#define A26B_HUB (*(Hub26B*)&data_021349c0)
extern "C" void func_0202b18c(void)
{
    if (func_02028fe8() == 0)
        return;
    func_02029650();
    if ((g_pflagB[0] & 1) && data_0212c4dc >= 2 && data_0212c4dc <= 4) {
        data_0212c4dc = 4;
        A26B_HUB.timer = 1;
    }
    switch (data_0212c4dc) {
    case 0:
        a5_sound(0x3e);
        A26B_HUB.timer = 0x1e;
        if (data_0212c7c8[1] != 5 && data_0212c7c8[1] != 6) {
            data_0212c4dc++;
        } else {
            A26B_HUB.f8 = 2;
            A26B_HUB.timer = 0x28;
            data_0212c4dc = 5;
        }
        break;
    case 1:
        A26B_HUB.timer--;
        if (A26B_HUB.timer == 0) {
            data_0212c4dc++;
            a5_sound(0xf);
            for (u8 i = 0; i < data_0212c7c8[0]; i++) {
                Ent26B* e = &((Ent26B*)En_table)[i];
                e->f0c = 4;
                e->f38 = 0xff;
            }
            A26B_HUB.f9 = 0x20;
            F_02076858(0x31, 0xb, 0);
            F_02076858(0x31, 0xb, 1);
            F_02076858(0x31, 0xb, 2);
            A26B_HUB.timer = 0xb4;
        }
        break;
    case 2:
        A26B_HUB.timer--;
        if (A26B_HUB.timer == 0) {
            data_0212c4dc++;
            A26B_HUB.fA = 4;
        }
        break;
    case 3:
        if (--A26B_HUB.f9 < 0x18)
            A26B_HUB.fA = 8;
        if (A26B_HUB.f9 < 8) {
            A26B_HUB.fA = 0xc;
            A26B_HUB.timer = 0x78;
            data_0212c4dc++;
        }
        break;
    case 4:
        A26B_HUB.timer--;
        if (A26B_HUB.timer == 0) {
            data_0212c4dc++;
            func_02029b38(0x23);
            F_02076858(0x31, (u8)(A26B_HUB.f2 + 5), 0);
            A26B_HUB.f8 = 2;
            A26B_HUB.timer = 0x28;
        }
        break;
    case 5:
        A26B_HUB.timer--;
        if (A26B_HUB.timer == 0) {
            data_0212c4dc++;
            A26B_HUB.f8 = 3;
        }
        break;
    case 6:
        if (A26B_HUB.f8 == 4) {
            data_0212c4dc++;
            A26B_HUB.timer = 0x3c;
        }
        break;
    case 7:
        A26B_HUB.timer--;
        if (A26B_HUB.timer == 0) {
            g_mode500++;
            data_0212c4dc = 0;
            A26B_HUB.f8 = 5;
            func_0202b54c();
            return;
        }
        break;
    }
    func_0202903c();
}
#undef A26B_HUB

// rom: 0x0202b470 func_0202b470 (Mode_FinishBattle)
extern "C" void func_0202b470(void)
{
    u8 m;
    if (func_02028fe8() == 0)
        return;
    func_02029650();
    if (func_0205b6f0() != 0) {
        Actor_ClearSlotFlags();
        func_0202a60c();
        *(volatile u16*)0x5000000 = 0;
        g_021355a0 = 0;
        func_0204bbb8();
        func_0204bb9c();
        func_0202809c();
        m = ((A26Stage7c8*)data_0212c7c8)->type;
        if (m != 5 && m != 6) {
            ((A26Stage7c8*)data_0212c7c8)->mode = data_020f25ec[data_021349c0.f2];
        } else {
            switch (data_021349c0.f2) {
            case 0:
                ((A26Stage7c8*)data_0212c7c8)->roomId = 0;
                break;
            case 1:
                ((A26Stage7c8*)data_0212c7c8)->roomId = 2;
                break;
            case 2:
                ((A26Stage7c8*)data_0212c7c8)->roomId = 1;
                break;
            }
        }
        func_02082ee0(2);
    } else {
        func_0202903c();
    }
}
// rom: 0x0202b54c func_0202b54c (Msg_ResetBanks)
extern "C" void func_0202b54c(void)
{
    Msg_ClearBank(5);
    ((volatile u16*)data_0212c584)[3] = 0;
    ((volatile u16*)data_0212c584)[2] = 0;
    ((volatile u16*)data_0212c584)[1] = 0;
    ((volatile u16*)data_0212c584)[0] = 0;
    ((volatile u16*)g_pflagB)[3] = 0;
    ((volatile u16*)g_pflagB)[2] = 0;
    ((volatile u16*)g_pflagB)[1] = 0;
    ((volatile u16*)g_pflagB)[0] = 0;
}
// rom: 0x0202b590 func_0202b590
extern "C" void func_0202b590(void) {}
// rom: 0x0202b594 func_0202b594
extern "C" void func_0202b594(void) {}
// rom: 0x0202b598 func_0202b598 (Flag_ClearThenVsync)
extern "C" void func_0202b598(void)
{
    g_0212c75c[0] &= 0xdfff;
    data_0212c59c[0] = 0;
    func_020158b0(0);
    func_0202b594();
}
// rom: 0x0202b5d4 func_0202b5d4 (Blend_Start)
// Struct views of the two blocks (same addresses as g_0212c75c[] / data_0212c59c[] above).
struct A26Disp75c { u16 cnt; u8 pad02[0x56]; u16 f58; u16 pad5a; u16 f5c; u16 pad5e; u16 f60; u16 f62; };
struct A26Dma59c { u8 on; u8 pad1[3]; void* src; u32 ctrl; };
extern "C" A26Disp75c g_0212C75C;
extern "C" A26Dma59c a26_cfg_c59c;
extern "C" void func_0202b5d4(u16 a, u16 b)
{
    g_0212C75C.cnt |= 0x2000;
    g_0212C75C.f60 = a;
    g_0212C75C.f62 = b;
    g_0212C75C.f5c = 0xc0;
    a26_cfg_c59c.on = 1;
    a26_cfg_c59c.ctrl = 0x4000040;
    func_0202b590();
}
// rom: 0x0202b620 func_0202b620 (Pal_DrawLine)
extern "C" void func_0202b620(s16 x0, s16 j, s16 n)
{
    s16* tab = data_021387a0;
    s16 x;
    s16 y;
    s16 d;
    func_02029a50(data_021352a0 + data_0212c4c8 * 0x180, 0x140);
    d = 3 - n * 2;
    y = n;
    x = 0;
    while (y >= x) {
        tab[x] = y;
        tab[y] = x;
        if (d < 0) {
            d += (s16)(x * 4 + 6);
            x++;
        } else {
            d += (s16)((x - y) * 4 + 10);
            y--;
            x++;
        }
    }
    func_0202b72c(x0, j, n);
    g_0212c75c[0x2c] = ((A26LineBuf*)data_021352a0)[data_0212c4c8].firstPair;
}

// rom: 0x0202b72c func_0202b72c (Pal_SpreadRow)
// Spread one circle-row pair of the palette window outward from row j: each step writes the
// clamped [x-d, x+d] span into the line buffer above (k, descending) and below (j, ascending).
extern "C" void func_0202b72c(s16 x, s16 j, s16 n)
{
    s16 k;
    u8* lo;
    u8* hi;
    lo = hi = data_021352a0 + data_0212c4c8 * 0x180 + j * 2;
    k = j;
    s16* tab = data_021387a0;
    while (n-- != 0) {
        s16 d = *tab++;
        s16 a = x - d;
        s16 b = x + d;
        if (a < 0) a = 0;
        if (b >= 0xff) b = 0xff;
        if ((u16)k < 0xc0) { lo[0] = b; lo[1] = a; }
        if ((u16)j < 0xc0) { hi[0] = b; hi[1] = a; }
        lo -= 2;
        hi += 2;
        k--;
        j++;
    }
    a26_cfg_c59c.src = data_021352a0 + data_0212c4c8 * 0x180 + 2;
}

// rom: 0x0202b828 func_0202b828 (Pal_QuadSpan)
// Rasterise the triangle at (x, y) with radius `r` and angle `ang` into the 192-line span table,
// then pack each line's [max, min] x into the back line buffer and publish it for HDMA. The span
// loop reuses the vertex variables (x0..x2 sort the three edge x's, y0 is the swap temp): with
// fresh locals mwcc colours the third value and the temp differently from the ROM.
extern "C" void func_0202b828(s32 x, s32 y, s32 r, s32 ang)
{
    MIi_CpuClear16(0xffff, data_021387a0, 0x480);
    s32 x0, x1, x2, y0, y1, y2;
    x0 = x + ((r * data_020d7ed8[(ang - 0x40) & 0xff]) >> 8);
    y0 = y + ((r * data_020d7e58[(ang - 0x40) & 0xff]) >> 8);
    x1 = x + ((r * data_020d7ed8[(ang + 0x68) & 0xff]) >> 8);
    y1 = y + ((r * data_020d7e58[(ang + 0x68) & 0xff]) >> 8);
    x2 = x + ((r * data_020d7ed8[(ang - 0xe8) & 0xff]) >> 8);
    y2 = y + ((r * data_020d7e58[(ang - 0xe8) & 0xff]) >> 8);
    func_0202ba58(x0, y0, x1, y1, 0);
    func_0202ba58(x0, y0, x2, y2, 1);
    func_0202ba58(x1, y1, x2, y2, 2);
    func_02029a50(data_021352a0 + data_0212c4c8 * 0x180, 0x180);
    u8* dst = data_021352a0 + data_0212c4c8 * 0x180;
    s16* src = data_021387a0;
    s32 n = 0xc0;
    do {
        x0 = *src++;
        x1 = *src++;
        x2 = *src++;
        if (x0 > x1) { y0 = x0; x0 = x1; x1 = y0; }
        if (x0 > x2) { y0 = x0; x0 = x2; x2 = y0; }
        if (x1 > x2) { y0 = x1; x1 = x2; x2 = y0; }
        if (x0 != -1) {
            dst[0] = x2;
            dst[1] = x0;
        } else if (x1 != -1) {
            dst[0] = x2;
            dst[1] = x1;
        } else if (x2 != -1) {
            dst[0] = dst[1] = x0;
        }
        dst += 2;
    } while (--n > 0);
    A26LineBuf* line = &((A26LineBuf*)data_021352a0)[data_0212c4c8];
    g_0212c75c[0x2c] = line->firstPair;
    a26_cfg_c59c.src = line;
    DC_FlushRange(line, 0x180);
}
// rom: 0x0202ba58 func_0202ba58 (Pal_QuadEdge)
// Walk one polygon edge (x0,y0)->(x1,y1) down the 192 lines, storing the clamped x into column
// `col` of the 3-entry-per-line span table at 0x021387A0.
extern "C" void func_0202ba58(s16 x0, s16 y0, s16 x1, s16 y1, s16 col)
{
    s16* tab = data_021387a0;
    if (y0 < 0 && y1 < 0) return;
    if (y0 > 0xbf && y1 > 0xbf) return;
    if (y0 > y1) {
        s16 t = y0; s16 u = x0;
        y0 = y1; x0 = x1;
        y1 = t; x1 = u;
    }
    if (y0 == y1) return;
    s32 step = ((x1 - x0) << 16) / (y1 - y0);
    if (y0 < 0) {
        x0 = x0 + (s16)((-y0 * step) >> 16);
        y0 = 0;
    }
    if (y1 > 0xbf) y1 = 0xbf;
    tab += col + y0 * 3;
    s32 acc = x0 << 16;
    do {
        acc += step;
        if (x0 < 0) x0 = 0;
        if (x0 > 0xff) x0 = 0xff;
        *tab = x0;
        tab += 3;
        x0 = (s16)(acc >> 16);
        y0++;
    } while (y0 <= y1);
}

// rom: 0x0202bb4c func_0202bb4c (tail through Thumb_02084a7c)
extern "C" int func_0202bb4c(int r0)
{
    int r1, r12;
    r1 = (int)data_020cfd14;
    r12 = (int)Thumb_02084a7c;
    return Thumb_02084a7c(r0, r1);
}
// rom: 0x0202bb60 func_0202bb60 (Dispatch_14_0202bb60)
extern "C" int func_0202bb60(Ent26B* r0)
{
    int r1, r2;
    r2 = r0->state;
    r1 = (int)data_020cfcac;
    r1 = ((int *)r1)[r2];
    return ((int (*)(Ent26B*, int, int))(r1))(r0, r1, r2);
}

// rom: 0x0202bb7c func_0202bb7c (tail through Thumb_020849f4)
extern "C" int func_0202bb7c(int r0)
{
    int r1, r12;
    r1 = (int)data_020cfd14;
    r12 = (int)Thumb_020849f4;
    return Thumb_020849f4(r0, r1);
}
// rom: 0x0202bb90 func_0202bb90 (Ent_Start)
extern "C" void func_0202bb90(Ent26B* p)
{
    p->state = 1;
    p->timer2 = (Rand32() & 0x3f) + 0xb4;
    p->flags = (p->flags & ~3) | 1;
    p->f2e = 2;
    p->draw = data_020cfc74;
    Obj_SetTile(p, 0);
    func_0202bd6c(p);
}
// rom: 0x0202bbec func_0202bbec (Ent_Tick)
extern "C" void func_0202bbec(Ent26B* p)
{
    if (--p->timer2 == 0) {
        p->state = 3;
        Obj_SetTile(p, p->f2a + 4);
        return;
    }
    if (--p->timer == 0) {
        p->state = 2;
        p->timer = data_020cfc6c[Rand32() & 3];
        Obj_SetTile(p, p->f2a + 4);
    }
    L_020847a0(p);
    Obj_Commit(p);
}

// rom: 0x0202bc80 func_0202bc80 (Calls_fn_0202bd6c)
extern "C" Ent26B* func_0202bc80(Ent26B* r0)
{
    int r1;
    r1 = r0->timer;
    r1 = r1 - 1;
    r0->timer = r1;
    if ((r1 & 255) != 0)
        return r0;
    r1 = 1;
    r0->state = r1;
    return ((Ent26B* (*)(Ent26B*, int))func_0202bd6c)(r0, r1);
}
// rom: 0x0202bca8 func_0202bca8 (Ent_Update)
extern "C" void func_0202bca8(Ent26B* p)
{
    Obj_Commit(p);
    if (p->f29 == 1) {
        Ent26B* e;
        p->f29 = 0;
        e = (Ent26B*)func_02045bd4(p, 4, 0);
        if (e == 0)
            return;
        e->x += data_020cfc7c[p->f2a * 2];
        e->y += data_020cfc7c[p->f2a * 2 + 1];
        e->f2b = p->f2b;
        Ent_PlaySfx(0x2a);
        return;
    }
    if (p->f29 & 0x80) {
        p->state = 2;
        p->timer = 0x1e;
        p->timer2 = (Rand32() & 0x3f) + 0xb4;
        Obj_SetTile(p, p->f2a + 4);
    }
}

// rom: 0x0202bd6c func_0202bd6c (Ent_RollTimers)
extern "C" void func_0202bd6c(Ent26B* p)
{
    s32 r;
    p->timer = data_020cfc70[Rand32() & 3];
    r = Rand32() & 0x18;
    p->f2b = r;
    p->f2a = r >> 3;
    Obj_SetTile(p, p->f2a);
}
