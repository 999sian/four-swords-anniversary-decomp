// Slice 0x02032FD8-0x02037CB4 - the movement / pathing half of the 0x02030A14 object family.
// Same 0x94-byte `Actor` record as docs/decomp/a12_actor.md; see a13_actor.h.
//
// The slice opens with the "walk along a waypoint row" driver.  `+0x70` points at a table of
// 8-byte rows; a row is `u16 dir|flags | u16 step | u16 pad | u32 f0c`, and `+0x74` is the
// fallback row used when the first one holds the terminator 0xFFFF.  Bits 2-7 of the first
// u16 select one of eight step directions, and `+0x78` / `+0x7A` are the moving target.
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"
#include "../region.h"

extern "C" void MM06_SlotInitAll(...);

extern "C" s32 func_0203432c(Actor* self);

extern "C" u8 En_dirtyByte[];
extern "C" void data_020d0efa(...);
extern "C" s32 func_02034508(Actor* self);
extern "C" void GetGlobalContext(...);

extern "C" u8 En_slotA[];
extern "C" void func_020266f8(...);
extern "C" void func_02049f38(...);
extern "C" s32 _Z11Game_IsBusyv(void);

extern "C" void data_020d1004(...);
extern "C" void L_02084a7c(...);
extern "C" void Ent_Free(...);

extern "C" void func_0204fd40(...);
extern "C" void data_020d0ff0(...);
extern "C" void Thumb_020849f4(...);
extern "C" void data_020d101c(...);

extern "C" void data_020d1050(...);
extern "C" const s8 data_020d0eba[];

extern "C" void Obj_Commit(...);
extern "C" u8 data_020d0ef2[];

extern "C" u32 Rand32(void);
extern "C" void Obj_SetTile(...);

// the slice's own cross-file entry points (defined in the a13_p*.cpp units)
EXTERN_C_DECL void  F_02033174(Actor* self);   // 0x02033174  Actor_StepRow
EXTERN_C_DECL s32   F_02034124(Actor* self);   // 0x02034124
EXTERN_C_DECL s32   F_0203432c(Actor* self);   // 0x0203432C
EXTERN_C_DECL s32   F_02034508(Actor* self);   // 0x02034508

// rom: 0x02032fd8 Actor_SnapTarget2
void Actor_SnapTarget2(Actor* self) {
    F_0204fd40(self);
    s32 ty = self->f78.t.ty;
    if (ty < self->f34.s.y) return;
    s32 tx = self->f78.t.tx;
    if (tx > self->f30.s.x) return;
    self->f30.s.x = tx;
    self->f34.s.y = ty;
    F_02033174(self);
}

// rom: 0x02033018 F_02033018
void F_02033018(Actor* self) {
    F_0204fd40(self);
    s32 tx = self->f78.t.tx;
    if (tx > self->f30.s.x) return;
    self->f30.s.x = tx;
    F_02033174(self);
}

// rom: 0x02033044 Actor_SnapTarget3
void Actor_SnapTarget3(Actor* self) {
    F_0204fd40(self);
    s32 ty = self->f78.t.ty;
    if (ty <= self->f34.s.y) {
        s32 tx = self->f78.t.tx;
        if (tx <= self->f30.s.x) {
            self->f30.s.x = tx;
            self->f34.s.y = ty;
            F_02033174(self);
        }
    }
}

// rom: 0x02033080 F_02033080
void F_02033080(Actor* self) {
    F_0204fd40(self);
    s32 ty = self->f78.t.ty;
    if (ty > self->f34.s.y) return;
    self->f34.s.y = ty;
    F_02033174(self);
}

// rom: 0x020330ac Actor_SnapTarget4
void Actor_SnapTarget4(Actor* self) {
    F_0204fd40(self);
    s32 ty = self->f78.t.ty;
    if (ty > self->f34.s.y) return;
    s32 tx = self->f78.t.tx;
    if (tx < self->f30.s.x) return;
    self->f30.s.x = tx;
    self->f34.s.y = ty;
    F_02033174(self);
}

// rom: 0x020330ec F_020330ec
void F_020330ec(Actor* self) {
    F_0204fd40(self);
    s32 tx = self->f78.t.tx;
    if (tx < self->f30.s.x) return;
    self->f30.s.x = tx;
    F_02033174(self);
}

// rom: 0x02033118 Actor_SnapTarget5
void Actor_SnapTarget5(Actor* self) {
    F_0204fd40(self);
    s32 ty = self->f78.t.ty;
    if (ty >= self->f34.s.y) {
        s32 tx = self->f78.t.tx;
        if (tx >= self->f30.s.x) {
            self->f30.s.x = tx;
            self->f34.s.y = ty;
            F_02033174(self);
        }
    }
}

// The waypoint row is read at +0, +2 and +4.  a13_actor.h models the slot as a union of
// several views, so the three halfwords the ROM actually touches are stated here.
struct StepRow { u16 h0, h2, h4; };

// rom: 0x02033154 F_02033154
void F_02033154(Actor* self) {
    self->f17 = self->f17 - 1;
    if (self->f17 == 0) F_02033174(self);
}

// rom: 0x02033174 Actor_StepRow
void F_02033174(Actor* self) {   // Actor_StepRow
    if (*(u16*)self->f70.p == 0xFFFF) self->f70.p = self->f74.p;
    StepRow* row = (StepRow*)self->f70.p;
    // `row->h0` is read at each use rather than bound to a local: bound to a `u16`, mwcc
    // allocates it to r2 and the whole `(u8)w / w>>2 / (u8)t / dir / f15` group lands in the
    // wrong registers (7 words); read inline it picks ip and the row is byte-exact.
    if (row->h0 & 0x8000) {
        self->f15 = 8;
        self->f17 = (u8)row->h2;
    } else {
        s32 d = (s32)(row->h0 & 0xFF);
        s32 t = d >> 2;
        self->f28.s.dir = (u8)row->h0;
        self->f15 = (u8)t;
        // The eight direction arms fall through in PAIRS, laid out 1/0, 3/2, 5/4, 7/6.
        // That fallthrough is what produces the ROM's four shared two-instruction blocks
        // and the four single-instruction entries into their tails.
        switch (t & 0xFF) {
        case 1: self->f78.t.tx = self->f30.s.x + row->h2;
        case 0: self->f78.t.ty = self->f34.s.y - row->h2; break;
        case 3: self->f78.t.ty = self->f34.s.y + row->h2;
        case 2: self->f78.t.tx = self->f30.s.x + row->h2; break;
        case 5: self->f78.t.tx = self->f30.s.x - row->h2;
        case 4: self->f78.t.ty = self->f34.s.y + row->h2; break;
        case 7: self->f78.t.ty = self->f34.s.y - row->h2;
        case 6: self->f78.t.tx = self->f30.s.x - row->h2; break;
        }
        if (row->h4) self->f0c.w = row->h4;
    }
    self->f70.p = (void*)((u8*)self->f70.p + 8);
}

// rom: 0x02033290 Actor_MarkOwnerKind6
void Actor_MarkOwnerKind6(Actor* self)
{
    u8 f;
    L_02084a7c(self, data_020d1004);
    f = self->f41;
    if (!(f & 0x80)) return;
    if ((f & 0x7f) != 0x10) return;
    En_dirtyByte[self->owner->phase * 0x94] = 6;
    En_slotA[self->owner->phase * 0x94] = 1;
}

// rom: 0x020332f8 F_020332f8
void F_020332f8(Actor* self)
{ typedef void (*StateHandler)(Actor*); ((StateHandler*)data_020d0ff0)[((unsigned char*)self)[10]](self); }

// rom: 0x02033314 F_02033314
void F_02033314(Actor* self) {
    Thumb_020849f4(self, data_020d1004);
}

// rom: 0x02033328 Actor_RunPhase
void Actor_RunPhase(Actor* self) {
    ((ActorFn*)data_020d1050)[self->f14](self);
    F_02085980(self);
    if (self->f28.s.flag29 & 1) {
        self->f28.s.flag29 = 0;
        self->f28.s.b28 = self->f28.s.b28 + (Rand32() & 0x38);
    }
}

// rom: 0x02033378 Actor_BecomeLeader
void Actor_BecomeLeader(Actor* self) {
    MM06_SlotInitAll(self);
    if (F_02034124(self) == 0) return;
    self->f14 = 1;
    self->f17 = 30;
    self->f1c = (self->f1c & ~3) | 1;
    self->cb = (void*)data_020d0efa;
    self->f6a = 1;
    self->f5e = self->f5e & ~3;
    Obj_SetTile(self, 0);
    g_0212c648 = self;
    func_020266f8();
}

// rom: 0x020333f0 Actor_LeaveRoom
void Actor_LeaveRoom(Actor* self) {
    F_020547ec(self);
    if (self->f7c.s.b7d != 7) return;
    self->f17 = self->f17 - 1;
    if (self->f17 != 0) return;
    self->f14 = 2;
    self->f17 = 180;
    self->f6e = 1200;
    F_02076fe0(412, 1200, 180, 2);
    F_0208da4c();
    if (F_0208de54()) {
        g_0212c648 = g_0212ced8[g_0212c504[0]].f00.p;
    } else {
        u8 i = F_02093b5c()[0];
        g_0212c648 = g_0212ced8[i].f00.p;
    }
    F_02026720();
}

// rom: 0x020334a4 Actor_TickLane
void Actor_TickLane(Actor* self) {
    if (self->f7c.b == 0) {
        if (self->f17 != 0) {
            self->f17 = self->f17 - 1;
            if (self->f17 == 90) Obj_SetTile(self, 0x1d);
            return;
        }
        if (g_0212c7c8[6] != 1) {
            if (func_0203432c(self) == 0) return;
            self->f14 = 3;
            self->f17 = 60;
            self->f34.w = self->f34.w + 1;
            self->f6e = 3600;
            *(u32*)REGW(0x21348b4, 0x2134894, 0x2134974) = 0;
        } else {
            if (func_02034508(self) == 0) return;
            self->f14 = 5;
            self->f34.w = self->f34.w + 1;
            self->f6e = 1200;
        }
        return;
    }
    self->f6e = self->f6e - 1;
    if (self->f6e != 0) return;
    self->f6e = 1200;
    F_02049f38(1011, 1200);
}

// rom: 0x02033594 Actor_EnterLane3
void Actor_EnterLane3(Actor* self) {
    if (self->f7c.s.b7d == 3) {
        self->f14 = 4;
        self->f17 = 180;
    }
}

// rom: 0x020335b0 Actor_TickLaneB
void Actor_TickLaneB(Actor* self) {
    if (self->f7c.b == 0) {
        if (self->f17 != 0) {
            self->f17 = self->f17 - 1;
            if (self->f17 == 90) Obj_SetTile(self, 0x1d);
            return;
        }
        if (func_02034508(self) == 0) return;
        self->f14 = 5;
        self->f34.w = self->f34.w + 1;
        self->f6e = 1200;
        return;
    }
    self->f6e = self->f6e - 1;
    if (self->f6e != 0) return;
    self->f6e = 3600;
    if (*(u32*)REGW(0x21348b4, 0x2134894, 0x2134974) == 0) {
        F_02049f38(0x3f5);
        return;
    }
    GetGlobalContext();
    if (_Z11Game_IsBusyv()) F_02049f38(0x3f4);
}

// rom: 0x0203367c F_0203367c
void F_0203367c(Actor* self) { if (((const u8*)self)[0x7d] == 1) self->f14 = 6; }

// rom: 0x02033690 Actor_EnterLane7
void Actor_EnterLane7(Actor* self) {
    if (self->f7c.b == 0) {
        self->f14 = 7;
        self->f17 = 150;
        return;
    }
    self->f6e = self->f6e - 1;
    if (self->f6e != 0) return;
    self->f6e = 3600;
    F_02049f38(1014, 3600);
}

// rom: 0x020336e0 Actor_TickSubTimer
void Actor_TickSubTimer(Actor* self) {
    self->f17 = self->f17 - 1;
    if (self->f17 == 0) {
        self->f45 = 0;
        self->f3c = self->f3c & 0x7F;
    }
}

// rom: 0x02033708 F_02033708
void F_02033708(Actor* self) {
    u8 s = self->f14;
    if (s != 0 && ((Actor*)self->f7c.p)->f45 == 0) {
        Ent_Free(self);
        return;
    }
    ((ActorFn*)data_020d101c)[s](self);
}

// rom: 0x02033744 Actor_SwitchLane
void Actor_SwitchLane(Actor* self)
{
    self->f14 = 1;
    self->f17 = 0x20;
    self->f1c = (self->f1c & ~3u) | 1;
    self->f0c.w = 0x80;
    self->f28.s.dir = (u8)(((self->f74.s.b75 ^ 1) << 4) + 8);
    self->f30.s.x = self->f30.s.x + data_020d0eba[self->f74.s.b75];
    self->f1a = 1;
    self->cb = (void*)data_020d0ef2;
    self->f5e = (u8)(self->f5e & ~3);
    if (g_021348b8[self->f74.s.b75]) g_021348b8[self->f74.s.b75] = 0;
    Obj_SetTile(self, (u8)(self->f74.s.b75 + 1));
}

// rom: 0x020337e4 Actor_TickLaneC
void Actor_TickLaneC(Actor* self) {
    if (!(g_020cf9b8[((Actor*)self->f7c.p)->f7c.s.b7e] &
          (u16)self->parent->f7c.s.b7d)) return;
    F_0204fd40(self);
    self->f17 = self->f17 - 1;
    if (self->f17 == 0) {
        self->f14 = 3;
        self->f0c.w = 32;
        self->f70.h = self->f30.s.x;
        self->f70.s.b73 = 0;
        self->f70.s.b72 = 0;
    }
    if (g_021348b8[self->f74.s.b75]) g_021348b8[self->f74.s.b75] = 0;
}
