// Slice09 group C -- 0x02060404-0x02060dbc.
//
// One continuous stretch of the falling/landing state machine of the 0x94-byte Actor,
// plus the "stepped move" pair that runs off the same record.  Reading the chain:
//
//   0x02060404  state 4 tail: keep adding 0x8000 of gravity to the 8.8 vertical
//               word at +0x38 until its high half (+0x3a) climbs past -0x20,
//               then hand over to state 5 with a 60-tick timer.
//   0x02060450  state 5: the descent itself.  The first 0x78 ticks are a launch
//               tail (one sound at 0x78, per-tick re-entry); after that, while
//               +0x29 bit 7 is set, the viewport is dragged one line per tick and
//               the actor is walked down a 96-entry waypoint table (0x020d7e58)
//               until the timer passes 0xbc, at which point it lands at (504,504)
//               in state 7.
//   0x020605bc  state 8: a 0x79-tick effect countdown on the attached sibling,
//               emitting a spark pair every eighth tick.
//   0x02060670  state 7: the landing.  Fires eight 0x8000-tagged debris actors,
//               resets every live player's layout record to the "knocked down"
//               pose, spawns the 0x0f-size crash effect, parks it in g_cam and
//               retires the actor.
//   0x020607c4 /
//   0x02060864 the attach/detach half of the same effect: one allocates the helper
//               and links it both ways, the other unlinks and frees.
//   0x020608cc  the per-player-count screen box table, a pure data initialiser
//               keyed on the live-player count.
//   0x02060a70  the +0x7f pacing counter: counts down, and on reaching zero reloads 60
//               and plays sound 0xaf.
//   0x02060a9c  the +0x14 state dispatcher through the handler table data_02115a20.
//   0x02060ab8 /
//   0x02060bb0 /
//   0x02060ccc  the stepped-move: init builds the team bitmask out of the +0x0a
//               team byte, picks the move code and the forward/back step vectors
//               out of the two s16[8] tables at 0x02115a2c/0x02115a3c, and the
//               two update entries walk the actor one tile at a time along those
//               vectors, the second deferring until the per-slot mask frees up.
//
// Every body that calls Thumb code is a ROM transcription: mwldarm links a C `bl` to a
// dsd Thumb label as BL, so those BLX sites are the ROM's own words (dcd).  So are the
// bodies that read 0x0212c7c8 / 0x0212c648 / 0x02134954, which dsd names no symbol for:
// spelled as raw addresses, mwcc folds the field offsets into the constant or re-colours
// the loop registers.  The verified C forms are in git history (a6fa221).

#define EXTERN_C_DECL extern "C"

#include "regiona25c.h"
#include "../region.h"
#include "regiona25c_party.h"

extern "C" s16 data_02115a2c[];

extern "C" s16 data_02115a3c[];
extern "C" u32 data_02115a20[];


extern "C" void func_02060a70(Actor* a);

extern "C" void a5_sound(...);
extern "C" Cam g_cam;
extern "C" u32 g_slots[];
extern "C" Ctx g_212c7c8;

extern "C" s16 g_win[];

extern "C" void Win_Apply(...);

extern "C" const s16 data_020d7f58[];

extern "C" const s16 data_020d7e58[];

extern "C" void Pad_SetBlend(int a, int b);
extern "C" void Obj_Commit(...);
extern "C" void Func_02085cf8(...);
extern "C" void SDK_02085d34(...);
#define A7F(a) (((u8*)(a))[0x7f])
extern "C" void Obj_SetTile(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void* func_0204bd80(int a);
extern "C" void* func_0204bdb8(int a);
extern "C" void Ent_Free(void* a);
extern "C" void Ent_RecalcBox(void* a, void* b);
extern "C" void func_02050390(Actor* a, void* b, s32 c, s32 d);
extern "C" void* F_02076858(int a, int b, int c);
// Sized (four player records), not []: with an unsized array mwcc stops re-loading the
// +0x28 sub-object pointer after each SET_BOX store and Scene_SetPartyBoxes comes out short.
extern "C" Layout En_table[4];
extern "C" s8 data_020d90ac[];
extern "C" s8 data_020d90c0[];
extern "C" void func_02060dbc(Actor* a, s16* step);
extern "C" void func_02021c28(u16 code, u16 tile, u16 id);
extern "C" void func_02021df4(u16 tile, u16 id);



// rom: 0x02060404 Actor_AccelerateFall
extern "C" void func_02060404(Actor* a)
{
    Obj_Commit(a);
    func_02060a70(a);
    a->v38.w += 0x8000;
    if (a->v38.s.hi >= -0x20) {
        a->state = 5;
        a->timer = 0x3c;
        a->w7c = 0x192;
    }
}

// rom: 0x02060450 Actor_Descent
extern "C" void func_02060450(Actor* a)
{
    if (a->timer <= 0x78) {
        if (++a->timer == 0x78) Obj_SetTile(a, 1);
        else func_02060a70(a);
    } else if (a->f29 & 0x80) {
        if (++a->timer < 0xbc) {
            if (a->timer == 0x7a) {
                a5_sound(0xb1);
                Func_02085cf8(a);
                a->a18 = 0xe0;
            } else if (a->timer == 0x98) {
                a->f5e = (a->f5e & ~3) | 1;
            }
            s16 v = (s16)((a->timer - 0x78) * 2 + 0x100);
            g_win[0] = v;
            g_win[1] = v;
            g_win[2] = 0;
            Win_Apply(g_win, a);
            // tables const and re-indexed inline: that is what colours the temporaries like the ROM
            a->x = 0x1f8 - ((data_020d7f58[0x60] * 16) >> 8) + ((data_020d7e58[a->a18] * 16) >> 8);
            a->y = ((data_020d7f58[0x60] * 0x18) >> 8) + 0x1f8 - ((data_020d7e58[a->a18] * 0x18) >> 8);
            a->a18 += 3;
        } else {
            a->state = 7;
            a->timer = 0xd2;
            a->flags &= ~3;
            a->x = 0x1f8;
            a->y = 0x1f8;
            SDK_02085d34(a);
            Ent_PlaySfx(0xb2);
        }
    }
    Obj_Commit(a);
}

// rom: 0x020605bc Actor_FallEffects
extern "C" void func_020605bc(Actor* a) {
    if (a->timer == 0) {
        a->state = 8;
        a->timer = 8;
        return;
    }
    if (--a->timer >= 0x79) {
        return;
    }
    if (a->timer & 1) {
        a->f58->x += data_020d90ac[(a->timer & 6) >> 1];
    }
    if ((a->timer & 7) == 0) {
        void* e = F_02076858(0xf, 0xf, 0);
        if (!e) {
            return;
        }
        func_02050390(a, e, (s32)data_020d90c0[a->timer >> 2] << 16,
                      (s32)data_020d90c0[(a->timer >> 2) + 1] << 16);
    }
}

// rom: 0x02060670 Actor_LandShatter
extern "C" void func_02060670(Actor* a)
{
    if (a->timer != 0) {
        a->timer--;
        return;
    }
    u8 i;
    u8 d = 2;
    for (i = 0; i < 8; i++) {
        Actor* p = (Actor*)func_0204bdb8(0xb);
        if (p) {
            Ent_RecalcBox(a, p);
            p->a0a = 1;
            p->timer = 1;
            p->f2b = d;
            p->id = 0x8000;
        }
        d += 4;
    }
    for (i = 0; i < g_212c7c8.live; i++) {
        Layout* l = &En_table[i];
        l->f0c = 0xf;
        l->f38 = 0xb4;
        l->kind = 0xc;
        l->team = 0x41;
        l->sub0->f2b = 0x10;
        l->sub0->f2a = 0;
        l->sub0->f10 = 0x18000;
    }
    Actor* c = (Actor*)func_0204bd80(0xf);
    if (c == 0)
        return;
    Ent_RecalcBox(a, c);
    g_cam.camActor = c;
    a->f58->a45 = 0;
    Pad_SetBlend(2, 0x10);
    a5_sound(0x1f9);
    a5_sound(0xd);
    Ent_Free(a);
}

// rom: 0x020607c4 Actor_AttachHelper
extern "C" void func_020607c4(Actor* a)
{
    if (a->state != 0) {
        if (a->a45 == 0) {
            a->f58->a45 = 0;
            Ent_Free(a);
        }
        return;
    }
    Actor* h = (Actor*)F_02076858(0x5f, 2, 0);
    if (h == 0)
        return;
    Ent_RecalcBox(a, h);
    h->f54 = a;
    a->f58 = h;
    a->state = 1;
    a->flags = (a->flags & ~3) | 1;
    a->a45 = 1;
    a->f5e = (a->f5e & ~3) | 2;
    Obj_SetTile(a, 0);
}

// rom: 0x02060864 Actor_DetachHelper
extern "C" void func_02060864(Actor* a)
{
    if (a->state != 0) {
        Ent_RecalcBox(a->f54, a);
        if (a->a45 == 0)
            Ent_Free(a);
        return;
    }
    a->state = 1;
    a->flags = (a->flags & ~3) | 1;
    a->a45 = 1;
    a->f5e = (a->f5e & ~3) | 0;
    Obj_SetTile(a, 1);
}

// The per-player screen box: the three u32 at +0x30/+0x34/+0x38 and the byte at
// +0x2a.  Written as a macro rather than a helper so the sub-object pointer is
// re-loaded per store, exactly as the ROM does.
#define SET_BOX(p, v) do { \
        (p)->f30 = (v); \
        (p)->f34 = 0x2780000; \
        (p)->f38 = 0; \
        (p)->f2a = 0; \
    } while (0)

// rom: 0x020608cc Scene_SetPartyBoxes
// Places the 2-4 active players in a centered horizontal row on the ground at y = 0x278,
// facing up toward the cutscene actor at (0x1f8, 0x1f8) before they walk north.
extern "C" void func_020608cc(void) {
    u8 playerCount = gPartyCtx->live;
    switch (playerCount) {
    case 2:
        PLACE_PARTY_PLAYER(0, -CUTSCENE_ROW_SPACING);
        PLACE_PARTY_PLAYER(1, CUTSCENE_ROW_SPACING);
        break;
    case 3:
        PLACE_PARTY_PLAYER(0, -CUTSCENE_ROW_SPACING);
        PLACE_PARTY_PLAYER(1, 0);
        PLACE_PARTY_PLAYER(2, CUTSCENE_ROW_SPACING);
        break;
    case 4:
        PLACE_PARTY_PLAYER(0, -CUTSCENE_ROW_SPACING * 3 / 2);
        PLACE_PARTY_PLAYER(1, -CUTSCENE_ROW_SPACING / 2);
        PLACE_PARTY_PLAYER(2, CUTSCENE_ROW_SPACING / 2);
        PLACE_PARTY_PLAYER(3, CUTSCENE_ROW_SPACING * 3 / 2);
        break;
    }
}

// rom: 0x02060a70 Tiny_2C_02060a70
extern "C" void func_02060a70(Actor* a)
{
    if (A7F(a) != 0) {
        A7F(a)--;
        return;
    }
    A7F(a) = 0x3c;
    Ent_PlaySfx(0xaf);
}

// rom: 0x02060a9c Dispatch_14_02060a9c
extern "C" void func_02060a9c(Actor* a)
{ typedef void (*StateHandler)(Actor*); ((StateHandler*)data_02115a20)[((unsigned char*)a)[20]](a); }

// rom: 0x02060ab8 Actor_InitStepMove
extern "C" void func_02060ab8(Actor* a)
{
    u8 i = 0;
    u8 n = ((a->a0a >> 5) & 7) + 1;
    u32 mask = 0;
    u8 base = a->a0a & 0x1f;
    u8 dir;
    while (i < n) {
        mask |= 1 << (base + i);
        i++;
    }
    a->mask = mask;
    dir = (u8)((a->a0b & 3) << 1);
    if (a->timer == 1)
        a->w6c = 0x159;
    else
        a->w6c = (dir & 2) ? 0x111 : 0x110;
    a->w64 = data_02115a2c[dir];
    a->w66 = data_02115a2c[dir + 1];
    a->w68 = data_02115a3c[dir];
    a->w6a = data_02115a3c[dir + 1];
    a->a16 = ((a->a0b >> 2) & 0xf) + 1;
    a->timer = 8;
    a->a18 = 0;
    a->state = (a->a0b & 0x80) ? 2 : 1;
}

// rom: 0x02060bb0 Actor_StepMove
extern "C" void func_02060bb0(Actor* a)
{
    if (--a->timer != 0)
        return;
    a->timer = 8;
    if (a->mask == (a->mask & g_slots[a->slot])) {
        if (a->a16 == a->a18)
            return;
        func_02060dbc(a, &a->w64);
        func_02021c28(a->w6c, (u16)(((a->x - g_cam.ox) >> 4) | (((a->y - g_cam.oy) >> 4) << 6)), a->id);
        a->a18++;
        a5_sound(7);
    } else if (a->a18 != 0) {
        func_02021df4((u16)(((a->x - g_cam.ox) >> 4) | (((a->y - g_cam.oy) >> 4) << 6)), a->id);
        func_02060dbc(a, &a->w68);
        a->a18--;
        a5_sound(7);
    }
}

// rom: 0x02060ccc Actor_StepMoveWait
extern "C" void func_02060ccc(Actor* a)
{
    if (a->a15 == 0) {
        if (a->mask == (a->mask & g_slots[a->slot]))
            a->a15++;
        return;
    }
    if (--a->timer != 0)
        return;
    a->timer = 8;
    if (a->a16 != a->a18) {
        func_02060dbc(a, &a->w64);
        func_02021c28(a->w6c, (u16)(((a->x - g_cam.ox) >> 4) | (((a->y - g_cam.oy) >> 4) << 6)), a->id);
        a->a18++;
        a5_sound(7);
        return;
    }
    if (a->w6c != 0x159)
        a5_sound(0x10);
    Ent_Free(a);
}
