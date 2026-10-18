#include "../region.h"
// Slice 05, band b5: 0x02045418..0x02046130 (arm9).
// The tail of the scene/room subsystem: the scroll ramp, the 9-step room state
// machine, the collision/quadrant scan, and the pad feedback probes.
// See s05_obj.h for the per-object layout this range agrees on.
//
// Carved unit 0x02045418-0x02045b74 plus .data 0x020f29e4-0x020f29f0 (dsd/arm9/delinks.txt),
// defined in ROM order and exported under the dsd/arm9/symbols.txt names.
//
// Most bodies are ROM transcriptions.  Their C spellings matched function by function, but they
// address RAM blocks dsd gives no symbol (the literal pools hold bare addresses with no
// relocation), and mwcc folds and re-derives constant addresses (0x0212c75c becomes
// 0x0212c5ac + 0x1b0, field offsets merge into the pool word) where the ROM, built against real
// symbols, kept one pool word per block.  Scene_ShuffleOrder also needs the remainder of the
// signed divide dsd names a5_alloc.  Scene_ReadRecord (C) ends in a call to `.L_0208ae78`, a
// Thumb entry inside Sprite_Flush, reached through the odd lcf alias L_0208ae78.  Rand32 is
// Thumb code whose dsd symbol carries no Thumb bit, so the linker would leave a plain `bl` to
// it ARM: that call is the ROM's raw blx word.
//
// RAM blocks (layouts as the bodies use them):
//   0x021349c0  scene: +0 step counter, +1 room state, +4 u16 countdown, +0x24 flags (bit 0 gates the ramp)
//   0x02134d30  object bank: +4/+5/+6 mode triple; +0x0c lead, +0x20/+0x34/+0x48 the spawned row
//   0x0212ceb0  En_table: 0x94-byte slot records, +0x28 the object parked in the slot
//   0x0212c5ac  transition block: +0 "a transition is running", +0xc signed countdown
//   0x0212c648 / 0x0212c75c  the scroll pair: s16 read at +0x22, u16 written at +0x30/+0x24
//   0x020d382c  16-byte spawn records (u16[8]); first half-word 0xffff indirects via 0x020d3738
//   0x0212c4dc  per-scene byte counter;  0x02134954 flag word (|= 0x10);  0x0212c540 +2 == 1
//               enables the partner flag;  0x0212c7c8 [0] live count, [0x53] cleared
#include "s05_obj.h"

EXTERN_C_DECL void  func_02015b10(...);
EXTERN_C_DECL int   Msg_Select(...);          // 0x02027ec4
EXTERN_C_DECL void  Pad_SetBlend(...);        // 0x0204625c
EXTERN_C_DECL void  Ent_Free(...);            // 0x0204be88
EXTERN_C_DECL void  Ent_RecalcBox(...);       // 0x0205031c
EXTERN_C_DECL void  Scroll_SetTarget(...);    // 0x0205069c
EXTERN_C_DECL void  func_02050910(...);
EXTERN_C_DECL void  MM06_SortInsert(...);     // 0x02055f18
EXTERN_C_DECL int   Mode6_ByteAt(...);        // 0x0205610c
EXTERN_C_DECL u8*   F_02076858(...);          // 0x02076858
EXTERN_C_DECL void  a5_sound(...);            // 0x02076fe0
EXTERN_C_DECL void  En_setKindFlags(...);     // 0x020725d0
EXTERN_C_DECL int   F_02081088(...);          // 0x02081088
EXTERN_C_DECL u32   Rand32(...);              // 0x0208455c (Thumb xorshift)
EXTERN_C_DECL void  _Z16Screen9_SpinBackv(...);  // 0x020ae280 Screen9_SpinBack()
EXTERN_C_DECL void  a5_alloc(...);            // 0x0200d948 signed divide (r0 quotient, r1 remainder)
EXTERN_C_DECL void  func_0202a60c(...);
EXTERN_C_DECL void  func_02082c54(...);
EXTERN_C_DECL void  func_02049c54(...);
EXTERN_C_DECL void  func_0204bb9c(...);
EXTERN_C_DECL void  func_0204bbb8(...);
EXTERN_C_DECL void  func_02082ee0(...);
EXTERN_C_DECL void  func_020827a8(...);
struct S05PartnerObj {
    /* 0x00 */ u8             pad00[9];
    /* 0x09 */ u8             sub;         // +0x09  subtype / spawn group
    /* 0x0A */ u8             pad0a;
    /* 0x0B */ u8             subFlags;    // +0x0B  bit 7: partner mode active
    /* 0x0C */ u8             pad0c[0x0A];
    /* 0x16 */ u8             initTimer;   // +0x16  inherited follower timer
    /* 0x17 */ u8             timer;       // +0x17  active countdown timer
    /* 0x18 */ u8             pad18[0x29];
    /* 0x41 */ u8             flags41;     // +0x41  subtype behavior flags
    /* 0x42 */ u8             pad42[0x16];
    /* 0x58 */ S05PartnerObj* parent;      // +0x58  linked parent entity
    /* 0x5C */ u8             pad5c[0x0E];
    /* 0x6A */ u8             partnerSlot; // +0x6A  partner ID (bit 7 = already spawned)
};

struct S05EnSlot {
    /* 0x00 */ u8   pad00[0x28];
    /* 0x28 */ Obj* obj;                   // +0x28  entity parked in slot
    /* 0x2C */ u8   pad2c[0x68];
};

struct S05Bank {
    /* 0x00 */ u8   pad0[4];
    /* 0x04 */ u8   m4, m5, m6;            // +0x04..+0x06  mode triple
    /* 0x07 */ u8   pad7[5];
    /* 0x0C */ Obj* lead;                  // +0x0C  lead room object
    /* 0x10 */ u8   pad10[0x10];
    /* 0x20 */ Obj* r20;                   // +0x20  spawned row object 0
    /* 0x24 */ u8   pad24[0x10];
    /* 0x34 */ Obj* r34;                   // +0x34  spawned row object 1
    /* 0x38 */ u8   pad38[0x10];
    /* 0x48 */ Obj* r48;                   // +0x48  spawned row object 2
};

struct S05Scene {
    /* 0x00 */ u8  step;                   // +0x00  step counter
    /* 0x01 */ u8  state;                  // +0x01  room state machine index
    /* 0x02 */ u8  pad2[2];
    /* 0x04 */ u16 timer;                  // +0x04  frame countdown
    /* 0x06 */ u8  pad6[0x1E];
    /* 0x24 */ u32 flags24;                // +0x24  bit 0 gates scroll ramp
};

struct S05Trans {
    /* 0x00 */ u8  running;                // +0x00  non-zero while transition runs
    /* 0x01 */ u8  pad1[0x0B];
    /* 0x0C */ s32 countdown;              // +0x0C  signed transition countdown
};

struct S05ScrollBlock {
    /* 0x00 */ u8  pad00[0x22];
    /* 0x22 */ s16 rampPos;                // +0x22  scroll ramp position
};

struct S05BgShadow {
    /* 0x00 */ u8  pad00[0x24];
    /* 0x24 */ u16 bgOffset24;             // +0x24  mirrored BG scroll offset
    /* 0x26 */ u8  pad26[0x0A];
    /* 0x30 */ u16 bgOffset30;             // +0x30  primary BG scroll offset
};

struct S05StageState {
    /* 0x00 */ u8 liveCount;               // +0x00  active player count
    /* 0x01 */ u8 pad01[0x52];
    /* 0x53 */ u8 selectedIdx;             // +0x53  selected order slot
};

struct S05PartnerConfig {
    /* 0x00 */ u16 pad00;
    /* 0x02 */ u16 mode;                   // +0x02  partner mode (1 = enabled)
};

EXTERN_C_DECL S05EnSlot        En_table[];
EXTERN_C_DECL char             data_020d382c[];
EXTERN_C_DECL char             data_020d3738[];
EXTERN_C_DECL void             func_020457a8(void);
EXTERN_C_DECL S05Trans         g_0212c5ac;
EXTERN_C_DECL S05Bank          g_02134d30;
EXTERN_C_DECL S05Scene         data_021349c0;
EXTERN_C_DECL S05ScrollBlock   data_0212c648;
EXTERN_C_DECL S05BgShadow      g_212c75c;
EXTERN_C_DECL u8               g_021355a0[];
EXTERN_C_DECL u8               data_02135840[];
EXTERN_C_DECL u8               g_0216fd04[];
EXTERN_C_DECL u8               data_0212c4dc[];
EXTERN_C_DECL u32              g_02134954;
EXTERN_C_DECL void             L_0208ae78(u8*);   // thumb, LCF alias
struct S05Sel { u32 lo : 6; u32 sel : 2; u32 mid : 8; u32 nibA : 4; u32 nibB : 4; u32 hi : 8; };
EXTERN_C_DECL S05PartnerConfig data_0212c540;

// Descriptive function symbol aliases
#define Scene_ScrollRamp    func_02045418
#define Scene_RoomState     func_020454a8
#define Scene_SpawnRow      func_020457a8
#define Scene_RebuildLayers func_0204581c
#define Scene_ShuffleOrder  func_02045874
#define Scene_ReadRecord    func_020458f8
#define Dir_HighNibbleOrFF  func_02045a8c
#define Dir_ToQuadrantOrFF  func_02045aa0
#define Scene_AttachPartner func_02045ac0
// .data 0x020f29e4: the three scroll targets {x, y} Scene_SpawnRow hands to Scroll_SetTarget
// (dsd splits them as data_020f29e4/e8/ec; one array keeps mwcc from reordering them).
struct SceneScrollTarget { s16 x, y; };
typedef char SceneScrollTarget_size_check[(sizeof(SceneScrollTarget) == 4) ? 1 : -1];
EXTERN_C_DECL SceneScrollTarget data_020f29e4[3] = {
    { 100, 100 }, { -20, 292 }, { 256, 332 }
};

// rom: 0x02045418 func_02045418
// Scene_ScrollRamp: unless a transition runs and while scene flag bit 0 is set, park the lead
// object's row at 0 and step the scroll pair's +0x22 toward 0x7b (mirroring it into the second
// block's +0x30/+0x24); at 0x7b advance the scene step, reset the state and wait 0x5a frames.
EXTERN_C_DECL void Scene_ScrollRamp(void)
{
    if (g_0212c5ac.running != 0)
        return;
    if (!(data_021349c0.flags24 & 1))
        return;
    g_02134d30.lead->row = 0;
    if (data_0212c648.rampPos < 0x7b) {
        data_0212c648.rampPos = data_0212c648.rampPos + 1;
        g_212c75c.bgOffset30 = data_0212c648.rampPos;
        g_212c75c.bgOffset24 = g_212c75c.bgOffset30;
        return;
    }
    data_021349c0.step++;
    data_021349c0.state = 0;
    data_021349c0.timer = 0x5a;
}

// rom: 0x020454a8 func_020454a8
// Scene_RoomState: the 9-state room sequence, each state counting the scene's +4 timer down
// before acting (row poses for the lead and slot objects, the bank mode triple, the row spawn,
// transitions with Pad_SetBlend, the 0x800b01a0 cue, and finally clearing the three work
// buffers, restarting the scroll and bumping the per-scene counter).
EXTERN_C_DECL void Scene_RoomState(void)
{
    switch (data_021349c0.state) {
    case 0:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        data_021349c0.state++;
        data_021349c0.timer = 0xc;
        g_02134d30.lead->row = 6;
        return;
    case 1:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        data_021349c0.state++;
        data_021349c0.timer = 0x78;
        En_table->obj->row = 2;
        return;
    case 2:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        g_02134d30.m4 = 2;
        data_021349c0.state++;
        data_021349c0.timer = 0x1e;
        g_02134d30.m5 = 0x80;
        g_02134d30.m6 = 0x10;
        g_02134d30.lead->row = 4;
        g_02134d30.lead->facing = 0x80;
        return;
    case 3:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        data_021349c0.state++;
        data_021349c0.timer = 0xb4;
        En_table->obj->row = 4;
        En_setKindFlags(0, 0x40, 0);
        return;
    case 4:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        data_021349c0.state++;
        data_021349c0.timer = 0x28;
        Scene_SpawnRow();
        return;
    case 5:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        data_021349c0.state++;
        data_021349c0.timer = 0x28;
        g_0212c5ac.countdown = -0x100001;
        func_02050910();
        Pad_SetBlend(1, 2);
        g_02134954 |= 0x10;
        return;
    case 6:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        data_021349c0.state++;
        data_021349c0.timer = 0x78;
        F_02076858(0x5a, 5, 0);
        a5_sound(0x800b01a0);
        return;
    case 7:
        data_021349c0.timer--;
        if (data_021349c0.timer == 0) {
            data_021349c0.state++;
            data_021349c0.timer = 0x12c;
        }
        return;
    case 8:
        data_021349c0.timer--;
        if (data_021349c0.timer != 0)
            return;
        func_02015b10(0, g_021355a0, 0x280);
        func_02015b10(0, data_02135840, 0x160);
        func_02015b10(0, g_0216fd04, 0x400);
        g_0212c5ac.countdown = -1;
        func_02050910();
        Pad_SetBlend(1, 2);
        _Z16Screen9_SpinBackv();
        data_021349c0.state = 0;
        data_021349c0.step = 0;
        data_0212c4dc[0]++;
        return;
    }
}

// rom: 0x020457a8 func_020457a8
// Scene_SpawnRow: scroll the bank's three row objects to their .data targets over 0x78 frames,
// mark each active, and play cue 0x201.
EXTERN_C_DECL void Scene_SpawnRow(void)
{
    S05Bank* b = &g_02134d30;
    Scroll_SetTarget(b->r20, &data_020f29e4[0], 0x78);
    b->r20->state = 1;
    Scroll_SetTarget(b->r34, &data_020f29e4[1], 0x78);
    b->r34->state = 1;
    Scroll_SetTarget(b->r48, &data_020f29e4[2], 0x78);
    b->r48->state = 1;
    a5_sound(0x201);
}

// rom: 0x0204581c func_0204581c
// Unless a transition is running: reset the display, clear the backdrop colour and the first
// half-word of 0x021355a0, and rebuild the scene's layers.
EXTERN_C_DECL void Scene_RebuildLayers(void)
{
    if (g_0212c5ac.running != 0) return;
    func_0202a60c();
    *(volatile u16*)0x05000000 = 0;
    *(u16*)g_021355a0 = 0;
    func_02082c54(0);
    func_02049c54();
    func_0204bb9c();
    func_0204bbb8();
    func_02082ee0(6);
    func_020827a8(5);
}

// rom: 0x02045874 func_02045874
// Scene_ShuffleOrder: pick 1..16 from Rand32, register it, step an index that many times modulo
// the live count (0x0212c7c8[0]), then on until Mode6_ByteAt(index) is 0; clear [0x53].
EXTERN_C_DECL void Scene_ShuffleOrder(void)
{
    u32 r = (Rand32() & 0xf) + 1;
    u8 n = r;
    u8 idx = 0;
    MM06_SortInsert(r);
    for (n--; n != 0; n--) {
        idx = (idx + 1) % g_count_0212c7c8;
    }
    do {
        idx = (idx + 1) % g_count_0212c7c8;
    } while (Mode6_ByteAt(idx) != 0);
    ((S05StageState*)&g_count_0212c7c8)->selectedIdx = 0;
}

// The object fields Scene_ReadRecord (0x020458f8) fills from a 16-byte spawn record.
struct S05Spawn {
    u8  pad00[9];
    u8  sub;        // +0x09 record row
    u8  idx;        // +0x0a row inside an indirect table
    u8  pad0b;
    s32 facing;     // +0x0c
    u8  pad10[9];
    u8  read;       // +0x19 bit 0: record already read
    u8  pad1a;
    u8  b1b;        // +0x1b
    u32 lo : 6;     // +0x1c
    u32 sel : 2;
    u32 mid : 8;
    u32 nib16 : 4;
    u32 nib20 : 4;
    u32 hi : 8;
    u8  b20;        // +0x20
    u8  pad21[2];
    u8  b23;        // +0x23
    u8  pad24[0x18];
    u8  b3c;        // +0x3c
    u8  pad3d[2];
    u8  b3f;        // +0x3f
    u8  b40;        // +0x40
    u8  pad41[3];
    u8  b44;        // +0x44
    u8  b45;        // +0x45
    u8  b46;        // +0x46
    u8  pad47[0x15];
    u16 h5c;        // +0x5c
};
// rom: 0x020458f8 func_020458f8
// Scene_ReadRecord: unless already read (+0x19 bit 0), load the object's 16-byte spawn record
// (subtype +0x09 row of 0x020d382c, indirected through 0x020d3738 by +0x0a when its first
// half-word is 0xffff) into the object's selector/nibble bit-fields, flags and facing.
EXTERN_C_DECL u32 Scene_ReadRecord(S05Spawn* p)
{
    u16* rec;
    u16 v;
    if (p->read & 1) return 0;
    rec = (u16*)data_020d382c + p->sub * 8;
    if (rec[0] == 0xffff) rec = ((u16**)data_020d3738)[rec[1]] + p->idx * 8;
    if (rec[0] != 0) {
        if (rec[0] & 0x8000) {
            p->b20 = rec[0];
            p->sel = (u8)((rec[0] & 0x300) >> 8);
        } else if (F_02081088(p, rec[0])) {
            return 1;
        }
    }
    v = rec[1];
    if (v & 0x8000) {
        if (v != 0x80ff) {
            p->nib20 = v;
            p->nib16 = p->nib20;
        }
    } else {
        p->nib20 = Msg_Select(v & 0xff);
        p->nib16 = p->nib20;
    }
    p->read = 1;
    p->b1b = rec[2];
    p->b3c = (u8)((rec[3] & 0x8000) >> 8) | 9;
    p->b40 = rec[3];
    p->b46 = (rec[3] & 0x7f00) >> 8;
    p->b44 = (rec[4] & 0xff00) >> 8;
    p->b45 = rec[4];
    if (p->facing == 0) p->facing = rec[5];
    p->b3f = rec[6];
    p->h5c = rec[7];
    p->b23 = 0;
    L_0208ae78((u8*)p);
    return 0;
}

// rom: 0x02045a8c func_02045a8c
// High nibble of a byte, or 0xff when its low nibble is 0.
EXTERN_C_DECL int Dir_HighNibbleOrFF(int r0)
{
    if ((r0 & 15) != 0) {
        r0 = (s32)r0 >> 4;
        r0 = r0 & 255;
    } else {
        r0 = 255;
    }
    return r0;
}

// rom: 0x02045aa0 func_02045aa0
// The quadrant of a 32-step direction ((v + 4) & 31) >> 3, or 0xff exactly between two (v & 7 == 4).
EXTERN_C_DECL int Dir_ToQuadrantOrFF(int r0)
{
    int r1;
    r1 = r0 & 7;
    if (r1 != 4) {
        r0 = r0 + 4;
        r0 = r0 & 31;
        r0 = (s32)r0 >> 3;
        r0 = r0 & 255;
    } else {
        r0 = 255;
    }
    return r0;
}

// rom: 0x02045ac0 func_02045ac0
// Scene_AttachPartner: spawn (F_02076858) and link the object's partner, or on the plain path
// spawn a follower inheriting +0x16 as its timer (flagged when 0x0212c540[1] == 1), then free.
EXTERN_C_DECL void Scene_AttachPartner(S05PartnerObj* p)
{
    S05PartnerObj* q;
    u8 v = p->partnerSlot;
    if (v != 0) {
        if (v & 0x80)
            return;
        q = (S05PartnerObj*)F_02076858(1, p->sub, v);
        if (q == 0)
            return;
        Ent_RecalcBox(p, q);
        q->parent = p;
        p->partnerSlot |= 0x80;
        return;
    }
    if ((p->flags41 & 0x7f) != 0x13) {
        q = (S05PartnerObj*)F_02076858(1, p->sub, 0);
        if (q != 0) {
            Ent_RecalcBox(p, q);
            q->timer = p->initTimer;
            if (data_0212c540.mode == 1)
                q->subFlags |= 0x80;
        }
    }
    Ent_Free(p);
}
