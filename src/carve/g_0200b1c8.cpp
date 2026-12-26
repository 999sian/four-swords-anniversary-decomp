#include "cweh_action_types.h"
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
u32 func_0200db54(u32, u32);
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
// Moves the walk to the next action and returns its type. After a frame's last action it unwinds to the
// caller's frame; CWEH_NO_ACTION = no frame left or a bad action. The operands are only read to find the
// action's end, and branches are followed.
// The operands are declared last first in each case: that is the ROM's stack order.
// rom: 0x200b458 __cweh_SkipAction
extern "C" s32 func_0200b458(void* ctx)
{
    CwehState* walk = (CwehState*)ctx;
    u8* p;
    for (;;) {
        p = walk->info.cursor;
        if (p != 0 && !(*p & CWEH_LAST)) {
            break;
        }
        __cweh_FindFunctionExceptionInfo(__cweh_RestoreCalleeSavedRegs(&walk->ctx, walk), &walk->info);
        if (walk->info.data == 0) {
            return CWEH_NO_ACTION;
        }
        __cweh_ParseFrameHeader(&walk->ctx, &walk->info);
        if (walk->info.cursor == 0) {
            continue;
        }
        goto followBranches;
    }
    switch (*p & CWEH_TYPE_MASK) {
    case CWEH_DESTROY_LOCAL: {
        s32 local;
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p + 1, &local) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_LOCAL_COND: {
        s32 local, cond;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &cond);
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p, &local) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_LOCAL_PTR: {
        s32 pointer;
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p + 1, &pointer) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_LOCAL_ARRAY: {
        u32 stride, count;
        s32 array;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &array);
        p = __cweh_ReadUnsignedVarInt(p, &count);
        walk->info.cursor = __cweh_ReadUnsignedVarInt(p, &stride) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_BASE: {
        s32 offset, object;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &object);
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p, &offset) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_MEMBER: {
        s32 offset, object;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &object);
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p, &offset) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_MEMBER_COND: {
        s32 offset, object, cond;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &cond);
        p = __cweh_ReadSignedVarInt((s8*)p, &object);
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p, &offset) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_MEMBER_ARRAY: {
        u32 stride, count;
        s32 offset, object;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &object);
        p = __cweh_ReadSignedVarInt((s8*)p, &offset);
        p = __cweh_ReadUnsignedVarInt(p, &count);
        walk->info.cursor = __cweh_ReadUnsignedVarInt(p, &stride) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DELETE_PTR: {
        s32 pointer;
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p + 1, &pointer) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DELETE_PTR_COND: {
        s32 pointer, cond;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &cond);
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p, &pointer) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_CATCH: {
        s32 selector;
        u32 landing;
        p = __cweh_ReadUnsignedVarInt(p + 5, &landing);     // after the caught type's address
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p, &selector);
        break;
    }
    case CWEH_ACTIVE_CATCH: {
        s32 catchInfo;
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p + 1, &catchInfo);
        break;
    }
    case CWEH_SPECIFICATION: {
        s32 catchInfo;
        u32 landing, typeCount;
        p = __cweh_ReadUnsignedVarInt(p + 1, &typeCount);
        p = __cweh_ReadUnsignedVarInt(p, &landing);
        p = __cweh_ReadSignedVarInt((s8*)p, &catchInfo);
        walk->info.cursor = p + typeCount * 4;
        break;
    }
    case CWEH_DESTROY_VLA: {
        s32 argOffset, offset, object;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &object);
        p = __cweh_ReadSignedVarInt((s8*)p, &offset);
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p + 4, &argOffset) + CWEH_CODE_ADDR;   // after an address
        break;
    }
    case CWEH_DESTROY_MEMBER_PAIR: {
        s32 offset2, offset1, object2, object1;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &object1);
        p = __cweh_ReadSignedVarInt((s8*)p, &offset1);
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &object2);  // after its flags
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p, &offset2) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_SIZED_ARRAY: {
        u32 stride;
        s32 size, array;
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &array);
        p = __cweh_ReadSignedVarInt((s8*)p + 1, &size);     // after its flags
        walk->info.cursor = __cweh_ReadUnsignedVarInt(p, &stride) + CWEH_CODE_ADDR;
        break;
    }
    case CWEH_DESTROY_PARTIAL_ARRAY: {
        s32 record;
        walk->info.cursor = __cweh_ReadSignedVarInt((s8*)p + 1, &record);
        break;
    }
    default:
        return CWEH_NO_ACTION;
    }
followBranches:
    while ((*walk->info.cursor & CWEH_TYPE_MASK) == CWEH_BRANCH) {
        s32 offset;
        __cweh_ReadSignedVarInt((s8*)walk->info.cursor + 1, &offset);
        walk->info.cursor += offset;
    }
    return *walk->info.cursor & CWEH_TYPE_MASK;
}

#include "cweh_actions.h"

// Run cleanups until we reach the selected catch or specification. The compiler
// emits an unreachable epilogue at 0x0200bf40 after the loop's back edge.
// Decode each case in place: inlining separate cleanup functions changes the
// order of the decoder output slots. As in the unexpected handler, throwing
// while unwinding terminates. The linker does not place the exception tables.
#pragma opt_propagation off
// rom: 0x0200b714 __cweh_ExecuteCleanupActions
extern "C" void func_0200b714(void* context, void* frame, u32 top)
{
#pragma exceptions on
#pragma exception_terminate
    CwehThrowCtx* ctx = (CwehThrowCtx*)context;
    CwehExInfo* info = (CwehExInfo*)frame;
    for (;;) {
        u8* p = info->cursor;
        if (p == 0) {
            __cweh_FindFunctionExceptionInfo(__cweh_RestoreCalleeSavedRegs(ctx, info), info);
            if (info->data == 0) {
                __cweh_Terminate();
            }
            __cweh_ParseFrameHeader(ctx, info);
            p = info->cursor;
            if (p == 0) {
                continue;
            }
        }
        u8 action = *p;
        switch (action & CWEH_TYPE_MASK) {
        case CWEH_BRANCH: {
            s32 offset;
            __cweh_ReadSignedVarInt((s8*)p + 1, &offset);
            info->cursor += offset;
            break;
        }
        case CWEH_DESTROY_LOCAL: {
            s32 local;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &local);
            ((CwehDtor)CWEH_WORD(p))((u8*)ctx->f18 + local, -1);
            info->cursor = p + CWEH_CODE_ADDR;
            break;
        }
        case CWEH_DESTROY_LOCAL_COND: {
            s32 local, condition;
            u32 inReg = action & CWEH_CONDITION_REGISTER;
            CwehDtor fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &condition);
            p = __cweh_ReadSignedVarInt((s8*)p, &local);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            if (inReg ? (u8)ctx->regs.reg[condition] : *((u8*)ctx->f18 + condition)) {
                fn((u8*)ctx->f18 + local, -1);
            }
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_LOCAL_PTR: {
            s32 pointer;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            CwehDtor fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &pointer);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            fn((u8*)CWEH_OBJECT(ctx, inReg, pointer), -1);
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_LOCAL_ARRAY: {
            u32 stride, elements;
            s32 array;
            u8* ptr;
            CwehDtor fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &array);
            p = __cweh_ReadUnsignedVarInt(p, &elements);
            p = __cweh_ReadUnsignedVarInt(p, &stride);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            u32 count = elements;
            ptr = (u8*)ctx->f18 + array + count * stride;
            if (count) {
                do {
                    ptr -= stride;
                    fn(ptr, -1);
                } while (--count);
            }
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_BASE: {
            s32 offset, object;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            CwehDtor fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &object);
            p = __cweh_ReadSignedVarInt((s8*)p, &offset);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            fn((u8*)CWEH_OBJECT(ctx, inReg, object) + offset, 0);
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_MEMBER: {
            s32 offset, object;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            CwehDtor fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &object);
            p = __cweh_ReadSignedVarInt((s8*)p, &offset);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            fn((u8*)CWEH_OBJECT(ctx, inReg, object) + offset, -1);
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_MEMBER_COND: {
            s32 offset, object, condition;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            CwehDtor fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &condition);
            p = __cweh_ReadSignedVarInt((s8*)p, &object);
            p = __cweh_ReadSignedVarInt((s8*)p, &offset);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            if ((action & CWEH_CONDITION_REGISTER) ? (short)ctx->regs.reg[condition] : *(short*)((u8*)ctx->f18 + condition)) {
                fn((u8*)CWEH_OBJECT(ctx, inReg, object) + offset, -1);
            }
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_MEMBER_ARRAY: {
            u32 stride, elements;
            s32 offset, object;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            u8* ptr;
            CwehDtor fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &object);
            p = __cweh_ReadSignedVarInt((s8*)p, &offset);
            p = __cweh_ReadUnsignedVarInt(p, &elements);
            p = __cweh_ReadUnsignedVarInt(p, &stride);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            if (inReg) {
                ptr = (u8*)ctx->regs.reg[object] + offset;
            } else {
                ptr = *(u8**)(ctx->f18 + object) + offset;
            }
            u32 count = elements;
            ptr += count * stride;
            if (count) {
                do {
                    ptr -= stride;
                    fn(ptr, -1);
                } while (--count);
            }
            info->cursor = p;
            break;
        }
        case CWEH_DELETE_PTR: {
            s32 pointer;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            CwehDelete fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &pointer);
            fn = (CwehDelete)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            fn((void*)CWEH_OBJECT(ctx, inReg, pointer));
            info->cursor = p;
            break;
        }
        case CWEH_DELETE_PTR_COND: {
            s32 pointer, condition;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            CwehDelete fn;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &condition);
            p = __cweh_ReadSignedVarInt((s8*)p, &pointer);
            fn = (CwehDelete)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            if ((action & CWEH_CONDITION_REGISTER) ? (u8)ctx->regs.reg[condition] : *((u8*)ctx->f18 + condition)) {
                fn((void*)CWEH_OBJECT(ctx, inReg, pointer));
            }
            info->cursor = p;
            break;
        }
        case CWEH_CATCH: {
            s32 selector;
            u32 landing;
            if (top == (u32)p) {
                return;
            }
            p = __cweh_ReadUnsignedVarInt(p + 5, &landing);
            info->cursor = __cweh_ReadSignedVarInt((s8*)p, &selector);
            break;
        }
        case CWEH_ACTIVE_CATCH: {
            s32 catchInfo;
            u32* rec;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &catchInfo);
            rec = (u32*)(ctx->f18 + catchInfo);
            // A rethrow transfers ownership of the destructor to the thrower.
            if (rec[2]) {
                if (ctx->f4 == rec[0]) {
                    ctx->f8 = rec[2];
                } else {
                    ((CwehDtor)rec[2])((u8*)rec[0], -1);
                }
            }
            info->cursor = p;
            break;
        }
        case CWEH_SPECIFICATION: {
            s32 catchInfo;
            u32 landing, typeCount;
            if (top == (u32)p) {
                return;
            }
            p = __cweh_ReadUnsignedVarInt(p + 1, &typeCount);
            p = __cweh_ReadUnsignedVarInt(p, &landing);
            p = __cweh_ReadSignedVarInt((s8*)p, &catchInfo);
            info->cursor = p + typeCount * 4;
            break;
        }
        case CWEH_DESTROY_VLA: {
            CwehOffsets argument, member;
            u32 base;
            CwehPairDtor fn;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &member.first);
            p = __cweh_ReadSignedVarInt((s8*)p, &member.second);
            base = CWEH_WORD(p);
            p = __cweh_ReadSignedVarInt((s8*)p + CWEH_CODE_ADDR, &argument.first);
            fn = (CwehPairDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            fn((u8*)CWEH_OBJECT(ctx, inReg, member.first) + member.second, (u8*)base + argument.first);
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_MEMBER_PAIR: {
            CwehOffsets offsets, objects;
            u32 inReg2;
            CwehPairDtor fn;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &objects.first);
            p = __cweh_ReadSignedVarInt((s8*)p, &offsets.first);
            inReg2 = *p++ & CWEH_OBJECT_REGISTER;
            p = __cweh_ReadSignedVarInt((s8*)p, &objects.second);
            p = __cweh_ReadSignedVarInt((s8*)p, &offsets.second);
            fn = (CwehPairDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            u8* first = (u8*)CWEH_OBJECT(ctx, inReg, objects.first);
            u8* second = (u8*)CWEH_OBJECT(ctx, inReg2, objects.second);
            fn(first + offsets.first, second + offsets.second);
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_SIZED_ARRAY: {
            u32 stride;
            s32 byteCount, array;
            u8* ptr;
            CwehDtor fn;
            u32 count, inReg2;
            u32 inReg = action & CWEH_OBJECT_REGISTER;
            u32 size;
            p = __cweh_ReadSignedVarInt((s8*)p + 1, &array);
            inReg2 = *p++ & CWEH_OBJECT_REGISTER;
            p = __cweh_ReadSignedVarInt((s8*)p, &byteCount);
            p = __cweh_ReadUnsignedVarInt(p, &stride);
            fn = (CwehDtor)CWEH_WORD(p);
            p += CWEH_CODE_ADDR;
            if (inReg) {
                ptr = (u8*)ctx->regs.reg[array];
            } else {
                ptr = *(u8**)(ctx->f18 + array);
            }
            size = CWEH_OBJECT(ctx, inReg2, byteCount);
            ptr += size;
            count = func_0200db54(size, stride);
            if (count) {
                do {
                    ptr -= stride;
                    fn(ptr, -1);
                } while (--count);
            }
            info->cursor = p;
            break;
        }
        case CWEH_DESTROY_PARTIAL_ARRAY: {
            s32 record;
            info->cursor = __cweh_ReadSignedVarInt((s8*)p + 1, &record);
            break;
        }
        default:
            __cweh_Terminate();
        }
        if (action & CWEH_LAST) {
            info->cursor = 0;
        }
    }
}
#pragma exceptions reset
#pragma opt_propagation reset
#undef CWEH_WORD
#undef CWEH_OBJECT
// rom: 0x200bf48 __cweh_FindCatchAction
extern "C" u32 func_0200bf48(void* ctx, void* info)
{
    s32 sel;
    CwehState st;
    s32 type;
    u32 base;
    s32 off;
    u32 p;
    st.info = *(CwehExInfo*)info;
    st.ctx = *(CwehThrowCtx*)ctx;
    type = func_0200b43c((int)&st);
    for (;;) {
        switch (type) {
        case 1: case 14:
        default:
            return 0;
        case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        case 11: case 12: case 15: case 16: case 17: case 18:
            type = func_0200b458(&st);
            continue;
        case 13:
            break;
        }
        break;
    }
    func_0200b1c8((s8*)(st.info.cursor + 1), &sel);
    base = st.ctx.f18;
    off = sel;
    p = base + off;
    ((CatchContext*)ctx)->f0 = *(u32*)(p + 4);
    ((CatchContext*)ctx)->f4 = *(u32*)(base + off);
    ((CatchContext*)ctx)->f8 = 0;
    ((CatchContext*)ctx)->fc = p;
    return p;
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
// A disallowed exception specification runs the pending cleanups up to this action,
// saves the exception in the handler's frame, then transfers to its landing address.
// Cleanup occurs during unwinding, so the compiler's termination mode applies here.
// Its exception-table sections are not placed by the original linker script.
extern "C" void func_0200c11c(CatchContext* ctx, void* b, CatchFrame* fr, void* entry)
{
#pragma exceptions on
#pragma exception_terminate
    func_0200b714(ctx, b, (u32)entry);
    CwehExInfo* p = (CwehExInfo*)(ctx->f18 + fr->f8);
    p->base = ctx->f4;
    p->data = (u8*)ctx->f0;
    p->cursor = (u8*)ctx->f8;
    p->f14 = (u32)entry;
    func_0200ca80(ctx, b, ((CwehExInfo*)b)->base + fr->f4);
}
#pragma exceptions reset
// Finds the catch block for a thrown exception. Walks the actions of the throwing frame and of its callers,
// on copies of the frame info and context, and returns the CWEH_CATCH action whose type matches
// (baseOffset: see __cweh_TypeMatches). Runs no cleanups, with one exception: a function whose exception
// specification doesn't allow the type is unwound to its handler right here. No handler terminates.
// rom: 0x0200c17c __cweh_FindHandler
extern "C" u32* func_0200c17c(void* ctx, void* info, void* baseOffset)
{
    CwehCatchRec caught;
    CatchFrame spec;
    CwehState walk;
    s32 type;
    walk.info = *(CwehExInfo*)info;
    walk.ctx = *(CwehThrowCtx*)ctx;
    type = __cweh_CurrentActionType((int)&walk);
    for (;;) {
        switch (type) {
        case CWEH_CATCH: {
            u8* p = walk.info.cursor;
            caught.type = (u32)p[1] | ((u32)p[2] << 8) | ((u32)p[3] << 16) | ((u32)p[4] << 24);
            p = __cweh_ReadUnsignedVarInt(p + 5, &caught.landing);
            __cweh_ReadSignedVarInt((s8*)p, &caught.selector);
            if (((s32 (*)(u32, u32, void*))__cweh_TypeMatches)(((CatchContext*)ctx)->f0, caught.type, baseOffset) == 0) {
                break;
            }
            goto done;
        }
        case CWEH_SPECIFICATION: {
            u8* p = __cweh_ReadUnsignedVarInt(walk.info.cursor + 1, &spec.w0);  // number of types
            p = __cweh_ReadUnsignedVarInt(p, &spec.f4);                         // landing offset
            spec.types = __cweh_ReadSignedVarInt((s8*)p, &spec.f8);             // catch info's place in the frame
            if (__cweh_IsTypeInList(((CatchContext*)ctx)->f0, &spec.w0) == 0) {
                __cweh_EnterUnexpectedHandler((CatchContext*)ctx, info, &spec, walk.info.cursor);
            }
            break;
        }
        case CWEH_END_OF_LIST:
        case CWEH_DESTROY_LOCAL:
        case CWEH_DESTROY_LOCAL_COND:
        case CWEH_DESTROY_LOCAL_PTR:
        case CWEH_DESTROY_LOCAL_ARRAY:
        case CWEH_DESTROY_BASE:
        case CWEH_DESTROY_MEMBER:
        case CWEH_DESTROY_MEMBER_COND:
        case CWEH_DESTROY_MEMBER_ARRAY:
        case CWEH_DELETE_PTR:
        case CWEH_DELETE_PTR_COND:
        case CWEH_ACTIVE_CATCH:
        case CWEH_DESTROY_VLA:
        case CWEH_DESTROY_MEMBER_PAIR:
        case CWEH_DESTROY_SIZED_ARRAY:
        case CWEH_DESTROY_PARTIAL_ARRAY:
            break;
        default:    // CWEH_BRANCH, CWEH_TERMINATE, CWEH_NO_ACTION
            __cweh_Terminate();
            goto done;
        }
        type = __cweh_NextAction(&walk);
    }
done:
    return (u32*)walk.info.cursor;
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
