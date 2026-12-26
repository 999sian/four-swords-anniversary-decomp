// src/carve/g_02080560.cpp -- ARM9 0x02080560..0x02083000 (PAL), one carved unit.
// Most remaining functions in this range are top-level assembly transcriptions generated from
// extract/arm9/arm9.bin (tools/asm_void_gen.py rules, ROM literal pools as dcd). Words that move
// between PAL/USA/JPN and every ARM->Thumb blx are raw REGW(pal, usa, jpn) words read from the
// three ROMs; func_02082838 (the per-mode slot-count switch) has different code per region and
// is written three times under REGION_USA / REGION_JPN / PAL.
#include "../region.h"
#include "g_02080560_chomp.h"
#include "g_02080560_fairy.h"
#include "g_02080560_sprite_load.h"
#include "g_02080560_display.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;
struct Bg02082d68 { u16 attr; u16 pad2; u16 pad4; u16 count; void* src; };
struct Flags1c_02080b60 { u32 lo : 14; u32 a : 2; u32 mid : 14; u32 b : 2; };
struct SaveHdr02171df8 { u32 magic; u8 ver; u8 pad5[3]; u8 x8; u8 name[7]; };
struct E02081288 { u8 a; u8 b; u16 c; };
struct E02080e58 { u8 a; u8 b; u16 c; };

extern "C" void Actor_Actor(void);
extern "C" void Calls_fn_02015af8(u16 id);
extern "C" int Cls_0211b0cc__vptr_user13(void*);
extern "C" void DC_FlushRange(const void*, u32);
extern "C" void Display_RestoreCP15(void);
extern "C" u8* En_spawnKind86(int);
extern "C" void Ent_Free(void);
extern "C" s32 Ent_HitTestXY(u32 cell, u32 layer);
extern "C" u8 Ent_InheritDir(u8*, u8*);
extern "C" u32 F_02076858(int, int, int);
extern "C" u8* Func_0204bcc8(void);
extern "C" void Func_020857c8(u8*);
extern "C" void GX_SetBankForSubBG(int);
extern "C" void GXx_SetMasterBrightness_(vu16*, s32);
extern "C" int Game_MgrCheck(void);
extern "C" u8* GetGlobalContext(void);
extern "C" void* GetWirelessSession(void);
extern "C" void Heap_Commit(void);
extern "C" void MI_UncompressLZ16(const void*, void*);
extern "C" void MIi_CpuClear16(u16, void*, u32);
extern "C" void MIi_CpuCopyFast(const void*, void*, u32);
extern "C" void Mode2_ApplyFaceDir(u32 dir);
extern "C" u32 Mode2_FaceCount(void);
extern "C" int Mode2_TimeGate(void);
extern "C" void Msg_ClearBank(int);
extern "C" void Msg_ClearCounters(void);
extern "C" void OS_Init_veneer(void);
extern "C" void Pad_SetBlend(int, int);
extern "C" void Ring_Update(void);
extern "C" void WmManager_instance(void);
extern "C" void _Z11Actor_EnterP3Acti(void*, int);
extern "C" int _Z11Game_IsBusyv(void);
extern "C" void _Z13Actor_Cleanupv(void);
extern "C" int _Z13func_0201c154v(void*);
extern "C" void _Z14R1e_LatchRectsP7R1eRect(void*);
extern "C" void _Z15ResetLayerTablev(void);
extern "C" int _Z16Screen3_IsLoadedv(void);
extern "C" int _Z16Tiny_10_0205b6f0v(void);
extern "C" u32 _Z8GrpA_GetiPj(int, u32*);
extern "C" void _Z9Main_FreePv(void*);
extern "C" void a5_sound(u32);
extern "C" void func_02012c3c(void);
extern "C" void func_02012c40(void);
extern "C" void func_02012e68(void);
extern "C" void func_02012eec(int, int, int);
extern "C" void func_020148f0(int);
extern "C" void func_02014af4(int);
extern "C" void func_0201500c(unsigned int banks);
extern "C" void func_02015120(int);
extern "C" void func_02015448(void);
extern "C" void func_02015af8(const void*, void*, u32);
extern "C" void func_02015b10(unsigned int fill, void* destination, unsigned int bytes);
extern "C" void func_020198e4(void* info);   // fills the 0x58-byte firmware owner info
extern "C" void func_02019dd4(void);
extern "C" void func_0201c0e0(void);
extern "C" void func_02021a10(void);
extern "C" int func_02028fe8(void);
extern "C" void func_0202903c(void);
extern "C" void func_02029650(void);
extern "C" void func_02029a50(void*, u32);
extern "C" u16 func_02029ab8(u16, void*, int);
extern "C" void func_02029b38(int);
extern "C" void func_02029d0c(int, int);
extern "C" void func_02029fe8(u16);
extern "C" void func_0202a568(void*);
extern "C" void func_0202a60c(void);
extern "C" u32 func_0202a754(u32, u32);
extern "C" s16* func_0202abb8(void*, int);
extern "C" void func_02049a28(void);
extern "C" void func_02049eb8(void);
extern "C" void func_0204a0b4(void);
extern "C" void func_0204bb9c(void);
extern "C" void func_0204bbb8(void);
extern "C" void func_0204c178(int, void*);
extern "C" void func_0204fd40(u8*);
extern "C" void func_0204ff68(u8*);
extern "C" void func_02050280(u8*);
extern "C" void func_02050504(int, int);
extern "C" void func_02056174(void*);
extern "C" int func_02056188(void*);
extern "C" void func_02056f0c(void);
extern "C" void func_02076a20(u8*, int, int);
extern "C" void func_02080b60(u8* e);
extern "C" u32 func_02080d70(void);
extern "C" void func_02080e58(void);
extern "C" void func_02080ed4(void);
extern "C" void func_0208121c(u8* o, u8* e);
extern "C" void func_02081288(E02081288* e, u32 id, u32 n);
extern "C" u8 func_02081318(u32);
extern "C" s32 func_02081a8c(u8* a, u8* b, s32 speed);
extern "C" u32 func_02081b64(void);
extern "C" void func_02081c50(void);
extern "C" unsigned int func_02082008(void);
extern "C" u32 func_02082054(void);
extern "C" void func_02082094(u16 id);
extern "C" void func_02082598(void);
extern "C" void func_020828d4(void);
extern "C" void func_0208294c(void);
extern "C" void func_02082994(void);
extern "C" void func_02082d68(u8* q);
extern "C" void func_02082ee0(int mode);
extern "C" void func_0209a674(void*, int, int);
extern "C" int func_0209b78c(void);
extern "C" void func_0218a860(int);
extern "C" void* getDataSize(void*, u32*, u32);

extern "C" unsigned char g_count_0212c7c8;
extern "C" const unsigned short g_0212c584[];

// --- C conversion data refs (Slice04) ---
extern "C" u8 data_021351a0[];
extern "C" u8 data_0212c4c8[];
extern "C" u8 data_0212c56c[];
extern "C" u8 a26_ccb0[];
extern "C" u8 data_0212c4b8[];
extern "C" u8 data_020dd980[];
extern "C" u8 g_mode500[];
extern "C" u8 data_0212c4dc[];
extern "C" u8 g_entTick[];
extern "C" u8 SessionState[];
extern "C" u8 g_0217D384[];
extern "C" u8 g_0212c7c8[];
extern "C" void _Z15Main_AllocAlignji(void);
extern "C" u8 data_02117bc4[];
extern "C" u8 g_0212c5ac[];
extern "C" u8 g_021355a0[];
extern "C" const u16 data_02117e64[];
extern "C" const u16 data_02117e10[];
extern "C" u8 g_stageSlots[];
extern "C" u8 g_mainMode[];
extern "C" u8 data_0212c4bc[];
extern "C" u8 a26_c570[];
extern "C" u8 data_02117bb8[];
extern "C" u8 data_020f2a1c[];
extern "C" u8 g_subMode;
extern "C" void (*const PTR_SubModeExit[])(void);
extern "C" u8 data_0212c4f0;
extern "C" u8 g_subModeReq;
extern "C" void (*const data_02117ec4[])(void);
extern "C" u8 data_02117e18[];
extern "C" u8 g_0212c564[];
extern "C" u8 g_0212c75c[];
extern "C" void func_0208309c(void);
extern "C" void func_020830ec(void);
extern "C" u8 data_0212c57c[];
extern "C" u8 data_02171e2c[];
extern "C" void func_0218a804(void*);
extern "C" void func_02082f90(void);
extern "C" s32 L_02086220(s32, s32);
extern "C" u8 data_020d7e58[];
extern "C" u8 data_021349c0[];
extern "C" u8 g_02171df8[];
extern "C" u8 s_saveSlotName_GoGameS[];
extern "C" u8 s_saveHeaderTemplate_S4FT[];
extern "C" u8 En_table[];
extern "C" u8 data_02171df8[];
extern "C" u8 g_0212c6f0[];
extern "C" u8 data_0212c50c[];
extern "C" u8 g_0212dd90[];
extern "C" u8 a26_c4e0[];
extern "C" u8 data_02134914[];
extern "C" u8 data_02134910[];
extern "C" u8 data_02134908[];
extern "C" u8 g_mainWorkBuffer[];
extern "C" u8 data_02134918[];
extern "C" u8 data_02134904[];
extern "C" u8 a26_c528[];
extern "C" u8 data_02134928[];
extern "C" u8 data_02117e2c[];
extern "C" u8 data_0212c648[];
extern "C" u8 g_mainInitState[];
extern "C" u8 data_020dd1f0[];
extern "C" void L_020845b0(u32, void*, u16);
extern "C" u8 data_0212c4f8[];
extern "C" u8 data_02117e0c[];
extern "C" u8 g_tiles[];
extern "C" u8 g_0212c618[];
extern "C" u8 data_020ce4d0[];
extern "C" u8 data_0212c558[];
extern "C" u8 g_02134954[];
extern "C" u8 En_fxTable[];
extern "C" const u32 data_020dd040[];
extern "C" const u32 data_020dd04c[];
extern "C" void List_Insert(void*);
extern "C" void func_02089988(void*);
// --- end ---

extern "C" void SDK_020841b0(u8*);
extern "C" int L_020856cc(u8*, int);
extern "C" void A6_Recompute(u8*);
extern "C" int SDK_02083ccc(u8*, int, int);
extern "C" int L_02083d28(u8*);
extern "C" int L_02083d18(u8*, int, int);
extern "C" void L_02085f98(u8*, int);
extern "C" void lbl_0208ae78(u8*);
extern "C" void thumb_02086168(u8*);
extern "C" u16 MapTileAt2(u16 cell, u16 layer);
extern "C" int L_02083e54(u32 tile);
extern "C" const signed char data_020dd038[];
extern "C" u8 g_0212ceb5[];

// Bit fields of the actor render word at +0x1c and the flag byte at +0x5e.
struct Bits1c_0208139c { u32 mode : 2; u32 b2 : 4; u32 b6 : 2; u32 b8 : 6; u32 b14 : 2; u32 b16 : 4; u32 b20 : 4; u32 b24 : 6; u32 b30 : 2; };
struct Lo2_0208139c { u8 lo : 2; u8 rest : 6; };
#define F39C_B(p) ((Bits1c_0208139c*)((u8*)(p) + 0x1c))

#pragma arm on

// rom: 0x02080560 func_02080560
// Per-frame tick of a carried object (e) and its link t (+0x58).  Drop tests via the Thumb tile
// queries, hand-off of position/bits to t, and the free/respawn outcomes of L_02083d18's tile kind.
struct B8b_02080560 { u8 lo : 2; u8 kind : 2; u8 rest : 4; };
#define CELL_02080560(y, x) ((u16)(((x) >> 4) | (((y) >> 4) << 6)))
// rom: 0x02080560 func_02080560
// Per-frame update of one enemy entity `e`. Runs the entity's behaviour while it is alive,
// handles death (freeing the entity and its effect), the "bump" reaction against the player
// and the child/owner bookkeeping when the entity is spawned or replaced. `t` is the effect
// record attached at e+0x58; `owner` is the entity table entry for e's type.
extern "C" void func_02080560(u8* e)
{
    u8* owner;
    u8* t;
    t = *(u8**)(e + 0x58);
    owner = *(u8**)(En_fxTable + e[0xa] * 0x94);
    if (t[0x14] != 2) {
        SDK_020841b0(e);
        ((void (*)(void*))Ent_Free)(e);
        return;
    }
    if (e[0x41] & 0x80) e[0x2b] = 0xff;
    if (*(s32*)(e + 0xc) != 0) {
        if (e[0x42] & 0x80) {
            e[0x42] = 0;
            e[0x2b] = e[0x3e];
        }
        if (t[8] == 1 || t[8] == 3) {
            A6_Recompute(e);
            if (t[8] == 1) {
                if (SDK_02083ccc(e, data_020dd038[e[0x2b] >> 2], data_020dd038[(e[0x2b] >> 2) + 1]) == 0x2d)
                    e[0x2b] = 0xff;
                if (SDK_02083ccc(t, 0, 0) == 6) {
                    u8* f = (u8*)F_02076858(0x39, 0, 0);
                    if (f != 0) {
                        u16 cell = CELL_02080560(*(s16*)(t + 0x36), *(s16*)(t + 0x32));
                        *(u16*)(f + 0x32) = ((cell & 0x3f) << 4) | 8;
                        *(u16*)(f + 0x36) = ((cell & 0xfc0) >> 2) | 8;
                        *(u16*)(f + 0x50) = *(u16*)(t + 0x50);
                    }
                }
            }
        } else if (SDK_02083ccc(e, data_020dd038[e[0x2b] >> 2], data_020dd038[(e[0x2b] >> 2) + 1]) == 0x47) {
            func_0204fd40(e);
        } else if (Ent_HitTestXY(CELL_02080560(*(s16*)(e + 0x36) + 6, *(s16*)(e + 0x32)), *(u16*)(e + 0x50)) == 0) {
            int k = L_02083d28(e);
            if (k != 0x24 && k != 0x26) A6_Recompute(e);
        }
        if (L_020856cc(e, 0x2000) == 0) {
            *(u32*)(t + 0x10) = *(u32*)(e + 0x10);
            *(u32*)(t + 0x30) = *(u32*)(e + 0x30);
            *(u32*)(t + 0x34) = *(u32*)(e + 0x34);
            *(u32*)(t + 0x38) = *(u32*)(e + 0x38);
            {
                int k = L_02083d18(e, 0, 3);
                switch (k) {
                case 0x20: case 0x21: case 0x24: case 0x25:
                    if (t[8] != 1) {
                        *(s16*)(e + 0x36) += 3;
                        switch (k) {
                        case 0x21: func_02076a20(e, 0, 0); break;
                        case 0x25: func_02076a20(e, 0xc, 0); break;
                        case 0x20: case 0x24: func_02076a20(e, 0xb, 0); break;
                        }
                        t[0x15] = 4;
                    } else {
                        t[0x15] = 3;
                    }
                    SDK_020841b0(e);
                    ((void (*)(void*))Ent_Free)(e);
                    break;
                default:
                    if (*(u8**)(e + 0x58) == e) {
                        if (e[0xb] != 0) {
                            if (e[0xb] == 0xf) {
                                func_02076a20(e, e[0x17], 0x80);
                            } else {
                                u8* n = Func_0204bcc8();
                                if (n != 0) {
                                    n[9] = e[0xb];
                                    n[8] = 6;
                                    n[0xa] = e[0x17];
                                    *(u32*)(n + 0x30) = *(u32*)(e + 0x30);
                                    *(u32*)(n + 0x34) = *(u32*)(e + 0x34);
                                    *(u32*)(n + 0x38) = *(u32*)(e + 0x38);
                                    func_0204c178(6, n);
                                }
                            }
                        }
                        SDK_020841b0(e);
                        ((void (*)(void*))Ent_Free)(e);
                    } else if (e[0x17] != 0 || (t[8] == 6 && t[9] == 5)) {
                        if (e[0x17] == 1) L_02085f98(owner, 0xa);
                        t[0x15] = 3;
                        lbl_0208ae78(e);
                        F39C_B(t)->b14 = F39C_B(e)->b14;
                        F39C_B(t)->b30 = F39C_B(e)->b30;
                        SDK_020841b0(e);
                        ((void (*)(void*))Ent_Free)(e);
                    } else {
                        L_02085f98(owner, 0xa);
                        e[0x17]++;
                        *(u32*)(e + 0x10) = 0x10000;
                        *(s32*)(e + 0xc) >>= 1;
                    }
                    break;
                }
            }
            if (t[8] != 1) return;
            {
                u16 tile = MapTileAt2(CELL_02080560(*(s16*)(t + 0x36) - *(u16*)(data_0212c648 + 0x1a),
                                                    *(s16*)(t + 0x32) - *(u16*)(data_0212c648 + 0x18)),
                                      *(u16*)(t + 0x50));
                if (L_02083e54(tile) != 0x43) return;
                if (tile != ((B8b_02080560*)(En_table + t[0xa] * 0x94 + 0x8b))->kind + 0x176)
                    (En_table + 0x32)[t[0xa] * 0x94] = 1;
            }
        } else {
            thumb_02086168(e);
            func_0204ff68(e);
            *(u32*)(t + 0x30) = *(u32*)(e + 0x30);
            *(u32*)(t + 0x34) = *(u32*)(e + 0x34);
            *(u32*)(t + 0x38) = *(u32*)(e + 0x38);
            *(u16*)(t + 0x50) = *(u16*)(e + 0x50);
            F39C_B(t)->b30 = F39C_B(e)->b30;
            F39C_B(t)->b14 = F39C_B(e)->b14;
            if (*(u16*)(t + 0x50) & 0x4000) {
                u16 tile = MapTileAt2(CELL_02080560(*(s16*)(t + 0x36) + 0xf, *(s16*)(t + 0x32)), *(u16*)(t + 0x50));
                if (SDK_02083ccc(t, 0, 0xf) == 0x4009 || (tile >= 0x109 && tile <= 0x10c)) {
                    F39C_B(t)->b30 = 2;
                    F39C_B(t)->b14 = F39C_B(t)->b30;
                }
            }
            *(u32*)(t + 0x10) = *(u32*)(e + 0x10);
            t[0x2b] = e[0x2b];
            return;
        }
    } else {
        if (owner[0x29] & 1) {
            L_02085f98(*(u8**)(En_fxTable + e[0xa] * 0x94), 0xc2);
            func_02080b60(e);
            return;
        }
        if (g_0212ceb5[e[0xa] * 0x94] != 0 && owner[0x71] == 0) return;
        func_02080b60(e);
        e[0x2b] = 0xff;
        *(u32*)(e + 0x10) = 0;
    }
}

// rom: 0x02080b54 func_02080b54
extern "C" void func_02080b54(void* a)
{
    ((void (*)(void*))Ent_Free)(a);
}

// rom: 0x02080b60 func_02080b60
extern "C" void func_02080b60(u8* e)
{
    u8* p = *(u8**)(En_fxTable + e[0xa] * 0x94);
    u8 k = e[0x1a] >> 4;
    u8* t = *(u8**)(e + 0x58);
    *(u32*)(p + 0x6c) = 0;
    if (*(u16*)(e + 0x64) == t[8] && *(u16*)(e + 0x66) == t[9]) {
        {
            u8* t2 = *(u8**)(e + 0x58);
            if (t2 != e) {
                t2[0x15] = 2;
                t = t2;
            } else {
                e[0x2e] = 4;
            }
        }
        ((Flags1c_02080b60*)(e + 0x1c))->a = ((Flags1c_02080b60*)(p + 0x1c))->a;
        ((Flags1c_02080b60*)(e + 0x1c))->b = ((Flags1c_02080b60*)(p + 0x1c))->b;
        *(u32*)(e + 0x48) = *(u32*)(t + 0x48);
        *(u32*)(e + 0xc) = data_020dd040[k];
        *(u32*)(e + 0x10) = data_020dd04c[k];
        *(s16*)(e + 0x3a) = *(s16*)(t + 0x3a);
        *(s16*)(e + 0x36) = *(s16*)(p + 0x36);
        *(s16*)(e + 0x32) = *(s16*)(p + 0x32);
        *(u16*)(e + 0x50) = *(u16*)(p + 0x50);
        e[0x44] = 3;
        e[0x46] = 0xc;
        e[0x40] = 0x17;
        e[0x3c] = p[0x3c];
        e[0x3f] = 1;
        List_Insert(e);
        return;
    }
    func_02089988(En_table + e[0xa] * 0x94);
    ((void (*)(void*))Ent_Free)(e);
}

// rom: 0x02080ca4 func_02080ca4
extern "C" void func_02080ca4(void)
{
    u8* p = a26_ccb0 + ((data_0212c4c8[0] ^ 1) << 8);
    while (p < *(u8**)a26_c570) {
        p = ((u8* (**)(u8*))data_02117bb8)[*p++](p);
    }
    *(u8**)a26_c570 = a26_ccb0 + ((data_0212c4c8[0] ^ 1) << 8);
}

// rom: 0x02080d18 func_02080d18
extern "C" u8* func_02080d18(u8* p)
{
    MIi_CpuCopyFast((const void*)(p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24)),
                    (void*)(p[4] + (p[5] << 8) + (p[6] << 16) + (p[7] << 24)),
                    p[8] + (p[9] << 8));
    return p + 0xa;
}

// rom: 0x02080d70 func_02080d70
extern "C" u32 func_02080d70(void)
{
    return *(u32*)data_0212c56c < (u32)(a26_ccb0 + data_0212c4c8[0] * 0x100 + 0xf6);
}

// rom: 0x02080da8 func_02080da8
extern "C" u8* func_02080da8(u8* p)
{
    void* src = (void*)(p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24));
    MIi_CpuCopyFast(src, (void*)(p[4] + (p[5] << 8) + (p[6] << 16) + (p[7] << 24)),
                    p[8] + (p[9] << 8));
    func_0202a568(src);
    return p + 0xa;
}

// rom: 0x02080e0c func_02080e0c
extern "C" u8* func_02080e0c(u8* p)
{
    MI_UncompressLZ16((const void*)(p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24)),
                      (void*)(p[4] + (p[5] << 8) + (p[6] << 16) + (p[7] << 24)));
    return p + 0xa;
}

// rom: 0x02080e58 func_02080e58
extern "C" void func_02080e58(void)
{
    u8 i;
    E02080e58* t = (E02080e58*)data_021351a0;
    func_02029a50(t, 0x100);
    func_02029a50(data_020f2a1c, 0x100);
    for (i = 0; i < 8; i++) {
        t[i].a = 0xff;
        t[i].b = 0xff;
    }
    for (i = 0x2b; i < 0x40; i++) {
        ((E02080e58*)data_021351a0)[i].a = 0xff;
        ((E02080e58*)data_021351a0)[i].b = 0xff;
    }
}

// Loads the next queued sprite graphics into VRAM, at most one file per call, and queues the file
// that follows it, if any, for the slots after it. Some files are replaced for the graphics variant.
// gGraphicsVariant goes through the block's scalar alias: mwcc then orders the read after the
// `size = 0` store (as an array access it is hoisted above it).
extern "C" void func_02080ed4(void)
{
    u8 slot;
    for (slot = SPRITE_SLOT_FIRST; slot < SPRITE_SLOT_END; slot++) {
        if (gSpriteLoadQueue[slot] == 0) continue;
        if (!VramCommands_HasRoom()) continue;
        SpriteGraphicsLoad* load = gSpriteLoadQueue[slot];
        u16 file = (s16)(load->file & GRAPHICS_LOAD_FILE);
        u32 size = 0;
        if (gGraphicsVariant >= GRAPHICS_VARIANT_6) {
            switch (file) {
            case 0xd9: case 0xe0: case 0xe7: case 0xed: file = 0x114; break;
            case 0xda: case 0xe1: case 0xe8: case 0xee: file = 0x115; break;
            case 0xdb: case 0xe2: case 0xe9: case 0xef: file = 0x116; break;
            }
        } else {
            file = Graphics_GetVariantFile(file, gGraphicsVariantFiles, GRAPHICS_VARIANTS);
        }
        void* graphics = getDataSize(GetGlobalContext(), &size, file);
        Vram_Copy(SPRITE_VRAM + (slot << SPRITE_SLOT_SHIFT), graphics, size);
        gSpriteLoadQueue[slot] = 0;
        if (!(load->file & GRAPHICS_LOAD_MORE)) {
            FairySceneTileSlot* slots = gSpriteTileSlots;
            slots[slots[slot].slot & TILE_SLOT_INDEX].slot &= (u8)~TILE_SLOT_LOADING;
            return;
        }
        gSpriteLoadQueue[(u8)(slot + (u8)((load->size + 0x1ff) >> SPRITE_SLOT_SHIFT))] = load + 1;
        return;
    }
}

// rom: 0x02081088 F_02081088
extern "C" u32 F_02081088(u8* o, u32 id)
{
    u8* e;
    u8 n;
    e = data_021351a0;
    do {
        if ((*(u16*)(e + 2) & 0xff) == id) {
            func_0208121c(o, e);
            return 0;
        }
        e += 4;
    } while (e < data_021351a0 + 0xac);
    n = func_02081318(id);
    e = data_021351a0 + 0x20;
    do {
        if (e[1] == 0) {
            u8 j;
            for (j = 0; j < n; j++) {
                if (e[j * 4 + 1] != 0) break;
            }
            if (j == n) {
                func_02081288((E02081288*)e, id, n);
                func_0208121c(o, e);
                return 0;
            }
        }
        e += 4;
    } while (e < data_021351a0 + 0xac);
    return 0xff;
}

// rom: 0x02081160 F_02081160
extern "C" void F_02081160(u8* p)
{
    u8 id = p[0x53];
    u8* e;
    if (id == 0) return;
    e = data_021351a0 + id * 4;
    if ((e[0] & 0x3f) != id) return;
    do {
        if (e[1] != 0) e[1]--;
        e += 4;
    } while ((e[0] & 0x3f) == id);
}

// rom: 0x020811a8 func_020811a8
extern "C" u32 func_020811a8(u8* p)
{
    return data_021351a0[p[0x53] * 4] & 0x40;
}

// rom: 0x020811c0 func_020811c0
extern "C" u8 func_020811c0(void)
{
    u8 best = 0;
    u8* e = data_021351a0 + 0x20;
    do {
        if (e[1] == 0) {
            u8 n = 0;
            do {
                e += 4;
                n++;
            } while (e[1] == 0);
            if (best < n) best = n;
        }
        e += 4;
    } while (e < data_021351a0 + 0xac);
    return best;
}

// rom: 0x0208121c func_0208121c
extern "C" void func_0208121c(u8* o, u8* e)
{
    u32 t = (u32)(e[0] << 26) >> 22;
    s32 n;
    o[0x20] = (u8)t;
    *(u32*)(o + 0x1c) = (*(u32*)(o + 0x1c) & ~0xc0) | ((u32)((t >> 8) << 30) >> 24);
    o[0x53] = e[0] & 0x3f;
    n = (*(u16*)(e + 2) & 0xff00) >> 8;
    while (n-- > 0) {
        e[1]++;
        e += 4;
    }
}

// rom: 0x02081288 func_02081288
extern "C" void func_02081288(E02081288* e, u32 id, u32 n)
{
    u8 k = (u8)((u32)((u8*)e - data_021351a0) >> 2);
    u8 i;
    vu32 dummy;
    for (i = 0; i < n; i++) {
        e[i].a = (u8)(k | 0x80);
        e[i].b = 0;
        e[i].c = 0;
    }
    e->c = (u16)(((n << 8) & 0xff00) | (id & 0xff));
    dummy = *(vu32*)0x04000000;
    {
        u32 v = ((u32*)data_02117bc4)[id];
        u32* d = (u32*)data_020f2a1c;
        dummy;
        d[k] = v;
    }
}

// rom: 0x02081318 func_02081318
struct FE_02081318 { u32 flags; u32 size; };
extern "C" u8 func_02081318(u32 id)
{
    FE_02081318* e;
    u8 n;
    n = 0;
    e = ((FE_02081318 **) data_02117bc4)[id] - 1;
    do {
        e++;
        n += (u8) ((e->size + 0x1ff) >> 9);
    } while (e->flags & 0x80000000);
    return n;
}

// rom: 0x02081360 func_02081360
extern "C" void func_02081360(u8* a)
{
    if (data_0212c4b8[0] == 0)
        ((void (**)(u8*))data_020dd980)[a[0x14]](a);
    Func_020857c8(a);
}

extern "C" void Obj_SetTile(void*, u8);
extern "C" void Ent_PlaySfx(int);
extern "C" u8 data_020dd988[];
extern "C" u8 data_0212ceed[];   // g_players + 0x3d, 0x94-byte records
// Sets up one part of a player's Chain Chomp, on top of the player. Every link spawns the next part, up to
// the head; the head also loads its graphics, can be touched, and barks.
// rom: 0x0208139c func_0208139c
extern "C" void func_0208139c(u8* self)
{
    ChompPart* part = (ChompPart*)self;
    ChompPart* owner = *(ChompPart**)(En_fxTable + part->player * PLAYER_STRIDE);
    part->state++;
    part->sprite.visible = 1;
    part->sprite.palette = 4;
    part->spriteBank = CHOMP_SPRITE_BANK;
    part->speed = CHOMP_SPEED_WANDER;
    part->x = owner->x;
    part->y = owner->y - 1;
    part->z = owner->z;
    part->layer = owner->layer | 0xc000;
    part->sprite.tileHigh = owner->sprite.tileHigh;
    part->tileLow = owner->tileLow + 0x10;
    part->sprite.b20 = 1;
    part->sprite.palette = part->sprite.b20;
    part->linkLength = CHOMP_LINK_LENGTH;
    if (part->index & CHOMP_HEAD) {
        u32 size;
        part->searchTimer = CHOMP_SEARCH_FRAMES;
        if (part->towardHead) part->towardHead->towardPlayer = part;
        part->sprite.b14 = owner->sprite.b14 - 1;
        part->sprite.b30 = 1;
        part->damage = 10;
        part->pushForce = 0xf;
        part->unk40 = 0x13;
        part->unk3F = 0x1d;
        part->hitFlags = (owner->hitFlags + 1) & 0x7f;
        part->unk5C = owner->unk5C;
        part->hitbox = chomp_hitbox;
        List_Insert(part);
        part->unk2E = 4;
        Obj_SetTile(part, CHOMP_TILE_HEAD);
        {
            // each player's chomp has its own 0x400 bytes of sprite tiles
            void* graphics = getDataSize(GetGlobalContext(), &size, CHOMP_GFX);
            L_020845b0(0x6400000 + 0x200 + (part->player << 10), graphics, size);
        }
        Ent_PlaySfx(SFX_CHOMP_BARK);
    } else {
        part->sprite.b14 = owner->sprite.b14;
        part->unk5E.lo = 0;
        part->sprite.b30 = owner->sprite.b30;
        Obj_SetTile(part, CHOMP_TILE_LINK);
    }
    if (part->index < CHOMP_LINKS) {
        part->towardHead = (ChompPart*)EntPool_AllocPrimary();
        if (part->towardHead) {
            part->towardHead->towardPlayer = part;
            part->towardHead->objKind = CHOMP_OBJ_KIND;
            part->towardHead->objClass = CHOMP_OBJ_CLASS;
            part->towardHead->player = part->player;
            part->towardHead->index = part->index + 1;
            if (part->index == CHOMP_LINKS - 1) {
                part->towardHead->index |= CHOMP_HEAD;
                player_chomp_state[part->player * PLAYER_STRIDE] = CHOMP_OUT;
            }
            EntList_LinkTail(CHOMP_OBJ_LIST, part->towardHead);
        }
    }
    if (part->index == 0) part->towardPlayer = owner;
}

extern "C" void Obj_Commit(u8*);
extern "C" int L_02085a88(u8*, u8*, int, int);
extern "C" u32 Rand32(void);
extern "C" void lbl_0208ae30(u8*);
extern "C" u8 g_players[];
extern "C" u8 data_0212c6d0[];   // circular actor list sentinel, next at +4
// Per-frame update of one part of a player's Chain Chomp. The head hops about, looks for something to
// bite every two seconds (an object, or another player) and lunges at it for a few hops; it pulls the
// links along, and the link next to the player holds the chain back. Once recalled, the chain gets
// shorter until the head reaches the player, and every part is freed.
// rom: 0x02081640 func_02081640
extern "C" void func_02081640(u8* self)
{
    enum { CHOMP_HEAD = 0x80 };                 // in ChompPart::index
    enum { CHOMP_NONE = 0, CHOMP_RECALLED = 2 };  // the player's data_0212ceed
    enum { SEARCH_FRAMES = 120, SEARCH_RANGE = 48, LUNGE_HOPS = 3 };
    enum { SPEED_WANDER = 0x180, SPEED_LUNGE = 0x300 };
    enum { CAN_HIT = 0x80, TOUCHED = 0x80 };
    enum { PLAYER_STRIDE = 0x94, SFX_BARK = 0x51 };
    struct ChompPart {
        u8 pad00[0xa];
        u8 player;                  // whose it is
        u8 index;                   // 0 is the link next to the player; the head has CHOMP_HEAD set
        u32 speed;
        u32 zSpeed;
        u8 pad14;
        u8 lunging;                 // 1 while the head goes for its target
        u8 pad16;
        u8 searchTimer;
        u8 pad18[0x12];
        u8 facing;
        u8 angle;                   // the direction it moves in
        u8 pad2C[0x10];
        u8 hitFlags;                // CAN_HIT
        u8 unk3D;
        u8 pad3E[3];
        u8 contact;                 // TOUCHED, and what kind of thing it was
        u8 pad42[0xa];
        u8* contactObject;
        u8 pad50[4];
        ChompPart* towardPlayer;    // the player's own object for the first link
        ChompPart* towardHead;
        u8 pad5C[2];
        Lo2_0208139c unk5E;
        u8 pad5F[5];
        u8* target;
        u16 lungeHops;              // hops left before it gives up on the target
        s16 linkLength;             // how far apart two parts can be, 8.8 fixed point
    };

    ChompPart* chomp = (ChompPart*)self;
    u8 state = data_0212ceed[chomp->player * PLAYER_STRIDE];
    u8* owner = *(u8**)(En_fxTable + chomp->player * PLAYER_STRIDE);
    ChompPart* part;
    if (state == CHOMP_NONE) {
        ((void (*)(void*))Ent_Free)(chomp);
        SDK_020841b0((u8*)chomp);
        return;
    }
    if ((chomp->contact & TOUCHED) && !(chomp->contact & 0x7f))
        func_02050504(chomp->contactObject[0xa], 0xb);
    if (chomp->index & CHOMP_HEAD) {
        chomp->unk3D = 0;
        Obj_Commit((u8*)chomp);
        if (chomp->searchTimer-- == 0) {
            // the list head is held in a local: that gives the ROM's register for the sentinel
            u8* head = data_0212c6d0;
            u8* object;
            chomp->searchTimer = SEARCH_FRAMES;
            for (object = *(u8**)(head + 4); object != head; object = *(u8**)(object + 4)) {
                if (object == chomp->target) continue;
                if (!L_02085a88((u8*)chomp, object, SEARCH_RANGE, SEARCH_RANGE)) continue;
                if (!(object[0x3c] & CAN_HIT)) continue;
                chomp->angle = Ent_InheritDir((u8*)chomp, object);
                func_02050280((u8*)chomp);
                Obj_SetTile(chomp, (chomp->facing >> 1) + 9);
                chomp->speed = SPEED_LUNGE;
                chomp->lunging = 1;
                chomp->target = object;
                chomp->lungeHops = LUNGE_HOPS;
                chomp->hitFlags |= CAN_HIT;
                Ent_PlaySfx(SFX_BARK);
                break;
            }
            if (chomp->lunging != 1) {
                GetGlobalContext();
                if (_Z11Game_IsBusyv() != 0) {
                    u8 i;
                    for (i = 0; i < g_0212c7c8[0]; i++) {
                        if (i == chomp->player || *(u8**)(g_players + i * PLAYER_STRIDE + 0x28) == chomp->target) continue;
                        if (L_02085a88((u8*)chomp, *(u8**)(g_players + i * PLAYER_STRIDE + 0x28), SEARCH_RANGE, SEARCH_RANGE)) {
                            chomp->angle = Ent_InheritDir((u8*)chomp, *(u8**)(En_fxTable + i * PLAYER_STRIDE));
                            func_02050280((u8*)chomp);
                            Obj_SetTile(chomp, (chomp->facing >> 1) + 9);
                            chomp->speed = SPEED_LUNGE;
                            chomp->lunging = 1;
                            chomp->target = *(u8**)(En_fxTable + i * PLAYER_STRIDE);
                            chomp->lungeHops = LUNGE_HOPS;
                            chomp->hitFlags |= CAN_HIT;
                            break;
                        }
                    }
                }
            }
            if (chomp->lunging != 1) chomp->target = 0;
        }
        if (chomp->lunging == 1 && (chomp->contact & TOUCHED) && chomp->contactObject == chomp->target)
            chomp->target = 0;
        func_0204fd40((u8*)chomp);
        for (part = chomp; part->index != 0; part = part->towardPlayer)
            func_02081a8c((u8*)part->towardPlayer, (u8*)part, chomp->linkLength);
        if ((data_0212ceed[chomp->player * PLAYER_STRIDE] & CHOMP_RECALLED) && L_02085a88((u8*)chomp, owner, 2, 2))
            data_0212ceed[chomp->player * PLAYER_STRIDE] = CHOMP_NONE;
        // In the air until the hop ends
        if (L_020856cc((u8*)chomp, 0x2000) != 0) return;
        chomp->zSpeed = 0x10000;
        if (chomp->lunging != 1) {
            chomp->speed = SPEED_WANDER;
            chomp->angle = Rand32() & 0x9f;
            func_02050280((u8*)chomp);
            Obj_SetTile(chomp, (chomp->facing >> 1) + 9);
            return;
        }
        if (chomp->lungeHops-- == 0) {
            chomp->lunging = 0;
            chomp->hitFlags &= ~CAN_HIT;
            return;
        }
        if (chomp->target) chomp->angle = Ent_InheritDir((u8*)chomp, chomp->target);
        func_02050280((u8*)chomp);
        Obj_SetTile(chomp, (chomp->facing >> 1) + 9);
        return;
    }
    lbl_0208ae30((u8*)chomp);
    chomp->unk5E.lo = 1;
    if ((data_0212ceed[chomp->player * PLAYER_STRIDE] & CHOMP_RECALLED) && chomp->linkLength != 0) chomp->linkLength -= 0x80;
    if (chomp->index != 0) return;
    func_02081a8c((u8*)chomp, (u8*)chomp->towardPlayer, chomp->linkLength);
    for (part = chomp; !(part->index & CHOMP_HEAD); part = part->towardHead)
        func_02081a8c((u8*)part->towardHead, (u8*)part, chomp->linkLength);
}

// rom: 0x02081a8c func_02081a8c
#define ABS_02081a8c(x) ((x) < 0 ? -(x) : (x))
// Steps actor a toward b by `speed` along the atan2 heading; returns the x+y moved.
extern "C" s32 func_02081a8c(u8* a, u8* b, s32 speed)
{
    s32 vx, dx, mx, vy, dy;
    s32 ang = L_02086220((s16) (*(s16 *) (b + 0x32) - *(s16 *) (a + 0x32)), (s16) (*(s16 *) (b + 0x36) - *(s16 *) (a + 0x36)));
    dx = *(s32 *) (b + 0x30) - *(s32 *) (a + 0x30);
    dy = *(s32 *) (b + 0x34) - *(s32 *) (a + 0x34);
    vx = speed * ((s16 *) data_020d7e58)[ang];
    mx = dx - vx;
    if (ABS_02081a8c(dx) - ABS_02081a8c(vx) <= 0)
        mx = 0;
    vy = -(speed * ((s16 *) data_020d7e58)[ang + 0x40]);
    speed = dy - vy;
    if (ABS_02081a8c(dy) - ABS_02081a8c(vy) <= 0)
        speed = 0;
    *(s32 *) (a + 0x30) += mx;
    *(s32 *) (a + 0x34) += speed;
    return mx + speed;
}

// rom: 0x02081b64 func_02081b64
extern "C" u32 func_02081b64(void)
{
    s32 i;
    for (i = 0; i < g_0212c7c8[0]; i++) {
        if ((*(u32*)(g_0212c7c8 + i * 8 + 0x28) & 0x200) == 0) return 0;
    }
    return 1;
}

// rom: 0x02081ba4 _Z10MainMode04v
extern "C" void _Z10MainMode04v(void)
{
    switch (g_mode500[0]) {
    case 0:
    case 4:
        ((void (**)(void))data_02117e18)[g_mode500[0]]();
        break;
    case 1:
    case 2:
    case 3:
        if (func_02028fe8() == 0) break;
        func_02029650();
        ((void (**)(void))data_02117e18)[g_mode500[0]]();
        (*(void (**)(void))g_0212c564)();
        func_02056f0c();
        Ring_Update();
        func_0208309c();
        func_02080ed4();
        func_020830ec();
        func_0202903c();
        break;
    }
    *(u16*)g_0212c75c = *(u16*)g_0212c75c & 0xf7ff;
}

// rom: 0x02081c50 func_02081c50
extern "C" void func_02081c50(void)
{
    u8 i = 0;
    s16* pos = func_0202abb8(data_02117e2c, i);
    for (; i < g_0212c7c8[0]; i++) {
        u8* e = En_spawnKind86(i);
        *(s16*)(e + 0x32) = pos[0];
        *(s16*)(e + 0x36) = 0x178;
        *(u32*)(e + 0x1c) = (*(u32*)(e + 0x1c) & ~3) | 1;
        *(u32*)(e + 0x1c) = (*(u32*)(e + 0x1c) & ~0xc0000000) | 0x40000000;
        e[0x2a] = 0;
        *(u32*)(e + 0x1c) = (*(u32*)(e + 0x1c) & ~0xc000) | 0x8000;
        e[0x2e] = 3;
        e[0x5e] = (e[0x5e] & ~0xc) | 4;
        (En_table + i * 0x94)[0xc] = 2;
        (En_table + i * 0x94)[0x38] = (u8)pos[1];
        (En_table + i * 0x94)[0x39] = (u8)(pos[1] >> 8);
        pos += 2;
    }
    *(u32*)data_0212c648 = F_02076858(0xd, 0xb, 0);
}

// rom: 0x02081d3c func_02081d3c
struct E351 { u8 a, b, c, d; };   // 4-byte rows at 0x021351a0
// The first step of the Great Fairy scene: once the fade is over, stops the sound, clears what the stage left behind,
// loads the scene's palettes, graphics and map, and creates its actors. Then starts the scene's music.
extern "C" void func_02081d3c(void)
{
    if (gFadeRunning != 0) return;
    gSoundDisabled = 0;
    a5_sound(SOUND_STOP_ALL);
    Display_Reset();
    REG_BACKDROP_COLOR = 0;
    gBackdropColor = 0;
    Link_StartMode(LINK_MODE_KEYS);
    EntPool_ClearMemory();
    EntPool_InitLists();
    SpritePalettes_FreeAll();
    SpriteGraphics_FreeAll();
    for (u8 i = FAIRY_FIRST_RESERVED_SLOT; i < FAIRY_END_RESERVED_SLOT; i++) {
        gSpriteTileSlots[i].slot = TILE_SLOT_RESERVED;
        gSpriteTileSlots[i].users = TILE_SLOT_RESERVED;
    }
    MapLayers_Reset();
    StageBlocks_ResetPrimary();
    StageBlocks_ResetSecondary();
    Palettes_LoadSet(FAIRY_PALETTES);
    Graphics_LoadSet(FAIRY_GRAPHICS_10);
    Graphics_LoadSet(Players_AllHaveFlag200() ? FAIRY_GRAPHICS_ALL_FLAG_200 : gFairyGraphicsByStage[gStageIndex]);
    Graphics_LoadSet(FAIRY_GRAPHICS_COMMON);
    MIi_CpuClear16(0, g_tiles, BG_MAP_BUFFERS_SIZE);
    MIi_CpuClearFast(0, BG_VRAM, BG0_MAP_SIZE);
    FairyScene_SpawnActors();
    Map_LoadStageLayers();
    gFairyCamera->unk24 = gFairyCamera->x = FAIRY_CAMERA_X;
    g_0212c618[0] = 0;
    g_0212c618[3] = 0;
    gFairyDisplay->bg0ScrollY = FAIRY_BG0_SCROLL_Y;
    gFairyDisplay->bg0Map = g_tiles;
    gFairyDisplay->bg0Control = gBgControlValues[BG_CONTROL_TILES_14000];
    gFairyDisplay->control = FAIRY_DISPCNT;
    gFairyDisplay->blendControl = 0;
    *(vu32*)data_0212c558 = 0;
    BgPalette_SetColor(0, 0);
    gModeStep++;
    gSceneStep = 0;
    gSceneFlags = 0;
    gFairyWork->timer = FAIRY_START_FRAMES;
    a5_sound(SOUND_BGM_START | BGM_GREAT_FAIRY);
    WmManager_instance();
    Actor_Actor();      // resets the object WmManager_instance returned
}

// rom: 0x02081f14 func_02081f14
// Two-step sequencer on the byte at data_0212c4dc: step 0 counts the timer down and then switches the
// display registers over and enters the actor; step 1 waits for the helper to finish, advances the
// mode, clears the sequencer byte and marks every entity-table row (g_0212c7c8 of them) as state 3.
// The read-modify-write forms (`x = x - 1`, `x = x | m`) and the explicit `i < n` guard decide the
// register assignment.
extern "C" void func_02081f14(void)
{
    switch (data_0212c4dc[0]) {
    case 0:
        *(u16*)(data_021349c0 + 4) = *(u16*)(data_021349c0 + 4) - 1;
        if (*(u16*)(data_021349c0 + 4) != 0)
            return;
        *(u16*)(g_0212c75c + 0x66) = 0x3f40;
        *(u16*)(g_0212c75c + 0x68) = 0x70c;
        _Z11Actor_EnterP3Acti(0, 1);
        *(u16*)g_0212c75c = *(u16*)g_0212c75c | 0x1700;
        data_0212c4dc[0]++;
        break;
    case 1:
        u8 n;
        u8 i;
        if (_Z16Tiny_10_0205b6f0v() == 0)
            return;
        g_mode500[0]++;
        n = g_0212c7c8[0];
        data_0212c4dc[0] = 0;
        i = 0;
        if (i < n) {
            do {
                (En_table + i * 0x94)[0xc] = 3;
                i++;
            } while (i < n);
        }
        _Z13Actor_Cleanupv();
        break;
    }
}

// rom: 0x02082008 func_02082008
extern "C" unsigned int func_02082008(void) {
    unsigned char i;
    unsigned char count = g_count_0212c7c8;
    for (i = 0; i < count; i = (unsigned char)(i + 1)) {
        if (g_0212c584[i] & 0x1000) return 1;
    }
    return 0;
}

// rom: 0x02082054 func_02082054
extern "C" u32 func_02082054(void)
{
    u32 v = ((u32*)g_0212c7c8)[2];
    if (v < 1000) return 0;
    if (v < 3000) return 1;
    if (v < 5000) return 2;
    return 3;
}

// rom: 0x02082094 func_02082094
extern "C" void func_02082094(u16 id)
{
    Calls_fn_02015af8(id);
    g_0217D384[3] = (u8)((g_0217D384[3] & ~0x1f) | 1);
    g_0217D384[4] = (u8)((g_0217D384[4] & ~0x1f) | 0xe);
    func_02082598();
}

// The Great Fairy scene at the end of a stage (main mode 4): she appears, counts the players'
// rupees, and gives them a key if they have enough for one they still need. Then she leaves.
// Each step waits for an actor, a message box or the timer before going on to the next.
extern "C" void func_020820cc(void)
{
    enum { STEP_ARRIVE, STEP_GREET, STEP_GREET_WAIT, STEP_JUDGE, STEP_KEY_WAIT, STEP_GIVE_KEY, STEP_KEY_TAKEN, STEP_FAREWELL };
    // Bits of g_02134954, through which this function and the scene's actors signal each other.
    enum { SCENE_PLAYERS_READY = 0x10, SCENE_FAIRY_READY = 0x20, SCENE_GIVE_KEY = 0x40, SCENE_KEY_GIVEN = 0x80, SCENE_KEY_TAKEN = 0x100 };
    enum { KEY_NONE, KEY_SILVER, KEY_GOLDEN, KEY_HERO };
    enum { PLAYER_FLAG_200 = 0x200, PLAYER_FLAG_800000 = 0x800000 };
    enum {
        BOX_STATE_MASK = 0x7f,
        BOX_WAITING = 6,
        MSG_NO_KEY = 0x131,             // + the key's number: "you get this key"
        MSG_ALL_FLAG_200 = 0x32         // added when every player has PLAYER_FLAG_200
    };
    struct Stage {
        u8 playerCount;
        u8 stage;
        u8 pad02[4];
        u8 keyGoal;                     // the key the players are after
        u8 pad07;
        u32 rupees;
        u8 pad0C[0x1c];
        struct { u32 flags; u8 pad04[4]; } players[4];
    };
    struct Player { u8 pad00[0xc]; u8 state; u8 pad0D[0x1b]; u8* actor; u8 pad2C[0xc]; u8 timer; u8 pad39[0x5b]; };
    struct Scene { u8 pad00[4]; u16 timer; u8 pad06[2]; u8 keysBefore; };
    struct MessageBox { u8 state; u8 pad01[2]; u8 x; u8 y; u8 pad05; u16 message; u32 number; };

    switch (data_0212c4dc[0]) {
    case STEP_ARRIVE:
        if (((Player*)En_table)->actor[0x14] != 2)
            return;
        data_0212c4dc[0]++;
        ((Scene*)data_021349c0)->timer = 90;
        *(u32*)g_02134954 |= SCENE_PLAYERS_READY;
        return;
    case STEP_GREET: {
        u16 message;
        if ((*(u32*)g_02134954 & SCENE_FAIRY_READY) == 0)
            return;
        ((Scene*)data_021349c0)->timer = ((Scene*)data_021349c0)->timer - 1;
        if (((Scene*)data_021349c0)->timer != 0)
            return;
        message = data_02117e10[((Stage*)g_0212c7c8)->stage];
        if (func_02081b64() != 0)
            message += MSG_ALL_FLAG_200;
        Calls_fn_02015af8(message);
        ((MessageBox*)g_0217D384)->x = (u8)((((MessageBox*)g_0217D384)->x & ~0x1f) | 1);
        ((MessageBox*)g_0217D384)->y = (u8)((((MessageBox*)g_0217D384)->y & ~0x1f) | 14);
        ((MessageBox*)g_0217D384)->number = ((Stage*)g_0212c7c8)->rupees;
        data_0212c4dc[0]++;
        return;
    }
    case STEP_GREET_WAIT:
        if ((((MessageBox*)g_0217D384)->state & BOX_STATE_MASK) != BOX_WAITING)
            return;
        func_02049eb8();
        data_0212c4dc[0]++;
        return;
    case STEP_JUDGE: {
        u16 message;
        if (func_02082008() != 0)
            return;
        // Too few rupees for any key.
        if (func_02082054() == KEY_NONE) {
            message = MSG_NO_KEY;
            if (func_02081b64() != 0)
                message += MSG_ALL_FLAG_200;
            func_02082094(message);
            return;
        }
        // Mode2_FaceCount: the best key every player already holds for all three stages.
        switch (((Stage*)g_0212c7c8)->keyGoal) {
        case KEY_NONE:
        case KEY_SILVER:
            if (Mode2_FaceCount() >= KEY_SILVER) {
                u8 i;
                for (i = 0; i < ((Stage*)g_0212c7c8)->playerCount; i++) {
                    if ((((Stage*)g_0212c7c8)->players[i].flags & PLAYER_FLAG_200) == 0) {
                        func_02082094(0x137);
                        return;
                    }
                }
            }
            break;
        case KEY_GOLDEN:
            if (Mode2_FaceCount() >= KEY_GOLDEN) {
                u8 i;
                for (i = 0; i < ((Stage*)g_0212c7c8)->playerCount; i++) {
                    if ((((Stage*)g_0212c7c8)->players[i].flags & PLAYER_FLAG_800000) == 0) {
                        func_02082094(0x137);
                        return;
                    }
                }
            }
            if (func_02082054() < KEY_GOLDEN) {
                func_02082094(0x13c);
                return;
            }
            break;
        case KEY_HERO:
            if (Mode2_FaceCount() == KEY_HERO) {
                message = 0x13d;
                if (func_02081b64() != 0)
                    message += MSG_ALL_FLAG_200;
                func_02082094(message);
                return;
            }
            if (func_02082054() < KEY_HERO) {
                func_02082094(0x13c);
                return;
            }
            break;
        }
        ((Scene*)data_021349c0)->keysBefore = Mode2_FaceCount();
        Mode2_ApplyFaceDir(((Stage*)g_0212c7c8)->keyGoal);
        Calls_fn_02015af8(Mode2_TimeGate() + MSG_NO_KEY);
        ((MessageBox*)g_0217D384)->x = (u8)((((MessageBox*)g_0217D384)->x & ~0x1f) | 1);
        ((MessageBox*)g_0217D384)->y = (u8)((((MessageBox*)g_0217D384)->y & ~0x1f) | 14);
        data_0212c4dc[0]++;
        return;
    }
    case STEP_KEY_WAIT:
        if ((((MessageBox*)g_0217D384)->state & BOX_STATE_MASK) != BOX_WAITING)
            return;
        func_02049eb8();
        data_0212c4dc[0]++;
        return;
    case STEP_GIVE_KEY: {
        u8 i;
        if (func_02082008() != 0)
            return;
        {
            u32 flags = *(u32*)g_02134954 | SCENE_GIVE_KEY;
            *(u32*)g_02134954 = flags;
            if ((flags & SCENE_KEY_GIVEN) == 0)
                return;
        }
        a5_sound(0x216);
        a5_sound(0xf);
        for (i = 0; i < ((Stage*)g_0212c7c8)->playerCount; i++) {
            ((Player*)En_table)[i].state = 4;
            ((Player*)En_table)[i].timer = 120;
        }
        data_0212c4dc[0]++;
        return;
    }
    case STEP_KEY_TAKEN:
        if (((Player*)En_table)->actor[0x14] != 2)
            return;
        {
            u32 flags;
            flags = *(u32*)g_02134954 | SCENE_KEY_TAKEN;
            data_0212c4dc[0]++;
            *(u32*)g_02134954 = flags;
            ((Scene*)data_021349c0)->timer = 60;
        }
        return;
    case STEP_FAREWELL: {
        u16 message;
        ((Scene*)data_021349c0)->timer = ((Scene*)data_021349c0)->timer - 1;
        if (((Scene*)data_021349c0)->timer != 0)
            return;
        // Has this key completed its set (all three stages, every player)?
        switch (((Stage*)g_0212c7c8)->keyGoal) {
        case KEY_SILVER:
            message = Mode2_FaceCount() < KEY_SILVER ? 0x135 : 0x136;
            break;
        case KEY_GOLDEN:
            message = Mode2_FaceCount() < KEY_GOLDEN ? 0x138 : 0x139;
            break;
        case KEY_HERO:
            if (((Scene*)data_021349c0)->keysBefore == KEY_HERO) {
                message = 0x13d;
                if (func_02081b64() != 0)
                    message += MSG_ALL_FLAG_200;
            } else {
                message = Mode2_FaceCount() < KEY_HERO ? 0x13a : 0x13b;
            }
            break;
        }
        Calls_fn_02015af8(message);
        ((MessageBox*)g_0217D384)->x = (u8)((((MessageBox*)g_0217D384)->x & ~0x1f) | 1);
        ((MessageBox*)g_0217D384)->y = (u8)((((MessageBox*)g_0217D384)->y & ~0x1f) | 14);
        func_02082598();
        return;
    }
    }
}

// rom: 0x02082598 func_02082598
extern "C" void func_02082598(void)
{
    g_mode500[0] = 3;
    data_0212c4dc[0] = 0;
}

// rom: 0x020825bc func_020825bc
extern "C" void func_020825bc(void)
{
    switch (data_0212c4dc[0]) {
    case 0:
        if ((g_0217D384[0] & 0x7f) != 6) return;
        func_02049eb8();
        data_0212c4dc[0]++;
        return;
    case 1:
        if (func_02082008() != 0) return;
        g_mode500[0] = 4;
        Pad_SetBlend(3, 2);
        a5_sound(0x212);
        if (func_02081b64() == 0) return;
        a5_sound(0x23b);
        return;
    }
}

// rom: 0x0208265c func_0208265c
extern "C" void func_0208265c(void)
{
    if (g_0212c5ac[0] != 0) return;
    func_0202a60c();
    *(vu16*)0x05000000 = 0x6739;
    *(u16*)g_021355a0 = 0x6739;
    func_0204bb9c();
    func_0204bbb8();
    Heap_Commit();
    func_0204a0b4();
    func_02082ee0(6);
}

// rom: 0x020826b0 Save_ValidateHeader
extern "C" s32 Save_ValidateHeader(void)
{
    if (*(u32*)data_02171df8 == 0x54463453 && data_02171df8[4] <= 3 &&
        data_02171df8[5] == 0 && data_02171df8[6] == 0 && data_02171df8[7] == 0) {
        s32 i;
        s32 found = 0;
        for (i = 0; i < 1; i++) {
            u8* p = s_saveSlotName_GoGameS + i * 8;
            u8* q = ((SaveHdr02171df8*)g_02171df8)->name;
            s32 n = 7;
            do {
                if (*p++ != *q++) break;
            } while (--n > 0);
            if (n == 0) {
                data_02171df8[9] = 0;
                found = 1;
                break;
            }
        }
        return found ? i + 1 : 0;
    }
    if (func_02056188(g_02171df8) != 0) {
        func_02015af8(s_saveHeaderTemplate_S4FT, g_02171df8, 0x10);
        func_02056174(g_02171df8);
    }
    return -1;
}

// rom: 0x020827a8 func_020827a8
// Sub-mode switch: run the old mode's exit hook, remember it, then enter `mode` (0x7f = none).
extern "C" void func_020827a8(int mode)
{
    if (g_subMode != 0x7f) PTR_SubModeExit[g_subMode]();
    if (g_subMode != 0) data_0212c4f0 = g_subMode;
    g_subMode = mode;
    g_subModeReq = g_subMode;
    if (func_0209b78c()) g_subMode = 0;
    if (g_subMode == 0x7f) return;
    data_02117ec4[g_subMode]();
}

// rom: 0x02082838 func_02082838  (code differs by region)
// The game language from the firmware owner info's language byte (+0); each region maps it
// to its own language table index.
extern "C" int func_02082838(void)
{
    u8 info[0x58];
    func_020198e4(info);
#if defined(REGION_USA)
    switch (info[0]) {
    case 1: return 1;
    case 2: return 2;
    case 5: return 3;
    }
    return 1;
#elif defined(REGION_JPN)
    return 0;
#else
    switch (info[0]) {
    case 1: return 4;
    case 2: return 5;
    case 3: return 6;
    case 4: return 8;
    case 5: return 7;
    }
    return 4;
#endif
}

// rom: 0x020828b8 func_020828b8
extern "C" void func_020828b8(void)
{
    g_entTick[0x14] = g_entTick[0x13];
    g_entTick[0x13] = 0;
}

// rom: 0x020828d4 func_020828d4
extern "C" void func_020828d4(void) {
    func_0201500c(0x1ff);
    func_02015b10(0, (void*)0x06800000, 0x000a4000);
    func_02015448();
    func_02015b10(0xc0, (void*)0x07000000, 0x400);
    func_02015b10(0, (void*)0x05000000, 0x400);
    func_02015b10(0xc0, (void*)0x07000400, 0x400);
    func_02015b10(0, (void*)0x05000400, 0x400);
}

// rom: 0x0208294c func_0208294c
extern "C" void func_0208294c(void)
{
    func_020148f0(1);
    func_02014af4(2);
    func_02012eec(1, 0, 0);
    *(vu32*)0x04000000 = (*(vu32*)0x04000000 & 0xffcfffef) | 0x10;
}

// rom: 0x02082994 func_02082994
extern "C" void func_02082994(void)
{
    u8* ctx;
    GX_SetBankForSubBG(4);
    func_02015120(8);
    ctx = GetGlobalContext();
    func_0209a674(ctx + 4, 1, 0xf);
    ctx[0x18] = 1;
    *(u32*)(ctx + 0x10) = 0;
    *(u32*)(ctx + 0x14) = 0;
}

// rom: 0x020829d8 func_020829d8
extern "C" void func_020829d8(void)
{
    OS_Init_veneer();
    func_02012c3c();
    func_02012c40();
    func_02012e68();
    *(vu32*)0x04001000 &= ~0x10000;
    *(vu32*)0x04004008 |= 0x80;
    *(vu32*)0x02fffdf0 |= 0x80;
    *(vu32*)0x04004008 = ((*(vu32*)0x04004008 | 0x10) & ~8) | 7;
    func_0201c0e0();
    if (_Z13func_0201c154v(data_0212c57c) == 0) func_02019dd4();
    _Z14R1e_LatchRectsP7R1eRect(data_0212c57c);
    func_02049a28();
    func_020828d4();
    func_0208294c();
    func_02082994();
    ((void (**)(void))SessionState)[3] = func_02082f90;
    ((u32*)SessionState)[4] = 100;
    func_0218a804(data_02171e2c);
    ((u32*)SessionState)[1] = 0;
    SessionState[8] = 0;
}

// rom: 0x02082aa8 func_02082aa8
#define R16_02082aa8(o) (*(vu16*)(0x04000000 + (o)))
#define R32_02082aa8(o) (*(vu32*)(0x04000000 + (o)))
// Commits the 0x6C-byte GBA-layout shadow display buffer (g_0212c6f0) and master brightness
// to the main 2D engine hardware registers (0x04000000..0x0400006C) during VBlank.
// rom: 0x02082aa8 func_02082aa8
extern "C" void func_02082aa8(void)
{
    DisplayShadow* shadow = gDisplayShadow;
    DC_FlushRange(shadow, sizeof(*shadow));
    REG_DISPCNT = Display_ConvertDispCnt(shadow->dispCnt, REG_DISPCNT);
    REG_BG0CNT = shadow->bg[0].control;
    REG_BG1CNT = shadow->bg[1].control;
    REG_BG2CNT = shadow->bg[2].control;
    REG_BG3CNT = shadow->bg[3].control;
    REG_BG0OFS = PACK_BG_OFS(shadow->bg[0].scrollX, shadow->bg[0].scrollY);
    REG_BG1OFS = PACK_BG_OFS(shadow->bg[1].scrollX, shadow->bg[1].scrollY);
    REG_BG2OFS = PACK_BG_OFS(shadow->bg[2].scrollX, shadow->bg[2].scrollY);
    REG_BG3OFS = PACK_BG_OFS(shadow->bg[3].scrollX, shadow->bg[3].scrollY);
    REG_BG2PA = shadow->bg2Affine.pa;
    REG_BG2PB = shadow->bg2Affine.pb;
    REG_BG2PC = shadow->bg2Affine.pc;
    REG_BG2PD = shadow->bg2Affine.pd;
    REG_BG2X = PACK_U32_HL(shadow->bg2Affine.xHi, shadow->bg2Affine.xLo);
    REG_BG2Y = PACK_U32_HL(shadow->bg2Affine.yHi, shadow->bg2Affine.yLo);
    REG_BG3PA = shadow->bg3Affine.pa;
    REG_BG3PB = shadow->bg3Affine.pb;
    REG_BG3PC = shadow->bg3Affine.pc;
    REG_BG3PD = shadow->bg3Affine.pd;
    REG_BG3X = PACK_U32_HL(shadow->bg3Affine.xHi, shadow->bg3Affine.xLo);
    REG_BG3Y = PACK_U32_HL(shadow->bg3Affine.yHi, shadow->bg3Affine.yLo);
    REG_WIN0H = shadow->win0H;
    REG_WIN1H = shadow->win1H;
    REG_WIN0V = shadow->win0V;
    REG_WIN1V = shadow->win1V;
    REG_WININ = shadow->winIn;
    REG_WINOUT = shadow->winOut;
    REG_MOSAIC = shadow->mosaic;
    REG_BLDCNT = shadow->bldCnt;
    REG_BLDALPHA = shadow->bldAlpha;
    REG_BLDY = shadow->bldY;
    GXx_SetMasterBrightness_(&REG_MASTER_BRIGHT, gMasterBrightness);
}

// rom: 0x02082c54 func_02082c54
extern "C" void func_02082c54(u32 v)
{
    *(u32*)SessionState = v;
}

// rom: 0x02082c64 func_02082c64
extern "C" void func_02082c64(void)
{
    u32 idx;
    if (*(void (**)(void*))SessionState != 0) (*(void (**)(void*))SessionState)(g_0212c6f0);
    if (*(u16*)(g_0212c6f0 + 0xe) != 0 && *(u32*)(g_0212c6f0 + 0x10) != 0) func_02082d68(g_0212c6f0 + 8);
    if (*(u16*)(g_0212c6f0 + 0x1a) != 0 && *(u32*)(g_0212c6f0 + 0x1c) != 0) func_02082d68(g_0212c6f0 + 0x14);
    if (*(u16*)(g_0212c6f0 + 0x26) != 0 && *(u32*)(g_0212c6f0 + 0x28) != 0) func_02082d68(g_0212c6f0 + 0x20);
    if (*(u16*)(g_0212c6f0 + 0x32) != 0 && *(u32*)(g_0212c6f0 + 0x34) != 0) func_02082d68(g_0212c6f0 + 0x2c);
    idx = data_0212c4c8[0] ^ 1;
    if (data_0212c50c[idx] == 0) return;
    if ((*(u16*)g_0212c6f0 & 0x1000) == 0) return;
    MIi_CpuCopyFast(g_0212dd90 + (idx << 10), (void*)0x07000000, 0x400);
    data_0212c50c[data_0212c4c8[0] ^ 1] = 0;
}

// rom: 0x02082d68 func_02082d68
// q: {u16 bgcnt; u16 ?; u16 ?; u16 frames; const void* src} - copy `src` to the BG screen base
// selected by bgcnt (bits 8-12), size from the screen-size bits (14-15); 0xffff frames = forever.
extern "C" void func_02082d68(u8* q)
{
    u16 cnt = *(u16*)q;
    u32 size = data_02117e64[(cnt >> 14) & 3];
    void* dst = (void*)(0x06000000 + ((u32)(cnt >> 8) << 11 & 0xf800));
    if (*(u16*)(q + 6) != 0xffff) *(u16*)(q + 6) -= 1;
    MIi_CpuCopyFast(*(void**)(q + 8), dst, size);
}

// rom: 0x02082dbc func_02082dbc
#pragma push
#pragma opt_propagation off
extern "C" void func_02082dbc(void)
{
    while (*(volatile u8*)a26_c4e0 != 0) {}
    u8* flip = data_0212c4c8;
    u32* maskA = (u32*)data_02134914;
    u32* maskB = (u32*)data_02134910;
    u8 index = (*flip ^= 1);
    u8* oam = g_0212dd90 + (index << 10);
    *(u8**)a26_c570 = *(u8**)data_0212c56c;
    *(u8**)data_0212c56c = a26_ccb0 + (index << 8);
    u32* maskC = (u32*)data_02134908;
    u8** work = (u8**)g_mainWorkBuffer;
    *(u32*)data_02134918 = *maskA;
    *(u32*)data_02134904 = *maskB;
    *(u8**)a26_c528 = oam + 0xc0;
    *maskA = *maskB = 0;
    *(u32*)data_02134928 = *maskC;
    *maskC = 0;
    func_02015af8(*work, g_0212c6f0, 0x6c);
    ((u16*)*work)[7] = ((u16*)*work)[13] = ((u16*)*work)[19] = ((u16*)*work)[25] = 0;
    a26_c4e0[0] = 1;
}
#pragma pop
// rom: 0x02082ee0 func_02082ee0
extern "C" void func_02082ee0(int mode)
{
    if (g_mainMode[0] == 7 || g_mainMode[0] == 9) Display_RestoreCP15();
    data_0212c4bc[0] = g_mainMode[0];
    g_mainMode[0] = (u8)mode;
    data_0212c4dc[0] = 0;
    g_mode500[0] = 0;
}

// rom: 0x02082f3c func_02082f3c
extern "C" u32 func_02082f3c(void)
{
    void* s = GetWirelessSession();
    int m = Game_MgrCheck();
    u8* slots = g_stageSlots;
    GetGlobalContext();
    if (_Z11Game_IsBusyv() != 0 && (m == 8 || m == 0xb))
        return _Z8GrpA_GetiPj(Cls_0211b0cc__vptr_user13(s), (u32*)(slots + 0x30));
    return 0xff;
}

// rom: 0x02082f90 func_02082f90
extern "C" void func_02082f90(void)
{
    if (_Z16Screen3_IsLoadedv() == 0) {
        func_0218a860(0);
        ((u32*)SessionState)[1] = 1;
    }
}

// rom: 0x02082fbc Cls_02117f24_vf01
extern "C" void Cls_02117f24_vf01(void* self, void* p)
{
    if (p != 0) _Z9Main_FreePv(p);
}

// rom: 0x02082fd4 Cls_02117f24_vf00
extern "C" void Cls_02117f24_vf00(void* self, u32 a, s32 b)
{
    ((void (*)(u32, s32))_Z15Main_AllocAlignji)(a, b);
}

// rom: 0x02082fe8 func_02082fe8
extern "C" void func_02082fe8(void* a, void* b)
{
    ((void (*)(void*, void*))MI_UncompressLZ16)(b, a);
}

