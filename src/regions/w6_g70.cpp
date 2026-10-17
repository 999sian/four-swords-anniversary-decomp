// Fresh recoveries in 0x02070000..0x02080000: actor update/state helpers on the shared entity
// layout (+0x54 parent, +0x1C control bitfield, +0x0A file slot, +0x0B variant).
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" void func_02050390(void*, int, void*, int); // 0x02050390
extern "C" void func_020859E0(void*, int); // 0x020859E0
extern "C" void func_02085F80(int);        // 0x02085F80
extern "C" void* func_0204bdb8(int); // 0x0204BDB8
extern "C" u8* func_02045eb4(void);  // 0x02045EB4
extern "C" void func_0205031c(void*, void*); // 0x0205031C
extern "C" u32 func_0204fdf0(void*, void*); // 0x0204FDF0  veneer to 0x02086078
extern "C" void func_02085980(void*); // 0x02085980
extern "C" void* func_0204BE88(void*); // 0x0204BE88
extern "C" void* func_02076858(int, int, int); // 0x02076858
extern "C" void func_0204FD40(void*); // 0x0204FD40
extern "C" void func_02076FE0(int); // 0x02076FE0
extern "C" u32 Rand32(void); // 0x0208455C
extern "C" void func_0207f31c(u8*);  // 0x0207F31C  step along +0x2B from the parent
extern "C" u8 fn_02086080(s16 x, s16 y, s16 z, s16 w); // 0x02086080  direction byte
extern "C" u8 func_02086078(void*, void*); // 0x02086078  direction toward the second entity
extern "C" u8 func_0204fdfc(void*, void*, int, int); // 0x0204FDFC  direction toward offset target
extern "C" int func_020856cc(void*, int);  // 0x020856CC
extern "C" void func_02080238(u8*);       // 0x02080238
extern "C" void* GetGlobalContext(void);  // 0x0208DA4C
bool Game_IsBusy();                       // 0x0208DE54
extern "C" void func_0207f434(u8*);        // 0x0207F434  snap to the parent
extern "C" void func_02086200(u8*, int);   // 0x02086200  turn toward a direction
void func_0207FC20(u8* e);

typedef void (*StateFn)(u8*);
extern "C" StateFn data_020dcb98[];  // 0x020DCB98  Cls_020dc918_vf02 states, by +0x14
extern "C" StateFn data_020dce2c[];  // 0x020DCE2C  Cls_020dc918_vf06 states, by +0x0A
extern "C" u8 data_020dca68[];   // 0x020DCA68
extern "C" u8 g_0212c7c8[];      // 0x0212C7C8  per-file records; byte 0 = player count
extern "C" u16 g_entTick;        // 0x0212C5BC
extern "C" u8 g_0212c504;       // 0x0212C504  local player index
extern "C" u32 g_021348c8;       // 0x021348C8
extern "C" u8 data_020dcfcc[];   // 0x020DCFCC
extern "C" s8 data_020dce24[][2]; // 0x020DCE24  (dx, dy) by parent +0x2A

struct Plr {                     // 0x94-byte per-player record
    u8 pad00[0x0C];
    u8 f0C;
    u8 pad0D[0x28 - 0x0D];
    u8* ent;                      // +0x28
    u8 pad2C[0x38 - 0x2C];
    u8 f38;
    u8 f39;
    u8 f3A;
    u8 pad3B[0x94 - 0x3B];
};
extern "C" Plr En_table[4];      // 0x0212CEB0

// The control word at +0x1C and the byte at +0x5E are bitfields: each field is inserted on
// its own (bic/orr per field, value kept in a register across the stores).
struct Ctl1C {
    u32 lo : 2;   // bits 0-1
    u32 : 4;
    u32 b6 : 2;   // bits 6-7
    u32 : 6;
    u32 mid : 2;  // bits 14-15
    u32 pal0 : 4; // bits 16-19
    u32 pal1 : 4; // bits 20-23
    u32 : 6;
    u32 hi : 2;   // bits 30-31
};
struct Byte5E {
    u8 lo : 2;
};

#define PARENT(e) (*(u8**)((e) + 0x54))
#define OWNER(e) (*(u8**)((e) + 0x64))
#define CTL(e) ((Ctl1C*)((e) + 0x1C))

// rom: 0x0207c9a8 func_0207C9A8
void func_0207C9A8(u8* e) {
    u8* source = *(u8**)(e + 0x54);
    e[0x14] = 1;
    ((Ctl1C*)(e + 0x1C))->lo = 1;
    ((Byte5E*)(e + 0x5E))->lo = 3;
    ((Ctl1C*)(e + 0x1C))->hi = ((Ctl1C*)(source + 0x1C))->hi;
    ((Ctl1C*)(e + 0x1C))->mid = ((Ctl1C*)(source + 0x1C))->mid;
    func_02050390(source, (int)e, 0, 1);
    func_020859E0(e, 0);
    func_02085F80(0x9C);
}
// rom: 0x0207ca34 func_0207CA34
void func_0207CA34(u8* e) {
    func_02050390(*(void**)(e + 0x54), (int)e, 0, 1);
    func_02085980(e);

    if ((e[0x29] & 1) != 0 && e[0x0A] == 0) {
        e[0x29] = 0;
        if (e[0x0B] == 0) {
            u8* child = (u8*)func_0204bdb8(0x0B);
            if (child != 0) {
                func_0205031c(e, child);
            }
        } else {
            u8* child = (u8*)func_0204bdb8(0x11);
            if (child != 0) {
                func_0205031c(e, child);
                *(u32*)(child + 0x54) = *(u32*)(e + 0x54);
                *(s16*)(child + 0x36) = (s16)(*(s16*)(child + 0x36) - 0x1A);
                child[0x0A] = 1;
                child[0x0B] = 1;

                u8* owner = func_02045eb4();
                child[0x2B] = func_0204fdf0(e, owner);
                child[0x17] = owner[0x0A];
                func_02085F80(0xB5);
            }
        }
    }

    if ((e[0x29] & 0x80) != 0) {
        func_0204BE88(e);
    }
}

// rom: 0x0207cb58 func_0207CB58
void func_0207CB58(u8* e) {
    e[0x14] = 1;
    CTL(e)->lo = 1;
    e[0x2E] = 2;
    *(s32*)(e + 0x34) += 1;
    *(s16*)(e + 0x3A) -= 0x1A;
    *(void**)(e + 0x48) = data_020dca68;
    ((Byte5E*)(e + 0x5E))->lo = 3;
    if (e[0x0B] != 0) {
        *(s32*)(e + 0x0C) = 0x1C0;
    } else {
        e[0x2B] = func_0204fdf0(e, En_table[Rand32() % g_0212c7c8[0]].ent);
        *(s32*)(e + 0x0C) = 0x180;
    }
    func_020859E0(e, 0);
    func_02085F80(0x9D);
}

// rom: 0x0207cc1c func_0207CC1C
void func_0207CC1C(u8* e) {
    func_0204FD40(e);
    func_02085980(e);

    *(s16*)(e + 0x3A) += 2;
    if (*(s16*)(e + 0x3A) < 0) {
        return;
    }
    *(s16*)(e + 0x3A) = 0;

    u8* child = (u8*)func_02076858(0x0F, 6, 0);
    if (child != 0) {
        func_0205031c(e, child);
        if (e[0x0B] != 0) {
            child[0x0B] = 0x40;
            func_02076FE0(0xC4);
        }
    }

    if (e[0x0B] == 0) {
        u8 start = (u8)(((Rand32() << 30) >> 29) + 1);
        u16 i = 0;
        do {
            u8* spawned = (u8*)func_0204bdb8(0x0B);
            if (spawned != 0) {
                spawned[0x0A] = 1;
                spawned[0x2B] = (u8)(start + (i << 3));
                func_0205031c(e, spawned);
            }
            i++;
        } while (i < 4);
    }

    func_0204BE88(e);
}

// rom: 0x0207db90 func_0207DB90
void func_0207DB90(u8* e) {
    if ((*(u8**)(e + 0x54))[0x14] == 4) {
        func_0204BE88(e);
        return;
    }
    func_02085980(e);
    if (e[0x23] == 6) {
        if (e[0x29] & 0x80) {
            func_0204BE88(e);
        }
        return;
    }
    if (e[0x18]-- != 0) {
        return;
    }
    if (e[0x23] == 0x0B) {
        e[0x3C] |= 0x80;
        e[0x18] = 0x78;
        func_020859E0(e, 5);
        func_02085F80(0xB6);
        return;
    }
    e[0x3C] &= 0x7F;
    func_020859E0(e, 6);
}






// rom: 0x0207de68 func_0207DE68
void func_0207DE68(u8* e) {
    func_02085980(e);
    if (e[0x15] != 0) {
        if (func_020856cc(e, 0x2000) == 0) {
            func_0204BE88(e);
        }
        return;
    }
    if (e[0x18]-- != 0) {
        if (*(s16*)(e + 0x3A) > *(s16*)(PARENT(e) + 0x3A)) {
            *(s16*)(e + 0x3A) -= 1;
        } else if (PARENT(e)[0x79] == 4 && g_021348c8 != 0) {
            e[0x15]++;
        }
        if (*(s16*)(e + 0x32) == *(s16*)(PARENT(e) + 0x32) &&
            *(s16*)(e + 0x36) == *(s16*)(PARENT(e) + 0x36) + 8) {
            e[0x2B] = func_0204fdfc(e, PARENT(e), 0, 8);
            func_0204FD40(e);
        }
    } else {
        func_0204BE88(e);
    }
}






extern "C" void func_0204c178(int, void*); // 0x0204C178
extern "C" void* func_0204bcc8(void); // 0x0204BCC8
extern "C" void* func_0204bd00(void); // 0x0204BD00
extern "C" void func_0208ae78(void*); // 0x0208AE78
extern "C" const u8 data_020dce1c[]; // 0x020DCE1C

