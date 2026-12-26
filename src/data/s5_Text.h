// Text/encoding helpers recovered from 0x0208f29c..0x0208ffec (see docs/decomp/data_s5.md).
#pragma once
#include "s5_Values.h"

// Character encoding object: 4 vtable slots (0x0211b010 = UTF-32 flavour). Instances live in bss (0x021770ac..0x021770b8).
struct Encoding {
    virtual int decode(const void* p, int n, int* consumed) = 0;   // slot0: returns char, *consumed = bytes used (0 = end)
    virtual int countChars(const void* p, int n);                  // slot1 (0x0208fb94, shared)
    virtual int encode(void* dst, int room, int ch) = 0;           // slot2
    virtual int bytesToChars(const void* p, int bytes) = 0;        // slot3
};
struct Utf32Encoding : Encoding {
    int decode(const void* p, int n, int* consumed);
    int encode(void* dst, int room, int ch);
    int bytesToChars(const void* p, int bytes);
};

#include "s5_Cursor.h"

// Cursor-valued node (ROM vtable header 0x0211af34, slots at 0x0211af3c).
struct Cls_0211af34 : Value {
    Cursor cur;
    Cls_0211af34() { cur.enc = 0; cur.ptr = 0; cur.len = 0; }
    void vf00();
    Value* vf01();
    int vf02();
    int vf03();
    int vf04(Cursor*);
    int vf05(Visitor* v, int n);
};

// Arena allocated from the top down; Value objects are recorded from the bottom.
struct Chunk { int tag; void* data; int size; };
struct Pool {
    char pad0[20];
    char* base;      // 20
    unsigned cap;    // 24
    unsigned used;   // 28
    Value** objs;    // 32
    int count;       // 36
    char pad1[16];
    char flag;       // 56
    void setFlag();
};

extern "C" int copyText(Pool*, Chunk* out, const Chunk* req);
extern "C" void reset(Pool*);

Encoding* getEncoding(int lang);
Encoding* getUtf16Encoding();
Encoding* getUtf32Encoding();
int toFullwidth(int c);
int encodeFullwidth(char* dst, int n, Encoding* enc, const Cursor* c);
int formatInt(char* dst, int n, Encoding* enc, int lang, int value);
int isPlural(int lang, int n);
int thousandsSeparator(int lang, int n);
int digitGroupSize(int lang, int n);

// Value node holding a string cursor plus a character count (vtable 0x0211ad74).
struct Cls_0211ad74 : Value {
    Cursor cur;   // 4
    int count;    // 16
    Cls_0211ad74() { cur.enc = 0; cur.ptr = 0; cur.len = 0; count = 0; }
    void vf00();
    Value* vf01();
    int vf02();
    int vf03();
    int vf04(Cursor* out);
    int vf05(Visitor* v, int n);
};
