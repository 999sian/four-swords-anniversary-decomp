extern "C" void* state_handlers_02115510[];
extern "C" void* state_handlers_02115558[];
extern "C" void* state_handlers_02115580[];
extern "C" void* state_handlers_02115588[];
extern "C" void* state_handlers_02115594[];
#include "region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct SwitchSeqActor {
    /* 0x00 */ u8  pad00[0x0A];
    /* 0x0A */ u8  variant;          // +0x0A: variant selector for state_handlers_02115580
    /* 0x0B */ u8  pad0B[9];
    /* 0x14 */ u8  state;            // +0x14: primary state machine index
    /* 0x15 */ u8  pad15[2];
    /* 0x17 */ u8  timer;            // +0x17: 20-frame step timeout countdown (0x14)
    /* 0x18 */ u8  bitOffset;        // +0x18: current bit-pair offset (2, 4, 6)
    /* 0x19 */ u8  pad19[0x33];
    /* 0x4C */ SwitchSeqActor* peer; // +0x4C: paired child/controller entity
    /* 0x50 */ u8  pad50[2];
    /* 0x52 */ u8  roomSlot;         // +0x52: room/area index into g_02134954
    /* 0x53 */ u8  pad53[0x0D];
    /* 0x60 */ u16 tileCoords[12];   // +0x60: 12 packed 6-bit (Y<<6 | X) tile coordinates
};

typedef void (*SwitchStateHandler)(void*);

extern "C" void func_02059410(void* self);
extern "C" void func_0205942c(SwitchSeqActor* this_);
extern "C" void func_020594a4(void* self);
extern "C" void func_020594c0(SwitchSeqActor* this_);
extern "C" void func_020594e0(SwitchSeqActor* this_);
extern "C" void func_0205952c(SwitchSeqActor* this_);
extern "C" void func_0205956c(SwitchSeqActor* this_);
extern "C" void func_020595e4(SwitchSeqActor* this_);
extern "C" void func_0205965c(void* self);
extern "C" void func_02059678(void* self);
extern "C" void func_02059694(SwitchSeqActor* this_);
extern "C" void func_02059730(SwitchSeqActor* this_);
extern "C" void func_02059804(SwitchSeqActor* this_);
extern "C" void func_0205982c(void* self);

extern "C" void a5_sound(int);
extern "C" void func_02059ae8(SwitchSeqActor*);
extern "C" void Ent_Free(SwitchSeqActor*);
extern "C" int Bits_AllClear(u32, int, int);
extern "C" int Bits_AnySet(u32, int, int);
extern "C" void* func_0204be28(SwitchSeqActor*, int, int);
extern "C" void func_02059a28(SwitchSeqActor*);
extern "C" u32 g_02134954[];
extern "C" u16 data_0213492c[][2];
extern "C" u16 data_020d8918[];

// rom: 0x2059410 func_02059410
#define EXTERN_C_DECL extern "C"

extern "C" void func_02059410(void* self)
{
    ((SwitchStateHandler*)state_handlers_02115510)[((SwitchSeqActor*)self)->state](self);
}

// rom: 0x205942c func_0205942c
extern "C" void func_0205942c(SwitchSeqActor* this_)
{
    if (--this_->timer == 0) {
        this_->state = 0;
        a5_sound(0x40);
        return;
    }
    if (Bits_AllClear(g_02134954[this_->roomSlot], 9, 3) == 0)
        return;
    g_02134954[this_->roomSlot] |= 0x1000;
    a5_sound(0x10);
    Ent_Free(this_);
}

// rom: 0x20594a4 func_020594a4
extern "C" void func_020594a4(void* self)
{
    ((SwitchStateHandler*)state_handlers_02115558)[((SwitchSeqActor*)self)->state](self);
}

// rom: 0x20594c0 func_020594c0
extern "C" void func_020594c0(SwitchSeqActor* this_)
{
    this_->timer = 0x14;
    this_->bitOffset = 2;
    this_->state++;
}

// rom: 0x20594e0 func_020594e0
extern "C" void func_020594e0(SwitchSeqActor* this_)
{
    if (this_->timer != 0) {
        this_->timer--;
        return;
    }
    if (Bits_AllClear(g_02134954[this_->roomSlot], 0, 2) != 0)
        this_->state++;
}

// rom: 0x205952c func_0205952c
extern "C" void func_0205952c(SwitchSeqActor* this_)
{
    if (Bits_AnySet(g_02134954[this_->roomSlot], this_->bitOffset, 2) != 0) {
        this_->timer = 0x14;
        this_->state++;
    }
}

// rom: 0x205956c func_0205956c
extern "C" void func_0205956c(SwitchSeqActor* this_)
{
    if (--this_->timer == 0) {
        this_->state = 0;
        a5_sound(0x40);
        return;
    }
    if (Bits_AllClear(g_02134954[this_->roomSlot], this_->bitOffset, 2) == 0)
        return;
    this_->state++;
    this_->bitOffset += 2;
    a5_sound(8);
}

// rom: 0x20595e4 func_020595e4
extern "C" void func_020595e4(SwitchSeqActor* this_)
{
    if (--this_->timer == 0) {
        this_->state = 0;
        a5_sound(0x40);
        return;
    }
    if (Bits_AllClear(g_02134954[this_->roomSlot], 8, 2) == 0)
        return;
    g_02134954[this_->roomSlot] |= 0x400;
    a5_sound(0x10);
    Ent_Free(this_);
}

// rom: 0x205965c func_0205965c
extern "C" void func_0205965c(void* self)
{
    ((SwitchStateHandler*)state_handlers_02115580)[((SwitchSeqActor*)self)->variant](self);
}

// rom: 0x2059678 func_02059678
extern "C" void func_02059678(void* self)
{
    ((SwitchStateHandler*)state_handlers_02115588)[((SwitchSeqActor*)self)->state](self);
}

// rom: 0x2059694 func_02059694
extern "C" void func_02059694(SwitchSeqActor* this_)
{
    for (u8 i = 0; i < 12; i++) {
        this_->tileCoords[i] = (u16)((((data_0213492c[this_->roomSlot][1] + data_020d8918[i * 2 + 1]) >> 4) * 64)
                                     | ((data_0213492c[this_->roomSlot][0] + data_020d8918[i * 2]) >> 4));
    }
    SwitchSeqActor* o = (SwitchSeqActor*)func_0204be28(this_, 1, 0);
    if (o) {
        this_->peer = o;
        o->peer = this_;
    }
    this_->state++;
}

// rom: 0x2059730 func_02059730
extern "C" void func_02059730(SwitchSeqActor* this_)
{
    u8 slot = this_->roomSlot;
    u32 v = g_02134954[slot];
    if ((v & 0x14) == 0x14) {
        Ent_Free(this_);
        return;
    }
    if (v & 8) {
        if (!(v & 0x10)) {
            g_02134954[slot] |= 0x10;
        } else if (!(v & 0x20)) {
            g_02134954[slot] |= 0x20;
        } else if (!(v & 0x40)) {
            g_02134954[slot] |= 0x40;
            Ent_Free(this_);
            return;
        }
        g_02134954[this_->roomSlot] &= ~8;
    }
    if ((v & 3) != 3)
        return;
    g_02134954[this_->roomSlot] &= ~4;
    func_02059ae8(this_);
    func_02059a28(this_);
    this_->peer->state = 1;
    this_->state++;
}

// rom: 0x2059804 func_02059804
extern "C" void func_02059804(SwitchSeqActor* this_)
{
    if ((g_02134954[this_->roomSlot] & 3) != 3)
        this_->state--;
}

// rom: 0x205982c func_0205982c
extern "C" void func_0205982c(void* self)
{
    ((SwitchStateHandler*)state_handlers_02115594)[((SwitchSeqActor*)self)->state](self);
}
