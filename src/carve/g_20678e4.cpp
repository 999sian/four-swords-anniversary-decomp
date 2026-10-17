extern "C" void* state_handlers_02115b1c[];
extern "C" void* state_handlers_02115b38[];
extern "C" void* state_handlers_02115b50[];
extern "C" void* state_handlers_02115b60[];
extern "C" void* state_handlers_02115b84[];
extern "C" void* state_handlers_02115b90[];
extern "C" void* state_handlers_02115bac[];
#include "region.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct E {
    u32 vptr, active;
    u8 kind, subtype, variant, aux;
    int vel, vspeed;
    u8 state, s15, s16, timer, f18, p19[3];
    union {
        u32 render;
        struct { u32 mode:2, b2:11, b13:1, layer:2, p16:14, order:2; } bits;
    };
    u8 p20[0xb], dir, p2c[6];
    short x, p34, y, p38, p3a;
    u8 f3c, p3d, p3e, f3f, f40, f41, p42[6];
    void* anim;
    E* src;
    u16 pal;
    u8 slot, p53[9];
    u16 w5c, p5e;
    u32 w60;
    u8 p64[0x18];
    u16 w7c, p7e;
};
typedef char e_size[(sizeof(E) == 0x80) ? 1 : -1];
typedef char e_x[((u32)&((E*)0)->x == 0x32) ? 1 : -1];
typedef char e_pal[((u32)&((E*)0)->pal == 0x50) ? 1 : -1];
struct Scroll { u8 p00[0x18]; u16 x, y; };
extern "C" Scroll data_0212c648;
extern "C" u32 g_02134954[];
extern "C" u32 g_entSlots[];
extern "C" u8 data_020da5c4[];
extern "C" u32 data_02115b28[];
extern "C" u8 data_02115b14[];
extern "C" u16 data_0213492c[];
extern "C" u16 g_off_b[];
extern "C" u16 g_frameCounter;
extern "C" u8 data_0212c4dc;
extern "C" void L_02085f98(E*, int);
extern "C" void func_020678e4(struct E* s);
extern "C" void func_02067924(void);
extern "C" void func_02067a3c(struct E* s);
extern "C" void func_02067a60(struct E* s);
extern "C" void func_02067b44(void* self);
extern "C" void func_02067b60(struct E* s);
extern "C" void func_02067bdc(void* self);
extern "C" void func_02067bf8(struct E* s);
extern "C" void func_02067c4c(struct E* s);
extern "C" void func_02067cc0(struct E* s);
extern "C" void func_02067d68(void* self);
extern "C" void func_02067d84(void* self);
extern "C" void func_02067da0(struct E* s);
extern "C" void func_02067e14(struct E* s);
extern "C" void func_02067e50(struct E* s);
extern "C" void func_02067ed0(void* self);
extern "C" void func_02067eec(struct E* s);
extern "C" void func_02067f48(struct E* s);
extern "C" void func_02067f74(void);
extern "C" void func_02067f78(void* self);
extern "C" void func_02067f94(struct E* s);
extern "C" void func_02067ff0(struct E* s);
extern "C" void func_02068044(struct E* s);
extern "C" void func_020680f4(struct E* s);
extern "C" void func_02068128(struct E* s);
extern "C" void func_020681ec(struct E* s);
extern "C" void func_02068224(struct E* s);
extern "C" void func_02068290(void* self);

extern "C" void Ent_CommitDir(E*);

extern "C" void func_02021c28(int, u16, u16);
extern "C" int Rand_Spread(u32);


extern "C" void func_020769d4(E*, u8);
extern "C" int GetEntryField(u8, u8);
extern "C" u32 Rand32(void);
extern "C" void Pad_SetBlend(int, int);

extern "C" void Ent_Free(E*);
extern "C" u32 Pad_BitMask(u8);
extern "C" u8 MapTileAt(u16, u16);
extern "C" void Pad_ScanList(int, u8, u8, u8);
extern "C" void Obj_SetTile(E*, u8);
extern "C" E* F_02076858(int, int, int);
extern "C" void func_0204fd40(E*);
extern "C" void a5_sound(int);


// rom: 0x20678e4 func_020678e4
#define EXTERN_C_DECL extern "C"

extern "C" void func_020678e4(E* s)
{
    s->state++;
    s->f3c = 0x89;
    s->f40 = 0x38;
    s->f3f = 0x45;
    s->anim = data_020da5c4;
    s->w5c = 0xaa;
}

// rom: 0x2067924 func_02067924
extern "C" asm void func_02067924(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r6, r0
    ldrb r0, [r6, #0x41]
    cmp r0, #0x95
    ldmnefd sp!, {r4, r5, r6, pc}
    ldr r0, [r6, #0x4c]
    ldrb r0, [r0, #0x2b]
    add r0, r0, #4
    tst r0, #0x18
    ldmnefd sp!, {r4, r5, r6, pc}
    ldrb r0, [r6, #0x3c]
    ldr r4, [pc, #0xd4]
    ldrb r5, [r6, #0x52]
    and r0, r0, #0x7f
    ldrb r2, [r6, #0xa]
    ldr r1, [pc, #0xc8]
    ldr ip, [pc, #0xc8]
    strb r0, [r6, #0x3c]
    ldr r0, [pc, #0xc4]
    ldr r3, [ip, r5, lsl #2]
    ldr r1, [r1, r2, lsl #2]
    ldrh r2, [r0, #0x18]
    orr r1, r3, r1
    str r1, [ip, r5, lsl #2]
    ldrsh r1, [r6, #0x36]
    ldrsh r3, [r6, #0x32]
    ldrh r0, [r0, #0x1a]
    sub r1, r1, #8
    sub r3, r3, #8
    sub r0, r1, r0
    mov r0, r0, asr #4
    sub r1, r3, r2
    mov r0, r0, lsl #6
    orr r0, r0, r1, asr #4
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
    mov r1, r5, lsl #0x10
    ldrh r2, [r6, #0x50]
    mov r0, r4
    mov r1, r1, lsr #0x10
    bl func_02021c28
    add r0, r5, #1
    mov r1, r0, lsl #0x10
    ldrh r2, [r6, #0x50]
    add r0, r4, #1
    mov r1, r1, lsr #0x10
    bl func_02021c28
    add r0, r5, #0x40
    mov r1, r0, lsl #0x10
    mov r4, #0x154
    ldrh r2, [r6, #0x50]
    mov r0, r4
    mov r1, r1, lsr #0x10
    bl func_02021c28
    add r0, r5, #0x41
    mov r1, r0, lsl #0x10
    ldrh r2, [r6, #0x50]
    add r0, r4, #1
    mov r1, r1, lsr #0x10
    bl func_02021c28
    mov r0, r6
    mov r1, #0x17
    dcd REGW(0xfa00795d, 0xfa007955, 0xfa007944) // blx L_02085f98
    mov r0, r6
    bl Ent_Free
    ldmia sp!, {r4, r5, r6, pc}
    dcd 0x152
    dcd REGW(0x020cf9b8, 0x020cf998, 0x020cf9d4)
    dcd REGW(0x02134954, 0x02134934, 0x02134a14)
    dcd REGW(0x0212c648, 0x0212c628, 0x0212c708)
}

// rom: 0x2067a3c func_02067a3c
extern "C" void func_02067a3c(E* s)
{
    s->state++;
    s->w60 = Pad_BitMask(s->variant);
}

// rom: 0x2067a60 func_02067a60
extern "C" void func_02067a60(E* s)
{
    int t;
    if (s->w60 != (s->w60 & g_02134954[s->slot])) return;
    t = (u16)((((s->x - 8) - data_0212c648.x) >> 4) | ((((s->y - 8) - data_0212c648.y) >> 4) << 6));
    func_02021c28(0x14e, t, s->pal);
    func_02021c28(0x14f, t + 1, s->pal);
    func_02021c28(0x150, t + 0x40, s->pal);
    func_02021c28(0x151, t + 0x41, s->pal);
    L_02085f98(s, 0x17);
    Ent_Free(s);
}

// rom: 0x2067b44 func_02067b44
extern "C" void func_02067b44(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115b38)[((unsigned char*)self)[10]](self); }

// rom: 0x2067b60 func_02067b60
extern "C" void func_02067b60(E* s)
{
    s->state = 1;
    if (!(g_02134954[0] & (1 << s->aux))) return;
    g_02134954[4] |= 1 << s->aux;
    Ent_CommitDir(s);
    func_020769d4(s, data_02115b14[Rand_Spread(g_02134954[4] & data_02115b28[s->aux / 4])]);
    Ent_Free(s);
}

// rom: 0x2067bdc func_02067bdc
extern "C" void func_02067bdc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115b1c)[((unsigned char*)self)[20]](self); }

// rom: 0x2067bf8 func_02067bf8
extern "C" void func_02067bf8(E* s)
{
    s->state = 1;
    s->f18 = MapTileAt(((s->x - data_0212c648.x) >> 4) | (((s->y - data_0212c648.y) >> 4) << 6), s->pal);
}

// rom: 0x2067c4c func_02067c4c
extern "C" void func_02067c4c(E* s)
{
    u8 r = MapTileAt(((s->x - data_0212c648.x) >> 4) | (((s->y - data_0212c648.y) >> 4) << 6), s->pal);
    u32 v;
    if (s->f18 == r) return;
    if (r == 0xf) v = s->aux; else v = s->timer;
    s->state = 2;
    s->s16 = 0;
    s->w60 = v;
}

// rom: 0x2067cc0 func_02067cc0
extern "C" void func_02067cc0(E* s)
{
    u8 slot;
    if (--s->s16 != 0) return;
    s->state = 1;
    s->f18 = MapTileAt(((s->x - data_0212c648.x) >> 4) | (((s->y - data_0212c648.y) >> 4) << 6), s->pal);
    slot = s->slot;
    Pad_ScanList(GetEntryField(slot, (u8)s->w60), (u8)data_0213492c[slot * 2], (u8)g_off_b[slot * 2], slot);
}

// rom: 0x2067d68 func_02067d68
extern "C" void func_02067d68(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115bac)[((unsigned char*)self)[10]](self); }

// rom: 0x2067d84 func_02067d84
extern "C" void func_02067d84(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115b84)[((unsigned char*)self)[20]](self); }

// rom: 0x2067da0 func_02067da0
extern "C" void func_02067da0(E* s)
{
    s->bits.mode = 2;
    s->bits.layer = s->variant == 0 ? 2 : 1;
    s->bits.order = 1;
    s->state++;
    s->bits.b13 = 1;
    s->timer = 7;
    s->x = 0x80;
    s->y = 0x60;
    Obj_SetTile(s, s->variant);
}

// rom: 0x2067e14 func_02067e14
extern "C" void func_02067e14(E* s)
{
    if (g_frameCounter & 1) return;
    if (s->timer != 0) {
        s->timer--;
    } else {
        s->w7c = 0x32;
        s->state++;
    }
}

// rom: 0x2067e50 func_02067e50
extern "C" void func_02067e50(E* s)
{
    if (data_0212c4dc != 3) return;
    if (!(Rand32() & 0x7f)) F_02076858(0x28, 9, Rand32() & 3);
    if (s->f18 != 0) return;
    s->w7c--;
    if (s->w7c != 0) return;
    F_02076858(0x28, 5, 0);
    s->w7c = (Rand32() & 0xff) + 0x46;
}

// rom: 0x2067ed0 func_02067ed0
extern "C" void func_02067ed0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115b60)[((unsigned char*)self)[20]](self); }

// rom: 0x2067eec func_02067eec
extern "C" void func_02067eec(E* s)
{
    s->bits.mode = 2;
    s->bits.layer = 0;
    s->bits.order = 1;
    s->bits.b13 = 1;
    s->state++;
    s->x = 0x100;
    s->y = 0x60;
    s->dir = 0x18;
    s->vel = 0x810;
    Obj_SetTile(s, s->variant);
}

// rom: 0x2067f48 func_02067f48
extern "C" void func_02067f48(E* s)
{
    func_0204fd40(s);
    if (s->x < 0x80) {
        s->x = 0x80;
        s->state++;
    }
}

// rom: 0x2067f74 func_02067f74
extern "C" void func_02067f74(void)
{ }

// rom: 0x2067f78 func_02067f78
extern "C" void func_02067f78(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115b90)[((unsigned char*)self)[20]](self); }

// rom: 0x2067f94 func_02067f94
extern "C" void func_02067f94(E* s)
{
    s->bits.mode = 2;
    s->bits.layer = 0;
    s->bits.order = 1;
    s->state++;
    s->bits.b13 = 1;
    s->x = 0x108;
    s->y = 0x118;
    s->vel = 0xc00;
    s->dir = 0x1d;
    Obj_SetTile(s, s->variant);
}

// rom: 0x2067ff0 func_02067ff0
extern "C" void func_02067ff0(E* s)
{
    func_0204fd40(s);
    if (s->y > 0x60) return;
    s->y = 0x60;
    F_02076858(0x28, 5, 1);
    s->timer = 0x3a;
    s->state++;
    a5_sound(0x223);
}

// rom: 0x2068044 func_02068044
extern "C" void func_02068044(E* s)
{
    switch (s->timer) {
    case 0x3a: F_02076858(0x28, 10, 0); break;
    case 0x35: F_02076858(0x28, 10, 1); break;
    case 0x2e: F_02076858(0x28, 10, 2); break;
    case 0x26: F_02076858(0x28, 10, 3); break;
    }
    if (s->timer-- != 0) return;
    s->state++;
    s->dir = 8;
    s->vel = 0x200;
}

// rom: 0x20680f4 func_020680f4
extern "C" void func_020680f4(E* s)
{
    func_0204fd40(s);
    s->vel -= 0x10;
    if (s->vel <= 0) {
        s->state++;
        s->timer = 0;
    }
}

// rom: 0x2068128 func_02068128
extern "C" void func_02068128(E* s)
{
    E* e;
    if (s->timer-- != 0) return;
    s->state++;
    s->dir = 0x18;
    s->vel = 0x800;
    e = F_02076858(0x28, 2, 0);
    e->x = s->x;
    e->y = s->y;
    e = F_02076858(0x28, 2, 1);
    e->x = s->x;
    e->y = s->y;
    e = F_02076858(0x28, 2, 2);
    e->x = s->x;
    e->y = s->y;
    F_02076858(0x28, 3, 0);
    a5_sound(0x209);
}

// rom: 0x20681ec func_020681ec
extern "C" void func_020681ec(E* s)
{
    func_0204fd40(s);
    if (s->x >= 0x50) return;
    s->x = 0x50;
    s->state++;
    s->timer = 5;
}

// rom: 0x2068224 func_02068224
extern "C" void func_02068224(E* s)
{
    if (--s->timer != 0) return;
    Pad_SetBlend(2, 8);
    F_02076858(0x28, 0, 0);
    Ent_Free(s);
    data_0212c4dc++;
    a5_sound(0x20a);
    a5_sound(0x1b2);
}

// rom: 0x2068290 func_02068290
extern "C" void func_02068290(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115b50)[((unsigned char*)self)[20]](self); }
