/* Descriptive semantics; no original SDK identity is asserted.
 * References outside the native registry use PAL-address names resolved per
 * region through dsd/arm9i/externals.tsv. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned long long u64;


#if FUNCTION == 301
/* rom: 0x0218982c */
u32 ARM9i_ReadRegisterAddress54(void);
u32 ARM9i_GetAddress54Plus(u32 index) {
    return ARM9i_ReadRegisterAddress54() + (index << 16);
}
#endif

#if FUNCTION == 302
/* rom: 0x02189840 */
u32 ARM9i_ReadRegisterAddress58(void);
u32 ARM9i_GetAddress58Plus(u32 index) {
    return ARM9i_ReadRegisterAddress58() + (index << 15);
}
#endif

#if FUNCTION == 303
/* rom: 0x02189854 */
u32 ARM9i_ReadRegisterAddress5c(void);
u32 ARM9i_GetAddress5cPlus(u32 index) {
    return ARM9i_ReadRegisterAddress5c() + (index << 15);
}
#endif

#if FUNCTION == 304
/* rom: 0x021895f8 */
void ARM9i_StartChannelCopyRaw(u32 index, u32 a, u32 b);
void ARM9i_Forward0218958c(u32 index, u32 a, u32 b) {
    ARM9i_StartChannelCopyRaw(index, a, b);
}
#endif

#if FUNCTION == 305
/* rom: 0x0218a860 */
struct ARM9iPair { u32 first, second; };
extern struct ARM9iPair data_020dfbe4;
void ARM9i_SetPairSecond(u32 value) {
    data_020dfbe4.second = value;
}
#endif

#if FUNCTION == 306
/* rom: 0x0218a870 */
struct ARM9iPair { u32 first, second; };
extern struct ARM9iPair data_020dfbe4;
u32 ARM9i_GetPairSecond(void) {
    return data_020dfbe4.second;
}
#endif

#if FUNCTION == 307
/* rom: 0x0218a7b8 */
void func_0218a880(int mode);
void ARM9i_Start0218a880(void) {
    func_0218a880(1);
}
#endif

#if FUNCTION == 308
/* rom: 0x0218a848 */
struct ARM9iChain { void *head; };
extern struct ARM9iChain data_021bfaf0;
void func_0201d650(void *head);
void ARM9i_RunChain021bfaf0(void) {
    func_0201d650(data_021bfaf0.head);
}
#endif

#if FUNCTION == 309
/* rom: 0x02188e9c */
void func_0200e608(void);
void ARM9i_Forward0200e608(void) {
    func_0200e608();
}
#endif

#if FUNCTION == 310
/* rom: 0x02188ea8 */
void func_0200e644(void);
void ARM9i_Forward0200e644(void) {
    func_0200e644();
}
#endif

#if FUNCTION == 311
/* rom: 0x02188ac0 */
int ARM9i_SeekWithStatus(u32 a, u32 b, u32 *out, int flag);
int ARM9i_Call0218898cFlagged(u32 a, u32 b, u32 *out) {
    *out = 0;
    return ARM9i_SeekWithStatus(a, b, out, 1);
}
#endif

#if FUNCTION == 312
/* rom: 0x02189338 */
void ARM9i_WriteRegisterControl(u32 mode, u32 value);
void ARM9i_InitChannelTable(void);
void ARM9i_ResetControlAndTable(void) {
    ARM9i_WriteRegisterControl(0x80000000u, 0x60000);
    ARM9i_InitChannelTable();
}
#endif

#if FUNCTION == 313
/* rom: 0x02189548 */
struct ARM9iChannel { u32 active, value, size; s32 handle; };
extern struct ARM9iChannel data_021bfa60[4];
void ARM9i_InitChannelTable(void) {
    struct ARM9iChannel *channel = data_021bfa60;
    int i;
    for (i = 0; i <= 3; i++, channel++) {
        channel->active = 1;
        channel->value = 0;
        channel->size = 0x40000;
        channel->handle = -1;
    }
}
#endif

#if FUNCTION == 314
/* rom: 0x0218a514 */
void func_020172bc(u32 a, void *b, u32 c);
void func_02017434(u32 a);
void ARM9i_Setup02fff680(u32 value) {
    func_020172bc(value, (void *)0x02fff680, 0);
    func_02017434(value);
}
#endif

#if FUNCTION == 315
/* rom: 0x0218a558 */
void ARM9i_Setup02fff680(u32 value);
void func_02019718(u32 mask);
void ARM9i_Setup02fff680AndEnable(u32 value, u32 mask) {
    ARM9i_Setup02fff680(value);
    func_02019718(mask);
}
#endif

#if FUNCTION == 316
/* rom: 0x0218950c */
u32 ARM9i_ReadRegisterActive(u32 index);
void ARM9i_WaitRegisterInactive(u32 index) {
    while (ARM9i_ReadRegisterActive(index) == 1) {
    }
}
#endif

#if FUNCTION == 317
/* rom: 0x021897a0 */
extern void (*const data_02189604[])(u32);
void ARM9i_DispatchTable02189604(u32 index, u32 arg) {
    data_02189604[index](arg);
}
#endif

#if FUNCTION == 318
/* rom: 0x0218a5b8 */
void func_02017f64(void);
void func_02018cf0(u32 a, u32 b, u32 c);
void ARM9i_Call02017f64ThenShift(void) {
    func_02017f64();
    func_02018cf0(3, 0x8000000, 50);
}
#endif

#if FUNCTION == 319
/* rom: 0x0218aa10 */
void ARM9i_CopyAligned(void *ctx, u32 b, u32 c, u32 d);
extern u8 data_021bfb28[];
u32 ARM9i_Call0218b768Ctx(u32 a, u32 b, u32 c, u32 d) {
    ARM9i_CopyAligned(data_021bfb28, b, c, d);
    return d;
}
#endif

#if FUNCTION == 320
/* rom: 0x02187538 */
#pragma thumb on
struct ARM9iBlockEntry { u8 name[32]; u32 size; u32 offset; s32 value; u8 digest[20]; };
struct ARM9iBlockInfo { u32 preserved; u16 count; u8 extended; u8 pad; u32 preserved2[6]; struct ARM9iBlockEntry *entries; };
extern u32 data_021b1bb0;
extern struct ARM9iBlockInfo data_021b1bb4;
s32 ARM9i_GetBlockBytes(void) {
    if (data_021b1bb0 != 0) return data_021b1bb4.count << 6;
    return -1;
}
#pragma thumb off
#endif

#if FUNCTION == 321
/* rom: 0x021896ac */
extern void (*const data_0218961c[])(u32, u32);
void ARM9i_DispatchTable0218961c(u32 index, u32 a, u32 b) {
    data_0218961c[index](a, b);
}
#endif

#if FUNCTION == 322
/* rom: 0x02189744 */
extern void (*const data_02189610[])(u32, u32);
void ARM9i_DispatchTable02189610(u32 index, u32 a, u32 b) {
    data_02189610[index](a, b);
}
#endif

#if FUNCTION == 323
/* rom: 0x0218a538 */
u32 func_02019704(void);
void ARM9i_Setup02fff680Read(u32 value);
u32 ARM9i_Call0218a4ecSaved(u32 value) {
    u32 saved = func_02019704();
    ARM9i_Setup02fff680Read(value);
    return saved;
}
#endif

#if FUNCTION == 324
/* rom: 0x0218a804 */
struct ARM9iChain { void *head; };
extern struct ARM9iChain data_021bfae8;
void func_0201d56c(struct ARM9iChain *chain, u32 a, u32 b, u32 c);
void ARM9i_PostToChain021bfae8(u32 value) {
    func_0201d56c(&data_021bfae8, value, 0xff, 0);
}
#endif

#if FUNCTION == 325
/* rom: 0x0218a824 */
struct ARM9iChain { void *head; };
extern struct ARM9iChain data_021bfaf0;
void func_0201d56c(struct ARM9iChain *chain, u32 a, u32 b, u32 c);
void ARM9i_PostToChain021bfaf0(u32 a, u32 b) {
    func_0201d56c(&data_021bfaf0, a, b, 0);
}
#endif

#if FUNCTION == 326
/* rom: 0x02187d50 */
u32 ARM9i_MapStatus(u32 value);
void func_020100b8(u32 target, u32 status);
struct ARM9iStatusSource { u32 preserved; u32 status; u8 preserved2[0x800]; u32 target; };
void ARM9i_ReportMappedStatus(struct ARM9iStatusSource *source) {
    u32 target = source->target;
    func_020100b8(target, ARM9i_MapStatus(source->status));
}
#endif

#if FUNCTION == 327
/* rom: 0x021870e0 */
#pragma thumb on
extern u8 data_020df5a0[];
extern u8 data_020df5ac[];
u32 ARM9i_RunWithStatus0200e934(const void *name);
u32 ARM9i_OpenNamedArchive(u32 which) {
    const void *name;
    switch (which) {
    case 0:
        name = data_020df5a0;
        break;
    case 1:
        name = data_020df5ac;
        break;
    default:
        return 6;
    }
    return ARM9i_RunWithStatus0200e934(name);
}
#pragma thumb off
#endif

#if FUNCTION == 328
/* rom: 0x021894e4 */
void ARM9i_StopChannel(u32 index);
void ARM9i_StopAllChannels(void) {
    ARM9i_StopChannel(0);
    ARM9i_StopChannel(1);
    ARM9i_StopChannel(2);
    ARM9i_StopChannel(3);
}
#endif

#if FUNCTION == 329
/* rom: 0x021894ac */
u32 func_02019704(void);
void func_02019718(u32 state);
void ARM9i_StopChannel(u32 index) {
    u32 state = func_02019704();
    volatile u32 *control = (volatile u32 *)(0x04004000 + index * 28 + 0x11c);
    *control &= ~0x80000000u;
    *control;
    *control;
    func_02019718(state);
}
#endif

#if FUNCTION == 330
/* rom: 0x0218947c */
u32 func_02019704(void);
void func_02019718(u32 state);
void ARM9i_WaitChannelIdle(u32 index) {
    u32 state = func_02019704();
    while (*(volatile u32 *)(0x0400411c + index * 28) & 0x80000000u) {
    }
    func_02019718(state);
}
#endif

#if FUNCTION == 331
/* rom: 0x0218a4ec */
u16 func_020173dc(void);
void func_02017238(u16 value, void *area, u32 flags);
void ARM9i_Setup02fff680Read(u16 *out) {
    *out = func_020173dc();
    func_02017238(*out, (void *)0x02fff680, 0);
}
#endif

#if FUNCTION == 332
/* rom: 0x021871b4 */
#pragma thumb on
struct ARM9iJobInfo { u32 preserved[3]; u32 flags; };
struct ARM9iJob { u32 preserved[2]; struct ARM9iJobInfo *info; };
struct ARM9iWorker {
    u32 (*direct)(struct ARM9iJob *job, u32 a, u32 b, u32 c);
    u32 a, b, c;
    u8 queue[32];
};
void func_02018090(void *queue, u32 *message, u32 block);
void func_020100b8(u32 message, u32 result);
void ARM9i_DrainWorkQueue(struct ARM9iWorker *worker) {
    u32 message;
    for (;;) {
        u32 job;
        func_02018090(worker->queue, &message, 1);
        job = message;
        if (job == 0) break;
        func_020100b8(job, worker->direct((struct ARM9iJob *)job, worker->a, worker->b, worker->c));
    }
}
#pragma thumb off
#endif

#if FUNCTION == 333
/* rom: 0x021871e4 */
#pragma thumb on
struct ARM9iJobInfo { u32 preserved[3]; u32 flags; };
struct ARM9iJob { u32 preserved[2]; struct ARM9iJobInfo *info; };
struct ARM9iWorker {
    u32 (*direct)(struct ARM9iJob *job, u32 a, u32 b, u32 c);
    u32 a, b, c;
    u8 queue[32];
};
extern struct ARM9iWorker data_0218ca6c;
void func_02017ffc(void *queue, struct ARM9iJob *job, u32 block);
u32 ARM9i_SubmitJob(struct ARM9iJob *job, u32 a, u32 b, u32 c) {
    struct ARM9iWorker *worker = &data_0218ca6c;
    u32 result;
    if (job->info->flags & 4) {
        result = worker->direct(job, a, b, c);
    } else {
        worker->a = a;
        worker->b = b;
        worker->c = c;
        func_02017ffc(worker->queue, job, 1);
        result = 0x100;
    }
    return result;
}
#pragma thumb off
#endif

#if FUNCTION == 334
/* rom: 0x0218a7c8 */
void func_02017080(u32 index, void *area);
u32 func_02019704(void);
void ARM9i_SignalSharedFlag(void) {
    *(volatile u8 *)0x02fffff4 = 0;
    func_02017080(0, (void *)0x02fffff0);
    func_02017080(1, (void *)0x02fffff0);
    func_02019704();
    *(volatile u8 *)0x02fffff4 = 1;
}
#endif

#if FUNCTION == 335
/* rom: 0x0218a9cc */
u32 func_02019704(void);
void func_02019718(u32 state);
extern u32 data_021bfaec;
u32 ARM9i_TryClaimOnce(void) {
    u32 state = func_02019704();
    if (data_021bfaec != 0) {
        func_02019718(state);
        return 0;
    }
    data_021bfaec = 1;
    func_02019718(state);
    return 1;
}
#endif

#if FUNCTION == 336
/* rom: 0x02187780 */
extern u8 data_021b2c40[];
extern u8 data_021ba100[];
extern u8 data_021b4900[];
extern u8 *data_021b2bd8;
extern u8 *data_021b2c00;
extern u8 *data_021b2bdc;
void ARM9i_InitBufferPointers(void) {
    data_021b2bd8 = data_021b2c40;
    data_021b2c00 = data_021ba100;
    data_021b2bdc = data_021b4900;
}
#endif

#if FUNCTION == 337
/* rom: 0x021875f4 */
#pragma thumb on
struct ARM9iBlockEntry { u8 name[32]; u32 size; u32 offset; s32 value; u8 digest[20]; };
struct ARM9iBlockInfo { u32 preserved; u16 count; u8 extended; u8 pad; u32 preserved2[6]; struct ARM9iBlockEntry *entries; };
extern u32 data_021b1bb0;
extern struct ARM9iBlockInfo data_021b1bb4;
s32 ARM9i_GetBlockEntryValue(s32 index) {
    if (data_021b1bb0 == 0 || data_021b1bb4.entries == 0 || index >= data_021b1bb4.count || index < 0 || (index >= 3 && data_021b1bb4.extended == 0) || index >= 9)
        return -1;
    return data_021b1bb4.entries[index].value;
}
#pragma thumb off
#endif

#if FUNCTION == 338
/* rom: 0x0218a570 */
struct ARM9iIrqSlot { u32 handler; u32 enabled; u32 arg; };
extern struct ARM9iIrqSlot data_021298b4[];
u32 func_02016f48(u32 mask);
void ARM9i_SetIrqHandler(u32 index, u32 handler, u32 arg) {
    data_021298b4[index].handler = handler;
    data_021298b4[index].arg = arg;
    data_021298b4[index].enabled = func_02016f48(1 << (index + 28)) & (1 << (index + 28));
}
#endif

#if FUNCTION == 339
/* rom: 0x0218a458 */
u32 func_0201a1dc(u32 reg, u32 value, u32 mask);
void func_020046b8(u32 ticks);
void ARM9i_WaitDisplayWrite(u32 mask, u32 value) {
    while (func_0201a1dc(18, value, mask) != 0) {
        func_020046b8(1);
    }
}
#endif

#if FUNCTION == 340
/* rom: 0x02188ad8 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iFileRequest { u32 preserved; u32 handle; };
u32 func_0200e818(u32 handle);
u32 ARM9i_RunWithStatus0200e818(u32 unused, struct ARM9iFileRequest *request) {
    struct ARM9iFileStatus status;
    u32 handle = request->handle;
    u32 result;
    func_0200e42c(&status, 1);
    if (func_0200e818(handle) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 341
/* rom: 0x02188fdc */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
u32 func_0200e934(const void *name);
u32 ARM9i_RunWithStatus0200e934(const void *name) {
    struct ARM9iFileStatus status;
    u32 result;
    func_0200e42c(&status, 1);
    if (func_0200e934(name) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 342
/* rom: 0x02189350 */
struct ARM9iChannel { u32 active, value, size; s32 handle; };
extern struct ARM9iChannel data_021bfa60[4];
void func_021890d0(u32 a, u32 index, u32 b, u32 c, u32 d, u32 e, struct ARM9iChannel *channel, s32 f, u32 g);
void ARM9i_StartChannelTransfer(u32 index, u32 c, u32 d, u32 e) {
    func_021890d0(0, index, 0, c, d, e, &data_021bfa60[index], -1, 0x80000000u);
}
#endif

#if FUNCTION == 343
/* rom: 0x0218a76c */
u32 ARM9i_TryClaimOnce(void);
void ARM9i_Start0218a880(void);
void func_0201d650(void *head);
struct ARM9iChainState { u32 preserved[5]; u32 value; };
extern struct ARM9iChainState data_0212b920;
struct ARM9iChain { void *head; };
extern volatile struct ARM9iChain data_021bfae8;
struct ARM9iPair { u32 first, second; };
extern struct ARM9iPair data_020dfbe4;
void ARM9i_ClaimAndRunChain(u32 value) {
    void *head;
    if (ARM9i_TryClaimOnce() == 0) return;
    head = data_021bfae8.head;
    data_0212b920.value = value;
    func_0201d650(head);
    if (data_020dfbe4.second == 0) return;
    ARM9i_Start0218a880();
}
#endif

#if FUNCTION == 344
/* rom: 0x0218727c */
#pragma thumb on
u32 ARM9i_ClampToPageRemainder(u32 position, u32 length);
u32 func_02016900(void *device, u32 buffer, u32 position, u32 length);
void func_02017ffc(void *queue, u32 message, u32 block);
void func_02018090(void *queue, u32 *message, u32 block);
extern u8 data_0218b858[];
extern u8 data_0218b894[];
extern u8 data_0218b874[];
u32 ARM9i_WritePagedBlocking(u32 unused, u32 buffer, u32 position, u32 length) {
    u32 message;
    length = ARM9i_ClampToPageRemainder(position, length);
    while (func_02016900(data_0218b858, buffer, position, length) == 0) {
        func_02017ffc(data_0218b894, 2, 1);
        func_02018090(data_0218b874, &message, 1);
    }
    return length;
}
#pragma thumb off
#endif

#if FUNCTION == 345
/* rom: 0x02188a10 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iFileRequest { u32 preserved; u32 handle; };
s32 func_0200e85c(u32 handle);
u32 ARM9i_RunWithStatus0200e85c(u32 unused, struct ARM9iFileRequest *request, s32 *out) {
    struct ARM9iFileStatus status;
    s32 value = func_0200e85c(request->handle);
    u32 result;
    func_0200e42c(&status, 1);
    if (value >= 0) {
        *out = value;
        result = 0;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 346
/* rom: 0x02188a68 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iFileRequest { u32 preserved; u32 handle; };
u32 func_0200e8a4(u32 handle, u32 arg);
u32 ARM9i_RunWithStatus0200e8a4(u32 unused, struct ARM9iFileRequest *request, u32 arg) {
    struct ARM9iFileStatus status;
    u32 handle = request->handle;
    u32 result;
    func_0200e42c(&status, 1);
    if (func_0200e8a4(handle, arg) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 347
/* rom: 0x021893a0 */
struct ARM9iChannel { u32 active, value, size; s32 handle; };
extern struct ARM9iChannel data_021bfa60[4];
void func_021890d0(u32 a, u32 index, u32 b, u32 c, u32 d, u32 e, struct ARM9iChannel *channel, s32 f, u32 g);
void ARM9i_StartChannelTransferMode1(u32 index, u32 b, u32 c, u32 e) {
    func_021890d0(1, index, b, c, 0, e, &data_021bfa60[index], -1, 0x80000000u);
}
#endif

#if FUNCTION == 348
/* rom: 0x0218a064 */
u32 ARM9i_Call0218a4ecSaved(u16 *state);
void ARM9i_Setup02fff680AndEnable(u32 value, u32 mask);
u32 ARM9i_SetBankRangeState(u32 a, u32 b, u32 c, u32 d, u32 e);
u32 ARM9i_RunProtected0218a0c0(u32 a, u32 b, u32 c, u32 d, u32 e) {
    u16 saved;
    u32 mask = ARM9i_Call0218a4ecSaved(&saved);
    u32 result = ARM9i_SetBankRangeState(a, b, c, d, e);
    ARM9i_Setup02fff680AndEnable(saved, mask);
    return result;
}
#endif

#if FUNCTION == 349
/* rom: 0x02188eb4 */
struct ARM9iFile { u8 preserved[0x264]; u32 mode; };
u32 func_0201d96c(const char *path);
void func_0200fce4(struct ARM9iFile *file);
u32 func_0200fd08(struct ARM9iFile *file, const char *path, u32 length);
u32 func_0200fec4(struct ARM9iFile *file, struct ARM9iFile *owner, void *table, u32 flags);
extern u8 data_020c8fc8[];
u32 ARM9i_OpenFileWithMode(struct ARM9iFile *file, const char *path, u32 mode) {
    u32 length = func_0201d96c(path);
    u32 result;
    file->mode = mode;
    func_0200fce4(file);
    result = func_0200fd08(file, path, length);
    if (result != 0) result = func_0200fec4(file, file, data_020c8fc8, 0);
    return result;
}
#endif

#if FUNCTION == 350
/* rom: 0x0218a38c */
extern u16 data_021bfab0[][8];
int ARM9i_MarkBankRange(int bank, int start, int count, int value) {
    int changed;
    int end;
    if (bank == 0) count /= 2;
    end = start + count;
    changed = 0;
    for (; start < end; start++) {
        u16 entry = data_021bfab0[bank][start];
        if (value == (int)(entry & 0x300) >> 8) {
            data_021bfab0[bank][start] = (entry & ~0x300) | 0x300;
            changed++;
        }
    }
    return changed;
}
#endif

#if FUNCTION == 351
/* rom: 0x0218a32c */
extern u16 data_021bfab0[][8];
int ARM9i_MarkBankEntries(int bank, int value) {
    int changed = 0;
    int i;
    int count = 4;
    if (bank != 0) count = 8;
    for (i = 0; i < count; i++) {
        u16 entry = data_021bfab0[bank][i];
        if (value == (int)(entry & 0x300) >> 8) {
            data_021bfab0[bank][i] = (entry & ~0x300) | 0x300;
            changed++;
        }
    }
    return changed;
}
#endif

#if FUNCTION == 352
/* rom: 0x02187218 */
#pragma thumb on
struct ARM9iJobInfo { u32 preserved[3]; u32 flags; };
struct ARM9iJob { u32 preserved[2]; struct ARM9iJobInfo *info; };
struct ARM9iWorker {
    u32 (*direct)(struct ARM9iJob *job, u32 a, u32 b, u32 c);
    u32 a, b, c;
    u8 queue[32];
};
struct ARM9iHookTable { u8 preserved[0x48]; u32 (*submit)(struct ARM9iJob *job, u32 a, u32 b, u32 c); };
extern struct ARM9iWorker data_0218ca6c;
extern u32 data_0218ca9c[8];
extern u8 data_0218cabc[];
extern u8 data_0218cb7c[0x1000];
extern u8 data_020df5b8[];
void ARM9i_DrainWorkQueue(struct ARM9iWorker *worker);
u32 ARM9i_SubmitJob(struct ARM9iJob *job, u32 a, u32 b, u32 c);
void func_02017fd4(void *queue, u32 *buffer, u32 count);
void func_02017860(void *thread, void (*entry)(struct ARM9iWorker *), void *arg, void *stack, u32 size, u32 priority);
void func_02017b14(void *thread);
struct ARM9iHookTable *func_0200f7d4(void *name, u32 kind);
void ARM9i_StartWorker(u32 priority) {
    struct ARM9iHookTable *hooks;
    func_02017fd4(data_0218ca6c.queue, data_0218ca9c, 8);
    func_02017860(data_0218cabc, ARM9i_DrainWorkQueue, &data_0218ca6c, data_0218cb7c + sizeof(data_0218cb7c), sizeof(data_0218cb7c), priority);
    func_02017b14(data_0218cabc);
    hooks = func_0200f7d4(data_020df5b8, 3);
    data_0218ca6c.direct = hooks->submit;
    hooks->submit = ARM9i_SubmitJob;
}
#pragma thumb off
#endif

#if FUNCTION == 353
/* rom: 0x021872d4 */
#pragma thumb on
u32 ARM9i_ClampToPageRemainder(u32 position, u32 length);
u32 func_02016900(void *device, u32 buffer, u32 position, u32 length);
void func_02017ffc(void *queue, u32 message, u32 block);
extern u8 data_0218b858[];
extern u8 data_0218b894[];
extern u32 data_0218b844;
extern u32 data_0218b840;
extern u32 data_0218b848;
u32 ARM9i_WritePagedAsync(u32 unused, u32 buffer, u32 position, u32 length) {
    if (buffer == 0) {
        length = ARM9i_ClampToPageRemainder(position, length);
        func_02016900(data_0218b858, buffer, position, length);
        func_02017ffc(data_0218b894, 3, 1);
    } else if (func_02016900(data_0218b858, buffer, position, length) != 0) {
        length = 0;
    } else {
        data_0218b844 = buffer;
        data_0218b840 = position;
        data_0218b848 = length;
        func_02017ffc(data_0218b894, 1, 1);
    }
    return length;
}
#pragma thumb off
#endif

#if FUNCTION == 354
/* rom: 0x021893f8 */
struct ARM9iChannel { u32 active, value, size; s32 handle; };
extern struct ARM9iChannel data_021bfa60[4];
void func_021891ec(u32 a, u32 index, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, struct ARM9iChannel *channel, s32 h, u32 i);
void ARM9i_StartChannelCopy(u32 index, u32 b, u32 c, u32 e, u32 f, u32 g) {
    func_021891ec(1, index, b, c, 0, e, f, g, &data_021bfa60[index], -1, 0x80000000u);
}
#endif

#if FUNCTION == 355
/* rom: 0x021884b0 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iFileHandle { u32 preserved; u32 handle; u32 preserved2; u32 flags; };
u32 func_0200e680(u32 handle);
u32 ARM9i_CloseWithStatus0200e680(u32 unused, struct ARM9iFileHandle *file) {
    struct ARM9iFileStatus status;
    u32 handle = file->handle;
    u32 result;
    func_0200e42c(&status, 1);
    if (func_0200e680(handle) != 0) {
        result = 0;
        file->handle = 0;
        file->flags &= ~0x30;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 356
/* rom: 0x02188c8c */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iFileHandle { u32 preserved; u32 handle; u32 preserved2; u32 flags; };
u32 func_0200e8f0(u32 handle);
u32 ARM9i_CloseWithStatus0200e8f0(u32 unused, struct ARM9iFileHandle *file) {
    struct ARM9iFileStatus status;
    u32 handle = file->handle;
    u32 result;
    func_0200e42c(&status, 1);
    if (func_0200e8f0(handle) != 0) {
        result = 0;
        file->handle = 0;
        file->flags &= ~0x30;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 357
/* rom: 0x0218a3ec */
extern u16 data_021bfab0[][8];
u32 ARM9i_FindBankMatches(int bank, int value) {
    u32 matches = 0;
    int i;
    int count = 4;
    if (bank != 0) count = 8;
    for (i = 0; i < count; i++) {
        u16 entry = data_021bfab0[bank][i];
        int owner = (int)(entry & 0x300) >> 8;
        if ((entry & 3) == 3 && (owner == value || owner == 3)) matches |= 1 << i;
    }
    return matches;
}
#endif

#if FUNCTION == 358
/* rom: 0x0218ae54 */
struct ARM9iNode { struct ARM9iNode *next; u32 preserved; u32 position; u8 *cursor; u8 *buffer; };
struct ARM9iQueueCtx {
    u8 preserved[0x20];
    u32 size;
    u32 count;
    u32 preserved2[2];
    void *device;
    u32 (*sync)(void *device, u8 *buffer, u32 position, u32 size);
    u32 (*async)(void *device, u8 *buffer, u32 position, u32 size);
    void *thread;
    struct ARM9iNode *current;
    struct ARM9iNode *pendingA;
    struct ARM9iNode *doneA;
    u32 preserved3;
    struct ARM9iNode *pendingB;
    struct ARM9iNode *doneB;
};
u32 func_02019704(void);
void func_02019718(u32 state);
void func_02017b14(void *thread);
void ARM9i_StartNextIo(struct ARM9iQueueCtx *ctx);
void ARM9i_CompleteCurrent(struct ARM9iQueueCtx *ctx) {
    u32 state = func_02019704();
    struct ARM9iNode *node;
    if (ctx->current == ctx->pendingA) {
        node = ctx->pendingA;
        ctx->pendingA = node->next;
        node->next = ctx->doneA;
        ctx->doneA = node;
    } else {
        node = ctx->pendingB;
        ctx->pendingB = node->next;
        node->next = ctx->doneB;
        ctx->doneB = node;
    }
    ctx->current = 0;
    func_02019718(state);
    func_02017b14(ctx->thread);
    ARM9i_StartNextIo(ctx);
}
#endif

#if FUNCTION == 359
/* rom: 0x0218aa2c */
struct ARM9iRequest { u32 status; void (*callback)(void *ctx); u32 a; u32 c; void *buffer; u32 size; u32 result; };
extern struct ARM9iRequest data_021bfb0c;
struct ARM9iDeviceState { u8 preserved[0x508]; s32 handle; };
extern struct ARM9iDeviceState data_0217dae0;
void ARM9i_CompleteCurrent(void *ctx);
void func_020184b8(void *buffer, u32 size);
void func_020a4300(struct ARM9iRequest *request);
u32 ARM9i_SubmitFlushedRequest(u32 a, void *buffer, u32 c, u32 size) {
    if (data_0217dae0.handle == -1) {
        size = 0;
    } else {
        func_020184b8(buffer, size);
        data_021bfb0c.callback = ARM9i_CompleteCurrent;
        data_021bfb0c.a = a;
        data_021bfb0c.c = c;
        data_021bfb0c.buffer = buffer;
        data_021bfb0c.size = size;
        data_021bfb0c.status = 0;
        data_021bfb0c.result = 0;
        func_020a4300(&data_021bfb0c);
    }
    return size;
}
#endif

#if FUNCTION == 360
/* rom: 0x0218958c */
struct ARM9iChannel { u32 active, value, size; s32 handle; };
extern struct ARM9iChannel data_021bfa60[4];
u32 func_02019704(void);
void func_02019718(u32 state);
void ARM9i_WaitRegisterInactive(u32 index);
void ARM9i_StartChannelCopyRaw(u32 index, u32 src, u32 dst) {
    u32 state = func_02019704();
    struct ARM9iChannel *channel;
    ARM9i_WaitRegisterInactive(index);
    *(volatile u32 *)(0x04004000 + index * 28 + 0x104) = src;
    *(volatile u32 *)(0x04004000 + index * 28 + 0x108) = dst;
    *(volatile u32 *)(0x04004000 + index * 28 + 0x10c) = 1;
    *(volatile u32 *)(0x04004000 + index * 28 + 0x110) = 1;
    channel = &data_021bfa60[index];
    *(volatile u32 *)(0x04004000 + index * 28 + 0x11c) = channel->size | 0xa4004000u;
    func_02019718(state);
}
#endif

#if FUNCTION == 361
/* rom: 0x02187fd4 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200eb9c(u32 path);
void func_02010fdc(u32 path);
u32 ARM9i_RunPathOp0200eb9c(struct ARM9iArchive *archive, u32 unused, const char *path) {
    u32 result;
    struct ARM9iFileStatus status;
    u32 resolved = ARM9i_BuildArchivePath(archive->base, path);
    func_0200e42c(&status, 1);
    if (func_02187b78(resolved) != 0) result = 6;
    else if (func_0200eb9c(resolved) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 362
/* rom: 0x02188198 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200eccc(u32 path);
void func_02010fdc(u32 path);
u32 ARM9i_RunPathOp0200eccc(struct ARM9iArchive *archive, u32 unused, const char *path) {
    u32 result;
    struct ARM9iFileStatus status;
    u32 resolved = ARM9i_BuildArchivePath(archive->base, path);
    func_0200e42c(&status, 1);
    if (func_02187b78(resolved) != 0) result = 6;
    else if (func_0200eccc(resolved) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 363
/* rom: 0x0218898c */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iFileRequest { u32 preserved; u32 handle; };
s32 func_0200e7c0(u32 handle, s32 offset, u32 mode);
u32 ARM9i_SeekWithStatus(u32 unused, struct ARM9iFileRequest *request, s32 *position, u32 whence) {
    struct ARM9iFileStatus status;
    u32 handle = request->handle;
    u32 mode = 1;
    u32 result;
    func_0200e42c(&status, 1);
    if (whence == 0) mode = 0; else if (whence == 1) mode = 1; else if (whence == 2) mode = 2;
    *position = func_0200e7c0(handle, *position, mode);
    if (*position >= 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 364
/* rom: 0x02189f40 */
extern u16 data_021bfab0[][8];
void ARM9i_DispatchTable0218961c(u32 index, u32 a, u32 b);
void ARM9i_DispatchTable02189610(u32 index, u32 a, u32 b);
int ARM9i_ClaimBankRange(int bank, int start, int count, int value) {
    int changed;
    int end;
    if (bank == 0) count /= 2;
    end = start + count;
    changed = 0;
    for (; start < end; start++) {
        u16 entry = data_021bfab0[bank][start];
        if ((entry & 3) == value) {
            data_021bfab0[bank][start] = (entry & ~3) | 3;
            ARM9i_DispatchTable0218961c(bank, start, 1);
            ARM9i_DispatchTable02189610(bank, start, 0);
            changed++;
        }
    }
    return changed;
}
#endif

#if FUNCTION == 365
/* rom: 0x02189eb0 */
extern u16 data_021bfab0[][8];
void ARM9i_DispatchTable0218961c(u32 index, u32 a, u32 b);
void ARM9i_DispatchTable02189610(u32 index, u32 a, u32 b);
int ARM9i_ClaimBankEntries(int bank, int value) {
    int i;
    int changed = 0;
    int count = bank == 0 ? 4 : 8;
    for (i = 0; i < count; i++) {
        u16 entry = data_021bfab0[bank][i];
        if ((entry & 3) == value) {
            data_021bfab0[bank][i] = (entry & ~3) | 3;
            ARM9i_DispatchTable0218961c(bank, i, 1);
            ARM9i_DispatchTable02189610(bank, i, 0);
            changed++;
        }
    }
    return changed;
}
#endif

#if FUNCTION == 366
/* rom: 0x02189fd4 */
extern u16 data_021bfab0[][8];
void ARM9i_DispatchTable0218961c(u32 index, u32 a, u32 b);
void ARM9i_DispatchTable02189610(u32 index, u32 a, u32 b);
int ARM9i_SetBankEntriesState(int bank, int value, int state) {
    int i;
    int changed = 0;
    int count = bank == 0 ? 4 : 8;
    for (i = 0; i < count; i++) {
        u16 entry = data_021bfab0[bank][i];
        if ((entry & 3) == value) {
            data_021bfab0[bank][i] = state | (entry & ~3);
            ARM9i_DispatchTable0218961c(bank, i, state);
            ARM9i_DispatchTable02189610(bank, i, 1);
            changed++;
        }
    }
    return changed;
}
#endif

#if FUNCTION == 367
/* rom: 0x0218a0c0 */
extern u16 data_021bfab0[][8];
void ARM9i_DispatchTable0218961c(u32 index, u32 a, u32 b);
void ARM9i_DispatchTable02189610(u32 index, u32 a, u32 b);
int ARM9i_SetBankRangeState(int bank, int start, int count, int value, int state) {
    int changed;
    int end;
    if (bank == 0) count /= 2;
    end = start + count;
    changed = 0;
    for (; start < end; start++) {
        u16 entry = data_021bfab0[bank][start];
        if ((entry & 3) == value) {
            data_021bfab0[bank][start] = state | (entry & ~3);
            ARM9i_DispatchTable0218961c(bank, start, state);
            ARM9i_DispatchTable02189610(bank, start, 1);
            changed++;
        }
    }
    return changed;
}
#endif

#if FUNCTION == 368
/* rom: 0x02187108 */
#pragma thumb on
struct ARM9iNode { struct ARM9iNode *next; };
void ARM9i_CompleteCurrent(void *ctx);
void func_020196f0(void);
void func_02018090(void *queue, u32 *message, u32 block);
void func_02016a84(void *device, void *wait);
u32 func_02016900(void *device, u32 buffer, u32 position, u32 length);
void func_02017ffc(void *queue, u32 message, u32 block);
extern u8 data_0218b858[];
extern u32 data_0218b844;
extern u32 data_0218b840;
extern u32 data_0218b848;
extern u8 data_0218b894[];
extern u8 data_0218b84c[];
extern u8 data_0218b93c[];
extern u8 data_0218b874[];
void ARM9i_WriterThread(void) {
    u32 message;
    func_020196f0();
    for (;;) {
        func_02018090(data_0218b894, &message, 1);
        if (message == 0) break;
        func_02016a84(data_0218b858, data_0218b84c);
        if (message == 1) {
            if (data_0218b844 != 0) {
                while (func_02016900(data_0218b858, data_0218b844, data_0218b840, data_0218b848) == 0) {
                    func_02016a84(data_0218b858, data_0218b84c);
                }
                ARM9i_CompleteCurrent(data_0218b93c);
            }
        } else if (message == 2) {
            func_02017ffc(data_0218b874, 1, 1);
        }
    }
}
#pragma thumb off
#endif

#if FUNCTION == 369
/* rom: 0x02187558 */
#pragma thumb on
struct ARM9iBlockEntry { u8 name[32]; u32 size; u32 offset; s32 value; u8 digest[20]; };
struct ARM9iBlockInfo { u32 preserved; u16 count; u8 extended; u8 pad; u32 preserved2[6]; struct ARM9iBlockEntry *entries; };
extern u32 data_021b1bb0;
extern struct ARM9iBlockInfo data_021b1bb4;
struct ARM9iDigest { u32 words[5]; };
struct ARM9iFsFile { u32 words[18]; };
extern u8 data_020df5c8[];
extern u8 data_021b1bc0[];
u32 func_02010b1c(struct ARM9iFsFile *file, const void *path, u32 mode);
u32 func_02010c38(struct ARM9iFsFile *file, u32 offset, u32 whence);
s32 func_02010c84(struct ARM9iFsFile *file, void *buffer, s32 size);
void func_02010ba0(struct ARM9iFsFile *file);
void func_0200dea0(struct ARM9iDigest *digest, const void *data, u32 size);
u32 func_0200dec0(struct ARM9iDigest *digest, const void *expected);
u32 ARM9i_LoadBlockTable(struct ARM9iBlockEntry *buffer) {
    struct ARM9iDigest digest;
    struct ARM9iFsFile file;
    s32 size = data_021b1bb4.count << 6;
    if (data_021b1bb0 == 0 || data_021b1bb4.count == 0 || buffer == 0) return 0;
    if (func_02010b1c(&file, data_020df5c8, 1) == 0) return 0;
    if (func_02010c38(&file, 0xa0, 0) != 0 && func_02010c84(&file, buffer, size) == size) {
        func_02010ba0(&file);
        func_0200dea0(&digest, buffer, size);
        if (func_0200dec0(&digest, data_021b1bc0) == 0) return 0;
        data_021b1bb4.entries = buffer;
        return 1;
    }
    func_02010ba0(&file);
    return 0;
}
#pragma thumb off
#endif

#if FUNCTION == 370
/* rom: 0x021880f8 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200ec60(u32 path, const char *mode);
void func_02010fdc(u32 path);
u32 ARM9i_OpenPathWithMode(struct ARM9iArchive *archive, u32 unused, const char *path, u32 flags) {
    u32 result;
    char mode[16];
    struct ARM9iFileStatus status;
    char *cursor = mode;
    u32 resolved = ARM9i_BuildArchivePath(archive->base, path);
    func_0200e42c(&status, 1);
    if (flags & 1) *cursor++ = 'r';
    if (flags & 2) *cursor++ = 'w';
    *cursor = 0;
    result = 0;
    if (func_02187b78(resolved) != 0) result = 6;
    else if (func_0200ec60(resolved, mode) == 0) result = ARM9i_MapStatus(status.status);
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 371
/* rom: 0x02187f30 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200eb28(u32 path, u32 kind, const char *mode);
void func_02010fdc(u32 path);
u32 ARM9i_CreatePathWithMode(struct ARM9iArchive *archive, u32 unused, const char *path, u32 flags) {
    u32 result;
    char mode[16];
    struct ARM9iFileStatus status;
    char *cursor = mode;
    u32 resolved = ARM9i_BuildArchivePath(archive->base, path);
    func_0200e42c(&status, 1);
    if (flags & 1) *cursor++ = 'r';
    if (flags & 2) *cursor++ = 'w';
    *cursor = 0;
    result = 0;
    if (func_02187b78(resolved) != 0) result = 6;
    else if (func_0200eb28(resolved, 1, mode) == 0) result = ARM9i_MapStatus(status.status);
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 372
/* rom: 0x0218804c */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200ebf4(u32 from, u32 to);
void func_02010fdc(u32 path);
u32 ARM9i_RunPathPair0200ebf4(struct ARM9iArchive *archive, u32 unused, const char *from, u32 unused2, const char *to) {
    u32 result;
    struct ARM9iFileStatus status;
    u32 base = archive->base;
    u32 resolvedFrom = ARM9i_BuildArchivePath(base, from);
    u32 resolvedTo = ARM9i_BuildArchivePath(base, to);
    func_0200e42c(&status, 1);
    if (func_02187b78(resolvedFrom) != 0) result = 6;
    else if (func_02187b78(resolvedTo) != 0) result = 6;
    else if (func_0200ebf4(resolvedFrom, resolvedTo) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_02010fdc(resolvedFrom);
    func_02010fdc(resolvedTo);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 373
/* rom: 0x02188210 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200ed24(u32 from, u32 to);
void func_02010fdc(u32 path);
u32 ARM9i_RunPathPair0200ed24(struct ARM9iArchive *archive, u32 unused, const char *from, u32 unused2, const char *to) {
    u32 result;
    struct ARM9iFileStatus status;
    u32 base = archive->base;
    u32 resolvedFrom = ARM9i_BuildArchivePath(base, from);
    u32 resolvedTo = ARM9i_BuildArchivePath(base, to);
    func_0200e42c(&status, 1);
    if (func_02187b78(resolvedFrom) != 0) result = 6;
    else if (func_02187b78(resolvedTo) != 0) result = 6;
    else if (func_0200ed24(resolvedFrom, resolvedTo) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_02010fdc(resolvedFrom);
    func_02010fdc(resolvedTo);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 374
/* rom: 0x0218a6b0 */
void ARM9i_WaitChannelIdle(u32 index);
void ARM9i_StopChannel(u32 index);
void ARM9i_FinishChannel(u32 index) {
    if (*(volatile u32 *)(0x04004000 + index * 28 + 0x11c) & 0x10000000) {
        ARM9i_WaitChannelIdle(index);
        return;
    }
    switch (*(volatile u32 *)(0x0400411c + index * 28) & 0x0f000000) {
    case 0x04000000:
        while (*(volatile u32 *)0x040001a4 & 0x80000000u) {
        }
        return;
    case 0x08000000:
    case 0x09000000:
        ARM9i_WaitChannelIdle(index);
    case 0x0b000000:
        ARM9i_StopChannel(index);
        return;
    default:
        if (!(*(volatile u32 *)(0x0400411c + index * 28) & 0x20000000)) ARM9i_WaitChannelIdle(index);
        else ARM9i_StopChannel(index);
        return;
    }
}
#endif

#if FUNCTION == 375
/* rom: 0x02187478 */
#pragma thumb on
struct ARM9iBlockEntry { u8 name[32]; u32 size; u32 offset; s32 value; u8 digest[20]; };
struct ARM9iBlockInfo { u32 preserved; u16 count; u8 extended; u8 pad; u32 preserved2[6]; struct ARM9iBlockEntry *entries; };
extern u32 data_021b1bb0;
extern struct ARM9iBlockInfo data_021b1bb4;
struct ARM9iDigest { u32 words[5]; };
struct ARM9iFsFile { u32 words[18]; };
struct ARM9iCipher { u32 words[3]; };
extern u8 data_020df5c8[];
extern u8 data_021b1bd8[];
extern u8 data_020c8cfc[];
void func_02015ae4(u32 value, void *dst, u32 size);
u32 func_02010b1c(struct ARM9iFsFile *file, const void *path, u32 mode);
s32 func_02010c84(struct ARM9iFsFile *file, void *buffer, s32 size);
void func_02010ba0(struct ARM9iFsFile *file);
void func_0200dea0(struct ARM9iDigest *digest, const void *data, u32 size);
u32 func_0200dec0(struct ARM9iDigest *digest, const void *expected);
void func_0200de08(struct ARM9iCipher *cipher, const void *key, u32 bits);
u32 func_0200de28(struct ARM9iCipher *cipher, void *out, const void *in, const void *table);
u32 ARM9i_LoadBlockInfo(void) {
    struct ARM9iDigest digest;
    struct ARM9iDigest expected;
    struct ARM9iCipher cipher;
    struct ARM9iFsFile file;
    u8 signature[128];
    if (data_021b1bb0 != 0) return 1;
    func_02015ae4(0, &data_021b1bb4, 36);
    if (func_02010b1c(&file, data_020df5c8, 1) == 0) return 0;
    if (func_02010c84(&file, signature, 128) == 128 && func_02010c84(&file, &data_021b1bb4, 32) == 32) {
        func_02010ba0(&file);
        func_0200dea0(&digest, &data_021b1bb4, 32);
        func_0200de08(&cipher, data_021b1bd8, 0x1000);
        if (func_0200de28(&cipher, &expected, signature, data_020c8cfc) == 0) return 0;
        if (func_0200dec0(&digest, &expected) == 0) return 0;
        data_021b1bb0 = 1;
        return 1;
    }
    func_02010ba0(&file);
    return 0;
}
#pragma thumb off
#endif

#if FUNCTION == 376
/* rom: 0x02187634 */
#pragma thumb on
struct ARM9iBlockEntry { u8 name[32]; u32 size; u32 offset; s32 value; u8 digest[20]; };
struct ARM9iBlockInfo { u32 preserved; u16 count; u8 extended; u8 pad; u32 preserved2[6]; struct ARM9iBlockEntry *entries; };
extern u32 data_021b1bb0;
extern struct ARM9iBlockInfo data_021b1bb4;
struct ARM9iDigest { u32 words[5]; };
struct ARM9iFsFile { u32 words[18]; };
extern u8 data_020df5c8[];
u32 func_02010b1c(struct ARM9iFsFile *file, const void *path, u32 mode);
u32 func_02010c38(struct ARM9iFsFile *file, u32 offset, u32 whence);
s32 func_02010c84(struct ARM9iFsFile *file, void *buffer, s32 size);
void func_02010ba0(struct ARM9iFsFile *file);
void func_0200dea0(struct ARM9iDigest *digest, const void *data, u32 size);
u32 func_0200dec0(struct ARM9iDigest *digest, const void *expected);
s32 func_02016af8(void *buffer, u32 size, s32 limit);
u32 ARM9i_LoadBlockEntry(s32 index, void *buffer) {
    struct ARM9iDigest digest;
    struct ARM9iFsFile file;
    struct ARM9iBlockEntry *entry = &data_021b1bb4.entries[index];
    s32 size;
    u32 result;
    if (data_021b1bb0 == 0 || data_021b1bb4.entries == 0 || index >= data_021b1bb4.count || index < 0 || (index >= 3 && data_021b1bb4.extended == 0) || index >= 9)
        return 0;
    result = 1;
    if (func_02010b1c(&file, data_020df5c8, 1) == 0) return 0;
    if (func_02010c38(&file, entry->offset, 0) != 0) {
        size = entry->size;
        if (func_02010c84(&file, buffer, size) == size) {
            func_0200dea0(&digest, buffer, size);
            func_02010ba0(&file);
            if (func_0200dec0(&digest, entry->digest) == 0) return 0;
            if (func_02016af8(buffer, entry->size, entry->value) == 1) result = 0;
            return result;
        }
    }
    func_02010ba0(&file);
    return 0;
}
#pragma thumb off
#endif

#if FUNCTION == 377
/* rom: 0x0218b768 */
struct ARM9iThreadInfo { u32 preserved; void *current; };
extern struct ARM9iThreadInfo data_02129938;
struct ARM9iCopyCtx { u8 preserved[0x20]; u32 block; u8 preserved2[0x18]; void *thread; u32 status; };
u32 func_020197d8(void);
void func_0218b598(struct ARM9iCopyCtx *ctx, u32 dst, u32 src, u32 size);
void func_0218b390(struct ARM9iCopyCtx *ctx, u32 dst, u32 src, u32 size);
void ARM9i_CopyAligned(struct ARM9iCopyCtx *ctx, u32 dst, u32 src, u32 size) {
    ctx->thread = data_02129938.current;
    ctx->status = 0;
    if (size >= ctx->block * 16 && func_020197d8() != 1) {
        u32 head = (ctx->block - 1) & (ctx->block - src);
        u32 body = ~(ctx->block - 1) & (size - head);
        if (head != 0) {
            func_0218b598(ctx, dst, src, head);
            src += head;
            size -= head;
            dst += head;
        }
        if (body != 0) {
            func_0218b390(ctx, dst, src, body);
            src += body;
            size -= body;
            dst += body;
        }
    }
    func_0218b598(ctx, dst, src, size);
}
#endif

#if FUNCTION == 378
/* rom: 0x02188f10 */
struct ARM9iFile { u8 preserved[0x264]; u32 mode; u8 preserved2[0x34]; };
struct ARM9iChainNode { void (*callback)(void); u32 preserved[3]; };
extern struct ARM9iChainNode data_021b2c08;
extern struct ARM9iChainNode data_021b2c18;
extern struct ARM9iFile *data_021b2bd8;
extern u8 *data_021b2bdc;
void func_0200e578(void);
void ARM9i_InitBufferPointers(void);
void ARM9i_Forward0200e608(void);
void ARM9i_Forward0200e644(void);
void func_0201d6b8(struct ARM9iChainNode *node, u32 priority);
void ARM9i_PostToChain021bfaf0(struct ARM9iChainNode *node, u32 priority);
const char *func_0200e5f8(void);
u32 func_0201d96c(const char *text);
u32 ARM9i_OpenFileWithMode(struct ARM9iFile *file, const char *path, u8 *buffer);
void ARM9i_MountArchives(void) {
    int i;
    const char *name;
    func_0200e578();
    ARM9i_InitBufferPointers();
    data_021b2c08.callback = ARM9i_Forward0200e608;
    data_021b2c18.callback = ARM9i_Forward0200e644;
    func_0201d6b8(&data_021b2c08, 0xfffe);
    ARM9i_PostToChain021bfaf0(&data_021b2c18, 0xfffe);
    if (data_021b2bd8 == 0 || data_021b2bdc == 0) return;
    i = 0;
    name = func_0200e5f8();
    for (; i < 11 && *name != 0; i++) {
        ARM9i_OpenFileWithMode(&data_021b2bd8[i], name, data_021b2bdc + i * 2048);
        name += func_0201d96c(name) + 1;
    }
}
#endif

#if FUNCTION == 379
/* rom: 0x02187d80 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
struct ARM9iSixFields { u32 a, b, c, d, e, f; };
struct ARM9iPathInfo { u32 attributes; struct ARM9iSixFields written; struct ARM9iSixFields accessed; struct ARM9iSixFields created; u32 size; s32 cluster; };
struct ARM9iRawStat { u8 preserved[0x21c]; u32 size; u32 created; u32 accessed; u32 written; u32 attributes; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200ea3c(u32 path, struct ARM9iRawStat *stat);
void func_02010fdc(u32 path);
void ARM9i_UnpackSixFields(struct ARM9iSixFields *out, u32 packed);
u32 ARM9i_StatPath(struct ARM9iArchive *archive, u32 unused, const char *path, struct ARM9iPathInfo *info) {
    u32 result;
    struct ARM9iFileStatus status;
    struct ARM9iRawStat stat;
    u32 resolved = ARM9i_BuildArchivePath(archive->base, path);
    func_0200e42c(&status, 1);
    if (func_02187b78(resolved) != 0) {
        result = 6;
    } else if (func_0200ea3c(resolved, &stat) != 0) {
        info->attributes = stat.attributes;
        if (stat.attributes & 0x10) info->attributes |= 0x100;
        info->size = stat.size;
        ARM9i_UnpackSixFields(&info->created, stat.created);
        ARM9i_UnpackSixFields(&info->accessed, stat.accessed);
        ARM9i_UnpackSixFields(&info->written, stat.written);
        info->cluster = -1;
        result = 0;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 380
/* rom: 0x0218a25c */
extern u16 data_021bfab0[][8];
u32 ARM9i_GetAddress54Plus(u32 index);
u32 ARM9i_GetAddress58Plus(u32 index);
u32 ARM9i_GetAddress5cPlus(u32 index);
u32 ARM9i_AssignBankRange(int bank, int start, int count, int owner) {
    int end; int i; int j;
    if (bank == 0) count /= 2;
    end = start + count;
    for (i = start; i < end; i++) {
        u16 entry = data_021bfab0[bank][start];
        int own = entry & 0x300;
        int state = entry & 3;
        if (state != 3 || own >> 8 != 3) return 0;
    }
    for (j = start; j < end; j++) {
        data_021bfab0[bank][j] = (data_021bfab0[bank][j] & ~0x300) | (owner << 8);
    }
    if (bank == 0) return ARM9i_GetAddress54Plus(start);
    if (bank == 1) return ARM9i_GetAddress58Plus(start);
    if (bank == 2) return ARM9i_GetAddress5cPlus(start);
    return 0;
}
#endif

#if FUNCTION == 381
/* rom: 0x021878f8 */
u16 *func_02010ef8(u32 slot);
const char *func_0200feb4(void *archive);
void func_02010ffc(u16 *dst, int *length, const char *src, u32 a, u32 b);
u16 *ARM9i_BuildArchivePath(void *archive, const char *path) {
    u16 *buffer = func_02010ef8(0);
    int length = 0x113;
    int position = 0;
    func_02010ffc(buffer, &length, func_0200feb4(archive), 0, 0);
    position += length;
    buffer[position++] = ':';
    buffer[position++] = '/';
    length = 0x115 - position;
    func_02010ffc(buffer + position, &length, path, 0, 0);
    position += length;
    if (position > 0 && (buffer[position - 1] == '\\' || buffer[position - 1] == '/')) position--;
    buffer[position] = 0;
    return buffer;
}
#endif

#if FUNCTION == 382
/* rom: 0x02187e50 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
struct ARM9iSixFields { u32 a, b, c, d, e, f; };
struct ARM9iPathInfo { u32 attributes; struct ARM9iSixFields written; struct ARM9iSixFields accessed; struct ARM9iSixFields created; u32 size; s32 cluster; };
struct ARM9iRawStat { u8 preserved[0x21c]; u32 size; u32 created; u32 accessed; u32 written; u32 attributes; };
u32 ARM9i_BuildArchivePath(u32 base, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200eab4(u32 path, struct ARM9iRawStat *stat);
void func_02010fdc(u32 path);
void ARM9i_PackSixFields(u32 *out, const struct ARM9iSixFields *fields);
int ARM9i_ValidateFourRanges(const struct ARM9iSixFields *fields);
u32 ARM9i_SetPathInfo(struct ARM9iArchive *archive, u32 unused, const char *path, struct ARM9iPathInfo *info) {
    u32 result;
    struct ARM9iFileStatus status;
    struct ARM9iRawStat stat;
    u32 resolved = ARM9i_BuildArchivePath(archive->base, path);
    func_0200e42c(&status, 1);
    ARM9i_PackSixFields(&stat.created, &info->created);
    ARM9i_PackSixFields(&stat.accessed, &info->accessed);
    ARM9i_PackSixFields(&stat.written, &info->written);
    stat.attributes = info->attributes & 0x010000ff;
    info->attributes &= ~0x01000000;
    if ((stat.attributes & 0x01000000) && ARM9i_ValidateFourRanges(&info->accessed) == 0) result = 6;
    else if (func_02187b78(resolved) != 0) result = 6;
    else if (func_0200eab4(resolved, &stat) != 0) result = 0;
    else result = ARM9i_MapStatus(status.status);
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 383
/* rom: 0x021882bc */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iVolumeInfo { u64 total; u64 available; u32 a, b, c, d, e, f, g, h; };
struct ARM9iMount { u8 preserved[0x268]; struct ARM9iVolumeInfo info; };
struct ARM9iArchive { u8 preserved[0x20]; struct ARM9iMount *mount; };
extern const char data_020dfb68[];
u32 ARM9i_BuildArchivePath(struct ARM9iMount *mount, const char *path);
u32 func_02187b78(u32 path);
u32 func_0200e9c0(u32 path, struct ARM9iVolumeInfo *info);
void func_02010fdc(u32 path);
u32 ARM9i_GetVolumeInfo(struct ARM9iArchive *archive, struct ARM9iVolumeInfo *out) {
    u32 result;
    struct ARM9iFileStatus status;
    struct ARM9iMount *mount = archive->mount;
    u32 resolved = ARM9i_BuildArchivePath(mount, data_020dfb68);
    func_0200e42c(&status, 1);
    if (func_02187b78(resolved) != 0) {
        result = 6;
    } else if (func_0200e9c0(resolved, &mount->info) != 0) {
        out->total = mount->info.total;
        out->available = mount->info.available;
        out->a = mount->info.a;
        out->b = mount->info.b;
        out->c = mount->info.c;
        out->d = mount->info.d;
        out->e = mount->info.e;
        out->f = mount->info.f;
        out->g = mount->info.g;
        out->h = mount->info.h;
        result = 0;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 384
/* rom: 0x0218ad74 */
struct ARM9iNode { struct ARM9iNode *next; u32 preserved; u32 position; u8 *cursor; u8 *buffer; };
struct ARM9iQueueCtx {
    u8 preserved[0x20];
    u32 size;
    u32 count;
    u32 preserved2[2];
    void *device;
    u32 (*sync)(void *device, u8 *buffer, u32 position, u32 size);
    u32 (*async)(void *device, u8 *buffer, u32 position, u32 size);
    void *thread;
    struct ARM9iNode *current;
    struct ARM9iNode *pendingA;
    struct ARM9iNode *doneA;
    u32 preserved3;
    struct ARM9iNode *pendingB;
    struct ARM9iNode *doneB;
};
u32 func_02019704(void);
void func_02019718(u32 state);
void ARM9i_CompleteCurrent(struct ARM9iQueueCtx *ctx);
void ARM9i_StartNextIo(struct ARM9iQueueCtx *ctx) {
    u8 *buffer = 0;
    u32 position = 0;
    u32 size = 0;
    u32 state = func_02019704();
    if (ctx->current == 0) {
        struct ARM9iNode *node = ctx->pendingB;
        if (node != 0) {
            u32 start = node->position;
            u32 offset = start & 0x1ff;
            node->cursor = node->buffer + offset;
            ctx->current = node;
            position = start - offset;
            size = (ctx->count * 20 + offset + 0x1ff) & ~0x1ff;
            buffer = node->buffer;
        } else {
            node = ctx->pendingA;
            if (node != 0) {
                ctx->current = node;
                buffer = node->cursor;
                position = node->position;
                size = ctx->size;
            }
        }
    }
    func_02019718(state);
    if (buffer == 0) return;
    if (ctx->async(ctx->device, buffer, position, size) == 0) {
        ctx->sync(ctx->device, buffer, position, size);
        ARM9i_CompleteCurrent(ctx);
    }
}
#endif

#if FUNCTION == 385
/* rom: 0x02189da8 */
extern u16 data_021bfab0[][8];
void ARM9i_DispatchTable0218961c(u32 index, u32 a, u32 b);
void ARM9i_DispatchTable02189610(u32 index, u32 a, u32 b);
u32 ARM9i_GetAddress54Plus(u32 index);
u32 ARM9i_GetAddress58Plus(u32 index);
u32 ARM9i_GetAddress5cPlus(u32 index);
u32 ARM9i_AcquireBankRange(int bank, int start, int count, int owner) {
    int end; int i; int j;
    if (bank == 0) count /= 2;
    end = start + count;
    for (i = start; i < end; i++) {
        u16 entry = data_021bfab0[bank][i];
        int own = (int)(entry & 0x300) >> 8;
        if (!((entry & 3) == 3 && (own == owner || own == 3))) return 0;
    }
    for (j = start; j < end; j++) {
        data_021bfab0[bank][j] = owner | (data_021bfab0[bank][j] & ~3);
        ARM9i_DispatchTable0218961c(bank, j, owner);
        ARM9i_DispatchTable02189610(bank, j, 1);
    }
    if (bank == 0) return ARM9i_GetAddress54Plus(start);
    if (bank == 1) return ARM9i_GetAddress58Plus(start);
    if (bank == 2) return ARM9i_GetAddress5cPlus(start);
    return 0;
}
#endif

#if FUNCTION == 386
/* rom: 0x0218a154 */
extern u16 data_021bfab0[][8];
u32 ARM9i_GetAddress54Plus(u32 index);
u32 ARM9i_GetAddress58Plus(u32 index);
u32 ARM9i_GetAddress5cPlus(u32 index);
u32 ARM9i_AllocBankRun(int bank, int count, int owner) {
    int run = 0;
    int first;
    int i;
    int k;
    int slots = 4;
    if (bank == 0) count /= 2;
    if (bank != 0) slots = 8;
    for (i = 0; i < slots; i++) {
        u16 entry = data_021bfab0[bank][i];
        int own = (int)(entry & 0x300) >> 8;
        if ((entry & 3) == 3 && own == 3) {
            if (run == 0) first = i;
            run++;
            if (run >= count) break;
        } else {
            run = 0;
        }
    }
    if (run < count) return 0;
    for (k = 0; k < count; k++) {
        data_021bfab0[bank][first + k] = (data_021bfab0[bank][first + k] & ~0x300) | (owner << 8);
    }
    if (bank == 0) return ARM9i_GetAddress54Plus(first);
    if (bank == 1) return ARM9i_GetAddress58Plus(first);
    if (bank == 2) return ARM9i_GetAddress5cPlus(first);
    return 0;
}
#endif

#if FUNCTION == 387
/* rom: 0x02187338 */
#pragma thumb on
struct ARM9iQueueCtx {
    u8 preserved[0x34];
    u32 (*sync)(void *device, u32 buffer, u32 position, u32 size);
    u32 (*async)(void *device, u32 buffer, u32 position, u32 size);
};
struct ARM9iWriterHook { void *file; u32 (*sync)(void *device, u32 buffer, u32 position, u32 size); u32 pending; };
struct ARM9iSystemInfo { u8 preserved[0x80]; u32 offset; };
extern const char data_02ffdfc0[];
extern u8 data_0218b8f4[];
extern u8 data_0218db80[0x4000];
extern u8 data_0218b93c[];
extern u8 data_0218b858[];
extern u8 data_02191b80[];
extern struct ARM9iWriterHook data_0218b84c;
extern u32 data_0218b8d4[8];
extern u8 data_0218b894[];
extern u8 data_0218b874[];
extern u32 data_0218b8b4[8];
extern u8 data_0218b9ac[];
extern u8 data_0218ba6c[0x1000];
extern const char data_020df5bc[];
#define WRITER_CTX ((struct ARM9iQueueCtx *)data_0218b93c)
void func_020102d4(void *file);
void func_0201dc68(char *dst, const char *format, int length, const char *src);
void func_02012a90(void);
int func_02010b1c(void *file, const char *name, u32 mode);
void func_02010bb4(void *file, void *buffer, u32 size);
struct ARM9iSystemInfo *func_020a3944(void);
void func_02010c38(void *file, u32 position, u32 whence);
void func_02010c84(void *file, void *buffer, u32 size);
void func_020a46bc(void *info);
int func_02012264(u32 arg, void *file, struct ARM9iQueueCtx *ctx);
void func_02010ba0(void *file);
void func_020166e4(void *device, u32 size, void *buffer, u32 flags);
void func_02017fd4(void *queue, u32 *buffer, u32 count);
void func_02017860(void *thread, void (*entry)(void), void *arg, void *stack, u32 size, u32 priority);
void func_02017b14(void *thread);
u32 ARM9i_WritePagedBlocking(void *device, u32 buffer, u32 position, u32 length);
u32 ARM9i_WritePagedAsync(void *device, u32 buffer, u32 position, u32 length);
void ARM9i_WriterThread(void);
void ARM9i_StartWorker(u32 priority);
u32 ARM9i_InitWriter(u32 arg) {
    char name[32];
    u32 result = 0;
    const char *path = data_02ffdfc0;
    u8 info[0x88];
    int i;
    u32 (*sync)(void *device, u32 buffer, u32 position, u32 size);
    func_020102d4(data_0218b8f4);
    if (path[0] != 0) {
        for (i = 0; path[i] != 0 && path[i] != ':'; i++) {}
        func_0201dc68(name, data_020df5bc, i, path);
        func_02012a90();
        if (func_02010b1c(data_0218b8f4, name, 1)) {
            func_02010bb4(data_0218b8f4, data_0218db80, sizeof(data_0218db80));
            func_02010c38(data_0218b8f4, func_020a3944()->offset, 0);
            func_02010c84(data_0218b8f4, info, sizeof(info));
            func_02010c38(data_0218b8f4, 0, 0);
            func_020a46bc(info);
            if (func_02012264(arg, data_0218b8f4, WRITER_CTX) == 0) {
                func_02010ba0(data_0218b8f4);
            } else {
                func_020166e4(data_0218b858, 0x8000, data_02191b80, 0x20030);
                sync = WRITER_CTX->sync;
                data_0218b84c.file = data_0218b8f4;
                data_0218b84c.sync = sync;
                data_0218b84c.pending = 0;
                WRITER_CTX->sync = ARM9i_WritePagedBlocking;
                WRITER_CTX->async = ARM9i_WritePagedAsync;
                func_02017fd4(data_0218b894, data_0218b8d4, 8);
                func_02017fd4(data_0218b874, data_0218b8b4, 8);
                func_02017860(data_0218b9ac, ARM9i_WriterThread, 0, data_0218ba6c + sizeof(data_0218ba6c), sizeof(data_0218ba6c), 3);
                func_02017b14(data_0218b9ac);
                ARM9i_StartWorker(4);
                result = 1;
            }
        }
    }
    return result;
}
#pragma thumb off
#endif

#if FUNCTION == 388
/* rom: 0x021877c4 */
u32 func_02018c20(void);
u32 func_020154b0(void);
extern s32 data_021b2be0;
int ARM9i_DispatchTable02189604(int bank, int slot);
int ARM9i_RunProtected0218a0c0(int bank, int slot, int count, int state, int flags);
int ARM9i_IsRangeAccessible(u32 start, u32 size) {
    u32 end;
    u32 base = func_02018c20();
    end = start + size;
    if (end > base && start < base + 0x4000) return 0;
    if (start >= 0x02000000 && end <= 0x03000000) return 1;
    if (start >= 0x06000000 && end <= func_020154b0()) return 1;
    if (start >= 0x03000000 && start <= 0x04000000 && (start & ~0x7fff) + 0x8000 == ((end + 0x7fff) & ~0x7fff)) {
        u32 index = (start - 0x03700000) >> 15;
        int slot = -1;
        int bank;
        if (index < 8) { slot = index; bank = 2; }
        else if (index < 16) { slot = index - 8; bank = 1; }
        if (slot >= 0 && (data_021b2be0 >> (bank == 1 ? 0 : 8)) & (1 << slot)) {
            if (ARM9i_DispatchTable02189604(bank, slot) == 1 || ARM9i_RunProtected0218a0c0(bank, slot, 1, ARM9i_DispatchTable02189604(bank, slot), 1) >= 0) return 1;
        }
    }
    return 0;
}
#endif

#if FUNCTION == 389
/* rom: 0x02187b78 */
extern const u16 *data_0218777c;
extern u32 data_021b2c04;
u32 ARM9i_FindAnyCharacterIndex(const u16 *text, const u16 *set);
int func_02187b78(const u16 *path) {
    const u16 *chars = data_0218777c;
    int invalid = 0;
    int bracket;
    int i;
    if (chars != 0 && chars[0] != 0) {
        bracket = 0;
        i = 0;
        while (path[i] != 0 && path[i] != ':') i++;
        i += (path[i] == ':');
        i += (path[i] == '/');
        if (path[i] == '<') { i++; bracket = 1; }
        while (path[i] != 0) {
            i += ARM9i_FindAnyCharacterIndex(&path[i], chars);
            if (path[i] != 0) {
                if (bracket && path[i] == '>' && path[i + 1] == 0) { bracket = 0; i++; }
                else { invalid = 1; break; }
            }
        }
        invalid |= bracket;
        if (invalid && data_021b2c04 == 0) data_021b2c04 = 1;
    }
    return invalid;
}
#endif

#if FUNCTION == 390
/* rom: 0x021883a4 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
struct ARM9iOpenFile { u32 preserved; u32 handle; struct ARM9iArchive *archive; u32 flags; };
u32 ARM9i_BuildArchivePath(u32 base, u32 path);
int func_02187b78(u32 path);
u32 func_0200ed94(u32 path, const char *mode);
void func_02010fdc(u32 path);
u32 ARM9i_OpenFile(struct ARM9iArchive *archive, struct ARM9iOpenFile *file, u32 unused, u32 path, u32 flags) {
    u32 result;
    char mode[16];
    struct ARM9iFileStatus status;
    char *cursor = mode;
    u32 base = archive->base;
    u32 resolved;
    u32 handle;
    func_0200e42c(&status, 1);
    if (flags & 1) {
        *cursor++ = 'r';
        if (flags & 2) *cursor++ = '+';
    } else if (flags & 2) {
        *cursor++ = 'w';
    }
    if (flags & 4) *cursor++ = 'l';
    *cursor = 0;
    resolved = 0;
    if (!(file->flags & 0x80)) {
        resolved = ARM9i_BuildArchivePath(base, path);
        path = resolved;
    }
    if (func_02187b78(path) != 0) {
        result = 6;
    } else if ((handle = func_0200ed94(path, mode)) != 0) {
        file->flags = (file->flags | 0x10) & ~0x20;
        file->archive = archive;
        file->handle = handle;
        result = 0;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 391
/* rom: 0x02188b28 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iArchive { u8 preserved[0x20]; u32 base; };
struct ARM9iOpenFile { u32 preserved; u32 handle; struct ARM9iArchive *archive; u32 flags; };
u16 *ARM9i_BuildArchivePath(u32 base, u16 *path);
u32 func_0200edfc(u16 *path, const char *mode);
void func_02010fdc(u16 *path);
u32 ARM9i_OpenDirectory(struct ARM9iArchive *archive, struct ARM9iOpenFile *dir, u32 unused, u16 *path, u32 flags) {
    u32 result;
    char mode[16];
    struct ARM9iFileStatus status;
    char *cursor = mode;
    u32 base = archive->base;
    u16 *resolved;
    u32 handle;
    func_0200e42c(&status, 1);
    if (flags & 1) *cursor++ = 'r';
    if (flags & 2) *cursor++ = 'w';
    if (flags & 0x1000) *cursor++ = 's';
    *cursor = 0;
    resolved = 0;
    if (!(dir->flags & 0x80)) {
        resolved = ARM9i_BuildArchivePath(base, path);
        path = resolved;
    }
    if (path[0] != 0) {
        int i;
        for (i = 0; path[i] != 0; i++) {}
        for (i--; i > 0 && path[i] == '*'; i--) {}
        if (path[i] != '/') path[++i] = '/';
        path[i + 1] = '*';
        path[i + 2] = 0;
    }
    if ((handle = func_0200edfc(path, mode)) != 0) {
        dir->flags = (dir->flags | 0x20) & ~0x10;
        dir->archive = archive;
        dir->handle = handle;
        result = 0;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_02010fdc(resolved);
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 392
/* rom: 0x02188cf4 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iSixFields { u32 a, b, c, d, e, f; };
struct ARM9iOpenFile { u32 preserved; u32 handle; void *archive; u32 flags; };
struct ARM9iRawEntry { char shortName[16]; u16 longName[0x106]; u32 size; u32 times[3]; u32 attributes; };
struct ARM9iLongEntry {
    u32 attributes;
    struct ARM9iSixFields times[3];
    u32 size;
    u32 preserved;
    u32 shortNameLength;
    u32 longNameLength;
    char shortName[16];
    u16 longName[0x104];
};
struct ARM9iShortEntry {
    char shortName[16];
    u32 shortNameLength;
    char name[0x104];
    u32 nameLength;
    u32 attributes;
    struct ARM9iSixFields times[3];
    u32 size;
};
u32 func_0200ee64(u32 handle, struct ARM9iRawEntry *raw);
u32 func_0201d96c(const char *text);
void func_0201d804(char *dst, const char *src, u32 size);
void func_02011010(char *dst, int *length, const u16 *src, u32 a, u32 b);
void ARM9i_UnpackSixFields(struct ARM9iSixFields *out, u32 packed);
u32 ARM9i_ReadDirectory(void *archive, struct ARM9iOpenFile *dir, void *out) {
    u32 result;
    int length;
    struct ARM9iFileStatus status;
    struct ARM9iRawEntry raw;
    u32 handle = dir->handle;
    result = 0;
    func_0200e42c(&status, 1);
    if (func_0200ee64(handle, &raw) != 0) {
        if (dir->flags & 0x80) {
            struct ARM9iLongEntry *entry = out;
            int i;
            entry->shortNameLength = func_0201d96c(raw.shortName);
            func_0201d804(entry->shortName, raw.shortName, 16);
            for (i = 0; i < 0x103 && raw.longName[i] != 0; i++) entry->longName[i] = raw.longName[i];
            entry->longName[i] = 0;
            entry->longNameLength = i;
            entry->attributes = raw.attributes;
            if (raw.attributes & 0x10) entry->attributes |= 0x100;
            entry->size = raw.size;
            ARM9i_UnpackSixFields(&entry->times[0], raw.times[0]);
            ARM9i_UnpackSixFields(&entry->times[1], raw.times[1]);
            ARM9i_UnpackSixFields(&entry->times[2], raw.times[2]);
        } else {
            struct ARM9iShortEntry *entry = out;
            entry->shortNameLength = func_0201d96c(raw.shortName);
            func_0201d804(entry->shortName, raw.shortName, 16);
            length = 0x103;
            func_02011010(entry->name, &length, raw.longName, 0, 0);
            entry->name[length] = 0;
            entry->nameLength = length;
            entry->attributes = raw.attributes;
            if (raw.attributes & 0x10) entry->attributes |= 0x100;
            entry->size = raw.size;
            ARM9i_UnpackSixFields(&entry->times[0], raw.times[0]);
            ARM9i_UnpackSixFields(&entry->times[1], raw.times[1]);
            ARM9i_UnpackSixFields(&entry->times[2], raw.times[2]);
        }
        result = 0;
    } else {
        result = ARM9i_MapStatus(status.status);
    }
    func_0200e42c(&status, 0);
    return result;
}
#endif

#if FUNCTION == 393
/* rom: 0x021890d0 */
struct ARM9iChannel { u32 active, value, size; s32 handle; };
#define ARM9I_NDMA_REG(base, index) (*(volatile u32 *)((base) + (index) * 0x1c))
#define ARM9I_NDMA_SRC(index) ARM9I_NDMA_REG(0x04004104, index)
#define ARM9I_NDMA_DST(index) ARM9I_NDMA_REG(0x04004108, index)
#define ARM9I_NDMA_TCNT(index) ARM9I_NDMA_REG(0x0400410c, index)
#define ARM9I_NDMA_WCNT(index) ARM9I_NDMA_REG(0x04004110, index)
#define ARM9I_NDMA_BCNT(index) ARM9I_NDMA_REG(0x04004114, index)
#define ARM9I_NDMA_FILL(index) ARM9I_NDMA_REG(0x04004118, index)
#define ARM9I_NDMA_CNT(index) ARM9I_NDMA_REG(0x0400411c, index)
u32 func_02019704(void);
void func_02019718(u32 state);
void ARM9i_WaitRegisterInactive(u32 index);
u32 ARM9i_MapRequestCode(u32 code);
void func_021890d0(u32 mode, u32 index, u32 src, u32 dst, u32 fill, u32 size, struct ARM9iChannel *channel, s32 blockWords, u32 control) {
    u32 state;
    u32 bits;
    if (size == 0) return;
    state = func_02019704();
    ARM9i_WaitRegisterInactive(index);
    if (mode != 0) ARM9I_NDMA_SRC(index) = src;
    ARM9I_NDMA_DST(index) = dst;
    ARM9I_NDMA_BCNT(index) = channel->active | channel->value;
    if (mode == 0) ARM9I_NDMA_FILL(index) = fill;
    if (blockWords == -1) {
        ARM9I_NDMA_WCNT(index) = size >> 2;
    } else {
        u32 words = size >> 2;
        ARM9I_NDMA_TCNT(index) = words;
        if (channel->handle != -1) words = channel->handle;
        ARM9I_NDMA_WCNT(index) = words;
    }
    bits = channel->size | (control & 0x80000000);
    bits |= ARM9i_MapRequestCode(mode);
    ARM9I_NDMA_CNT(index) = bits | (blockWords == -1 ? 0x10000000 : blockWords);
    ARM9i_WaitRegisterInactive(index);
    func_02019718(state);
}
#endif

#if FUNCTION == 394
/* rom: 0x021891ec */
struct ARM9iChannel { u32 active, value, size; s32 handle; };
#define ARM9I_NDMA_REG(base, index) (*(volatile u32 *)((base) + (index) * 0x1c))
#define ARM9I_NDMA_SRC(index) ARM9I_NDMA_REG(0x04004104, index)
#define ARM9I_NDMA_DST(index) ARM9I_NDMA_REG(0x04004108, index)
#define ARM9I_NDMA_TCNT(index) ARM9I_NDMA_REG(0x0400410c, index)
#define ARM9I_NDMA_WCNT(index) ARM9I_NDMA_REG(0x04004110, index)
#define ARM9I_NDMA_BCNT(index) ARM9I_NDMA_REG(0x04004114, index)
#define ARM9I_NDMA_FILL(index) ARM9I_NDMA_REG(0x04004118, index)
#define ARM9I_NDMA_CNT(index) ARM9I_NDMA_REG(0x0400411c, index)
u32 func_02019704(void);
void func_02019718(u32 state);
void func_02016ecc(u32 index, void (*callback)(void *), void *arg);
void ARM9i_WaitRegisterInactive(u32 index);
u32 ARM9i_MapRequestCode(u32 code);
void func_021891ec(u32 mode, u32 index, u32 src, u32 dst, u32 fill, u32 size, void (*callback)(void *), void *arg, struct ARM9iChannel *channel, s32 blockWords, u32 control) {
    u32 state;
    u32 bits;
    if (size == 0) {
        if (callback != 0) callback(arg);
        return;
    }
    state = func_02019704();
    ARM9i_WaitRegisterInactive(index);
    if (callback != 0) func_02016ecc(index, callback, arg);
    if (mode != 0) ARM9I_NDMA_SRC(index) = src;
    ARM9I_NDMA_DST(index) = dst;
    ARM9I_NDMA_BCNT(index) = channel->active | channel->value;
    if (mode == 0) ARM9I_NDMA_FILL(index) = fill;
    if (blockWords == -1) {
        ARM9I_NDMA_WCNT(index) = size >> 2;
    } else {
        u32 words = size >> 2;
        ARM9I_NDMA_TCNT(index) = words;
        if (channel->handle != -1) words = channel->handle;
        ARM9I_NDMA_WCNT(index) = words;
    }
    bits = channel->size | (control & 0x80000000);
    bits |= ARM9i_MapRequestCode(mode);
    bits |= (blockWords == -1 ? 0x10000000 : blockWords);
    if (callback != 0) bits |= 0x40000000;
    ARM9I_NDMA_CNT(index) = bits;
    func_02019718(state);
}
#endif

#if FUNCTION == 395
/* rom: 0x02189868 */
extern u32 data_021bfaa0;
extern u16 data_021bfab0[][8];
u32 ARM9i_ReadRegister40Byte(u32 offset);
u32 ARM9i_ReadRegister44Byte(u32 offset);
u32 ARM9i_ReadRegister4cByte(u32 offset);
void func_0201a16c(u32 tag, void (*handler)(u32 tag, u32 data, u32 error));
void ARM9i_HandleBankMessage(u32 tag, u32 data, u32 error);
void ARM9i_InitBanks(void) {
    int i;
    if (data_021bfaa0 != 0) return;
    data_021bfaa0 = 1;
    for (i = 0; i < 4; i++) {
        switch (ARM9i_ReadRegister40Byte(i) & 1) {
        case 0:
            data_021bfab0[0][i] = data_021bfab0[0][i] & ~0x300;
            data_021bfab0[0][i] = data_021bfab0[0][i] & ~3;
            break;
        case 1:
            data_021bfab0[0][i] = (data_021bfab0[0][i] & ~0x300) | 0x100;
            data_021bfab0[0][i] = (data_021bfab0[0][i] & ~3) | 1;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        switch (ARM9i_ReadRegister44Byte(i) & 3) {
        case 0:
            data_021bfab0[1][i] = data_021bfab0[1][i] & ~0x300;
            data_021bfab0[1][i] = data_021bfab0[1][i] & ~3;
            break;
        case 1:
            data_021bfab0[1][i] = (data_021bfab0[1][i] & ~0x300) | 0x100;
            data_021bfab0[1][i] = (data_021bfab0[1][i] & ~3) | 1;
            break;
        default:
            data_021bfab0[1][i] = (data_021bfab0[1][i] & ~0x300) | 0x200;
            data_021bfab0[1][i] = (data_021bfab0[1][i] & ~3) | 2;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        switch (ARM9i_ReadRegister4cByte(i) & 3) {
        case 0:
            data_021bfab0[2][i] = data_021bfab0[2][i] & ~0x300;
            data_021bfab0[2][i] = data_021bfab0[2][i] & ~3;
            break;
        case 1:
            data_021bfab0[2][i] = (data_021bfab0[2][i] & ~0x300) | 0x100;
            data_021bfab0[2][i] = (data_021bfab0[2][i] & ~3) | 1;
            break;
        default:
            data_021bfab0[2][i] = (data_021bfab0[2][i] & ~0x300) | 0x200;
            data_021bfab0[2][i] = (data_021bfab0[2][i] & ~3) | 2;
            break;
        }
    }
    func_0201a16c(18, ARM9i_HandleBankMessage);
}
#endif

#if FUNCTION == 396
/* rom: 0x02189a3c */
extern u16 data_021bfab0[][8];
extern u32 *data_021bfaa8;
extern u32 *data_021bfaa4;
extern u32 data_021bfaac;
void ARM9i_UnpackFields(u32 value, u32 *a, u32 *b, u32 *c, u32 *d);
u32 func_02189c68(int bank, int count, int owner);
u32 ARM9i_AcquireBankRange(int bank, int start, int count, int owner);
int ARM9i_ClaimBankEntries(int bank, int value);
int ARM9i_ClaimBankRange(int bank, int start, int count, int value);
int ARM9i_SetBankEntriesState(int bank, int value, int state);
int ARM9i_SetBankRangeState(int bank, int start, int count, int value, int state);
u32 ARM9i_AllocBankRun(int bank, int count, int owner);
u32 ARM9i_AssignBankRange(int bank, int start, int count, int owner);
int ARM9i_MarkBankEntries(int bank, int value);
int ARM9i_MarkBankRange(int bank, int start, int count, int value);
u32 ARM9i_FindBankMatches(int bank, int value);
void ARM9i_WaitDisplayWrite(u32 mask, u32 value);
void ARM9i_HandleBankMessage(u32 tag, u32 data, u32 error) {
    u32 command;
    u32 param;
    u32 bank;
    u32 owner;
    u32 result;
    if (error == 0) {
        result = 0;
        ARM9i_UnpackFields(data, &command, &bank, &owner, &param);
        switch (command) {
        case 1:
            result = func_02189c68(bank, (param >> 8) & 0xff, owner);
            break;
        case 2:
            result = ARM9i_AcquireBankRange(bank, (param >> 8) & 0xff, param & 0xff, owner);
            break;
        case 3:
            result = ARM9i_ClaimBankEntries(bank, owner);
            break;
        case 4:
            result = ARM9i_ClaimBankRange(bank, (param >> 8) & 0xff, param & 0xff, owner);
            break;
        case 5:
            result = ARM9i_SetBankEntriesState(bank, owner, (param >> 12) & 3);
            break;
        case 6:
            result = ARM9i_SetBankRangeState(bank, (param >> 8) & 15, param & 0xff, owner, (param >> 12) & 3);
            break;
        case 7:
            result = ARM9i_AllocBankRun(bank, param & 0xff, owner);
            break;
        case 8:
            result = ARM9i_AssignBankRange(bank, (param >> 8) & 0xff, param & 0xff, owner);
            break;
        case 9:
            result = ARM9i_MarkBankEntries(bank, owner);
            break;
        case 10:
            result = ARM9i_MarkBankRange(bank, (param >> 8) & 0xff, param & 0xff, owner);
            break;
        case 11:
            result = (int)(data_021bfab0[bank][param] & 0x300) >> 8;
            break;
        case 14:
            result = (u8)ARM9i_FindBankMatches(bank, owner);
            break;
        }
        ARM9i_WaitDisplayWrite(1, result);
    } else {
        if (data_021bfaa8 != 0) *data_021bfaa8 = data;
        if (data_021bfaa4 != 0) *data_021bfaa4 = 1;
        data_021bfaac = 0;
    }
}
#endif

#if FUNCTION == 397
/* rom: 0x0218aa9c */
struct ARM9iWorkCounts;
struct ARM9iDeviceState { u8 preserved[0x508]; s32 handle; };
struct ARM9iHookSlot { u32 preserved; u32 (*hook)(u32 a, u32 b, u32 c, u32 d); };
extern struct ARM9iDeviceState data_0217dae0;
extern struct ARM9iHookSlot data_0217e004;
extern u32 data_021bfb04;
extern u32 data_021bfb08;
extern u8 data_021bfb28[];
u32 func_02018754(u32 arena);
u32 func_02018740(u32 arena);
void func_020188f4(u32 arena, u32 address);
struct ARM9iWorkCounts *func_020a3950(void);
u32 ARM9i_ComputeWorkSize(const struct ARM9iWorkCounts *counts);
void func_02019dd4(void);
int func_020197d8(void);
u32 func_020173dc(void);
void func_020a395c(u32 id);
void func_020a39cc(u32 id);
void func_02017434(u32 id);
u32 func_020a4144(void *device, u32 buffer, u32 position, u32 size);
u32 ARM9i_SubmitFlushedRequest(void *device, u32 buffer, u32 position, u32 size);
u32 ARM9i_Call0218b768Ctx(u32 a, u32 b, u32 c, u32 d);
void func_0218b0e4(void *ctx, struct ARM9iWorkCounts *counts, u32 buffer, u32 size, u32 (*sync)(void *, u32, u32, u32), u32 (*async)(void *, u32, u32, u32), void *device);
void ARM9i_InitStorageCache(void) {
    u32 lo;
    u32 hi;
    u32 size;
    u16 id;
    lo = (func_02018754(0) + 31) & ~31;
    hi = func_02018740(0);
    size = ARM9i_ComputeWorkSize(func_020a3950());
    if (lo + size > (hi & ~31)) {
        func_02019dd4();
        return;
    }
    func_020188f4(0, lo + size);
    data_021bfb04 = lo;
    data_021bfb08 = size;
    if (func_020197d8() != 1) return;
    if (!(*(volatile u8 *)0x02ffe01c & 1)) return;
    data_0217dae0.handle = -1;
    data_0217e004.hook = ARM9i_Call0218b768Ctx;
    id = func_020173dc();
    func_020a395c(id);
    func_0218b0e4(data_021bfb28, func_020a3950(), data_021bfb04, data_021bfb08, func_020a4144, ARM9i_SubmitFlushedRequest, data_021bfb28);
    data_021bfb04 = 0;
    data_021bfb08 = 0;
    func_020a39cc(id);
    func_02017434(id);
}
#endif

#if FUNCTION == 398
/* rom: 0x0218ac60 */
extern u8 data_021bfbfc[100];
extern u8 data_021bfb98[100];
void func_02015e3c(const void *src, void *dst, u32 size);
void func_0200de64(void *context, const void *data, u32 size);
void func_0200de84(void *context, u32 *digest);
int func_020197d8(void);
int func_020a4798(void);
void func_02015c28(void *dst, u32 value, u32 size);
void func_02019dd4(void);
void ARM9i_VerifyHmac(const u32 *expected, void *data, u32 size) {
    u8 digest[20];
    u8 context[100];
    u32 *hash = (u32 *)digest;
    u32 diff = 0;
    func_02015e3c(data_021bfbfc, context, sizeof(context));
    func_0200de64(context, data, size);
    func_0200de84(context, hash);
    func_02015e3c(data_021bfb98, context, sizeof(context));
    func_0200de64(context, hash, sizeof(digest));
    func_0200de84(context, hash);
    diff |= expected[0] ^ hash[0];
    diff |= expected[1] ^ hash[1];
    diff |= expected[2] ^ hash[2];
    diff |= expected[3] ^ hash[3];
    diff |= expected[4] ^ hash[4];
    if (diff == 0) return;
    if (func_020197d8() == 1 && func_020a4798() != 0) {
        func_02015c28(data, 0, size);
        return;
    }
    func_02019dd4();
}
#endif

#if FUNCTION == 399
/* rom: 0x0218aec0 */
struct ARM9iCacheNode { struct ARM9iCacheNode *next; u32 key; u32 position; u8 *cursor; u8 *buffer; };
struct ARM9iCache {
    u32 header[7];
    u32 a;
    u32 sizeA;
    u32 count;
    u32 numB;
    u32 numA;
    void *device;
    u32 (*sync)(void *device, u8 *buffer, u32 position, u32 size);
    u32 (*async)(void *device, u8 *buffer, u32 position, u32 size);
    void *thread;
    struct ARM9iCacheNode *current;
    struct ARM9iCacheNode *pendingA;
    struct ARM9iCacheNode *doneA;
    struct ARM9iCacheNode *freeA;
    struct ARM9iCacheNode *pendingB;
    struct ARM9iCacheNode *doneB;
    struct ARM9iCacheNode *freeB;
};

u32 func_0200db54(u32 a, u32 b);
u32 func_02019704(void);
void func_02019718(u32 state);
void ARM9i_StartNextIo(struct ARM9iCache *cache);
struct ARM9iCacheNode *ARM9i_FindBlockNode(struct ARM9iCache *cache, u32 position) {
    u32 key = func_0200db54(position, cache->count);
    struct ARM9iCacheNode *result;
    struct ARM9iCacheNode *node;
    struct ARM9iCacheNode **link = &cache->freeB;
    for (;;) {
        node = *link;
        result = node;
        if (node->key == key) {
            *link = node->next;
            node->next = cache->freeB;
            cache->freeB = node;
            break;
        }
        if (node->next == 0) {
            u32 state = func_02019704();
            struct ARM9iCacheNode *p;
            for (p = cache->doneB; p != 0; p = p->next) {
                if (p->key == key) { result = p; node = 0; break; }
            }
            if (node != 0) {
                struct ARM9iCacheNode **tail = &cache->pendingB;
                for (p = cache->pendingB; p != 0; p = p->next) {
                    if (p->key == key) { result = p; node = 0; break; }
                    tail = &p->next;
                }
                if (node != 0) {
                    *link = 0;
                    *tail = node;
                    node->key = key;
                    node->position = key * (cache->count * 20) + cache->header[4];
                }
            }
            func_02019718(state);
            if (node != 0) ARM9i_StartNextIo(cache);
            break;
        }
        link = &node->next;
    }
    return result;
}
#endif

#if FUNCTION == 400
/* rom: 0x0218afd8 */
struct ARM9iCacheNode { struct ARM9iCacheNode *next; u32 key; u32 position; u8 *data; u8 *buffer; };
struct ARM9iCache {
    u32 header[7];
    u32 a;
    u32 sizeA;
    u32 count;
    u32 numB;
    u32 numA;
    void *device;
    u32 (*sync)(void *device, u8 *buffer, u32 position, u32 size);
    u32 (*async)(void *device, u8 *buffer, u32 position, u32 size);
    void *thread;
    struct ARM9iCacheNode *current;
    struct ARM9iCacheNode *pendingA;
    struct ARM9iCacheNode *doneA;
    struct ARM9iCacheNode *freeA;
    struct ARM9iCacheNode *pendingB;
    struct ARM9iCacheNode *doneB;
    struct ARM9iCacheNode *freeB;
};

u32 func_0200db54(u32 a, u32 b);
u32 func_02019704(void);
void func_02019718(u32 state);
void func_02019dd4(void);
void ARM9i_StartNextIo(struct ARM9iCache *cache);
struct ARM9iCacheNode *ARM9i_FindBlockNode(struct ARM9iCache *cache, u32 position);
u8 *ARM9i_FindSectorData(struct ARM9iCache *cache, u32 position) {
    u8 *result = 0;
    u32 offset = position;
    u32 key;
    struct ARM9iCacheNode **link;
    struct ARM9iCacheNode *node;
    offset -= cache->header[0];
    if (offset >= cache->header[1]) {
        offset += cache->header[0] - cache->header[2];
        if (offset < cache->header[3]) offset += cache->header[1];
        else func_02019dd4();
    }
    key = func_0200db54(offset, cache->sizeA);
    link = &cache->freeA;
    for (;;) {
        node = *link;
        if (node->key == key) {
            *link = node->next;
            node->next = cache->freeA;
            cache->freeA = node;
            result = node->data;
            break;
        }
        if (node->next == 0) {
            u32 state = func_02019704();
            struct ARM9iCacheNode *victim = *link;
            struct ARM9iCacheNode **tail;
            struct ARM9iCacheNode *p;
            *link = 0;
            tail = &cache->pendingA;
            for (p = cache->pendingA; p != 0; p = p->next) tail = &p->next;
            *tail = victim;
            victim->key = key;
            victim->position = position & ~(cache->sizeA - 1);
            func_02019718(state);
            ARM9i_FindBlockNode(cache, key);
            ARM9i_StartNextIo(cache);
            break;
        }
        link = &node->next;
    }
    return result;
}
#endif
#if FUNCTION == 401
/* rom: 0x0218b598 */
struct ARM9iCacheNode {
    struct ARM9iCacheNode *next;
    u32 key;
    u32 position;
    u8 *data;
    u8 *buffer;
};
struct ARM9iCache {
    u32 header[7];
    u32 a;
    u32 sizeA;
    u32 count;
    u32 numB;
    u32 numA;
    void *device;
    u32 (*sync)(void *device, u8 *buffer, u32 position, u32 size);
    u32 (*async)(void *device, u8 *buffer, u32 position, u32 size);
    void *thread;
    struct ARM9iCacheNode *current;
    struct ARM9iCacheNode *pendingA;
    struct ARM9iCacheNode *doneA;
    struct ARM9iCacheNode *freeA;
    struct ARM9iCacheNode *pendingB;
    struct ARM9iCacheNode *doneB;
    struct ARM9iCacheNode *freeB;
    const u8 *hashes;
};
u8 *ARM9i_FindSectorData(struct ARM9iCache *ctx, u32 position);
struct ARM9iCacheNode *ARM9i_FindBlockNode(struct ARM9iCache *ctx, u32 position);
void ARM9i_VerifyHmac(const u32 *expected, void *data, u32 size);
void func_02015e3c(const void *src, void *dst, u32 size);
u32 func_02019704(void);
void func_02019718(u32 state);
void func_02017a5c(u32 wait);
void func_0218b598(struct ARM9iCache *ctx, u32 dst, u32 src, u32 length) {
    u32 size = length;
    u32 sector;
    u32 end;
    u32 offset;
    u32 amount;
    u32 state;
    u8 *data;
    struct ARM9iCacheNode *nodeB;
    struct ARM9iCacheNode *nodeA;
    struct ARM9iCacheNode *block;

    if (size == 0) return;
    for (;;) {
        data = ARM9i_FindSectorData(ctx, src);
        if (data != 0) {
            sector = src & ~(ctx->sizeA - 1);
            offset = src - sector;
            amount = ctx->sizeA - offset;
            if (size <= amount) amount = size;
            func_02015e3c(data + offset, (void *)dst, amount);
            size -= amount;
            dst += amount;
            src += amount;
        } else {
            end = src + size;
            sector = src & ~(ctx->sizeA - 1);
            while (ctx->freeA != 0 && ctx->freeB != 0) {
                sector += ctx->sizeA;
                if (sector >= end) break;
                ARM9i_FindSectorData(ctx, sector);
            }
            for (;;) {
                state = func_02019704();
                nodeA = 0;
                while ((ctx->pendingA != 0 && ctx->doneA == 0) ||
                       (ctx->pendingB != 0 && ctx->doneB == 0)) {
                    func_02017a5c(0);
                }
                nodeB = ctx->doneB;
                if (nodeB != 0) {
                    ctx->doneB = nodeB->next;
                } else {
                    nodeA = ctx->doneA;
                    if (nodeA != 0) ctx->doneA = nodeA->next;
                }
                func_02019718(state);
                if (nodeB != 0) {
                    ARM9i_VerifyHmac((const u32 *)(ctx->hashes + nodeB->key * 20),
                                     nodeB->data, ctx->count * 20);
                    nodeB->next = ctx->freeB;
                    ctx->freeB = nodeB;
                } else if (nodeA != 0) {
                    block = ARM9i_FindBlockNode(ctx, nodeA->key);
                    ARM9i_VerifyHmac((const u32 *)(block->data +
                                      (nodeA->key - block->key * ctx->count) * 20),
                                     nodeA->data, ctx->sizeA);
                    nodeA->next = ctx->freeA;
                    ctx->freeA = nodeA;
                } else {
                    break;
                }
            }
        }
        if (size == 0) break;
    }
}
#endif
#if FUNCTION == 402
/* rom: 0x02189c68 */
extern u16 data_021bfab0[][8];
void ARM9i_DispatchTable0218961c(u32 index, u32 a, u32 b);
void ARM9i_DispatchTable02189610(u32 index, u32 a, u32 b);
u32 ARM9i_GetAddress54Plus(u32 index);
u32 ARM9i_GetAddress58Plus(u32 index);
u32 ARM9i_GetAddress5cPlus(u32 index);
u32 func_02189c68(int bank, int count, int owner) {
    int run;
    int first;
    int i;
    int k;
    int slots = 4;
    if (bank == 0) count /= 2;
    run = 0;
    if (bank != 0) slots = 8;
    for (i = 0; i < slots; i++) {
        u16 entry = data_021bfab0[bank][i];
        int own = (int)(entry & 0x300) >> 8;
        if ((entry & 3) == 3 && (own == owner || own == 3)) {
            if (run == 0) first = i;
            run++;
            if (run >= count) break;
        } else {
            run = 0;
        }
    }
    if (run < count) return 0;
    for (k = 0; k < count; k++) {
        data_021bfab0[bank][first + k] =
            owner | (data_021bfab0[bank][first + k] & ~3);
        ARM9i_DispatchTable0218961c(bank, first + k, owner);
        ARM9i_DispatchTable02189610(bank, first + k, 1);
    }
    if (bank == 0) return ARM9i_GetAddress54Plus(first);
    if (bank == 1) return ARM9i_GetAddress58Plus(first);
    if (bank == 2) return ARM9i_GetAddress5cPlus(first);
    return 0;
}
#endif
#if FUNCTION == 403
/* rom: 0x0218b390 */
struct ARM9iCacheNode { struct ARM9iCacheNode *next; u32 key; u32 position; u8 *data; u8 *buffer; };
struct ARM9iCache {
    u32 header[7];
    u32 a;
    u32 sizeA;
    u32 count;
    u32 numB;
    u32 numA;
    void *device;
    u32 (*sync)(void *device, u8 *buffer, u32 position, u32 size);
    u32 (*async)(void *device, u8 *buffer, u32 position, u32 size);
    void *thread;
    struct ARM9iCacheNode *current;
    struct ARM9iCacheNode *pendingA;
    struct ARM9iCacheNode *doneA;
    struct ARM9iCacheNode *freeA;
    struct ARM9iCacheNode *pendingB;
    struct ARM9iCacheNode *doneB;
    struct ARM9iCacheNode *freeB;
    const u8 *hashes;
};
u32 func_0200db54(u32 a, u32 b);
u32 func_02019704(void);
void func_02019718(u32 state);
void func_02019dd4(void);
void func_02017a5c(u32 wait);
struct ARM9iCacheNode *ARM9i_FindBlockNode(struct ARM9iCache *cache, u32 position);
void ARM9i_VerifyHmac(const u32 *expected, void *data, u32 size);
void func_0218b390(struct ARM9iCache *cache, u8 *dst, u32 position, u32 size) {
    u32 offset = position;
    u32 sizeA = cache->sizeA;
    u32 count = cache->count;
    u32 end = size + position;
    u32 state;
    u32 hashBytes;
    u32 key;
    u32 n;
    struct ARM9iCacheNode *node;
    u32 j;
    offset -= cache->header[0];
    if (offset >= cache->header[1]) {
        offset += cache->header[0] - cache->header[2];
        if (offset < cache->header[3]) offset += cache->header[1];
        else func_02019dd4();
    }
    key = func_0200db54(offset, cache->sizeA);
    if (position >= end) return;
    hashBytes = count * 20;
    do {
        n = cache->sync(cache->device, dst, position, end - position);
        ARM9i_FindBlockNode(cache, key);
        if (cache->async != 0 && position + n < end)
            cache->async(cache->device, 0, position + n, end - (position + n));
        while (n >= sizeA) {
            node = ARM9i_FindBlockNode(cache, key);
            for (j = key - node->key * count; j < count && n >= sizeA; j++, key++) {
                if (node != cache->freeB) {
                    state = func_02019704();
                    while (cache->pendingB != 0) func_02017a5c(0);
                    if (node == cache->doneB) cache->doneB = node->next;
                    func_02019718(state);
                    ARM9i_VerifyHmac((const u32 *)(cache->hashes + node->key * 20), node->data, hashBytes);
                    node->next = cache->freeB;
                    cache->freeB = node;
                }
                ARM9i_VerifyHmac((const u32 *)(node->data + j * 20), dst, sizeA);
                position += sizeA;
                n -= sizeA;
                dst += sizeA;
            }
        }
    } while (position < end);
}
#endif
#if FUNCTION == 404
/* rom: 0x0218a880 */
struct ARM9iChain { void *head; };
extern struct ARM9iChain data_021bfaf0;
struct ARM9iPair { u32 first, second; };
extern struct ARM9iPair data_020dfbe4;
void func_0201d650(void *head);
void func_02012e68(void);
void func_02019780(u32 cycles);
int func_0201cc94(u32 command, u32 arg, u16 *status);
void func_0201c7c4(void);
u32 func_02019704(void);
void func_02015918(void);
void ARM9i_StopAllChannels(void);
void ARM9i_SignalSharedFlag(void);
void func_02019e54(void);
void func_0218a880(int mode) {
    int i;
    int resume;
    u32 command;
    u16 status;
    func_0201d650(data_021bfaf0.head);
    func_02012e68();
    *(volatile u32 *)0x04001000 &= ~0x10000;
    *(volatile u16 *)0x04000204 |= 0x8000;
    for (i = 0; i < 3; i++) {
        u32 frame = *(volatile u32 *)0x02fffc3c;
        while (frame == *(volatile u32 *)0x02fffc3c) func_02019780(50);
    }
    resume = (mode != 0);
    for (;;) {
        command = resume ? 20 : 19;
        if (*(volatile u32 *)0x02fff684 == 1) {
            command = 20;
            *(volatile u32 *)0x02000300 = 0;
        }
        data_020dfbe4.first = 14;
        while (func_0201cc94(command, 0, &status) != 0) {
            func_02019780(0x51d23);
            func_0201c7c4();
        }
        if (status == 0) break;
        func_02019780(0x51d23);
    }
    func_02019704();
    func_02015918();
    ARM9i_StopAllChannels();
    ARM9i_SignalSharedFlag();
    func_02019e54();
}
#endif
#if FUNCTION == 405
/* rom: 0x02188518 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iMount { u8 preserved[0x264]; u8 *bounce; u8 preserved2[0x34]; };
struct ARM9iMountJob { u8 preserved[0x820]; };
struct ARM9iArchive { u8 preserved[0x20]; struct ARM9iMount *mount; };
struct ARM9iOpenFile { u32 preserved; u32 handle; struct ARM9iArchive *archive; u32 flags; };
extern struct ARM9iMount *data_021b2bd8;
extern struct ARM9iMountJob *data_021b2c00;
int ARM9i_IsRangeAccessible(u32 start, u32 size);
void func_020184b8(void *start, u32 size);
void func_0200e080(struct ARM9iMountJob *job, void (*callback)(void *), struct ARM9iMount *mount);
s32 func_0200e6c4(u32 handle, u8 *buffer, u32 size);
void func_02018480(void *start, u32 size);
void func_02015d0c(const void *src, void *dst, u32 size);
void ARM9i_ReportMappedStatus(void *source);
u32 ARM9i_ReadFile(struct ARM9iArchive *archive, struct ARM9iOpenFile *file, u8 *buffer, u32 *length) {
    int async;
    u32 handle;
    struct ARM9iMount *mount;
    u32 remaining;
    u8 *target;
    s32 done;
    u32 chunk;
    u32 result;
    struct ARM9iFileStatus status;
    handle = file->handle;
    mount = archive->mount;
    remaining = *length;
    result = 0;
    async = (file->flags & 4) ? 0 : 1;
    func_0200e42c(&status, 1);
    while (remaining != 0) {
        target = buffer;
        chunk = remaining;
        if (ARM9i_IsRangeAccessible((u32)buffer, remaining) == 0) {
            target = mount->bounce;
            chunk = remaining > 0x800 ? 0x800 : remaining;
        } else if ((((u32)buffer | remaining) & 31) != 0) {
            if (remaining <= 0x800) {
                target = mount->bounce;
                if (remaining > 0x800) chunk = 0x800;
            } else if ((u32)buffer & 31) {
                chunk = (((u32)buffer + 31) & ~31) - (u32)buffer;
                target = mount->bounce;
            } else {
                chunk = remaining & ~31;
            }
        }
        if (target == buffer && (u32)target >= 0x02000000 && (u32)target + chunk <= 0x03000000)
            func_020184b8(target, chunk);
        async &= (target == buffer && chunk == remaining);
        if (async) func_0200e080(&data_021b2c00[mount - data_021b2bd8], ARM9i_ReportMappedStatus, mount);
        done = func_0200e6c4(handle, target, chunk);
        if (async) {
            remaining -= chunk;
            result = 0x100;
            break;
        }
        if (target != buffer && done > 0) {
            func_02018480(target, done);
            func_02015d0c(target, buffer, done);
        }
        buffer += done;
        remaining -= done;
        if (done != chunk) {
            result = ARM9i_MapStatus(status.status);
            break;
        }
    }
    *length -= remaining;
    func_0200e42c(&status, 0);
    return result;
}
#endif
#if FUNCTION == 406
/* rom: 0x021886ec */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iMount { u8 preserved[0x264]; u8 *bounce; u8 preserved2[0x34]; };
struct ARM9iMountJob { u8 preserved[0x820]; };
struct ARM9iArchive { u8 preserved[0x20]; struct ARM9iMount *mount; };
struct ARM9iOpenFile { u32 preserved; u32 handle; struct ARM9iArchive *archive; u32 flags; };
extern struct ARM9iMount *data_021b2bd8;
extern struct ARM9iMountJob *data_021b2c00;
int ARM9i_IsRangeAccessible(u32 start, u32 size);
void func_0201849c(const void *start, u32 size);
void func_0200e080(struct ARM9iMountJob *job, void (*callback)(void *), struct ARM9iMount *mount);
s32 func_0200e718(u32 handle, const u8 *buffer, u32 size);
void func_02015d0c(const void *src, void *dst, u32 size);
void ARM9i_ReportMappedStatus(void *source);
u32 ARM9i_WriteFile(struct ARM9iArchive *archive, struct ARM9iOpenFile *file, const u8 *buffer, u32 *length) {
    int async;
    struct ARM9iMount *mount;
    u32 handle;
    u32 remaining;
    const u8 *target;
    s32 done;
    u32 chunk;
    u32 result;
    struct ARM9iFileStatus status;
    handle = file->handle;
    mount = archive->mount;
    remaining = *length;
    result = 0;
    async = (file->flags & 4) ? 0 : 1;
    func_0200e42c(&status, 1);
    while (remaining != 0) {
        target = buffer;
        chunk = remaining;
        /* The second test repeats the first one's misalignment check, so
         * its body is unreachable; the original keeps it. */
        if (ARM9i_IsRangeAccessible((u32)buffer, remaining) == 0 || (((u32)buffer | remaining) & 31) != 0) {
            target = mount->bounce;
            chunk = remaining <= 0x800 ? remaining : 0x800;
        } else if ((((u32)buffer | remaining) & 31) != 0) {
            if (remaining <= 0x800) {
                target = mount->bounce;
                if (remaining > 0x800) chunk = 0x800;
            } else if ((u32)buffer & 31) {
                chunk = (((u32)buffer + 31) & ~31) - (u32)buffer;
                target = mount->bounce;
            } else {
                chunk = remaining & ~31;
            }
        }
        if (target != buffer) func_02015d0c(buffer, mount->bounce, chunk);
        if ((u32)target >= 0x02000000 && (u32)target + chunk <= 0x03000000) func_0201849c(target, chunk);
        async &= (target == buffer && chunk == remaining);
        if (async) func_0200e080(&data_021b2c00[mount - data_021b2bd8], ARM9i_ReportMappedStatus, mount);
        done = func_0200e718(handle, target, chunk);
        if (async) {
            remaining -= chunk;
            result = 0x100;
            break;
        }
        buffer += done;
        remaining -= done;
        if (done != chunk) {
            result = ARM9i_MapStatus(status.status);
            break;
        }
    }
    *length -= remaining;
    func_0200e42c(&status, 0);
    return result;
}
#endif
#if FUNCTION == 407
/* rom: 0x021888b0 */
struct ARM9iFileStatus { u32 preserved[3]; u32 status; u32 preserved2[4]; };
void func_0200e42c(struct ARM9iFileStatus *status, u32 begin);
u32 ARM9i_MapStatus(u32 value);
struct ARM9iOpenFile { u32 preserved; u32 handle; void *archive; u32 flags; };
void func_020184b8(void *start, u32 size);
u32 func_0200e76c(u32 handle, u8 *buffer, u32 size);
u32 ARM9i_RunAligned0200e76c(void *archive, struct ARM9iOpenFile *file, u8 *buffer, u32 size) {
    u32 handle = file->handle;
    u32 result;
    u32 misalign;
    struct ARM9iFileStatus status;
    func_0200e42c(&status, 1);
    if (buffer != 0 && ((u32)buffer < 0x02000000 || (u32)buffer + size > 0x03000000)) {
        result = 6;
    } else if (buffer != 0 && size < 32) {
        result = 1;
    } else if ((misalign = (u32)buffer & 31) != 0 && size - (32 - misalign) < 32) {
        result = 1;
    } else {
        if (buffer != 0) func_020184b8(buffer, size);
        if (misalign != 0) {
            /* Signed recompute: the original re-derives the head bytes. */
            u32 skip = 32 - ((s32)buffer & 31);
            buffer += skip;
            size -= skip;
        }
        if (func_0200e76c(handle, buffer, size & ~31) != 0) result = 0;
        else result = ARM9i_MapStatus(status.status);
    }
    func_0200e42c(&status, 0);
    return result;
}
#endif
#if FUNCTION == 408
/* rom: 0x02187720; built with mwcc 2.0/sp2 (registry compiler column):
 * only that series rematerialises the work-buffer address per call. */
void func_02015b10(u32 value, void *dst, u32 size);
s32 func_021876f8(const void *src, void *work, u32 a, u32 b);
void func_02015d0c(const void *src, void *dst, u32 size);
s32 ARM9i_Svc22Copy20(const void *src, void *out, u32 a, u32 b) {
    u8 work[128];
    s32 result;
    func_02015b10(0, work, sizeof(work));
    result = func_021876f8(src, work, a, b);
    func_02015d0c(work, out, 20);
    return result;
}
#endif
