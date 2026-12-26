// Cluster 0x0209554c..0x02099f5c - the Four Swords "RULE" (link/puzzle) subsystem.
//
// Identified from: data_0211B298 (a pattern table indexed by Rule+0x06), the
// 0x1000 / 0x7f15 / 0x2c4 / 0x22c / 0x0803 constants that are entity *type ids* and flag
// words in this class, the globals 0x0212C510/0x0212C514/0x0212CAF0/0x0212CB60/0x0212CEB0,
// and the vtable neighbours Cls_0211b0cc__vptr_user* at 0x02090c88..0x02092234.
//
// See docs/decomp/a1_rules.md for the object map and the field-offset table.
//
// Carved unit 0x0209554c-0x02099f5c (dsd/arm9/delinks.txt), defined in ROM order and exported
// under the dsd/arm9/symbols.txt names (a1_rules.h declares them, C linkage).  Rule_AutoTarget
// is still a ROM transcription.  C bodies call the
// Thumb targets by their dsd symbol or odd lcf alias (declared below).  Rule_SetLink and Link_Bind address
// RAM dsd gives no symbol.
#define EXTERN_C_DECL extern "C"

#define func_02099620 func_02099620_hdr  // header declares it (void); defined with its real args below
#define Cls_0211b0cc_Build Cls_0211b0cc_Build_hdr  // header declares the solver entry points (void)
#define Cls_0211b0cc_Solve Cls_0211b0cc_Solve_hdr
#define Cls_0211b0cc_Resolve Cls_0211b0cc_Resolve_hdr
#include "a1_rules.h"
#undef func_02099620
#undef Cls_0211b0cc_Build
#undef Cls_0211b0cc_Solve
#undef Cls_0211b0cc_Resolve
#include "../region.h"

struct Vec2s { s16 x, y; };

extern "C" {
s32 Actor_maskCells(Rule* p, s32 cell, s32 side, s16 x, s16 y, u16 flags);
s32 Actor_maskTest(Rule* p, u32 tile, u32 side, Node* n, s16 x, s16 y);
s32 Actor_overlapAt(Rule* p, Node* n, s16 x, s16 y);
s32 Actor_queryMode(Rule* p, Ent* e);
s32 Actor_queryTile21(Rule* p, u32 tile, Node* n, s16 x, s16 y);
s32 func_02012bc0(const void* a, const void* b); // distance of two fx32 vectors
s32 func_02029a44(s32 x);
s32 func_02043148(Node* n);
u32 func_02043184(Node* n);
s32 func_02094b94(Rule* p, s16 x, s16 y, u16 flags);
s32 func_02094d08(Rule* p, Ent* a, Ent* b);
s32 func_02095148(Rule* p, Ent* a, Ent* b, s32 x, s32 y);
void func_02099f5c(Link* l);
Vec2s func_0209a330(void* s);
Vec2s func_0209a358(void* s);
void func_0209a480(void* s, s32 n);
extern const u8 data_020dda98[3];
extern const u8 data_020dda9c[3];
extern const s16 data_020ddaa0[];
extern const u16 data_020ddaa4[4];
extern const u16 data_020ddaac[4];
extern const u16 data_020ddab4[];
extern const s16 data_020ddac4[];
extern const s16 data_020ddad4[];
extern const s16 data_020ddae4[];
extern const s16 data_020ddaf4[];
extern const s16 data_020ddb04[];
extern const s16 data_020ddb14[];
extern const u8 data_020ddb24[4];
extern const u8 data_020ddb28[4];
extern const u8 data_020ddb2c[4];
extern const u16 data_020ddb30[4];
extern const u16 data_020ddb38[4];
extern const u16 data_020ddb40[32];
extern char data_0211b298[];
// Read-only view of the rule tunables (lcf alias of data_0211b298).  Build's loads go through it so
// mwcc may schedule them above stores to the Rule, as the ROM does; Solve and func_02095878 need the
// plain declaration (the ROM keeps their loads after stores and reloads them after calls).
extern const u8 data_0211b298_ro[];
u32 L_02084600(u32 v); // Rand_Spread (Thumb)
s32 SDK_02083ccc(Node* n, s16 dx, s16 dy); // tile query (Thumb)
s32 L_02083c74(Node* n, s16 dx, s16 dy); // tile query (Thumb)
s32 L_02083d18(Node* n, s16 dx, s16 dy); // tile query (Thumb)
s32 L_02083c8c(s16 x, s16 y, u16 mask); // tile query (Thumb)
s32 SDK_02083d30(s16 x, s16 y, u16 mask); // tile query (Thumb)
void lbl_0208a06c(Node* n); // (Thumb)
extern u32 data_0212c6b0[];
extern u8 data_0212c6d0[]; // board-list sentinel (next +4)
extern u8 data_0212c7c8[];
extern const s16 data_0211b2dc[];
extern s16 data_0211b2e4[];
extern const s16 data_0211b2f4[];
extern u16 data_0212c510;
extern u16 data_0212c514;
extern u32 data_0212c538;
extern u16 data_02134cb0[];
extern u8 data_0217d384[];
extern char data_0212caf0[];
extern char data_0212cb60[];
}

// rom: 0x0209554c Rule_AdvancePattern
extern "C" s32 Rule_AdvancePattern(Rule* p, Link* l)
{
    Node* found[2];
    s32 dist[2];
    u32 z = 0;
    if (L_02084600(p->f08) != 0 && (p->f08 & (1 << p->f00))) {
        if (L_02084600(p->f08) >= 2) {
            p->f08 = z;
            p->f09 = z;
            p->f0c = z;
            return 1;
        }
        {
            s32 c = p->f06 + 1;
            u32 lim = (u8)data_0211b298[0];
            p->f06 = c;
            if ((c & 0xff) > lim) {
                Node* end;
                Node* n;
                u32 cnt;
                p->f06 = lim;
                n = (Node*)data_0212c6b0[13];
                end = (Node*)&data_0212c6b0[12];
                cnt = 0;
                if (n != end) {
                    u32 want;
                    u32 key = p->f09;
                    do {
                        want = 4;
                        if (key == 0xff)
                            want = 0x66;
                        if (n->f09 == want
                            && ((want == 4 && n->f0b == key) || (want == 0x66 && n->f0a == 1))) {
                            found[cnt] = n;
                            cnt++;
                            if (cnt >= 2) {
                                u32 i;
                                Node* ch;
                                for (i = 0; i < 2; i++) {
                                    Node* f = found[i];
                                    s32 dx = func_02029a44(f->x - l->pa->x);
                                    dist[i] = dx + func_02029a44(f->y - l->pa->y);
                                }
                                if (dist[0] > dist[1]) {
                                    l->s20 = found[0]->x;
                                    l->s22 = found[0]->y;
                                } else {
                                    l->s20 = found[1]->x;
                                    l->s22 = found[1]->y;
                                }
                                l->h38 = 3;
                                break;
                            }
                        }
                        n = n->f04;
                    } while (n != end);
                }
            }
        }
    } else {
        p->f06 = z;
    }
    p->f08 = 0;
    p->f09 = 0;
    return 0;
}

// rom: 0x020956ec func_020956ec
extern "C" unsigned int func_020956ec(void)
{ return 0; }

// rom: 0x020956f4 func_020956f4
// (Link_Resolve)
extern "C" s32 func_020956f4(Rule* p, Link* l)
{
    Ent* a = l->a;
    if (!(a->f36 & 0x1000)) {
        goto check_reset;
    }

    Ent* b = l->b;
    if ((b->f36 & 0x1000) && a->f90 == b->f90) {
        if (p->f00 != 0) {
            p->f00 = 0;
            p->f07 |= 1;
            p->f1a = (u16)((l->s18 & ~l->s1a) & 0x803);
            l->a->f3d = 0;
            p->f01 += 2;
            if (p->f01 >= 5) {
                p->f01 -= 4;
            }
            func_02099cec(p);
        }
        p->f05 = 0;
        *(u16*)&p->f14 |= (u16)(l->s18 & 0xf1);
        p->f0c = 0;
        p->f0a = 5;
        return 1;
    }

    if ((u8)a->f0d == 0xff && a->f02 == 0) {
        if (l->h3a != 0 || p->f0a == 5) {
            s16* t = data_0211b2e4;
            Node* pa = l->pa;
            u32 dir = (u8)(pa->f2a >> 1);
            s16 py = pa->y;
            s16 px = pa->x;
            s32 idx = dir * 2;
            s16 dy = t[idx + 1];
            s16 dx = t[idx];
            s32 x = px + dx;
            s32 y = py + dy;
            l->s20 = (s16)x;
            l->s22 = (s16)y;
            l->h38 = 5;
            p->f0a = 5;
        }
    }
    goto exit_done;

check_reset:
    if (p->f0a == 5) {
        p->f0a = 0x13;
        func_0209a060(&p->f34);
    }

exit_done:
    return 0;
}

// rom: 0x02095878 func_02095878
// Partner/anchor check of a link: returns 1 when both ends hang on the same anchor (sets the
// direction mask in p->f14), else may retarget the link or pick states 0xd/0xe/0xf.
struct Vec3Fx { s32 x, y, z; };
struct U16x4 { u16 v[4]; };
extern "C" s32 func_02095878(Rule* p, Link* l)
{
    u8 a5 = ((u8*)l->a)[5];
    if (a5 >= 2 && p->f0a != 3) {
        if (a5 == 2) {
            Node* n = *(Node**)((u8*)l->c + 0x18);
            if (n != 0 && n->f08 == 3 && n->f09 == 0xe) {
                Node* m;
                l->h38 = 1;
                if ((((u8*)l->b)[5] & 2) && (m = *(Node**)((u8*)l->d + 0x18)) != 0
                    && *(u32*)((u8*)n + 0x54) == *(u32*)((u8*)m + 0x54)) {
                    U16x4 tab = *(const U16x4*)data_020ddb38;
                    u32 dir = l->pa->f2a >> 1;
                    if ((l->s18 & tab.v[(u8)(dir ^ 2)]) == 0)
                        *(u16*)&p->f14 |= 1;
                    else
                        *(u16*)&p->f14 |= (u16)(tab.v[(u8)dir] | 1);
                    p->f0c = 0;
                    return 1;
                }
                if (l->ddx <= 0x30 && l->ddy <= 0x30) {
                    Node* pa = l->pa;
                    u8 dir = pa->f2a >> 1;
                    if (dir & 1) {
                        Node* o = *(Node**)((u8*)n + 0x54);
                        if (o != 0)
                            l->s20 = pa->x + (o->x - pa->x) * 2;
                        else
                            l->s20 = pa->x + data_0211b2dc[dir];
                        l->s22 = l->pa->y;
                        l->s34 = 6;
                    } else {
                        l->h38 = 0;
                    }
                }
            }
        } else {
            Node* pa = l->pa;
            Node* x = *(Node**)((u8*)pa + 0x6c);
            Node* y;
            if (x != 0 && (y = *(Node**)((u8*)x + 0x58)) != 0 && y->f08 == 3 && y->f09 == 0x17
                && l->ddx <= 0x50 && l->ddy <= 0x50) {
                u8 dir = pa->f2a >> 1;
                l->s20 = pa->x + data_0211b2f4[dir * 2];
                l->s22 = pa->y + data_0211b2f4[dir * 2 + 1];
                l->h38 = 2;
                p->f24 = p->f26 = *(u16*)&p->f28 = *(u16*)&p->f2a = 0;
                p->f0a = 0;
            }
        }
    } else {
        u8 st = p->f0a;
        if (st <= 2 || (st > 0xc && st <= 0xf && l->h3a != 0)) {
            u32 found = 0;
            if (data_0212c7c8[1] == 2 && data_0212c7c8[5] != 0) {
                Node* n;
                for (n = (Node*)data_0212c6b0[9]; n != (Node*)data_0212c6d0; n = n->f04) {
                    if (n->f09 == 0x30 && n->f0a == 0 && func_02043148(n) != 0
                        && func_02029a44(n->x - l->pa->x) <= *(s16*)(data_0211b298 + 0x26)
                        && func_02029a44(n->y - l->pa->y) <= *(s16*)(data_0211b298 + 0x24)) {
                        u32 row = func_02043184(n);
                        found = 1;
                        p->f0a = (p->f00 == row) ? 0xe : 0xd;
                        break;
                    }
                }
            } else {
                Node* n;
                for (n = (Node*)data_0212c6b0[9]; n != (Node*)data_0212c6d0; n = n->f04) {
                    if (n->f09 == 8 && n->f14 == 3) {
                        Vec3Fx va = {0, 0, 0};
                        va.x = l->pa->x << 12;
                        va.y = l->pa->y << 12;
                        Vec3Fx vb = {0, 0, 0};
                        vb.x = n->x << 12;
                        vb.y = n->y << 12;
                        if (func_02012bc0(&va, &vb) <= 0x20000) {
                            p->f0a = 0xf;
                            p->f24 = 0;
                            found = 1;
                            break;
                        }
                    }
                }
            }
            if (!found && p->f0a > 2) {
                p->f0a = 1;
                func_0209a480(p->f34, 0x12);
            }
        }
    }
    return 0;
}

// rom: 0x02095ca4 func_02095ca4
// Push/slide check in front of the link's cell: tile 0x3d/0x27/0x52 pick states 6/7/10-11,
// tile 0x10d (pushable block) picks the push direction states 8/9.
struct Bytes3 { u8 v[3]; };   // the two 3-byte kind lists below are copied to the stack
extern "C" s32 func_02095ca4(Rule* p, Link* l)
{
    s32 tile;
    u8 i;
    u8 st = p->f0a;
    if (st > 2) {
        if (st < 6)
            goto end;
        if (st > 0xb)
            goto end;
    }
    if (l->h3a == 0)
        goto end;
    {
        u32 d = l->pa->f2a & 6;
        tile = SDK_02083ccc(l->pa, data_020ddac4[d], data_020ddac4[d + 1] + 3);
    }
    if ((l->a->f36 & 0x80) || (l->b->f36 & 0x80))
        tile = 0;
    switch (tile) {
    case 0x3d:
        p->f0a = 6;
        goto end;
    case 0x27:
        p->f0a = 7;
        goto end;
    case 0x52: {
        u32 side = l->dx > 0;
        if (L_02083d18(l->pa, data_020ddaa0[side], 3) != 0) {
            side ^= 1;
            if (L_02083d18(l->pa, data_020ddaa0[side], 3) != 0)
                goto end;
            side = (u8)side;
        }
        p->f0a = side + 0xa;
        goto end;
    }
    }
    i = 0;
    if ((l->a->f36 & 0x5fd5) == 0) {
        do {
            u32 d = l->pa->f2a & 6;
            tile = L_02083c74(l->pa, i * data_020ddae4[d] + data_020ddac4[d],
                              i * data_020ddae4[d + 1] + data_020ddac4[d + 1] + 3);
            if (tile == 0x10d)
                break;
            i++;
        } while (i < 2);
    } else {
        tile = 0;
    }
    if (tile == 0x10d) {
        if (l->a->f14 != 0) {
            if (p->f30 != 0) {
                p->f0a = 1;
                if (((Node*)p->f30)->f09 == 0x16) {
                    Bytes3 t1 = *(const Bytes3*)data_020dda9c;
                    Bytes3 t0 = *(const Bytes3*)data_020dda98;
                    const u8* s;
                    s32 n;
                    s = (l->pa->f2a & 2) ? (const u8*)&t1 : (const u8*)&t0;
                    for (n = 0; n < 3; n++) {
                        if (*s == ((Node*)p->f30)->f0a)
                            break;
                        s++;
                    }
                    if (n >= 3) {
                        if (l->pa->f2a & 2) {
                            if (((Node*)p->f30)->y > l->pa->y)
                                p->f0a = 8;
                            else
                                p->f0a = 9;
                        } else {
                            if (((Node*)p->f30)->x > l->pa->x)
                                p->f0a = 8;
                            else
                                p->f0a = 9;
                        }
                        if (l->pa->f2a & 4)
                            p->f0a = ((p->f0a - 8) ^ 1) + 8;
                        p->f24 = *(u16*)(data_0211b298 + 0xa);
                    }
                } else {
                    p->f0a = 8;
                    p->f24 = 1;
                }
                if (p->f0a != 1) {
                    p->f26 = l->pa->f2a;
                    goto end;
                }
                func_0209a480(p->f34, 0x12);
            } else {
                p->f0a = 1;
                func_0209a480(p->f34, 0x12);
            }
        } else {
            s32 j;
            for (j = 0; j < 2; j++) {
                u32 f = l->pa->f2a;
                u32 d = f & 6;
                u8 k = ((j + ((s32)f >> 2)) & 1) * 2 + (f & 2) * 2;
                if (L_02083c74(l->pa, data_020ddad4[k] + (i * data_020ddae4[d] + data_020ddac4[d]),
                               data_020ddad4[k + 1] + (i * data_020ddae4[d + 1] + data_020ddac4[d + 1]) + 3)
                    == 0x10d) {
                    p->f0a = (j ^ 1) + 8;
                    p->f24 = 1;
                    p->f26 = l->pa->f2a;
                    goto end;
                }
            }
        }
    } else {
        st = p->f0a;
        if (st >= 8 && st <= 9) {
            p->f24--;
            if (p->f26 != l->pa->f2a)
                p->f24 = 0;
            if (p->f24 != 0)
                goto end;
        } else {
            if (st < 6)
                goto end;
            if (st > 0xb)
                goto end;
            if (st == 6 && (((u8*)l->b)[6] & 0x7f) != 0)
                goto end;
        }
        p->f0a = 1;
        func_0209a480(p->f34, 0x12);
    }
end:
    return 0;
}

// rom: 0x02096110 Link_Commit
extern "C" s32 Link_Commit(Rule* p, Link* l)
{
    u16 d;
    switch (p->f0a) {
    case 0: {
        u8 h = l->h3a;
        if (h != 0 && l->pb->f14 != 6) {
            Node* pa = l->pa;
            if (pa->f14 == 6 && pa->f15 == 0) {
                d = *(u16*)(data_0211b298 + 0x32);
                p->f0a = 0x11;
                p->f24 = d;
                p->f26 = l->pa->f2a;
                break;
            }
            if (l->a->f0c == 6) {
                d = *(u16*)(data_0211b298 + 0x32);
                p->f0a = 0x12;
                p->f24 = d;
                p->f26 = l->pa->f2a;
                break;
            }
        }
        Ent* a = l->a;
        if (a->f24 - 0x176 == a->bits2 && h != 0) {
            p->f00 = 0;
            p->f07 = (u8)(p->f07 | 1);
            p->f1a = (s16)((l->s18 & ~l->s1a) & 0x803);
            Link_Swap(l);
            func_02099cec(p);
            Node* pb = l->pb;
            l->s20 = pb->x;
            l->s22 = pb->y;
            l->s1e = 0;
        }
        break;
    }
    case 0x11:
    case 0x12:
        if (l->h3a == 0) {
            p->f0a = 1;
            func_0209a060(p->f34);
        }
        break;
    }
    return 0;
}

// rom: 0x0209625c Cls_0211b0cc_Build
// (was func_0209625c in src/regions/r08_0209_d.cpp)
extern "C" s32 Cls_0211b0cc_Build(Rule* p, Link* l)
{
    u32 idx;
    s32 i;
    switch (p->f0a) {
    case 19:
        if (l->a->f02 == 0) {
            p->f0a = 0;
        }
        break;
    case 0:
    case 1:
    case 2: {
        Ent* a;
        u32 fl;
        Node* c;
        Node* pa = l->pa;
        u32 kind = pa->f14;
        if (kind == 0x10 ||
            (((fl = (a = l->a)->f05) & 1) &&
             (l->s18 & data_020ddab4[((pa->f2a >> 1) + 2) & 3])) ||
            ((fl & 2) && ((u8*)pa)[0x29] != 0 && (c = *(Node**)((u8*)l->c + 0x18)) != 0 &&
             ((c->f08 == 3 && c->f09 == 0x2c) || (c->f08 == 6 && c->f09 == 0x40)))) {
            u8 d = ((l->pa->f2a >> 1) + 2) & 3;
            l->s20 = l->pa->x + data_020ddaf4[d * 2];
            l->s22 = l->pa->y + data_020ddaf4[d * 2 + 1];
            l->h38 = 5;
            func_0209a060(p->f34);
            p->f0a = 2;
            break;
        }
        if (a->f02 != 0 && l->b->f02 != 0) {
            Node* n = l->pb;
            l->s20 = n->x;
            l->s22 = n->y;
            l->h38 = 6;
            break;
        }
        if (l->h3a == 0 || l->pb->f14 == 6) {
            break;
        }
        if (kind == 6 && pa->f15 == 0) {
            u16 d = *(const u16*)(data_0211b298_ro + 4);
            p->f0a = 0x11;
            p->f24 = d;
            p->f26 = l->pa->f2a;
            break;
        }
        if (a->f0c == 6) {
            p->f0a = 0x12;
            p->f24 = *(const u16*)(data_0211b298_ro + 4);
            p->f26 = l->pa->f2a;
            if (l->pa->f2a & 2) {
                p->f28 = l->pa->x;
            } else {
                p->f28 = l->pa->y;
            }
        }
        break;
    }
    case 17:
    case 18:
        if (l->h3a == 0) {
            p->f0a = 1;
            func_0209a060(p->f34);
        }
        break;
    case 4: {
        u32 f1e = l->a->f1e;
        if (f1e != 0 && f1e <= 0x1e) {
            Node* n = l->pa;
            l->s20 = n->x + data_020ddb04[n->f2a];
            l->s22 = n->y + data_020ddb04[n->f2a + 1];
            l->h38 = 4;
            break;
        }
        if ((f1e & 0x40) && l->h3a != 0) {
            Node* n = l->pb;
            l->s20 = n->x;
            l->s22 = n->y;
            l->h38 = 4;
            break;
        }
        p->f0a = 1;
        func_0209a480(p->f34, 0x12);
        break;
    }
    case 12:
        if (p->f24 != 0) {
            if (l->a->f08 == 0x238 && (s16)p->f24 > 0) {
                p->f24 = 0xffce;
            }
            if (l->b->f0b == 0) {
                l->pb->f2a = (p->f26 + 4) & 7;
            }
            if ((s16)p->f24 < 0) {
                if (((u8*)l->b)[4] == 0) {
                    *(u16*)&p->f14 |= 2;
                }
                p->f0c = 0;
                p->f24++;
            } else {
                p->f24--;
            }
            return 1;
        }
        func_0209a480(p->f34, 0x12);
        p->f0a = 1;
        break;
    case 3: {
        s16 tx = p->f24;
        s16 ty = p->f26;
        s16 ddx = tx - l->pb->x;
        s16 ddy = ty - l->pb->y;
        s16 ax = func_02029a44(ddx);
        s16 ay = func_02029a44(ddy);
        if ((l->s34 <= ax || ay >= l->s36) && *(u16*)&p->f2a != 0) {
            l->s20 = tx;
            l->s22 = ty;
            (*(u16*)&p->f2a)--;
            break;
        }
        if (*(u16*)&p->f28 != 0) {
            if ((p->f0a = *(u16*)&p->f28 - 1) == 2) {
                Vec2s v;
                v = func_0209a330(p->f34);
                l->s20 = v.x;
                l->s22 = v.y;
            }
            break;
        }
        p->f0a = 1;
        func_0209a480(p->f34, 0x12);
        break;
    }
    case 6:
    case 7: {
        Node* pa = l->pa;
        s16 x = pa->x;
        s16 y = pa->y + 3;
        if (p->f0a == 6 && (((u8*)l->b)[6] & 0x7f)) {
            Node* n = l->pb;
            l->s20 = n->x;
            l->s22 = n->y;
            break;
        }
        if (p->f0a < 8) {
            s32 i = pa->f2a & 6;
            switch (L_02083c74(pa, data_020ddb14[i], data_020ddb14[i + 1] + 3)) {
            case 0xeb:
            case 0x140:
                if (l->pa->f2a == 4) {
                    x = ((s16)(x - 16) & 0xfff0) + 8;
                } else if (l->pa->f2a == 6) {
                    y = ((s16)(y + 16) & 0xfff0) + 8;
                }
            case 0xec:
            case 0x141:
                if (l->pa->f2a == 0) {
                    x = ((s16)(x + 16) & 0xfff0) + 8;
                } else if (l->pa->f2a == 2) {
                    y = ((s16)(y - 16) & 0xfff0) + 8;
                }
                break;
            case 0xed:
            case 0x142:
                if (l->pa->f2a == 0) {
                    x = ((s16)(x - 16) & 0xfff0) + 8;
                } else if (l->pa->f2a == 6) {
                    y = ((s16)(y - 16) & 0xfff0) + 8;
                }
                break;
            case 0xea:
            default:
                if (l->pa->f2a == 4) {
                    x = ((s16)(x + 16) & 0xfff0) + 8;
                } else if (l->pa->f2a == 2) {
                    y = ((s16)(y + 16) & 0xfff0) + 8;
                }
                break;
            }
        }
        {
            s32 cell = SDK_02083d30(x, y, l->pa->f50);
            if (cell == 15 ||
                Actor_maskCells(p, cell, (l->pa->f2a & 2) ? 2 : 0, x, y, l->pa->f50) ||
                Actor_queryTile21(p, cell, l->pb, x, y) ||
                func_02094b94(p, x, y, l->pb->f50)) {
                p->f0a = 1;
                func_0209a480(p->f34, 0x12);
                break;
            }
        }
        l->s20 = x;
        l->s22 = y - 3;
        break;
    }
    case 8:
    case 9: {
        s16 dy;
        s16 dx;
        u32 d = (u8)(((l->pa->f2a >> 1) + 1) + (p->f0a - 8) * 2) & 3;
        s32 cell;
        dy = data_020ddaf4[d * 2 + 1];
        dx = data_020ddaf4[d * 2];
        cell = L_02083d18(l->pa, dx, dy + 3);
        if (cell != 15 && !Actor_maskTest(p, cell, (d & 1) ? 2 : 0, l->pa, dx, dy + 3) &&
            (!Actor_queryTile21(p, cell, l->pb, l->pa->x + dx, l->pa->y + dy + 3) || l->a->f14 != 0) &&
            !func_02094b94(p, l->pa->x + dx, l->pa->y + dy + 3, l->pb->f50)) {
            goto found;
        }
        d = (d + 2) & 3;
        dy = data_020ddaf4[d * 2 + 1];
        dx = data_020ddaf4[d * 2];
        cell = L_02083d18(l->pa, dx, dy + 3);
        if (cell == 15 || Actor_maskTest(p, cell, (d & 1) ? 2 : 0, l->pa, dx, dy + 3) ||
            (Actor_queryTile21(p, cell, l->pb, l->pa->x + dx, l->pa->y + dy + 3) && l->a->f14 == 0) ||
            func_02094b94(p, l->pa->x + dx, l->pa->y + dy + 3, l->pb->f50)) {
            p->f0a = 1;
            func_0209a480(p->f34, 0x12);
            break;
        }
    found: {
        Node* n = l->pa;
        l->s20 = n->x + dx;
        l->s22 = n->y + dy;
        break;
    }
    }
    case 13:
    case 14:
        idx = p->f0a - 13;
        goto odd;
    case 10:
    case 11:
        idx = p->f0a - 10;
    odd: {
        Node* n;
        i = (u8)(idx * 2 + 1) * 2;
        n = l->pa;
        l->s20 = n->x + data_020ddaf4[i];
        l->s22 = n->y + data_020ddaf4[i + 1];
        break;
    }
    case 15: {
        Node* n;
        if ((l->pa->f2a >> 1) & 1) {
            idx = (u8)((l->dy < 0 ? 1 : 0) * 2);
        } else {
            idx = (u8)((l->dx > 0 ? 1 : 0) * 2 + 1);
        }
        if (L_02083d18(l->pa, data_020ddaf4[idx * 2], data_020ddaf4[idx * 2 + 1] + 3) != 0) {
            idx = (u8)(idx ^ 2);
            if (L_02083d18(l->pa, data_020ddaf4[idx * 2], data_020ddaf4[idx * 2 + 1] + 3) != 0) {
                p->f24 = 1;
                break;
            }
        }
        i = idx << 1;
        n = l->pa;
        l->s20 = n->x + data_020ddaf4[i];
        l->s22 = n->y + data_020ddaf4[i + 1];
        break;
    }
    }
    return 0;
}

#pragma opt_propagation off
// rom: 0x02096cd4 Link_Tick
extern "C" s32 Link_Tick(Rule* p, Link* l)
{
    if ((l->h3a == 0 || ((l->pa->f50 & l->pb->f50) & 0xc000) == 0 || ((l->a->f26 != 0) ^ (l->b->f26 != 0)))
        && l->h38 == 0 && p->f0a != 12) {
        s32 scale;
        p->f05++;
        scale = 1;
        if (l->b->f26) scale = 2;
        if (p->f05 > ((u8*)data_0211b298)[3] * scale) {
            if (func_02094d08(p, l->a, l->b)) {
                p->f05 = 0;
                return 1;
            }
            p->f05 = ((u8*)data_0211b298)[3] * scale;
        }
        if (p->f0a == 1) func_0209a480((u8*)p + 0x34, 0x12);
    } else if (l->h38 == 3) {
        u32 n;
        u32 m;
        u32 lim;
        n = p->f05 + 1;
        m = n & 0xff;
        lim = ((u8*)data_0211b298)[3];
        p->f05 = n;
        if (m > lim) {
            if (func_02095148(p, l->a, l->b, l->s20, l->s22)) {
                p->f05 = 0;
                return 1;
            }
            p->f05 = ((u8*)data_0211b298)[3];
        }
    } else {
        p->f05 = 0;
    }
    return 0;
}
#pragma opt_propagation reset

// rom: 0x02096e40 func_02096e40
extern "C" unsigned int func_02096e40(void)
{ return 0; }

// rom: 0x02096e48 Cls_0211b0cc_Solve
// (was func_02096e48 in src/regions/r08_0209_d.cpp)
#pragma push
#pragma opt_dead_code off
#pragma opt_propagation off
extern "C" void Cls_0211b0cc_Solve(Rule* p, Link* l)
{
    struct Dirs4 { u16 v[4]; };
    struct Masks32 { u16 v[32]; };
    struct Bytes4 { u8 v[4]; };
    u16 old6;
    s32 x0;
    s32 y0;
    s16 x6;
    s16 y6;
    s32 t;
    long i;
    Vec2s offsets[4] = {};
    s16 distance = ((s16*)data_0211b298)[16];
    offsets[0].x = distance;
    offsets[1].x = -distance;
    offsets[2].y = -distance;
    offsets[3].y = distance;
    u8 disabled = data_0217d384[0] & 0x7f;
    u32 next_state = 16;
    if (disabled) return;
    u32 mode = l->h38;
    if (mode == 1) {
        Dirs4 dirs = *(const Dirs4*)data_020ddb30;
        u32 dir = (u8)(l->pa->f2a >> 1);
        if (l->b->f0b == 0) l->pb->f2a = dirs.v[dir];
        u32 flags = 0;
        u32 d = l->pa->f2a;
        if (d == 2) flags = 0x20;
        else if (d == 6) flags = 0x10;
        if (l->s30 < 1 && l->s32 < 2) {
            if (l->pb->f2a != dirs.v[dir]) return;
            p->f14 |= (u16)(flags | 1);
            return;
        }
        Node* pb = l->pb;
        s16 x = pb->x;
        s16 y = pb->y;
        u32 maskX = 0;
        u32 maskY = 0;
        u16 old = pb->f2c;
        if (l->s30 != 0) {
            if (l->s2c > 0) { pb->x = x + 1; maskX = 0xe000; }
            else { pb->x = x - 1; maskX = 0xe00; }
        }
        if (l->s32 != 0) {
            if (l->s2e > 0) { l->pb->y = l->pb->y + 1; maskY = 0xe0; }
            else { l->pb->y = l->pb->y - 1; maskY = 0xe; }
        } else {
            l->pb->f34 = 0;
        }
        lbl_0208a06c(l->pb);
        if (l->pb->f2c & maskX) l->pb->x = x;
        if (l->pb->f2c & maskY) l->pb->y = y;
        l->pb->f2c = old;
        return;
    } else if (mode == 2) {
        if (!(l->s18 & 0xf0) && l->b->f0b == 0) l->pb->f2a = (l->pa->f2a + 4) & 7;
        p->f0a = 12;
        p->f24 = ((u8*)data_0211b298)[1];
        p->f26 = l->pa->f2a;
        return;
    } else if (mode == 4) {
        if (l->a->f1e <= 0x1e) {
            if (l->b->f0b == 0) l->pb->f2a = l->pa->f2a;
        } else {
            p->f14 |= (u16)(l->s18 & 0xf0);
        }
        p->f0a = 4;
        return;
    } else if (mode == 6) {
        p->f14 |= (u16)(l->s18 & 0xf0);
        return;
    } else if (mode != 0 && mode != 7) {
        return;
    }
    u32 ok = 1;
    switch (p->f0a) {
    case 0:
        p->f0a = ok;
    case 1: {
        Ent* b = l->b;
        if (b->f12 != 0x6c) {
            p->f14 |= (u16)(l->s1e & 0xf0);
        } else if ((l->s18 & 0xf0) || (l->s1e & 0xf0) || l->h3b) {
            b->f31 |= 1;
            ok = 0;
        }
        if (l->pb->f42 < l->pa->f42 && !(l->a->f1e & 0x40)) {
            p->f0a = next_state;
            p->f24 = ((u16*)data_0211b298)[21];
            p->f26 = l->pa->f42;
            p->f28 = l->pa->f3e;
        }
        break;
    }
    case 2: {
        p->f14 |= (u16)(l->s1e & 0xf0);
        if (p->f14 & 0xf0) l->b->f3eHigh = 1;
        if (l->pb->f42 < l->pa->f42 && l->ddx <= 0x12 && l->ddy <= 0x12 && !(l->a->f1e & 0x40)) {
            p->f0a = next_state;
            p->f24 = ((u16*)data_0211b298)[26];
            p->f26 = l->pa->f42;
            p->f28 = l->pa->f3e;
        }
        Node* n = l->pb->f4c;
        if (n && n->f08 == 6 && (n->f09 == 0x11 || n->f09 == 0x35)) {
            if (l->s30 > 0x20 || l->s32 > 0x20 || !l->h3a) {
                if (func_02094d08(p, l->a, l->b)) return;
            }
        }
        break;
    }
    case 8: case 9: case 10: case 11: case 13: case 14:
        if (l->s18 & 1) break;
        if (l->a->f08 != 0x230) p->f14 |= (u16)(l->s18 & 0xf0);
        if (l->pb->f2a != l->pa->f2a) break;
        p->f14 |= (u16)(((l->s18 & l->s1c) | l->s1a) & 2);
        break;
    case 15:
        if (p->f24 != 0) {
            Ent* b = l->b;
            if (b->f12 != 0x6c) {
                p->f14 |= (u16)(l->s1e & 0xf0);
            } else if ((l->s18 & 0xf0) || (l->s1e & 0xf0)) {
                b->f31 |= 1;
                ok = 0;
            }
        }
        if (l->s18 & 0x801) break;
        p->f14 |= (u16)(((l->s18 & l->s1c) | l->s1a) & 2);
        break;
    case 6: case 7: {
        if (l->a->f22 == l->b->f22) break;
        if (l->pb->f2a != l->pa->f2a) break;
        p->f14 |= (u16)(l->s18 & 0xf0);
        p->f14 |= (u16)(l->s18 & 1);
        l->b->team = 1;
        s16 step = ((s16*)data_0211b298)[17];
        u32 mask = 0;
        Node* pa = l->pa;
        x6 = pa->x;
        y6 = pa->y;
        s16 tx = (x6 & 0xfff0) + 8;
        s16 ty = (y6 & 0xfff0) + 5;
        s16 dx = tx - x6;
        s16 dy = ty - y6;
        old6 = pa->f2c;
        if (pa->f2a & 2) {
            if (func_02029a44(dy) < step) step = func_02029a44(dy);
            if (dy > 0) { mask |= 0xe0; l->pa->y += step; }
            else if (dy < 0) { mask |= 0xe; l->pa->y -= step; }
        } else {
            if (func_02029a44(dx) < step) step = func_02029a44(dx);
            if (dx > 0) { mask |= 0xe000; l->pa->x += step; }
            else if (dx < 0) { mask |= 0xe00; l->pa->x -= step; }
        }
        lbl_0208a06c(l->pa);
        pa = l->pa;
        if (pa->f2a & 2) {
            if (pa->f2c & mask) pa->y = y6;
        } else {
            if (pa->f2c & mask) pa->x = x6;
        }
        l->pa->f2c = old6;
        break;
    }
    case 16:
        if (p->f24 != 0) { p->f24 = p->f24 - 1; break; }
        func_0209a060(&p->f34);
        p->f0a = 2;
        l->pb->f42 = p->f26;
        l->pb->f3e = *(u16*)&p->f28;
        break;
    case 17: {
        Masks32 masks = *(const Masks32*)data_020ddb40;
        if (l->pb->f2c & masks.v[(u8)l->b->f0d]) {
            func_0209a060(&p->f34);
            p->f0a = 2;
            l->pb->f14 = 6;
            l->pb->f15 = 0;
            l->b->f38 = 0;
            *(u8*)&l->b->f0d = 0xff;
            p->f14 = 0;
            return;
        }
        if (p->f24 != 0) {
            p->f24 = p->f24 - 1;
            if (l->b->f0b == 0) l->pb->f2a = p->f26;
            p->f14 = data_020ddaa4[(l->pb->f2a >> 1) & 3];
            l->b->f3eHigh = 1;
            return;
        }
        func_0209a060(&p->f34);
        p->f0a = 1;
        break;
    }
    case 18:
        if (p->f24 != 0) {
            if (l->b->f0b == 0) l->pb->f2a = p->f26;
            s16 d;
            if (l->pa->f2a & 2) d = func_02029a44(p->f28 - l->pb->x);
            else d = func_02029a44(p->f28 - l->pb->y);
            if (d <= ((s16*)data_0211b298)[15]) {
                func_0209a060(&p->f34);
                p->f0a = 2;
                l->b->f0c = 6;
                l->b->f38 = 1;
                p->f14 = 0;
                return;
            }
            p->f14 = data_020ddaac[(l->pb->f2a >> 1) & 3];
            l->b->f3eHigh = 1;
            p->f24 = p->f24 - 1;
            return;
        }
        func_0209a060(&p->f34);
        p->f0a = ok;
        break;
    }

    if (p->f00 != 0 && (l->pb->f50 & 0xc000) == (l->pa->f50 & 0xc000)) {
        Ent* b = l->b;
        Ent* a = l->a;
        if (!((a->f36 | b->f36) & 0x341)) {
            if (!(l->s18 & 0xf0) && (s16)a->f8c == 0 && (s16)a->f8e == 0) {
                if (p->f14 & 0xf0) goto clear;
                if (l->s30 != 0 || l->s32 != 0) {
                    if (l->s30 > 1 || l->s32 > 1 || b->f11 < 10) goto clear;
                }
                u32 t = data_0212c538;
                if ((data_02134cb0[(t - 1) & 15] | data_02134cb0[(t - 2) & 15]) & 0xf0) goto clear;
            }
            p->f00 = 0;
            p->f07 |= 1;
            p->f1a = (u16)((l->s18 & ~l->s1a) & 0x803);
            if (l->b->f0b == 0 && ok) l->pb->f2a = l->pa->f2a;
            if (!(l->s18 & 0xf0)
                && (l->b->f12 != 0x6c
                    || (func_02029a44((s16)l->a->f8c) < ((s16*)data_0211b298)[14]
                        && func_02029a44((s16)l->a->f8e) < ((s16*)data_0211b298)[14]))) {
                l->a->f8c = 0;
                *(s16*)&l->b->f8c = *(s16*)&l->a->f8c;
                l->a->f8e = 0;
                *(s16*)&l->b->f8e = *(s16*)&l->a->f8e;
                l->pb->x = l->pa->x;
                l->pb->y = l->pa->y;
                u32 t = data_0212c538;
                data_02134cb0[(t - 1) & 15] &= 0xff0f;
                data_02134cb0[(t - 2) & 15] &= 0xff0f;
            } else {
                *(s16*)&l->b->f8c = *(s16*)&l->a->f8c;
                *(s16*)&l->b->f8e = *(s16*)&l->a->f8e;
            }
            Link_Swap(l);
            func_02099cec(p);
            p->f14 = 0;
            l->b->f05 = 0;
            l->b->f3d = 0;
            goto done;
        clear:
            b->f8c = 0;
            l->b->f8e = 0;
        }
    }
done:
    x0 = l->pb->x;
    y0 = l->pb->y;
    s32 tile = L_02083d18(l->pb, 0, 3);
    Ent* b = l->b;
    if ((b->f14 == 0 && !(b->f06 & 0x7f) && b->f02 == 0 && tile != 0x21 && tile != 0x25) || l->h38 == 7) {
        if (b->f0a == 0 && l->pb->f14 != 6) {
            Node* pb = l->pb;
            u32 af = l->a->f36;
            if (!((af | b->f36) & 0x341) && (pb->f50 & 0xc000) == (l->pa->f50 & 0xc000)) {
                u32 mx = 0;
                u32 my = 0;
                u16 old = pb->f2c;
                if (l->s30 != 0) {
                    if (l->s2c > 0) {
                        if (!(p->f14 & 0x20) || (af & 0x80) || l->h3c) { pb->x = pb->x + 1; mx = 0xe000; }
                    } else {
                        if (!(p->f14 & 0x10) || (af & 0x80) || l->h3c) { pb->x = pb->x - 1; mx = 0xe00; }
                    }
                }
                if (l->s32 != 0) {
                    if (l->s2e > 0) {
                        if (!(p->f14 & 0x40) || (l->a->f36 & 0x80) || l->h3c) { l->pb->y = l->pb->y + 1; my = 0xe0; }
                    } else {
                        if (!(p->f14 & 0x80) || (l->a->f36 & 0x80) || l->h3c) { l->pb->y = l->pb->y - 1; my = 0xe; }
                    }
                }
                lbl_0208a06c(l->pb);
                if (l->pb->f2c & mx) l->pb->x = x0;
                if (l->pb->f2c & my) l->pb->y = y0;
                tile = L_02083d18(l->pb, 0, 3);
                if (tile == 0x21 || tile == 0x25) {
                    l->pb->x = x0;
                    l->pb->y = y0;
                }
                l->pb->f2c = old;
            }
        }
    }
    {
        Ent* a = l->a;
        if ((u32)(a->f24 - 0x176) == a->bits2 && (l->h3a || (p->f12 & 2))
            && l->s20 == l->pb->x && l->s22 == l->pb->y && l->h38 == 0 && p->f0a <= 2) {
            Node* pb = l->pb;
            if (l->b->f0b) return;
            if (!ok) return;
            if (l->ddx == 0 && l->ddy == 0) { pb->f2a = l->pa->f2a; return; }
            if (l->ddy != 0) {
                if (l->dy > 0) pb->f2a = 4;
                else pb->f2a = 0;
                return;
            }
            if (l->dx > 0) { pb->f2a = 2; return; }
            pb->f2a = 6;
            return;
        }
    }
    if (!(p->f14 & 0xf0)) {
        if (l->b->f0b) return;
        if (ok) l->pb->f2a = l->pa->f2a;
        return;
    }
    Bytes4 d2;
    Vec2s offs[4] = {};
    distance = ((s16*)data_0211b298)[20];
    offs[0].x = distance;
    offs[1].x = -distance;
    offs[2].y = -distance;
    offs[3].y = distance;
    Bytes4 dirs = *(const Bytes4*)data_020ddb28;
    i = 0;
    do {
        if (p->f14 & (0x10 << i)) {
            s16 dx = offs[i].x;
            s16 dy = offs[i].y;
            t = L_02083d18(l->pb, dx, (s16)(dy + 3));
            s32 hit = L_02083c8c((s16)(l->pb->x + dx), (s16)(l->pb->y + dy + 3), l->pb->f50);
            if (((p->f12 != 3 || !l->h3a)
                 && Actor_queryTile21(p, t, l->pb, (s16)(l->pb->x + dx), (s16)(l->pb->y + dy + 3))
                 && (l->a->f14 == 0 || ((p->f0d & (1 << p->f00)) && !(l->b->f36 & 0x80))))
                || (u32)(hit - 0x176) == l->a->bits2) {
                p->f14 &= 0xff0f;
                l->pb->x = x0;
                l->pb->y = y0;
                Ent* a = l->a;
                if ((a->f02 && (a->f02 & 0xf0) <= 0x20) || l->pa->f14 == 15 || l->h38 == 1 || l->h3a) {
                    l->b->f8c = 0;
                    l->b->f8e = 0;
                    p->f05 = 0;
                    return;
                }
                func_02094d08(p, a, l->b);
                return;
            }
            if (t == 0x18 && l->a->f0b) {
                d2 = dirs;
                if (l->pa->f2a != d2.v[i]) p->f14 &= (u16)~(0x10 << i);
            }
        }
        i++;
    } while (i < 4);
}
#pragma pop
// rom: 0x02098134 Cls_0211b0cc_Resolve
// (was func_02098134 in src/regions/r08_0209_d.cpp)
extern "C" u32 Rand_Spread(u32 v);
#pragma push
#pragma opt_foldconstants off
extern "C" void Cls_0211b0cc_Resolve(Rule* p, Link* l)
{
    struct ByteTable { u8 values[4]; };
    unsigned long i;
    u32 tile;
    const volatile Link* bounds = l;
    s16 xmax = bounds->s34;
    s16 ymax = bounds->s36;
    u32 state = p->f0a;
    s16 ymin = -ymax;
    s16 xmin = -xmax;
    u32 side = 0;
    u32 limit = 3;
    s16 step = ((s16*)data_0211b298)[11];
    if (state >= 6 && state <= 11) step = 5;
    s16 offsets[8] = {};
    p->f0f = 0;
    s16 negative = -step;
    offsets[(0) * 2] = step;
    offsets[(1) * 2] = negative;
    offsets[(2) * 2 + 1] = negative;
    offsets[(3) * 2 + 1] = step;
    if (l->h38 == 0 && p->f0a == 1) {
        Vec2s pos = func_0209a358(&p->f34);
        l->s20 = pos.x;
        l->s22 = pos.y;
        func_02099f5c(l);
    }
    s16 x;
    s32 y;
    u16 dir;
    if (l->a->f1e & 0x40) {
        x = l->pb->x;
        y = l->pb->y;
        s32 changed = 0;
        if (l->pa->f2a & 2) {
            ymax = ((s16*)data_0211b298)[10];
            ymin = -ymax;
            if (l->s32 <= ((s16*)data_0211b298)[24]) {
                changed = 1;
                l->pb->y = l->s22;
            }
        } else {
            xmax = ((s16*)data_0211b298)[10];
            xmin = -xmax;
            if (l->s30 <= ((s16*)data_0211b298)[24]) {
                changed = 1;
                l->pb->x = l->s20;
            }
        }
        if (changed) {
            dir = l->pb->f2c;
            lbl_0208a06c(l->pb);
            if (l->pb->f2c & 0xee00) l->pb->x = x;
            if (l->pb->f2c & 0xee) l->pb->y = y;
            l->pb->f2c = dir;
        }
    }
    if (l->s2c >= xmax) {
        p->f14 |= 0x10;
        side = 0;
    } else if (l->s2c <= xmin) {
        p->f14 |= 0x20;
        side = 1;
    }
    if (l->s2e >= ymax) {
        p->f14 |= 0x80;
        side = 3;
    } else if (l->s2e <= ymin) {
        p->f14 |= 0x40;
        side = 2;
    }
    int oldMask = (u16)(p->f14 & 0xf0);
    if (p->f0a == 0 && l->h38 == 0) {
        if (!(l->b->f36 & 0x40)) {
            if (l->s30 > 8 || l->s32 > 8) {
                for (i = 0; i < 4; i++) {
                    if (p->f14 & (0x10 << i)) {
                        s32 y = offsets[(i) * 2 + 1] + 3;
                        s16 x = offsets[(i) * 2];
                        tile = L_02083d18(l->pb, x, (s16)y);
                        if (!(tile < 15 || (tile >= 30 && tile <= 31) || tile == 35 || tile == 34 || tile == 32)
                            || Actor_maskTest(p, tile, i, l->pb, x, (s16)y)) {
                            p->f14 &= 0xff0f;
                            p->f05 = 0;
                            func_02094d08(p, l->a, l->b);
                            l->b->f8c = 0;
                            l->b->f8e = 0;
                            return;
                        }
                    }
                }
            }
            if ((l->s30 > 0x180 || l->s32 > 0x180) && func_02094d08(p, l->a, l->b)) {
                p->f05 = 0;
                p->f14 &= 0xff0f;
                l->b->f8c = 0;
                l->b->f8e = 0;
                return;
            }
        } else {
            if (!(oldMask & 0xc0)) {
                if (l->pb->f2c & 0xe000) p->f14 &= 0xffef;
                if (l->pb->f2c & 0xe00) p->f14 &= 0xffdf;
            } else {
                p->f14 &= 0xffcf;
            }
            if (!(oldMask & 0x30)) {
                if (l->pb->f2c & 0xe) p->f14 &= 0xffbf;
                if (l->pb->f2c & 0xe0) p->f14 &= 0xff7f;
            } else {
                p->f14 &= 0xff3f;
            }
            if (!(p->f14 & 0xf0)) {
                if (l->s2c > 0) {
                    if (!(l->pb->f2c & 0xe000)) p->f14 = 0x10;
                } else {
                    if (!(l->pb->f2c & 0xe00)) p->f14 = 0x20;
                }
                if (l->s2e > 0) {
                    if (!(l->pb->f2c & 0xe)) p->f14 = 0x40;
                } else {
                    if (!(l->pb->f2c & 0xe0)) p->f14 = 0x80;
                }
            }
        }
    }
    if (p->f0a == 0 || l->s30 > 32 || l->s32 > 32) {
        for (i = 0; i < 4; i++) {
            if (p->f14 & (0x10 << i)) {
                s16 x = offsets[(i) * 2];
                s16 y = offsets[(i) * 2 + 1] + 3;
                if (Actor_overlapAt(p, l->pb, x, y)
                    && func_02094d08(p, l->a, l->b)) return;
            }
        }
    }
    u32 zero = 0;
    if (l->pb->f42 && l->pb->f4c && l->pb->f4c->f08 == 6
        && (l->pb->f4c->f09 == 0x11 || l->pb->f4c->f09 == 0x35)) {
        if ((l->s30 > 32 || l->s32 > 32 || !l->h3a) && func_02094d08(p, l->a, l->b)) return;
    }
    if (!(p->f14 & 0x803) && !l->h39 && !l->a->f05 && !l->b->f05) {
        for (i = 0; i < 4; i++) {
            if (!(p->f14 & (0x10 << i))) continue;
            s32 dy = offsets[(i) * 2 + 1];
            s16 dx = offsets[(i) * 2];
            tile = L_02083d18(l->pb, dx, (s16)(dy + 3));
            if (((tile - 1 < 19) || tile == 29 || (tile >= 30 && tile <= 31)
                 || (tile == 22 && !l->b->f1e)) && !l->b->f02 && tile >= 15) {
                if (i >= 2) {
                    s32 rem = l->pb->x % 16;
                    if (tile == 30) {
                        if (rem >= 8) continue;
                    } else if (tile == 31) {
                        if (rem < 8) continue;
                    }
                }
                if ((l->b->f36 & 0xc0) == 0xc0) continue;
                p->f14 &= (u16)~(0x10 << i);
                if (i < 2) l->s30 = zero;
                else l->s32 = zero;
            } else {
                if (!Actor_queryTile21(p, tile, l->pb, (s16)(l->pb->x + dx), (s16)(l->pb->y + dy + 3))
                    || l->b->f14) continue;
                s32 nextTile = L_02083c8c((s16)(l->pb->x + dx), (s16)(l->pb->y + dy + 3), l->pb->f50);
                s32 targetTile = SDK_02083d30(l->s20, (s16)(l->s22 + 3), l->pb->f50);
                L_02083d18(l->pa, zero, 3);
                if ((u32)(nextTile - 0x176) != l->a->bits2 && l->h3a
                    && Actor_queryTile21(p, targetTile, l->pa, l->pa->x, (s16)(l->pa->y + 3))
                    && l->a->f14) {
                    if (!(p->f0d & 1) || (l->b->f36 & 0x80)) continue;
                }
                p->f14 &= 0xff0f;
                if (i < 2) l->s30 = 0;
                else l->s32 = 0;
                p->f05 = 0;
                l->b->f8c = 0;
                l->b->f8e = 0;
                if (l->a->f02 && (l->a->f02 & 0xf0) <= 0x20) return;
                if (l->pa->f14 == 15 || l->h38 == 1) return;
                if (l->h3a && (l->b->f14 || Actor_queryMode(p, l->b))) return;
                func_02094d08(p, l->a, l->b);
                return;
            }
        }
    } else if (l->h38 == 2) {
        for (i = 0; i < 4; i++) {
            if (!(p->f14 & (0x10 << i))) continue;
            s32 dy = offsets[(i) * 2 + 1];
            s16 dx = offsets[(i) * 2];
            s32 yy = dy + 3;
            tile = L_02083d18(l->pb, dx, (s16)yy);
            if ((((tile - 1 < 19) || tile == 29 || (tile >= 30 && tile <= 31)
                  || (tile == 22 && !l->b->f1e)) && !l->b->f02 && tile >= 15)
                || Actor_queryTile21(p, tile, l->pb, (s16)(l->pb->x + dx), (s16)(l->pb->y + dy + 3))
                || Actor_maskTest(p, tile, i, l->pb, dx, (s16)yy)) {
                p->f14 &= (u16)~(0x10 << i);
                if (i < 2) l->s30 = zero;
                else l->s32 = zero;
            }
        }
        Node* n = l->pa;
        u32 active = 0;
        u32 one = 1;
        u32 dir = n->f2a;
        switch (dir) {
        case 0:
        case 4:
            if (l->ddx < 32) {
                s32 d = l->dy;
                if (dir == 0) { if (d > 0) active = one; }
                else { if (d < 0) active = one; }
            }
            break;
        case 2:
        case 6:
            if (l->ddy < 32) {
                s32 d = l->dx;
                if (dir == 2) { if (d < 0) active = one; }
                else { if (d > 0) active = one; }
            }
            break;
        }
        if (active) {
            p->f0a = 12;
            p->f24 = (u8)data_0211b298[2];
            p->f26 = l->pa->f2a;
            if (!((l->s1c | p->f14) & 0xf0) && !l->b->f0b) l->pb->f2a = (l->pa->f2a + 4) & 7;
        } else if (p->f0a == 12) {
            func_0209a480(&p->f34, 18);
            p->f0a = one;
        }
        if (l->s30 < 8 && l->s32 < 8) limit = 0;
    }
    u32 mask;
    s32 threshold = ((s32*)data_0211b298)[14];
    if (l->a->f36 & 0x1000) threshold = ((s32*)data_0211b298)[15];
    if (L_02084600(p->f14 & 0xf0) > 1) {
        if (!(l->b->f36 & 0x40) && !l->b->f26
            && threshold < (s16)func_02029a44(l->s30 - l->s32)) {
            if (l->s30 > l->s32) p->f14 &= 0xff3f;
            else p->f14 &= 0xffcf;
        }
    } else if (!L_02084600(p->f14)) {
        if ((!l->h3a && !l->h38) || (l->h38 == 2 && p->f0a != 12)) {
            mask = oldMask & 0xf0;
            if (Rand_Spread(mask) == 1) {
                if (oldMask & 0x30) {
                    dir = 3;
                    if (l->pa->y < l->pb->y) dir = 2;
                } else {
                    dir = 0;
                    if (l->pa->x < l->pb->x) dir = 1;
                }
                for (i = 0; i < 2; i++, dir ^= 1) {
                    s16 dy = offsets[(dir) * 2 + 1];
                    x = offsets[(dir) * 2];
                    tile = L_02083d18(l->pb, x, (s16)(dy + 3));
                    if (((tile - 1 < 19) || tile == 29 || (tile >= 30 && tile <= 31)
                         || (tile == 22 && !l->b->f1e)) && !l->b->f02) continue;
                    tile = L_02083d18(l->pb, (s16)((x + offsets[(side) * 2]) * 2),
                                      (s16)((dy + offsets[(side) * 2 + 1]) * 2 + 3));
                    if (((tile - 1 < 19) || tile == 29 || (tile >= 30 && tile <= 31)
                         || (tile == 22 && !l->b->f1e)) && !l->b->f02) continue;
                    p->f14 |= (u16)(0x10 << dir);
                    func_02099cec(p);
                    p->f0a = 3;
                    p->f24 = l->pb->x + (offsets[(dir) * 2] + offsets[(side) * 2]) * 2;
                    p->f26 = l->pb->y + (offsets[(dir << 1) + 1] + offsets[(side) * 2 + 1]) * 2;
                    p->f28 = 2;
                    p->f2a = 30;
                    l->s30 = 16;
                    break;
                }
            }
            if (!p->f14 && Rand_Spread(mask)) {
                if ((l->h38 != 2 || !l->h3a) && func_02094d08(p, l->a, l->b)) return;
            }
        } else if (!l->h38) {
            if (p->f0a == 1) {
                if (!l->b->f0b) l->pb->f2a = l->pa->f2a;
            } else if (!p->f0a) p->f14 = p->f14 | oldMask;
        }
    }
    u32 z = 0;
    if ((l->b->f1e & 0x40) || ((p->f14 & 0x800) && l->b->f1c == 8)) {
        ByteTable dirs = *(const ByteTable*)data_020ddb24;
        u8 dir = ((l->pb->f2a >> 1) + 2) & 3;
        u32 bit = dirs.values[dir];
        if (!(bit & l->s18)) p->f14 &= (u16)~bit;
    }
    for (i = 0; i < 4; i++) {
        if (p->f14 & (0x10 << i)) {
            s32 y = offsets[(i) * 2 + 1] + 3;
            s16 x = offsets[(i) * 2];
            tile = L_02083d18(l->pb, x, (s16)y);
            if (Actor_maskTest(p, tile, i, l->pb, x, (s16)y)) limit = z;
        }
    }
    if (l->h38 == 1 && (l->s1c & 1)) p->f14 &= 0xff0f;
    if ((l->b->f36 & 0x1000) && p->f0a != 5) {
        if (((Node*)l->b->f90)->f2a & 0xfb) {
            p->f14 &= 0xffcf;
            if (!(p->f14 & 0xc0)) p->f14 |= 0x80;
        } else {
            p->f14 &= 0xff3f;
            if (!(p->f14 & 0x30)) p->f14 |= 0x10;
        }
    }
    if (l->b->f26) {
        s16 distance = ((s16*)data_0211b298)[9];
        if (!(l->s1c & 0xf0)) distance += 8;
        if (!(l->s1c & 1) && (l->s30 >= distance || l->s32 >= distance)) p->f14 |= 1;
        u32 active = 0;
        int kind = l->b->f12;
        if (kind > 0x5c) goto high;
        if (kind >= 0x5c) goto down;
        if (kind > 0x58) goto done;
        if (kind < 0x54) goto done;
        if (kind == 0x54) goto right;
        if (kind == 0x58) goto left;
        goto done;
    high:
        if (kind == 0x60) goto up;
        goto done;
    right:
        if (p->f14 & 0x20) active = 1;
        goto done;
    left:
        if (p->f14 & 0x10) active = 1;
        goto done;
    down:
        if (p->f14 & 0x80) active = 1;
        goto done;
    up:
        if (p->f14 & 0x40) active = 1;
    done:
        if (!active || l->h3a) return;
        if (func_02094d08(p, l->a, l->b)) {
            p->f14 = z;
            p->f05 = z;
        }
        return;
    }
    ByteTable speeds = *(const ByteTable*)data_020ddb2c;
    s16 extra = (l->s18 & 0xf0) ? 0 : (((u32)l->b->f3e << 26) >> 30) * ((s16*)data_0211b298)[13];
    u32 speed = 0;
    s32 distance = l->s30;
    if (distance < l->s32) distance = l->s32;
    state = p->f0a;
    if (state == 0 && (l->s18 & 0xf0)) speed = 1;
    if (l->b->f12 == 0x6c && l->h3a && (state || !(l->s18 & 0xf0))) speed = 0;
    if (l->b->f36 & 0x40) limit = 0;
    if (state == 15) limit = 1;
    if (distance > ((s16*)data_0211b298)[6] + extra) {
        speed = 1;
        if (distance > ((s16*)data_0211b298)[7] + extra) speed = 2;
    }
    if (state == 1 && l->h38 == 0 && l->pa->f0c <= l->pb->f0c && distance < 32) {
        if (speed > 1) speed = 1;
    }
    if (speed > limit) speed = limit;
    l->b->f3eHigh = speeds.values[speed];
}
#pragma pop
// =======================================================================================
// rom: 0x02099428 Link_Check
// Validate one link rule and arm it.  Returns early (leaving the rule disarmed) when the
// two endpoints are not compatible.
void Link_Check(Rule* p, Ent* a, Ent* b) {
    b->f3eHigh = 0;
    a->f3eHigh = b->f3eHigh;
    p->f05 = 0;
    p->f06 = 0;
    p->f08 = 0;
    p->f09 = 0;
    p->f0c = 0;
    if (g_entTick[0x11] != 0) {
        return;
    }
    if (a->f28 == 0 || b->f28 == 0) {
        return;
    }
    if ((a->f36 & b->f36) & 0x1000) {
        if (a->f90 == b->f90) {
            Link_Cancel(p);
            return;
        }
    }
    if (a->f07 & 0x80) {
        return;
    }
    if (b->f36 & 0x7f15) {
        return;
    }
    if (b->f0b == 0) {
        if ((b->f1e & 0x20) == 0 && b->f08 == 0x2c4) {
            if (b->f28->f14 != 6) {
                b->f28->f2a = 4;
                b->f35 = 0xff;
            }
        }
    }
    p->f14 = 0x1000;
    b->f8e = 0;
    b->f8c = 0;
    b->rotation |= 1;
}

// =======================================================================================
// rom: 0x02099550 Rule_IfLink
// Arm a "want this link" request unless it is already the active one.
void Rule_IfLink(Rule* p, u32 idx) {
    if (p->f00 != idx || p->f01 != 0) {
        p->f03 = 1;
        p->f04 = (u8)idx;
    }
}

// rom: 0x02099570 Rule_SetLink
extern "C" void Rule_SetLink(Rule* p, u32 idx)
{
    if (p->f00 != idx) {
        p->f07 = (u8)(p->f07 | 1);
        p->f1a = (s16)((data_0212c514 & ~data_0212c510) & 0x803);
    }
    p->f00 = (u8)idx;
    if (p->f01 != 0) {
        p->f07 = (u8)(p->f07 | 2);
    }
    p->f01 = 0;
    Link_Reset(p);
}

// =======================================================================================
// rom: 0x020995e4 Rule_MarkRemove
void Rule_MarkRemove(Rule* p) {
    p->f03 = 1;
    p->f04 = 0xff;
}

// rom: 0x020995f8 func_020995f8
extern "C" void func_020995f8(Rule* p)
{
    a5_sound(0xc5);
    Rule_SetLink(p, (p->f00 + 1) & 1);
}

// rom: 0x02099620 func_02099620
extern "C" void func_02099620(Rule* p, u32 v)
{
    p->f03 = 2;
    p->f04 = (u8)v;
}

// =======================================================================================
// rom: 0x02099630 Rule_SetTarget
void Rule_SetTarget(Rule* p, u32 v) {
    if (v) {
        p->f02 = 1;
        if (p->f01 == 0) {
            p->f07 = (u8)(p->f07 | 4);
        }
    } else {
        p->f02 = 0;
        if (p->f01) {
            a5_sound(0xc5);
            p->f07 = (u8)(p->f07 | 2);
        }
    }
    p->f01 = (u8)v;
    func_02099cec(p);
}

// =======================================================================================
// rom: 0x02099694 Link_Cancel
void Link_Cancel(Rule* p) {
    p->f03 = 2;
    p->f04 = 0xff;
}

// rom: 0x020996a8 Rule_AutoTarget
extern "C" asm void Rule_AutoTarget(Rule* p, u32 unused, Mid* owner)
{
 stmfd sp!, {r3, lr}
 ldrb r3, [r0, #1]
 cmp r3, #0
 ldmnefd sp!, {r3, pc}
 ldrb r3, [r0]
 cmp r3, #0
 ldrne r1, [r2, #0x28]
 ldrb r3, [r0, #7]
 ldreq r1, [r1, #0x28]
 ldrb r1, [r1, #0x2a]
 mov r1, r1, asr #1
 add r1, r1, #1
 mov r2, r1, lsr #0x1f
 rsb r1, r2, r1, lsl #30
 add r1, r2, r1, ror #30
 add r2, r1, #1
 orr r1, r3, #4
 strb r1, [r0, #7]
 mov r1, #1
 strb r2, [r0, #1]
 strb r1, [r0, #2]
 bl func_02099cec
 ldmia sp!, {r3, pc}
}

// =======================================================================================
// rom: 0x02099704 Link_ApplyDelta
void Link_ApplyDelta(Rule* p, u32 who, u32 mask, s32 d, u8 flags) {
    if (mask == 0) {
        return;
    }
    for (u32 i = 0; i < 2; i++) {
        if (mask & (1u << i)) {
            Link_ShiftOne(p, who, i, d, flags);
        }
    }
    if (p->f30 == who || p->f30 == 0) {
        p->f12 = (u8)mask;
    }
}

// =======================================================================================
// rom: 0x02099774 Link_ShiftOne
void Link_ShiftOne(Rule* p, u32 who, u32 slot, s32 d, u8 flags) {
    if (d == 0) {
        return;
    }
    if (slot != p->f00) {
        return;
    }
    switch (flags >> 3 & 3) {
    case 0:
        p->f2e = (s16)(p->f2e - (s16)d);
        break;
    case 1:
        p->f2c = (s16)(p->f2c + (s16)d);
        break;
    case 2:
        p->f2e = (s16)(p->f2e + (s16)d);
        break;
    case 3:
        p->f2c = (s16)(p->f2c - (s16)d);
        break;
    }
    p->f30 = who;
}

// =======================================================================================
// rom: 0x020997fc Link_Run
void Link_Run(Rule* p, u32 a, Ent* b) {
    switch (p->f03) {
    case 1:
        if (p->f04 < 2) {
            Rule_SetLink(p, p->f04);
        } else {
            func_020995f8(p);
        }
        break;
    case 2:
        if (p->f04 < 5) {
            Rule_SetTarget(p, p->f04);
        } else {
            Rule_AutoTarget(p, a, (Mid*)b);
        }
        break;
    }
    p->f03 = 0;
    p->f04 = 0;
}

// rom: 0x02099864 Link_MayCoexist
// (was Link_MayCoexist in src/regions/w5_f6.cpp)
extern "C" s32 Link_MayCoexist(Rule* p, Ent* a, Ent* b)
{
    Ent* sw;
    Node* n1;
    Node* n2;
    u32 state;
    s32 free1;
    s32 free2;
    u32 k1;
    u32 k2;
    u32 mode;
    u32 t;
    state = p->f03;
    if (state == 0) {
        return 0;
    }
    mode = p->f00;
    if (mode != 0) {
        sw = a;
        n2 = a->f28;
        n1 = b->f28;
        a = b;
        b = sw;
    } else {
        n1 = a->f28;
        n2 = b->f28;
    }
    switch (state) {
    case 1: {
        if ((a->f36 & 0x1000) && (b->f36 & 0x1000) && a->f90 == b->f90 && p->f01 != 0) {
            return 0;
        }
        if (a->f02 != 0 || b->f02 != 0 || (k1 = n1->f14) == 15 || (k2 = n2->f14) == 15) {
            return 0;
        }
        if (k1 == 2 || k2 == 2 || p->f10 == 2 || p->f11 == 2) {
            return 0;
        }
        if (k1 == 3 || k2 == 3 || k1 == 0x11 || k2 == 0x11 || k1 == 0x12 || k2 == 0x12) {
            return 0;
        }
        if (((a->f12 == 4 || a->f12 == 0x94 || a->f12 == 0xa0) && a->f14 == 0 && k1 != 10) ||
            ((b->f12 == 4 || b->f12 == 0x94 || b->f12 == 0xa0) && b->f14 == 0 && k2 != 10)) {
            return 0;
        }
        free1 = 1;
        if (k1 != 10 && n1->f45 != 0) {
            free1 = 0;
        }
        free2 = 1;
        if (k2 != 10 && n2->f45 != 0) {
            free2 = 0;
        }
        if (free1 || free2) {
            t = p->f04;
            if (t == 0xff) {
                t = (mode + 1) & 1;
            }
            t ^= mode;
            if (t == mode && free1 && free2 && p->f01 == 0) {
                return 1;
            }
            if ((t == 0 && free1) || (t == 1 && free2)) {
                return 0;
            }
            if ((mode == 0 && k1 != 10 && n1->f45 == 0) ||
                (mode == 1 && k2 != 10 && n2->f45 == 0)) {
                return 0;
            }
            if (free1 && free2) {
                return 0;
            }
        }
        if ((a->f1e & 0xa0) || (b->f1e & 0xa0) || k1 == 6 || k2 == 6) {
            return 0;
        }
        break;
    }
    case 2: {
        if (p->f04 != 0xff && (a->f36 & 0x1000) && (b->f36 & 0x1000) && a->f90 == b->f90) {
            return 0;
        }
        if (a->f08 == 0x22c && b->f08 == 0x22c) {
            return 0;
        }
        if (a->f02 != 0 || b->f02 != 0 || n1->f14 == 15 || n2->f14 == 15) {
            return 0;
        }
        if (p->f04 == 0 && (n1->f14 != 10 || n2->f14 != 10)) {
            return 1;
        }
        if ((a->f36 & 0xf11) || (b->f36 & 0xf11)) {
            return 0;
        }
        if (p->f04 != 0xff && (a->f36 & 0x1000) && (b->f36 & 0x1000) && a->f90 == b->f90) {
            return 0;
        }
        if ((a->f07 & 0x80) && (b->f07 & 0x80)) {
            return 0;
        }
        if (a->f08 == 0x2c1 || b->f08 == 0x2c1) {
            return 0;
        }
        if (n1->f14 == 2 || n2->f14 == 2 || p->f10 == 2 || p->f11 == 2) {
            return 0;
        }
        if (n1->f14 == 3 || n2->f14 == 3 || n1->f14 == 0x11 || n2->f14 == 0x11 || n1->f14 == 0x12 || n2->f14 == 0x12) {
            return 0;
        }
        if (((a->f12 == 4 || a->f12 == 0x94 || a->f12 == 0xa0) && a->f14 == 0 && n1->f14 != 10) ||
            ((b->f12 == 4 || b->f12 == 0x94 || b->f12 == 0xa0) && b->f14 == 0 && n2->f14 != 10)) {
            return 0;
        }
        if (n1->f14 == 10 || n2->f14 == 10) {
            return 0;
        }
        if (b->f05 != 0) {
            return 0;
        }
        if ((a->f1e & 0xa0) || (b->f1e & 0xa0) || n1->f14 == 6 || n2->f14 == 6) {
            return 0;
        }
        break;
    }
    }
    return 1;
}

// rom: 0x02099cec func_02099cec
extern "C" void func_02099cec(Rule* p)
{
    p->f0a = 0;
    p->f28 = 0;
    p->f26 = 0;
    p->f24 = 0;
    p->f0c = 0;
    p->f0b = 0;
    p->f20 = 0xffff;
    p->f0f = 0;
    func_0209a060(p->f34);
}

// =======================================================================================
// rom: 0x02099d28 Link_Reset
void Link_Reset(Rule* p) {
    p->f02 = 0;
    p->f0b = 0;
    p->f0a = 0;
    p->f28 = 0;
    p->f26 = 0;
    p->f24 = 0;
    p->f20 = 0xffff;
    p->f0f = 0;
    func_0209a060(p->f34);
    En_table[0x30] = 0;
    En_table[0xc4] = 0;
    p->f2e = 0;
    p->f2c = 0;
    p->f30 = 0;
    p->f12 = 0;
}

// =======================================================================================
// rom: 0x02099d88 Link_SetWant
void Link_SetWant(Rule* p, u32 mask, u32 val) {
    if (p->f08 == 0 || mask == (1u << p->f00)) {
        p->f08 = (u8)mask;
        p->f09 = (u8)val;
    }
}

// =======================================================================================
// rom: 0x02099da8 Link_ClearFields
void Link_ClearFields(Link* p) {
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    p->pa = 0;
    p->pb = 0;
    p->s18 = 0;
    p->s1c = 0;
    p->s1e = 0;
    p->s20 = 0;
    p->s22 = 0;
    p->dx = 0;
    p->dy = 0;
    p->ddx = 0;
    p->ddy = 0;
    p->s2c = 0;
    p->s2e = 0;
    p->s30 = 0;
    p->s32 = 0;
    p->s34 = 0;
    p->s36 = 0;
    p->h38 = 0;
    p->h39 = 0;
    p->h3a = 0;
    p->h3b = 0;
    p->h3c = 0;
}

// rom: 0x02099e18 Link_Bind
extern "C" void Link_Bind(Link* p, int swapped, Ent* x, Ent* y)
{
    if (swapped == 0) {
        p->a = x;
        p->b = y;
        p->c = data_0212caf0;
        p->d = data_0212cb60;
    } else {
        p->a = y;
        p->b = x;
        p->d = data_0212caf0;
        p->c = data_0212cb60;
    }
    Node* pa = p->a->f28;
    p->pa = pa;
    Node* pb = p->b->f28;
    p->pb = pb;
    if (pa == 0 || pb == 0) {
        return;
    }
    p->dx = (s16)(pa->x - pb->x);
    p->dy = (s16)(pa->y - pb->y);
    p->ddx = (s16)func_02029a44(p->dx);
    p->ddy = (s16)func_02029a44(p->dy);
    if (p->ddx < 32 && p->ddy < 32) {
        p->h3a = 1;
    }
}

// rom: 0x02099ed8 Link_Swap
extern "C" void Link_Swap(Link* p)
{
    Ent* t = p->a;
    p->a = p->b;
    p->b = t;
    void* u = p->c;
    p->c = p->d;
    p->d = u;
    p->pa = p->a->f28;
    p->pb = p->b->f28;
    p->dx = (s16)-p->dx;
    p->dy = (s16)-p->dy;
    u8 team = p->a->team;
    p->a->team = p->b->team;
    p->b->team = team;
}
