typedef unsigned int u32;
typedef signed int s32;

#if FUNCTION == 409
typedef unsigned char u8;
typedef u32 (*Read)(void *, u32, u32, u32);
typedef struct { u32 next, key, position, data; } Sector;
typedef struct { u32 next, key, position, data, buffer; } Block;
typedef struct {
    u32 header[7], hashSize, sizeA, count, numB, numA;
    void *device;
    Read sync, async;
    void *thread, *current;
    Sector *pendingA, *doneA, *freeA;
    Block *pendingB, *doneB, *freeB;
    u32 hashes, sectors, blocks;
    Sector *nodesA;
    Block *nodesB;
} Cache;

void func_02019dd4(void);
void func_02015ae4(u32, void *, u32);
void func_0200de4c(void *);
void func_0200de64(void *, const void *, u32);
void ARM9i_VerifyHmac(const u32 *, void *, u32);
extern u8 data_0218abc4[64], data_021bfbfc[100], data_021bfb98[100];

#define ALIGN32(n) (((n) + 31) & ~31u)

#pragma opt_rotateloops off
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_invariants off
/* rom: 0x0218b0e4 */
void ARM9i_InitCacheLayout(Cache *ctx, const u32 *header, u32 buffer, u32 size,
                           Read sync, Read async, void *device) {
    u32 sizeA = header[128];
    u32 hashSize = header[127];
    u32 count = header[129];
    int j;
    u32 start, end, sectors, blocks, nodesA, nodesB, limit;
    u8 inner[64], outer[64];
    Sector *a;
    u32 i;
    u32 stride;
    Block *b;

    start = ALIGN32(buffer);
    ctx->hashes = start;
    end = (start + size) & ~31u;
    sectors = start + ALIGN32(hashSize);
    ctx->sectors = sectors;
    blocks = sectors + ALIGN32(sizeA * 32);
    ctx->blocks = blocks;
    nodesA = blocks + ALIGN32(((count * 20u + 0x5ff) & ~0x5ffu) * 4);
    nodesB = nodesA + 32 * sizeof(Sector);
    limit = nodesB + ALIGN32(4 * sizeof(Block));
    ctx->nodesA = (Sector *)nodesA;
    ctx->nodesB = (Block *)nodesB;
    if (limit > end) {
        func_02019dd4();
        return;
    }
    func_02015ae4(0, (void *)start, limit - start);

    ctx->header[0] = header[120];
    ctx->header[1] = header[121];
    ctx->header[2] = header[122];
    ctx->header[3] = header[123];
    ctx->header[4] = header[124];
    ctx->header[5] = header[125];
    ctx->header[6] = header[126];
    ctx->hashSize = header[127];
    ctx->sizeA = sizeA;
    ctx->count = count;
    ctx->numB = 4;
    ctx->numA = 32;
    ctx->sync = sync;
    ctx->async = async;
    ctx->device = device;

    for (j = 0; j < 64; j++) {
        inner[j] = data_0218abc4[j] ^ 0x36;
        outer[j] = data_0218abc4[j] ^ 0x5c;
    }
    func_0200de4c(data_021bfbfc);
    func_0200de4c(data_021bfb98);
    func_0200de64(data_021bfbfc, inner, 64);
    func_0200de64(data_021bfb98, outer, 64);
    ctx->sync(ctx->device, ctx->hashes, ctx->header[6], ctx->hashSize);
    ARM9i_VerifyHmac(header + 202, (void *)ctx->hashes, ctx->hashSize);

    a = ctx->nodesA;
    for (i = 0; i < ctx->numA; i++) {
        a[i].next = (u32)a + (i - 1) * sizeof(Sector);
        a[i].data = ctx->sectors + i * ctx->sizeA;
        a[i].key = ~0u;
    }
    ctx->nodesA[0].next = 0;
    ctx->freeA = &ctx->nodesA[ctx->numA - 1];
    ctx->pendingA = 0;
    ctx->doneA = 0;

    stride = count * 20u;
    stride = (stride + 0x5ff) & ~0x5ffu;
    b = ctx->nodesB;
    for (i = 0; i < ctx->numB; i++) {
        b[i].next = (u32)&b[i + 1];
        b[i].key = ~0u;
        b[i].buffer = ctx->blocks + i * stride;
    }
    ctx->freeB = ctx->nodesB;
    ctx->nodesB[ctx->numB - 1].next = 0;
    ctx->pendingB = 0;
    ctx->doneB = 0;
}
#endif

#if FUNCTION == 410
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc20(u32 a, u32 b, u32 c)
{
    __asm__ volatile ("swi 0x20" : : "r"(a), "r"(b), "r"(c) : "memory", "cc");
}
#pragma thumb off
#endif

#if FUNCTION == 411
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
s32 ARM9i_Svc22(const void *source, void *work, u32 a, u32 b)
{
    s32 result;
    __asm__ volatile ("swi 0x22" : "=r"(result) : "0"(source), "r"(work), "r"(a), "r"(b) : "memory", "cc");
    return result;
}
#pragma thumb off
#endif

#if FUNCTION == 412
/* rom: 0x021876fc. */
#pragma thumb on
asm void ARM9i_Svc24(void)
{
    mov r3, #0x60
    add r3, r0
    mov r2, #0
    str r2, [r3, #0]
    swi 0x24
    bx lr
}
#pragma thumb off
#endif

#if FUNCTION == 413
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc25(void *context, const void *data, u32 length)
{
    __asm__ volatile ("swi 0x25" : : "r"(context), "r"(data), "r"(length) : "memory", "cc");
}
#pragma thumb off
#endif

#if FUNCTION == 414
/* rom: 0x0218770c; two trailing zero alignment bytes. */
#pragma thumb on
asm void ARM9i_Svc26(void)
{
    mov r12, r1
    add r1, r0, #0
    mov r0, r12
    swi 0x26
    bx lr
    dcb 0
    dcb 0
}
#pragma thumb off
#endif

#if FUNCTION == 415
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc27(u32 a, u32 b, u32 c)
{
    __asm__ volatile ("swi 0x27" : : "r"(a), "r"(b), "r"(c) : "memory", "cc");
}
#pragma thumb off
#endif

#if FUNCTION == 416
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc28(u32 a, u32 b)
{
    __asm__ volatile ("swi 0x28" : : "r"(a), "r"(b) : "memory", "cc");
}
#pragma thumb off
#endif
