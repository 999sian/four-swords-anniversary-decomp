// Fresh functions in 0x02070000-0x02080000 that no ledger claimed (wave 5, range 4).
#define EXTERN_C_DECL extern "C"

#include "w5_r4.h"

extern "C" void Obj_SetTile(...);

extern "C" {
void func_0204be88(W5Rec*);          // 0x0204BE88 Ent_Free
void func_02076930(W5Rec*);          // 0x02076930
void func_02076904(W5Rec*);          // 0x02076904
void func_02085980(W5Rec*);          // 0x02085980 (thumb) Obj_Commit
void func_020859e0(W5Rec*, u8);      // 0x020859E0 (thumb) Obj_SetTile
void func_02085a60(W5Rec*);          // 0x02085A60 (thumb)
void func_02085f80(u32);             // 0x02085F80 (thumb) Ent_PlaySfx
void func_0207c92c(W5Rec*);          // 0x0207C92C
void func_0207f3f0(W5Rec*);          // 0x0207F3F0
void func_0207f830(W5Rec*);          // 0x0207F830
void func_0208ae78(W5Rec*);          // 0x0208AE78 (thumb)
void func_0208af0c(W5Rec*);          // 0x0208AF0C (thumb)
void func_0208b628(W5Rec*);          // 0x0208B628 (thumb)
int func_0208b644(W5Rec*);           // 0x0208B644 (thumb)
int func_0208b668(W5Rec*);           // 0x0208B668 (thumb)

extern u8 data_020dc968[];           // 0x020DC968
extern s8 data_020dce54[];           // 0x020DCE54
extern s16 data_020d7e58[];          // 0x020D7E58
extern s8 data_020dce74[];           // 0x020DCE74
extern s8 data_020dce3c[];           // 0x020DCE3C
extern u8 data_020dcf50[];           // 0x020DCF50
extern u8 data_020dcf58[];           // 0x020DCF58
extern s16 data_020dcf18[];          // 0x020DCF18
extern u8 data_020dcec2[];           // 0x020DCEC2
extern void (*data_020dcfd4[])(W5Rec*); // 0x020DCFD4
}

extern "C" {
void W5_f010(W5Rec* o);
void W5_f37c(W5Rec* o, u8 n);
void W5_f180(W5Rec* o);
void W5_f290(W5Rec* o);
}

// rom: 0x0207c834 W5_c834
extern "C" void W5_c834(W5Rec* o)
{
    o->f14 = o->f14 + 1;
    o->f3A = o->f3A - 2;
    o->f2E = 2;
    o->f23 = 0;
    o->f1C = (((o->f1C & ~3u) | 1u) & ~0x30u) | 0x10u;
    o->f48 = data_020dc968;
    func_020859e0(o, o->v.f2B >> 4);
}

// rom: 0x0207c898 W5_c898
extern "C" void W5_c898(W5Rec* o)
{
    func_02085980(o);
    func_0208b668(o);
    if (o->f2C != 0) {
        if (o->f2C == 0xffff) {
            func_0204be88(o);
        } else {
            func_02085a60(o);
            func_0207c92c(o);
            func_0208af0c(o);
        }
    } else {
        func_0208af0c(o);
    }
}

// rom: 0x0207cd40 W5_cd40
extern "C" void W5_cd40(W5Rec* o)
{
    func_02085980(o);
    func_0208b628(o);
    if (o->f2C == 0)
        return;
    o->f17 = o->f17 - 1;
    if (o->f2C != 0xffff && o->f17 != 0)
        return;
    func_02076904(o);
    func_0204be88(o);
}















