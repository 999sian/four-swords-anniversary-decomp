/* ARM7i slice A7I_41 functions, written from the ROM disassembly. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))
#define REG16(a) (*(volatile u16*)(a))
#if ARM7I_FUNCTION == 0x02f8ef38
extern u8 data_02fce79c[];
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern int func_037cd904(int a);
extern void func_037c513c(int ms);
extern void ARM7i_PostEvent2D_02F89A0C(void);
extern u16 func_02f8f8dc(u32 size, u32 rate, u32 mask, u16 deadline);
extern void ARM7i_Request102_02F8A2B4(void* buf, u32 code, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
void ARM7i_02F8EF38(int mask)
{
    u8 buf[0x200];
    int bits = mask;
    u16 tsf;
    u32 dur;
    u8* w = FPTR(data_02fce79c, 0x550);
    u16 pre;
    u32 t;
    u32 s;
    s = func_037c6ec0();
    func_037c6ed4(s);
    bits &= F16(w, 0x182);
    pre = F16(w, 0x3a);
    tsf = REG16(0x048080f8);
    dur = F16(w, 0x6a);
    if (F16(w, 0x72) < (int)(((pre + 12) * func_037cd904(bits) + 41) & ~31)) {
        func_037c513c(2);
        ARM7i_PostEvent2D_02F89A0C();
        return;
    }
    if (S16(w, 0x62) != 1 && S16(w, 0x64) != 1) {
        dur &= ~0x8000;
        t = 0;
    } else {
        t = func_02f8f8dc(F16(w, 0x6e), F16(w, 0x6c), bits, F16(w, 0x40));
        dur |= 0x8000;
    }
    ARM7i_Request102_02F8A2B4(buf, 0x800c, 0, 0, (u16)bits, t, tsf, 0, (u16)dur, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02f8b330
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c7460(const void* src, void* dst, u32 size);
extern void func_037c7448(u32 value, void* dst, u32 size);
extern void func_037c75d4(void* dst, int value, u32 size);
extern u16* ARM7i_Request308_02F8A8A0(void* buf);
extern void ARM7i_02F8BB30(u16 cmd, u16 status, int flag);
extern int ARM7i_BuildRequest_02F88410(u32 command, void* buf);
extern u16* ARM7i_Request303_02F8A82C(void* buf);
extern u16* ARM7i_Request1_02F89D74(void* buf, u16 a, u16 b, u16 c);
extern u16* ARM7i_Request2_02F89DCC(void* buf, u32 size, const void* addr, u16 a3, void* ssid, u16 a5, void* list, u16 a7);
extern u8 ARM7i_QuarterAdjust_02F8B624(s32 value);
extern u16 func_02f8860c(u32 v);
extern void ARM7i_02F8B638(u32 v);
void ARM7i_02F8B330(u8* req)
{
    u32 buf[0x80];
    u8 ssid[0x20];
    u8 list[0x10];
    u16 bssid[3];
    u16* msg;
    u16* res;
    u16 ch;
    u16 period;
    u8 rate;
    u8* w;
    u32* bp = buf;
    w = FPTR(data_02fce79c, 0x550);
    if (F16(w, 0) != 2 && F16(w, 0) != 3 && F16(w, 0) != 5) {
        msg = func_037dd618();
        msg[0] = 10;
        msg[1] = 3;
        msg[4] = 4;
        func_037dd5cc(msg);
        return;
    }
    F32(w, 0x184) = F32(req, 4);
    ch = F16(req, 2);
    F16(w, 0x190) = ch;
    period = F16(req, 8);
    func_037c7668(req + 0xa, bssid, 6);
    if (bssid[0] != 0xffff) {
        if (bssid[0] & 1)
            bssid[0] &= 0xfffe;
    }
    if (ch == 0) {
        msg = func_037dd618();
        msg[0] = 10;
        msg[1] = 6;
        msg[4] = 4;
        func_037dd5cc(msg);
        return;
    }
    if (!(F16(w, 0x1f4) & (1 << ch))) {
        msg = func_037dd618();
        msg[0] = 10;
        msg[1] = 6;
        msg[4] = 4;
        func_037dd5cc(msg);
        return;
    }
    F16(w, 0xe6) = 2;
    res = ARM7i_Request308_02F8A8A0(bp);
    if (res[2] != 0) {
        ARM7i_02F8BB30(0x308, res[2], 0);
        return;
    }
    if (res[3] == 0x10) {
        if (ARM7i_BuildRequest_02F88410(10, bp) == 0)
            return;
        res = ARM7i_Request303_02F8A82C(bp);
        if (res[2] != 0) {
            ARM7i_02F8BB30(0x303, res[2], 0);
            return;
        }
        F16(w, 0) = 3;
        res = ARM7i_Request1_02F89D74(bp, 1, 0, 1);
        if (res[2] != 0) {
            ARM7i_02F8BB30(1, res[2], 0);
            return;
        }
        F16(w, 0xc6) = 1;
    }
    F16(w, 0) = 5;
    func_037c7448(0xffff, ssid, 0x20);
    list[0] = ch;
    func_037c75d4(list + 1, 0, 0xf);
    res = ARM7i_Request2_02F89DCC(bp, 0x11e, bssid, 0, ssid, 1, list, period);
    if (res[2] != 0) {
        ARM7i_02F8BB30(2, res[2], 0);
        return;
    }
    msg = func_037dd618();
    if (res[4] == 0) {
        msg[0] = 10;
        msg[1] = 0;
        msg[4] = 4;
        msg[8] = ch;
        msg[9] = 0;
    } else {
        func_037c7448(0, FPTR(w, 0x184) + 0x40, 0x80);
        func_037c7668(res + 5, FPTR(w, 0x184), res[5] * 2);
        msg[0] = 10;
        msg[1] = 0;
        msg[4] = 5;
        msg[8] = res[0x20];
        rate = ARM7i_QuarterAdjust_02F8B624((u8)res[6]);
        msg[9] = func_02f8860c(rate);
        ARM7i_02F8B638(rate);
        msg[10] = res[10];
        func_037c7668(res + 7, msg + 5, 6);
        func_037c7460(res + 11, msg + 11, 0x20);
        msg[0x1b] = res[0x23];
        if (msg[0x1b] > 0x80) {
            msg[0] = 10;
            msg[1] = 0;
            msg[4] = 4;
            msg[8] = ch;
            msg[9] = 0;
        } else {
            func_037c7448(0, msg + 0x1c, 0x80);
            func_037c7460(res + 0x25, msg + 0x1c, (msg[0x1b] + 1) & ~1);
        }
    }
    func_037dd5cc(msg);
}
#endif

struct Entry02F8F17C {
    u16 next;
    u16 aid;
    u16 f4;
    u16 pending;
    u16 done;
    u16 sent;
    u16 fc;
    u16 fe;
    u16 f10;
    u16 retry;
    u32 f14;
    u32 f18;
    u32 f1c;
};
struct List02F8F17C {
    u16 head;
    u16 tail;
};
extern u8 data_02fce79c[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);

#if ARM7I_FUNCTION == 0x02f8f17c
int ARM7i_02F8F17C(int all, u16 keep)
{
    struct Entry02F8F17C* ents;
    u32 mask;
    u16* msg;
    int idx;
    struct List02F8F17C* list;
    int i;
    int result = 0;
    int parent;
    u16 head;
    struct Entry02F8F17C* e;
    u8* st;
    u16 prev;
    u32 s;
    u16 a;
    u16 b;
    st = FPTR(data_02fce79c, 0x550);
    ents = (struct Entry02F8F17C*)(st + 0x2f8);
    if (F16(st, 0) == 9)
        parent = 1;
    else if (F16(st, 0) == 10)
        parent = 0;
    else
        return 0;
    func_037c5794(st + 0x71c);
    if (F32(st, 0x734) == 0) {
        func_037c57e8(st + 0x71c);
        return 0;
    }
    if (parent == 0) {
        mask = 1;
    } else {
        s = func_037c6ec0();
        mask = F16(st, 0x182);
        func_037c6ed4(s);
    }
    for (i = 0; i < 4; i++) {
        list = &((struct List02F8F17C*)(st + 0x6fc))[i];
        idx = list->head;
        prev = 0xffff;
        head = 0xffff;
        while (idx != 0xffff) {
            e = &ents[idx];
            if (all == 0) {
                e->done |= (u16)(e->sent & ~keep);
                e->pending &= (u16)~e->done;
            }
            e->pending &= (u16)mask;
            e->sent = 0;
            if (e->pending != 0 && ((e->aid & 8) || e->retry != 0)) {
                result = 1;
                if (e->retry != 0)
                    e->retry--;
                if (e->next == 0xffff)
                    list->tail = 0xffff;
                list->head = e->next;
                e->next = 0xffff;
                if (prev == 0xffff)
                    head = idx;
                else
                    ents[prev].next = idx;
                prev = idx;
            } else {
                msg = func_037dd618();
                msg[0] = 0x81;
                msg[1] = e->pending == 0 ? 0 : 15;
                msg[4] = 20;
                msg[5] = e->aid;
                msg[6] = e->f4;
                msg[7] = e->pending;
                msg[8] = e->done;
                msg[12] = e->fe;
                *(u32*)(msg + 10) = e->f14;
                *(u32*)(msg + 14) = e->f18;
                *(u32*)(msg + 16) = e->f1c;
                msg[13] = e->f10;
                a = F16(st, 0x30);
                b = F16(st, 0x32);
                msg[18] = F16(st, 0x188) == 0 ? a : b;
                msg[19] = F16(st, 0x188) == 0 ? b : a;
                func_037dd5cc(msg);
                if (e->next == 0xffff)
                    list->tail = 0xffff;
                list->head = e->next;
                e->next = 0xffff;
                if (F16(st, 0x6fa) == 0xffff)
                    F16(st, 0x6f8) = idx;
                else
                    ents[F16(st, 0x6fa)].next = idx;
                F16(st, 0x6fa) = idx;
            }
            idx = list->head;
        }
        if (prev != 0xffff) {
            ents[prev].next = ((struct List02F8F17C*)(st + 0x70c))[i].head;
            if (((struct List02F8F17C*)(st + 0x70c))[i].tail == 0xffff)
                ((struct List02F8F17C*)(st + 0x70c))[i].tail = prev;
            ((struct List02F8F17C*)(st + 0x70c))[i].head = head;
        }
    }
    F32(st, 0x734) = 0;
    func_037c57e8(st + 0x71c);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8e0ac
extern void func_037c7460(const void* src, void* dst, u32 size);
extern u16* ARM7i_Request101_02F8A250(void* req, u16 length, u16 header, u32 data);
#define PORT_SEQUENCE(st, aid, port) (((u16 (*)[8])((st) + 0x1f8))[(aid)][(port) & 7])

void ARM7I_02F8E0AC(void)
{
    u32 buf[128];
    u16 firstHeader;
    u16* header;
    int recipients;
    int prev;
    u16* link;
    struct List02F8F17C* out;
    struct List02F8F17C* list;
    struct Entry02F8F17C* ents;
    int limit;
    u32 allowed;
    int parent;
    u32 held;
    int port;
    int seq;
    int mask;
    struct Entry02F8F17C* e;
    int idx;
    int used;
    int failed;
    int first;
    u8* dst;
    u8* st;
    int left;
    u32 i;

    st = FPTR(data_02fce79c, 0x550);
    if (!F16(st, 0x182))
        return;
    firstHeader = 0;
    parent = 0;
    left = F16(st, 0x38);
    header = &firstHeader;
    dst = FPTR(st, 0x7c);
    if (F16(st, 0x80) < ((left + 31) & ~31)) {
        failed = 1;
        goto send;
    }
    if (F16(st, 0x188) >= 16) {
        failed = 1;
        goto send;
    }
    if (F16(st, 0) == 9)
        parent = 1;
    else if (F16(st, 0) != 10) {
        failed = 1;
        goto send;
    }
    used = 0;
    *header = 0;
    if (left < 0) {
        failed = 1;
        goto send;
    }
    /* Request 101 targets the parent only: pending and connected both use bit zero. */
    u32 pending = 1;
    u32 connected = 1;
    allowed = pending;
    limit = 1;
    if (parent) {
        if (F16(st, 0x7c6)) {
            limit = 0;
            allowed = connected;
        }
    } else {
        limit = 0;
    }

    held = 0;
    first = 1;
    func_037c5794(st + 0x71c);
    if (F32(st, 0x734) == 1) {
        func_037c57e8(st + 0x71c);
        failed = 1;
        goto send;
    }
    F32(st, 0x734) = 1;

    ents = (struct Entry02F8F17C*)(st + 0x2f8);
    for (i = 0; i < 4 && left > 2; ++i) {
        list = &((struct List02F8F17C*)(st + 0x70c))[i];
        out = &((struct List02F8F17C*)(st + 0x6fc))[i];
        link = &list->head;
        idx = list->head;
        prev = 0xffff;
        while (idx != 0xffff && left > 2) {
            e = &ents[idx];
            port = e->aid;
            if (held & (1u << port))
                goto next;
            held |= 1u << port;
            recipients = e->pending & allowed;
            if (limit && (recipients & ~pending))
                goto next;
            seq = (port & 8) != 0;
            mask = parent && (e->pending | 1) != 0xffff ? 1 : 0;
            if ((e->fe & 1) == 1)
                ++e->fe;
            if (e->fe + (first ? 0 : 2) + (seq ? 2 : 0) + (mask ? 2 : 0) > left)
                goto next;

            if (!first) {
                header = (u16*)dst;
                *(u16*)dst = 0;
                dst += 2;
                used += 2;
                left -= 2;
            }
            *header |= (u16)(((e->aid << 8) & 0xf00) | (((u32)e->fe >> 1) & 0xff));
            func_037c7460((void*)e->f14, dst, e->fe);
            used += e->fe;
            dst += e->fe & ~1;
            left -= e->fe;
            if (seq == 1) {
                int number;
                if (!(e->f10 & 1))
                    number = e->f10 >> 1;
                else {
                    number = PORT_SEQUENCE(st, F16(st, 0x188), e->aid);
                    PORT_SEQUENCE(st, F16(st, 0x188), e->aid) = number + 1;
                    e->f10 = number << 1;
                }
                *(u16*)dst = number & 0x7fff;
                dst += 2;
                used += 2;
                left -= 2;
            }
            if (mask == 1) {
                *header |= 0x1000;
                *(u16*)dst = e->pending;
                dst += 2;
                used += 2;
                left -= 2;
            }

            if (first == 1)
                first = 0;
            if (list->tail == idx)
                list->tail = prev;
            *link = e->next;
            e->next = 0xffff;
            if (out->tail == 0xffff)
                out->head = idx;
            else
                ents[out->tail].next = idx;
            held &= ~(1u << port);
            out->tail = idx;
            e->sent = recipients;
            idx = prev;
            if (F16(st, 0x7c8) == 1)
                goto done;
next:
            prev = idx;
            if (idx != 0xffff)
                link = &ents[idx].next;
            else
                link = &list->head;
            idx = (u16)(idx != 0xffff ? ents[idx].next : list->head);
        }
    }
done:
    func_037c57e8(st + 0x71c);
    failed = 0;
send:
    if (failed == 1)
        return;
    if (F32(st, 0x1c) == 1)
        firstHeader |= 0x8000;
    ARM7i_Request101_02F8A250(buf, used, firstHeader, F32(st, 0x7c));
}

#undef PORT_SEQUENCE
#endif

#if ARM7I_FUNCTION == 0x02f8f4c4
void ARM7I_02F8F4C4(u16 disconnected)
{
    struct Entry02F8F17C* ents;
    int i;
    struct List02F8F17C* list;
    struct Entry02F8F17C* e;
    u8* st;
    int idx;
    struct List02F8F17C* lists;
    int pass;
    u32 mask;
    u16* link;
    int prev;

    st = FPTR(data_02fce79c, 0x550);
    ents = (struct Entry02F8F17C*)(st + 0x2f8);
    mask = ~disconnected & F16(st, 0x182);
    func_037c5794(st + 0x71c);
    lists = (struct List02F8F17C*)(st + 0x70c);
    for (pass = 0; pass < 2; ++pass) {
        for (i = 0; i < 4; ++i) {
            list = &lists[i];
            link = &list->head;
            idx = list->head;
            prev = 0xffff;
            while (idx != 0xffff) {
                e = &ents[idx];
                e->pending &= (u16)mask;
                e->sent &= (u16)mask;
                if (!e->pending) {
                    u16* msg = func_037dd618();
                    u16 a, b;
                    msg[0] = 0x81;
                    msg[1] = 0;
                    msg[4] = 20;
                    msg[5] = e->aid;
                    msg[6] = e->f4;
                    msg[7] = e->pending;
                    msg[8] = e->done;
                    msg[12] = e->fe;
                    *(u32*)(msg + 10) = e->f14;
                    *(u32*)(msg + 14) = e->f18;
                    *(u32*)(msg + 16) = e->f1c;
                    msg[13] = e->f10;
                    a = F16(st, 0x30);
                    b = F16(st, 0x32);
                    msg[18] = F16(st, 0x188) == 0 ? a : b;
                    msg[19] = F16(st, 0x188) == 0 ? b : a;
                    func_037dd5cc(msg);

                    if (e->next == 0xffff)
                        list->tail = prev;
                    *link = e->next;
                    e->next = 0xffff;
                    if (F16(st, 0x6fa) == 0xffff)
                        F16(st, 0x6f8) = idx;
                    else
                        ents[F16(st, 0x6fa)].next = idx;
                    F16(st, 0x6fa) = idx;
                    idx = prev;
                }
                prev = idx;
                if (idx != 0xffff)
                    link = &ents[idx].next;
                else
                    link = &list->head;
                idx = idx != 0xffff ? ents[idx].next : list->head;
            }
        }
    }
    func_037c57e8(st + 0x71c);
}
#endif

#if ARM7I_FUNCTION == 0x02f8f6c8
void ARM7I_02F8F6C8(u16 sender, u16 header, u8* data, u16 level, u16 length, void* frame)
{
    u8* st = FPTR(data_02fce79c, 0x550);
    int remaining = length;
    int size;
    int sequence;
    u16* history;
    int first;
    u16 port;

    if (length == 0 || length > 0x204 || sender == F16(st, 0x188) || sender >= 16 || (remaining & 1))
        return;
    history = (u16*)(st + 0x1f8 + sender * 16);
    first = 1;
    while (remaining > 0) {
        u8* tail;
        u16* p;
        int hasSequence, hasMask, total;
        u8* payload;
        sequence = 0xffff;
        if (first == 1) {
            p = &header;
            first = 0;
        } else {
            p = (u16*)data;
            data += 2;
            remaining -= 2;
        }
        size = (*p & 0xff) * 2;
        if (size == 0)
            size = 0x200;
        hasMask = (*p & 0x1000) != 0;
        hasSequence = (*p & 0x800) != 0;
        total = size + (hasSequence ? 2 : 0) + (hasMask ? 2 : 0);
        remaining -= total;
        if (remaining < 0)
            return;
        port = (*p & 0xf00) >> 8;
        payload = data;
        tail = data + size;
        data += total;
        if (hasSequence == 1) {
            u16* last = &history[port & 7];
            u16 old = *last;
            sequence = *(u16*)tail;
            tail += 2;
            if (old & 1)
                *last = sequence << 1;
            else {
                sequence <<= 1;
                if ((u16)(old - sequence) < 0x100)
                    continue;
                *last = sequence;
            }
        }
        if (hasMask == 1 && !(*(u16*)tail & (1u << F16(st, 0x188))))
            continue;
        if (size > 0) {
            u16* msg = func_037dd618();
            u16 a, b;
            msg[0] = 0x82;
            msg[1] = 0;
            msg[2] = 0x15;
            msg[3] = port;
            *(void**)(msg + 4) = frame;
            *(u8**)(msg + 6) = payload;
            msg[8] = size;
            msg[9] = sender;
            msg[31] = level;
            msg[16] = F16(st, 0x188);
            msg[13] = sequence;
            a = F16(st, 0x30);
            b = F16(st, 0x32);
            msg[32] = F16(st, 0x188) == 0 ? a : b;
            msg[33] = F16(st, 0x188) == 0 ? b : a;
            func_037dd5cc(msg);
        }
    }
}
#endif
