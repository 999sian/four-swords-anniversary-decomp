
extern "C" void GetGlobalContext(...);

extern "C" void data_02124bb4(...);
extern "C" void _Z15Main_AllocAlignji(...);

extern "C" void data_02124c50(...);
extern "C" void data_020de84c(...);
extern "C" void _Z13Vram_LoadPalBPKvjj(...);

extern "C" void _ZN11GameContext11getLanguageEv(...);
extern "C" const int data_020de840[1];
extern "C" void data_02117e60(...);
extern "C" void _Z9Main_FreePv(...);
#define EXTERN_C_DECL extern "C"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
// the sub-mode work blob; +0xA8 points at the current character source
struct ChrSrc {
    u8          pad00[0x10];
    u32         size;     // +0x10
    const void* data;     // +0x14
};
struct SubWork {
    u8      pad00[0xa8];
    ChrSrc* chr;          // +0xA8
};
extern SubWork g_0217a23c; // 0x0217A23C
extern u8 g_0217d23c[]; // 0x0217D23C  (+0xD0: "undo pending" byte)
extern u8 g_0217e604[]; // 0x0217E604
extern u32 g_02117e60; // 0x02117E60
extern u8 data_020de7c8[]; // 0x020DE7C8
extern s32 data_020de92c[]; // 0x020DE92C
extern s32 data_020de838[]; // 0x020DE838
extern s32 data_020de89c[]; // 0x020DE89C
extern u32 g_020de8fc[]; // 0x020DE8FC
extern u32 g_02124bb4[]; // 0x02124BB4
extern u32 g_02124c50[]; // 0x02124C50
extern u8* g_02124c88; // 0x02124C88
extern u32 g_02180da4[]; // 0x02180DA4
extern u32 g_02180d9c[]; // 0x02180D9C
// 0x50-byte per-slot records
struct Slot50 {
    u8 pad00[0x47];
    s8 state;         // +0x47
    u8 pad48[8];
};
extern Slot50 g_021350b0[]; // 0x021350B0

// 0x58-byte tile-block records of the scene work area
struct TileRec {
    u8  pad00[0x28];
    u32 src;          // +0x28
    u32 pad2c;
    s32 bankA;        // +0x30
    s32 bankB;        // +0x34
    u8  pad38[0x20];
};
struct SceneWork {
    u8      pad000[0x43c];
    TileRec tiles[32];    // +0x43C (0x0217EB2C)
};
extern SceneWork g_0217e6f0; // 0x0217E6F0
extern u8 g_0217eb2c[]; // 0x0217EB2C
extern u8 g_0217f314[]; // 0x0217F314
extern u8 g_0217f41c[]; // 0x0217F41C
extern u8 g_0217f474[]; // 0x0217F474
extern u8 g_0217f4cc[]; // 0x0217F4CC
extern u8 g_0217f524[]; // 0x0217F524

extern void Vram_LoadChr(int, const void*, u32, u32); // 0x0209DAA0
extern void func_02082ee0(int); // 0x02082EE0
extern void func_020a2d30(void*); // 0x020A2D30
extern void* func_0208da4c(void); // 0x0208DA4C
extern u32 func_0204c2e0(u32, int, void*); // 0x0204C2E0
extern int func_020a7324(int); // 0x020A7324
extern void func_020a2b14(void*, int, void*); // 0x020A2B14
extern void func_02076fe0(u32); // 0x02076FE0
extern void func_020a74d4(void); // 0x020A74D4
extern void func_020a777c(void*); // 0x020A777C
extern void Node_Scroll(int, int, int, int); // 0x020AC038
extern void Vram_Blit(void*, int, int, u32, int); // 0x020ACCA0
extern void Vram_LoadScr(int, const void*, u32, u32); // 0x0209DA7C
extern void func_020ac594(void*, int, int, u32, u32); // 0x020AC594
extern u32 func_020ac40c(u32, int); // 0x020AC40C
extern void* func_020ac3d0(u32, int); // 0x020AC3D0
extern void func_02015d0c(const void*, void*, u32); // 0x02015D0C
extern void MIi_CpuCopyFast(const void*, void*, u32); // 0x02015B5C
extern void NNS_G2dGetUnpackedPaletteData(void*, void*); // 0x020C2FDC
extern void NNS_G2dGetUnpackedScreenData(void*, void*); // 0x020C3028
extern void DC_FlushRange(const void*, u32); // 0x020184B8
extern int func_0208dfa4(void* context); // 0x0208DFA4 GameContext::getLanguage
}

extern void* Main_AllocAlign(u32, int); // 0x0208E164
extern void Vram_LoadPalB(const void*, u32, u32); // 0x0209DB38
extern void Main_Free(void*); // 0x0208E188

// The 0x02124B38 node family (vtable map in a3_class_02124b80.h).
class LayerNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();

    int        kind;        // +0x04
    void*      lay;         // +0x08
    LayerNode* child[7];    // +0x0C
    int        vramSize;    // +0x28
    s8         childCount;  // +0x2C
};

// Cls_02124b80: the page node with an undo history of states
struct PageNode : LayerNode {
    int        f30;         // +0x30
    LayerNode* f34;         // +0x34
    LayerNode* f38;         // +0x38
    LayerNode* f3c;         // +0x3C
    s8         f40;         // +0x40  selection
    s8         f41;         // +0x41  state
    s8         f42;         // +0x42
    s8         f43;         // +0x43
    s8         f44;         // +0x44
    s8         f45;         // +0x45
    int        histCount;   // +0x48
    int        hist[8];     // +0x4C
};

static inline int HistEmpty(PageNode* p) { return p->histCount == 0; }

// rom: 0x020a761c Cls_02124b80_vf03
extern "C" void Cls_02124b80_vf03(PageNode* self) {
    if (g_0217d23c[0xd0] != 0) {
        self->f38->vf03();
        return;
    }
    if (HistEmpty(self)) {
        self->f41 = 0;
    } else {
        self->histCount--;
        self->f41 = self->hist[self->histCount];
        Vram_LoadChr(1, g_0217a23c.chr->data, 0, g_0217a23c.chr->size);
    }
    self->f43 = 1;
    func_020a777c(self);
    self->child[self->childCount]->vf03();
}

// rom: 0x020a76d0 func_020a76d0
extern "C" int func_020a76d0(int unused) {
    (void)unused;
    u8 i;
    int message = 0;
    for (i = 0; i < 3; i++) {
        switch (g_021350b0[i].state) {
        case 3:
        case 4:
            func_02082ee0(0xb);
            break;
        case 7:
            message = 5;
            break;
        case 6:
            message = 4;
            break;
        }
    }
    if (message == 0) return 0;
    Node_Scroll(message, (u8)(i + 1), 0, 0);
    return 1;
}

// rom: 0x020a777c func_020a777c
asm void func_020a777c(void* self)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    str r0, [sp]
    bl func_020a2d30
    bl GetGlobalContext
    mov r2, r0
    mov r7, #0
    ldr r0, =0x84f
    mov r1, r7
    add r2, r2, #0x1bc
    bl func_0204c2e0
    rsb r0, r0, #0x100
    add r0, r0, r0, lsr #31
    mov r1, r0, asr #1
    mov r0, r1, asr #2
    add r0, r1, r0, lsr #29
    mov r2, r1, lsr #0x1f
    rsb r1, r2, r1, lsl #29
    add r1, r2, r1, ror #29
    mov sb, r0, asr #3
    mov r0, r1, lsl #0x10
    ldr r10, =0x2180da4
    ldr r6, =data_02124bb4
    mov r4, r0, asr #0x10
    mov r5, #8
    mov r11, r7
_L20a77e0:
    mov r0, #0x34
    mla r8, r7, r0, r6
    and r0, r7, #0xff
    bl func_020a7324
    cmp r0, #0
    beq _L20a782c
    add r0, r7, #0x328
    add r0, r0, #0x2000
    str r0, [r8]
    mov r0, #6
    mul r0, r7, r0
    str r5, [r8, #0x10]
    strh r11, [r8, #0x24]
    add r0, r0, #4
    str r0, [r8, #0x14]
    mov r0, #3
    strh r0, [r8, #0x26]
    mov r0, #0xb
    b _L20a7858
_L20a782c:
    ldr r0, =0x84f
    str r0, [r8]
    mov r0, #6
    mul r0, r7, r0
    str sb, [r8, #0x10]
    strh r4, [r8, #0x24]
    add r0, r0, #5
    str r0, [r8, #0x14]
    mov r0, #2
    strh r0, [r8, #0x26]
    mov r0, #0xe
_L20a7858:
    str r0, [r8, #0x18]
    ldr r1, [r10]
    ldr r0, [r8, #0xc]
    add r7, r7, #1
    add r0, r1, r0, lsl #5
    str r0, [r8, #8]
    cmp r7, #3
    blo _L20a77e0
    ldr r0, =0x21806f0
    ldr r1, =data_02124c50
    ldr r2, [r0, #0x6ac]
    ldr r0, [sp]
    str r2, [r1, #0x38]
    cmp r0, #0
    addne r0, r0, #0x30
    strne r0, [sp]
    bl GetGlobalContext
    bl _ZN11GameContext11getLanguageEv
    mov r1, r0
    ldr r0, =data_02124c50
    ldr r2, [sp]
    bl func_020a2b14
    ldr r0, [r10]
    mov r4, #0xa80
    add r0, r0, #0x6400
    mov r1, r4
    bl DC_FlushRange
    ldr r0, [r10]
    mov r3, r4
    add r1, r0, #0x6400
    mov r0, #1
    mov r2, #0x6400
    bl Vram_LoadChr
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020a7918 func_020a7918
asm void func_020a7918(void* unused, int x, int y)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #8
    ldr r0, =data_020de7c8
    ldr lr, =0x217eb2c
    ldrb r8, [r0]
    ldrb r7, [r0, #1]
    ldrb r6, [r0, #2]
    ldrb r4, [r0, #3]
    ldrb r3, [r0, #4]
    ldrb r0, [r0, #5]
    strb r7, [sp, #1]
    strb r6, [sp, #2]
    strb r0, [sp, #5]
    mov r6, #0
    ldr r0, =data_020de92c
    mov r7, #0x58
    strb r8, [sp]
    add r5, sp, #0
    strb r4, [sp, #3]
    strb r3, [sp, #4]
    mov ip, r6
    mov r8, r7
_L20a7970:
    ldrb r10, [r5, r6, lsl #1]
    add r3, r5, r6, lsl #1
    ldrb sb, [r3, #1]
    add r3, r0, r6, lsl #3
    mla r4, r10, r7, lr
    ldr r10, [r3]
    ldr r3, [r3, #4]
    add r11, r1, r10
    add r10, r2, r3
    mov r3, r11, lsl #0xc
    mov r11, r10, lsl #0xc
    str ip, [r4, #0x28]
    str r3, [r4, #0x30]
    add r6, r6, #1
    mla r10, sb, r8, lr
    str r11, [r4, #0x34]
    str ip, [r10, #0x28]
    str r3, [r10, #0x30]
    str r11, [r10, #0x34]
    cmp r6, #3
    blo _L20a7970
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020a79d8 func_020a79d8
extern "C" void func_020a79d8(void* unused, int x, int y) {
    g_0217e6f0.tiles[0].src = 0;
    g_0217e6f0.tiles[0].bankA = (g_020de8fc[0] + x) * 0x1000;
    g_0217e6f0.tiles[0].bankB = (g_020de8fc[1] + y) * 0x1000;
    g_0217e6f0.tiles[1].src = 0;
    g_0217e6f0.tiles[1].bankA = (g_020de8fc[2] + x) * 0x1000;
    g_0217e6f0.tiles[1].bankB = (g_020de8fc[3] + y) * 0x1000;
    g_0217e6f0.tiles[2].src = 0;
    g_0217e6f0.tiles[2].bankA = (g_020de8fc[4] + x) * 0x1000;
    g_0217e6f0.tiles[2].bankB = (g_020de8fc[5] + y) * 0x1000;
}

// rom: 0x020ab6d0 func_020ab6d0
asm void func_020ab6d0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r0, =data_020de89c
    ldr sb, =data_020de84c
    ldr r2, [r0]
    ldr r11, =0x217e6f0
    add r6, r2, #0x100
    ldr r1, [r0, #4]
    mov r3, #0
    mov r4, r1, lsl #0xc
    ldr r5, [r0, #8]
    str r3, [r11, #0xd54]
    mov r1, r6, lsl #0xc
    str r1, [r11, #0xd5c]
    str r4, [r11, #0xd60]
    str r3, [r11, #0xdac]
    str r1, [r11, #0xdb4]
    str r4, [r11, #0xdb8]
    add r1, r5, #0x100
    ldr ip, [r0, #0xc]
    ldr r10, =data_020de840
    ldr r0, [sb]
    ldr r6, =data_020de838
    mov r8, r2, lsl #0xc
    ldr r7, [r6]
    str r3, [r11, #0xe04]
    mov r1, r1, lsl #0xc
    str r1, [r11, #0xe0c]
    mov r6, ip, lsl #0xc
    str r6, [r11, #0xe10]
    str r3, [r11, #0xe5c]
    str r1, [r11, #0xe64]
    str r6, [r11, #0xe68]
    ldr sb, [sb, #4]
    ldr r1, [r10]
    str r3, [r11, #0xc4c]
    mov r10, r0, lsl #0xc
    add r0, sb, r1
    str r10, [r11, #0xc54]
    mov ip, r0, lsl #0xc
    ldr r0, =0x217f41c
    mov r1, r8
    mov r2, r4
    mov r3, r7
    str ip, [r11, #0xc58]
    mov r11, #2
    str r11, [sp]
    bl Vram_Blit
    ldr r0, =0x217f474
    mov r1, r8
    mov r2, r4
    mov r3, r7
    str r11, [sp]
    bl Vram_Blit
    mov r4, r5, lsl #0xc
    str r11, [sp]
    ldr r0, =0x217f4cc
    mov r1, r4
    mov r2, r6
    mov r3, r7
    bl Vram_Blit
    mov r1, r4
    mov r2, r6
    str r11, [sp]
    ldr r0, =0x217f524
    mov r3, r7
    bl Vram_Blit
    str r11, [sp]
    mov r1, r10
    mov r2, sb, lsl #0xc
    mov r3, r7
    ldr r0, =0x217f314
    bl Vram_Blit
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020ab81c func_020ab81c
asm void func_020ab81c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r0, =data_020de89c
    ldr sb, =data_020de84c
    ldr r2, [r0]
    ldr r11, =0x217e6f0
    sub r6, r2, #0x100
    ldr r1, [r0, #4]
    mov r3, #0
    mov r4, r1, lsl #0xc
    ldr r5, [r0, #8]
    str r3, [r11, #0xd54]
    mov r1, r6, lsl #0xc
    str r1, [r11, #0xd5c]
    str r4, [r11, #0xd60]
    str r3, [r11, #0xdac]
    str r1, [r11, #0xdb4]
    str r4, [r11, #0xdb8]
    sub r1, r5, #0x100
    ldr ip, [r0, #0xc]
    ldr r10, =data_020de840
    ldr r0, [sb]
    ldr r6, =data_020de838
    mov r8, r2, lsl #0xc
    ldr r7, [r6]
    str r3, [r11, #0xe04]
    mov r1, r1, lsl #0xc
    str r1, [r11, #0xe0c]
    mov r6, ip, lsl #0xc
    str r6, [r11, #0xe10]
    str r3, [r11, #0xe5c]
    str r1, [r11, #0xe64]
    str r6, [r11, #0xe68]
    ldr sb, [sb, #4]
    ldr r1, [r10]
    str r3, [r11, #0xc4c]
    mov r10, r0, lsl #0xc
    add r0, sb, r1
    str r10, [r11, #0xc54]
    mov ip, r0, lsl #0xc
    ldr r0, =0x217f41c
    mov r1, r8
    mov r2, r4
    mov r3, r7
    str ip, [r11, #0xc58]
    mov r11, #2
    str r11, [sp]
    bl Vram_Blit
    ldr r0, =0x217f474
    mov r1, r8
    mov r2, r4
    mov r3, r7
    str r11, [sp]
    bl Vram_Blit
    mov r4, r5, lsl #0xc
    str r11, [sp]
    ldr r0, =0x217f4cc
    mov r1, r4
    mov r2, r6
    mov r3, r7
    bl Vram_Blit
    mov r1, r4
    mov r2, r6
    str r11, [sp]
    ldr r0, =0x217f524
    mov r3, r7
    bl Vram_Blit
    str r11, [sp]
    mov r1, r10
    mov r2, sb, lsl #0xc
    mov r3, r7
    ldr r0, =0x217f314
    bl Vram_Blit
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020ab968 func_020ab968
asm void func_020ab968(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #4
    ldr r5, =data_020de89c
    ldr r0, =data_020de838
    ldmia r5, {r1, r2}
    ldr r4, [r0]
    add r1, r1, #0x100
    mov r7, r2, lsl #0xc
    mov r8, r1, lsl #0xc
    mov r6, #1
    ldr r0, =0x217f41c
    mov r1, r8
    mov r2, r7
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r0, =0x217f474
    mov r1, r8
    mov r2, r7
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r0, [r5, #8]
    ldr r1, [r5, #0xc]
    add r0, r0, #0x100
    mov r5, r1, lsl #0xc
    mov r7, r0, lsl #0xc
    ldr r0, =0x217f4cc
    mov r1, r7
    mov r2, r5
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r0, =0x217f524
    mov r1, r7
    mov r2, r5
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r1, =data_020de84c
    ldr r2, =data_020de840
    mov r3, r4
    ldr r4, [r1, #4]
    ldr r2, [r2]
    ldr r5, [r1]
    add r2, r4, r2
    ldr r0, =0x217f314
    mov r1, r5, lsl #0xc
    mov r2, r2, lsl #0xc
    str r6, [sp]
    bl Vram_Blit
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, pc}
}

// rom: 0x020aba60 func_020aba60
asm void func_020aba60(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #4
    ldr r5, =data_020de89c
    ldr r0, =data_020de838
    ldmia r5, {r1, r2}
    ldr r4, [r0]
    sub r1, r1, #0x100
    mov r7, r2, lsl #0xc
    mov r8, r1, lsl #0xc
    mov r6, #1
    ldr r0, =0x217f41c
    mov r1, r8
    mov r2, r7
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r0, =0x217f474
    mov r1, r8
    mov r2, r7
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r0, [r5, #8]
    ldr r1, [r5, #0xc]
    sub r0, r0, #0x100
    mov r5, r1, lsl #0xc
    mov r7, r0, lsl #0xc
    ldr r0, =0x217f4cc
    mov r1, r7
    mov r2, r5
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r0, =0x217f524
    mov r1, r7
    mov r2, r5
    mov r3, r4
    str r6, [sp]
    bl Vram_Blit
    ldr r1, =data_020de84c
    ldr r2, =data_020de840
    mov r3, r4
    ldr r4, [r1, #4]
    ldr r2, [r2]
    ldr r5, [r1]
    add r2, r4, r2
    ldr r0, =0x217f314
    mov r1, r5, lsl #0xc
    mov r2, r2, lsl #0xc
    str r6, [sp]
    bl Vram_Blit
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, pc}
}


// rom: 0x020ac308 func_020ac308
asm void func_020ac308(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr r5, =0x217e604
    mov r2, #0
    ldrsb r0, [r5, #0xf]
    ldr r4, [r5, #0x48]
    cmp r0, #0
    bls _L20ac378
    mov r0, r2
    mov r1, r2
_L20ac32c:
    ldrsb r6, [r5, #0xe]
    mov r3, r1
    cmp r6, #0
    bls _L20ac368
_L20ac33c:
    ldrsb r7, [r5, #0xc]
    ldrsb r6, [r5, #0xd]
    add r7, r7, r3
    add r6, r6, r2
    add r6, r7, r6, lsl #5
    mov r6, r6, lsl #1
    strh r0, [r4, r6]
    ldrsb r6, [r5, #0xe]
    add r3, r3, #1
    cmp r3, r6
    blo _L20ac33c
_L20ac368:
    ldrsb r3, [r5, #0xf]
    add r2, r2, #1
    cmp r2, r3
    blo _L20ac32c
_L20ac378:
    ldr r5, =0x217e604
    ldr r0, [r5, #8]
    cmp r0, #0
    beq _L20ac3b4
    mov r7, #0x600
    mov r0, r4
    mov r1, r7
    bl DC_FlushRange
    mov r6, #0
    mov r0, r6
    mov r1, r4
    mov r2, r6
    mov r3, r7
    bl Vram_LoadScr
    str r6, [r5, #8]
_L20ac3b4:
    ldr r1, =0x217e604
    ldr r0, =data_02117e60
    ldr r1, [r1, #4]
    str r1, [r0]
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x020ac428 func_020ac428
asm void func_020ac428(void** out, s16 bank, int command, u32 paletteId, u32 screenId, u32 flags)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r5, r0
    mov r4, r1
    mov r8, r3
    cmn r2, #1
    beq _L20ac450
    ldr r6, [sp, #0x24]
    mov r3, #0
    str r6, [sp]
    bl func_020ac594
_L20ac450:
    cmn r8, #1
    beq _L20ac4e8
    mov r0, r8, lsr #0x1f
    and r7, r0, #0xff
    bic r8, r8, #0x80000000
    mov r0, r8
    mov r1, r7
    bl func_020ac40c
    mov r1, #0x20
    mov r6, r0
    bl _Z15Main_AllocAlignji
    str r0, [r5]
    mov r0, r8
    mov r1, r7
    bl func_020ac3d0
    ldr r1, [r5]
    mov r2, r6
    bl func_02015d0c
    ldr r0, [r5]
    add r1, r5, #4
    bl NNS_G2dGetUnpackedPaletteData
    ldr r1, [r5, #4]
    ldr r0, [r1, #0xc]
    ldr r1, [r1, #8]
    bl DC_FlushRange
    ldr r1, [r5, #4]
    mov r6, #0
    ldr r0, [r1, #0xc]
    ldr r2, [r1, #8]
    mov r1, r6
    bl _Z13Vram_LoadPalBPKvjj
    ldr r0, [sp, #0x24]
    tst r0, #2
    beq _L20ac4e8
    ldr r0, [r5]
    bl _Z9Main_FreePv
    str r6, [r5]
    str r6, [r5, #4]
_L20ac4e8:
    ldr r1, [sp, #0x20]
    cmn r1, #1
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    mov r0, r1, lsr #0x1f
    and sb, r0, #0xff
    bic r8, r1, #0x80000000
    mov r0, r8
    mov r1, sb
    bl func_020ac40c
    mov r1, #0x20
    mov r7, r0
    bl _Z15Main_AllocAlignji
    mov r6, r0
    mov r0, r8
    mov r1, sb
    str r6, [r5, #0x10]
    bl func_020ac3d0
    mov r1, r6
    mov r2, r7
    bl MIi_CpuCopyFast
    ldr r0, [r5, #0x10]
    add r1, r5, #0x14
    bl NNS_G2dGetUnpackedScreenData
    ldr r1, [r5, #0x14]
    add r0, r1, #0xc
    ldr r1, [r1, #8]
    bl DC_FlushRange
    ldr r2, [r5, #0x14]
    mov r0, r4, lsl #0x10
    mov r4, #0
    ldr r3, [r2, #8]
    add r1, r2, #0xc
    mov r0, r0, asr #0x10
    mov r2, r4
    bl Vram_LoadChr
    ldr r0, [sp, #0x24]
    tst r0, #4
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    ldr r0, [r5, #0x10]
    bl _Z9Main_FreePv
    str r4, [r5, #0x10]
    str r4, [r5, #0x14]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}
