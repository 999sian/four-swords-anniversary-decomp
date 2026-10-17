/* ARM7i slice A7I_45 functions, derived from ROM disassembly. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))

#if ARM7I_FUNCTION == 0x02fad228
/* Sets one parameter {id, val}; changes to the cached rate state clear the 32-byte block at +0x94. */
struct Mib02FAD228 {
    u32 id;
    u32 val;
};
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern int ARM7i_Send_02FAE8B8(u32 h, u32 v);
extern void func_037c75d4(void* dst, int v, u32 n);
int ARM7i_02FAD228(u8* self, struct Mib02FAD228* mib)
{
    int ret;
    u32 val;
    u32 id;
    int changed;

    id = mib->id;
    val = mib->val;
    ret = 0;
    changed = 0;
    switch (id) {
    case 10:
        switch (val) {
        case 1:
            self[182] = 2;
            changed = 1;
            break;
        case 2:
            self[182] = 4;
            changed = 1;
            break;
        case 4:
            changed = 1;
            self[182] = 1;
            break;
        }
        break;
    case 3:
        switch (val) {
        case 6:
            if (self[182] == 2) {
                self[182] = 3;
                changed = 1;
            } else if (self[182] == 4) {
                self[182] = 5;
                changed = 1;
            } else {
                ret = -1;
            }
            break;
        case 7:
            if (self[182] == 4)
                self[182] = 7;
            else
                self[182] = 6;
            break;
        }
        break;
    case 8:
        switch (val) {
        case 3:
            self[183] = 4;
            changed = 1;
            break;
        case 1:
            self[183] = 3;
            changed = 1;
            break;
        case 0:
            self[183] = 2;
            changed = 1;
            break;
        case 7:
            changed = 1;
            self[183] = 1;
            break;
        }
        break;
    case 9:
        if (val != 5 && val != 13 && val != 16)
            ret = -1;
        else
            self[184] = val;
        break;
    case 5:
        switch (val) {
        case 3:
            self[185] = 4;
            changed = 1;
            break;
        case 1:
            self[185] = 3;
            changed = 1;
            break;
        case 0:
            self[185] = 2;
            changed = 1;
            break;
        case 7:
            changed = 1;
            self[185] = 1;
            break;
        }
        break;
    case 6:
        if (val != 5 && val != 13 && val != 16)
            ret = -1;
        else
            self[186] = val;
        break;
    case 14:
        if (F32(self, 0x440) != 0)
            return -1;
        if (F32(self, 0x34) == 0)
            return -1;
        func_037c5794(self + 68);
        ret = ARM7i_Send_02FAE8B8(F32(self, 0), val);
        func_037c57e8(self + 68);
        break;
    }
    if (changed == 1)
        func_037c75d4(self + 148, 0, 32);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02faf284
extern u32 data_03045d2c;
extern int func_03042a1c(u32 dev, void* src, u32 size);
int ARM7i_02FAF284(u32 dev)
{
    u32 cmd;
    u32 size;

    if (data_03045d2c != 0)
        return -1;
    size = 4;
    data_03045d2c = 1;
    cmd = 1;
    return func_03042a1c(dev, &cmd, size) != 0 ? size - 5 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf6fc
extern u32 data_03045d2c;
extern u32 data_03045d80[];
extern u32 data_03045d84;
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_03042a1c(u32 dev, void* src, u32 size);
#pragma opt_propagation off
int ARM7i_02FAF6FC(u32 dev, u32 count, const void* data, u32 option)
{
    u32 type;
    u32 n;
    u32 off;
    u32 total;
    int ret;

    func_037c75d4(data_03045d80, 0, 0x208);
    if (data_03045d2c != 0)
        return -1;
    type = option != 0 ? 11 : 12;
    ret = 0;
    func_037c7668(&type, data_03045d80, 4);
    func_037c7668(&count, &data_03045d84, 4);
    n = count;
    off = ret + 8;
    func_037c7668(data, (u8*)data_03045d80 + off, n * 4);
    total = off + n * 4;
    if (func_03042a1c(dev, data_03045d80, total) != 0)
        return -1;
    return ret;
}
#pragma opt_propagation reset
#endif

#if ARM7I_FUNCTION == 0x02faf7e0
extern u32 data_03045d2c;
extern u32 data_03045d3c;
extern u32 data_03045d40;
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_03042a1c(u32 dev, void* src, u32 size);
int ARM7i_02FAF7E0(u32 dev, u32 addr)
{
    u32 type;
    u32 size;

    if (data_03045d2c != 0)
        return -1;
    type = 13;
    size = 4;
    func_037c7668(&type, &data_03045d3c, size);
    func_037c7668(&addr, &data_03045d40, size);
    size = 8;
    return func_03042a1c(dev, &data_03045d3c, size) != 0 ? size - 9 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb16b0
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void ARM7i_02FB15FC(u8* src, u32 dst, u32 n);
extern void ARM7i_02FB1658(u32 b, u32 c, u32 a);
extern void ARM7i_Flush_02FB15B4(void);
/* Parses one record header {type, a, b, c, len} plus `len` payload bytes; returns bytes consumed. */
int ARM7i_02FB16B0(u8* p)
{
    u32 type;
    u32 a;
    u32 b;
    u32 c;
    u32 len;
    u32 size;
    int off;

    size = 4;
    off = 0;
    func_037c7668(p, &type, size);
    if (type != 1 && type != 2)
        return size - 5;
    size = 4;
    func_037c7668(p + 4, &a, size);
    if (a == 0 || (a & (a - 1)) != 0)
        return -1;
    func_037c7668(p + 8, &b, size);
    func_037c7668(p + 12, &c, size);
    func_037c7668(p + 16, &len, size);
    off += 20;
    if (len > 0x1000)
        return size - 5;
    if (len != 0) {
        ARM7i_02FB15FC(p + off, c, len);
        off += len;
    }
    if (type == 1 || type == 2)
        ARM7i_02FB1658(b, c, a);
    if (type == 2)
        ARM7i_Flush_02FB15B4();
    return off;
}
#endif

#if ARM7I_FUNCTION == 0x02fb2558
/* Partition table entry (16 bytes) copied out of sector 0. */
struct Part02FB2558 {
    u8 boot;
    u8 chs[3];
    u8 type;
    u8 chs2[3];
    u8 start[4];
    u8 size[4];
};
extern u8* func_02fbd434(void);
extern int func_02fb6ebc(u32 dev, u32 sector, u8* buf, u32 count, u32 flags);
extern void func_02fbe3f0(u32 err);
extern void func_02fb5394(void* dst, const void* src, u32 n);
extern u16 func_02fb572c(u8* p);
extern u32 func_02fb5700(u8* p);
extern int ARM7i_02FBA984(int type);
extern void func_02fbd48c(u8* buf);
int ARM7i_02FB2558(u32 dev, u8* part)
{
    struct Part02FB2558* p;
    u8* buf;
    u32 idx;
    int ret;
    u32 err;

    buf = func_02fbd434();
    if (buf == 0)
        return -1;
    ret = 0;
    if (func_02fb6ebc(dev, 0, buf + 28, 1, 1) == 0) {
        err = 63;
        func_02fbe3f0(err);
        ret = err - 67;
    } else {
        func_02fb5394(buf + 28, buf + 28 + 0x1be, 0x42);
        p = (struct Part02FB2558*)(buf + 28);
        if (func_02fb572c((u8*)p + 0x40) != 0xaa55) {
            err = 61;
            func_02fbe3f0(err);
            ret = err - 63;
        } else {
            idx = (u16)F32(part, 0x4b4);
            if (ARM7i_02FBA984(p[idx].type) != 0) {
                F32(part, 0x8c) = func_02fb5700(p[idx].start);
                F32(part, 0x90) = func_02fb5700(p[idx].size);
                F32(part, 0x94) = p[idx].type;
            } else {
                err = 62;
                func_02fbe3f0(err);
                ret = err - 64;
            }
        }
    }
    func_02fbd48c(buf);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fb2660
extern void func_02fb53ec(void* p, int v, u32 n);
extern u8* func_02fbd434(void);
extern void func_02fbe3f0(u32 err);
extern int func_02fb6ebc(u32 dev, u32 sector, u8* buf, u32 count, u32 flags);
extern void func_02fbd48c(u8* buf);
extern void func_02fb5394(void* dst, const void* src, u32 n);
extern u16 func_02fb572c(u8* p);
extern u32 func_02fb5700(u8* p);
extern int ARM7i_02FBA8C4(u32 dev, u8* bpb, u8* sector);
/* Reads the boot sector of `dev` and unpacks its parameter block into `bpb`. */
int ARM7i_02FB2660(u32 dev, u8* bpb)
{
    u8* buf;
    u8* sec;

    func_02fb53ec(bpb, 0, 84);
    buf = func_02fbd434();
    if (buf == 0) {
        func_02fbe3f0(111);
        return 0;
    }
    sec = buf + 28;
    if (func_02fb6ebc(dev, 0, sec, 1, 0) == 0) {
        func_02fbe3f0(64);
        func_02fbd48c(buf);
        return 0;
    }
    if (F16(sec, 0x1fe) != 0xaa55) {
        func_02fbe3f0(61);
        func_02fbd48c(buf);
        return 0;
    }
    bpb[0] = sec[0];
    func_02fb5394(bpb + 1, sec + 3, 8);
    bpb[9] = 0;
    bpb[12] = sec[13];
    bpb[16] = sec[16];
    bpb[22] = sec[21];
    bpb[44] = sec[36];
    bpb[45] = sec[38];
    F16(bpb, 10) = func_02fb572c(sec + 11);
    F16(bpb, 14) = func_02fb572c(sec + 14);
    F16(bpb, 18) = func_02fb572c(sec + 17);
    F16(bpb, 20) = func_02fb572c(sec + 19);
    F16(bpb, 24) = func_02fb572c(sec + 22);
    F16(bpb, 26) = func_02fb572c(sec + 24);
    F16(bpb, 28) = func_02fb572c(sec + 26);
    F16(bpb, 30) = func_02fb572c(sec + 28);
    F16(bpb, 32) = func_02fb572c(sec + 30);
    F32(bpb, 36) = func_02fb5700(sec + 32);
    F32(bpb, 48) = func_02fb5700(sec + 39);
    func_02fb5394(bpb + 52, sec + 43, 11);
    if (F16(bpb, 18) == 0 && ARM7i_02FBA8C4(dev, bpb, sec) == 0) {
        func_02fbd48c(buf);
        func_02fbe3f0(65);
        return 0;
    }
    func_02fbd48c(buf);
    return 1;
}
#endif
