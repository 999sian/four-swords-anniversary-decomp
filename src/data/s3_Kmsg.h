#pragma once
// KMSG text-bank reader (eu.kmsg etc., see docs/DATA_FORMATS.md) and the script interpreter that owns one.
// File layout: 0x10-byte header {'KMSG', u16 version=1, u16 0, u32 recordCount, u32 0}, then recordCount
// 0x54-byte records sorted by key: {u32 key; {u32 offset,len}[10 languages]} (offset relative to file start, 0 = absent).
struct KmsgEntry  { unsigned offset, len; };
struct KmsgRecord { unsigned key; KmsgEntry col[10]; };
struct KmsgHeader { unsigned magic; unsigned short version, zero; unsigned count, reserved; };

// Decoded record handed to callers: per language column {language id, text pointer, text length}.
struct MsgCol { unsigned lang; const char* text; unsigned len; MsgCol(); };   // MsgCol::MsgCol zeroes 3 words @0x0208f9c8
struct MsgRecord { unsigned key; MsgCol col[10]; };

struct KmsgReader {                                 // 0x10 bytes; vtable 0x0211ad2c (dtor, deleting dtor)
    KmsgHeader*  hdr;                               // +4  file image
    KmsgRecord*  recs;                              // +8  = image + 0x10
    unsigned     size;                              // +C
    KmsgReader();
    virtual ~KmsgReader();
    bool open(void* image, unsigned imageSize);
    void clear();
    bool lookup(unsigned key, MsgRecord* out);
    void decode(MsgRecord* out, const KmsgRecord* rec);
    KmsgRecord* find(unsigned key);
    void* ptr(unsigned offset);
};

struct MsgCtx { virtual void v0(); virtual void v1(); int zero; int arg; MsgCtx(int a) : zero(0), arg(a) {} };   // vtable 0x0211ed80 (stack-local)
struct MsgCmd { virtual void v0(); virtual void v1(); virtual int count(); virtual void v3(); virtual void v4(); virtual void exec(void* arg, int idx); };
struct MsgParser;                                   // 0x18 bytes, ctor 0x020a23bc dtor 0x020a23e8 parse 0x020a2430

struct KmsgInterp {                                 // 0x3c bytes, vtable 0x0211af7c (27 slots, dtor at 23/24)
    virtual ~KmsgInterp();
    KmsgReader   reader;                            // +4
    unsigned char* poolBuf;                         // +14 work pool for command objects
    unsigned     poolSize;                          // +18
    unsigned     poolUsed;                          // +1C
    MsgCmd**     cmds;                              // +20 array of command-object pointers (initially poolBuf)
    int          cmdCount;                          // +24
    int          pad28;                             // +28 (untouched here)
    MsgCtx*      ctx;                               // +2C
    unsigned     key;                               // +30
    int          lang;                              // +34
    unsigned char error;                            // +38
    KmsgInterp();
    void clear();
    bool open(void* kmsg, unsigned kmsgSize, void* work, unsigned workSize);
    bool run(unsigned key, int lang, MsgCtx* c);
    void releasePool();                             // 0x0208f32c (other slice)
    void setPool(void* buf, unsigned size);         // 0x0208e670 (other slice)
};
