// R10 slice, 0x0207EXXX band: the small per-record helpers around the 0x94-byte actor record.
#include "r10_ent.h"

extern "C" const s8 data_020dcb94[4];
extern "C" const s8 data_020dce54[32];
extern "C" const s16 data_020d7e58[64];
extern "C" const s8 data_020dccbc[8];
extern "C" const u16 data_020dcccc[4];
extern "C" const s8 data_020dccb8[4];
extern "C" u8 data_020dccc4[8];
extern "C" const u16 data_02117ba8[];

extern "C" void func_0207f31c(R10Rec*);
extern "C" void func_0207ea54(R10Rec*);
extern "C" void func_02050390(R10Rec*, R10Rec*, int, int);
extern "C" void Obj_SetTile(R10Rec*, int);
extern "C" void Obj_Commit(R10Rec*);
extern "C" void Ent_PlaySfx(int);
extern "C" void Ent_Free(R10Rec*);
extern "C" void Ent_RecalcBox(R10Rec*, R10Rec*);
extern "C" R10Rec* F_02076858(int, int, int);
extern "C" void L_0208b644(R10Rec*);
extern "C" void L_0208af0c(R10Rec*);
void En_moveBySpeed(R10Rec* o);











void En_stepTo(R10Rec* o);
void En_snapTo(R10Rec* o);


