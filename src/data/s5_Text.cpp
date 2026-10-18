// rom: 0x0208f9c8 _ZN6CursorC2Ev
// rom: 0x0208f9dc _ZN6CursorC2EPKt
// rom: 0x0208fa0c _ZN6Cursor3setEP8EncodingPKci
// rom: 0x0208fa14 _ZN6Cursor4peekEPi
// rom: 0x0208fa54 _ZN6Cursor4nextEPi
// rom: 0x0208fac0 _ZN6Cursor5countEv
// rom: 0x0208faf4 _ZN6Cursor8encodeToEPciP8Encoding
// rom: 0x0208fb94 _ZN8Encoding10countCharsEPKvi
// rom: 0x0208fc14 _Z11getEncodingi
// rom: 0x0208fc6c _Z16getUtf16Encodingv
// rom: 0x0208fc78 _Z16getUtf32Encodingv
// rom: 0x0208fc84 _Z11toFullwidthi
// rom: 0x0208fca8 _Z15encodeFullwidthPciP8EncodingP6Cursor
// rom: 0x0208fd50 _Z9formatIntPciP8Encodingii
// rom: 0x0208fea4 _Z8isPluralii
// rom: 0x0208ff18 _Z18thousandsSeparatorii
// rom: 0x0208ffb4 _Z14digitGroupSizeii
// rom: 0x0208ffbc _ZN13Utf32Encoding6encodeEPvii
// rom: 0x0208ffdc _ZN13Utf32Encoding12bytesToCharsEPKvi
#define EXTERN_C_DECL extern "C"

#include "s5_Text.h"

struct CursorSnapshot {Encoding* enc;const char* ptr;int len;};
extern "C" int _Z18thousandsSeparatorii(int,int);

extern "C" int _Z14digitGroupSizeii(int,int);

extern "C" void a5_alloc(...);
extern "C" Encoding* _Z16getUtf32Encodingv();

extern "C" int _Z15encodeFullwidthPciP8EncodingP6Cursor(char*,int,Encoding*,Cursor*);

extern "C" void _ZN6Cursor4nextEPi(...);
extern "C" void _Z11toFullwidthi(...);
extern "C" int _ZN6Cursor8encodeToEPciP8Encoding(Cursor*,char*,int,Encoding*);
extern "C" int wcslen16(const unsigned short*); // 0x0200a3ac

extern Utf32Encoding g_encUtf16;  // 0x021770b4 (really a UTF-16 codec; concrete class not in this slice)
extern Utf32Encoding g_encUtf32;  // 0x021770b8
extern Utf32Encoding g_encByte;   // 0x021770ac

// mwcc emits C1+C2 copies of a C++ constructor; the ROM keeps one of each (the other was
// dead-stripped), so both are written under their Itanium C2 names.
extern "C" Cursor* _ZN6CursorC2Ev(Cursor* self) { self->enc = 0; self->ptr = 0; self->len = 0; return self; }
extern "C" Cursor* _ZN6CursorC2EPKt(Cursor* self, const unsigned short* s) {
    self->enc = &g_encUtf16; self->ptr = (const char*)s; self->len = wcslen16(s) * 2; return self;
}
void Cursor::set(Encoding* e, const char* p, int n) { enc = e; ptr = p; len = n; }

int Cursor::peek(int* consumed) {
    int tmp;
    if (!ptr || !enc) return 0;
    if (!consumed) consumed = &tmp;
    return enc->decode(ptr, len, consumed);
}

int Cursor::next(int* consumed) {
    int tmp;
    if (!ptr || !enc) return 0;
    if (!consumed) consumed = &tmp;
    int ch = enc->decode(ptr, len, consumed);
    if (!*consumed) return 0;
    ptr += *consumed;
    len -= *consumed;
    return ch;
}

int Cursor::count() {
    if (!ptr || !enc) return 0;
    return enc->countChars(ptr, len);
}

// rom: 0x0208faf4 _ZN6Cursor8encodeToEPciP8Encoding
asm int Cursor::encodeTo(char* dst, int n, Encoding* out)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0xc
    movs r4, r3
    mov r5, r2
    ldrne r2, [r0, #4]
    mov r6, r1
    cmpne r2, #0
    ldrne r1, [r0]
    cmpne r1, #0
    addeq sp, sp, #0xc
    moveq r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, pc}
    ldr r1, [r0]
    ldr r0, [r0, #8]
    mov sb, #0
    str r1, [sp]
    str r2, [sp, #4]
    str r0, [sp, #8]
    add r8, sp, #0
    mov r7, sb
_L208fb44:
    mov r0, r8
    mov r1, r7
    bl _ZN6Cursor4nextEPi
    mov r3, r0
    mov r0, r4
    ldr ip, [r0]
    mov r1, r6
    mov r2, r5
    ldr ip, [ip, #8]
    blx ip
    cmp r0, #0
    beq _L208fb88
    cmp r6, #0
    addne r6, r6, r0
    subne r5, r5, r0
    add sb, sb, r0
    b _L208fb44
_L208fb88:
    mov r0, sb
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, sb, pc}
}

// Encoding's key function: written under its Itanium name so that this object does not emit the
// Encoding vtable (the ROM keeps it outside this unit).
extern "C" int _ZN8Encoding10countCharsEPKvi(Encoding* self, const void* p, int n) {
    int used;
    if (!p) return 0;
    int cnt = 0;
    while (self->decode(p, n, &used)) {
        p = (const char*)p + used;
        n -= used;
        cnt++;
    }
    return cnt;
}

Encoding* getEncoding(int i) {
    Encoding* tbl[10] = { &g_encUtf16, &g_encByte, &g_encByte, &g_encByte, &g_encByte,
                          &g_encByte, &g_encByte, &g_encByte, &g_encByte, &g_encByte };
    if (i < 0 || i >= 10) return 0;
    return tbl[i];
}
Encoding* getUtf16Encoding() { return &g_encUtf16; }
Encoding* getUtf32Encoding() { return &g_encUtf32; }

extern const unsigned short g_fullwidthTbl[]; // 0x020dd9d4, indexed by c-32
int toFullwidth(int c) {
    if (c >= 127) return c;
    if (c >= 32) c = g_fullwidthTbl[c - 32];
    return c;
}

// rom: 0x0208fca8 _Z15encodeFullwidthPciP8EncodingP6Cursor
asm int encodeFullwidth(char* dst, int n, Encoding* enc, Cursor* c)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0xc
    movs r4, r2
    cmpne r3, #0
    ldrne r2, [r3, #4]
    mov r6, r0
    cmpne r2, #0
    ldrne r0, [r3]
    mov r5, r1
    cmpne r0, #0
    addeq sp, sp, #0xc
    moveq r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, pc}
    ldr r1, [r3]
    ldr r0, [r3, #8]
    mov sb, #0
    str r1, [sp]
    str r2, [sp, #4]
    str r0, [sp, #8]
    add r8, sp, #0
    mov r7, sb
_L208fcfc:
    mov r0, r8
    mov r1, r7
    bl _ZN6Cursor4nextEPi
    bl _Z11toFullwidthi
    mov r3, r0
    mov r0, r4
    mov r1, r6
    mov r2, r5
    ldr ip, [r0]
    ldr ip, [ip, #8]
    blx ip
    cmp r0, #0
    beq _L208fd44
    cmp r6, #0
    addne r6, r6, r0
    subne r5, r5, r0
    add sb, sb, r0
    b _L208fcfc
_L208fd44:
    mov r0, sb
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, sb, pc}
}

// Advance a byte cursor by four to store each typed32-bit codepoint. This also
// preserves mwcc register allocation; an int* cursor rotates four live registers.
int formatInt(char* dst,int n,Encoding* enc,int lang,int value)
{

    int negative=value<0;
    if(negative)value*=-1;
    int buffer[32];
    char* digit=(char*)(buffer+31);
    int separator=_Z18thousandsSeparatorii(lang,value);
    int grouping=_Z14digitGroupSizeii(lang,value);
    if(value==0){*(int*)digit='0';digit-=4;}
    else {
        int count=0;
        while(value>0) {
            if(count%grouping==0 && count!=0 && separator!=0){*(int*)digit=separator;digit-=4;}
            *(int*)digit=value%10+'0';digit-=4;
            value/=10;
            ++count;
        }
        if(negative){*(int*)digit='-';digit-=4;}
    }
    CursorSnapshot cursor;
    _ZN6CursorC2Ev((Cursor*)&cursor);
    cursor.enc=_Z16getUtf32Encodingv();
    cursor.ptr=(const char*)(digit+4);
    cursor.len=(const char*)(buffer+32)-cursor.ptr;
    if(lang==0)return _Z15encodeFullwidthPciP8EncodingP6Cursor(dst,n,enc,(Cursor*)&cursor);
    return _ZN6Cursor8encodeToEPciP8Encoding((Cursor*)&cursor,dst,n,enc);

}

int isPlural(int lang, int n) {
    switch (lang) {
    case 0: return 0;
    case 1: case 2: case 3: case 6: case 7: case 8: case 9:
        if (n == 1 || n == -1) return 0;
        return 1;
    case 4: case 5:
        if (n >= -1 && n <= 1) return 0;
        return 1;
    }
    return 0;
}

int thousandsSeparator(int lang, int n) {
    switch (lang) {
    case 0: return 0;
    case 1: case 2: return ',';
    case 3: return ' ';
    case 4: case 5: return ' ';
    case 6: case 7: return n < 10000 ? 0 : ' ';
    case 8: return n < 10000 ? 0 : '.';
    case 9: return n < 10000 ? 0 : ' ';
    }
    return 0;
}

int digitGroupSize(int, int) { return 3; }

int Utf32Encoding::encode(void* dst, int room, int ch) {
    if (!dst) return 0;
    if ((unsigned)room < 4) return 0;
    *(int*)dst = ch;
    return 1;
}

int Utf32Encoding::bytesToChars(const void* p, int bytes) {
    int r = 0;
    if (p) r = (unsigned)bytes >> 2;
    return r;
}
