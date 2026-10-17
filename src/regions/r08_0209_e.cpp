// Band worker R8.R8Bucket3 - 0x02099428..0x0209b5a4.
//
// Two clusters: the link/rules objects (Link_Check .. Link_Swap) and the solver/gfx records
// (Rec_Set .. Txt_Clear).  Record layouts copied from the shapes that already compile in
// src/regions/a1_rules.h and src/regions/s14_solver.h / s14_gfx.h, re-declared here under an
// r08e_ prefix so no two files in this band can collide.
#include "r08_0209.h"

// ===========================================================================================
// cluster 1: the link/rule objects

struct r08e_Node {
    u8    pad00[4];
    r08e_Node* f04;
    u8    f08;
    u8    f09;
    u8    f0a;
    u8    f0b;
    u8    pad0c[8];
    u8    f14;
    u8    f15;
    u8    pad16[0x14];
    u8    f2a;
    u8    pad2b[1];
    s16   f2c;
    s16   f2e;
    u8    pad30[2];
    s16   x;
    u8    pad34[2];
    s16   y;
    u8    pad38[0x18];
    u16   f50;
    u8    pad52[0x39];
    u8    f8b;
};

struct r08e_Mid {
    u8    pad00[0x28];
    r08e_Node* f28;
};

struct r08e_Ent {
    u8    pad00[2];
    u8    f02;
    u8    pad03[4];
    u8    f07;
    u16   f08;
    u8    pad0a[1];
    u8    f0b;
    u8    f0c;
    s8    f0d;
    u8    pad0e[4];
    u8    f12;
    u8    pad13[1];
    u8    f14;
    u8    pad15[3];
    u8    f18;
    u8    pad19[5];
    u8    f1e;
    u8    pad1f[1];
    u8    f20;
    u8    pad21[3];
    u16   f24;
    u8    f26;
    u8    pad27[1];
    r08e_Node* f28;
    u8    pad2c[9];
    u8    f35;
    u16   f36;
    u8    pad38[5];
    u8    f3d;
    u8    f3e;
    u8    pad3f[6];
    u8    f45;
    u8    pad46[0x45];
    u8    f8b;
    u16   f8c;
    u16   f8e;
    u32   f90;
};

struct r08e_Rule {
    u8    f00;
    u8    f01;
    u8    f02;
    u8    f03;
    u8    f04;
    u8    f05;
    u8    f06;
    u8    f07;
    u8    f08;
    u8    f09;
    u8    f0a;
    u8    f0b;
    u8    f0c;
    u8    pad0d[2];
    u8    f0f;
    u8    f10;
    u8    f11;
    u8    f12;
    u8    pad13[1];
    s16   f14;
    u8    pad16[4];
    s16   f1a;
    u8    pad1c[4];
    u16   f20;
    u8    pad22[2];
    s16   f24;
    s16   f26;
    s16   f28;
    s16   f2a;
    s16   f2c;
    s16   f2e;
    u32   f30;
    u8    f34[0xc14];
    u8    pad_c48[0x43];
    u8    f8b;
};

struct r08e_Link {
    r08e_Ent*  a;
    r08e_Ent*  b;
    void*      c;
    void*      d;
    r08e_Node* pa;
    r08e_Node* pb;
    u16   s18;
    u16   s1a;
    u16   s1c;
    u16   s1e;
    s16   s20;
    s16   s22;
    s16   dx;
    s16   dy;
    s16   ddx;
    s16   ddy;
    s16   s2c;
    s16   s2e;
    s16   s30;
    s16   s32;
    s16   s34;
    s16   s36;
    u8    h38;
    u8    h39;
    u8    h3a;
    u8    h3b;
    u8    h3c;
};

extern "C" u8   data_0212caf0[0x80];
extern "C" u8   data_0212cb60[0x80];
extern "C" u8   data_0212c5bc[0x20];
extern "C" s32  func_02029a44(s32 x);
extern "C" void func_02076fe0(int id);
extern "C" void func_0209694(r08e_Rule* p);
extern "C" void r08e_Link_Post(r08e_Rule* p);
extern "C" void r08e_Link_Cancel(r08e_Rule* p);
extern "C" void r08e_Solver_Adj(void* s);


// rom: 0x020996a8 Rule_AutoTarget
void r08e_Rule_AutoTarget(r08e_Rule* p, u32 unused, r08e_Mid* owner) {
    if (p->f01 != 0) {
        return;
    }
    r08e_Node* cell = p->f00 != 0 ? owner->f28 : ((r08e_Mid*)owner->f28)->f28;
    u8 flags = p->f07;
    s32 v = (s32)(((s8)cell->f2a >> 1) + 1);
    v = ((v % 3) + 3) % 3;
    p->f07 = (u8)(flags | 4);
    p->f01 = (u8)(v + 1);
    p->f02 = 1;
    r08e_Link_Post(p);
}



// rom: 0x02099ed8 Link_Swap
void r08e_Link_Swap(r08e_Link* p) {
    s16 dx = p->dx;
    s16 dy = p->dy;
    r08e_Ent* a = p->a;
    r08e_Ent* b = p->b;
    void* c = p->c;
    void* d = p->d;
    p->a = b;
    p->b = a;
    p->c = d;
    p->d = c;
    p->pa = p->a->f28;
    p->pb = p->b->f28;
    p->dx = (s16)-dx;
    p->dy = (s16)-dy;
    p->a->f8b = (u8)((p->a->f8b & ~3) | (p->b->f8b & 3));
    p->b->f8b = (u8)((p->b->f8b & ~3) | (p->a->f8b & 3));
}

// ===========================================================================================
// cluster 2: the solver records and the gfx helpers

struct r08e_Pt {
    s32 x;
    s32 y;
    s32 z;
};

struct r08e_SolverRec {
    u16 f00;
    u16 f02;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
};

struct r08e_RecV {
    u8  pad0[8];
    s32 x;
    s32 y;
    u8  pad1[4];
    s32 ax;
    s32 ay;
};

struct r08e_Solver {
    u8   f00;
    u8   f01;
    u8   f02;
    u8   f03;
    r08e_SolverRec recs[128];
    s32  f04;
    s32  f08;
    s32  f0c;
};

extern "C" s32  func_02012bc0(r08e_Pt* a, r08e_Pt* b);
extern "C" s32  r08e_Solver_Step(void* s, void* a, void* b, u32 c, s32 d, s32 e, s16 f, s16 g);

// rom: 0x02099fd8 Rec_Set
void r08e_Rec_Set(r08e_SolverRec* p, u32* a, u32* b, s32 v, s32 w, s32 x, s32 y) {
    p->f04 = *a;
    p->f08 = *b;
    p->f00 = (u16)v;
    p->f0c = w;
    p->f10 = x;
    p->f14 = y;
}

// rom: 0x0209a2e0 Solver_Step1
s32 r08e_Solver_Step1(r08e_Solver* s, u32* a, u32* b, s16 d, s16 e, s16 f, s16 g) {
    return r08e_Solver_Step(s, (void*)((u8*)a + 48), (void*)((u8*)a + 52), (u32)b, d, e, f, g);
}

// rom: 0x0209a480 Solver_Walk
void r08e_Solver_Walk(r08e_Solver* s, s32 limit) {
    s->f03 = s->f00;
    u32 start = s->f01;
    if (start == s->f00) {
        r08e_Solver_Adj(s);
        return;
    }
    s->f04 = 0;
    s32 i = start;
    do {
        r08e_RecV* p = (r08e_RecV*)((u8*)s + 24 * i);
        s32 nx = (i + 127) % 128 & 0xFF;
        r08e_Pt bpt;
        bpt.x = 0; bpt.y = 0; bpt.z = 0;
        bpt.x = p->x / 16 - p->ax * 16;
        bpt.y = p->y / 16 - p->ay * 16;
        s32 n = nx;
        r08e_RecV* q = (r08e_RecV*)((u8*)s + 24 * n);
        r08e_Pt apt;
        apt.x = 0; apt.y = 0; apt.z = 0;
        apt.x = q->x / 16;
        apt.y = q->y / 16;
        s->f04 += func_02012bc0(&bpt, &apt);
        i = n;
        if (s->f04 >= limit * 4096) {
            break;
        }
    } while (i != s->f00);
    s->f00 = (u8)i;
}

// rom: 0x0209b508 Txt_Fill
void r08e_Txt_Fill(u16* p, s32 a, s32 b, s32 n, s32 rows, s32 col) {
    for (s32 r = 0; r < rows; r++) {
        s32 base = a + (b + r) * 32;
        for (s32 c = r; c < n; c++) {
            s32 i = base + c;
            p[i] = (u16)((p[i] & ~0xF000) | ((col & 0xF) << 12));
        }
    }
}

// rom: 0x0209b570 Txt_Clear
void r08e_Txt_Clear(u16* p, s32 a, s32 b) {
    s32 i = a + b * 32;
    s32 j = a + (b + 1) * 32;
    u16* x = p + i;
    u16* y = p + j;
    x[0] = 0;
    y[0] = 0;
    x[1] = 0;
    y[1] = 0;
}
