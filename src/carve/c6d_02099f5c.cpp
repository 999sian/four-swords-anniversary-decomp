#include "../region.h"
#include "c6d_02099f5c.h"

struct LongFormat { unsigned char text[5]; };
struct ShortFormat { unsigned char text[4]; };
extern "C" LongFormat data_020ddba4;
extern "C" ShortFormat data_020ddba0;
extern "C" char data_0211c5bc[],data_0211c5c0[];

struct Pt { int x,y,z; };
// Record views measured from the ring header rather than from records[0].
struct RecV { unsigned char pad[8]; int x,y; unsigned char pad2[4]; int ax,ay; };
struct RecW { unsigned char pad[0xa]; short x,pad1,y; unsigned char pad2[4]; int ax,ay; };
struct GraphicsScanlineState { unsigned char pad[0x534]; int offsets[256]; };
extern "C" GraphicsScanlineState* g_graphicsScanlineState;
extern "C" int g_scanlineBandOffset0,g_scanlineBandOffset1,g_scanlineBandOffset2,g_scanlineBandOffset3;

// BG screen-data cell; palette writes go through the bitfield (u16 value, no re-extension).
struct ScreenCell { unsigned short tile : 10; unsigned short flip : 2; unsigned short pal : 4; };

// The solver returns this four-byte POD in r0, as two packed signed shorts.
struct Vec2 { short x, y; };
struct BoundsView { unsigned char pad[0x32]; short left; short unused; short top; };
struct PositionView { unsigned char pad[0x14]; BoundsView* bounds; unsigned char pad18[8]; short x, y; unsigned char pad24[8]; short dx, dy, absX, absY; };
// Solver history: two endpoints and three scalar values in each 24-byte record.
struct Record {
    unsigned short kind, pad;
    unsigned int first, second;
    int value, accumulatedX, accumulatedY;
};
// The ring contains 128 records; all three accumulators follow it at +0xc04.
struct Solver {
    unsigned char oldest, newest, active, previous;
    Record records[128];
    int distance, accumulatedX, accumulatedY;
};
struct Spawn { unsigned char bytes[4], f04, f05, f06, pad07; unsigned int f08; unsigned short f0c; unsigned char pad0e[10]; unsigned int f18; };
struct GxRegs { unsigned char pad[0x3000]; unsigned int fifo[0x400]; };
struct Block { int opcode, offset, unused, delta; };
extern "C" unsigned char g_sub[0x4000];
extern "C" unsigned char g_0217d23c[0x200];
// The existing workspace alias also owns the command counter and its block array.
#define g_commandCount (*(unsigned int*)(g_sub + 0x2f50))
#define g_commandBlocks ((Block*)(g_sub + 0x2f54))
extern "C" int data_0217d334;
extern "C" Block* func_0209b79c(void);
extern "C" void func_0209b7dc(Block* block, int index);
#define EXTERN_C_DECL extern "C"
extern "C" unsigned char g_0217c23c[0x1000];
extern "C" void* data_0211c140[];

extern "C" void GXx_SetMasterBrightness_(...);

extern "C" void func_02012de8(int);
extern "C" void G2x_SetBlendAlpha_(...);

extern "C" void GetWirelessSession(...);
extern "C" void func_02016de0(int,void (*)(void));
extern "C" void func_02013780(...);

extern "C" void Game_MgrCheck(...);
extern "C" void OS_EnableIrqMask(int);
extern "C" void GXS_LoadBGPltt(...);
extern "C" void NNS_G2dApplyOamManagerToHW(void*);
extern "C" int sprintf(char*,const char*,...);
extern "C" void func_020c34d0(void*);

extern "C" int func_02029a44(int);
extern "C" int func_02012bc0(Pt*,Pt*);
extern "C" void _ZdaPv(void*);
extern "C" void func_020922e0(...);
extern "C" void func_02015d0c(const void*,void*,unsigned int);
extern "C" void MI_CpuFill8(void*,unsigned int,unsigned int);
extern "C" void func_02016f78(int);
extern "C" void func_020139b4(...);
extern "C" void NNS_G2dResetOamManagerBuffer(void*);
extern "C" void* memchr(const void*,int,unsigned int);
extern "C" int NNSi_G2dOamManagerReserveRanges(void*,int,int,int);

extern "C" void func_02099fb8(void* self);
extern "C" void func_0209a060(void* self);
extern "C" Vec2 func_0209a3c4(void* self,int i);
extern "C" void func_0209a598(Solver* s);
extern "C" void func_0209a6a8(void* self);

// rom: 0x02099f5c func_02099f5c
extern "C" void func_02099f5c(PositionView* self)
{
    self->dx = self->x - self->bounds->left;
    self->dy = self->y - self->bounds->top;
    self->absX = func_02029a44(self->dx);
    self->absY = func_02029a44(self->dy);
}

// rom: 0x02099fa4 func_02099fa4
extern "C" void* func_02099fa4(void* self)
{
    func_02099fb8(self);
    return self;
}

// rom: 0x02099fb8 func_02099fb8
extern "C" void func_02099fb8(void* self)
{ *(unsigned short*)((char*)self + 0) = 0; *(unsigned int*)((char*)self + 8) = 0; *(unsigned int*)((char*)self + 4) = 0; *(unsigned int*)((char*)self + 12) = 0; *(unsigned int*)((char*)self + 20) = 0; *(unsigned int*)((char*)self + 16) = 0; }

// rom: 0x02099fd8 func_02099fd8
extern "C" void func_02099fd8(Record* self, const unsigned int* a, const unsigned int* b, int kind, int value, int accumulatedX, int accumulatedY)
{
    self->first = *a;
    self->second = *b;
    self->kind = kind;
    self->value = value;
    self->accumulatedX = accumulatedX;
    self->accumulatedY = accumulatedY;
}

// rom: 0x0209a008 func_0209a008
extern "C" bool func_0209a008(const Record* self, const unsigned int* a, const unsigned int* b)
{
    return self->first != *a || self->second != *b;
}

// rom: 0x0209a02c func_0209a02c
extern "C" void* func_0209a02c(void* self)
{
    Record* end = (Record*)((char*)self + 4 + 0xc00);
    Record* p = (Record*)((char*)self + 4);
    do {
        func_02099fa4(p);
        p = (Record*)((char*)p + 24);
    } while (p < end);
    func_0209a060(self);
    return self;
}

// rom: 0x0209a060 func_0209a060
extern "C" void func_0209a060(void* self)
{ *(unsigned char*)((char*)self + 1) = 0; *(unsigned char*)((char*)self + 0) = 0; *(unsigned char*)((char*)self + 3) = 0; *(unsigned char*)((char*)self + 2) = 0; *(unsigned int*)((char*)self + 3076) = 0; *(unsigned int*)((char*)self + 3084) = 0; *(unsigned int*)((char*)self + 3080) = 0; }

// rom: 0x0209a084 func_0209a084
extern "C" int func_0209a084(Solver* s, const int* a, const int* b, unsigned int kind, int value, short limit, short dx, short dy)
{
    if (s->active != 0) {
        if (func_0209a008(&s->records[s->newest], (const unsigned int*)a, (const unsigned int*)b)) {
            unsigned int pa = *a, pb = *b;
            s->accumulatedX += dx;
            s->accumulatedY += dy;
            pa -= s->accumulatedX << 8;
            pb -= s->accumulatedY << 8;
            if (func_0209a008(&s->records[s->newest], (const unsigned int*)&pa, (const unsigned int*)&pb)) {
                int prev = s->newest;
                s->newest = (unsigned char)(s->newest + 1) % 128;
                func_02099fd8(&s->records[s->newest], (const unsigned int*)a, (const unsigned int*)b, kind, value, s->accumulatedX, s->accumulatedY);
                if (s->distance < (limit << 12)) {
                    Pt p0 = {0, 0, 0};
                    p0.x = (int)*a / 16 - (s->accumulatedX << 4);
                    p0.y = (int)*b / 16 - (s->accumulatedY << 4);
                    Pt p1 = {0, 0, 0};
                    RecV* r = (RecV*)((unsigned char*)s + 24 * prev);
                    p1.x = r->x / 16;
                    p1.y = r->y / 16;
                    s->distance += func_02012bc0(&p0, &p1);
                }
                s->active++;
                if (s->active >= 128) {
                    if (s->newest == *&s->oldest)
                        s->previous = s->oldest = (unsigned char)(s->oldest + 1) % 128;
                    s->active = 128;
                }
                s->accumulatedY = 0;
                s->accumulatedX = 0;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        func_02099fd8(&s->records[s->newest], (const unsigned int*)a, (const unsigned int*)b, kind, value, dx, dy);
        s->active++;
    }
    return 1;
}

// rom: 0x0209a2e0 func_0209a2e0
extern "C" int func_0209a2e0(Solver* s,unsigned int* a,unsigned int* b,short d,short e,short f,short g)
{
    return func_0209a084(s,(int*)((unsigned char*)a+48),(int*)((unsigned char*)a+52),(unsigned int)b,d,e,f,g);
}

// rom: 0x0209a31c func_0209a31c
extern "C" void* func_0209a31c(unsigned char* self)
{
    return self + 4 + self[0] * 24;
}

// rom: 0x0209a330 func_0209a330
extern "C" Vec2 func_0209a330(unsigned char* self)
{
    return func_0209a3c4(self, self[0]);
}

// rom: 0x0209a358 func_0209a358
extern "C" Vec2 func_0209a358(unsigned char* self)
{
    int index = self[0];
    if (self[1] != self[0]) index = ((index + 1) % 128) & 0xff;
    return func_0209a3c4(self, index);
}

// rom: 0x0209a39c func_0209a39c
extern "C" Vec2 func_0209a39c(unsigned char* self)
{
    return func_0209a3c4(self, self[3]);
}

// rom: 0x0209a3c4 func_0209a3c4
extern "C" Vec2 func_0209a3c4(void* self,int i)
{
    Solver* s=(Solver*)self;
    RecW* r=(RecW*)((unsigned char*)s+24*i);
    Vec2 v;
    v.x=r->x;
    v.y=r->y;
    int ax=s->accumulatedX,ay=s->accumulatedY;
    if(s->newest!=i) {
        int j=((i+1)%128)&255;
        for(;;) {
            r=(RecW*)((unsigned char*)s+24*j);
            ax+=r->ax;
            ay+=r->ay;
            if(j==s->newest) break;
            j=((j+1)%128)&255;
        }
    }
    v.x=(short)(v.x+(short)(ax/256));
    v.y=(short)(v.y+(short)(ay/256));
    return v;
}

// rom: 0x0209a480 func_0209a480
extern "C" asm void func_0209a480(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x18
    mov r10, r0
    ldrb r2, [r10]
    ldrb r8, [r10, #1]
    mov sb, r1
    strb r2, [r10, #3]
    cmp r8, r2
    bne _L209a4b0
    bl func_0209a598
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L209a4b0:
    mov r0, #0
    mov r11, #0x18
    str r0, [r10, #0xc04]
    add r7, sp, #0xc
    mov r6, r0
    add r5, sp, #0
    mov r4, r11
_L209a4cc:
    mla lr, r8, r11, r10
    ldr ip, [lr, #0x14]
    ldr r3, [lr, #0x18]
    add r8, r8, #0x7f
    str r6, [r7]
    str r6, [r7, #4]
    str r6, [r7, #8]
    ldr r2, [lr, #8]
    mov r0, r8, lsr #0x1f
    mov r1, r2, asr #3
    add r1, r2, r1, lsr #28
    mov r1, r1, asr #4
    rsb r2, r0, r8, lsl #25
    sub r1, r1, ip, lsl #4
    str r1, [sp, #0xc]
    ldr r1, [lr, #0xc]
    add r0, r0, r2, ror #25
    and r8, r0, #0xff
    mov r0, r1, asr #3
    add r0, r1, r0, lsr #28
    mov r0, r0, asr #4
    sub r0, r0, r3, lsl #4
    mla r1, r8, r4, r10
    str r0, [sp, #0x10]
    str r6, [r5]
    str r6, [r5, #4]
    str r6, [r5, #8]
    ldr r3, [r1, #8]
    mov r0, r7
    mov r2, r3, asr #3
    add r2, r3, r2, lsr #28
    mov r2, r2, asr #4
    str r2, [sp]
    ldr r3, [r1, #0xc]
    mov r1, r5
    mov r2, r3, asr #3
    add r2, r3, r2, lsr #28
    mov r2, r2, asr #4
    str r2, [sp, #4]
    bl func_02012bc0
    ldr r1, [r10, #0xc04]
    add r0, r1, r0
    str r0, [r10, #0xc04]
    cmp r0, sb, lsl #12
    bge _L209a58c
    ldrb r0, [r10]
    cmp r8, r0
    bne _L209a4cc
_L209a58c:
    strb r8, [r10]
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0209a598 func_0209a598
extern "C" void func_0209a598(Solver* s)
{
    Pt b={0,0,0};
    RecV* p=(RecV*)((unsigned char*)s+24*s->oldest);
    b.x=p->x/16;
    b.y=p->y/16;
    Pt a={0,0,0};
    p=(RecV*)((unsigned char*)s+24*s->newest);
    a.x=p->x/16;
    a.y=p->y/16;
    s->distance=func_02012bc0(&b,&a);
}

// rom: 0x0209a63c Cls_0211c138__ct
extern "C" void* Cls_0211c138__ct(void* self)
{
    *(void***)self = data_0211c140;
    func_0209a6a8(self);
    return self;
}

// rom: 0x0209a65c Cls_0211c138_vf00
extern "C" void Cls_0211c138_vf00(void)
{ }

// rom: 0x0209a660 Cls_0211c138_vf01
extern "C" void* Cls_0211c138_vf01(void* self)
{
    _ZdaPv(self);
    return self;
}

// rom: 0x0209a674 func_0209a674
extern "C" void func_0209a674(Spawn* self, unsigned int a, unsigned int b)
{
    func_0209a6a8(self);
    self->f05 = 0;
    self->f06 = 0;
    self->f08 = b;
    self->f18 = a;
    self->f04 = 1;
}

// rom: 0x0209a6a8 func_0209a6a8
extern "C" void func_0209a6a8(void* self)
{ *(unsigned char*)((char*)self + 4) = 0; *(unsigned char*)((char*)self + 5) = 0; *(unsigned char*)((char*)self + 6) = 0; *(unsigned int*)((char*)self + 8) = 0; *(unsigned int*)((char*)self + 16) = 0; *(unsigned int*)((char*)self + 12) = 0; *(unsigned char*)((char*)self + 20) = 0; }

// rom: 0x0209a6cc func_0209a6cc
// OAM cell builder: attr01 word, attr2 halfword, then six tile indices from the kind's row.
struct SpriteCell { unsigned char pad[4]; unsigned char visible, wide, pad6[2]; unsigned int palette, x, y; unsigned char shown, pad15[3]; unsigned int kind; };
extern "C" const unsigned short data_020ddb80[][8];
// Both arms are identical; mwcc tail-merges them, leaving the ROM's empty affine-effect test.
static inline void SetOam(unsigned int* attr, unsigned int x, unsigned int y, unsigned int effect, int color, unsigned int name, unsigned int palette)
{
    if (effect == 0x100 || effect == 0x300)
        attr[0] = effect | ((y & 0xff) | (color << 13) | 0x40000000 | ((x & 0x1ff) << 16));
    else
        attr[0] = effect | ((y & 0xff) | (color << 13) | 0x40000000 | ((x & 0x1ff) << 16));
    ((unsigned short*)attr)[2] = name | (palette << 12);
}
extern "C" int func_0209a6cc(const SpriteCell* self, unsigned int* attr, unsigned short* tiles, unsigned int name)
{
    void* session = ((void* (*)(void))GetWirelessSession)();
    int ready = ((int (*)(void))Game_MgrCheck)();
    int shown = 0;
    if (self->shown != 0 && ready != 0) shown = 1;
    if (self->visible == 0) return 0;
    int n = ((int (*)(void*))func_020922e0)(session);
    if (n < 0) n = 0;
    int wide = self->wide ? 1 : 0;
    SetOam(attr, self->x, self->y, shown ? 0 : 0x200, wide, name, self->palette);
    tiles[0] = data_020ddb80[self->kind][0];
    tiles[1] = data_020ddb80[self->kind][1];
    tiles[2] = data_020ddb80[self->kind][n + 2];
    for (int i = 0; i < 3; i++)
        tiles[3 + i] = data_020ddb80[self->kind][n > i ? 7 : 6];
    return shown;
}

// rom: 0x0209a818 func_0209a818
extern "C" void func_0209a818(Spawn* self, unsigned short kind, const void* keys, const void* payload)
{
    self->f0c = kind;
    self->f04 = 0;
    func_02015d0c(keys, (char*)self + 5, 6);
    func_02015d0c(payload, (char*)self + 14, 24);
}

// rom: 0x0209a854 func_0209a854
extern "C" void func_0209a854(Spawn* self)
{
    self->f04 = 1;
    self->f0c = 0;
    MI_CpuFill8((char*)self + 5, 0, 6);
    MI_CpuFill8((char*)self + 14, 0, 24);
}

// rom: 0x0209a890 func_0209a890
extern "C" void func_0209a890(void)
{
    volatile GxRegs* g = (volatile GxRegs*)0x02fe0000;
    unsigned short scanline = *(volatile unsigned short*)0x04000006;
    g->fifo[0x3fe] = g->fifo[0x3fe] | 2;
}

// rom: 0x0209a8b8 func_0209a8b8
extern "C" void func_0209a8b8(void)
{
    int i=31;
    int* value=&g_scanlineBandOffset0;
    GraphicsScanlineState** state=&g_graphicsScanlineState;
    do {
        (*state)->offsets[i]=-*value;
        ++i;
    }while(i<63);
    value=&g_scanlineBandOffset1;
    i=63;
    do {
        (*state)->offsets[i]=-*value;
        ++i;
    }while(i<95);
    value=&g_scanlineBandOffset2;
    i=95;
    do {
        (*state)->offsets[i]=-*value;
        ++i;
    }while(i<127);
    value=&g_scanlineBandOffset3;
    i=127;
    do {
        (*state)->offsets[i]=-*value;
        ++i;
    }while(i<159);
}

// rom: 0x0209a974 func_0209a974
extern "C" void func_0209a974(int enabled)
{
    volatile unsigned short* ime=(volatile unsigned short*)0x04000208;
    if(enabled) {
        func_0209a8b8();
        func_02012de8(1);
        unsigned int unused=*ime;
        *ime=0;
        func_02016de0(2,func_0209a890);
        OS_EnableIrqMask(2);
        unused=*ime;
        *ime=1;
    } else {
        int i=0;
        int* value=&g_scanlineBandOffset0;
        GraphicsScanlineState** state=&g_graphicsScanlineState;
        do {
            (*state)->offsets[i]=*value;
            ++i;
        }while(i<256);
        func_02012de8(0);
        unsigned int unused=*ime;
        *ime=0;
        func_02016f78(2);
        unused=*ime;
        *ime=1;
    }
}

// rom: 0x0209aa2c func_0209aa2c
extern "C" void func_0209aa2c(int enabled)
{
    volatile unsigned int* control = (volatile unsigned int*)0x04001000;
    if (enabled) *control = (*control & ~0x1f00) | 0x1000;
    else *control = *control & ~0x1f00;
}

// rom: 0x0209aa58 func_0209aa58
extern "C" void (* const data_0211c148[4])();
extern "C" void (* const data_0211c158[4])();
extern "C" unsigned char data_0212c4a0[];
extern "C" void func_0209aa58(void)
{
    typedef void (*LoadFn)(unsigned int, unsigned int, unsigned int);
    struct LoadFunctions { LoadFn fn[4]; };
    struct Transfer { unsigned int size, offset, source; };
    struct SubDisplay {
        unsigned char pad[0xd8];
        unsigned int scroll[4][2];
        int brightness, plane1, plane2, alpha1, alpha2;
    };
    struct ChrCounts {
        unsigned char pad[0x3014];
        unsigned int count[4];
    };

    GXx_SetMasterBrightness_((void*)0x0400106c, ((SubDisplay*)g_0217d23c)->brightness);
    G2x_SetBlendAlpha_((void*)0x04001050, ((SubDisplay*)g_0217d23c)->plane1, ((SubDisplay*)g_0217d23c)->plane2, ((SubDisplay*)g_0217d23c)->alpha1, ((SubDisplay*)g_0217d23c)->alpha2);
    *(volatile unsigned int*)0x04001010 = (((SubDisplay*)g_0217d23c)->scroll[0][0] & 0x1ff) | ((0x1ffu << 16) & (((SubDisplay*)g_0217d23c)->scroll[0][1] << 16));
    *(volatile unsigned int*)0x04001014 = (((SubDisplay*)g_0217d23c)->scroll[1][0] & 0x1ff) | ((0x1ffu << 16) & (((SubDisplay*)g_0217d23c)->scroll[1][1] << 16));
    *(volatile unsigned int*)0x04001018 = (((SubDisplay*)g_0217d23c)->scroll[2][0] & 0x1ff) | ((0x1ffu << 16) & (((SubDisplay*)g_0217d23c)->scroll[2][1] << 16));
    *(volatile unsigned int*)0x0400101c = (((SubDisplay*)g_0217d23c)->scroll[3][0] & 0x1ff) | ((0x1ffu << 16) & (((SubDisplay*)g_0217d23c)->scroll[3][1] << 16));

    unsigned int mainIndex = 0;
    unsigned int count = *(unsigned int*)(g_sub + 0x2fe0);
    LoadFunctions single = *(const LoadFunctions*)data_0211c148;
    LoadFunctions multi = *(const LoadFunctions*)data_0211c158;

    if (mainIndex < count) do {
        Transfer* t = (Transfer*)(g_sub + 0x2fe4);
        func_02013780(t[mainIndex].source, t[mainIndex].offset, t[mainIndex].size);
        count = *(unsigned int*)(g_sub + 0x2fe0);
        ++mainIndex;
    } while (mainIndex < count);

    unsigned int i = 0;
    count = *(unsigned int*)(g_sub + 0x2fac);
    *(unsigned int*)(g_sub + 0x2fe0) = 0;
    if (i < count) do {
        Transfer* t = (Transfer*)(g_sub + 0x2fb0);
        GXS_LoadBGPltt(t[i].source, t[i].offset, t[i].size);
        count = *(unsigned int*)(g_sub + 0x2fac);
        ++i;
    } while (i < count);
    *(unsigned int*)(g_sub + 0x2fac) = 0;

    for (i = 0; i < 4; ++i) {
        Transfer* r = (Transfer*)(g_sub + 0x2f7c) + i;
        if (r->size) {
            single.fn[i](r->source, r->offset, r->size);
            r->size = 0;
        }
        unsigned int j = 0;
        unsigned int chrCount = ((ChrCounts*)g_sub)->count[i];
        if (j < chrCount) {
            LoadFn fn = multi.fn[i];
            Transfer* base = ((Transfer (*)[3])(g_sub + 0x3024))[i];
            do {
                Transfer* q = base + j;
                fn(q->source, q->offset, q->size);
                q->size = 0;
                chrCount = ((ChrCounts*)g_sub)->count[i];
                ++j;
            } while (j < chrCount);
        }
        ((ChrCounts*)g_sub)->count[i] = 0;
    }

    unsigned int k = 0;
    unsigned int objN = *(unsigned int*)(g_sub + 0x30b4);
    if (k < objN) do {
        Transfer* t = (Transfer*)(g_sub + 0x30b8);
        func_020139b4(t[k].source, t[k].offset, t[k].size);
        objN = *(unsigned int*)(g_sub + 0x30b4);
        ++k;
    } while (k < objN);
    *(unsigned int*)(g_sub + 0x30b4) = 0;
    ++data_0212c4a0[0];
}

// rom: 0x0209ad08 func_0209ad08
extern "C" void func_0209ad08(void)
{
    NNS_G2dApplyOamManagerToHW(g_sub);
    NNS_G2dResetOamManagerBuffer(g_sub);
    *(unsigned int*)(*(unsigned int*)(g_0217d23c + 0x10c) + 0x460) = 0;
}

// rom: 0x0209ad3c func_0209ad3c
extern "C" int func_0209ad3c(int mode,int digits,int value,void* output)
{
    // Copy decimal format templates into local typed5/4-byte objects, insert requested digit count or hexadecimal conversion, fill16-byte output and return terminator offset.
    char *buffer = (char *)output;
    LongFormat longFormat = data_020ddba4;
    ShortFormat shortFormat = data_020ddba0;
    char *longText = (char *)longFormat.text;
    char *shortText = (char *)shortFormat.text;
    MI_CpuFill8(buffer, 0, 16);
    switch (mode)
    {
    case 0:
        longFormat.text[2] = digits + '0';
        sprintf(buffer, longText, value);
        break;
    case 1:
        shortFormat.text[1] = digits + '0';
        sprintf(buffer, shortText, value);
        break;
    case 2:
        sprintf(buffer, data_0211c5bc, value);
        break;
    case 3:
        break;
    case 4:
        longFormat.text[2] = digits + '0';
        longFormat.text[3] = 'x';
        sprintf(buffer, longText, value);
        break;
    case 5:
        shortFormat.text[1] = digits + '0';
        shortFormat.text[2] = 'x';
        sprintf(buffer, shortText, value);
        break;
    case 6:
        sprintf(buffer, data_0211c5c0, value);
        break;
    default:
        break;
    }
    return (char *)memchr(buffer, 0, 16) - buffer;
}

// rom: 0x0209ae98 func_0209ae98
extern "C" int func_0209ae98(int a,int b,int c)
{
    return func_0209ad3c(a,b,c,(unsigned char*)(*(void**)(g_0217d23c+0x10c))+0x938);
}

// rom: 0x0209aeb8 func_0209aeb8
extern "C" unsigned int func_0209aeb8(unsigned int c)
{
    switch(c) {
        case 32:c=0;
        break;
        case 45:c=85;
        break;
        case 48:     case 49:     case 50:     case 51:     case 52:     case 53:     case 54:     case 55:     case 56:     case 57:         c-=26;
        break;
        case 97:     case 98:     case 99:     case 100:     case 101:     case 102:         c+=3;
        break;
        default:break;
    }
    return c;
}

// rom: 0x0209af98 func_0209af98
extern "C" unsigned int func_0209af98(unsigned int c)
{
    switch(c) {
        case 32:c=0;
        break;
        case 45:c=85;
        break;
        case 48:     case 49:     case 50:     case 51:     case 52:     case 53:     case 54:     case 55:     case 56:     case 57:         c+=38;
        break;
        case 97:     case 98:     case 99:     case 100:     case 101:     case 102:         c+=3;
        break;
        default:break;
    }
    return c;
}

// rom: 0x0209b078 func_0209b078
extern "C" int func_0209b078(unsigned short* tiles, int x, int y, int palette, int value, int digits, int mode)
{
    ScreenCell* row = (ScreenCell*)tiles + (x + y * 32);
    ScreenCell* row2 = (ScreenCell*)tiles + (x + (y + 1) * 32);
    ScreenCell* p;
    ScreenCell* q;
    int len = func_0209ae98(mode, digits, value);
    GraphicsScanlineState** state;
    int i;
    for (i = 0; i < len; i++) {
        if (((unsigned char*)(*(void**)(g_0217d23c + 0x10c)) + i)[0x938] != ' ')
            break;
    }
    len -= i;
    int pad = digits - len;
    for (i = 0; i < pad; i++) {
        *(unsigned short*)(row + i) = 0;
        *(unsigned short*)(row2 + i) = 0;
    }
    p = row + digits - 1;
    q = row2 + digits - 1;
    i = 0;
    if (len > 0) {
        if (len > 0) {
            state = &g_graphicsScanlineState;
            do {
                p->pal = palette;
                q->pal = palette;
                p->tile = func_0209aeb8(((unsigned char*)(*state) + (digits - (i + 1)))[0x938]);
                q->tile = p->tile + 32;
                p--;
                q--;
                i++;
            } while (i < len);
        }
    }
    return len;
}

// rom: 0x0209b1e0 func_0209b1e0
extern "C" int func_0209b1e0(unsigned short* tiles, int x, int y, int palette, int value, int digits, int mode)
{
    ScreenCell* row = (ScreenCell*)tiles + (x + y * 32);
    ScreenCell* p;
    int len = func_0209ae98(mode, digits, value);
    GraphicsScanlineState** state;
    int i;
    for (i = 0; i < len; i++) {
        if (((unsigned char*)(*(void**)(g_0217d23c + 0x10c)) + i)[0x938] != ' ')
            break;
    }
    len -= i;
    int pad = digits - len;
    for (i = 0; i < pad; i++) {
        ((unsigned short*)row)[i] = 0;
    }
    p = row + digits - 1;
    i = 0;
    if (len > 0) {
        if (len > 0) {
            state = &g_graphicsScanlineState;
            do {
                p->pal = palette;
                p->tile = func_0209af98(((unsigned char*)(*state) + (digits - (i + 1)))[0x938]);
                p--;
                i++;
            } while (i < len);
        }
    }
    return len;
}

// rom: 0x0209b2f4 func_0209b2f4
extern "C" void func_0209b2f4(unsigned short* tiles, int x, int y, int width, int height, unsigned short palette, unsigned short tile)
{
    // declaration order is load-bearing (register colouring of row/j/i)
    ScreenCell* row;
    int j;
    int i;
    unsigned short t;
    for (j = 0; j < height; j++) {
        row = (ScreenCell*)tiles + (x + (y + j) * 32);
        t = tile + j * 32;
        for (i = 0; i < width; i++) {
            row[i].tile = t + i;
            row[i].pal = palette;
        }
    }
}

// rom: 0x0209b394 func_0209b394
extern "C" void func_0209b394(unsigned short* tiles, int x, int y, int palette, unsigned short tile)
{
    int index = x + y * 32;
    unsigned short* q = tiles + index;
    q[0] = (unsigned short)((q[0] & ~0x3ff) | (tile & 0x3ff));
    q[0] = (unsigned short)((q[0] & ~0xf000) | ((palette & 15) << 12));
}

// rom: 0x0209b3d8 func_0209b3d8
static inline void SetCell(unsigned short* q, int palette, unsigned short tile)
{
    q[0] = (unsigned short)((q[0] & ~0x3ff) | (tile & 0x3ff));
    q[0] = (unsigned short)((q[0] & ~0xf000) | ((palette & 15) << 12));
}
extern "C" void func_0209b3d8(unsigned short* tiles, int x, int y, int palette, unsigned short tile)
{
    int i = x + y * 32;
    int j = x + (y + 1) * 32;
    unsigned short* a = tiles + i;
    unsigned short* b = tiles + j;
    SetCell(a, palette, tile);
    SetCell(b, palette, tile + 0x20);
    SetCell(a + 1, palette, tile + 1);
    SetCell(b + 1, palette, tile + 0x21);
}

// rom: 0x0209b4c0 func_0209b4c0
extern "C" void func_0209b4c0(unsigned short* tiles, int x, int y, int width, int height)
{
    unsigned short* row = tiles + (x + y * 32);
    for (int i = 0; i < height; ++i) {
        MI_CpuFill8(row, 0, width * 2);
        row += 32;
    }
}

// rom: 0x0209b508 func_0209b508
extern "C" void func_0209b508(unsigned short* tiles, int x, int y, int width, int height, unsigned short palette)
{
    int j, i;
    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            ((ScreenCell*)tiles)[i + (x + (y + j) * 32)].pal = palette;
        }
    }
}

// rom: 0x0209b570 func_0209b570
extern "C" void func_0209b570(unsigned short* tiles, int x, int y)
{
    int i = x + y * 32;
    int j = x + (y + 1) * 32;
    unsigned short* a = tiles + i;
    unsigned short* b = tiles + j;
    a[0] = 0;
    b[0] = 0;
    a[1] = 0;
    b[1] = 0;
}

// rom: 0x0209b5a4 func_0209b5a4
// Clear a 2x2 cell block, then give all four cells the same tile and palette.
extern "C" void func_0209b5a4(unsigned short* tiles, int x, int y, unsigned short palette, unsigned short tile)
{
    int i = x + y * 32;
    int j = x + (y + 1) * 32;
    unsigned short* a = tiles + i;
    unsigned short* b = tiles + j;
    a[0] = 0;
    b[0] = 0;
    a[1] = 0;
    b[1] = 0;
    ((ScreenCell*)a)[0].tile = tile;
    ((ScreenCell*)a)[0].pal = palette;
    ((ScreenCell*)b)[0].tile = tile;
    ((ScreenCell*)b)[0].pal = palette;
    ((ScreenCell*)a)[1].tile = tile;
    ((ScreenCell*)a)[1].pal = palette;
    ((ScreenCell*)b)[1].tile = tile;
    ((ScreenCell*)b)[1].pal = palette;

}

// rom: 0x0209b680 func_0209b680
extern "C" void func_0209b680(unsigned short* tiles, int x, int y, unsigned short palette, unsigned short tile)
{
    ScreenCell* a = (ScreenCell*)tiles + (x + y * 32);
    ScreenCell* b = (ScreenCell*)tiles + (x + (y + 1) * 32);
    a->tile = tile;
    a->pal = palette;
    b->tile = tile + 0x20;
    b->pal = palette;
}

// rom: 0x0209b700 Pack_Offset
extern "C" unsigned int Pack_Offset(unsigned int index)
{
    const unsigned int* offsets = *(const unsigned int**)REGW(0x0212c55c,0x0212c53c,0x0212c61c);
    return offsets[index];
}

// rom: 0x0209b714 Pack_Size
extern "C" unsigned int Pack_Size(unsigned int index)
{
    const unsigned int* offsets = *(const unsigned int**)REGW(0x0212c55c,0x0212c53c,0x0212c61c);
    const unsigned int* next = offsets + index;
    return next[1] - offsets[index];
}

// rom: 0x0209b734 Var_Offset
extern "C" unsigned int Var_Offset(unsigned int index)
{
    const unsigned int* offsets = *(const unsigned int**)REGW(0x0212c560,0x0212c540,0x0212c620);
    return offsets[index];
}

// rom: 0x0209b748 Var_Size
extern "C" unsigned int Var_Size(unsigned int index)
{
    const unsigned int* offsets = *(const unsigned int**)REGW(0x0212c560,0x0212c540,0x0212c620);
    const unsigned int* next = offsets + index;
    return next[1] - offsets[index];
}

// rom: 0x0209b768 func_0209b768
extern "C" void func_0209b768(void* manager)
{
    func_020c34d0(manager);
    NNSi_G2dOamManagerReserveRanges(manager, 4, 0x7c, 1);
}

// rom: 0x0209b78c func_0209b78c
extern "C" unsigned int func_0209b78c(void)
{
    // Read the owning screen object's state word through its regional alias.
    return *(const unsigned int*)(g_0217c23c + 0xf50);
}

// rom: 0x0209b79c func_0209b79c
extern "C" Block* func_0209b79c(void)
{
    Block* b = &g_commandBlocks[g_commandCount];
    MI_CpuFill8(b, 0, 16);
    ++g_commandCount;
    return b;
}

// rom: 0x0209b7dc func_0209b7dc
extern "C" void func_0209b7dc(Block* block, int index)
{
    int start = index + 1;
    func_02015d0c(block, (char*)block + 16, (g_commandCount - start) * 16);
    --g_commandCount;
}

// rom: 0x0209b810 func_0209b810
extern "C" bool func_0209b810(Block* block, int index)
{
    *(int*)(g_0217d23c + 0xf8) = -16;
    func_0209b7dc(block, index);
    return true;
}

// rom: 0x0209b830 func_0209b830
extern "C" void func_0209b830(void)
{
    *(unsigned int*)(g_0217c23c + 0xf50) = 0;
    Block* b = func_0209b79c();
    b->opcode = 2;
    *(unsigned int*)(g_0217d23c + 0xf8) = 0;
}

// rom: 0x0209b860 func_0209b860
extern "C" bool func_0209b860(Block* block, int index)
{
    *(int*)(g_0217d23c + 0xf8) = 0;
    func_0209b7dc(block, index);
    return true;
}

// rom: 0x0209b880 func_0209b880
extern "C" void func_0209b880(int delta)
{
    *(unsigned int*)(g_0217c23c + 0xf50) = 0;
    Block* b = func_0209b79c();
    b->opcode = 3;
    b->offset = 0;
    b->delta = -delta;
    *(int*)(g_0217d23c + 0xf8) = b->offset >> 12;
}

// rom: 0x0209b8c0 func_0209b8c0
extern "C" bool func_0209b8c0(Block* block, int index)
{
    int* p = &data_0217d334;
    int offset = block->offset;
    *p = offset >> 12;
    bool done = false;
    offset += block->delta;
    block->offset = offset;
    if (offset <= -0x10000) {
        *p = -16;
        func_0209b7dc(block, index);
        done = true;
    }
    return done;
}
