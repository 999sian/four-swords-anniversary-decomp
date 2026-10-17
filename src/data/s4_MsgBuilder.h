#pragma once
// KMSG text-sink / command builder (vtable 0x0211af7c). See docs/decomp/data_s4.md.
// Cursor/encoding and pool helpers share the recovered s5_Text contracts.
#include "s5_Text.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;

struct ParserCtx;                 // Cls_0211ee28 (0x020a23bc), byte +7 = abort flag

struct KmsgReader {               // 16 bytes at MsgBuilder+4
    void* vtbl;
    const void* base; const void* data; u32 size;
    bool open(const void* image, u32 imageSize);
    const void* find(u32 id);                    // 0x0208e33c
    bool getMsg(u32 id, void* out);              // 0x0208e2a8
};

struct KmsgEntry { u32 id; Cursor text[10]; };  // decoded message: id + one TextRef per language (0x208e2dc)

// Command vtables selected by MsgBuilder (0x0211ad5c..0x0211af5c, six slots each).
struct MsgBuilder {
    virtual void begin(ParserCtx* ctx, const Cursor* msg);   // slot 0  0x208e6b4
    virtual void end(u8 a, u8 b);                             // slot 1  0x208e6bc
    virtual void text(const Cursor* t);                      // slot 2  0x208e740
    virtual void cmd03();                                     // slot 3  0x208e854
    virtual void cmd04(int a);                                // 4  0x208e8d4
    virtual void cmd05(int a);                                // 5
    virtual void cmd06();                                     // 6
    virtual void cmd07(int a);                                // 7
    virtual void cmd08();                                     // 8
    virtual void cmd09(int a);                                // 9
    virtual void cmd10(int a);                                // 10
    virtual void cmd11(int a);                                // 11 0x208ec90 (formatted number text)
    virtual void cmd12(int a);                                // 12
    virtual void cmd13(int a);                                // 13
    virtual void cmd14(int a);                                // 14 0x208ee24
    virtual void cmd15(int a, const Cursor* t, const Cursor* u);  // 15
    virtual void cmd16();                                     // 16
    virtual void cmd17();                                     // 17
    virtual void cmd18(int a);                                // 18
    virtual void cmd19(int a);                                // 19
    virtual void cmd20(const Cursor* t);                     // 20
    virtual void cmd21();                                     // 21
    virtual void cmd22();                                     // 22 0x208f29c (other slice)
    virtual ~MsgBuilder();                                    // 23/24

    KmsgReader   kmsg;       // +4
    u8*          buf;        // +0x14 arena base
    u32          bufSize;    // +0x18
    u32          used;       // +0x1c bytes carved from the arena top
    void**       objs;       // +0x20 pointer table growing from the arena bottom
    int          nobjs;      // +0x24
    ParserCtx*   ctx;        // +0x28
    void*        userCtx;    // +0x2c
    u32          msgId;      // +0x30
    int          lang;       // +0x34
    u8           error;      // +0x38


    void setBuffer(void* b, u32 size);                    // 0x208e670
    bool build(u32 id, int langIdx, void* user);          // 0x208e4e0
    bool buildFromText(const Cursor* t);                 // 0x208e5f0
    bool buildFromWstr(const u16* s);                     // 0x208e5c4
    void* alloc(unsigned n);
    void fail();
};
