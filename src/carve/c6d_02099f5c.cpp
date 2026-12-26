#include "../region.h"
#include "c6d_02099f5c.h"
#include "vram_flush.h"
#include "position_trail.h"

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
    Record records[TRAIL_POINTS];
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

extern "C" void func_02099fb8(Record* point);
extern "C" void func_0209a060(void* self);
extern "C" Vec2 func_0209a3c4(const Solver* trail, int index);
extern "C" void func_0209a598(Solver* trail);
extern "C" void func_0209a6a8(void* self);

template <class View>
static inline const View* TrailPoint_View(const Solver* trail, int index)
{
    return (const View*)((const unsigned char*)trail + TRAIL_POINT_SIZE * index);
}

// rom: 0x02099f5c func_02099f5c
extern "C" void func_02099f5c(PositionView* self)
{
    self->dx = self->x - self->bounds->left;
    self->dy = self->y - self->bounds->top;
    self->absX = func_02029a44(self->dx);
    self->absY = func_02029a44(self->dy);
}

// rom: 0x02099fa4 func_02099fa4
extern "C" Record* func_02099fa4(Record* self)
{
    func_02099fb8(self);
    return self;
}

// rom: 0x02099fb8 func_02099fb8
extern "C" void func_02099fb8(Record* point)
{
    point->kind = 0;
    point->first = point->second = 0;
    point->value = 0;
    point->accumulatedX = point->accumulatedY = 0;
}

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
extern "C" Solver* func_0209a02c(Solver* trail)
{
    Record* end = trail->records + TRAIL_POINTS;
    Record* point = trail->records;
    do {
        func_02099fa4(point);
        ++point;
    } while (point < end);
    func_0209a060(trail);
    return trail;
}

// rom: 0x0209a060 func_0209a060
extern "C" void func_0209a060(void* self)
{
    Solver* trail = (Solver*)self;
    trail->oldest = trail->newest = 0;
    trail->active = trail->previous = 0;
    trail->distance = 0;
    trail->accumulatedX = trail->accumulatedY = 0;
}

// rom: 0x0209a084 func_0209a084
// Add the position x, y to a trail, unless the object hasn't moved since the newest point or was only
// carried there (carriedX, carriedY: this frame's share of that). The trail's length is kept up to date
// until it reaches maxLength pixels; a full trail loses its oldest point. Returns whether it was added.
extern "C" int func_0209a084(Solver* trail, const int* x, const int* y, unsigned int kind, int value, short maxLength, short carriedX, short carriedY)
{
    if (trail->active != 0) {
        if (TrailPoint_Differs(&trail->records[trail->newest], (const unsigned int*)x, (const unsigned int*)y)) {
            unsigned int ownX = *x, ownY = *y;
            trail->accumulatedX += carriedX;
            trail->accumulatedY += carriedY;
            ownX -= TRAIL_CARRY_TO_POS(trail->accumulatedX);
            ownY -= TRAIL_CARRY_TO_POS(trail->accumulatedY);
            if (TrailPoint_Differs(&trail->records[trail->newest], &ownX, &ownY)) {
                int last = trail->newest;
                trail->newest = (unsigned char)(trail->newest + 1) % TRAIL_POINTS;
                TrailPoint_Set(&trail->records[trail->newest], (const unsigned int*)x, (const unsigned int*)y, kind, value, trail->accumulatedX, trail->accumulatedY);
                if (trail->distance < (maxLength << 12)) {
                    Pt newPos = {0, 0, 0};
                    newPos.x = TRAIL_POS_TO_FX32((int)*x) - TRAIL_CARRY_TO_FX32(trail->accumulatedX);
                    newPos.y = TRAIL_POS_TO_FX32((int)*y) - TRAIL_CARRY_TO_FX32(trail->accumulatedY);
                    Pt lastPos = {0, 0, 0};
                    const RecV* lastPoint = TrailPoint_View<RecV>(trail, last);
                    lastPos.x = TRAIL_POS_TO_FX32(lastPoint->x);
                    lastPos.y = TRAIL_POS_TO_FX32(lastPoint->y);
                    trail->distance += VEC_Distance(&newPos, &lastPos);
                }
                trail->active++;
                if (trail->active >= TRAIL_POINTS) {
                    if (trail->newest == *&trail->oldest)
                        trail->previous = trail->oldest = (unsigned char)(trail->oldest + 1) % TRAIL_POINTS;
                    trail->active = TRAIL_POINTS;
                }
                trail->accumulatedY = 0;
                trail->accumulatedX = 0;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        TrailPoint_Set(&trail->records[trail->newest], (const unsigned int*)x, (const unsigned int*)y, kind, value, carriedX, carriedY);
        trail->active++;
    }
    return 1;
}

// rom: 0x0209a2e0 func_0209a2e0
extern "C" int func_0209a2e0(Solver* s,unsigned int* a,unsigned int* b,short d,short e,short f,short g)
{
    return func_0209a084(s,(int*)((unsigned char*)a+48),(int*)((unsigned char*)a+52),(unsigned int)b,d,e,f,g);
}

// rom: 0x0209a31c func_0209a31c
extern "C" Record* func_0209a31c(Solver* trail)
{
    return &trail->records[trail->oldest];
}

// rom: 0x0209a330 func_0209a330
extern "C" Vec2 func_0209a330(const Solver* trail)
{
    return func_0209a3c4(trail, trail->oldest);
}

// rom: 0x0209a358 func_0209a358
extern "C" Vec2 func_0209a358(const Solver* trail)
{
    int index = trail->oldest;
    if (trail->newest != trail->oldest)
        index = (unsigned char)((index + 1) % TRAIL_POINTS);
    return func_0209a3c4(trail, index);
}

// rom: 0x0209a39c func_0209a39c
extern "C" Vec2 func_0209a39c(const Solver* trail)
{
    return func_0209a3c4(trail, trail->previous);
}

// rom: 0x0209a3c4 func_0209a3c4
// Bring a stored position forward by all carry since that point was recorded.
extern "C" Vec2 func_0209a3c4(const Solver* trail, int index)
{
    const RecW* point = TrailPoint_View<RecW>(trail, index);
    Vec2 pos;
    pos.x = point->x;
    pos.y = point->y;
    int carriedX = trail->accumulatedX, carriedY = trail->accumulatedY;
    if (trail->newest != index) {
        int next = (unsigned char)((index + 1) % TRAIL_POINTS);
        for (;;) {
            point = TrailPoint_View<RecW>(trail, next);
            carriedX += point->ax;
            carriedY += point->ay;
            if (next == trail->newest)
                break;
            next = (unsigned char)((next + 1) % TRAIL_POINTS);
        }
    }
    pos.x += (short)(carriedX / 256);
    pos.y += (short)(carriedY / 256);
    return pos;
}

// rom: 0x0209a480 func_0209a480
// Walk backward from newest until the trail spans the requested length (r1, pixels)
// or reaches oldest. Each segment excludes the newer point's carried movement.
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
extern "C" void func_0209a598(Solver* trail)
{
    Pt oldest = {0, 0, 0};
    const RecV* point = TrailPoint_View<RecV>(trail, trail->oldest);
    oldest.x = TRAIL_POS_TO_FX32(point->x);
    oldest.y = TRAIL_POS_TO_FX32(point->y);
    Pt newest = {0, 0, 0};
    point = TrailPoint_View<RecV>(trail, trail->newest);
    newest.x = TRAIL_POS_TO_FX32(point->x);
    newest.y = TRAIL_POS_TO_FX32(point->y);
    trail->distance = VEC_Distance(&oldest, &newest);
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
#pragma opt_foldconstants off
extern "C" unsigned char data_0212c4c8[];
extern "C" unsigned char data_021348f4[];
extern "C" unsigned char data_021244c0[];
// Vram_FlushQueues: once per VBlank, writes the sub screen's brightness, blending and BG scroll
// to the hardware, then performs every load queued by the Vram_Load* functions and empties the
// queues.
extern "C" void func_0209aa58(void)
{
    GXx_SetMasterBrightness_(SUB_MASTER_BRIGHT, gSubDisplay->brightness);
    G2x_SetBlendAlpha_(SUB_BLEND_CONTROL, gSubDisplay->plane1, gSubDisplay->plane2, gSubDisplay->alpha1, gSubDisplay->alpha2);
    SUB_BG0_OFFSET = BG_OFFSET(gSubDisplay->scroll[0]);
    SUB_BG1_OFFSET = BG_OFFSET(gSubDisplay->scroll[1]);
    SUB_BG2_OFFSET = BG_OFFSET(gSubDisplay->scroll[2]);
    SUB_BG3_OFFSET = BG_OFFSET(gSubDisplay->scroll[3]);

    unsigned int objPltt = 0;
    unsigned int count = objPlttCount;
    LoadFunctions loadScr = *(const LoadFunctions*)sLoadBgScr;
    LoadFunctions loadChr = *(const LoadFunctions*)sLoadBgChr;

    if (objPltt < count) do {
        Transfer* queue = objPlttQueue;
        GXS_LoadOBJPltt(queue[objPltt].source, queue[objPltt].offset, queue[objPltt].size);
        count = objPlttCount;
        ++objPltt;
    } while (objPltt < count);

    unsigned int bgPltt = 0;
    count = bgPlttCount;
    objPlttCount = 0;
    if (bgPltt < count) do {
        Transfer* queue = bgPlttQueue;
        GXS_LoadBGPltt(queue[bgPltt].source, queue[bgPltt].offset, queue[bgPltt].size);
        count = bgPlttCount;
        ++bgPltt;
    } while (bgPltt < count);
    bgPlttCount = 0;

    for (unsigned long bg = 0; bg < SUB_BG_COUNT; ++bg) {
        Transfer* scr = scrQueue + bg;
        if (scr->size) {
            loadScr.fn[bg](scr->source, scr->offset, scr->size);
            scr->size = 0;
        }
        unsigned int i = 0;
        unsigned int chrCount = chrCounts[bg];
        if (i < chrCount) {
            Transfer* queue = chrQueue[bg];
            LoadFn load = loadChr.fn[bg];
            do {
                Transfer* chr = queue + i;
                load(chr->source, chr->offset, chr->size);
                chr->size = 0;
                chrCount = chrCounts[bg];
                ++i;
            } while (i < chrCount);
        }
        chrCounts[bg] = 0;
    }

    unsigned int objChr = 0;
    unsigned int objCount = objChrCount;
    if (objChr < objCount) do {
        Transfer* queue = objChrQueue;
        GXS_LoadOBJ(queue[objChr].source, queue[objChr].offset, queue[objChr].size);
        objCount = objChrCount;
        ++objChr;
    } while (objChr < objCount);
    objChrCount = 0;
    ++gVBlankFlushCount;
}
#pragma opt_foldconstants reset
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
