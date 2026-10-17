// The C++ exception unwinder occupies one contiguous ROM code interval.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

#define F(T, p, o) (*(T *)((char *)(p) + (o)))

struct CwehFnRec;

struct CwehExInfo {
    u32 base;
    u8* data;
    u8* cursor;
    u8* tab;
    u8* tabEnd;
    u32 f14;
};

struct CwehRec {
    u32 lo;
    u32 flags;
    u32 data;
};

struct CatchContext {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
};

struct CatchFrame {
    u32 w0;
    u32 f4;
    s32 f8;
    u8* types;
};

// The thrower's context (0x70 bytes): the CatchContext words, then the register image the
// unwinder restores frame by frame.
struct CwehRegs {
    u32 reg[16];
    u32 sp;
    u32 a;
    u32 b;
    u16 mask;
    u8 fla;
    u8 flb;
    u8 flc;
};
// The seven head words are separate members: the ROM copies them one ldr/str at a time and
// only the register image as a block.
struct CwehThrowCtx {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    CwehRegs regs;
};
// The unwinder's private walk state: the current frame's table cursor plus a copy of the
// thrower's context that the walk is free to rewrite.
struct CwehState {
    CwehExInfo info;
    CwehThrowCtx ctx;
};
// A catch record: the 32-bit type word, then the landing offset and selector varints.
struct CwehCatchRec {
    u32 type;
    u32 landing;
    s32 selector;
};

extern "C" {
u8* func_0200b1c8(s8*, s32*);
u8* func_0200b24c(u8*, u32*);
CwehFnRec* func_0200b2d0(CwehFnRec*, s32, u32);
void func_0200b334(u32, void*);
s32 func_0200b43c(int);
s32 func_0200b458(void*);
void func_0200b714(void*, void*, u32);
void func_0200bf40(void);
u32 func_0200bf48(void*, void*);
s32 func_0200c09c(u32, u32*);
void func_0200c11c(CatchContext*, void*, CatchFrame*, void*);
u32* func_0200c17c(void*, void*, void*);
void func_0200c358(void*, u32, u32);
void func_0200c3b4(void*, void*);

u32 func_0200ca38(CwehExInfo*, u32);
u8* func_0200ca58(u8*);
void func_0200c55c(void);
u32 func_0200c93c(void*, void*);
void func_0200c998(void*, void*);
u32 func_0200c594(u32, u32, void*, u32);
void func_0200ca80(void*, void*, u32);
u32 func_0200db54(u32, u32, u32, u32);
}
// Exception-table prefix integers use the low header bits to select length:
// bit0 clear means one byte; otherwise bit1 clear means two bytes; otherwise
// bit2 clear means three bytes, and bit2 set means four bytes. Remaining header
// payload bits are followed by unsigned bytes in big-endian order.
// The signed decoder sign-extends the header before discarding its length bits.
// Cast that shifted payload to u32 before shifting left to assemble the bits.

// rom: 0x0200b1c8 __cweh_ReadSignedVarInt
extern "C" u8* func_0200b1c8(s8* p, s32* out)
{
    s32 head = *p;
    if (!(head & 1)) {
        *out = head >> 1;
        return (u8*)p + 1;
    }
    u32 second = (u8)p[1];
    if (!(head & 2)) {
        *out = ((u32)(head >> 2)) << 8 | second;
        return (u8*)p + 2;
    }
    u32 third = (u8)p[2];
    if (!(head & 4)) {
        *out = (((u32)(head >> 3) << 16) | (second << 8)) | third;
        return (u8*)p + 3;
    }
    u32 fourth = (u8)p[3];
    *out = (((u32)(head >> 3) << 24) | (second << 16) | (third << 8)) | fourth;
    return (u8*)p + 4;
}


// rom: 0x0200b24c __cweh_ReadUnsignedVarInt
extern "C" u8* func_0200b24c(u8* p, u32* out)
{
    u32 head = *p;
    if (!(head & 1)) {
        *out = head >> 1;
        return p + 1;
    }
    u32 second = (u8)p[1];
    if (!(head & 2)) {
        *out = ((u32)(head >> 2)) << 8 | second;
        return p + 2;
    }
    u32 third = (u8)p[2];
    if (!(head & 4)) {
        *out = (((u32)(head >> 3) << 16) | (second << 8)) | third;
        return p + 3;
    }
    u32 fourth = (u8)p[3];
    *out = (((u32)(head >> 3) << 24) | (second << 16) | (third << 8)) | fourth;
    return p + 4;
}


// ------------------------------------------------------------- 0x0200b2d0 cweh function table
// Binary search over a table of 12-byte {u32 lo, u32 count, u32 pad} records.  The index
// arithmetic is `asr` (arithmetic), so the bounds are signed; the end of a record is its base
// plus its count with bit0 cleared.
struct CwehFnRec {
    u32 lo;
    u32 count;
    u32 pad;
};

// rom: 0x0200b2d0 __cweh_BinarySearchFunctionTable
//
// The `goto` is load-bearing, not stylistic.  Written as `if (hi < 0) { return 0; }` mwcc
// if-converts the early return into `movmi r0,r5 / popmi` - two conditional instructions,
// four bytes wider than the ROM - because the return value is a constant already sitting in a
// register.  Branching to a shared failure label instead gives the ROM's single `bmi` to the
// one `mov r0,#0 / pop` block.  This is the same class of result as the `switch` lever: when
// the ROM *branches* where the source would if-convert, restructure the control flow rather
// than permute the conditional.
extern "C" CwehFnRec* func_0200b2d0(CwehFnRec* tab, s32 n, u32 key)
{
    s32 lo = 0;
    s32 hi = n - 1;
    if (hi < 0) {
        goto fail;
    }
    do {
        s32 mid = (lo + hi) >> 1;
        CwehFnRec* e = tab + mid;
        if (key < e->lo) {
            hi = mid - 1;
        } else if (key > e->lo + (e->count & ~1u)) {
            lo = mid + 1;
        } else {
            return e;
        }
    } while (lo <= hi);
fail:
    return 0;
}
// rom: 0x0200b334 __cweh_FindFunctionExceptionInfo
extern "C" void func_0200b334(u32 pc, void* out)
{
    CwehExInfo* o = (CwehExInfo*)out;
    s32 n;
    CwehRec* rec;
    u32 off;
    u32 acc;
    u32 a, b, c;
    u8* q;

    o->data = 0;
    o->cursor = 0;
    if (func_0200ca38(o, pc) == 0) {
        return;
    }
    n = (o->tabEnd - o->tab) / 12;
    rec = (CwehRec*)func_0200b2d0((CwehFnRec*)o->tab, n, pc);
    if (rec == 0) {
        return;
    }
    if (rec->flags & 1) {
        o->data = (u8*)&rec->data;
    } else {
        o->data = (u8*)rec->data;
    }
    o->base = rec->lo;
    off = pc - rec->lo;
    q = func_0200ca58(o->data);
    acc = 0;
    do {
        u32 start;
        q = func_0200b24c(q, &a);
        if (a == 0) {
            return;
        }
        q = func_0200b24c(q, &b);
        q = func_0200b24c(q, &c);
        start = acc + a;
        if (off < start) {
            return;
        }
        acc = start + b;
    } while (off > acc);
    o->cursor = o->data + c;
}
// rom: 0x0200b43c Tiny_1C_0200b43c
extern "C" int func_0200b43c(int r0)
{
    r0 = (F(int, r0, 8));
    if ((r0) != 0) {
        r0 = (F(u8, r0, 0));
        r0 = ((r0) & 31);
    } else {
        r0 = (0);
    }
    r0 = ((r0) & 255);
    return r0;
}
// Step the walk past the current action.  With no action left in this frame (null cursor or
// the end bit 0x80) unwind to the caller's frame instead; 0xff = no frame / bad action.  Each
// action's varint operands are only decoded to find the next action; type-1 actions are
// forward links and are followed.  Returns the type of the action now under the cursor.
// The per-case locals are declared last-operand-first: that is the ROM's stack order.
// rom: 0x200b458 __cweh_SkipAction
extern "C" s32 func_0200b458(void* ctx)
{
    CwehState* st = (CwehState*)ctx;
    u8* p;
    for (;;) {
        p = st->info.cursor;
        if (p != 0 && !(*p & 0x80)) {
            break;
        }
        func_0200b334(func_0200c93c(&st->ctx, st), &st->info);
        if (st->info.data == 0) {
            return 0xff;
        }
        func_0200c998(&st->ctx, &st->info);
        if (st->info.cursor == 0) {
            continue;
        }
        goto chain;
    }
    switch (*p & 0x1f) {
    case 2: {
        s32 a;
        st->info.cursor = func_0200b1c8((s8*)p + 1, &a) + 4;
        break;
    }
    case 3: {
        s32 b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        st->info.cursor = func_0200b1c8((s8*)p, &b) + 4;
        break;
    }
    case 4: {
        s32 a;
        st->info.cursor = func_0200b1c8((s8*)p + 1, &a) + 4;
        break;
    }
    case 5: {
        u32 c, b;
        s32 a;
        p = func_0200b1c8((s8*)p + 1, &a);
        p = func_0200b24c(p, &b);
        st->info.cursor = func_0200b24c(p, &c) + 4;
        break;
    }
    case 6: {
        s32 b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        st->info.cursor = func_0200b1c8((s8*)p, &b) + 4;
        break;
    }
    case 7: {
        s32 b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        st->info.cursor = func_0200b1c8((s8*)p, &b) + 4;
        break;
    }
    case 8: {
        s32 c, b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        p = func_0200b1c8((s8*)p, &b);
        st->info.cursor = func_0200b1c8((s8*)p, &c) + 4;
        break;
    }
    case 9: {
        u32 d, c;
        s32 b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        p = func_0200b1c8((s8*)p, &b);
        p = func_0200b24c(p, &c);
        st->info.cursor = func_0200b24c(p, &d) + 4;
        break;
    }
    case 10: {
        s32 a;
        st->info.cursor = func_0200b1c8((s8*)p + 1, &a) + 4;
        break;
    }
    case 11: {
        s32 b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        st->info.cursor = func_0200b1c8((s8*)p, &b) + 4;
        break;
    }
    case 12: {
        s32 selector;
        u32 landing;
        p = func_0200b24c(p + 5, &landing);
        st->info.cursor = func_0200b1c8((s8*)p, &selector);
        break;
    }
    case 13: {
        s32 a;
        st->info.cursor = func_0200b1c8((s8*)p + 1, &a);
        break;
    }
    case 15: {
        s32 c;
        u32 b, count;
        p = func_0200b24c(p + 1, &count);
        p = func_0200b24c(p, &b);
        p = func_0200b1c8((s8*)p, &c);
        st->info.cursor = p + count * 4;
        break;
    }
    case 16: {
        s32 c, b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        p = func_0200b1c8((s8*)p, &b);
        st->info.cursor = func_0200b1c8((s8*)p + 4, &c) + 4;
        break;
    }
    case 17: {
        s32 d, c, b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        p = func_0200b1c8((s8*)p, &c);
        p = func_0200b1c8((s8*)p + 1, &b);
        st->info.cursor = func_0200b1c8((s8*)p, &d) + 4;
        break;
    }
    case 18: {
        u32 c;
        s32 b, a;
        p = func_0200b1c8((s8*)p + 1, &a);
        p = func_0200b1c8((s8*)p + 1, &b);
        st->info.cursor = func_0200b24c(p, &c) + 4;
        break;
    }
    case 19: {
        s32 a;
        st->info.cursor = func_0200b1c8((s8*)p + 1, &a);
        break;
    }
    default:
        return 0xff;
    }
chain:
    while ((*st->info.cursor & 0x1f) == 1) {
        s32 off;
        func_0200b1c8((s8*)st->info.cursor + 1, &off);
        st->info.cursor += off;
    }
    return *st->info.cursor & 0x1f;
}
// rom: 0x200b714 __cweh_ExecuteCleanupActions
extern "C" asm void func_0200b714(void* ctx, void* frame, u32 top)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xa4
    mov sb, r0
    mov r8, r1
    str r2, [sp]
_L200b728:
    ldr r2, [r8, #8]
    cmp r2, #0
    bne _L200b770
    mov r0, sb
    mov r1, r8
    bl func_0200c93c
    mov r1, r8
    bl func_0200b334
    ldr r0, [r8, #4]
    cmp r0, #0
    bne _L200b758
    bl func_0200c55c
_L200b758:
    mov r0, sb
    mov r1, r8
    bl func_0200c998
    ldr r2, [r8, #8]
    cmp r2, #0
    beq _L200b728
_L200b770:
    ldrb r7, [r2]
    and r0, r7, #0x1f
    cmp r0, #0x13
    addls pc, pc, r0, lsl #2
    b _L200bf2c
    b _L200bf2c
    b _L200b7d4
    b _L200b7f4
    b _L200b83c
    b _L200b8b8
    b _L200b910
    b _L200b994
    b _L200b9fc
    b _L200ba64
    b _L200bb08
    b _L200bbb0
    b _L200bc04
    b _L200bc88
    b _L200bcb0
    b _L200bf2c
    b _L200bcf8
    b _L200bd30
    b _L200bdc4
    b _L200be64
    b _L200bf1c
_L200b7d4:
    add r1, sp, #0xa0
    add r0, r2, #1
    bl func_0200b1c8
    ldr r1, [r8, #8]
    ldr r0, [sp, #0xa0]
    add r0, r1, r0
_L200b7ec:
    str r0, [r8, #8]
    b _L200bf30
_L200b7f4:
    add r1, sp, #0x9c
    add r0, r2, #1
    bl func_0200b1c8
    mov r4, r0
    ldrb r1, [r4]
    ldrb r0, [r4, #1]
    ldrb r2, [r4, #2]
    ldrb r3, [r4, #3]
    orr r0, r1, r0, lsl #8
    orr r0, r0, r2, lsl #16
    ldr r5, [sb, #0x18]
    ldr r1, [sp, #0x9c]
    orr r2, r0, r3, lsl #24
    add r0, r5, r1
    mvn r1, #0
    blx r2
    add r0, r4, #4
    b _L200b7ec
_L200b83c:
    add r1, sp, #0x94
    add r0, r2, #1
    and r4, r7, #0x40
    bl func_0200b1c8
    add r1, sp, #0x98
    bl func_0200b1c8
    cmp r4, #0
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r5, [r0, #3]
    add r4, r0, #4
    ldrne r0, [sp, #0x94]
    orr r1, r2, r1, lsl #8
    addne r0, sb, r0, lsl #2
    ldrne r0, [r0, #0x1c]
    orr r1, r1, r3, lsl #16
    andne r0, r0, #0xff
    orr r2, r1, r5, lsl #24
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x94]
    ldreqb r0, [r1, r0]
    cmp r0, #0
    beq _L200b8b0
    ldr r3, [sb, #0x18]
    ldr r0, [sp, #0x98]
    mvn r1, #0
    add r0, r3, r0
    blx r2
_L200b8b0:
    str r4, [r8, #8]
    b _L200bf30
_L200b8b8:
    add r1, sp, #0x90
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    cmp r4, #0
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r5, [r0, #3]
    add r4, r0, #4
    ldrne r0, [sp, #0x90]
    orr r1, r2, r1, lsl #8
    addne r0, sb, r0, lsl #2
    ldrne r0, [r0, #0x1c]
    orr r1, r1, r3, lsl #16
    orr r2, r1, r5, lsl #24
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x90]
    ldreq r0, [r1, r0]
    mvn r1, #0
    blx r2
    b _L200b8b0
_L200b910:
    add r1, sp, #0x84
    add r0, r2, #1
    bl func_0200b1c8
    add r1, sp, #0x88
    bl func_0200b24c
    add r1, sp, #0x8c
    bl func_0200b24c
    ldr r3, [sb, #0x18]
    ldr r2, [sp, #0x84]
    ldr r6, [sp, #0x88]
    ldrb r5, [r0]
    ldrb r4, [r0, #1]
    ldr r1, [sp, #0x8c]
    add r2, r3, r2
    ldrb r10, [r0, #2]
    orr r3, r5, r4, lsl #8
    mla r4, r6, r1, r2
    ldrb r2, [r0, #3]
    orr r1, r3, r10, lsl #16
    cmp r6, #0
    orr r5, r1, r2, lsl #24
    add r11, r0, #4
    beq _L200b98c
    mvn r10, #0
_L200b970:
    ldr r0, [sp, #0x8c]
    mov r1, r10
    sub r4, r4, r0
    mov r0, r4
    blx r5
    subs r6, r6, #1
    bne _L200b970
_L200b98c:
    str r11, [r8, #8]
    b _L200bf30
_L200b994:
    add r1, sp, #0x7c
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    add r1, sp, #0x80
    bl func_0200b1c8
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    cmp r4, #0
    ldrb r3, [r0, #2]
    orr r1, r2, r1, lsl #8
    ldrb r5, [r0, #3]
    add r4, r0, #4
    ldrne r0, [sp, #0x7c]
    orr r1, r1, r3, lsl #16
    addne r0, sb, r0, lsl #2
    orr r2, r1, r5, lsl #24
    ldrne r3, [r0, #0x1c]
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x7c]
    ldreq r3, [r1, r0]
    ldr r0, [sp, #0x80]
    mov r1, #0
    add r0, r3, r0
    blx r2
    b _L200b8b0
_L200b9fc:
    add r1, sp, #0x74
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    add r1, sp, #0x78
    bl func_0200b1c8
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    cmp r4, #0
    ldrb r3, [r0, #2]
    orr r1, r2, r1, lsl #8
    ldrb r5, [r0, #3]
    add r4, r0, #4
    ldrne r0, [sp, #0x74]
    orr r1, r1, r3, lsl #16
    addne r0, sb, r0, lsl #2
    orr r2, r1, r5, lsl #24
    ldrne r3, [r0, #0x1c]
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x74]
    ldreq r3, [r1, r0]
    ldr r0, [sp, #0x78]
    mvn r1, #0
    add r0, r3, r0
    blx r2
    b _L200b8b0
_L200ba64:
    add r1, sp, #0x68
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    add r1, sp, #0x6c
    bl func_0200b1c8
    add r1, sp, #0x70
    bl func_0200b1c8
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r5, [r0, #3]
    orr r1, r2, r1, lsl #8
    orr r1, r1, r3, lsl #16
    orr r2, r1, r5, lsl #24
    tst r7, #0x40
    add r5, r0, #4
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x68]
    ldreqsh r0, [r1, r0]
    beq _L200bacc
    ldr r0, [sp, #0x68]
    add r0, sb, r0, lsl #2
    ldr r0, [r0, #0x1c]
    mov r0, r0, lsl #0x10
    mov r0, r0, asr #0x10
_L200bacc:
    cmp r0, #0
    beq _L200bb00
    cmp r4, #0
    ldrne r0, [sp, #0x6c]
    ldreq r1, [sb, #0x18]
    addne r0, sb, r0, lsl #2
    ldrne r3, [r0, #0x1c]
    ldreq r0, [sp, #0x6c]
    ldreq r3, [r1, r0]
    ldr r0, [sp, #0x70]
    mvn r1, #0
    add r0, r3, r0
    blx r2
_L200bb00:
    str r5, [r8, #8]
    b _L200bf30
_L200bb08:
    add r1, sp, #0x58
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    add r1, sp, #0x5c
    bl func_0200b1c8
    add r1, sp, #0x60
    bl func_0200b24c
    add r1, sp, #0x64
    bl func_0200b24c
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r5, [r0, #3]
    orr r1, r2, r1, lsl #8
    orr r1, r1, r3, lsl #16
    cmp r4, #0
    orr r5, r1, r5, lsl #24
    ldrne r1, [sp, #0x58]
    add r11, r0, #4
    addne r1, sb, r1, lsl #2
    ldrne r1, [r1, #0x1c]
    ldrne r0, [sp, #0x5c]
    ldreq r2, [sb, #0x18]
    ldreq r1, [sp, #0x58]
    ldreq r0, [sp, #0x5c]
    ldreq r1, [r2, r1]
    ldr r6, [sp, #0x60]
    add r4, r1, r0
    ldr r0, [sp, #0x64]
    cmp r6, #0
    mla r4, r6, r0, r4
    beq _L200bbac
    mvn r10, #0
_L200bb90:
    ldr r0, [sp, #0x64]
    mov r1, r10
    sub r4, r4, r0
    mov r0, r4
    blx r5
    subs r6, r6, #1
    bne _L200bb90
_L200bbac:
    b _L200b98c
_L200bbb0:
    add r1, sp, #0x54
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    cmp r4, #0
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r5, [r0, #3]
    add r4, r0, #4
    ldrne r0, [sp, #0x54]
    orr r1, r2, r1, lsl #8
    addne r0, sb, r0, lsl #2
    ldrne r0, [r0, #0x1c]
    orr r1, r1, r3, lsl #16
    orr r2, r1, r5, lsl #24
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x54]
    ldreq r0, [r1, r0]
    blx r2
    b _L200b8b0
_L200bc04:
    add r1, sp, #0x4c
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    add r1, sp, #0x50
    bl func_0200b1c8
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r5, [r0, #3]
    orr r1, r2, r1, lsl #8
    orr r1, r1, r3, lsl #16
    tst r7, #0x40
    orr r1, r1, r5, lsl #24
    add r5, r0, #4
    ldrne r0, [sp, #0x4c]
    ldreq r2, [sb, #0x18]
    addne r0, sb, r0, lsl #2
    ldrne r0, [r0, #0x1c]
    andne r0, r0, #0xff
    ldreq r0, [sp, #0x4c]
    ldreqb r0, [r2, r0]
    cmp r0, #0
    beq _L200bc84
    cmp r4, #0
    ldrne r0, [sp, #0x50]
    ldreq r2, [sb, #0x18]
    addne r0, sb, r0, lsl #2
    ldrne r0, [r0, #0x1c]
    ldreq r0, [sp, #0x50]
    ldreq r0, [r2, r0]
    blx r1
_L200bc84:
    b _L200bb00
_L200bc88:
    ldr r0, [sp]
    cmp r0, r2
    addeq sp, sp, #0xa4
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r1, sp, #0x44
    add r0, r2, #5
    bl func_0200b24c
    add r1, sp, #0x48
    bl func_0200b1c8
    b _L200b7ec
_L200bcb0:
    add r1, sp, #0x40
    add r0, r2, #1
    bl func_0200b1c8
    ldr r2, [sb, #0x18]
    ldr r1, [sp, #0x40]
    mov r4, r0
    add r0, r2, r1
    ldr r2, [r0, #8]
    cmp r2, #0
    beq _L200bcf4
    ldr r0, [r0]
    ldr r1, [sb, #4]
    cmp r1, r0
    streq r2, [sb, #8]
    beq _L200bcf4
    mvn r1, #0
    blx r2
_L200bcf4:
    b _L200b8b0
_L200bcf8:
    ldr r0, [sp]
    cmp r0, r2
    addeq sp, sp, #0xa4
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r1, sp, #0x34
    add r0, r2, #1
    bl func_0200b24c
    add r1, sp, #0x38
    bl func_0200b24c
    add r1, sp, #0x3c
    bl func_0200b1c8
    ldr r1, [sp, #0x34]
    add r0, r0, r1, lsl #2
    b _L200b7ec
_L200bd30:
    add r1, sp, #0x24
    add r0, r2, #1
    and r5, r7, #0x20
    bl func_0200b1c8
    add r1, sp, #0x28
    bl func_0200b1c8
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r4, [r0, #3]
    orr r1, r2, r1, lsl #8
    orr r2, r1, r3, lsl #16
    add r1, sp, #0x2c
    add r0, r0, #4
    orr r4, r2, r4, lsl #24
    bl func_0200b1c8
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    cmp r5, #0
    ldrb r3, [r0, #2]
    orr r1, r2, r1, lsl #8
    ldrb r6, [r0, #3]
    add r5, r0, #4
    ldrne r0, [sp, #0x24]
    orr r1, r1, r3, lsl #16
    addne r0, sb, r0, lsl #2
    orr r2, r1, r6, lsl #24
    ldrne r3, [r0, #0x1c]
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x24]
    ldreq r3, [r1, r0]
    ldr r0, [sp, #0x28]
    ldr r1, [sp, #0x2c]
    add r0, r3, r0
    add r1, r4, r1
    blx r2
    b _L200bb00
_L200bdc4:
    add r1, sp, #0x14
    add r0, r2, #1
    and r5, r7, #0x20
    bl func_0200b1c8
    add r1, sp, #0x1c
    bl func_0200b1c8
    ldrb r2, [r0], #1
    add r1, sp, #0x18
    and r4, r2, #0x20
    bl func_0200b1c8
    add r1, sp, #0x20
    bl func_0200b1c8
    cmp r5, #0
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r6, [r0, #3]
    add r5, r0, #4
    ldrne r0, [sp, #0x14]
    orr r1, r2, r1, lsl #8
    addne r0, sb, r0, lsl #2
    ldrne r0, [r0, #0x1c]
    orr r1, r1, r3, lsl #16
    orr r2, r1, r6, lsl #24
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #0x14]
    ldreq r0, [r1, r0]
    cmp r4, #0
    ldrne r1, [sp, #0x18]
    ldreq r3, [sb, #0x18]
    addne r1, sb, r1, lsl #2
    ldrne r4, [r1, #0x1c]
    ldreq r1, [sp, #0x18]
    ldreq r4, [r3, r1]
    ldr r3, [sp, #0x1c]
    ldr r1, [sp, #0x20]
    add r0, r0, r3
    add r1, r4, r1
    blx r2
    b _L200bb00
_L200be64:
    add r1, sp, #8
    add r0, r2, #1
    and r4, r7, #0x20
    bl func_0200b1c8
    ldrb r2, [r0], #1
    add r1, sp, #0xc
    and r6, r2, #0x20
    bl func_0200b1c8
    add r1, sp, #0x10
    bl func_0200b24c
    ldrb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r3, [r0, #2]
    ldrb r5, [r0, #3]
    orr r1, r2, r1, lsl #8
    orr r1, r1, r3, lsl #16
    cmp r4, #0
    add r11, r0, #4
    ldrne r0, [sp, #8]
    orr r5, r1, r5, lsl #24
    addne r0, sb, r0, lsl #2
    ldrne r4, [r0, #0x1c]
    ldreq r1, [sb, #0x18]
    ldreq r0, [sp, #8]
    ldreq r4, [r1, r0]
    cmp r6, #0
    ldrne r0, [sp, #0xc]
    ldreq r1, [sb, #0x18]
    addne r0, sb, r0, lsl #2
    ldrne r0, [r0, #0x1c]
    ldreq r0, [sp, #0xc]
    ldreq r0, [r1, r0]
    ldr r1, [sp, #0x10]
    add r4, r4, r0
    bl func_0200db54
    movs r6, r0
    mvn r10, #0
    beq _L200bf18
_L200befc:
    ldr r0, [sp, #0x10]
    mov r1, r10
    sub r4, r4, r0
    mov r0, r4
    blx r5
    subs r6, r6, #1
    bne _L200befc
_L200bf18:
    b _L200b98c
_L200bf1c:
    add r1, sp, #4
    add r0, r2, #1
    bl func_0200b1c8
    b _L200b7ec
_L200bf2c:
    bl func_0200c55c
_L200bf30:
    tst r7, #0x80
    movne r0, #0
    strne r0, [r8, #8]
    b _L200b728
}
// rom: 0x200bf40 __cweh_ExecuteCleanupActions_tail
extern "C" asm void func_0200bf40(void)
{
    add sp, sp, #0xa4
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
// rom: 0x200bf48 __cweh_FindCatchAction
extern "C" asm u32 func_0200bf48(void* ctx, void* frame)
{
    stmfd sp!, {r4, r5, lr}
    sub sp, sp, #0x8c
    ldr r2, [r1]
    mov r4, r0
    str r2, [sp, #4]
    ldr r0, [r1, #4]
    add ip, sp, #0x38
    str r0, [sp, #8]
    ldr r0, [r1, #8]
    add lr, r4, #0x1c
    str r0, [sp, #0xc]
    ldr r0, [r1, #0xc]
    mov r5, #5
    str r0, [sp, #0x10]
    ldr r0, [r1, #0x10]
    str r0, [sp, #0x14]
    ldr r0, [r1, #0x14]
    str r0, [sp, #0x18]
    ldr r0, [r4]
    str r0, [sp, #0x1c]
    ldr r0, [r4, #4]
    str r0, [sp, #0x20]
    ldr r0, [r4, #8]
    str r0, [sp, #0x24]
    ldr r0, [r4, #0xc]
    str r0, [sp, #0x28]
    ldr r0, [r4, #0x10]
    str r0, [sp, #0x2c]
    ldr r0, [r4, #0x14]
    str r0, [sp, #0x30]
    ldr r0, [r4, #0x18]
    str r0, [sp, #0x34]
_L200bfc8:
    ldmia lr!, {r0, r1, r2, r3}
    stmia ip!, {r0, r1, r2, r3}
    subs r5, r5, #1
    bne _L200bfc8
    add r5, sp, #4
    ldr r1, [lr]
    mov r0, r5
    str r1, [ip]
    bl func_0200b43c
_L200bfec:
    cmp r0, #0x12
    addls pc, pc, r0, lsl #2
    b _L200c044
    b _L200c050
    b _L200c044
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c05c
    b _L200c044
    b _L200c050
    b _L200c050
    b _L200c050
    b _L200c050
_L200c044:
    add sp, sp, #0x8c
    mov r0, #0
    ldmia sp!, {r4, r5, pc}
_L200c050:
    mov r0, r5
    bl func_0200b458
    b _L200bfec
_L200c05c:
    ldr r0, [sp, #0xc]
    add r1, sp, #0
    add r0, r0, #1
    bl func_0200b1c8
    ldr ip, [sp, #0x34]
    ldr r3, [sp]
    mov r1, #0
    add r0, ip, r3
    ldr r2, [r0, #4]
    str r2, [r4]
    ldr r2, [ip, r3]
    str r2, [r4, #4]
    str r1, [r4, #8]
    str r0, [r4, #0xc]
    add sp, sp, #0x8c
    ldmia sp!, {r4, r5, pc}
}
// rom: 0x0200c09c __cweh_MatchCatchTypeList
// The list is {u32 count; u32 pad[2]; u32 types[]} at r1, and the walk is a plain counted loop
// over it - `for` rather than a do/while, because only the `for` hoists the count test to the
// ROM's unsigned `bls` above the loop body.  Each entry is a little-endian 32-bit type number
// assembled from four separate byte loads, and the top byte is also passed to the matcher in
// r3 as a fourth argument (which is why it is re-read rather than reused).  A non-zero answer
// ends the walk with 1; an empty list falls out to 0.  The `&scratch` third argument is the
// stack word the matcher writes through - it is the `sub sp,#4` this function carries.
extern "C" s32 func_0200c09c(u32 type, u32* list)
{
    u8* e = (u8*)list[3];
    u32 i;
    u32 scratch;
    for (i = 0; i < list[0]; i++) {
        u32 hi = e[3];
        u32 v = (u32)e[0] | ((u32)e[1] << 8) | ((u32)e[2] << 16) | (hi << 24);
        if (func_0200c594(type, v, &scratch, hi) != 0) {
            return 1;
        }
        e += 4;
    }
    return 0;
}
// rom: 0x0200c11c __cweh_EnterCatchBlock
// Hand the context to the unwinder first (its third argument is the landing word, so the
// `mov r2, r4` up front belongs to that call), then lay the catch frame out at f24 + f8:
// three saved context words at +0/+4/+8, the landing word at +20, and finally the jump to
// *(u32*)b + f4.  The four stores are issued in the order f4, f0, f8, entry; the two loads
// that feed them are re-issued rather than kept, which is the compiler's choice, not the
// source's.
//
extern "C" asm void func_0200c11c(CatchContext* ctx, void* b, CatchFrame* fr, void* entry)
{
 stmfd sp!, {r3, r4, r5, r6, r7, lr}
 mov r4, r3
 mov r5, r2
 mov r2, r4
 mov r7, r0
 mov r6, r1
 bl func_0200b714
 ldr r2, [r7, #0x18]
 ldr r1, [r5, #8]
 ldr r0, [r7, #4]
 add r3, r2, r1
 str r0, [r2, r1]
 ldr r1, [r7]
 mov r0, r7
 str r1, [r3, #4]
 ldr r2, [r7, #8]
 mov r1, r6
 str r2, [r3, #8]
 str r4, [r3, #0x14]
 ldr r3, [r6]
 ldr r2, [r5, #4]
 add r2, r3, r2
 bl func_0200ca80
 ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
// The unwinder's frame loop over a private copy of the frame info and thrower context.  The
// action type picks: 12 = a typed catch record (type word, landing, selector) handed to the
// type matcher - a hit returns; 15 = a catch-type list that, when the thrown type is not in
// it, enters the catch block; 1, 14 and unknown types are fatal; everything else unwinds one
// more action/frame.  Returns the cursor of the action that matched.
// rom: 0x0200c17c __cweh_FindHandler
extern "C" u32* func_0200c17c(void* ctx, void* info, void* out)
{
    CwehCatchRec rec;
    CatchFrame frame;
    CwehState st;
    s32 type;
    st.info = *(CwehExInfo*)info;
    st.ctx = *(CwehThrowCtx*)ctx;
    type = func_0200b43c((int)&st);
    for (;;) {
        switch (type) {
        case 12: {
            u8* p = st.info.cursor;
            rec.type = (u32)p[1] | ((u32)p[2] << 8) | ((u32)p[3] << 16) | ((u32)p[4] << 24);
            p = func_0200b24c(p + 5, &rec.landing);
            func_0200b1c8((s8*)p, &rec.selector);
            if (((s32 (*)(u32, u32, void*))func_0200c594)(((CatchContext*)ctx)->f0, rec.type, out) == 0) {
                break;
            }
            goto done;
        }
        case 15: {
            u8* p = func_0200b24c(st.info.cursor + 1, &frame.w0);
            p = func_0200b24c(p, &frame.f4);
            frame.types = func_0200b1c8((s8*)p, &frame.f8);
            if (func_0200c09c(((CatchContext*)ctx)->f0, &frame.w0) == 0) {
                func_0200c11c((CatchContext*)ctx, info, &frame, st.info.cursor);
            }
            break;
        }
        case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        case 11: case 13: case 16: case 17: case 18: case 19:
            break;
        default:
            func_0200c55c();
            goto done;
        }
        type = func_0200b458(&st);
    }
done:
    return (u32*)st.info.cursor;
}
// rom: 0x0200c358 __cweh_SaveCatchInfo
// The three saved context words into the frame, then the two relocation words.  The branch is
// not a type test: it reads the first byte of the *name blob* at f0 and compares it against 42,
// which is the '(' that opens a mangled type name.  So the test separates a type described by
// its own name (two relocation words, the second reached through f4) from one described by a
// table entry (a single relocation word, and the pointer slot at +12 points at the following
// word).  Both arms add the same `base`.
extern "C" void func_0200c358(void* ctx, u32 off, u32 base)
{
    u32* c = (u32*)ctx;
    u32* p = (u32*)(c[0x18 / 4] + off);
    p[0] = c[1];
    p[1] = c[0];
    p[2] = c[2];
    if (*(u8*)c[0] != 42) {
        p[3] = c[1] + base;
    } else {
        p[3] = (u32)(p + 4);
        p[4] = *(u32*)c[1] + base;
    }
}
// The throw path.  Look up the frame info for the throw site (none is fatal), parse its
// header, publish the selector into f12 - taking the slow path at 0x0200bf48 when there is no
// enclosing frame - find a handler, decode its catch record, run the cleanups down to it,
// save the catch info and transfer to the landing pad.
// rom: 0x0200c3b4 __cweh_ThrowImpl
extern "C" void func_0200c3b4(void* ctx, void* b)
{
    u32 catchInfo;
    CwehExInfo info;
    CwehCatchRec rec;
    u8* p;
    u8* handler;

    func_0200b334(F(u32, ctx, 0x10), &info);
    if (info.data == 0) {
        func_0200c55c();
    }
    func_0200c998(ctx, &info);
    if (F(u32, ctx, 0) != 0) {
        F(u32, ctx, 0xc) = 0;
    } else {
        F(u32, ctx, 0xc) = func_0200bf48(ctx, &info);
        if (F(u32, ctx, 0xc) == 0) {
            func_0200c55c();
        }
    }
    handler = (u8*)func_0200c17c(ctx, &info, &catchInfo);
    rec.type = (u32)handler[1] | ((u32)handler[2] << 8) | ((u32)handler[3] << 16) | ((u32)handler[4] << 24);
    p = func_0200b24c(handler + 5, &rec.landing);
    func_0200b1c8((s8*)p, &rec.selector);
    func_0200b714(ctx, &info, (u32)handler);
    func_0200c358(ctx, rec.selector, catchInfo);
    func_0200ca80(ctx, &info, info.base + rec.landing);
}
