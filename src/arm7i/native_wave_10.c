/* ARM7i functions 0x02fc8394..0x03043d74 (partition 10), written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef unsigned long long u64;

#define REG32(a) (*(volatile u32*)(a))
#define REG16(a) (*(volatile u16*)(a))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))

#if ARM7I_FUNCTION == 0x02fcc7ac
void ARM7i_Write4_02FCC7AC(const u32* src)
{
    volatile u32* dst = (volatile u32*)0x04004460;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
#endif

#if ARM7I_FUNCTION == 0x02fccc1c
struct AesBlock { u32 w[4]; };
struct AesRequest { u8 iv[16]; u8* src; u32 alen; u32 len; u32 mac; u8* dst; };
extern u8 data_02fe7db0, data_02fe7db4;
extern u32 data_02fcc954, data_02fcc958;
extern u32 data_02fe7dc0, data_02fe7dc4, data_02fe7dc8;
extern u32 data_02fe7dcc[4];
extern struct AesBlock data_02fe7ddc;
extern u8 data_02fe7dec[16];
extern u16 data_02fe7dbc;
extern u8 data_02fe7dfc[], data_02fe7e14[];
extern int func_037c55cc(void* q, u32* msg, int flags);
extern void func_02fcd634(void* q, void* dst, u32 n);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_02fcc90c(void);
extern void func_02fcc7f4(void);
extern void func_02fcc784(const void* p);
extern void func_02fcc7ac(const void* p);
extern void func_02fcc708(const void* p);
extern void func_02fcc6e4(const void* p);
extern void func_02fcc7d4(u32 mode);
extern void func_02fcd740(u32 a, u32 b);
extern int func_02fccbe4(const void* a, u32 n);
extern void func_02fcd568(void* x);
extern void func_02fcc95c(const void* a, u32 n);
extern void func_02fcc730(u32 mode, const void* key);
extern void func_02fcca20(const void* a, u32 b, u32 c, void* d, u32 e, u32 f);
extern void func_02fccb04(void* key, const void* src, u32 len, void* dst);
extern void func_02fcd4f4(void* a, u32* out);
extern void func_02fcc998(u32* v);
extern void func_02fcc9dc(u32* dst, const void* src);
extern int func_02fcc888(void);
extern void func_02fcc868(u32 v);
extern u32 func_02fcc878(void);
extern int func_02fcc938(void);
extern void func_02fcd760(void* p, u32 v);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_037ddc7c(u16 ch);

#pragma opt_rotateloops off
void ARM7i_AesThread_02FCCC1C(void* arg)
{
    u8 key0[16];
    u8 key1[16];
    u8 recv1[20];
    struct AesRequest req3;
    struct AesRequest req4;
    u8 mac5[16];
    struct AesRequest req5;
    struct AesRequest req9;
    struct AesBlock key13;
    u32 buf12[4];
    u32 tag14[4];
    u8 blk5[16];
    u8 pad9[16];
    for (;;) {
        u32 msg;
        u16 cmd, param;
        func_037c55cc(data_02fe7e14, &msg, 1);
        cmd = msg;
        param = msg >> 16;
        switch (cmd) {
        case 0:
            func_02fcd634(data_02fe7e14, key0, 16);
            func_037c5794(data_02fe7dfc);
            func_02fcc90c();
            func_02fcc7f4();
            func_02fcc784(key0);
            func_037c57e8(data_02fe7dfc);
            func_02fcd740(7, 1);
            break;
        case 1:
            func_02fcd634(data_02fe7e14, recv1, 20);
            func_037c7668(recv1, key1, 16);
            func_037c7668(recv1 + 16, (u32*)(data_02fe7dec + 16) - 1, 4);
            func_037c5794(data_02fe7dfc);
            func_02fcc90c();
            func_02fcc7f4();
            func_02fcc7ac(key1);
            func_037c57e8(data_02fe7dfc);
            func_02fcd740(7, 1);
            break;
        case 2: {
            u8* addr;
            u32 status = 3;
            func_02fcd634(data_02fe7e14, &addr, 4);
            if (func_02fccbe4(addr, 16)) {
                func_02fcd568(addr);
                status = 1;
            }
            func_02fcd740(7, status);
            break;
        }
        case 3:
            func_02fcd634(data_02fe7e14, &req3, 36);
            if (func_02fccbe4(req3.src, req3.len) && func_02fccbe4(req3.dst, req3.len)) {
                data_02fe7db4 = req3.len & 15;
                if (data_02fe7db4 != 0)
                    func_02fcc95c(req3.src + req3.len - data_02fe7db4, data_02fe7db4);
                func_037c5794(data_02fe7dfc);
                func_02fcc90c();
                func_02fcc7f4();
                func_02fcc7d4(2);
                func_02fcc708(&req3);
                func_02fccb04(&req3, req3.src, req3.len, req3.dst);
            } else {
                func_02fcd740(6, 3);
            }
            break;
        case 4:
            func_02fcd634(data_02fe7e14, &req4, 36);
            if (func_02fccbe4(req4.src, req4.alen + req4.len) && func_02fccbe4(req4.dst, req4.len)) {
                data_02fe7db4 = req4.len & 15;
                if (data_02fe7db4 != 0)
                    func_02fcc95c(req4.src + req4.alen + req4.len - data_02fe7db4, data_02fe7db4);
                data_02fe7db0 = req4.mac * 2 + 2;
                func_037c5794(data_02fe7dfc);
                func_02fcc90c();
                func_02fcc7f4();
                func_02fcc7d4(2);
                func_02fcc6e4(&req4);
                func_02fcc730(req4.mac, 0);
                func_02fcca20(req4.src, req4.alen, req4.len, req4.dst, 1, 14);
            } else {
                func_02fcd740(6, 3);
            }
            break;
        case 5:
            func_02fcd634(data_02fe7e14, &req5, 36);
            if (func_02fccbe4(req5.src, req5.alen + req5.len) && func_02fccbe4(req5.dst, req5.len)) {
                u8* data;
                u32 len;
                u32 maclen;
                u32 pad;
                maclen = req5.mac * 2 + 2;
                len = req5.len;
                data_02fe7db4 = len & 15;
                pad = 16 - maclen;
                data = req5.src + req5.alen;
                func_037c75d4(mac5, 0, 16 - maclen);
                func_037c7668(data + len, mac5 + pad, maclen);
                func_037c5794(data_02fe7dfc);
                func_02fcc90c();
                func_02fcc7f4();
                func_02fcc7d4(2);
                func_02fcc730(req5.mac, mac5);
                if (data_02fe7db4 != 0) {
                    u8* tail;
                    u32 rem;
                    u32 n;
                    n = (req5.len >> 4) + 1;
                    rem = req5.len & 15;
                    tail = req5.src + req5.alen + req5.len - rem;
                    blk5[15] = 2;
                    func_037c7668(&req5, blk5 + 3, 12);
                    blk5[2] = n >> 16;
                    blk5[1] = n >> 8;
                    blk5[0] = n;
                    func_02fcd4f4(blk5, data_02fe7dcc);
                    func_037c7668(tail, data_02fe7dcc, rem);
                }
                func_02fcc6e4(&req5);
                func_02fcca20(req5.src, req5.alen, req5.len, req5.dst, 0, 15);
            } else {
                func_02fcd740(6, 3);
            }
            break;
        case 9:
            func_02fcd634(data_02fe7e14, &req9, 36);
            if (req9.alen != 0 && func_02fccbe4(req9.src, req9.alen) && func_02fccbe4(req9.dst, 16)) {
                u8* last;
                u32 len;
                u32 rem;
                len = req9.alen;
                func_037c5794(data_02fe7dfc);
                func_02fcc90c();
                func_02fcc7f4();
                func_02fcc7d4(data_02fcc954);
                data_02fcc954 = 2;
                data_02fe7db4 = ((req9.alen - 1) & 15) + 1;
                rem = data_02fe7db4;
                last = req9.src + req9.alen - rem;
                func_037c75d4(data_02fe7dcc, 0, 16);
                func_02fcd4f4(data_02fe7dcc, data_02fe7dcc);
                func_02fcc998(data_02fe7dcc);
                if (rem < 16) {
                    u8* p;
                    func_037c75d4(pad9, 0, 16);
                    p = pad9 + (16 - rem);
                    func_037c7668(last, p, rem);
                    p[-1] = 0x80;
                    func_02fcc998(data_02fe7dcc);
                    func_02fcc9dc(data_02fe7dcc, pad9);
                } else {
                    func_02fcc9dc(data_02fe7dcc, last);
                }
                if (data_02fe7db4 == 16)
                    len--;
                func_02fcc6e4(&req9);
                func_02fcc730(7, 0);
                data_02fe7db0 = 16;
                func_02fcca20(req9.src, len, 0, req9.dst, 1, 14);
            } else {
                func_02fcd740(6, 3);
            }
            break;
        case 8:
            data_02fcc954 = param == 0 ? 2 : 1;
            break;
        case 11:
            if (data_02fe7db4 != 0) {
                u32 i;
                for (i = 0; i < 4; i++) {
                    while (func_02fcc888()) {
                    }
                    func_02fcc868(data_02fe7dcc[i]);
                }
            }
            break;
        case 13: {
            u8* src = (u8*)data_02fcc958 + 0xfffe0;
            u8* dst = (u8*)data_02fe7dc8 + 0xfffe0;
            u32 total = data_02fe7dc0 - 0xfffe0;
            key13 = data_02fe7ddc;
            func_02fcd760(&key13, 0xfffe);
            func_02fcc708(&key13);
            func_02fccb04(&key13, src, total, dst);
            break;
        }
        case 12:
        case 14:
        case 15: {
            u32 total = data_02fe7dc4;
            u32 aligned = total & ~31;
            u32 rem = total - aligned;
            u32* out = (u32*)(data_02fe7dc8 + aligned);
            u32 status;
            func_037ddc7c(data_02fe7dbc);
            if (rem >= 16) {
                out[0] = func_02fcc878();
                out[1] = func_02fcc878();
                out[2] = func_02fcc878();
                out[3] = func_02fcc878();
                out += 4;
                rem -= 16;
            }
            if (rem != 0) {
                buf12[0] = func_02fcc878();
                buf12[1] = func_02fcc878();
                buf12[2] = func_02fcc878();
                buf12[3] = func_02fcc878();
                func_037c7668(buf12, out, rem);
                out = (u32*)((u8*)out + rem);
            }
            if (cmd == 14) {
                u32 i;
                for (i = 0; i < 4; i++)
                    tag14[i] = func_02fcc878();
                func_037c7668((u8*)tag14 + (16 - data_02fe7db0), out, data_02fe7db0);
            }
            status = 1;
            if (cmd == 15 && !func_02fcc938())
                status = 2;
            func_02fcd740(6, status);
            func_037c57e8(data_02fe7dfc);
            break;
        }
        default:
            func_02fcd740(7, 6);
            break;
        }
    }
}
#pragma opt_rotateloops reset
#endif

#if ARM7I_FUNCTION == 0x02fc96b8
struct Ent02FC96B8 { u8 letter; u8 kind:3; u8 type:2; u8 mode:2; u8 b7:1; u8 pad2[2]; char name[16]; char path[64]; };
struct Slot02FC96B8 { u32 seq:25; u32 idx:4; u32 b29:1; u32 b30:1; u32 b31:1; u32 handle; };
struct Req02FC96B8 { u32 f0; u32 result; u32 f8; u32 fc; char name[284]; u64 seed; };
extern void func_02fc6a40(u16* dst, const char* src, int n);
extern u8* func_02fc7764(void* path, u32* idx, int mode, void* owner);
extern struct Ent02FC96B8* func_02fc6b74(void);
extern int func_037c7ca0(const char* a, const char* b);
extern char data_02fcc3dc[], data_02fcc3e4[];
extern int func_02fc6b10(char* name);
extern u32 data_02fe4a20[26];
extern struct Slot02FC96B8* func_02fc6ff4(u32 x, u32 a, u32* err);
extern int func_02fbefc0(int c);
extern int func_02fb2038(u32 h, u32* st);
extern int func_02fc70a0(int ok, u32 idx, int code, u32* out);
extern int func_02fb5f50(u32 h, u32 b, u32 c);
extern void func_02fc6d10(u32 idx, u32 size);
extern u8*** func_02fb6440(u32 h, int mode);
extern int func_02fb4214(u32 h, void* buf, int n);
extern int func_02fbe40c(void);
extern void func_02fb6b28(u32 v);
extern void func_02fc6d98(u32 idx);
extern int func_02fbed6c(u32 h, int c);
extern int func_02fb97a8(void* path, void* geom);
extern int func_02fb986c(void* path, void* geom);
extern int func_02fb9910(void* path, void* geom);
extern u32 data_02fe4a88[128];

void ARM7i_FillRandom_02FC96B8(struct Req02FC96B8* req)
{
    u16 path[262];
    u32 geom[18];
    u32 st[12];
    u32 idx;
    u32 err;
    u32 status;
    u8* p;
    struct Ent02FC96B8* e;
    int c;
    int ok;
    u32 done;
    struct Slot02FC96B8* slot;
    u32 size;
    int chunk;
    int n;
    u8*** h;
    u64 x;

    func_02fc6a40(path, req->name, 16);
    p = func_02fc7764(path, &idx, 2, req);
    if (p == 0)
        return;
    e = &func_02fc6b74()[idx];
    c = func_02fc6b74()[idx].letter;
    if (c >= 'A' && c <= 'Z')
        c -= 'A';
    else if (c >= 'a' && c <= 'z')
        c -= 'a';
    if (e->type != 1) {
        req->result = 8;
        return;
    }
    if (func_037c7ca0(e->name, data_02fcc3dc) != 0 && func_037c7ca0(e->name, data_02fcc3e4) != 0 && func_02fc6b10(e->name) == 0) {
        req->result = 8;
        return;
    }
    ok = 0;
    if (p[2] == 0) {
        p[2] = ':';
        p[3] = 0;
        p[4] = '\\';
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
    }
    x = req->seed;
    status = 1;
    slot = func_02fc6ff4((c >= 0 && c < 26u) ? data_02fe4a20[c] : 0, 2, &status);
    if (slot == 0) {
        status = 10;
    } else if (func_02fbefc0(c) != 0) {
        if (func_02fc70a0(func_02fb2038(slot->handle, st) == 0, slot->idx, 5, &err))
            size = st[5];
        if (err == 0) {
            func_02fb5f50(slot->handle, 0, 0);
            func_02fc70a0(1, slot->idx, 5, &err);
        }
        if (err == 0) {
            done = 0;
            func_02fc6d10(slot->idx, size);
            h = func_02fb6440(slot->handle, 0);
            while (done < size) {
                u32 i;
                for (i = 0; i < 128; i++) {
                    x = x * 0x5D588B656C078965ULL + 0x269EC3;
                    data_02fe4a88[i] = x >> 32;
                }
                chunk = size - done;
                if (chunk >= 512)
                    chunk = 512;
                n = func_02fb4214(slot->handle, data_02fe4a88, chunk);
                done += n;
                if (n != chunk) {
                    func_02fc70a0(chunk >= 0 && func_02fbe40c() == 0, slot->idx, 5, &err);
                    break;
                }
            }
            func_02fb6b28(F32(**h, 0x34));
            func_02fc6d98(slot->idx);
        }
        status = err;
        if (func_02fbed6c(slot->handle, c) == 0 && status == 0)
            status = 1;
    } else {
        status = 1;
    }
    req->result = status;
    if (req->result != 0)
        return;
    if (func_02fb97a8(p, geom) && func_02fb986c(p, geom) && func_02fb9910(p, geom))
        ok = 1;
    if (func_02fc70a0(ok, idx, 5, &req->result))
        req->result = 0;
}
#endif

#if ARM7I_FUNCTION == 0x03042d6c
struct Lfn03042D6C { u32 count; u32 index; u32 h0; u32 h1; u32 h2; u8 sum; };
struct Buf03042D6C { u8 hdr[24]; u32 f24; u8 data[16][32]; };
struct Ctx03042D6C { u32 vol; u8* entry; u32 f8; u32 sector; s32 index; u32 f14; u32 f18; struct Buf03042D6C* buf; };
extern int func_02fbe3f0(u32 v);
extern struct Buf03042D6C* func_02fbd434(void);
extern void func_02fb7b04(struct Lfn03042D6C* l);
extern struct Buf03042D6C* func_030435f0(u32 vol, u32 sector);
extern void func_02fb7b20(struct Lfn03042D6C* l, u32 sector, s32 index);
extern u8* func_02fb79bc(u32 vol, struct Lfn03042D6C* l, u8* out);
extern int func_030430cc(u8* pat, u8* name, int wild);
extern u8 func_02fb74fc(const u8* e);
extern void func_02fbafd8(u16* dst, const u8* name, const u8* ext);
extern int func_02fb7e18(u8* pat, u16* name, int wild);
extern u8* func_02fb9374(u32 vol, u32 b, s32 c);
extern void func_02fb954c(u8* e);
extern u8* func_02fb9448(void);
extern void func_02fb9604(u8* dst, u8* src);
extern void func_02fb92f4(u8* node, u32 a, u32 b, s32 c);
extern void func_02fbd48c(struct Buf03042D6C* b);
extern void func_02fbd30c(struct Buf03042D6C* b);
extern int func_02fb91f8(struct Ctx03042D6C* c);
extern int func_02fbe40c(void);

int ARM7i_FindDirEntry_03042D6C(struct Ctx03042D6C* ctx, u8* pat, int unused, int mode)
{
    u16 name[13];
    struct Lfn03042D6C lfn;
    struct Buf03042D6C* buf;
    u8* e;
    struct Buf03042D6C* tmp;
    u32 ord;
    int wild;
    int found;
    u8* node;

    wild = 0;

    func_02fbe3f0(0);
    tmp = func_02fbd434();
    if (tmp == 0)
        return 0;
    func_02fb7b04(&lfn);
    if (mode == 1)
        wild = 1;
    buf = func_030435f0(ctx->vol, ctx->sector);
    ctx->buf = buf;
    ord = 0;
    while (buf != 0) {
        for (e = buf->data[ctx->index]; ctx->index < 16; ctx->index++, e += 32) {
            u32 c = e[0];
            if (c == 0) {
                func_02fbe3f0(6);
                goto fail;
            }
            if (c == 0xe5) {
                func_02fb7b04(&lfn);
                continue;
            }
            if (e[11] == 0x0f) {
                if (c & 0x40) {
                    func_02fb7b20(&lfn, ctx->sector, ctx->index);
                    ord = e[0];
                    lfn.sum = e[13];
                    continue;
                }
                if (lfn.count == 0)
                    continue;
                if ((c & 0x3f) == (ord & 0x3f) - 1 && e[13] == lfn.sum) {
                    ord = c;
                    func_02fb7b20(&lfn, ctx->sector, ctx->index);
                    continue;
                }
                ord = 0;
                func_02fb7b04(&lfn);
                continue;
            }
            if (lfn.count != 0) {
                if (mode == 2) {
                    found = 1;
                } else if (mode == 3) {
                    found = 0;
                } else {
                    u8* lname = func_02fb79bc(ctx->vol, &lfn, tmp->data[0]);
                    if (lname == 0)
                        found = 0;
                    else
                        found = func_030430cc(pat, lname, wild);
                }
            } else {
                found = 0;
            }
            if (found) {
                found = func_02fb74fc(e) == lfn.sum ? 1 : 0;
            } else if (mode == 2) {
                found = 1;
            } else if (mode == 3) {
                if (e[0] == '.' && e[1] == '.')
                    found = 1;
            } else {
                func_02fbafd8(name, e, e + 8);
                found = func_02fb7e18(pat, name, wild);
            }
            if (found && (e[11] & 8) && mode != 2 && mode != 1)
                found = 0;
            if (found) {
                node = func_02fb9374(ctx->vol, buf->f24, ctx->index);
                if (node != 0) {
                    func_02fb954c(ctx->entry);
                    ctx->entry = node;
                    goto done;
                }
                node = func_02fb9448();
                if (node == 0)
                    goto fail;
                func_02fb954c(ctx->entry);
                ctx->entry = node;
                func_02fb9604(node, e);
                func_02fb92f4(ctx->entry, ctx->vol, ctx->sector, ctx->index);
                if (lfn.count != 0) {
                    if (func_02fb74fc(e) != lfn.sum)
                        func_02fb7b04(&lfn);
                    *(struct Lfn03042D6C*)(ctx->entry + 76) = lfn;
                } else {
                    func_02fb7b04((struct Lfn03042D6C*)(ctx->entry + 76));
                }
                goto done;
            fail:
                func_02fbd48c(tmp);
                func_02fbd30c(buf);
                return 0;
            done:
                func_02fbd48c(tmp);
                func_02fbd30c(buf);
                return 1;
            }
            func_02fb7b04(&lfn);
        }
        func_02fbd30c(buf);
        if (!func_02fb91f8(ctx))
            break;
        ctx->index = 0;
        buf = func_030435f0(ctx->vol, ctx->sector);
        ctx->buf = buf;
    }
    if (func_02fbe40c() == 0)
        func_02fbe3f0(6);
    func_02fbd48c(tmp);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc9ab0
struct Req02FC9AB0 { u32 f0; u32 result; u32 f8; u32 fc; s8 dir[9]; s8 prefix[6]; s8 ext[4]; u8 bits[1]; };
struct Info02FC9AB0 { u8 attr; };
struct Find02FC9AB0 { u8 f0; u8 f1; u8 f2[2]; u8 state[10]; u8 ext[4]; char names[1594]; struct Info02FC9AB0 info; };
extern struct Find02FC9AB0* func_02fc6948(void);
extern int func_02fc6a40(u16* dst, const s8* src, int n);
extern s8 data_02fcc3ec[];
extern void* func_02fc7764(u16* path, u32* idx, int mode, void* owner);
extern void func_02fc6d10(u32 idx, u32 size);
extern int func_02fbf248(void* state, void* buf, void* path, int flag);
extern int func_02fbe40c(void);
extern int func_02fc70a0(int ok, u32 idx, int code, u32* out);
extern int func_037c7c80(const s8* s);
extern int func_02fc9f9c(char* out, char* lname, u32 attr, void* state, void* ext);
extern void func_037c7b78(char* dst, const char* src);
extern int func_02fc6a8c(const char* a, const s8* b, int n);
extern int func_02fbf3f8(void* state, void* buf, int flag);
extern void func_02fbaaac(void* state);
extern void func_02fc69c4(struct Find02FC9AB0* f);
extern void func_02fc6d98(u32 idx);

void ARM7i_ScanNumbered_02FC9AB0(struct Req02FC9AB0* req)
{
    u32 idx;
    char name[16];
    u16 path[41];
    u32 v;
    int elen;
    int i;
    void* dir;
    struct Find02FC9AB0* f;
    int len;
    int plen;
    int found;

    if (req->prefix[0] == 0 || req->ext[0] == 0) {
        req->result = 5;
        return;
    }
    f = func_02fc6948();
    if (f == 0) {
        req->result = 6;
        return;
    }
    i = 0;
    len = 0;
    len += func_02fc6a40(path, data_02fcc3ec, 41);
    v = *(u32*)0x02ffe230;
    for (; i < 8; i++) {
        int d = (v >> ((7 - i) * 4)) & 15;
        path[len++] = d + (d < 10 ? '0' : 'A' - 10);
    }
    if (req->dir[0] != 0) {
        path[len++] = '/';
        len += func_02fc6a40(&path[len], req->dir, 41 - len);
    }
    path[len] = '/';
    path[len + 1] = '*';
    path[len + 2] = 0;
    dir = func_02fc7764(path, &idx, 0, req);
    if (dir == 0)
        goto done;
    func_02fc6d10(idx, 0);
    found = func_02fbf248(f->state, &f->info, dir, 0);
    if (found == 0 && func_02fbe40c() == 0) {
        req->result = 0;
        goto done;
    }
    if (func_02fc70a0(found, idx, 6, &req->result) == 0)
        goto done;
    plen = func_037c7c80(req->prefix);
    elen = func_037c7c80(req->ext);
    while (found != 0) {
        int n = 0;
        int num = 0;
        if (func_02fc9f9c(name, f->names, f->info.attr, f->state, f->ext) == 0)
            func_037c7b78(name, f->names + 512);
        if (func_02fc6a8c(name, req->prefix, plen) == 0) {
            for (n += plen; n < 8; n++) {
                if (name[n] < '0' || name[n] > '9')
                    break;
                num = num * 10 + name[n] - '0';
            }
            if (n > plen && num >= 0 && num < 10008 && name[n] == '.' && func_02fc6a8c(&name[n + 1], req->ext, elen + 1) == 0)
                req->bits[num >> 3] |= (u8)(1 << (num & 7));
        }
        found = func_02fbf3f8(f->state, &f->info, 0);
    }
    func_02fbaaac(f->state);
    req->result = 0;
done:
    func_02fc69c4(f);
    func_02fc6d98(idx);
}
#endif

#if ARM7I_FUNCTION == 0x03041858
struct Desc03041858 { void* pkt; u32 tag; u8 flag; u8 pad9[3]; u8 node[8]; void* self; u32 f18; u32 data; u32 f20; u32 len; s32 ch; u32 f2c; u16 kind; };
struct Obj03041858 {
    void* dev; s32 count[9]; s32 total; s32 mode; s32 f30; s32 f34; s32 f38; void* queue; u32 f40; u8 lock[112];
    u8 type; u8 padb5[777]; u8 enable; u8 pad3bf[129]; s32 f440; s32 f444; s32 qos; u8 pad44c[144]; s32 map[4];
};
extern u32 data_0304409c;
extern void func_03041668(void* pkt);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern int func_03041c30(void* dev, void* pkt);
extern int func_03041d88(void* dev, void* pkt, int flag);
extern s32 func_0304279c(void* dev, void* pkt, int a, int b);
extern u8* func_0304177c(void* pkt);
extern s32 func_03041f40(void* pkt, struct Obj03041858* obj, u32* tag);
extern struct Desc03041858* func_03041840(struct Obj03041858* obj);
extern u32 func_03041784(void* pkt);
extern void func_03040294(void* q, void* node);

int ARM7i_QueueTx_03041858(void* pkt, struct Obj03041858* obj)
{
    u32 tag = 0;
    s32 ch = 99;
    int peer = 0;
    int ret = 0;
    struct Desc03041858* d;

    if ((obj->f34 == 0 && data_0304409c == 0) || obj->f440 == 1) {
        func_03041668(pkt);
        return 0;
    }
    func_037c5794(obj->lock);
    if (obj->mode == 1) {
        if (func_03041c30(obj->dev, pkt) != 0) {
            func_03041668(pkt);
            func_037c57e8(obj->lock);
            return 0;
        }
        if (func_03041d88(obj->dev, pkt, ret) != 0) {
            func_03041668(pkt);
            func_037c57e8(obj->lock);
            return ret;
        }
        if (obj->type == 2 && obj->enable != 0 && obj->f38 != 0) {
            peer = 1;
        } else if (obj->qos != 0) {
            ch = func_0304279c(obj->dev, pkt, 0, 255);
        } else {
            ch = 0;
            func_0304279c(obj->dev, pkt, ch, ch);
        }
    } else {
        ch = (func_0304177c(pkt)[15] >> 1) & 3;
    }
    if (ch == 99 && peer == 0) {
        func_03041668(pkt);
        func_037c57e8(obj->lock);
        return 0;
    }
    d = 0;
    if (peer == 0)
        ch = obj->map[ch];
    else
        ch = func_03041f40(pkt, obj, &tag);
    if (ch != 0 && ch != -1) {
        d = func_03041840(obj);
        if (d != 0) {
            obj->count[ch]++;
            obj->total++;
        }
    }
    func_037c57e8(obj->lock);
    if (d != 0) {
        d->pkt = pkt;
        d->tag = tag;
        d->flag = 1;
        d->self = d;
        d->data = (u32)func_0304177c(pkt);
        d->len = func_03041784(pkt);
        d->ch = ch;
        d->kind = 11;
        func_03040294(obj->queue, d->node);
    } else {
        func_03041668(pkt);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc8f6c
struct Ent02FC8F6C { u8 letter; u8 kind:3; u8 type:2; u8 mode:2; u8 b7:1; u8 pad2[2]; char name[16]; char path[64]; };
struct Req02FC8F6C { u32 f0; u32 result; };
extern struct Ent02FC8F6C* func_02fc6b74(void);
extern int func_02fbefc0(int drive);
extern void func_02fc7868(int drive);

#pragma opt_common_subs off
void ARM7i_DriveSweep_02FC8F6C(struct Req02FC8F6C* req)
{
    struct Ent02FC8F6C* e;
    int count;
    int i;
    u8 letter;
    int r;

    e = func_02fc6b74();
    req->result = 0;
    for (i = 0; e[i].letter != 0; i++)
        ;
    count = i;
    while (--i >= 0) {
        letter = e[i].letter;
        if (e[i].kind != 0 && e[i].type != 0) {
            r = func_02fbefc0(letter - 'A');
            func_02fc7868(letter - 'A');
            if (r == 0)
                req->result = 1;
        }
    }
    {
        int q;
        u8 c;
        int j;
        for (j = count; --j >= 0;) {
            c = e[j].letter;
            if (e[j].kind != 0 && e[j].type == 0) {
                q = func_02fbefc0(c - 'A');
                func_02fc7868(c - 'A');
                if (q == 0)
                    req->result = 1;
            }
        }
    }
    {
        int q;
        u8 c;
        int j;
        for (j = count; --j >= 0;) {
            c = e[j].letter;
            if (e[j].kind == 0 && e[j].type != 0) {
                q = func_02fbefc0(c - 'A');
                func_02fc7868(c - 'A');
                if (q == 0)
                    req->result = 1;
            }
        }
    }
    for (i = count; --i >= 0;) {
        letter = e[i].letter;
        if (e[i].kind == 0 && e[i].type == 0) {
            r = func_02fbefc0(letter - 'A');
            func_02fc7868(letter - 'A');
            if (r == 0)
                req->result = 1;
        }
    }
}
#pragma opt_common_subs reset
#endif

#if ARM7I_FUNCTION == 0x03041a68
struct Desc03041A68 { void* pkt; u32 tag; u8 flag; u8 pad9[55]; struct Desc03041A68* next; };
struct Node03041A68 { u32 f0; u32 f4; struct Desc03041A68* desc; u32 fc; u32 f10; u32 f14; u32 f18; s32 ch; s32 status; };
struct Peer03041A68 { u8 addr[7]; u8 count; };
struct Obj03041A68 {
    void* dev; s32 count[9]; s32 total; s32 mode; s32 f30; s32 f34; s32 f38; void* queue; u32 f40; u8 lock[112];
    u8 type; u8 padb5[777]; u8 enable; u8 npeers; u8 pad3c0[4]; struct Peer03041A68 peers[15];
    struct Desc03041A68* freelist; s32 f440; s32 f444; s32 qos; u8 pad44c[128]; s32 f4cc; u8 pad4d0[12]; s32 map[4];
    u8 pad4ec[32]; s32 ctrl; s32 f510; u8 pad514[20]; s32 f528;
};
typedef void (*Cb03041A68)(struct Obj03041A68* obj, void* pkt, s32 status);
struct Glob03041A68 { s32 f0; u8 pad4[24]; s32 count; u8 pad20[56]; Cb03041A68 cb; };
extern struct Glob03041A68 data_0304409c;
extern void func_03041668(void* pkt);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_037c75d4(void* dst, u32 v, u32 n);

#pragma opt_common_subs off
void ARM7i_TxComplete_03041A68(struct Obj03041A68* obj, struct Node03041A68* node)
{
    u32 tag;
    struct Glob03041A68* g;
    s32 ch;
    struct Desc03041A68* d;
    void* pkt;
    u8 flag;
    s32 status;

    d = node->desc;
    ch = node->ch;
    status = node->status;
    pkt = d->pkt;
    flag = d->flag;
    tag = d->tag;
    g = &data_0304409c;

    func_037c5794(obj->lock);
    obj->count[ch]--;
    if (ch != obj->ctrl || g->f0 != 0)
        obj->total--;
    if (ch == obj->ctrl && obj->f528 != 0)
        obj->f528 = 0;
    if (obj->type == 2 && obj->enable != 0 && ch != obj->ctrl && tag != 0) {
        tag--;
        obj->peers[tag].count--;
        if (obj->peers[tag].count == 0 && tag == obj->npeers - 1) {
            u32 n;
            for (n = obj->npeers; n != 0; n--) {
                if (obj->peers[n - 1].count != 0)
                    break;
                func_037c75d4(&obj->peers[n - 1], 0, 8);
                obj->npeers--;
            }
        }
    }
    if (obj->f34 == 1 || g->f0 != 0) {
        d->next = obj->freelist;
        obj->freelist = d;
    }
    if (obj->f510 != 0)
        obj->f510 = 0;
    if (obj->f4cc != 0 && status == 16) {
        func_03041668(pkt);
    } else {
        if (g->cb != 0) {
            if (flag == 1)
                g->cb(obj, pkt, status);
            else
                func_03041668(pkt);
        } else {
            func_03041668(pkt);
        }
        g->count++;
    }
    func_037c57e8(obj->lock);
}
#pragma opt_common_subs reset
#endif
