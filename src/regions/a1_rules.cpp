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
// under the dsd/arm9/symbols.txt names (a1_rules.h declares them, C linkage).  Cls_0211b0cc_Solve,
// Cls_0211b0cc_Resolve and Rule_AutoTarget are still ROM transcriptions; their `blx` calls (Rand_Spread, SDK_02083ccc/d30 and the
// Thumb labels .L_02083c74/c8c/d18, .L_0208a06c) are the ROM's raw words.  C bodies call the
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
extern "C" asm void Cls_0211b0cc_Solve(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x98
    ldr r2, [pc, #0xe0c]
    ldr r3, [pc, #0xe0c]
    ldrsh r7, [r2, #0x20]
    ldrb r3, [r3]
    mov r5, r0
    rsb r2, r7, #0
    mov r2, r2, lsl #0x10
    and r3, r3, #0x7f
    add r8, sp, #0x88
    mov r6, #0
    strh r6, [r8]
    strh r6, [r8, #0xe]
    strh r6, [r8, #4]
    mov r2, r2, asr #0x10
    strh r6, [r8, #0xa]
    mov r4, r1
    strh r7, [sp, #0x88]
    strh r2, [sp, #0x8c]
    strh r2, [sp, #0x92]
    strh r7, [sp, #0x96]
    tst r3, #0xff
    addne sp, sp, #0x98
    strh r6, [r8, #2]
    strh r6, [r8, #6]
    strh r6, [r8, #8]
    strh r6, [r8, #0xc]
    mov r0, #0x10
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrb r1, [r4, #0x38]
    cmp r1, #1
    bne _L209704c
    ldr r2, [r4, #0x10]
    ldr r0, [pc, #0xd94]
    ldr r1, [r4, #4]
    ldrh r3, [r0, #6]
    ldrh sb, [r0]
    ldrh r8, [r0, #2]
    ldrh r7, [r0, #4]
    ldrb r0, [r1, #0xb]
    ldrb r2, [r2, #0x2a]
    strh r7, [sp, #0x34]
    strh r3, [sp, #0x36]
    mov r1, r2, asr #1
    and r3, r1, #0xff
    cmp r0, #0
    strh sb, [sp, #0x30]
    strh r8, [sp, #0x32]
    add r1, sp, #0x30
    moveq r0, r3, lsl #1
    ldreqh r1, [r1, r0]
    ldreq r0, [r4, #0x14]
    mov r7, #0
    streqb r1, [r0, #0x2a]
    ldr r0, [r4, #0x10]
    ldrb r0, [r0, #0x2a]
    cmp r0, #2
    moveq r7, #0x20
    beq _L2096f40
    cmp r0, #6
    moveq r7, #0x10
_L2096f40:
    ldrsh r2, [r4, #0x30]
    cmp r2, #1
    ldrltsh r0, [r4, #0x32]
    cmplt r0, #2
    bge _L2096f90
    ldr r2, [r4, #0x14]
    add r0, sp, #0x30
    mov r1, r3, lsl #1
    ldrb r2, [r2, #0x2a]
    ldrh r0, [r0, r1]
    cmp r2, r0
    addne sp, sp, #0x98
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrh r1, [r5, #0x14]
    orr r0, r7, #1
    mov r0, r0, lsl #0x10
    orr r0, r1, r0, lsr #16
    add sp, sp, #0x98
    strh r0, [r5, #0x14]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2096f90:
    ldr r1, [r4, #0x14]
    mov r8, #0
    mov sb, r8
    cmp r2, #0
    ldrsh r5, [r1, #0x32]
    ldrsh r7, [r1, #0x36]
    ldrh r10, [r1, #0x2c]
    beq _L2096fd0
    ldrsh r0, [r4, #0x2c]
    cmp r0, #0
    addgt r0, r5, #1
    strgth r0, [r1, #0x32]
    movgt r8, #0xe000
    suble r0, r5, #1
    strleh r0, [r1, #0x32]
    movle r8, #0xe00
_L2096fd0:
    ldrsh r0, [r4, #0x32]
    cmp r0, #0
    beq _L209700c
    ldrsh r0, [r4, #0x2e]
    ldr r1, [r4, #0x14]
    cmp r0, #0
    ldrgtsh r0, [r1, #0x36]
    movgt sb, #0xe0
    movle sb, #0xe
    addgt r0, r0, #1
    strgth r0, [r1, #0x36]
    ldrlesh r0, [r1, #0x36]
    suble r0, r0, #1
    strleh r0, [r1, #0x36]
    b _L2097014
_L209700c:
    ldr r0, [r4, #0x14]
    strh r6, [r0, #0x34]
_L2097014:
    ldr r0, [r4, #0x14]
    dcd 0xfaffcc13          // blx .L_0208a06c
    ldr r1, [r4, #0x14]
    add sp, sp, #0x98
    ldrh r0, [r1, #0x2c]
    tst r0, r8
    strneh r5, [r1, #0x32]
    ldr r1, [r4, #0x14]
    ldrh r0, [r1, #0x2c]
    tst r0, sb
    strneh r7, [r1, #0x36]
    ldr r0, [r4, #0x14]
    strh r10, [r0, #0x2c]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L209704c:
    cmp r1, #2
    bne _L20970ac
    ldrh r0, [r4, #0x18]
    tst r0, #0xf0
    ldreq r0, [r4, #4]
    ldreqb r0, [r0, #0xb]
    cmpeq r0, #0
    bne _L2097084
    ldr r1, [r4, #0x10]
    ldr r0, [r4, #0x14]
    ldrb r1, [r1, #0x2a]
    add r1, r1, #4
    and r1, r1, #7
    strb r1, [r0, #0x2a]
_L2097084:
    mov r0, #0xc
    strb r0, [r5, #0xa]
    ldr r0, [pc, #0xbd0]
    add sp, sp, #0x98
    ldrb r0, [r0, #1]
    strh r0, [r5, #0x24]
    ldr r0, [r4, #0x10]
    ldrb r0, [r0, #0x2a]
    strh r0, [r5, #0x26]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20970ac:
    cmp r1, #4
    bne _L209710c
    ldr r0, [r4]
    ldrb r0, [r0, #0x1e]
    cmp r0, #0x1e
    bhi _L20970e4
    ldr r0, [r4, #4]
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    ldreq r1, [r4, #0x10]
    ldreq r0, [r4, #0x14]
    ldreqb r1, [r1, #0x2a]
    streqb r1, [r0, #0x2a]
    b _L20970fc
_L20970e4:
    ldrh r0, [r4, #0x18]
    ldrh r1, [r5, #0x14]
    and r0, r0, #0xf0
    mov r0, r0, lsl #0x10
    orr r0, r1, r0, lsr #16
    strh r0, [r5, #0x14]
_L20970fc:
    mov r0, #4
    add sp, sp, #0x98
    strb r0, [r5, #0xa]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L209710c:
    cmp r1, #6
    bne _L2097134
    ldrh r0, [r4, #0x18]
    ldrh r1, [r5, #0x14]
    add sp, sp, #0x98
    and r0, r0, #0xf0
    mov r0, r0, lsl #0x10
    orr r0, r1, r0, lsr #16
    strh r0, [r5, #0x14]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097134:
    cmp r1, #0
    beq _L2097148
    cmp r1, #7
    addne sp, sp, #0x98
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097148:
    ldrb r1, [r5, #0xa]
    mov r7, #1
    cmp r1, #0x12
    addls pc, pc, r1, lsl #2
    b _L209787c
    b _L20971a8
    b _L20971ac
    b _L209725c
    b _L209787c
    b _L209787c
    b _L209787c
    b _L2097464
    b _L2097464
    b _L2097360
    b _L2097360
    b _L2097360
    b _L2097360
    b _L209787c
    b _L2097360
    b _L2097360
    b _L20973d0
    b _L2097644
    b _L2097684
    b _L209778c
_L20971a8:
    strb r7, [r5, #0xa]
_L20971ac:
    ldr r2, [r4, #4]
    ldrb r1, [r2, #0x12]
    cmp r1, #0x6c
    beq _L20971d8
    ldrh r1, [r4, #0x1e]
    ldrh r2, [r5, #0x14]
    and r1, r1, #0xf0
    mov r1, r1, lsl #0x10
    orr r1, r2, r1, lsr #16
    strh r1, [r5, #0x14]
    b _L2097208
_L20971d8:
    ldrh r1, [r4, #0x18]
    tst r1, #0xf0
    bne _L20971f8
    ldrh r1, [r4, #0x1e]
    tst r1, #0xf0
    ldreqb r1, [r4, #0x3b]
    cmpeq r1, #0
    beq _L2097208
_L20971f8:
    ldrb r1, [r2, #0x31]
    mov r7, #0
    orr r1, r1, #1
    strb r1, [r2, #0x31]
_L2097208:
    ldr r2, [r4, #0x14]
    ldr r1, [r4, #0x10]
    ldrb r2, [r2, #0x42]
    ldrb r1, [r1, #0x42]
    cmp r2, r1
    bhs _L209787c
    ldr r1, [r4]
    ldrb r1, [r1, #0x1e]
    tst r1, #0x40
    bne _L209787c
    strb r0, [r5, #0xa]
    ldr r0, [pc, #0xa28]
    ldrh r0, [r0, #0x2a]
    strh r0, [r5, #0x24]
    ldr r0, [r4, #0x10]
    ldrb r0, [r0, #0x42]
    strh r0, [r5, #0x26]
    ldr r0, [r4, #0x10]
    ldrb r0, [r0, #0x3e]
    strh r0, [r5, #0x28]
    b _L209787c
_L209725c:
    ldrh r1, [r4, #0x1e]
    ldrh r2, [r5, #0x14]
    and r1, r1, #0xf0
    mov r1, r1, lsl #0x10
    orr r1, r2, r1, lsr #16
    strh r1, [r5, #0x14]
    ldrh r1, [r5, #0x14]
    tst r1, #0xf0
    ldrne r2, [r4, #4]
    ldrneb r1, [r2, #0x3e]
    bicne r1, r1, #0xc0
    orrne r1, r1, #0x40
    strneb r1, [r2, #0x3e]
    ldr r2, [r4, #0x14]
    ldr r1, [r4, #0x10]
    ldrb r2, [r2, #0x42]
    ldrb r1, [r1, #0x42]
    cmp r2, r1
    bhs _L20972f4
    ldrsh r1, [r4, #0x28]
    cmp r1, #0x12
    ldrlesh r1, [r4, #0x2a]
    cmple r1, #0x12
    bgt _L20972f4
    ldr r1, [r4]
    ldrb r1, [r1, #0x1e]
    tst r1, #0x40
    bne _L20972f4
    strb r0, [r5, #0xa]
    ldr r0, [pc, #0x98c]
    ldrh r0, [r0, #0x34]
    strh r0, [r5, #0x24]
    ldr r0, [r4, #0x10]
    ldrb r0, [r0, #0x42]
    strh r0, [r5, #0x26]
    ldr r0, [r4, #0x10]
    ldrb r0, [r0, #0x3e]
    strh r0, [r5, #0x28]
_L20972f4:
    ldr r0, [r4, #0x14]
    ldr r1, [r0, #0x4c]
    cmp r1, #0
    beq _L209787c
    ldrb r0, [r1, #8]
    cmp r0, #6
    bne _L209787c
    ldrb r0, [r1, #9]
    cmp r0, #0x11
    beq _L2097324
    cmp r0, #0x35
    bne _L209787c
_L2097324:
    ldrsh r0, [r4, #0x30]
    cmp r0, #0x20
    ldrlesh r0, [r4, #0x32]
    cmple r0, #0x20
    bgt _L2097344
    ldrb r0, [r4, #0x3a]
    cmp r0, #0
    bne _L209787c
_L2097344:
    mov r0, r5
    ldmia r4, {r1, r2}
    bl func_02094d08
    cmp r0, #0
    beq _L209787c
    add sp, sp, #0x98
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097360:
    ldrh r2, [r4, #0x18]
    tst r2, #1
    bne _L209787c
    ldr r0, [r4]
    ldrh r0, [r0, #8]
    cmp r0, #0x230
    andne r0, r2, #0xf0
    ldrneh r1, [r5, #0x14]
    movne r0, r0, lsl #0x10
    orrne r0, r1, r0, lsr #16
    strneh r0, [r5, #0x14]
    ldr r1, [r4, #0x14]
    ldr r0, [r4, #0x10]
    ldrb r1, [r1, #0x2a]
    ldrb r0, [r0, #0x2a]
    cmp r1, r0
    bne _L209787c
    ldrh r1, [r4, #0x18]
    ldrh r0, [r4, #0x1c]
    ldrh r2, [r4, #0x1a]
    ldrh r3, [r5, #0x14]
    and r0, r1, r0
    orr r0, r2, r0
    and r0, r0, #2
    mov r0, r0, lsl #0x10
    orr r0, r3, r0, lsr #16
_L20973c8:
    strh r0, [r5, #0x14]
    b _L209787c
_L20973d0:
    ldrh r0, [r5, #0x24]
    cmp r0, #0
    beq _L2097430
    ldr r1, [r4, #4]
    ldrb r0, [r1, #0x12]
    cmp r0, #0x6c
    beq _L2097408
    ldrh r0, [r4, #0x1e]
    ldrh r1, [r5, #0x14]
    and r0, r0, #0xf0
    mov r0, r0, lsl #0x10
    orr r0, r1, r0, lsr #16
    strh r0, [r5, #0x14]
    b _L2097430
_L2097408:
    ldrh r0, [r4, #0x18]
    tst r0, #0xf0
    bne _L2097420
    ldrh r0, [r4, #0x1e]
    tst r0, #0xf0
    beq _L2097430
_L2097420:
    ldrb r0, [r1, #0x31]
    mov r7, #0
    orr r0, r0, #1
    strb r0, [r1, #0x31]
_L2097430:
    ldrh r3, [r4, #0x18]
    ldr r0, [pc, #0x834]
    tst r3, r0
    bne _L209787c
    ldrh r0, [r4, #0x1c]
    ldrh r1, [r4, #0x1a]
    ldrh r2, [r5, #0x14]
    and r0, r3, r0
    orr r0, r1, r0
    and r0, r0, #2
    mov r0, r0, lsl #0x10
    orr r0, r2, r0, lsr #16
    b _L20973c8
_L2097464:
    ldr r1, [r4]
    ldr r0, [r4, #4]
    ldrh r1, [r1, #0x22]
    ldrh r0, [r0, #0x22]
    cmp r1, r0
    beq _L209787c
    ldr r1, [r4, #0x14]
    ldr r0, [r4, #0x10]
    ldrb r1, [r1, #0x2a]
    ldrb r0, [r0, #0x2a]
    cmp r1, r0
    bne _L209787c
    ldrh r1, [r4, #0x18]
    ldrh r2, [r5, #0x14]
    ldr r0, [pc, #0x7d0]
    and r1, r1, #0xf0
    mov r1, r1, lsl #0x10
    orr r1, r2, r1, lsr #16
    strh r1, [r5, #0x14]
    ldrh r1, [r4, #0x18]
    ldrh r2, [r5, #0x14]
    mov sb, #0
    and r1, r1, #1
    mov r1, r1, lsl #0x10
    orr r1, r2, r1, lsr #16
    strh r1, [r5, #0x14]
    ldr r2, [r4, #4]
    ldrb r1, [r2, #0x8b]
    bic r1, r1, #3
    orr r1, r1, #1
    strb r1, [r2, #0x8b]
    ldr r1, [pc, #0x77c]
    ldr r2, [r4, #0x10]
    ldrsh r8, [r1, #0x22]
    ldrsh r1, [r2, #0x32]
    str r1, [sp, #8]
    ldrsh r1, [r2, #0x36]
    str r1, [sp, #4]
    ldr r3, [sp, #8]
    ldrb r1, [r2, #0x2a]
    and r10, r3, r0
    ldr r3, [sp, #4]
    tst r1, #2
    and r0, r3, r0
    add r3, r10, #8
    add r0, r0, #5
    mov r10, r0, lsl #0x10
    ldr r0, [sp, #8]
    mov r3, r3, lsl #0x10
    rsb r11, r0, r3, asr #16
    ldr r0, [sp, #4]
    rsb r3, r0, r10, asr #16
    mov r0, r11, lsl #0x10
    mov r10, r0, asr #0x10
    ldrh r0, [r2, #0x2c]
    mov r3, r3, lsl #0x10
    mov r11, r3, asr #0x10
    str r0, [sp, #0x14]
    beq _L20975a8
    mov r0, r11
    bl func_02029a44
    cmp r0, r8
    bge _L2097570
    mov r0, r11
    bl func_02029a44
    mov r0, r0, lsl #0x10
    mov r8, r0, asr #0x10
_L2097570:
    cmp r11, #0
    ble _L2097590
    ldr r1, [r4, #0x10]
    orr sb, sb, #0xe0
    ldrsh r0, [r1, #0x36]
    add r0, r0, r8
_L2097588:
    strh r0, [r1, #0x36]
    b _L20975fc
_L2097590:
    bge _L20975fc
    ldr r1, [r4, #0x10]
    orr sb, sb, #0xe
    ldrsh r0, [r1, #0x36]
    sub r0, r0, r8
    b _L2097588
_L20975a8:
    mov r0, r10
    bl func_02029a44
    cmp r0, r8
    bge _L20975c8
    mov r0, r10
    bl func_02029a44
    mov r0, r0, lsl #0x10
    mov r8, r0, asr #0x10
_L20975c8:
    cmp r10, #0
    ble _L20975e8
    ldr r1, [r4, #0x10]
    orr sb, sb, #0xe000
    ldrsh r0, [r1, #0x32]
    add r0, r0, r8
    strh r0, [r1, #0x32]
    b _L20975fc
_L20975e8:
    ldrlt r1, [r4, #0x10]
    orrlt sb, sb, #0xe00
    ldrltsh r0, [r1, #0x32]
    sublt r0, r0, r8
    strlth r0, [r1, #0x32]
_L20975fc:
    ldr r0, [r4, #0x10]
    dcd 0xfaffca99          // blx .L_0208a06c
    ldr r1, [r4, #0x10]
    ldrb r0, [r1, #0x2a]
    tst r0, #2
    ldrh r0, [r1, #0x2c]
    beq _L2097628
    tst r0, sb
    ldrne r0, [sp, #4]
    strneh r0, [r1, #0x36]
    b _L2097634
_L2097628:
    tst r0, sb
    ldrne r0, [sp, #8]
    strneh r0, [r1, #0x32]
_L2097634:
    ldr r1, [r4, #0x10]
    ldr r0, [sp, #0x14]
    strh r0, [r1, #0x2c]
    b _L209787c
_L2097644:
    ldrh r0, [r5, #0x24]
    cmp r0, #0
    subne r0, r0, #1
    strneh r0, [r5, #0x24]
    bne _L209787c
    add r0, r5, #0x34
    bl func_0209a060
    mov r0, #2
    strb r0, [r5, #0xa]
    ldrh r1, [r5, #0x26]
    ldr r0, [r4, #0x14]
    strb r1, [r0, #0x42]
    ldrh r1, [r5, #0x28]
    ldr r0, [r4, #0x14]
    strb r1, [r0, #0x3e]
    b _L209787c
_L2097684:
    ldr r8, [pc, #0x5ec]
    add r3, sp, #0x48
    mov r2, #0x10
_L2097690:
    ldrh r0, [r8, #2]
    ldrh r1, [r8], #4
    subs r2, r2, #1
    strh r0, [r3, #2]
    strh r1, [r3], #4
    bne _L2097690
    ldr r0, [r4, #4]
    ldr r2, [r4, #0x14]
    ldrb r1, [r0, #0xd]
    add r0, sp, #0x48
    ldrh r2, [r2, #0x2c]
    mov r1, r1, lsl #1
    ldrh r0, [r0, r1]
    tst r2, r0
    beq _L2097710
    add r0, r5, #0x34
    bl func_0209a060
    mov r0, #2
    strb r0, [r5, #0xa]
    ldr r0, [r4, #0x14]
    mov r1, #6
    strb r1, [r0, #0x14]
    ldr r0, [r4, #0x14]
    mov r1, #0xff
    strb r6, [r0, #0x15]
    ldr r0, [r4, #4]
    add sp, sp, #0x98
    strb r6, [r0, #0x38]
    ldr r0, [r4, #4]
    strb r1, [r0, #0xd]
    strh r6, [r5, #0x14]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097710:
    ldrh r0, [r5, #0x24]
    cmp r0, #0
    beq _L2097778
    sub r0, r0, #1
    strh r0, [r5, #0x24]
    ldr r0, [r4, #4]
    add sp, sp, #0x98
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    ldreqh r1, [r5, #0x26]
    ldreq r0, [r4, #0x14]
    streqb r1, [r0, #0x2a]
    ldr r1, [r4, #0x14]
    ldr r0, [pc, #0x530]
    ldrb r1, [r1, #0x2a]
    mov r1, r1, asr #1
    mov r1, r1, lsl #0x1e
    mov r1, r1, lsr #0x1d
    ldrh r0, [r0, r1]
    strh r0, [r5, #0x14]
    ldr r1, [r4, #4]
    ldrb r0, [r1, #0x3e]
    bic r0, r0, #0xc0
    orr r0, r0, #0x40
    strb r0, [r1, #0x3e]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097778:
    add r0, r5, #0x34
    bl func_0209a060
    mov r0, #1
    strb r0, [r5, #0xa]
    b _L209787c
_L209778c:
    ldrh r0, [r5, #0x24]
    cmp r0, #0
    beq _L2097870
    ldr r0, [r4, #4]
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    ldreqh r1, [r5, #0x26]
    ldreq r0, [r4, #0x14]
    streqb r1, [r0, #0x2a]
    ldr r0, [r4, #0x10]
    ldrsh r1, [r5, #0x28]
    ldrb r0, [r0, #0x2a]
    tst r0, #2
    ldr r0, [r4, #0x14]
    beq _L20977d0
    ldrsh r0, [r0, #0x32]
    b _L20977d4
_L20977d0:
    ldrsh r0, [r0, #0x36]
_L20977d4:
    sub r0, r1, r0
    bl func_02029a44
    mov r0, r0, lsl #0x10
    mov r1, r0, asr #0x10
    ldr r0, [pc, #0x478]
    ldrsh r0, [r0, #0x1e]
    cmp r0, r1
    blt _L2097828
    add r0, r5, #0x34
    bl func_0209a060
    mov r0, #2
    strb r0, [r5, #0xa]
    ldr r0, [r4, #4]
    mov r1, #6
    strb r1, [r0, #0xc]
    ldr r0, [r4, #4]
    mov r1, #1
    strb r1, [r0, #0x38]
    add sp, sp, #0x98
    strh r6, [r5, #0x14]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097828:
    ldr r1, [r4, #0x14]
    ldr r0, [pc, #0x44c]
    ldrb r1, [r1, #0x2a]
    add sp, sp, #0x98
    mov r1, r1, asr #1
    mov r1, r1, lsl #0x1e
    mov r1, r1, lsr #0x1d
    ldrh r0, [r0, r1]
    strh r0, [r5, #0x14]
    ldr r1, [r4, #4]
    ldrb r0, [r1, #0x3e]
    bic r0, r0, #0xc0
    orr r0, r0, #0x40
    strb r0, [r1, #0x3e]
    ldrh r0, [r5, #0x24]
    sub r0, r0, #1
    strh r0, [r5, #0x24]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097870:
    add r0, r5, #0x34
    bl func_0209a060
    strb r7, [r5, #0xa]
_L209787c:
    ldrb r0, [r5]
    cmp r0, #0
    beq _L2097ae4
    ldr r1, [r4, #0x14]
    ldr r0, [r4, #0x10]
    ldrh r1, [r1, #0x50]
    ldrh r0, [r0, #0x50]
    and r1, r1, #0xc000
    and r0, r0, #0xc000
    cmp r1, r0
    bne _L2097ae4
    ldr r0, [r4, #4]
    ldr r8, [r4]
    ldrh r2, [r0, #0x36]
    ldrh r3, [r8, #0x36]
    ldr r1, [pc, #0x3c4]
    orr r2, r3, r2
    tst r2, r1
    bne _L2097ae4
    ldrh r1, [r4, #0x18]
    tst r1, #0xf0
    ldreqsh r1, [r8, #0x8c]
    cmpeq r1, #0
    ldreqsh r1, [r8, #0x8e]
    cmpeq r1, #0
    bne _L209795c
    ldrh r1, [r5, #0x14]
    tst r1, #0xf0
    bne _L2097ad8
    ldrsh r2, [r4, #0x30]
    cmp r2, #0
    bne _L2097908
    ldrsh r1, [r4, #0x32]
    cmp r1, #0
    beq _L2097924
_L2097908:
    cmp r2, #1
    ldrlesh r1, [r4, #0x32]
    cmple r1, #1
    bgt _L2097ad8
    ldrb r1, [r0, #0x11]
    cmp r1, #0xa
    blo _L2097ad8
_L2097924:
    ldr r1, [pc, #0x35c]
    ldr r3, [pc, #0x35c]
    ldr r1, [r1]
    sub r2, r1, #1
    sub r1, r1, #2
    mov r2, r2, lsl #0x1c
    mov r1, r1, lsl #0x1c
    mov r2, r2, lsr #0x1b
    mov r1, r1, lsr #0x1b
    ldrh r2, [r3, r2]
    ldrh r1, [r3, r1]
    orr r1, r2, r1
    tst r1, #0xf0
    bne _L2097ad8
_L209795c:
    ldrb r0, [r5, #7]
    strb r6, [r5]
    orr r0, r0, #1
    strb r0, [r5, #7]
    ldrh r1, [r4, #0x1a]
    ldrh r2, [r4, #0x18]
    ldr r0, [pc, #0x314]
    mvn r1, r1
    and r1, r2, r1
    and r0, r1, r0
    strh r0, [r5, #0x1a]
    ldr r0, [r4, #4]
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    bne _L20979ac
    cmp r7, #0
    ldrne r1, [r4, #0x10]
    ldrne r0, [r4, #0x14]
    ldrneb r1, [r1, #0x2a]
    strneb r1, [r0, #0x2a]
_L20979ac:
    ldrh r0, [r4, #0x18]
    tst r0, #0xf0
    bne _L2097a90
    ldr r0, [r4, #4]
    ldrb r0, [r0, #0x12]
    cmp r0, #0x6c
    bne _L2097a00
    ldr r0, [r4]
    ldrsh r0, [r0, #0x8c]
    bl func_02029a44
    ldr r1, [pc, #0x288]
    ldrsh r1, [r1, #0x1c]
    cmp r0, r1
    bge _L2097a90
    ldr r0, [r4]
    ldrsh r0, [r0, #0x8e]
    bl func_02029a44
    ldr r1, [pc, #0x26c]
    ldrsh r1, [r1, #0x1c]
    cmp r0, r1
    bge _L2097a90
_L2097a00:
    ldr r0, [r4]
    ldr r2, [pc, #0x27c]
    strh r6, [r0, #0x8c]
    ldmia r4, {r0, r1}
    ldrsh r3, [r0, #0x8c]
    ldr r0, [pc, #0x270]
    strh r3, [r1, #0x8c]
    ldr r3, [r4]
    ldr r1, [pc, #0x26c]
    strh r6, [r3, #0x8e]
    ldr r8, [r4]
    ldr r3, [r4, #4]
    ldrsh r8, [r8, #0x8e]
    strh r8, [r3, #0x8e]
    ldr r8, [r4, #0x10]
    ldr r3, [r4, #0x14]
    ldrsh r8, [r8, #0x32]
    strh r8, [r3, #0x32]
    ldr r8, [r4, #0x10]
    ldr r3, [r4, #0x14]
    ldrsh r8, [r8, #0x36]
    strh r8, [r3, #0x36]
    ldr sb, [r2]
    sub r2, sb, #1
    mov r2, r2, lsl #0x1c
    mov r8, r2, lsr #0x1b
    ldrh r3, [r0, r8]
    sub r2, sb, #2
    mov r2, r2, lsl #0x1c
    and r3, r3, r1
    strh r3, [r0, r8]
    mov r3, r2, lsr #0x1b
    ldrh r2, [r0, r3]
    and r1, r2, r1
    strh r1, [r0, r3]
    b _L2097ab0
_L2097a90:
    ldr r1, [r4]
    ldr r0, [r4, #4]
    ldrsh r1, [r1, #0x8c]
    strh r1, [r0, #0x8c]
    ldr r1, [r4]
    ldr r0, [r4, #4]
    ldrsh r1, [r1, #0x8e]
    strh r1, [r0, #0x8e]
_L2097ab0:
    mov r0, r4
    bl Link_Swap
    mov r0, r5
    bl func_02099cec
    strh r6, [r5, #0x14]
    ldr r0, [r4, #4]
    strb r6, [r0, #5]
    ldr r0, [r4, #4]
    strb r6, [r0, #0x3d]
    b _L2097ae4
_L2097ad8:
    strh r6, [r0, #0x8c]
    ldr r0, [r4, #4]
    strh r6, [r0, #0x8e]
_L2097ae4:
    ldr r0, [r4, #0x14]
    mov r1, #0
    ldrsh r3, [r0, #0x32]
    mov r2, #3
    str r3, [sp, #0x10]
    ldrsh r3, [r0, #0x36]
    str r3, [sp, #0xc]
    dcd 0xfaffb084          // blx .L_02083d18
    ldr r2, [r4, #4]
    ldrb r1, [r2, #0x14]
    cmp r1, #0
    bne _L2097b34
    ldrb r1, [r2, #6]
    tst r1, #0x7f
    ldreqb r1, [r2, #2]
    cmpeq r1, #0
    bne _L2097b34
    cmp r0, #0x21
    cmpne r0, #0x25
    bne _L2097b40
_L2097b34:
    ldrb r0, [r4, #0x38]
    cmp r0, #7
    bne _L2097d3c
_L2097b40:
    ldrb r0, [r2, #0xa]
    cmp r0, #0
    bne _L2097d3c
    ldr r1, [r4, #0x14]
    ldrb r0, [r1, #0x14]
    cmp r0, #6
    beq _L2097d3c
    ldr r0, [r4]
    ldrh r3, [r2, #0x36]
    ldrh r0, [r0, #0x36]
    ldr r2, [pc, #0x114]
    orr r3, r0, r3
    tst r3, r2
    bne _L2097d3c
    ldr r2, [r4, #0x10]
    ldrh r3, [r1, #0x50]
    ldrh r2, [r2, #0x50]
    and r3, r3, #0xc000
    and r2, r2, #0xc000
    cmp r3, r2
    bne _L2097d3c
    ldrsh r2, [r4, #0x30]
    mov r6, #0
    mov r8, r6
    cmp r2, #0
    ldrh sb, [r1, #0x2c]
    beq _L2097c10
    ldrsh r2, [r4, #0x2c]
    cmp r2, #0
    ldrh r2, [r5, #0x14]
    ble _L2097be8
    tst r2, #0x20
    beq _L2097bd8
    tst r0, #0x80
    bne _L2097bd8
    ldrb r0, [r4, #0x3c]
    cmp r0, #0
    beq _L2097c10
_L2097bd8:
    ldrsh r0, [r1, #0x32]
    mov r6, #0xe000
    add r0, r0, #1
    b _L2097c0c
_L2097be8:
    tst r2, #0x10
    beq _L2097c00
    tst r0, #0x80
    ldreqb r0, [r4, #0x3c]
    cmpeq r0, #0
    beq _L2097c10
_L2097c00:
    ldrsh r0, [r1, #0x32]
    mov r6, #0xe00
    sub r0, r0, #1
_L2097c0c:
    strh r0, [r1, #0x32]
_L2097c10:
    ldrsh r0, [r4, #0x32]
    cmp r0, #0
    beq _L2097cd0
    ldrsh r0, [r4, #0x2e]
    cmp r0, #0
    ldrh r0, [r5, #0x14]
    ble _L2097c9c
    tst r0, #0x40
    beq _L2097c50
    ldr r0, [r4]
    ldrh r0, [r0, #0x36]
    tst r0, #0x80
    bne _L2097c50
    ldrb r0, [r4, #0x3c]
    cmp r0, #0
    beq _L2097cd0
_L2097c50:
    ldr r1, [r4, #0x14]
    mov r8, #0xe0
    ldrsh r0, [r1, #0x36]
    add r0, r0, #1
    b _L2097ccc
    dcd REGW(0x211b298, 0x211b278, 0x211b358)
    dcd REGW(0x217d384, 0x217d364, 0x217d444)
    dcd REGW(0x20ddb30, 0x20ddb10, 0x20ddb4c)
    dcd 0x801
    dcd 0xfff0
    dcd REGW(0x20ddb40, 0x20ddb20, 0x20ddb5c)
    dcd REGW(0x20ddaa4, 0x20dda84, 0x20ddac0)
    dcd REGW(0x20ddaac, 0x20dda8c, 0x20ddac8)
    dcd 0x341
    dcd REGW(0x212c538, 0x212c518, 0x212c5f8)
    dcd REGW(0x2134cb0, 0x2134c90, 0x2134d70)
    dcd 0x803
    dcd 0xff0f
    dcd 0xfffffe8a
_L2097c9c:
    tst r0, #0x80
    beq _L2097cbc
    ldr r0, [r4]
    ldrh r0, [r0, #0x36]
    tst r0, #0x80
    ldreqb r0, [r4, #0x3c]
    cmpeq r0, #0
    beq _L2097cd0
_L2097cbc:
    ldr r1, [r4, #0x14]
    mov r8, #0xe
    ldrsh r0, [r1, #0x36]
    sub r0, r0, #1
_L2097ccc:
    strh r0, [r1, #0x36]
_L2097cd0:
    ldr r0, [r4, #0x14]
    dcd 0xfaffc8e4          // blx .L_0208a06c
    ldr r1, [r4, #0x14]
    mov r2, #3
    ldrh r0, [r1, #0x2c]
    tst r0, r6
    ldrne r0, [sp, #0x10]
    strneh r0, [r1, #0x32]
    ldr r1, [r4, #0x14]
    ldrh r0, [r1, #0x2c]
    tst r0, r8
    ldrne r0, [sp, #0xc]
    strneh r0, [r1, #0x36]
    ldr r0, [r4, #0x14]
    mov r1, #0
    dcd 0xfaffb001          // blx .L_02083d18
    cmp r0, #0x21
    cmpne r0, #0x25
    bne _L2097d34
    ldr r1, [r4, #0x14]
    ldr r0, [sp, #0x10]
    strh r0, [r1, #0x32]
    ldr r1, [r4, #0x14]
    ldr r0, [sp, #0xc]
    strh r0, [r1, #0x36]
_L2097d34:
    ldr r0, [r4, #0x14]
    strh sb, [r0, #0x2c]
_L2097d3c:
    ldr r1, [r4]
    ldr r0, [pc, #-0xb0]
    ldrh r3, [r1, #0x24]
    ldrb r2, [r1, #0x8b]
    ldr r1, [pc, #-0xf0]
    add r3, r3, r0
    mov r0, r2, lsl #0x1c
    cmp r3, r0, lsr #30
    mov r2, #0
    bne _L2097e3c
    ldrb r0, [r4, #0x3a]
    cmp r0, #0
    bne _L2097d7c
    ldrb r0, [r5, #0x12]
    tst r0, #2
    beq _L2097e3c
_L2097d7c:
    ldr r0, [r4, #0x14]
    ldrsh r6, [r4, #0x20]
    ldrsh r3, [r0, #0x32]
    cmp r6, r3
    ldreqsh r6, [r4, #0x22]
    ldreqsh r3, [r0, #0x36]
    cmpeq r6, r3
    ldreqb r3, [r4, #0x38]
    cmpeq r3, #0
    bne _L2097e3c
    ldrb r3, [r5, #0xa]
    cmp r3, #2
    bhi _L2097e3c
    ldr r1, [r4, #4]
    ldrb r1, [r1, #0xb]
    cmp r1, #0
    addne sp, sp, #0x98
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r7, #0
    addeq sp, sp, #0x98
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrsh r1, [r4, #0x28]
    cmp r1, #0
    ldreqsh r1, [r4, #0x2a]
    cmpeq r1, #0
    ldreq r1, [r4, #0x10]
    addeq sp, sp, #0x98
    ldreqb r1, [r1, #0x2a]
    streqb r1, [r0, #0x2a]
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrsh r1, [r4, #0x2a]
    cmp r1, #0
    beq _L2097e1c
    ldrsh r1, [r4, #0x26]
    add sp, sp, #0x98
    cmp r1, #0
    movgt r1, #4
    strgtb r1, [r0, #0x2a]
    strleb r2, [r0, #0x2a]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097e1c:
    ldrsh r1, [r4, #0x24]
    add sp, sp, #0x98
    cmp r1, #0
    movgt r1, #2
    strgtb r1, [r0, #0x2a]
    movle r1, #6
    strleb r1, [r0, #0x2a]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097e3c:
    ldrh r0, [r5, #0x14]
    tst r0, #0xf0
    bne _L2097e78
    ldr r0, [r4, #4]
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    addne sp, sp, #0x98
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r7, #0
    ldrne r1, [r4, #0x10]
    ldrne r0, [r4, #0x14]
    ldrneb r1, [r1, #0x2a]
    add sp, sp, #0x98
    strneb r1, [r0, #0x2a]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2097e78:
    ldrsh sb, [r1, #0x28]
    ldr r0, [pc, #0x2ac]
    add r11, sp, #0x38
    ldrb r6, [r0]
    mov r7, #0
    ldrb r3, [r0, #1]
    ldrb r2, [r0, #2]
    ldrb r1, [r0, #3]
    rsb r8, sb, #0
    mov r0, r8, lsl #0x10
    strh r7, [r11]
    strh r7, [r11, #0xe]
    strh r7, [r11, #4]
    mov r0, r0, asr #0x10
    strh r7, [r11, #0xa]
    strh r0, [sp, #0x3c]
    strh r0, [sp, #0x42]
    mov r0, r6
    str r0, [sp, #0x18]
    mov r0, r3
    str r0, [sp, #0x1c]
    mov r0, r2
    str r0, [sp, #0x20]
    mov r0, r1
    strh r7, [r11, #2]
    strh r7, [r11, #6]
    strh r7, [r11, #8]
    strh r7, [r11, #0xc]
    strh sb, [sp, #0x38]
    strh sb, [sp, #0x46]
    strb r6, [sp, #0x28]
    strb r3, [sp, #0x29]
    strb r2, [sp, #0x2a]
    strb r1, [sp, #0x2b]
    str r0, [sp, #0x24]
_L2097f04:
    ldrh r1, [r5, #0x14]
    mov r0, #0x10
    tst r1, r0, lsl r7
    beq _L209811c
    mov r0, r7, lsl #2
    ldrsh r10, [r11, r0]
    add r0, r11, r7, lsl #2
    ldrsh sb, [r0, #2]
    ldr r0, [r4, #0x14]
    mov r1, r10
    add r2, sb, #3
    mov r2, r2, lsl #0x10
    mov r2, r2, asr #0x10
    dcd 0xfaffaf76          // blx .L_02083d18
    mov r6, r0
    ldr r2, [r4, #0x14]
    ldrsh r0, [r2, #0x32]
    ldrsh r1, [r2, #0x36]
    ldrh r2, [r2, #0x50]
    add r0, r0, r10
    mov r0, r0, lsl #0x10
    mov r0, r0, asr #0x10
    add r1, r1, sb
    add r1, r1, #3
    mov r1, r1, lsl #0x10
    mov r1, r1, asr #0x10
    dcd 0xfaffaf46          // blx .L_02083c8c
    mov r8, r0
    ldrb r0, [r5, #0x12]
    cmp r0, #3
    bne _L2097f8c
    ldrb r0, [r4, #0x3a]
    cmp r0, #0
    bne _L2098000
_L2097f8c:
    ldr r2, [r4, #0x14]
    mov r0, r5
    ldrsh r3, [r2, #0x36]
    mov r1, r6
    add r3, r3, sb
    add r3, r3, #3
    mov r3, r3, lsl #0x10
    mov r3, r3, asr #0x10
    str r3, [sp]
    ldrsh r3, [r2, #0x32]
    add r3, r3, r10
    mov r3, r3, lsl #0x10
    mov r3, r3, asr #0x10
    bl Actor_queryTile21
    cmp r0, #0
    beq _L2098000
    ldr r0, [r4]
    ldrb r0, [r0, #0x14]
    cmp r0, #0
    beq _L209801c
    ldrb r2, [r5, #0xd]
    ldrb r1, [r5]
    mov r0, #1
    tst r2, r0, lsl r1
    beq _L2098000
    ldr r0, [r4, #4]
    ldrh r0, [r0, #0x36]
    tst r0, #0x80
    beq _L209801c
_L2098000:
    ldr r0, [pc, #-0x370]
    ldr r2, [r4]
    add r1, r8, r0
    ldrb r0, [r2, #0x8b]
    mov r0, r0, lsl #0x1c
    cmp r1, r0, lsr #30
    bne _L20980b8
_L209801c:
    ldrh r1, [r5, #0x14]
    ldr r0, [pc, #-0x394]
    mov r2, #0
    and r0, r1, r0
    strh r0, [r5, #0x14]
    ldr r1, [r4, #0x14]
    ldr r0, [sp, #0x10]
    strh r0, [r1, #0x32]
    ldr r1, [r4, #0x14]
    ldr r0, [sp, #0xc]
    strh r0, [r1, #0x36]
    ldr r1, [r4]
    ldrb r0, [r1, #2]
    cmp r0, #0
    beq _L2098064
    and r0, r0, #0xf0
    cmp r0, #0x20
    ble _L2098088
_L2098064:
    ldr r0, [r4, #0x10]
    ldrb r0, [r0, #0x14]
    cmp r0, #0xf
    ldrneb r0, [r4, #0x38]
    cmpne r0, #1
    beq _L2098088
    ldrb r0, [r4, #0x3a]
    cmp r0, #0
    beq _L20980a4
_L2098088:
    ldr r0, [r4, #4]
    add sp, sp, #0x98
    strh r2, [r0, #0x8c]
    ldr r0, [r4, #4]
    strh r2, [r0, #0x8e]
    strb r2, [r5, #5]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20980a4:
    ldr r2, [r4, #4]
    mov r0, r5
    bl func_02094d08
    add sp, sp, #0x98
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20980b8:
    cmp r6, #0x18
    bne _L209811c
    ldrb r0, [r2, #0xb]
    cmp r0, #0
    beq _L209811c
    ldr r0, [sp, #0x18]
    ldr r1, [r4, #0x10]
    strb r0, [sp, #0x2c]
    ldr r0, [sp, #0x1c]
    ldrb r1, [r1, #0x2a]
    strb r0, [sp, #0x2d]
    ldr r0, [sp, #0x20]
    strb r0, [sp, #0x2e]
    ldr r0, [sp, #0x24]
    strb r0, [sp, #0x2f]
    add r0, sp, #0x2c
    ldrb r0, [r0, r7]
    cmp r1, r0
    beq _L209811c
    mov r0, #0x10
    mvn r0, r0, lsl r7
    ldrh r1, [r5, #0x14]
    mov r0, r0, lsl #0x10
    and r0, r1, r0, lsr #16
    strh r0, [r5, #0x14]
_L209811c:
    add r7, r7, #1
    cmp r7, #4
    blt _L2097f04
    add sp, sp, #0x98
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    dcd REGW(0x20ddb28, 0x20ddb08, 0x20ddb44)
}

// rom: 0x02098134 Cls_0211b0cc_Resolve
// (was func_02098134 in src/regions/r08_0209_d.cpp)
extern "C" asm void Cls_0211b0cc_Resolve(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x48
    mov r8, r1
    ldrsh r4, [r8, #0x34]
    ldrsh r5, [r8, #0x36]
    mov sb, r0
    ldrb r0, [sb, #0xa]
    rsb r1, r4, #0
    mov r1, r1, lsl #0x10
    rsb r2, r5, #0
    mov r7, r1, asr #0x10
    mov r1, #0
    mov r2, r2, lsl #0x10
    str r1, [sp, #0x1c]
    mov r1, #3
    ldr r3, [pc, #0xe98]
    mov r6, r2, asr #0x10
    cmp r0, #6
    ldrsh r2, [r3, #0x16]
    str r1, [sp, #0x18]
    blo _L2098190
    cmp r0, #0xb
    movls r2, #5
_L2098190:
    mov r0, #0
    strb r0, [sb, #0xf]
    ldrb r10, [r8, #0x38]
    add r1, sp, #0x38
    rsb r3, r2, #0
    strh r0, [r1]
    strh r0, [r1, #0xe]
    mov r3, r3, lsl #0x10
    strh r0, [r1, #4]
    mov r3, r3, asr #0x10
    strh r0, [r1, #0xa]
    strh r0, [r1, #2]
    strh r0, [r1, #6]
    strh r0, [r1, #8]
    strh r0, [r1, #0xc]
    cmp r10, #0
    ldreqb r0, [sb, #0xa]
    strh r2, [sp, #0x38]
    strh r3, [sp, #0x3c]
    strh r3, [sp, #0x42]
    strh r2, [sp, #0x46]
    cmpeq r0, #1
    bne _L2098228
    add r0, sb, #0x34
    bl func_0209a358
    strh r0, [sp, #0x28]
    mov r0, r0, lsr #0x10
    strh r0, [sp, #0x2a]
    ldrh r2, [sp, #0x28]
    ldrh r1, [sp, #0x2a]
    mov r0, r8
    strh r2, [sp, #0x34]
    strh r1, [sp, #0x36]
    ldrsh r2, [sp, #0x34]
    ldrsh r1, [sp, #0x36]
    strh r2, [r8, #0x20]
    strh r1, [r8, #0x22]
    bl func_02099f5c
_L2098228:
    ldr r0, [r8]
    ldrb r0, [r0, #0x1e]
    tst r0, #0x40
    beq _L20982f8
    ldr r1, [r8, #0x10]
    ldr r0, [r8, #0x14]
    ldrb r2, [r1, #0x2a]
    ldrsh r1, [r0, #0x32]
    tst r2, #2
    str r1, [sp, #0x14]
    ldrsh r11, [r0, #0x36]
    mov r1, #0
    beq _L209828c
    ldr r2, [pc, #0xdac]
    ldrsh r3, [r8, #0x32]
    ldrsh r5, [r2, #0x14]
    ldrsh r2, [r2, #0x30]
    rsb r6, r5, #0
    cmp r3, r2
    mov r2, r6, lsl #0x10
    mov r6, r2, asr #0x10
    ldrlesh r2, [r8, #0x22]
    movle r1, #1
    strleh r2, [r0, #0x36]
    b _L20982b8
_L209828c:
    ldr r2, [pc, #0xd7c]
    ldrsh r3, [r8, #0x30]
    ldrsh r4, [r2, #0x14]
    ldrsh r2, [r2, #0x30]
    rsb r7, r4, #0
    cmp r3, r2
    mov r2, r7, lsl #0x10
    mov r7, r2, asr #0x10
    ldrlesh r2, [r8, #0x20]
    movle r1, #1
    strleh r2, [r0, #0x32]
_L20982b8:
    cmp r1, #0
    beq _L20982f8
    ldr r0, [r8, #0x14]
    ldrh r10, [r0, #0x2c]
    dcd 0xfaffc767          // blx .L_0208a06c
    ldr r1, [r8, #0x14]
    ldrh r0, [r1, #0x2c]
    tst r0, #0xee00
    ldrne r0, [sp, #0x14]
    strneh r0, [r1, #0x32]
    ldr r1, [r8, #0x14]
    ldrh r0, [r1, #0x2c]
    tst r0, #0xee
    strneh r11, [r1, #0x36]
    ldr r0, [r8, #0x14]
    strh r10, [r0, #0x2c]
_L20982f8:
    ldrsh r0, [r8, #0x2c]
    cmp r0, r4
    blt _L209831c
    ldrh r1, [sb, #0x14]
    mov r0, #0
    str r0, [sp, #0x1c]
    orr r0, r1, #0x10
    strh r0, [sb, #0x14]
    b _L2098334
_L209831c:
    cmp r0, r7
    ldrleh r1, [sb, #0x14]
    movle r0, #1
    strle r0, [sp, #0x1c]
    orrle r0, r1, #0x20
    strleh r0, [sb, #0x14]
_L2098334:
    ldrsh r0, [r8, #0x2e]
    mov r11, #0x10
    add r4, sp, #0x38
    cmp r0, r5
    blt _L2098360
    ldrh r1, [sb, #0x14]
    mov r0, #3
    str r0, [sp, #0x1c]
    orr r0, r1, #0x80
    strh r0, [sb, #0x14]
    b _L2098378
_L2098360:
    cmp r0, r6
    ldrleh r1, [sb, #0x14]
    movle r0, #2
    strle r0, [sp, #0x1c]
    orrle r0, r1, #0x40
    strleh r0, [sb, #0x14]
_L2098378:
    ldrh r1, [sb, #0x14]
    ldrb r2, [sb, #0xa]
    and r0, r1, #0xf0
    cmp r2, #0
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    str r0, [sp, #0x10]
    ldreqb r2, [r8, #0x38]
    moveq r0, #0x10
    cmpeq r2, #0
    bne _L2098610
    ldr r2, [r8, #4]
    ldrh r2, [r2, #0x36]
    tst r2, #0x40
    bne _L2098500
    ldrsh r0, [r8, #0x30]
    mov r10, #0x10
    cmp r0, #8
    bgt _L20983d0
    ldrsh r0, [r8, #0x32]
    cmp r0, #8
    ble _L20984a4
_L20983d0:
    mov r5, #0
_L20983d4:
    ldrh r0, [sb, #0x14]
    tst r0, r10, lsl r5
    beq _L2098498
    add r0, r4, r5, lsl #2
    ldrsh r0, [r0, #2]
    mov r1, r5, lsl #2
    ldrsh r7, [r4, r1]
    add r6, r0, #3
    mov r1, r6, lsl #0x10
    ldr r0, [r8, #0x14]
    mov r2, r1, asr #0x10
    mov r1, r7
    dcd 0xfaffae43          // blx .L_02083d18
    mov r1, r0
    cmp r1, #0xf
    blo _L2098434
    cmp r1, #0x1e
    blo _L2098424
    cmp r1, #0x1f
    bls _L2098434
_L2098424:
    cmp r1, #0x23
    cmpne r1, #0x22
    cmpne r1, #0x20
    bne _L209845c
_L2098434:
    mov r0, r6, lsl #0x10
    str r7, [sp]
    mov r0, r0, asr #0x10
    str r0, [sp, #4]
    ldr r3, [r8, #0x14]
    mov r0, sb
    mov r2, r5
    bl Actor_maskTest
    cmp r0, #0
    beq _L2098498
_L209845c:
    ldrh r1, [sb, #0x14]
    ldr r0, [pc, #0xbac]
    mov r4, #0
    and r0, r1, r0
    strh r0, [sb, #0x14]
    strb r4, [sb, #5]
    mov r0, sb
    ldmia r8, {r1, r2}
    bl func_02094d08
    ldr r0, [r8, #4]
    add sp, sp, #0x48
    strh r4, [r0, #0x8c]
    ldr r0, [r8, #4]
    strh r4, [r0, #0x8e]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2098498:
    add r5, r5, #1
    cmp r5, #4
    blo _L20983d4
_L20984a4:
    ldrsh r0, [r8, #0x30]
    mov r5, #0
    cmp r0, #0x180
    bgt _L20984c0
    ldrsh r0, [r8, #0x32]
    cmp r0, #0x180
    ble _L2098610
_L20984c0:
    mov r0, sb
    ldmia r8, {r1, r2}
    bl func_02094d08
    cmp r0, #0
    beq _L2098610
    ldrh r1, [sb, #0x14]
    ldr r0, [pc, #0xb34]
    strb r5, [sb, #5]
    and r0, r1, r0
    strh r0, [sb, #0x14]
    ldr r0, [r8, #4]
    add sp, sp, #0x48
    strh r5, [r0, #0x8c]
    ldr r0, [r8, #4]
    strh r5, [r0, #0x8e]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2098500:
    ldr r2, [sp, #0x10]
    tst r2, #0xc0
    bne _L2098544
    ldr r2, [r8, #0x14]
    ldrh r2, [r2, #0x2c]
    tst r2, #0xe000
    ldrne r2, [pc, #0xaf8]
    andne r1, r1, r2
    strneh r1, [sb, #0x14]
    ldr r1, [r8, #0x14]
    ldrh r1, [r1, #0x2c]
    tst r1, #0xe00
    ldrneh r2, [sb, #0x14]
    ldrne r1, [pc, #0xae0]
    andne r1, r2, r1
    strneh r1, [sb, #0x14]
    b _L2098550
_L2098544:
    ldr r2, [pc, #0xad4]
    and r1, r1, r2
    strh r1, [sb, #0x14]
_L2098550:
    ldr r1, [sp, #0x10]
    tst r1, #0x30
    bne _L2098598
    ldr r1, [r8, #0x14]
    ldrh r1, [r1, #0x2c]
    tst r1, #0xe
    ldrneh r2, [sb, #0x14]
    ldrne r1, [pc, #0xab0]
    andne r1, r2, r1
    strneh r1, [sb, #0x14]
    ldr r1, [r8, #0x14]
    ldrh r1, [r1, #0x2c]
    tst r1, #0xe0
    ldrneh r2, [sb, #0x14]
    ldrne r1, [pc, #0xa98]
    andne r1, r2, r1
    strneh r1, [sb, #0x14]
    b _L20985a8
_L2098598:
    ldrh r2, [sb, #0x14]
    ldr r1, [pc, #0xa88]
    and r1, r2, r1
    strh r1, [sb, #0x14]
_L20985a8:
    ldrh r1, [sb, #0x14]
    tst r1, #0xf0
    bne _L2098610
    ldrsh r1, [r8, #0x2c]
    cmp r1, #0
    ble _L20985d0
    ldr r1, [r8, #0x14]
    ldrh r1, [r1, #0x2c]
    tst r1, #0xe000
    b _L20985e0
_L20985d0:
    ldr r0, [r8, #0x14]
    ldrh r0, [r0, #0x2c]
    tst r0, #0xe00
    moveq r0, #0x20
_L20985e0:
    streqh r0, [sb, #0x14]
    ldrsh r0, [r8, #0x2e]
    cmp r0, #0
    ldr r0, [r8, #0x14]
    ldrh r0, [r0, #0x2c]
    ble _L2098604
    tst r0, #0xe
    moveq r0, #0x40
    b _L209860c
_L2098604:
    tst r0, #0xe0
    moveq r0, #0x80
_L209860c:
    streqh r0, [sb, #0x14]
_L2098610:
    ldrb r0, [sb, #0xa]
    cmp r0, #0
    beq _L2098634
    ldrsh r0, [r8, #0x30]
    cmp r0, #0x20
    bgt _L2098634
    ldrsh r0, [r8, #0x32]
    cmp r0, #0x20
    ble _L2098698
_L2098634:
    mov r5, #0
_L2098638:
    ldrh r0, [sb, #0x14]
    tst r0, r11, lsl r5
    beq _L209868c
    add r0, r4, r5, lsl #2
    ldrsh r0, [r0, #2]
    mov r1, r5, lsl #2
    ldrsh r2, [r4, r1]
    add r0, r0, #3
    mov r3, r0, lsl #0x10
    ldr r1, [r8, #0x14]
    mov r0, sb
    mov r3, r3, asr #0x10
    bl Actor_overlapAt
    cmp r0, #0
    beq _L209868c
    mov r0, sb
    ldmia r8, {r1, r2}
    bl func_02094d08
    cmp r0, #0
    addne sp, sp, #0x48
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L209868c:
    add r5, r5, #1
    cmp r5, #4
    blo _L2098638
_L2098698:
    ldr r1, [r8, #0x14]
    mov r10, #0
    ldrb r0, [r1, #0x42]
    cmp r0, #0
    ldrne r1, [r1, #0x4c]
    cmpne r1, #0
    beq _L209870c
    ldrb r0, [r1, #8]
    cmp r0, #6
    bne _L209870c
    ldrb r0, [r1, #9]
    cmp r0, #0x11
    beq _L20986d4
    cmp r0, #0x35
    bne _L209870c
_L20986d4:
    ldrsh r0, [r8, #0x30]
    cmp r0, #0x20
    ldrlesh r0, [r8, #0x32]
    cmple r0, #0x20
    bgt _L20986f4
    ldrb r0, [r8, #0x3a]
    cmp r0, #0
    bne _L209870c
_L20986f4:
    mov r0, sb
    ldmia r8, {r1, r2}
    bl func_02094d08
    cmp r0, #0
    addne sp, sp, #0x48
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L209870c:
    ldrh r1, [sb, #0x14]
    ldr r0, [pc, #0x918]
    tst r1, r0
    bne _L2098a40
    ldrb r0, [r8, #0x39]
    mov r4, #0x10
    add r11, sp, #0x38
    cmp r0, #0
    ldreq r0, [r8]
    ldreqb r0, [r0, #5]
    cmpeq r0, #0
    ldreq r0, [r8, #4]
    ldreqb r0, [r0, #5]
    cmpeq r0, #0
    bne _L2098a40
    mov r5, #0
_L209874c:
    ldrh r0, [sb, #0x14]
    tst r0, r4, lsl r5
    beq _L2098a30
    add r0, r11, r5, lsl #2
    ldrsh r6, [r0, #2]
    mov r0, r5, lsl #2
    ldrsh r7, [r11, r0]
    ldr r0, [r8, #0x14]
    add r1, r6, #3
    mov r1, r1, lsl #0x10
    mov r2, r1, asr #0x10
    mov r1, r7
    dcd 0xfaffad65          // blx .L_02083d18
    mov r1, r0
    sub r0, r1, #1
    cmp r0, #0x13
    blo _L20987bc
    cmp r1, #0x1d
    beq _L20987bc
    cmp r1, #0x1e
    blo _L20987a8
    cmp r1, #0x1f
    bls _L20987bc
_L20987a8:
    cmp r1, #0x16
    ldreq r0, [r8, #4]
    ldreqb r0, [r0, #0x1e]
    cmpeq r0, #0
    bne _L2098848
_L20987bc:
    ldr r0, [r8, #4]
    ldrb r2, [r0, #2]
    cmp r2, #0
    bne _L2098848
    cmp r1, #0xf
    blo _L2098848
    cmp r5, #2
    blo _L2098814
    cmp r1, #0x1e
    ldr r2, [r8, #0x14]
    ldrsh r2, [r2, #0x32]
    mov r3, r2, lsr #0x1f
    rsb r2, r3, r2, lsl #28
    add r2, r3, r2, ror #28
    bne _L2098804
    cmp r2, #8
    bge _L2098a30
    b _L2098814
_L2098804:
    cmp r1, #0x1f
    bne _L2098814
    cmp r2, #8
    blt _L2098a30
_L2098814:
    ldrh r0, [r0, #0x36]
    and r0, r0, #0xc0
    cmp r0, #0xc0
    beq _L2098a30
    mvn r0, r4, lsl r5
    ldrh r1, [sb, #0x14]
    mov r0, r0, lsl #0x10
    cmp r5, #2
    and r0, r1, r0, lsr #16
    strh r0, [sb, #0x14]
    strloh r10, [r8, #0x30]
    strhsh r10, [r8, #0x32]
    b _L2098a30
_L2098848:
    ldr r2, [r8, #0x14]
    mov r0, sb
    ldrsh r3, [r2, #0x36]
    add r3, r3, r6
    add r3, r3, #3
    mov r3, r3, lsl #0x10
    mov r3, r3, asr #0x10
    str r3, [sp]
    ldrsh r3, [r2, #0x32]
    add r3, r3, r7
    mov r3, r3, lsl #0x10
    mov r3, r3, asr #0x10
    bl Actor_queryTile21
    cmp r0, #0
    beq _L2098a30
    ldr r0, [r8, #4]
    ldrb r0, [r0, #0x14]
    cmp r0, #0
    bne _L2098a30
    ldr r2, [r8, #0x14]
    ldrsh r1, [r2, #0x32]
    ldrsh r0, [r2, #0x36]
    ldrh r2, [r2, #0x50]
    add r3, r1, r7
    add r1, r0, r6
    add r1, r1, #3
    mov r0, r3, lsl #0x10
    mov r1, r1, lsl #0x10
    mov r0, r0, asr #0x10
    mov r1, r1, asr #0x10
    dcd 0xfaffacf1          // blx .L_02083c8c
    ldrsh r1, [r8, #0x22]
    ldr r2, [r8, #0x14]
    mov r7, r0
    add r1, r1, #3
    mov r1, r1, lsl #0x10
    ldrsh r0, [r8, #0x20]
    ldrh r2, [r2, #0x50]
    mov r1, r1, asr #0x10
    dcd 0xfaffad11          // blx SDK_02083d30
    mov r6, r0
    ldr r0, [r8, #0x10]
    mov r1, r10
    mov r2, #3
    dcd 0xfaffad06          // blx .L_02083d18
    ldr r0, [pc, #0x730]
    add r1, r7, r0
    ldr r0, [r8]
    ldrb r0, [r0, #0x8b]
    mov r0, r0, lsl #0x1c
    cmp r1, r0, lsr #30
    ldrneb r0, [r8, #0x3a]
    cmpne r0, #0
    beq _L2098978
    ldr r2, [r8, #0x10]
    mov r1, r6
    ldrsh r3, [r2, #0x36]
    mov r0, sb
    add r3, r3, #3
    mov r3, r3, lsl #0x10
    mov r3, r3, asr #0x10
    str r3, [sp]
    ldrsh r3, [r2, #0x32]
    bl Actor_queryTile21
    cmp r0, #0
    ldrne r0, [r8]
    ldrneb r0, [r0, #0x14]
    cmpne r0, #0
    beq _L2098978
    ldrb r0, [sb, #0xd]
    tst r0, #1
    beq _L2098a30
    ldr r0, [r8, #4]
    ldrh r0, [r0, #0x36]
    tst r0, #0x80
    bne _L2098a30
_L2098978:
    ldrh r1, [sb, #0x14]
    ldr r0, [pc, #0x690]
    cmp r5, #2
    and r0, r1, r0
    strh r0, [sb, #0x14]
    mov r1, #0
    strloh r1, [r8, #0x30]
    strhsh r1, [r8, #0x32]
    strb r1, [sb, #5]
    ldr r0, [r8, #4]
    strh r1, [r0, #0x8c]
    ldr r0, [r8, #4]
    strh r1, [r0, #0x8e]
    ldr r0, [r8]
    ldrb r0, [r0, #2]
    cmp r0, #0
    beq _L20989cc
    and r0, r0, #0xf0
    cmp r0, #0x20
    addle sp, sp, #0x48
    ldmlefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20989cc:
    ldr r0, [r8, #0x10]
    ldrb r0, [r0, #0x14]
    cmp r0, #0xf
    ldrneb r0, [r8, #0x38]
    cmpne r0, #1
    addeq sp, sp, #0x48
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrb r0, [r8, #0x3a]
    cmp r0, #0
    beq _L2098a1c
    ldr r1, [r8, #4]
    ldrb r0, [r1, #0x14]
    cmp r0, #0
    addne sp, sp, #0x48
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r0, sb
    bl Actor_queryMode
    cmp r0, #0
    addne sp, sp, #0x48
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2098a1c:
    mov r0, sb
    ldmia r8, {r1, r2}
    bl func_02094d08
    add sp, sp, #0x48
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2098a30:
    add r5, r5, #1
    cmp r5, #4
    blo _L209874c
    b _L2098c9c
_L2098a40:
    ldrb r0, [r8, #0x38]
    cmp r0, #2
    bne _L2098c9c
    mov r6, #0
_L2098a50:
    ldrh r1, [sb, #0x14]
    mov r0, #0x10
    tst r1, r0, lsl r6
    beq _L2098b74
    add r0, sp, #0x38
    add r0, r0, r6, lsl #2
    ldrsh r4, [r0, #2]
    mov r1, r6, lsl #2
    add r0, sp, #0x38
    ldrsh r5, [r0, r1]
    add r11, r4, #3
    mov r0, r11, lsl #0x10
    mov r2, r0, asr #0x10
    ldr r0, [r8, #0x14]
    mov r1, r5
    dcd 0xfaffaca1          // blx .L_02083d18
    mov r7, r0
    sub r0, r7, #1
    cmp r0, #0x13
    blo _L2098acc
    cmp r7, #0x1d
    beq _L2098acc
    cmp r7, #0x1e
    blo _L2098ab8
    cmp r7, #0x1f
    bls _L2098acc
_L2098ab8:
    cmp r7, #0x16
    ldreq r0, [r8, #4]
    ldreqb r0, [r0, #0x1e]
    cmpeq r0, #0
    bne _L2098ae4
_L2098acc:
    ldr r0, [r8, #4]
    ldrb r0, [r0, #2]
    cmp r0, #0
    bne _L2098ae4
    cmp r7, #0xf
    bhs _L2098b50
_L2098ae4:
    ldr r2, [r8, #0x14]
    mov r0, sb
    ldrsh r3, [r2, #0x36]
    mov r1, r7
    add r3, r3, r4
    add r3, r3, #3
    mov r3, r3, lsl #0x10
    mov r3, r3, asr #0x10
    str r3, [sp]
    ldrsh r3, [r2, #0x32]
    add r3, r3, r5
    mov r3, r3, lsl #0x10
    mov r3, r3, asr #0x10
    bl Actor_queryTile21
    cmp r0, #0
    bne _L2098b50
    mov r0, r11, lsl #0x10
    str r5, [sp]
    mov r0, r0, asr #0x10
    str r0, [sp, #4]
    ldr r3, [r8, #0x14]
    mov r0, sb
    mov r1, r7
    mov r2, r6
    bl Actor_maskTest
    cmp r0, #0
    beq _L2098b74
_L2098b50:
    mov r0, #0x10
    mvn r0, r0, lsl r6
    ldrh r1, [sb, #0x14]
    mov r0, r0, lsl #0x10
    cmp r6, #2
    and r0, r1, r0, lsr #16
    strh r0, [sb, #0x14]
    strloh r10, [r8, #0x30]
    strhsh r10, [r8, #0x32]
_L2098b74:
    add r6, r6, #1
    cmp r6, #4
    blo _L2098a50
    ldr r1, [r8, #0x10]
    ldr r0, [pc, #0x484]
    ldrb r2, [r1, #0x2a]
    mov r4, #1
    mov r3, #0
    cmp r2, #6
    addls pc, pc, r2, lsl #2
    b _L2098c08
    b _L2098bbc
    b _L2098c08
    b _L2098bdc
    b _L2098c08
    b _L2098bbc
    b _L2098c08
    b _L2098bdc
_L2098bbc:
    ldrsh r1, [r8, #0x28]
    cmp r1, #0x20
    bge _L2098c08
    cmp r2, #0
    ldrsh r1, [r8, #0x26]
    bne _L2098bd8
    b _L2098c00
_L2098bd8:
    b _L2098bf4
_L2098bdc:
    ldrsh r1, [r8, #0x2a]
    cmp r1, #0x20
    bge _L2098c08
    cmp r2, #2
    ldrsh r1, [r8, #0x24]
    bne _L2098c00
_L2098bf4:
    cmp r1, #0
    movlt r3, r4
    b _L2098c08
_L2098c00:
    cmp r1, #0
    movgt r3, r4
_L2098c08:
    cmp r3, #0
    beq _L2098c68
    mov r1, #0xc
    strb r1, [sb, #0xa]
    ldrb r1, [r0, #2]
    ldrh r0, [sb, #0x14]
    strh r1, [sb, #0x24]
    ldr r1, [r8, #0x10]
    ldrb r1, [r1, #0x2a]
    strh r1, [sb, #0x26]
    ldrh r1, [r8, #0x1c]
    orr r0, r1, r0
    tst r0, #0xf0
    ldreq r0, [r8, #4]
    ldreqb r0, [r0, #0xb]
    cmpeq r0, #0
    bne _L2098c84
    ldr r1, [r8, #0x10]
    ldr r0, [r8, #0x14]
    ldrb r1, [r1, #0x2a]
    add r1, r1, #4
    and r1, r1, #7
    strb r1, [r0, #0x2a]
    b _L2098c84
_L2098c68:
    ldrb r0, [sb, #0xa]
    cmp r0, #0xc
    bne _L2098c84
    add r0, sb, #0x34
    mov r1, #0x12
    bl func_0209a480
    strb r4, [sb, #0xa]
_L2098c84:
    ldrsh r0, [r8, #0x30]
    cmp r0, #8
    ldrltsh r0, [r8, #0x32]
    cmplt r0, #8
    movlt r0, #0
    strlt r0, [sp, #0x18]
_L2098c9c:
    ldr r1, [r8]
    ldr r0, [pc, #0x368]
    ldrh r1, [r1, #0x36]
    ldr r4, [r0, #0x38]
    add r11, sp, #0x38
    tst r1, #0x1000
    ldrne r4, [r0, #0x3c]
    ldrh r0, [sb, #0x14]
    and r0, r0, #0xf0
    dcd 0xfaffae4e          // blx Rand_Spread
    cmp r0, #1
    bls _L2098d2c
    ldr r1, [r8, #4]
    ldrh r0, [r1, #0x36]
    tst r0, #0x40
    ldreqb r0, [r1, #0x26]
    cmpeq r0, #0
    bne _L2099050
    ldrsh r1, [r8, #0x30]
    ldrsh r0, [r8, #0x32]
    sub r0, r1, r0
    bl func_02029a44
    mov r0, r0, lsl #0x10
    cmp r4, r0, asr #16
    bge _L2099050
    ldrsh r1, [r8, #0x30]
    ldrsh r0, [r8, #0x32]
    cmp r1, r0
    ldrh r1, [sb, #0x14]
    ldrgt r0, [pc, #0x314]
    andgt r0, r1, r0
    strgth r0, [sb, #0x14]
    ldrle r0, [pc, #0x2fc]
    andle r0, r1, r0
    strleh r0, [sb, #0x14]
    b _L2099050
_L2098d2c:
    ldrh r0, [sb, #0x14]
    dcd 0xfaffae32          // blx Rand_Spread
    cmp r0, #0
    bne _L2099050
    ldrb r0, [r8, #0x3a]
    cmp r0, #0
    bne _L2098d54
    ldrb r0, [r8, #0x38]
    cmp r0, #0
    beq _L2098d6c
_L2098d54:
    ldrb r1, [r8, #0x38]
    cmp r1, #2
    bne _L2098fdc
    ldrb r0, [sb, #0xa]
    cmp r0, #0xc
    beq _L2098fdc
_L2098d6c:
    ldr r0, [sp, #0x10]
    and r0, r0, #0xf0
    str r0, [sp, #0xc]
    dcd 0xfaffae20          // blx Rand_Spread
    cmp r0, #1
    bne _L2098f8c
    ldr r0, [sp, #0x10]
    ldr r1, [r8, #0x10]
    tst r0, #0x30
    ldr r0, [r8, #0x14]
    beq _L2098db0
    ldrsh r1, [r1, #0x36]
    ldrsh r0, [r0, #0x36]
    mov r7, #3
    cmp r1, r0
    movlt r7, #2
    b _L2098dc4
_L2098db0:
    ldrsh r1, [r1, #0x32]
    ldrsh r0, [r0, #0x32]
    mov r7, #0
    cmp r1, r0
    movlt r7, #1
_L2098dc4:
    ldr r0, [sp, #0x1c]
    mov r10, #0
    mov r0, r0, lsl #1
    add r1, r0, #1
    str r0, [sp, #8]
    mov r0, r0, lsl #1
    ldrsh r0, [r11, r0]
    mov r1, r1, lsl #1
    str r0, [sp, #0x20]
    ldrsh r0, [r11, r1]
    str r0, [sp, #0x24]
_L2098df0:
    mov r4, r7, lsl #1
    add r0, r11, r4, lsl #1
    ldrsh r5, [r0, #2]
    mov r0, r4, lsl #1
    ldrsh r6, [r11, r0]
    add r0, r5, #3
    mov r0, r0, lsl #0x10
    mov r2, r0, asr #0x10
    ldr r0, [r8, #0x14]
    mov r1, r6
    dcd 0xfaffabbe          // blx .L_02083d18
    sub r1, r0, #1
    cmp r1, #0x13
    blo _L2098e54
    cmp r0, #0x1d
    beq _L2098e54
    cmp r0, #0x1e
    blo _L2098e40
    cmp r0, #0x1f
    bls _L2098e54
_L2098e40:
    cmp r0, #0x16
    ldreq r0, [r8, #4]
    ldreqb r0, [r0, #0x1e]
    cmpeq r0, #0
    bne _L2098e64
_L2098e54:
    ldr r0, [r8, #4]
    ldrb r0, [r0, #2]
    cmp r0, #0
    beq _L2098f7c
_L2098e64:
    ldr r0, [sp, #0x24]
    add r0, r5, r0
    mov r1, r0, lsl #1
    ldr r0, [sp, #0x20]
    add r2, r6, r0
    add r0, r1, #3
    mov r1, r2, lsl #0x11
    mov r2, r0, lsl #0x10
    ldr r0, [r8, #0x14]
    mov r1, r1, asr #0x10
    mov r2, r2, asr #0x10
    dcd 0xfaffaba0          // blx .L_02083d18
    sub r1, r0, #1
    cmp r1, #0x13
    blo _L2098ecc
    cmp r0, #0x1d
    beq _L2098ecc
    cmp r0, #0x1e
    blo _L2098eb8
    cmp r0, #0x1f
    bls _L2098ecc
_L2098eb8:
    cmp r0, #0x16
    ldreq r0, [r8, #4]
    ldreqb r0, [r0, #0x1e]
    cmpeq r0, #0
    bne _L2098edc
_L2098ecc:
    ldr r0, [r8, #4]
    ldrb r0, [r0, #2]
    cmp r0, #0
    beq _L2098f7c
_L2098edc:
    mov r5, #0x10
    mov r0, r5, lsl r7
    mov r1, r0, lsl #0x10
    ldrh r2, [sb, #0x14]
    mov r0, sb
    orr r1, r2, r1, lsr #16
    strh r1, [sb, #0x14]
    bl func_02099cec
    mov r0, #3
    strb r0, [sb, #0xa]
    mov r0, r7, lsl #1
    add r6, r0, #1
    ldr r0, [sp, #8]
    ldr r2, [sp, #8]
    add r3, r0, #1
    mov r10, r4, lsl #1
    add r0, sp, #0x38
    mov r7, r2, lsl #1
    mov r4, r6, lsl #1
    mov r2, r3, lsl #1
    ldr r1, [r8, #0x14]
    ldrsh r6, [r0, r7]
    ldrsh r10, [r0, r10]
    ldrsh r7, [r1, #0x32]
    ldrsh r3, [r0, r4]
    add r1, r10, r6
    add r1, r7, r1, lsl #1
    strh r1, [sb, #0x24]
    ldrsh r0, [r0, r2]
    ldr r1, [r8, #0x14]
    ldrsh r2, [r1, #0x36]
    add r0, r3, r0
    mov r1, #2
    add r2, r2, r0, lsl #1
    mov r0, #0x1e
    strh r2, [sb, #0x26]
    strh r1, [sb, #0x28]
    strh r0, [sb, #0x2a]
    strh r5, [r8, #0x30]
    b _L2098f8c
_L2098f7c:
    add r10, r10, #1
    cmp r10, #2
    eor r7, r7, #1
    blo _L2098df0
_L2098f8c:
    ldrh r0, [sb, #0x14]
    cmp r0, #0
    bne _L2099050
    ldr r0, [sp, #0xc]
    dcd 0xfaffad97          // blx Rand_Spread
    cmp r0, #0
    beq _L2099050
    ldrb r0, [r8, #0x38]
    cmp r0, #2
    bne _L2098fc0
    ldrb r0, [r8, #0x3a]
    cmp r0, #0
    bne _L2099050
_L2098fc0:
    mov r0, sb
    ldmia r8, {r1, r2}
    bl func_02094d08
    cmp r0, #0
    beq _L2099050
    add sp, sp, #0x48
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2098fdc:
    cmp r1, #0
    bne _L2099050
    ldrb r0, [sb, #0xa]
    cmp r0, #1
    bne _L209903c
    ldr r0, [r8, #4]
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    ldreq r1, [r8, #0x10]
    ldreq r0, [r8, #0x14]
    ldreqb r1, [r1, #0x2a]
    streqb r1, [r0, #0x2a]
    b _L2099050
    dcd REGW(0x211b298, 0x211b278, 0x211b358)
    dcd 0xff0f
    dcd 0xffef
    dcd 0xffdf
    dcd 0xffcf
    dcd 0xffbf
    dcd 0xff7f
    dcd 0xff3f
    dcd 0x803
    dcd 0xfffffe8a
    dcd REGW(0x20ddb24, 0x20ddb04, 0x20ddb40)
_L209903c:
    cmp r0, #0
    ldreqh r1, [sb, #0x14]
    ldreq r0, [sp, #0x10]
    orreq r0, r1, r0
    streqh r0, [sb, #0x14]
_L2099050:
    ldr r1, [r8, #4]
    add r5, sp, #0x38
    ldrb r0, [r1, #0x1e]
    mov r4, #0
    tst r0, #0x40
    bne _L2099080
    ldrh r0, [sb, #0x14]
    tst r0, #0x800
    beq _L20990dc
    ldrb r0, [r1, #0x1c]
    cmp r0, #8
    bne _L20990dc
_L2099080:
    ldr r1, [r8, #0x14]
    ldr r0, [pc, #-0x54]
    ldrb r1, [r1, #0x2a]
    ldrb r7, [r0]
    ldrb r6, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r2, [r0, #3]
    mov r1, r1, asr #1
    add r0, r1, #2
    and r0, r0, #3
    add r1, sp, #0x30
    strb r7, [sp, #0x30]
    strb r6, [sp, #0x31]
    strb r3, [sp, #0x32]
    strb r2, [sp, #0x33]
    ldrb r2, [r1, r0]
    ldrh r0, [r8, #0x18]
    tst r2, r0
    mvneq r0, r2
    ldreqh r1, [sb, #0x14]
    moveq r0, r0, lsl #0x10
    andeq r0, r1, r0, lsr #16
    streqh r0, [sb, #0x14]
_L20990dc:
    mov r11, #0x10
    mov r10, #0
_L20990e4:
    ldrh r0, [sb, #0x14]
    tst r0, r11, lsl r10
    beq _L2099144
    add r0, r5, r10, lsl #2
    ldrsh r0, [r0, #2]
    mov r1, r10, lsl #2
    ldrsh r7, [r5, r1]
    add r6, r0, #3
    mov r1, r6, lsl #0x10
    mov r2, r1, asr #0x10
    ldr r0, [r8, #0x14]
    mov r1, r7
    dcd 0xfaffaaff          // blx .L_02083d18
    mov r1, r6, lsl #0x10
    str r7, [sp]
    mov r1, r1, asr #0x10
    str r1, [sp, #4]
    mov r1, r0
    ldr r3, [r8, #0x14]
    mov r0, sb
    mov r2, r10
    bl Actor_maskTest
    cmp r0, #0
    strne r4, [sp, #0x18]
_L2099144:
    add r10, r10, #1
    cmp r10, #4
    blo _L20990e4
    ldrb r0, [r8, #0x38]
    cmp r0, #1
    bne _L2099174
    ldrh r0, [r8, #0x1c]
    tst r0, #1
    ldrneh r1, [sb, #0x14]
    ldrne r0, [pc, #-0x15c]
    andne r0, r1, r0
    strneh r0, [sb, #0x14]
_L2099174:
    ldr r1, [r8, #4]
    ldrh r0, [r1, #0x36]
    tst r0, #0x1000
    ldrneb r0, [sb, #0xa]
    cmpne r0, #5
    beq _L20991d8
    ldr r0, [r1, #0x90]
    ldrh r1, [sb, #0x14]
    ldrb r0, [r0, #0x2a]
    tst r0, #0xfb
    beq _L20991bc
    ldr r0, [pc, #-0x188]
    and r0, r1, r0
    strh r0, [sb, #0x14]
    ldrh r0, [sb, #0x14]
    tst r0, #0xc0
    orreq r0, r0, #0x80
    b _L20991d4
_L20991bc:
    ldr r0, [pc, #-0x198]
    and r0, r1, r0
    strh r0, [sb, #0x14]
    ldrh r0, [sb, #0x14]
    tst r0, #0x30
    orreq r0, r0, #0x10
_L20991d4:
    streqh r0, [sb, #0x14]
_L20991d8:
    ldr r2, [r8, #4]
    ldrb r0, [r2, #0x26]
    cmp r0, #0
    beq _L20992d8
    ldr r0, [pc, #-0x1e0]
    ldrh r2, [r8, #0x1c]
    ldrsh r1, [r0, #0x12]
    tst r2, #0xf0
    addeq r0, r1, #8
    moveq r0, r0, lsl #0x10
    moveq r1, r0, asr #0x10
    tst r2, #1
    bne _L2099228
    ldrsh r0, [r8, #0x30]
    cmp r0, r1
    ldrltsh r0, [r8, #0x32]
    cmplt r0, r1
    ldrgeh r0, [sb, #0x14]
    orrge r0, r0, #1
    strgeh r0, [sb, #0x14]
_L2099228:
    ldr r2, [r8, #4]
    mov r1, #0
    ldrb r0, [r2, #0x12]
    cmp r0, #0x5c
    bgt _L2099260
    bge _L2099284
    cmp r0, #0x58
    bgt _L209929c
    cmp r0, #0x54
    blt _L209929c
    beq _L209926c
    cmp r0, #0x58
    beq _L2099278
    b _L209929c
_L2099260:
    cmp r0, #0x60
    beq _L2099290
    b _L209929c
_L209926c:
    ldrh r0, [sb, #0x14]
    tst r0, #0x20
    b _L2099298
_L2099278:
    ldrh r0, [sb, #0x14]
    tst r0, #0x10
    b _L2099298
_L2099284:
    ldrh r0, [sb, #0x14]
    tst r0, #0x80
    b _L2099298
_L2099290:
    ldrh r0, [sb, #0x14]
    tst r0, #0x40
_L2099298:
    movne r1, #1
_L209929c:
    cmp r1, #0
    addeq sp, sp, #0x48
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrb r0, [r8, #0x3a]
    cmp r0, #0
    addne sp, sp, #0x48
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r1, [r8]
    mov r0, sb
    bl func_02094d08
    cmp r0, #0
    add sp, sp, #0x48
    strneh r4, [sb, #0x14]
    strneb r4, [sb, #5]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20992d8:
    ldr r0, [pc, #0x144]
    ldrh r1, [r8, #0x18]
    ldrb r5, [r0]
    ldrb r4, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r0, [r0, #3]
    strb r5, [sp, #0x2c]
    strb r3, [sp, #0x2e]
    strb r4, [sp, #0x2d]
    strb r0, [sp, #0x2f]
    ands r3, r1, #0xf0
    movne r0, #0
    bne _L2099324
    ldrb r1, [r2, #0x3e]
    ldr r0, [pc, #-0x308]
    mov r1, r1, lsl #0x1a
    ldrsh r0, [r0, #0x1a]
    mov r1, r1, lsr #0x1e
    mul r0, r1, r0
_L2099324:
    ldrsh r1, [r8, #0x30]
    ldrsh r4, [r8, #0x32]
    mov r5, r0, lsl #0x10
    mov r0, #0
    cmp r1, r4
    movlt r1, r4
    ldrb r4, [sb, #0xa]
    cmp r4, #0
    bne _L2099350
    cmp r3, #0
    movne r0, #1
_L2099350:
    ldrb r6, [r2, #0x12]
    cmp r6, #0x6c
    bne _L209937c
    ldrb r6, [r8, #0x3a]
    cmp r6, #0
    beq _L209937c
    cmp r4, #0
    bne _L2099378
    cmp r3, #0
    bne _L209937c
_L2099378:
    mov r0, #0
_L209937c:
    ldrh r3, [r2, #0x36]
    tst r3, #0x40
    movne r3, #0
    strne r3, [sp, #0x18]
    cmp r4, #0xf
    moveq r3, #1
    streq r3, [sp, #0x18]
    ldr r3, [pc, #-0x390]
    ldrsh r3, [r3, #0xc]
    add r3, r3, r5, asr #16
    cmp r1, r3
    ldrgt r0, [pc, #-0x3a0]
    ldrgtsh r3, [r0, #0xe]
    movgt r0, #1
    addgt r3, r3, r5, asr #16
    cmpgt r1, r3
    movgt r0, #2
    cmp r4, #1
    ldreqb r3, [r8, #0x38]
    cmpeq r3, #0
    bne _L20993f4
    ldr r4, [r8, #0x10]
    ldr r3, [r8, #0x14]
    ldr r4, [r4, #0xc]
    ldr r3, [r3, #0xc]
    cmp r4, r3
    cmple r1, #0x20
    bge _L20993f4
    cmp r0, #1
    movhi r0, #1
_L20993f4:
    ldr r1, [sp, #0x18]
    ldrb r3, [r2, #0x3e]
    cmp r0, r1
    movhi r0, r1
    add r1, sp, #0x2c
    ldrb r0, [r1, r0]
    bic r1, r3, #0xc0
    mov r0, r0, lsl #0x1e
    orr r0, r1, r0, lsr #24
    strb r0, [r2, #0x3e]
    add sp, sp, #0x48
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    dcd REGW(0x20ddb2c, 0x20ddb0c, 0x20ddb48)
}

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
