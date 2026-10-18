typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct ClampBoundActor {
    /* 0x00 */ u8  pad00[0x32];
    /* 0x32 */ s16 pixelX;      // +0x32: world X coordinate
    /* 0x34 */ u8  pad34[2];
    /* 0x36 */ s16 pixelY;      // +0x36: world Y coordinate
    /* 0x38 */ u8  pad38[0x3C];
    /* 0x74 */ u16 targetCoord; // +0x74: boundary stop coordinate
};

extern "C" void func_020650f4(...);
extern "C" void func_02064fc0(...);

#define EXTERN_C_DECL extern "C"

// rom: 0x2064e74 func_02064e74
extern "C" void func_02064e74(ClampBoundActor* this_)
{
    func_020650f4(this_);
    u16 v = this_->targetCoord;
    if (v < this_->pixelY)
        return;
    this_->pixelY = v;
    func_02064fc0(this_);
}

// rom: 0x2064ea0 func_02064ea0
extern "C" void func_02064ea0(ClampBoundActor* this_)
{
    func_020650f4(this_);
    u16 v = this_->targetCoord;
    if (v > this_->pixelX)
        return;
    this_->pixelX = v;
    func_02064fc0(this_);
}

// rom: 0x2064ecc func_02064ecc
extern "C" void func_02064ecc(ClampBoundActor* this_)
{
    func_020650f4(this_);
    u16 v = this_->targetCoord;
    if (v > this_->pixelY)
        return;
    this_->pixelY = v;
    func_02064fc0(this_);
}

// rom: 0x2064ef8 func_02064ef8
extern "C" void func_02064ef8(ClampBoundActor* this_)
{
    func_020650f4(this_);
    u16 v = this_->targetCoord;
    if (v < this_->pixelX)
        return;
    this_->pixelX = v;
    func_02064fc0(this_);
}
