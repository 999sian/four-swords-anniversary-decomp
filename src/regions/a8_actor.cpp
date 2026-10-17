// Translation unit: src/regions/a8_actor.cpp (0x02070758-0x02073094)
#define EXTERN_C_DECL extern "C"

#include "s11_rec.h"
#include "../region.h"

extern "C" {
void A6_TileStore16(...);
void Actor_Actor(...);
void Ent_Free(...);
void Ent_PlaySfx(...);
u8* F_02076858(...);
u8* Func_02056f30(...);
void GetGlobalContext(...);
int L_02083c84(...);
int L_02083cdc(...);
int L_02083d18(...);
int L_020856cc(...);
void func_020859a0(...);
int L_02085e08(...);
void L_02085f98(...);
void L_0208ae78(...);
void Obj_ClearAnim(...);
void Obj_Commit(...);
void Obj_SetTile(...);
int SDK_02083ccc(...);
void Scroll_Update(...);
u8* WmManager_instance(...);
int _Z11Game_IsBusyv(...);
void a5_sound(...);
void fn_02085934(...);
void func_02085934(...);
void func_02021c28(...);
void func_02025d9c(...);
void func_0202954c(...);
void func_0204fd40(...);
int func_02061dc4(...);
void func_02071ae0(u8*);
void func_0208919c(...);
void func_0209a02c(...);
void func_0209a060(...);

extern u8 En_animId[];
void En_checkAnim(u8*);
extern u8 En_dirtyByte[];
extern u8 En_flags[];
void En_frameTable(...);
extern u8 En_fxTable[];
void En_loadAnim(u8*);
void En_patch6(u8*, u16*);
extern u32 En_sharedState[];
void En_slotA(...);
void En_slotB(...);
u8 En_speedIndex(u8*, u8*, int);
extern s8 En_speedTable[];
void En_table(...);
void En_timer02(u8*);
void En_transfer(u8*);

void data_020db854(...);
void data_020db85c(...);
void data_020db864(...);
void data_020db878(...);
void data_020db888(...);
void data_020db898(...);
void data_020db8cd(...);
void data_020db914(...);
void data_020db920(...);
void data_020db980(...);
void data_020db9e0(...);
void data_020dba40(...);
void data_020dbaa0(...);
void data_020dbb00(...);
void data_020dbb60(...);
void data_020dbb64(...);
void data_02116484(...);
void data_0211648c(...);
void data_02116498(...);
void data_021164a0(...);
void data_021164a8(...);
void data_021164b0(...);
void data_021164b8(...);
void data_021164c0(...);
void data_021164c8(...);
void data_021164e0(...);
void data_02116500(...);
extern u8 g_0212c7c8[];
extern u8 data_0212c648[];
extern u8 data_0212c504[];
}

#define EN_ANIM_ID(a) (*(u16*)(En_animId + (a)[0xa] * 0x94))
#define EN_DIRTY(a) (((u8*)(void*)En_dirtyByte)[(a)[0xa] * 0x94])
struct EnBits {
    u32 f0 : 2;
    u32 f2 : 1;
    u32 pad3 : 11;
    u32 f14 : 2;
    u32 f16 : 4;
    u32 f20 : 4;
    u32 pad24 : 6;
    u32 f30 : 2;
};
struct EnB5e {
    u8 b0 : 2;
    u8 b2 : 2;
    u8 rest : 4;
};
#define EN_B5E(a) (*(EnB5e*)((a) + 0x5e))
#define EN_LINK() (*(u8**)((u8*)(void*)En_table + 0x28))
#define EN_BITS(a) (*(EnBits*)((a) + 0x1c))
#define EN_SLOTA(a) (((u8*)(void*)En_slotA)[(a)[0xa] * 0x94])
struct EnStateBits { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 rest : 29; };
#define EN_STATE() (En_sharedState[0])

extern "C" {
// rom: 0x02070758 En_enter01
extern "C" void En_enter01(u8* actor)
{
    u8* fx;
    L_0208ae78(actor);
    EN_BITS(actor).f0 = 1;
    actor[0x14]++;
    *(u32*)(actor + 0x7c) = 0;
    if (actor[0xb] != 0) {
        actor[0x14]++;
        En_transfer(actor);
        return;
    }
    actor[0x2a] = actor[0xa];
    EN_B5E(actor).b0 = 1;
    actor[0x18] = 0xff;
    actor[0x17] = 0xff;
    if (actor[0xa] & 0xfb)
        *(void**)(actor + 0x48) = (void*)data_020db85c;
    else
        *(void**)(actor + 0x48) = (void*)data_020db864;
    *(s16*)(actor + 0x70) = *(s16*)(actor + 0x32);
    *(s16*)(actor + 0x72) = *(s16*)(actor + 0x36);
    actor[0x78] = actor[0x2a];
    *(u16*)(actor + 0x74) = L_02083c84(actor);
    Obj_SetTile(actor, actor[0x2a]);
    fx = F_02076858(0x53, 0, 1);
    *(u8**)(actor + 0x58) = fx;
    if (fx != 0) {
        fx[0x2a] = actor[0x2a];
        *(u8**)(*(u8**)(actor + 0x58) + 0x54) = actor;
        return;
    }
    Ent_Free(actor);
}

// En_table entry (0x94 bytes): +0x28 is the entry's linked actor.
#define ENT_LINK(e) (*(u8**)((e) + 0x28))
// rom: 0x02070850 En_pickupScan
void En_pickupScan(u8* actor)
{
    u8 i;
    u8* cnt;
    u8* e;
    u8* p;
    u8* q;
    u16 a, b, t;
    cnt = actor + 0x64;
    e = (u8*)(void*)En_table;
    for (i = 0; i < 4 && ENT_LINK(e) != 0; i++, e += 0x94, cnt++) {
        if (e[2] & 0x80)
            continue;
        if (*(u16*)(e + 0x36) & 0x1000)
            continue;
        if (L_02085e08(actor, ENT_LINK(e)) == 0)
            continue;
        if (e[3] != 0)
            continue;
        func_0208919c(ENT_LINK(e));
        if (e[0x1b] & 0x40)
            continue;
        if (*(u16*)(e + 0x36) & 0x80)
            continue;
        // Order the two coordinates along the facing axis.
        if (actor[0x2a] & 0xfb) {
            a = *(u16*)(actor + 0x32);
            b = *(u16*)(ENT_LINK(e) + 0x32);
        } else {
            a = *(u16*)(ENT_LINK(e) + 0x36);
            b = *(u16*)(actor + 0x36);
        }
        if (actor[0x2a] >= 4) {
            t = a;
            a = b;
            b = t;
        }
        if (a < b) {
            p = actor + 0x17;
            q = *(u8**)(actor + 0x58) + 0x64;
        } else {
            p = actor + 0x18;
            q = *(u8**)(actor + 0x58) + 0x68;
        }
        if (*p == 0xff && (ENT_LINK(e)[0x2a] >> 1) == (e[0xd] >> 3)) {
            if (++*cnt > 10) {
                e[2] = 0x81;
                *(u32*)(ENT_LINK(e) + 0x10) = 0x18000;
                ENT_LINK(e)[0x2b] = 0xff;
                *cnt = 0;
                *(u8**)q = ENT_LINK(e);
                *p = ENT_LINK(e)[0xa];
                *(u16*)(e + 0x36) &= 0xfffb;
                *(u16*)(e + 0x36) |= 0x1000;
                if (actor[0xb] != 0)
                    *(u32*)(e + 0x90) = *(u32*)(actor + 0x54);
                else
                    *(u8**)(e + 0x90) = actor;
            }
            break;
        }
        *cnt = 0;
    }
    if (actor[0x23] != actor[0x2a])
        Obj_SetTile(actor, actor[0x2a]);
    func_02071ae0(actor);
}

// En_table + 2 / + 0x1a / + 0x90 (0x94-byte entries): the ROM loads each through its own literal.
extern u8 data_0212ceb2[], data_0212ceca[], data_0212cf40[];
#define EN_E(a) ((u8*)(void*)En_table + (a)[0xa] * 0x94)
// Wireless session object (the one WmManager_instance() returns): 0x34 bytes of state (byte 0 is
// the local player id, byte 1 the "connected" flag) followed by the 0xc10-byte sync solver. The ROM
// builds stack temporaries of it around WmManager_instance() and to read the local id: the inline
// ctor constructs the solver and resets the state (Actor_Actor), the inline dtor resets it again.
struct WmSession {
    u8 localId;
    u8 state[0x33];
    u8 solver[0xc10];
    WmSession() { func_0209a02c(solver); Actor_Actor(this); }
    // rom: 0x02070dbc _ZN9WmSessionD1Ev
    // mwcc emits this inline dtor out of line right after its first user (En_transfer); the
    // static instance behind WmManager_instance() registers it with __cxa_atexit.
    ~WmSession() { Actor_Actor(this); }
};
// rom: 0x020709fc En_transfer
void En_transfer(u8* actor)
{
    u8* parent = *(u8**)(actor + 0x54);
    u8** slot = (u8**)(actor + 0x64);
    u8* pv = parent + 0x17;
    u8* link = *(u8**)(actor + 0x64);
    u8 i;
    if (parent[0x14] != 1) {
        EN_BITS(actor).f0 = 0;
        return;
    }
    EN_BITS(actor).f0 = 1;
    *(u32*)(actor + 0x30) = *(u32*)(parent + 0x30);
    *(u32*)(actor + 0x34) = *(u32*)(parent + 0x34);
    *(u32*)(actor + 0x38) = *(u32*)(parent + 0x38);
    actor[0x2a] = parent[0x2a];
    if (link != 0 && *(u8**)(actor + 0x68) != 0 && data_0212ceb2[link[0xa] * 0x94] == 0
        && data_0212ceb2[(*(u8**)(actor + 0x68))[0xa] * 0x94] == 0) {
        parent[0x14] = 4;
        actor[0x14]++;
        actor[0x18] = 1;
        actor[0x17] = 1;
        *(u16*)(actor + 0x6e) = 0;
        actor[0x6c] = 0;
        EN_DIRTY(*(u8**)(actor + 0x68)) = 0x13;
        EN_DIRTY(*(u8**)(actor + 0x64)) = EN_DIRTY(*(u8**)(actor + 0x68));
        return;
    }
    for (i = 0; i < 2; i++) {
        if (link != 0) {
            u8* e = EN_E(link);
            if (e[2] != 0) {
                if (e[2] & 0x80) {
                    // Step the carried link one unit toward its slot beside the actor.
                    int target = *(s16*)(actor + 0x32) + ((s8 (*)[2])(void*)data_020db878)[actor[0x2a]][i];
                    int cur = *(s16*)(link + 0x32);
                    if (cur != target) {
                        if (cur > target)
                            *(s16*)(link + 0x32) = cur - 1;
                        else
                            *(s16*)(link + 0x32) = cur + 1;
                    }
                    target = *(s16*)(actor + 0x36) + ((s8 (*)[2])(void*)data_020db888)[actor[0x2a]][i];
                    cur = *(s16*)(link + 0x36);
                    if (cur != target) {
                        if (cur > target)
                            *(s16*)(link + 0x36) = cur - 1;
                        else
                            *(s16*)(link + 0x36) = cur + 1;
                    }
                }
            } else {
                int d = actor[0x2a];
                int dd = d;
                if (i == 0)
                    dd = d ^ 4;
                if ((e[0xd] & 0x80) || e[0xd] == dd << 2) {
                    *(s16*)(link + 0x32) = *(s16*)(actor + 0x32) + ((s8 (*)[2])(void*)data_020db878)[d][i];
                    *(s16*)(link + 0x36) = *(s16*)(actor + 0x36) + ((s8 (*)[2])(void*)data_020db888)[actor[0x2a]][i];
                    link[0x2a] = dd;
                    EN_E(link)[0x1a] = 0x80;
                } else {
                    e[2] = 0x81;
                    *(u32*)(link + 0x10) = 0x18000;
                    *(u32*)(link + 0xc) = 0x80;
                    link[0x2b] = EN_E(link)[0xd];
                    *(u16*)(EN_E(link) + 0x36) &= 0xefff;
                    GetGlobalContext();
                    if (_Z11Game_IsBusyv() == 0) {
                        u8* wm = (WmSession(), WmManager_instance());
                        if (wm[1] != 0 && link[0xa] != WmSession().localId)
                            func_0209a060(wm + 0x34);
                    }
                    if ((actor[0xb] != 0 && *(u8**)(EN_E(link) + 0x90) == *(u8**)(actor + 0x54)) ||
                        (actor[0xb] == 0 && *(u8**)(EN_E(link) + 0x90) == actor))
                        *(u8**)(EN_E(link) + 0x90) = 0;
                    EN_E(link)[0xc] = 1;
                    *slot = 0;
                    *pv = 0xff;
                }
            }
        }
        slot = (u8**)(actor + 0x68);
        {
            u8* p = *(u8**)(actor + 0x54);
            link = *(u8**)(actor + 0x68);
            pv = p + 0x18;
        }
    }
    actor[0x21] = ((s8 (*)[9])(void*)data_020db8cd)[actor[0x2a]][0];
}

// data_0212c58c: per-player u16 input edge bits.
extern u16 data_0212c58c[];
// En_table entries are 0x94 bytes; +0x90 holds the entry's current owner actor.
#define EN_OWNER(a) (*(u8**)(data_0212cf40 + (a)[0xa] * 0x94))
#define EN_FLAGS16(a) (*(u16*)((u8*)(void*)En_flags + (a)[0xa] * 0x94))
// Clear the link's owner slot if it still names this actor's parent (actor[0xb] != 0) or this actor.
#define EN_DROP_OWNER(actor, link, par)                                        \
    if (((actor)[0xb] != 0 && *(owner = &EN_OWNER(link)) == (par)) ||          \
        ((actor)[0xb] == 0 && *(owner = &EN_OWNER(link)) == (actor)))          \
        *owner = 0
// rom: 0x02070dd0 En_linkState
extern "C" void En_linkState(u8* actor)
{
    u8* parent = *(u8**)(actor + 0x54);
    u8* link = *(u8**)(actor + 0x64);
    u8** owner;
    u8 i;
    u8* pv;

    if (parent[0x14] != 4) {
        if (parent[0x14] == 5) {
            EN_FLAGS16(link) &= 0xefff;
            EN_DROP_OWNER(actor, link, parent);
            if (link[0x14] == 0xa) {
                Obj_ClearAnim(link);
            } else {
                *(s16*)(link + 0x32) = (*(s16*)(*(u8**)(actor + 0x54) + 0x32) & 0xfff0) | 8;
                *(s16*)(link + 0x36) = (*(s16*)(*(u8**)(actor + 0x54) + 0x36) & 0xfff0) | 8;
            }
            link = *(u8**)(actor + 0x68);
            EN_FLAGS16(link) &= 0xefff;
            EN_DROP_OWNER(actor, link, *(u8**)(actor + 0x54));
            if (link[0x14] == 0xa) {
                Obj_ClearAnim(link);
            } else {
                *(s16*)(link + 0x32) = (*(s16*)(*(u8**)(actor + 0x54) + 0x32) & 0xfff0) | 8;
                *(s16*)(link + 0x36) = (*(s16*)(*(u8**)(actor + 0x54) + 0x36) & 0xfff0) | 8;
            }
        } else {
            data_0212ceb2[link[0xa] * 0x94] = 0x81;
            *(u32*)(link + 0x10) = 0x18000;
            *(u32*)(link + 0xc) = 0x80;
            link[0x2b] = En_speedIndex(actor, link, 0);
            EN_FLAGS16(link) &= 0xefff;
            EN_DIRTY(link) = 1;
            EN_DROP_OWNER(actor, link, *(u8**)(actor + 0x54));
            link = *(u8**)(actor + 0x68);
            data_0212ceb2[link[0xa] * 0x94] = 0x81;
            *(u32*)(link + 0x10) = 0x18000;
            *(u32*)(link + 0xc) = 0x80;
            link[0x2b] = En_speedIndex(actor, link, 1);
            EN_FLAGS16(link) &= 0xefff;
            EN_DIRTY(link) = 1;
            EN_DROP_OWNER(actor, link, *(u8**)(actor + 0x54));
        }
        *(u32*)(actor + 0x68) = 0;
        *(u32*)(actor + 0x64) = 0;
        actor[0x14] = 2;
        En_transfer(actor);
        return;
    }
    *(u32*)(actor + 0x30) = *(u32*)(parent + 0x30);
    *(u32*)(actor + 0x34) = *(u32*)(parent + 0x34);
    *(s16*)(actor + 0x36) += *(s16*)(parent + 0x3a);
    actor[0x2a] = parent[0x2a];
    pv = actor + 0x17;
    for (i = 0; i < 2; i++) {
        u8 d;
        *(s16*)(link + 0x32) = *(s16*)(actor + 0x32) + ((s8 (*)[2])(void*)data_020db878)[actor[0x2a]][i];
        *(s16*)(link + 0x36) = *(s16*)(actor + 0x36) + ((s8 (*)[2])(void*)data_020db888)[actor[0x2a]][i];
        d = actor[0x2a];
        if (i == 0)
            d ^= 4;
        if (EN_E(link)[2] == 0 && link[0x14] == 0x13) {
            if ((EN_E(link)[0xd] & 0x80) || EN_E(link)[0xd] == d << 2) {
                link[0x2a] = d;
                EN_E(link)[0x1a] = 0x80;
                *(u16*)(EN_E(link) + 8) = *pv + ((u16*)(void*)data_020db898)[link[0x2a]];
                link[0x5e] = (link[0x5e] & ~3) | 3;
            } else {
                link[0x5e] = (link[0x5e] & ~3) | 2;
            }
        }
        pv = actor + 0x18;
        link = *(u8**)(actor + 0x68);
    }
    if (actor[0x17] != 0) {
        u8* a = *(u8**)(actor + 0x64);
        if (data_0212ceca[a[0xa] * 0x94] == 0x80 && (data_0212c58c[a[0xa]] & 1)) {
            actor[0x17] = 0;
            actor[0x18] = 1;
            *(u16*)(actor + 0x6e) = 0x10;
            actor[0x6c] = 8;
            Ent_PlaySfx(0x97);
        }
    } else if (actor[0x18] != 0) {
        if (data_0212ceca[link[0xa] * 0x94] == 0x80 && (data_0212c58c[link[0xa]] & 1)) {
            actor[0x17] = 1;
            actor[0x18] = 0;
            *(u16*)(actor + 0x6e) = 0x10;
            actor[0x6c] = 8;
            Ent_PlaySfx(0x97);
        }
    }
    actor[0x21] = ((s8 (*)[9])(void*)En_frameTable)[actor[0x2a]][actor[0x17] | (actor[0x18] << 2)];
    actor[0x2f] = (*(u8**)(actor + 0x54))[0x2f];
    if (actor[0x6c] == 0)
        return;
    if (--actor[0x6c] == 0) {
        u8* p = actor + 0x17;
        if (actor[0x17] == 0)
            p = actor + 0x18;
        if (*p != 1)
            return;
        *p = 2;
        actor[0x6c] = 0xf;
        *(u16*)(actor + 0x6e) = 0x80;
        return;
    }
    *(u32*)(*(u8**)(actor + 0x54) + 0x6c) += *(u16*)(actor + 0x6e);
    if (*(u32*)(*(u8**)(actor + 0x54) + 0x6c) > 0x200)
        *(u32*)(*(u8**)(actor + 0x54) + 0x6c) = 0x200;
}

// opt_propagation off keeps the dirty value d defined before the parent load (ROM register order).
#pragma opt_propagation off
// rom: 0x020713a0 En_blit
extern "C" void En_blit(u8* actor)
{
    u8* map;
    u8* fx;
    u8* p;
    int flag;
    int code;
    u8 i;
    u8 n;
    u8 d;
    int dx;
    int dy;
    int dd;
    int spd;
    u16 t;
    u8* e;

    map = Func_02056f30(*(u16*)(actor + 0x50));
    flag = 0;
    e = (u8*)(void*)En_table;
    for (i = 0; i < 4 && *(u8**)(e + 0x28) != 0; i++, e += 0x94) {
        if (!(e[2] & 0x80) && !(*(u16*)(e + 0x36) & 0x1000))
            L_02085e08(actor, *(u8**)(e + 0x28));
    }
    *(u32*)(actor + 0x7c) += *(u32*)(actor + 0x6c);
    if (*(u32*)(actor + 0x6c) != 0) {
        *(u32*)(actor + 0xc) = 0x100;
        for (n = (*(u32*)(actor + 0x6c) >> 8) + 1; n != 0; n--) {
            t = *(u16*)(actor + 0x74);
            actor[0x2b] = actor[0x2a] << 2;
            if (n - 1 == 0)
                *(u32*)(actor + 0xc) = *(u32*)(actor + 0x6c) & 0xff;
            if (t & 0x4000) {
                *(u16*)(map + (((*(s16*)(actor + 0x32) - *(u16*)(data_0212c648 + 0x18)) >> 4) | (((*(s16*)(actor + 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) << 6)) * 2 + 4) = t;
                *(u16*)(actor + 0x74) = 0;
            }
            func_0204fd40(actor);
            code = L_02083c84(actor);
            if (code == *(u16*)(actor + 0x74))
                continue;
            *(u16*)(actor + 0x74) = code;
            if (!(code != 0x4016 && code != 0x4017)) {
                *(u16*)(map + (((*(s16*)(actor + 0x32) - *(u16*)(data_0212c648 + 0x18)) >> 4) | (((*(s16*)(actor + 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) << 6)) * 2 + 4) = 0x4019;
                continue;
            }
            code = L_02083cdc(actor);
            if (code == 0x2e)
                flag = 1;
            switch (code) {
            case 0x35:
            case 0x5e:
            case 0x60:
            case 0x62:
            case 0x64:
                break;
            case 0x2f:
            case 0x36:
            case 0x37:
                d = actor[0x2a];
                if (d == 0 || d == 4)
                    break;
                if (d & 2)
                    actor[0x2a] = (d + 1) & 7;
                else
                    actor[0x2a] = (d - 1) & 7;
                break;
            case 0x30:
            case 0x38:
            case 0x39:
                d = actor[0x2a];
                if (d == 6 || d == 2)
                    break;
                if (d & 2)
                    actor[0x2a] = (d - 1) & 7;
                else
                    actor[0x2a] = (d + 1) & 7;
                break;
            case 0x31:
                if (actor[0x2a] == 0)
                    actor[0x2a] = 1;
                else
                    actor[0x2a] = 5;
                break;
            case 0x32:
                if (actor[0x2a] == 2)
                    actor[0x2a] = 1;
                else
                    actor[0x2a] = 5;
                break;
            case 0x33:
                if (actor[0x2a] == 4)
                    actor[0x2a] = 3;
                else
                    actor[0x2a] = 7;
                break;
            case 0x34:
                if (actor[0x2a] == 0)
                    actor[0x2a] = 7;
                else
                    actor[0x2a] = 3;
                break;
            case 0x2e:
                d = actor[0x2a];
                actor[0x17] = actor[0x18] = 0xff;
                actor[0x78] = actor[0x2a] = d ^ 4;
                actor[0x14] = 1;
                *(u32*)(actor + 0x6c) = 0;
                *(u16*)(actor + 0x70) = *(s16*)(actor + 0x32);
                *(u16*)(actor + 0x72) = *(s16*)(actor + 0x36);
                Ent_PlaySfx(0x5a);
                break;
            default:
                code = L_02083cdc(actor);
                switch (code) {
                case 0x43:
                    actor[0x14] = 5;
                    Obj_SetTile(actor, 8);
                    d = 3;
                    p = *(u8**)(actor + 0x58);
                    EN_DIRTY(*(u8**)(p + 0x64)) = d;
                    EN_DIRTY(*(u8**)(p + 0x68)) = d;
                    func_0202954c();
                    return;
                case 0x21:
                    actor[0x14] = 5;
                    Obj_SetTile(actor, 8);
                    d = 0x11;
                    p = *(u8**)(actor + 0x58);
                    EN_DIRTY(*(u8**)(p + 0x64)) = d;
                    EN_DIRTY(*(u8**)(p + 0x68)) = d;
                    func_0202954c();
                    return;
                }
                *(u16*)(actor + 0x32) = *(u16*)(actor + 0x70);
                *(u16*)(actor + 0x36) = *(u16*)(actor + 0x72);
                actor[0x2a] = actor[0x78];
                *(u32*)(actor + 0x7c) = 0;
                return;
            }
        }
    }
    if (!(actor[0x2a] & 1)) {
        fx = 0;
        switch ((u8)SDK_02083ccc(actor, ((s8*)(void*)data_020db854)[actor[0x2a]], ((s8*)(void*)data_020db854)[actor[0x2a] + 1])) {
        case 0x5d:
            if (!flag)
                fx = F_02076858(0x54, 0, 0);
            break;
        case 0x5f:
            if (!flag)
                fx = F_02076858(0x54, 2, 0);
            break;
        case 0x63:
            if (!flag)
                fx = F_02076858(0x54, 1, 0);
            break;
        case 0x61:
            if (!flag)
                fx = F_02076858(0x54, 3, 0);
            break;
        }
        if (fx != 0) {
            *(s16*)(fx + 0x32) = *(s16*)(actor + 0x32) + ((s8*)(void*)data_020db854)[actor[0x2a]];
            *(s16*)(fx + 0x36) = *(s16*)(actor + 0x36) + ((s8*)(void*)data_020db854)[actor[0x2a] + 1];
        }
        dd = actor[0x2a] ^ 4;
        dx = ((s8*)(void*)data_020db854)[dd];
        dy = ((s8*)(void*)data_020db854)[dd + 1];
        switch ((u8)SDK_02083ccc(actor, dx, dy)) {
        case 0x5e:
            fx = F_02076858(0x54, 4, 0);
            if (fx != 0) {
                *(s16*)(fx + 0x32) = *(s16*)(actor + 0x32) + dx;
                *(s16*)(fx + 0x36) = *(s16*)(actor + 0x36) + dy;
            }
            break;
        case 0x60:
            fx = F_02076858(0x54, 6, 0);
            if (fx != 0) {
                *(s16*)(fx + 0x32) = *(s16*)(actor + 0x32) + dx;
                *(s16*)(fx + 0x36) = *(s16*)(actor + 0x36) + dy;
            }
            break;
        case 0x64:
            fx = F_02076858(0x54, 5, 0);
            if (fx != 0) {
                *(s16*)(fx + 0x32) = *(s16*)(actor + 0x32) + dx;
                *(s16*)(fx + 0x36) = *(s16*)(actor + 0x36) + dy;
            }
            break;
        case 0x62:
            fx = F_02076858(0x54, 7, 0);
            if (fx != 0) {
                *(s16*)(fx + 0x32) = *(s16*)(actor + 0x32) + dx;
                *(s16*)(fx + 0x36) = *(s16*)(actor + 0x36) + dy;
            }
            break;
        }
    }
    if (actor[0x2a] & 0xfb)
        *(void**)(actor + 0x48) = (void*)data_020db85c;
    else
        *(void**)(actor + 0x48) = (void*)data_020db864;
    if (!(actor[0x2a] & 1)) {
        if (actor[0x2a] & 2)
            *(s16*)(actor + 0x36) = (*(s16*)(actor + 0x36) & 0xfff0) + 8;
        else
            *(s16*)(actor + 0x32) = (*(s16*)(actor + 0x32) & 0xfff0) + 8;
    }
    spd = *(int*)(actor + 0x6c);
    if (spd != 0) {
        spd -= 0x20;
        *(int*)(actor + 0x6c) = spd;
        if (spd < 0)
            *(int*)(actor + 0x6c) = 0;
    }
    if (actor[0x23] != actor[0x2a])
        Obj_SetTile(actor, actor[0x2a]);
    if (*(u32*)(actor + 0x7c) >= 0x2000) {
        Ent_PlaySfx(0x72);
        *(u32*)(actor + 0x7c) = 0;
    }
    func_02071ae0(actor);
}

#pragma opt_propagation reset


// rom: 0x020719f0 En_reenter
asm void En_reenter(...)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    dcd REGW(0xfa004fe0, 0xfa004fd8, 0xfa004fc7) // bl Obj_Commit
    ldrb r0, [r4, #0x29]
    tst r0, #0x80
    ldmeqfd sp!, {r4, pc}
    ldrb r0, [r4, #0x78]
    mov lr, #0xff
    ldrh r1, [r4, #0x72]
    strb r0, [r4, #0x2a]
    tst r0, #0xfb
    ldrne r0, =data_020db85c
    ldrh r2, [r4, #0x70]
    ldreq r0, =data_020db864
    mov ip, #1
    mov r3, #0
    strh r1, [r4, #0x36]
    str r0, [r4, #0x48]
    mov r1, #0
    mov r0, r4
    strb lr, [r4, #0x18]
    strb lr, [r4, #0x17]
    strb lr, [r4, #0x23]
    strb ip, [r4, #0x14]
    str r3, [r4, #0x7c]
    strh r2, [r4, #0x32]
    str r1, [r4, #0x6c]
    dcd REGW(0xfa004888, 0xfa004880, 0xfa00486f) // bl L_02083c84
    strh r0, [r4, #0x74]
    ldmia sp!, {r4, pc}
}
// rom: 0x02071a70 En_speedIndex
extern "C" u8 En_speedIndex(u8* a, u8* b, int c)
{
    u8 d = a[0x2a];
    u8 i;
    if (c == 0)
        d ^= 4;
    i = (d + 2) & 6;
    while (L_02083d18(b, En_speedTable[i], En_speedTable[i + 1]) != 0)
        i = (i + 2) & 6;
    return i << 2;
}

// rom: 0x02071ae0 func_02071ae0
extern "C" void func_02071ae0(u8*)
{
}

// rom: 0x02071ae4 func_02071ae4
extern "C" void func_02071ae4(u8* actor)
{
    ((void (**)(u8*))data_020db914)[actor[0x14]](actor);
}

// rom: 0x02071b00 En_spawnKind84
extern "C" void En_spawnKind84(u8* actor)
{
    actor[0x14] = 1;
    actor[0x17] = 4;
    actor[0xb] = func_02061dc4(actor) * 0x18;
    A6_TileStore16(0, (u16)(((*(s16*)(actor + 0x32) - *(u16*)(data_0212c648 + 0x18)) >> 4) | (((*(s16*)(actor + 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) << 6)), *(u16*)(actor + 0x50));
}

// rom: 0x02071b6c En_kind84_1
extern "C" void En_kind84_1(u8* actor)
{
    u16* p;
    if (--actor[0x17] != 0)
        return;
    actor[0x17] = 4;
    actor[0x14] = 2;
    if (g_0212c7c8[1] == 1)
        p = (u16*)(void*)data_020dbaa0 + ((actor[0xa] & 3) * 6 + actor[0xb]);
    else
        p = (u16*)(void*)data_020db9e0 + ((actor[0xa] & 3) * 6 + actor[0xb]);
    En_patch6(actor, p);
    L_02085f98(actor, 0x11);
}

// rom: 0x02071bec En_kind84_2
extern "C" void En_kind84_2(u8* actor)
{
    u16* p;
    if (--actor[0x17] != 0)
        return;
    if (g_0212c7c8[1] == 1) {
        if (actor[0xa] & 4)
            p = (u16*)(void*)data_020dbb00 + ((actor[0xa] & 3) * 6 + actor[0xb]);
        else
            p = (u16*)(void*)data_020db920 + ((actor[0xa] & 3) * 6 + actor[0xb]);
    } else {
        if (actor[0xa] & 4)
            p = (u16*)(void*)data_020db980 + ((actor[0xa] & 3) * 6 + actor[0xb]);
        else
            p = (u16*)(void*)data_020dba40 + ((actor[0xa] & 3) * 6 + actor[0xb]);
    }
    En_patch6(actor, p);
    Ent_Free(actor);
}

// rom: 0x02071c8c En_patch6
extern "C" void En_patch6(u8* actor, u16* p)
{
    int pos = (u16)(((*(s16*)(actor + 0x32) - *(u16*)(data_0212c648 + 0x18)) >> 4) | (((*(s16*)(actor + 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) << 6));
    switch (actor[0xa] & 3) {
    case 0:
        func_02021c28(p[0], (u16)(pos - 0x41), 0x8000);
        func_02021c28(p[1], (u16)(pos - 0x40), 0x8000);
        func_02021c28(p[2], (u16)(pos - 0x3f), 0x8000);
        func_02021c28(p[3], (u16)(pos - 1), 0x4000);
        func_02021c28(p[4], (u16)pos, 0x4000);
        func_02021c28(p[5], (u16)(pos + 1), 0x4000);
        break;
    case 1:
        func_02021c28(p[0], (u16)(pos - 0x40), 0x4000);
        func_02021c28(p[1], (u16)(pos - 0x3f), 0x8000);
        func_02021c28(p[2], (u16)pos, 0x4000);
        func_02021c28(p[3], (u16)(pos + 1), 0x8000);
        func_02021c28(p[4], (u16)(pos + 0x40), 0x4000);
        func_02021c28(p[5], (u16)(pos + 0x41), 0x8000);
        break;
    case 2:
        func_02021c28(p[0], (u16)(pos - 1), 0x4000);
        func_02021c28(p[1], (u16)pos, 0x4000);
        func_02021c28(p[2], (u16)(pos + 1), 0x4000);
        func_02021c28(p[3], (u16)(pos + 0x3f), 0x8000);
        func_02021c28(p[4], (u16)(pos + 0x40), 0x8000);
        func_02021c28(p[5], (u16)(pos + 0x41), 0x8000);
        break;
    case 3:
        func_02021c28(p[0], (u16)(pos - 0x41), 0x8000);
        func_02021c28(p[1], (u16)(pos - 0x40), 0x4000);
        func_02021c28(p[2], (u16)(pos - 1), 0x8000);
        func_02021c28(p[3], (u16)pos, 0x4000);
        func_02021c28(p[4], (u16)(pos + 0x3f), 0x8000);
        func_02021c28(p[5], (u16)(pos + 0x40), 0x4000);
        break;
    }
}

// rom: 0x02071f4c func_02071f4c
extern "C" void func_02071f4c(u8* actor)
{
    if (actor[0xa] != 0)
        ((void (**)(u8*))(void*)data_02116484)[actor[0x14]](actor);
    else
        ((void (**)(u8*))(void*)data_0211648c)[actor[0x14]](actor);
}

// rom: 0x02071f88 En_enter02
extern "C" void En_enter02(u8* actor)
{
    u8* p;
    actor[0x14]++;
    *(void**)(actor + 0x48) = (void*)data_020dbb64;
    p = *(u8**)(actor + 0x58);
    actor[0x3c] = p[0x3c] | 0x80;
    *(u16*)(actor + 0x5c) = *(u16*)(p + 0x5c);
    actor[0x3f] = 1;
    actor[0x40] = 0x3f;
    if (actor[0xa] != 0) {
        actor[0x17] = 0x78;
        *(u16*)(actor + 0x64) = 0x1e0;
        EN_BITS(actor).f0 = 1;
        Obj_SetTile(actor, 0);
        En_timer02(actor);
        return;
    }
    *(u32*)(actor + 0x30) = *(u32*)(p + 0x30);
    *(u32*)(actor + 0x34) = *(u32*)(p + 0x34);
    *(u16*)(actor + 0x50) = *(u16*)(p + 0x50);
    EN_BITS(actor).f14 = EN_BITS(p).f14;
    EN_B5E(actor).b0 = EN_B5E(p).b0;
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0)
        return;
    if (data_0212c504[0] == (*(u8**)(actor + 0x58))[0xa])
        *(u8**)data_0212c648 = actor;
}

// rom: 0x020720a0 En_update02
void En_update02(u8* actor)
{
    u8* link;
    u8 cur;
    if (EN_FLAGS16(*(u8**)(actor + 0x58)) & 0x1000) {
        EN_FLAGS16(*(u8**)(actor + 0x58)) &= 0xf7ff;
        *(u8**)data_0212c648 = *(u8**)(actor + 0x58);
        Ent_Free(actor);
        return;
    }
    cur = data_0212c504[0];
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0)
        cur = *WmManager_instance();
    link = *(u8**)(actor + 0x58);
    if (EN_FLAGS16(link) & 0x800) {
        u8 st = actor[0x41];
        int code;
        if (!(st & 0x80))
            goto copy;
        // Explicit goto tree in ROM order: a switch pivots differently.
        code = st & 0x7f;
        if (code > 12)
            goto high;
        if (code >= 12)
            goto remove;
        if (code > 4)
            goto mid;
        if (code < 0)
            return;
        if (code == 0)
            goto spawn;
        if (code == 4)
            goto remove;
        return;
    mid:
        if (code == 8)
            goto remove;
        return;
    high:
        if (code > 16)
            goto higher;
        if (code == 16)
            goto remove;
        return;
    higher:
        if (code != 19)
            return;
    remove:
        EN_FLAGS16(link) &= 0xf7ff;
        link = *(u8**)(actor + 0x58);
        if (cur == link[0xa])
            *(u8**)data_0212c648 = link;
        Ent_Free(actor);
        return;
    spawn:
        {
            u8* other = *(u8**)(actor + 0x4c);
            u8* fx;
            if ((EN_FLAGS16(other) & 0x1881) == 0 && EN_DIRTY(other) == 0 && other[0x14] == 1
                && (*(u8**)(En_fxTable + other[0xa] * 0x94))[0x3d] == 0) {
                fx = F_02076858(0x55, 0, 0);
                if (fx == 0)
                    return;
                *(u8**)(fx + 0x58) = *(u8**)(actor + 0x4c);
                EN_FLAGS16(*(u8**)(actor + 0x4c)) |= 0x800;
                EN_DIRTY(*(u8**)(actor + 0x4c)) = 0xd;
            }
        }
        return;
    copy:
        *(u16*)(actor + 0x50) = *(u16*)(link + 0x50);
        return;
    }
    if (cur == link[0xa])
        *(u8**)data_0212c648 = link;
    Ent_Free(actor);
}

#define EN_FLAGS_OF(p) (*(u16*)((u8*)(void*)En_flags + (p)[0xa] * 0x94))
extern "C" u16 g_pflagB[];      // 0x0212C58C
// Clears the linked record's "paired" flag (0x400) and frees this record.
static inline void En_unpair(u8* actor)
{
    EN_FLAGS_OF(*(u8**)(actor + 0x58)) &= 0xfbff;
    Ent_Free(actor);
}

// rom: 0x02072280 En_timer02
extern "C" void En_timer02(u8* actor)
{
    (*(u16*)(actor + 0x64))--;
    if ((EN_FLAGS_OF(*(u8**)(actor + 0x58)) & 0x1810) || *(u16*)(actor + 0x64) == 0) {
        En_unpair(actor);
        return;
    }
    if (g_pflagB[(*(u8**)(actor + 0x58))[0xa]] != 0)
        actor[0x18]++;
    if (actor[0x18] > 0x1e) {
        En_unpair(actor);
        return;
    }
    {
        u8* link = *(u8**)(actor + 0x58);
        *(s16*)(actor + 0x32) = *(s16*)(link + 0x32) + ((s8*)(void*)data_020dbb60)[link[0x2a] >> 1];
        *(s16*)(actor + 0x36) = *(s16*)(link + 0x36) - 6;
        *(u32*)(actor + 0x38) = *(u32*)(link + 0x38);
        *(u16*)(actor + 0x50) = *(u16*)(link + 0x50);
        EN_BITS(actor).f14 = EN_BITS(link).f14;
        EN_BITS(actor).f30 = EN_BITS(link).f30;
        if ((link[0x2a] >> 1) == 2) {
            EN_B5E(actor).b0 = 1;
            *(s16*)(actor + 0x36) -= 2;
        } else {
            EN_B5E(actor).b0 = 3;
        }
    }
    if (!(actor[0xa] & 0x80) && actor[0x17]-- == 0) {
        func_02025d9c(*(u8**)(actor + 0x58), -4);
        actor[0x17] = 0x78;
        (*(u8**)(actor + 0x58))[0x3d] = 0x10;
        L_02085f98(*(u8**)(actor + 0x58), 0xc3);
    }
    // The free path is the else arm so it lands at the end, after the hit-code tree.
    if (EN_FLAGS_OF(*(u8**)(actor + 0x58)) & 0x400) {
        Obj_Commit(actor);
        if (actor[0xa] & 0x80)
            return;
        {
            u8 hit = actor[0x41];
            if (!(hit & 0x80))
                return;
            // Explicit goto tree: a switch pivots differently and merges the `< 0` / `== 0` tests.
            int code = hit & 0x7f;
            if (code > 8)
                goto high;
            if (code >= 8)
                goto unpair;
            if (code > 4)
                return;
            if (code < 0)
                return;
            if (code == 0)
                goto respawn;
            if (code == 4)
                goto unpair;
            return;
        high:
            if (code > 12)
                goto higher;
            if (code == 12)
                goto unpair;
            return;
        higher:
            if (code != 16)
                return;
        unpair:
            En_unpair(actor);
            return;
        respawn:
            if (EN_FLAGS_OF(*(u8**)(actor + 0x4c)) & 0x400)
                return;
            {
                u8* s = F_02076858(0x55, 1, 0);
                if (s == 0)
                    return;
                *(u8**)(s + 0x58) = *(u8**)(actor + 0x4c);
                EN_FLAGS_OF(*(u8**)(actor + 0x4c)) |= 0x400;
            }
        }
    } else {
        Ent_Free(actor);
    }
}

// rom: 0x02072554 En_spawnKind86
extern "C" void En_spawnKind86(int kind)
{
    u8* fx = F_02076858(0x56, kind, 0);
    if (fx == 0)
        return;
    EN_BITS(fx).f16 = kind + 7;
    EN_BITS(fx).f20 = EN_BITS(fx).f16;
    fx[0x20] = kind << 5;
    fx[0x2a] = 4;
    EN_BITS(fx).f14 = 2;
    *(u8**)((u8*)(void*)En_fxTable + kind * 0x94) = fx;
}

// rom: 0x020725d0 En_setKindFlags
extern "C" void En_setKindFlags(int kind, u8 a, u8 b)
{
    int off = kind * 0x94;
    ((u8*)(void*)En_dirtyByte)[off] = 3;
    ((u8*)(void*)En_slotA)[off] = a;
    ((u8*)(void*)En_slotB)[off] = b;
}

// rom: 0x02072608 func_02072608
extern "C" void func_02072608(u8* actor)
{
    En_loadAnim(actor);
    ((void (**)(u8*))(void*)data_02116500)[actor[0x14]](actor);
    En_checkAnim(actor);
}

// rom: 0x02072638 En_loadAnim
extern "C" void En_loadAnim(u8* actor)
{
    u8* t = (u8*)(void*)En_table + actor[0xa] * 0x94;
    u8 v;
    if (actor[0x14] != 0 && (v = t[0xc]) != 0) {
        actor[0x14] = v;
        actor[0x15] = 0;
        actor[0x17] = t[0x38];
        actor[0x18] = t[0x39];
        t[0xc] = 0;
    }
}

// rom: 0x02072684 En_checkAnim
extern "C" void En_checkAnim(u8* actor)
{
    u8* t = (u8*)(void*)En_table + actor[0xa] * 0x94;
    u16 v = *(u16*)(t + 8);
    int hi = v >> 8;
    u8 lo = v;
    EN_BITS(actor).f2 = actor[0x2a] > 4;
    if (lo < 0xa8)
        lo += actor[0x2a] / 2;
    if ((hi &= 0xff) == actor[0x1b] && lo == actor[0x23])
        return;
    actor[0x1b] = hi;
    func_020859a0(actor, lo);
}

// rom: 0x02072704 En_startAnim
extern "C" void En_startAnim(u8* actor)
{
    actor[0x14]++;
    actor[0x1b] = 0;
    if (EN_DIRTY(actor) != 0)
        En_loadAnim(actor);
    actor[0x23] = 0xff;
    if (EN_ANIM_ID(actor) == 0)
        EN_ANIM_ID(actor) = 0;
}

// rom: 0x02072774 func_02072774
void func_02072774(void)
{  }

// rom: 0x02072778 En_animClear
extern "C" void En_animClear(u8* actor)
{
    EN_ANIM_ID(actor) = 0;
}

// rom: 0x02072798 func_02072798
extern "C" void func_02072798(u8* actor)
{
    ((void (**)(u8*))(void*)data_021164a8)[actor[0x15]](actor);
}

// rom: 0x020727b4 En_animStep
extern "C" void En_animStep(u8* actor)
{
    actor[0x15]++;
    EN_ANIM_ID(actor) = 4;
}

// rom: 0x020727e0 En_animTick
extern "C" void En_animTick(u8* actor)
{
    if (actor[0x17] != 0xff) {
        if (actor[0x18] != 0) {
            actor[0x18]--;
        } else {
            u8 d = actor[0x2a];
            *(u32*)(actor + 0xc) = 0x100;
            actor[0x2b] = d << 2;
            func_0204fd40(actor);
            if (--actor[0x17] == 0)
                EN_DIRTY(actor) = 2;
        }
    }
    fn_02085934(actor, actor[0x1b]);
}

// rom: 0x02072860 func_02072860
extern "C" void func_02072860(u8* actor)
{
    ((void (**)(u8*))(void*)data_021164b0)[actor[0x15]](actor);
}

// rom: 0x0207287c En_animStep2
extern "C" void En_animStep2(u8* actor)
{
    actor[0x15]++;
    EN_ANIM_ID(actor) = 0xad;
}

// rom: 0x020728a8 En_animTick2
extern "C" void En_animTick2(u8* actor)
{
    if (actor[0x17] != 0xff && --actor[0x17] == 0)
        EN_DIRTY(actor) = 2;
    if (actor[0x29] & 0x80)
        return;
    fn_02085934(actor, actor[0x1b]);
}

// rom: 0x020728fc func_020728fc
void func_020728fc(void)
{  }

// rom: 0x02072900 func_02072900
extern "C" void func_02072900(u8* actor)
{
    ((void (**)(u8*))(void*)data_021164c0)[actor[0x15]](actor);
}

// rom: 0x0207291c En_animStep3
extern "C" void En_animStep3(u8* actor)
{
    actor[0x15]++;
    EN_ANIM_ID(actor) = 0x1af;
}

// rom: 0x0207294c En_animTick3
extern "C" void En_animTick3(u8* actor)
{
    if (EN_SLOTA(actor) != 0) {
        while (!(actor[0x29] & 0x80))
            Obj_Commit(actor);
        fn_02085934(actor, actor[0x1b]);
        EN_SLOTA(actor) = 0;
        return;
    }
    if (actor[0x29] & 0x80)
        return;
    fn_02085934(actor, actor[0x1b]);
}

// rom: 0x020729d4 func_020729d4
extern "C" void func_020729d4(u8* actor)
{
    ((void (**)(u8*))(void*)data_021164b8)[actor[0x15]](actor);
}

// rom: 0x020729f0 En_animStep4
extern "C" void En_animStep4(u8* actor)
{
    actor[0x15]++;
    EN_ANIM_ID(actor) = 0x250;
}

// rom: 0x02072a1c func_02072a1c
extern "C" void func_02072a1c(u8* actor)
{
    func_02085934(actor, actor[0x1b]);
}

// rom: 0x02072a2c func_02072a2c
extern "C" void func_02072a2c(u8* actor)
{
    ((void (**)(u8*))(void*)data_02116498)[actor[0x15]](actor);
}

// rom: 0x02072a48 En_animStep5
extern "C" void En_animStep5(u8* actor)
{
    actor[0x15]++;
    actor[0x2b] = ((actor[0x2a] + 4) & 7) << 2;
    *(u32*)(actor + 0xc) = 0x80;
    EN_ANIM_ID(actor) = 4;
}

// rom: 0x02072a94 En_animTick5
extern "C" void En_animTick5(u8* actor)
{
    func_0204fd40(actor);
    fn_02085934(actor, actor[0x1b]);
    if (--actor[0x17] == 0)
        EN_DIRTY(actor) = 2;
}

// rom: 0x02072ae0 func_02072ae0
extern "C" void func_02072ae0(u8* actor)
{
    ((void (**)(u8*))(void*)data_021164c8)[actor[0x15]](actor);
}

// rom: 0x02072afc En_animStep6
extern "C" void En_animStep6(u8* actor)
{
    actor[0x15]++;
    EN_ANIM_ID(actor) = 0xae;
    actor[0x2b] = 9;
    *(u32*)(actor + 0xc) = 0x400;
}

// rom: 0x02072b38 En_animTick6
extern "C" void En_animTick6(u8* actor)
{
    func_0204fd40(actor);
    fn_02085934(actor, actor[0x1b]);
    *(s32*)(actor + 0xc) -= 0x14;
    if (*(s16*)(actor + 0x32) <= 0xb8)
        return;
    *(s16*)(actor + 0x32) = 0xb8;
    actor[0x15]++;
    EN_ANIM_ID(actor) = 0x1af;
    actor[0x2a] = 2;
    a5_sound(0x1fc);
}

// rom: 0x02072bac func_02072bac
extern "C" void func_02072bac(u8* actor)
{
    if (actor[0x29] & 0x80)
        return;
    fn_02085934(actor, actor[0x1b]);
}

// rom: 0x02072bc8 func_02072bc8
extern "C" void func_02072bc8(u8* actor)
{
    ((void (**)(u8*))(void*)data_021164a0)[actor[0x15]](actor);
}

// rom: 0x02072be4 En_animStep7
extern "C" void En_animStep7(u8* actor)
{
    actor[0x15]++;
    *(u32*)(actor + 0x10) = 0x20000;
    EN_ANIM_ID(actor) = 0xc;
    a5_sound(0xd);
}

// rom: 0x02072c24 En_animTick7
extern "C" void En_animTick7(u8* actor)
{
    fn_02085934(actor, actor[0x1b]);
    if (L_020856cc(actor, 0x4000) != 0)
        return;
    a5_sound(0xe);
    EN_DIRTY(actor) = 2;
}

// rom: 0x02072c70 func_02072c70
extern "C" void func_02072c70(u8* actor)
{
    ((void (**)(u8*))(void*)data_021164e0)[actor[0x15]](actor);
}

// rom: 0x02072c8c En_animStep8
extern "C" void En_animStep8(u8* actor)
{
    if (actor[0xa] == 0) {
        actor[0x15]++;
        actor[0x2b] = 0x1e;
        *(u32*)(actor + 0xc) = 0x140;
        actor[0x2a] = 0;
        actor[0x17] = 0x1e;
        EN_ANIM_ID(actor) = 4;
    } else {
        actor[0x15] = 4;
        actor[0x2a] = 4;
        EN_ANIM_ID(actor) = 0x1b1;
        EN_BITS(actor).f30 = EN_BITS(EN_LINK()).f30;
        EN_BITS(actor).f14 = EN_BITS(EN_LINK()).f14;
        EN_BITS(actor).f0 = 0;
    }
    EN_B5E(actor).b0 = (u8)(3 - actor[0xa]);
    actor[0x2e] = 3;
    EN_B5E(actor).b2 = 1;
}

// rom: 0x02072d7c En_animTick8
extern "C" void En_animTick8(u8* actor)
{
    if (actor[0x17] != 0) {
        actor[0x17]--;
        return;
    }
    fn_02085934(actor, actor[0x1b]);
    func_0204fd40(actor);
    if (*(s16*)(actor + 0x36) >= 0xe2)
        return;
    *(s16*)(actor + 0x36) = 0xe2;
    actor[0x2b] = 0x18;
    actor[0x2a] = 6;
    actor[0x15]++;
}

// rom: 0x02072ddc En_animTick9
extern "C" void En_animTick9(u8* actor)
{
    fn_02085934(actor, actor[0x1b]);
    func_0204fd40(actor);
    if (*(s16*)(actor + 0x32) >= 0x80)
        return;
    *(s16*)(actor + 0x32) = 0x80;
    actor[0x2a] = 4;
    EN_ANIM_ID(actor) = 0;
    actor[0x17] = 0x3c;
    actor[0x15]++;
}

// rom: 0x02072e44 En_animTick10
extern "C" void En_animTick10(u8* actor)
{
    if (actor[0x17] != 0) {
        if (--actor[0x17] != 0)
            return;
        EN_ANIM_ID(actor) = 0x1b1;
        a5_sound(0x228);
        EN_STATE() |= 2;
        return;
    }
    if (!(actor[0x29] & 0x80)) {
        fn_02085934(actor, actor[0x1b]);
        return;
    }
    a5_sound(0x80040008);
    a5_sound(0x20);
    EN_STATE() |= 4;
    actor[0x15]++;
}

// rom: 0x02072ef4 En_animTick11
extern "C" void En_animTick11(u8* actor)
{
    if (actor[0xa] != 0) {
        if (!(actor[0x29] & 0x80))
            fn_02085934(actor, actor[0x1b]);
        *(s16*)(actor + 0x32) = *(s16*)(*(u8**)((u8*)(void*)En_table + 0x28) + 0x32);
        *(s16*)(actor + 0x36) = *(s16*)(*(u8**)((u8*)(void*)En_table + 0x28) + 0x36);
    }
    if (EN_STATE() & 8)
        actor[0x15]++;
}

// rom: 0x02072f5c En_animTick12
extern "C" void En_animTick12(u8* actor)
{
    *(u32*)(actor + 0x1c) = (*(u32*)(actor + 0x1c) & ~3) | 1;
    Scroll_Update(actor);
    if (!(EN_STATE() & 0x10))
        return;
    EN_ANIM_ID(actor) = 0;
    actor[0x15]++;
    *(u32*)(actor + 0x1c) = (*(u32*)(actor + 0x1c) & ~3) | 1;
}


// rom: 0x02072fc8 En_animStep13
extern "C" void En_animStep13(u8* actor)
{
    u8 d;
    if (!(EN_STATE() & 0x20))
        return;
    d = 6;
    if (actor[0xa] > 1)
        d = 2;
    actor[0x2a] = d;
    actor[0x2b] = actor[0x2a] << 2;
    *(u32*)(actor + 0xc) = 0x100;
    actor[0x17] = 0xc;
    actor[0x15]++;
    EN_ANIM_ID(actor) = 4;
}
// rom: 0x0207303c En_animTick13
extern "C" void En_animTick13(u8* actor)
{
    fn_02085934(actor, actor[0x1b]);
    func_0204fd40(actor);
    if (actor[0x17] != 0 && --actor[0x17] == 0) {
        actor[0x2a] = 4;
        actor[0x2b] = 0x10;
    }
    if (*(s16*)(actor + 0x36) > 0x13c)
        Ent_Free(actor);
}

}
