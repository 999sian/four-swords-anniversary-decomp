// src/carve/g_02080560.cpp -- ARM9 0x02080560..0x02083000 (PAL), one carved unit.
// Most remaining functions in this range are top-level assembly transcriptions generated from
// extract/arm9/arm9.bin (tools/asm_void_gen.py rules, ROM literal pools as dcd). Words that move
// between PAL/USA/JPN and every ARM->Thumb blx are raw REGW(pal, usa, jpn) words read from the
// three ROMs; func_02082838 (the per-mode slot-count switch) has different code per region and
// is written three times under REGION_USA / REGION_JPN / PAL.
#include "../region.h"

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

// rom: 0x02080ed4 func_02080ed4
// Mode byte read through the block's scalar alias: mwcc then orders it after the `sz = 0`
// store (as an array access it is hoisted above it).
extern "C" void func_02080ed4(void)
{
    u8 i;
    for (i = 8; i < 0x2b; i++) {
        if (((u32*)data_020f2a1c)[i] == 0) continue;
        if (!func_02080d70()) continue;
        u32* e = ((u32**)data_020f2a1c)[i];
        u16 id = (s16)(e[0] & 0xffffff);
        u32 sz = 0;
        if (((u8*)&g_count_0212c7c8)[0x8e] >= 6) {
            switch (id) {
            case 0xd9: case 0xe0: case 0xe7: case 0xed: id = 0x114; break;
            case 0xda: case 0xe1: case 0xe8: case 0xee: id = 0x115; break;
            case 0xdb: case 0xe2: case 0xe9: case 0xef: id = 0x116; break;
            }
        } else {
            id = func_02029ab8(id, data_020dd1f0, 0x3b);
        }
        void* d = getDataSize(GetGlobalContext(), &sz, id);
        L_020845b0(0x6400000 + (i << 9), d, sz);
        ((u32*)data_020f2a1c)[i] = 0;
        if (!(e[0] & 0x80000000)) {
            u8* b = data_021351a0;
            b[(b[i * 4] & 0x3f) * 4] &= 0xbf;
            return;
        }
        ((u32**)data_020f2a1c)[(u8)(i + (u8)((e[1] + 0x1ff) >> 9))] = e + 2;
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
// 0x0208139c: start the follower segment chain of the player record's actor: copy its position,
// pick the head/body look from bit 7 of +0xb, and spawn the next segment while +0xb < 5.
// rom: 0x0208139c func_0208139c
extern "C" void func_0208139c(u8* e)
{
    u8* parent = *(u8**)(En_fxTable + e[0xa] * 0x94);
    e[0x14]++;
    F39C_B(e)->mode = 1;
    F39C_B(e)->b16 = 4;
    e[0x1b] = 9;
    *(u32*)(e + 0xc) = 0x180;
    *(u32*)(e + 0x30) = *(u32*)(parent + 0x30);
    *(u32*)(e + 0x34) = *(u32*)(parent + 0x34) - 1;
    *(u32*)(e + 0x38) = *(u32*)(parent + 0x38);
    *(u16*)(e + 0x50) = *(u16*)(parent + 0x50) | 0xc000;
    F39C_B(e)->b6 = F39C_B(parent)->b6;
    e[0x20] = parent[0x20] + 0x10;
    F39C_B(e)->b20 = 1;
    F39C_B(e)->b16 = F39C_B(e)->b20;
    *(u16*)(e + 0x6a) = 0xa00;
    if (e[0xb] & 0x80) {
        u32 sz;
        e[0x17] = 0x78;
        if (*(u8**)(e + 0x58)) *(u8**)(*(u8**)(e + 0x58) + 0x54) = e;
        F39C_B(e)->b14 = F39C_B(parent)->b14 - 1;
        F39C_B(e)->b30 = 1;
        e[0x44] = 0xa;
        e[0x46] = 0xf;
        e[0x40] = 0x13;
        e[0x3f] = 0x1d;
        e[0x3c] = (parent[0x3c] + 1) & 0x7f;
        *(u16*)(e + 0x5c) = *(u16*)(parent + 0x5c);
        *(u8**)(e + 0x48) = data_020dd988;
        List_Insert(e);
        e[0x2e] = 4;
        Obj_SetTile(e, 0xb);
        {
            void* d = getDataSize(GetGlobalContext(), &sz, 0x98);
            L_020845b0(0x6400000 + 0x200 + (e[0xa] << 10), d, sz);
        }
        Ent_PlaySfx(0x51);
    } else {
        F39C_B(e)->b14 = F39C_B(parent)->b14;
        ((Lo2_0208139c*)(e + 0x5e))->lo = 0;
        F39C_B(e)->b30 = F39C_B(parent)->b30;
        Obj_SetTile(e, 0xd);
    }
    if (e[0xb] < 5) {
        *(u8**)(e + 0x58) = Func_0204bcc8();
        if (*(u8**)(e + 0x58)) {
            *(u8**)(*(u8**)(e + 0x58) + 0x54) = e;
            (*(u8**)(e + 0x58))[9] = 0x10;
            (*(u8**)(e + 0x58))[8] = 8;
            (*(u8**)(e + 0x58))[0xa] = e[0xa];
            (*(u8**)(e + 0x58))[0xb] = e[0xb] + 1;
            if (e[0xb] == 4) {
                (*(u8**)(e + 0x58))[0xb] |= 0x80;
                data_0212ceed[e[0xa] * 0x94] = 1;
            }
            func_0204c178(6, *(u8**)(e + 0x58));
        }
    }
    if (e[0xb] == 0) *(u8**)(e + 0x54) = parent;
}

extern "C" void Obj_Commit(u8*);
extern "C" int L_02085a88(u8*, u8*, int, int);
extern "C" u32 Rand32(void);
extern "C" void lbl_0208ae30(u8*);
extern "C" u8 g_players[];
extern "C" u8 data_0212c6d0[];   // circular actor list sentinel, next at +4
// 0x02081640: per-frame tick of a follower segment.  The head (bit 7 of +0xb) looks for a target
// every 0x78 frames (list actors first, then the other players) and steers toward it; every
// segment then pulls the chain along with func_02081a8c.
// rom: 0x02081640 func_02081640
extern "C" void func_02081640(u8* e)
{
    u8 alive = data_0212ceed[e[0xa] * 0x94];
    u8* owner = *(u8**)(En_fxTable + e[0xa] * 0x94);
    u8* q;
    if (alive == 0) {
        ((void (*)(void*))Ent_Free)(e);
        SDK_020841b0(e);
        return;
    }
    if ((e[0x41] & 0x80) && !(e[0x41] & 0x7f))
        func_02050504((*(u8**)(e + 0x4c))[0xa], 0xb);
    if (e[0xb] & 0x80) {
        e[0x3d] = 0;
        Obj_Commit(e);
        if (e[0x17]-- == 0) {
            // the list head is held in a local: that gives the ROM's register for the sentinel
            u8* head = data_0212c6d0;
            u8* p;
            e[0x17] = 0x78;
            for (p = *(u8**)(head + 4); p != head; p = *(u8**)(p + 4)) {
                if (p == *(u8**)(e + 0x64)) continue;
                if (!L_02085a88(e, p, 0x30, 0x30)) continue;
                if (!(p[0x3c] & 0x80)) continue;
                e[0x2b] = Ent_InheritDir(e, p);
                func_02050280(e);
                Obj_SetTile(e, (e[0x2a] >> 1) + 9);
                *(u32*)(e + 0xc) = 0x300;
                e[0x15] = 1;
                *(u8**)(e + 0x64) = p;
                *(u16*)(e + 0x68) = 3;
                e[0x3c] |= 0x80;
                Ent_PlaySfx(0x51);
                break;
            }
            if (e[0x15] != 1) {
                GetGlobalContext();
                if (_Z11Game_IsBusyv() != 0) {
                    u8 i;
                    for (i = 0; i < g_0212c7c8[0]; i++) {
                        if (i == e[0xa] || *(u8**)(g_players + i * 0x94 + 0x28) == *(u8**)(e + 0x64)) continue;
                        if (L_02085a88(e, *(u8**)(g_players + i * 0x94 + 0x28), 0x30, 0x30)) {
                            e[0x2b] = Ent_InheritDir(e, *(u8**)(En_fxTable + i * 0x94));
                            func_02050280(e);
                            Obj_SetTile(e, (e[0x2a] >> 1) + 9);
                            *(u32*)(e + 0xc) = 0x300;
                            e[0x15] = 1;
                            *(u8**)(e + 0x64) = *(u8**)(En_fxTable + i * 0x94);
                            *(u16*)(e + 0x68) = 3;
                            e[0x3c] |= 0x80;
                            break;
                        }
                    }
                }
            }
            if (e[0x15] != 1) *(u32*)(e + 0x64) = 0;
        }
        if (e[0x15] == 1 && (e[0x41] & 0x80) && *(u8**)(e + 0x4c) == *(u8**)(e + 0x64))
            *(u32*)(e + 0x64) = 0;
        func_0204fd40(e);
        for (q = e; q[0xb] != 0; q = *(u8**)(q + 0x54))
            func_02081a8c(*(u8**)(q + 0x54), q, *(s16*)(e + 0x6a));
        if ((data_0212ceed[e[0xa] * 0x94] & 2) && L_02085a88(e, owner, 2, 2))
            data_0212ceed[e[0xa] * 0x94] = 0;
        if (L_020856cc(e, 0x2000) != 0) return;
        *(u32*)(e + 0x10) = 0x10000;
        if (e[0x15] != 1) {
            *(u32*)(e + 0xc) = 0x180;
            e[0x2b] = Rand32() & 0x9f;
            func_02050280(e);
            Obj_SetTile(e, (e[0x2a] >> 1) + 9);
            return;
        }
        if ((*(u16*)(e + 0x68))-- == 0) {
            e[0x15] = 0;
            e[0x3c] &= 0x7f;
            return;
        }
        if (*(u8**)(e + 0x64)) e[0x2b] = Ent_InheritDir(e, *(u8**)(e + 0x64));
        func_02050280(e);
        Obj_SetTile(e, (e[0x2a] >> 1) + 9);
        return;
    }
    lbl_0208ae30(e);
    ((Lo2_0208139c*)(e + 0x5e))->lo = 1;
    if ((data_0212ceed[e[0xa] * 0x94] & 2) && *(s16*)(e + 0x6a) != 0) *(s16*)(e + 0x6a) -= 0x80;
    if (e[0xb] != 0) return;
    func_02081a8c(e, *(u8**)(e + 0x54), *(s16*)(e + 0x6a));
    for (q = e; !(q[0xb] & 0x80); q = *(u8**)(q + 0x58))
        func_02081a8c(*(u8**)(q + 0x58), q, *(s16*)(e + 0x6a));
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
extern "C" void func_02081d3c(void)
{
    if (g_0212c5ac[0] != 0) return;
    data_0212c4f8[0] = 0;
    a5_sound(0x80010000);
    func_0202a60c();
    *(vu16*)0x05000000 = 0;
    *(u16*)g_021355a0 = 0;
    Msg_ClearBank(5);
    func_0204bb9c();
    func_0204bbb8();
    Msg_ClearCounters();
    func_02080e58();
    for (u8 i = 8; i < 0x22; i++) {
        ((E351*)data_021351a0)[i].a = 0xff;
        ((E351*)data_021351a0)[i].b = 0xff;
    }
    func_02021a10();
    func_0204a0b4();
    Heap_Commit();
    func_02029b38(2);
    func_02029fe8(0x10);
    func_02029fe8(func_02081b64() ? 0x2a : data_02117e0c[g_0212c7c8[1]]);
    func_02029fe8(1);
    MIi_CpuClear16(0, g_tiles, 0x1000);
    func_02015b10(0, (void*)0x06000000, 0x800);
    func_02081c50();
    _Z15ResetLayerTablev();
    *(u16*)(data_0212c648 + 0x24) = *(u16*)(data_0212c648 + 0x20) = 0x20;
    g_0212c618[0] = 0;
    g_0212c618[3] = 0;
    *(u16*)(g_0212c75c + 0xc) = 0xffe0;
    *(u8**)(g_0212c75c + 0x10) = g_tiles;
    *(u16*)(g_0212c75c + 8) = *(u16*)(data_020ce4d0 + 0x24);
    *(u16*)g_0212c75c = 0x40;
    *(vu16*)(g_0212c75c + 0x66) = 0;
    *(vu32*)data_0212c558 = 0;
    func_02029d0c(0, 0);
    g_mode500[0]++;
    data_0212c4dc[0] = 0;
    *(u32*)g_02134954 = 0;
    *(u16*)(data_021349c0 + 4) = 0x1e;
    a5_sound(0x800b0193);
    WmManager_instance();
    Actor_Actor();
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

// rom: 0x020820cc func_020820cc
// State machine of the mode end sequence (state byte 0x0212C4DC, countdown at 0x021349C0+4).
// Statement order and the `m` locals in cases 5/6 fix mwcc's register choice.
extern "C" void func_020820cc(void)
{
    switch (data_0212c4dc[0]) {
    case 0:
        if ((*(u8**)(En_table + 0x28))[0x14] != 2)
            return;
        data_0212c4dc[0]++;
        *(u16*)(data_021349c0 + 4) = 0x5a;
        *(u32*)g_02134954 |= 0x10;
        return;
    case 1: {
        u16 id;
        if ((*(u32*)g_02134954 & 0x20) == 0)
            return;
        *(u16*)(data_021349c0 + 4) = *(u16*)(data_021349c0 + 4) - 1;
        if (*(u16*)(data_021349c0 + 4) != 0)
            return;
        id = data_02117e10[g_0212c7c8[1]];
        if (func_02081b64() != 0)
            id += 0x32;
        Calls_fn_02015af8(id);
        g_0217D384[3] = (u8)((g_0217D384[3] & ~0x1f) | 1);
        g_0217D384[4] = (u8)((g_0217D384[4] & ~0x1f) | 0xe);
        *(u32*)(g_0217D384 + 8) = *(u32*)(g_0212c7c8 + 8);
        data_0212c4dc[0]++;
        return;
    }
    case 2:
        if ((g_0217D384[0] & 0x7f) != 6)
            return;
        func_02049eb8();
        data_0212c4dc[0]++;
        return;
    case 3: {
        u16 id;
        if (func_02082008() != 0)
            return;
        if (func_02082054() == 0) {
            id = 0x131;
            if (func_02081b64() != 0)
                id += 0x32;
            func_02082094(id);
            return;
        }
        switch (g_0212c7c8[6]) {
        case 0:
        case 1:
            if (Mode2_FaceCount() >= 1) {
                u8 i;
                for (i = 0; i < g_0212c7c8[0]; i++) {
                    if ((*(u32*)(g_0212c7c8 + i * 8 + 0x28) & 0x200) == 0) {
                        func_02082094(0x137);
                        return;
                    }
                }
            }
            break;
        case 2:
            if (Mode2_FaceCount() >= 2) {
                u8 i;
                for (i = 0; i < g_0212c7c8[0]; i++) {
                    if ((*(u32*)(g_0212c7c8 + i * 8 + 0x28) & 0x800000) == 0) {
                        func_02082094(0x137);
                        return;
                    }
                }
            }
            if (func_02082054() < 2) {
                func_02082094(0x13c);
                return;
            }
            break;
        case 3:
            if (Mode2_FaceCount() == 3) {
                id = 0x13d;
                if (func_02081b64() != 0)
                    id += 0x32;
                func_02082094(id);
                return;
            }
            if (func_02082054() < 3) {
                func_02082094(0x13c);
                return;
            }
            break;
        }
        data_021349c0[8] = Mode2_FaceCount();
        Mode2_ApplyFaceDir(g_0212c7c8[6]);
        Calls_fn_02015af8(Mode2_TimeGate() + 0x131);
        g_0217D384[3] = (u8)((g_0217D384[3] & ~0x1f) | 1);
        g_0217D384[4] = (u8)((g_0217D384[4] & ~0x1f) | 0xe);
        data_0212c4dc[0]++;
        return;
    }
    case 4:
        if ((g_0217D384[0] & 0x7f) != 6)
            return;
        func_02049eb8();
        data_0212c4dc[0]++;
        return;
    case 5: {
        u8 i;
        if (func_02082008() != 0)
            return;
        {
            u32 m = *(u32*)g_02134954 | 0x40;
            *(u32*)g_02134954 = m;
            if ((m & 0x80) == 0)
                return;
        }
        a5_sound(0x216);
        a5_sound(0xf);
        for (i = 0; i < g_0212c7c8[0]; i++) {
            (En_table + i * 0x94)[0xc] = 4;
            (En_table + i * 0x94)[0x38] = 0x78;
        }
        data_0212c4dc[0]++;
        return;
    }
    case 6:
        if ((*(u8**)(En_table + 0x28))[0x14] != 2)
            return;
        {
            u32 m;
            m = *(u32*)g_02134954 | 0x100;
            data_0212c4dc[0]++;
            *(u32*)g_02134954 = m;
            *(u16*)(data_021349c0 + 4) = 0x3c;
        }
        return;
    case 7: {
        u16 id;
        *(u16*)(data_021349c0 + 4) = *(u16*)(data_021349c0 + 4) - 1;
        if (*(u16*)(data_021349c0 + 4) != 0)
            return;
        switch (g_0212c7c8[6]) {
        case 1:
            id = Mode2_FaceCount() < 1 ? 0x135 : 0x136;
            break;
        case 2:
            id = Mode2_FaceCount() < 2 ? 0x138 : 0x139;
            break;
        case 3:
            if (data_021349c0[8] == 3) {
                id = 0x13d;
                if (func_02081b64() != 0)
                    id += 0x32;
            } else {
                id = Mode2_FaceCount() < 3 ? 0x13a : 0x13b;
            }
            break;
        }
        Calls_fn_02015af8(id);
        g_0217D384[3] = (u8)((g_0217D384[3] & ~0x1f) | 1);
        g_0217D384[4] = (u8)((g_0217D384[4] & ~0x1f) | 0xe);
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
extern "C" void func_02082aa8(void)
{
    u16* s = (u16*)g_0212c6f0;
    DC_FlushRange(s, 0x6c);
    R32_02082aa8(0) = func_0202a754(s[0], R32_02082aa8(0));
    R16_02082aa8(0x8) = s[4];
    R16_02082aa8(0xa) = s[0xa];
    R16_02082aa8(0xc) = s[0x10];
    R16_02082aa8(0xe) = s[0x16];
    R32_02082aa8(0x10) = (s[5] & 0x1ff) | ((s[6] << 16) & (0x1ff << 16));
    R32_02082aa8(0x14) = (s[0xb] & 0x1ff) | ((s[0xc] << 16) & (0x1ff << 16));
    R32_02082aa8(0x18) = (s[0x11] & 0x1ff) | ((s[0x12] << 16) & (0x1ff << 16));
    R32_02082aa8(0x1c) = (s[0x17] & 0x1ff) | ((s[0x18] << 16) & (0x1ff << 16));
    R16_02082aa8(0x20) = ((s16*)s)[0x1c];
    R16_02082aa8(0x22) = ((s16*)s)[0x1d];
    R16_02082aa8(0x24) = ((s16*)s)[0x1e];
    R16_02082aa8(0x26) = ((s16*)s)[0x1f];
    R32_02082aa8(0x28) = (s[0x21] << 16) | s[0x20];
    R32_02082aa8(0x2c) = (s[0x23] << 16) | s[0x22];
    R16_02082aa8(0x30) = ((s16*)s)[0x24];
    R16_02082aa8(0x32) = ((s16*)s)[0x25];
    R16_02082aa8(0x34) = ((s16*)s)[0x26];
    R16_02082aa8(0x36) = ((s16*)s)[0x27];
    R32_02082aa8(0x38) = (s[0x29] << 16) | s[0x28];
    R32_02082aa8(0x3c) = (s[0x2b] << 16) | s[0x2a];
    R16_02082aa8(0x40) = s[0x2c];
    R16_02082aa8(0x42) = s[0x2d];
    R16_02082aa8(0x44) = s[0x2e];
    R16_02082aa8(0x46) = s[0x2f];
    R16_02082aa8(0x48) = s[0x30];
    R16_02082aa8(0x4a) = s[0x31];
    R16_02082aa8(0x4c) = s[0x32];
    R16_02082aa8(0x50) = s[0x33];
    R16_02082aa8(0x52) = s[0x34];
    R16_02082aa8(0x54) = s[0x35];
    GXx_SetMasterBrightness_((vu16*)0x0400006c, *(s32*)g_mainInitState);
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
extern "C" asm void func_02082dbc(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r0, [pc, #0xdc]
_L2082dc4:
    ldrb r1, [r0]
    cmp r1, #0
    bne _L2082dc4
    ldr r7, [pc, #0xd0]
    ldr r2, [pc, #0xd0]
    ldrb r0, [r7]
    ldr lr, [pc, #0xcc]
    ldr ip, [pc, #0xcc]
    eor r6, r0, #1
    ldr r0, [pc, #0xc8]
    and r8, r6, #0xff
    ldr r4, [pc, #0xc4]
    add r1, r0, r8, lsl #10
    add sb, r4, r8, lsl #8
    ldr r10, [r2]
    ldr r0, [pc, #0xb8]
    str sb, [r2]
    strb r6, [r7]
    ldr r3, [pc, #0xb0]
    str r10, [r0]
    ldr r5, [pc, #0xac]
    ldr r8, [lr]
    ldr r11, [pc, #0xa8]
    mov r4, #0
    ldr r7, [ip]
    ldr r10, [pc, #0xa0]
    ldr r6, [r3]
    str r8, [r11]
    add r8, r1, #0xc0
    ldr sb, [pc, #0x94]
    str r7, [r10]
    ldr r7, [pc, #0x90]
    ldr r0, [r5]
    ldr r1, [pc, #0x8c]
    mov r2, #0x6c
    str r8, [sb]
    str r4, [ip]
    str r4, [lr]
    str r6, [r7]
    str r4, [r3]
    bl func_02015af8
    ldr r1, [r5]
    ldr r0, [pc, #0x30]
    strh r4, [r1, #0x32]
    ldr r3, [r5]
    mov r1, #1
    ldrh r2, [r3, #0x32]
    strh r2, [r3, #0x26]
    ldr r3, [r5]
    ldrh r2, [r3, #0x26]
    strh r2, [r3, #0x1a]
    ldr r3, [r5]
    ldrh r2, [r3, #0x1a]
    strh r2, [r3, #0xe]
    strb r1, [r0]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    dcd REGW(0x0212c4e0, 0x0212c4c0, 0x0212c5a0)  // dcd 0x212c4e0
    dcd REGW(0x0212c4c8, 0x0212c4a8, 0x0212c588)  // dcd 0x212c4c8
    dcd REGW(0x0212c56c, 0x0212c54c, 0x0212c62c)  // dcd 0x212c56c
    dcd REGW(0x02134914, 0x021348f4, 0x021349d4)  // dcd 0x2134914
    dcd REGW(0x02134910, 0x021348f0, 0x021349d0)  // dcd 0x2134910
    dcd REGW(0x0212dd90, 0x0212dd70, 0x0212de50)  // dcd 0x212dd90
    dcd REGW(0x0212ccb0, 0x0212cc90, 0x0212cd70)  // dcd 0x212ccb0
    dcd REGW(0x0212c570, 0x0212c550, 0x0212c630)  // dcd 0x212c570
    dcd REGW(0x02134908, 0x021348e8, 0x021349c8)  // dcd 0x2134908
    dcd REGW(0x0212c568, 0x0212c548, 0x0212c628)  // dcd 0x212c568
    dcd REGW(0x02134918, 0x021348f8, 0x021349d8)  // dcd 0x2134918
    dcd REGW(0x02134904, 0x021348e4, 0x021349c4)  // dcd 0x2134904
    dcd REGW(0x0212c528, 0x0212c508, 0x0212c5e8)  // dcd 0x212c528
    dcd REGW(0x02134928, 0x02134908, 0x021349e8)  // dcd 0x2134928
    dcd REGW(0x0212c6f0, 0x0212c6d0, 0x0212c7b0)  // dcd 0x212c6f0
}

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

