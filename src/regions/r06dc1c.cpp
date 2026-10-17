
extern "C" void data_020dae9c(...);

extern "C" void data_020daf0c(...);

extern "C" void data_020daf3c(...);

extern "C" void data_020daebc(...);
extern "C" void g_entSlots(...);
extern "C" void g_tbl19(...);

extern "C" void _ZN11GameContext7getDataEj(...);
extern "C" void data_02115eaa(...);
extern "C" void data_020daee4(...);
extern "C" void data_020dade8(...);
extern "C" void Pad_BitMask(...);
extern "C" void data_020db408(...);

extern "C" void data_0211618e(...);
extern "C" void data_02115fa4(...);
extern "C" void data_02115e9c(...);
extern "C" void data_020dae44(...);
extern "C" void FX_SinCosTable_(...);
extern "C" void data_020dae6c(...);
extern "C" void data_020dade0(...);
extern "C" void data_020db0bc(...);
extern "C" void a5_sound(...);
extern "C" void data_020db1f0(...);
extern "C" void g_dirS8(...);

extern "C" void g_frameCounter(...);
extern "C" void a5_2029c60(...);
extern "C" void Chime_SpawnAll(...);
extern "C" void data_02115ea3(...);
extern "C" void data_020dae58(...);
extern "C" void a5_alloc(...);
extern "C" void data_020dae84(...);
extern "C" void Mode2_FaceCount(...);
extern "C" void data_020dae2c(...);
extern "C" void A6_TileStore16(...);
extern "C" void Chime_ScanCells(...);
extern "C" void func_02021c28(...);
extern "C" void data_020db0dc(...);
extern "C" void data_020db4e0(...);
extern "C" void data_020db510(...);

extern "C" void Ent_Free(...);
extern "C" void data_02115eb1(...);
extern "C" void Chime_PickTile(...);
extern "C" void F_02076858(...);
extern "C" void data_02115f8a(...);
extern "C" void Obj_SetTile(...);
extern "C" void Obj_Commit(...);
extern "C" void A6_TileStore8(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void MapTileAt2(...);
extern "C" void data_020db4da(...);
// Cluster 0x0206dc1c..0x02070194 -- the "chime" / cog-puzzle minigame state machine.
//
// One 0x90+-byte actor object ("Chime") is driven by a per-screen dispatch table.  Every other
// function in the cluster is either
//   * a table trampoline   (ldrb state / ldr tab[state] / blx), one per screen, or
//   * a per-state entry body: bump the state byte, reprogram the 0x1C control word, reset the
//     0x17/0x18 timers and hand over to the animation library.
// The shared "leave the state" tail is
//     if (this->f0b != GetGlobalContext()->curChar) func_0204be88(this);
// and the shared "still in this state" gate is `func_02085980/func_020859e0(this, x)` (thumb).

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

// ---------------------------------------------------------------- external callees
EXTERN_C_DECL void  func_0206d5e0(void* self);                        // 0x0206D5E0
EXTERN_C_DECL void  func_0206dcc8(void* self);                        // 0x0206DCC8
EXTERN_C_DECL void  func_0206e1b8(void* self);                        // 0x0206E1B8
EXTERN_C_DECL void  func_0206e210(void* self);                        // 0x0206E210
EXTERN_C_DECL void  func_020ffbc(void* self);                         // 0x0206FFBC
EXTERN_C_DECL void  func_0204be88(void* self);                        // 0x0204BE88  leave state
EXTERN_C_DECL void* Alloc_Class(int cls, int count, int index);       // 0x02076858
EXTERN_C_DECL u32   Rand32(void);                                    // 0x0208455C
EXTERN_C_DECL void  func_02085980(void* self);                       // 0x02085980  thumb
EXTERN_C_DECL void  func_020859e0(void* self, u8 arg);               // 0x020859E0  thumb
EXTERN_C_DECL void* GetGlobalContext(void);                          // 0x0208DA4C
EXTERN_C_DECL void* Game_getData(void* ctx, u32 id);                 // 0x0208DDCC
EXTERN_C_DECL void  func_02029c60(void* p, int a, int b);             // 0x02029C60
EXTERN_C_DECL int   func_0200d948(int a, void* b, int c);             // 0x0200D948
EXTERN_C_DECL void  func_02085f80(int id);                            // 0x02085F80  thumb
EXTERN_C_DECL int   func_02048ee4(void);                             // 0x02048EE4
EXTERN_C_DECL void* func_020460e8(int a);                            // 0x020460E8
EXTERN_C_DECL void  func_02076fe0(int a);                            // 0x02076FE0
EXTERN_C_DECL void  func_020366c(void* a, int b, int c, int d, int e);// 0x0208366C  thumb
EXTERN_C_DECL void  func_020365c(void* a, int b, int c, int d, int e);// 0x0208365C  thumb
EXTERN_C_DECL u16   func_0203ca8(u16 a, u16 b);                      // 0x02083CA8  thumb
EXTERN_C_DECL void  func_0201c28(u16 a, u16 b, int c);               // 0x02021C28

// GetGlobalContext()->byte 0xCB0 : which player/character slot is live this frame.
EXTERN_C_DECL u8 g_curChar[0xCB1];

// per-screen dispatch tables (one trampoline each, see the // rom: lines below)
EXTERN_C_DECL void (*g_chimeTab_ddc8[])(void*);      // 0x02115F10
EXTERN_C_DECL void (*g_chimeTab_dfe4[])(void*);      // 0x02115F30
EXTERN_C_DECL void (*g_chimeTab_e2c8[])(void*);      // 0x02115EF0
EXTERN_C_DECL void (*g_chimeTab_e3d0[])(void*);      // 0x02115EB8
EXTERN_C_DECL void (*g_chimeTab_e4d8[])(void*);      // 0x02115EE0
EXTERN_C_DECL void (*g_chimeTab_e5fc[])(void*);      // 0x02115EC8
EXTERN_C_DECL void (*g_chimeTab_e87c[])(void*);      // 0x02115F08
EXTERN_C_DECL void (*g_chimeTab_e93c[])(void*);      // 0x02115F38
EXTERN_C_DECL void (*g_chimeTab_eba0[])(void*);      // 0x02115ED0
EXTERN_C_DECL void (*g_chimeTab_ecdc[])(void*);      // 0x02115ED8
EXTERN_C_DECL void (*g_chimeTab_ee40[])(void*);      // 0x02115F18
EXTERN_C_DECL void (*g_chimeTab_ef6c[])(void*);      // 0x02115EC0
EXTERN_C_DECL void (*g_chimeTab_f0a8[])(void*);      // 0x02115F28
EXTERN_C_DECL void (*g_chimeTab_f174[])(void*);      // 0x02115F40
EXTERN_C_DECL void (*g_chimeTab_f3e4[])(void*);      // 0x020DB0C8
EXTERN_C_DECL void (*g_chimeTab_f680[])(void*);      // 0x020DB0D4

// shared data pools
EXTERN_C_DECL u8    g_02116104[];     // 8-byte records, indexed by Rand32()&3
EXTERN_C_DECL u8    g_0212c75c[];     // per-character s16 pairs
EXTERN_C_DECL u8    g_0211618e[];
EXTERN_C_DECL u8    g_02115fa4[];
EXTERN_C_DECL u8    g_02115eb1[];
EXTERN_C_DECL u8    g_0212c594[];
EXTERN_C_DECL u8    g_0212c7c8[];     // global count / player table
EXTERN_C_DECL u8    g_02115ea3[];     // shift table
EXTERN_C_DECL u8    g_02115eaa[];
EXTERN_C_DECL u8    g_02115e9c[];
EXTERN_C_DECL u8    g_02115f8a[];
EXTERN_C_DECL u8    g_02171d24[];     // per-character counters
EXTERN_C_DECL u8    g_0212c7f5[];
EXTERN_C_DECL u8    g_020c91fc[];     // s16 lut indexed 2*v
EXTERN_C_DECL u8    g_020cf9b8[];     // per-player u32
EXTERN_C_DECL u8    g_02134954[];     // per-cog u32
EXTERN_C_DECL u8    g_020db0dc[];     // u16 lut
EXTERN_C_DECL u8    g_020db0c8[];     // u16 lut
EXTERN_C_DECL u8    g_0212c648[];     // screen globals
EXTERN_C_DECL u8    g_020db408[];     // u32 lut
EXTERN_C_DECL u8    g_020db1f0[];
EXTERN_C_DECL u8    g_02103da4[];
EXTERN_C_DECL u8    g_020db4e0[];     // u8 lut
EXTERN_C_DECL u8    g_020db4da[];     // u16 lut
EXTERN_C_DECL u8    g_020db4f0[];
EXTERN_C_DECL u8    g_020db4f8[];
EXTERN_C_DECL u8    g_020db510[];     // per-player cogs (8 bytes each)
     // 3 s16 per player





     // 18 s16 per player

EXTERN_C_DECL u8    g_020db0bc[];     // u32 lut
EXTERN_C_DECL u8    g_020cf91c[];     // s16 lut
     // 3 s16 per player
EXTERN_C_DECL u8    g_020db0e0[];     // u16 lut
EXTERN_C_DECL u8    g_020db1c8[];
EXTERN_C_DECL u8    g_020db200[];
EXTERN_C_DECL u8    g_020db130[];
EXTERN_C_DECL u8    g_021348d8[];

// 68-byte s16 blocks copied verbatim onto the stack by 0x0206E4F4 / 0x0206E9AC.
struct Chime_pos34 { s16 v[34]; };
struct Chime_pos3  { u32 v[3]; };
struct Chime_pos6  { u32 v[6]; };
EXTERN_C_DECL Chime_pos34 g_020dae44;
EXTERN_C_DECL Chime_pos34 g_020dae58;
EXTERN_C_DECL Chime_pos34 g_020dae9c;
EXTERN_C_DECL Chime_pos34 g_020daf0c;
EXTERN_C_DECL Chime_pos34 g_020daf3c;
EXTERN_C_DECL Chime_pos34 g_020daeBc;
EXTERN_C_DECL Chime_pos34 g_020daee4;
EXTERN_C_DECL Chime_pos3  g_020dae38;
EXTERN_C_DECL Chime_pos3  g_020dadf0;
EXTERN_C_DECL Chime_pos3  g_020dae20;
EXTERN_C_DECL Chime_pos3  g_020dae08;
EXTERN_C_DECL Chime_pos3  g_020dadfc;
EXTERN_C_DECL Chime_pos3  g_020dae14;
EXTERN_C_DECL Chime_pos6  g_020dae6c;
EXTERN_C_DECL Chime_pos6  g_020dae84;
EXTERN_C_DECL Chime_pos3  g_020dae2c;

// The +0x1C control word.  The ROM reads bits 20..23 as `lsl #8 / lsr #28` and inserts them at
// 16..19 as `lsl #28 / lsr #12`: bitfield codegen, which no mask-and-shift spelling reproduces.
struct ChimeCtrl {
    u32 low : 2;    // bits  0..1
    u32     : 12;
    u32 f14 : 2;    // bits 14..15
    u32 f16 : 4;    // bits 16..19
    u32 f20 : 4;    // bits 20..23
    u32     : 6;
    u32 f30 : 2;    // bits 30..31
};
#define CTRL(p) (*(ChimeCtrl *)((char *)(p) + 0x1c))

// ---------------------------------------------------------------- shared fragments
// "did somebody else take over this object?"  (the ROM's common tail)
static inline void chime_check_owner(void* p)
{
    if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0))
        func_0204be88(p);
}

// common 0x1C control-word reprogramming: (x & ~0xf00000) | (v << 20)
static inline void chime_set_mid(void* p, u32 v)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xf00000u) | v;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xf0000u)
                    | (((F(u32, p, 0x1c) >> 20) & 0xf) << 16);
}

// and the low two bits
static inline void chime_set_low(void* p, u32 v)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | v;
}


// rom: 0x0206ffbc func_0206ffbc
asm void func_0206ffbc(void* p)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r5, r0
    ldrb ip, [r5, #0xa]
    ldr r0, =0xffff
    ldr r2, =g_dirS8
    mov r1, ip, lsl #0x1e
    mov r3, r1, lsr #0x1d
    add r1, ip, #2
    ldrsh r6, [r2, r3]
    and r2, r1, #3
    and r1, ip, #0xc
    add r3, r2, r1
    ldrh r4, [r5, #0x7c]
    ldr r2, =data_020db0dc
    mov r3, r3, lsl #1
    add r1, r4, r6
    mov r1, r1, lsl #0x10
    ldrh r4, [r2, r3]
    strh r0, [r5, #0x7e]
    mov r7, r1, lsr #0x10
    mov r6, r6, lsl #0x10
    mov r8, #0
_L2070014:
    ldrh r1, [r5, #0x50]
    mov r0, r7
    bl MapTileAt2
    cmp r4, r0
    streqh r7, [r5, #0x7e]
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    add r0, r8, #1
    mov r0, r0, lsl #0x10
    add r1, r7, r6, lsr #16
    mov r8, r0, lsr #0x10
    mov r0, r1, lsl #0x10
    cmp r8, #8
    mov r7, r0, lsr #0x10
    blo _L2070014
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x02070098 func_02070098
asm void func_02070098(void* p)
{
    mov r2, #0x3c
    mov r3, #1
    strb r2, [r0, #0x17]
    ldr r1, =0x21348d8
    strb r3, [r0, #0x14]
    ldrb r3, [r1]
    ldr r2, =data_020db4e0
    ldr r1, =data_020db4da
    ldrb r3, [r2, r3]
    mov r2, r3, lsl #1
    ldrh r1, [r1, r2]
    strb r3, [r0, #0x7d]
    strb r1, [r0, #0x7c]
    bx lr
}

// rom: 0x02070140 func_02070140
asm void func_02070140(void* p)
{
    stmfd sp!, {r4, lr}
    ldrb r1, [r0, #0xa]
    ldr r3, [r0, #0x1c]
    ldr r2, =data_020db510
    bic r3, r3, #3
    sub ip, r1, #1
    orr lr, r3, #2
    mov r4, #1
    mov r3, #0x28
    ldrb r1, [r0, #0xb]
    ldr r2, [r2, ip, lsl #2]
    strb r4, [r0, #0x14]
    str lr, [r0, #0x1c]
    ldrb ip, [r2, r1]
    sub r2, r3, #0x68
    strh ip, [r0, #0x32]
    strh r3, [r0, #0x36]
    strh r2, [r0, #0x3a]
    bl Obj_SetTile
    ldmia sp!, {r4, pc}
}
