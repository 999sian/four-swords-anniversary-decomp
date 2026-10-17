typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;


extern "C" void func_020650f4(...);

extern "C" void func_02064fc0(...);


// rom: 0x2064e74 func_02064e74
#define EXTERN_C_DECL extern "C"

extern "C" void func_02064e74(u8* p)
{
    func_020650f4(p);
    u16 v = *(u16*)(p + 0x74);
    if (v < *(s16*)(p + 0x36))
        return;
    *(s16*)(p + 0x36) = v;
    func_02064fc0(p);
}

// rom: 0x2064ea0 func_02064ea0
extern "C" void func_02064ea0(u8* p)
{
    func_020650f4(p);
    u16 v = *(u16*)(p + 0x74);
    if (v > *(s16*)(p + 0x32))
        return;
    *(s16*)(p + 0x32) = v;
    func_02064fc0(p);
}

// rom: 0x2064ecc func_02064ecc
extern "C" void func_02064ecc(u8* p)
{
    func_020650f4(p);
    u16 v = *(u16*)(p + 0x74);
    if (v > *(s16*)(p + 0x36))
        return;
    *(s16*)(p + 0x36) = v;
    func_02064fc0(p);
}

// rom: 0x2064ef8 func_02064ef8
extern "C" void func_02064ef8(u8* p)
{
    func_020650f4(p);
    u16 v = *(u16*)(p + 0x74);
    if (v < *(s16*)(p + 0x32))
        return;
    *(s16*)(p + 0x32) = v;
    func_02064fc0(p);
}
