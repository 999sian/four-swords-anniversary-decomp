// KMSG text-bank reader and the script interpreter that owns one: 0x0208E1A4..0x0208E5C4, plus the
// interpreter's virtual-slot table at 0x0211AF7C..0x0211AFE8.
//
// Every function is defined under its dsd/arm9/symbols.txt name, in ROM order, so the object can
// replace the delinked one.  The plain members keep their Itanium names (dsd lists exactly those).
// The two classes' constructors and destructors cannot be C++ special members here: the ROM keeps
// one body per variant that is actually used (the original link dead-stripped the rest), dsd names
// them by role in the image rather than by C++ variant (the KmsgReader constructor at 0x0208E1A4 is
// "_ZN10KmsgReaderD1Ev", and the destructor at 0x0208E1C4 that the reader vtable slot 0x0211AD2C
// points at is "_ZN10KmsgReaderC2Ev"), and the KmsgInterp vtable is split across two units (its
// 8-byte header ends the previous one).  So they are written as C-linkage functions under those
// names that store the vtable slot pointer explicitly, and the slot table is plain data.
//
// rom: 0x0208e1a4 _ZN10KmsgReaderD1Ev    KmsgReader::KmsgReader()
// rom: 0x0208e1c4 _ZN10KmsgReaderC2Ev    KmsgReader::~KmsgReader() (vtable 0x0211ad2c slot 0; KmsgInterp dtors)
// rom: 0x0208e1e4 _ZN10KmsgReaderD0Ev    KmsgReader deleting destructor
// rom: 0x0208e20c _ZN10KmsgReader4openEPvj
// rom: 0x0208e294 _ZN10KmsgReader5clearEv
// rom: 0x0208e2a8 _ZN10KmsgReader6lookupEjP9MsgRecord
// rom: 0x0208e2dc _ZN10KmsgReader6decodeEP9MsgRecordPK10KmsgRecord
// rom: 0x0208e33c _ZN10KmsgReader4findEj (dsd func_0208e33c; only called from this unit)
// rom: 0x0208e3a0 _ZN10KmsgReader3ptrEj
// rom: 0x0208e3b4 _ZN10KmsgInterpC2Ev    KmsgInterp::KmsgInterp()
// rom: 0x0208e3f8 _ZN10KmsgInterpD1Ev    KmsgInterp::~KmsgInterp()
// rom: 0x0208e420 _ZN10KmsgInterpD0Ev    KmsgInterp deleting destructor
// rom: 0x0208e450 _ZN10KmsgInterp4openEPvjS0_j
// rom: 0x0208e49c _ZN10KmsgInterp5clearEv
// rom: 0x0208e4e0 _ZN10KmsgInterp3runEjiP6MsgCtx
#include "s3_Kmsg.h"
#pragma dont_inline on

// ---- callees outside this unit, under their dsd symbol names ----
unsigned getEncoding(int i);                        // 0x0208fc14: language-id table[10] @0x0211b050, else 0
extern "C" void operator_delete_array(void* p);    // 0x0200c748
extern "C" void reset(KmsgInterp* t);              // 0x0208f32c KmsgInterp::releasePool
extern "C" void func_0208e670(KmsgInterp* t, void* buf, unsigned size);  // 0x0208e670 KmsgInterp::setPool
extern "C" void _ZN6CursorC2Ev(void* col);          // 0x0208f9c8 MsgCol::MsgCol: zeroes the 3 words

struct MsgParser { char d[0x18]; };                 // 0x18-byte script parser, stack-local in run()
extern "C" void Cls_0211ee28__ct(MsgParser* p);     // 0x020a23bc MsgParser::MsgParser
extern "C" void Cls_0211ee28__dt1(MsgParser* p);    // 0x020a23e8 MsgParser::~MsgParser
extern "C" bool func_020a2430(MsgParser* p, MsgCol* col, KmsgInterp* t);  // 0x020a2430 MsgParser::parse

// MsgRecord as run() lays it out on the stack; its columns are constructed one by one below.
struct RunCol { unsigned lang; const char* text; unsigned len; };
struct RunRecord { unsigned key; RunCol col[10]; };

// ---- vtables: the slot arrays the vptr points at ----
extern "C" void* data_0211ad2c[];                   // KmsgReader (dtor, deleting dtor), another unit
extern "C" void* data_0211af7c[];                   // KmsgInterp, defined at the end of this file

extern "C" KmsgReader* _ZN10KmsgReaderD1Ev(KmsgReader* r);
extern "C" KmsgReader* _ZN10KmsgReaderC2Ev(KmsgReader* r);
extern "C" KmsgReader* _ZN10KmsgReaderD0Ev(KmsgReader* r);
extern "C" KmsgInterp* _ZN10KmsgInterpC2Ev(KmsgInterp* t);
extern "C" KmsgInterp* _ZN10KmsgInterpD1Ev(KmsgInterp* t);
extern "C" KmsgInterp* _ZN10KmsgInterpD0Ev(KmsgInterp* t);

// KmsgReader::KmsgReader()
extern "C" KmsgReader* _ZN10KmsgReaderD1Ev(KmsgReader* r) {
    *(void***)r = data_0211ad2c;
    r->clear();
    return r;
}

// KmsgReader::~KmsgReader()
extern "C" KmsgReader* _ZN10KmsgReaderC2Ev(KmsgReader* r) {
    *(void***)r = data_0211ad2c;
    r->clear();
    return r;
}

// KmsgReader deleting destructor
extern "C" KmsgReader* _ZN10KmsgReaderD0Ev(KmsgReader* r) {
    *(void***)r = data_0211ad2c;
    r->clear();
    operator_delete_array(r);
    return r;
}

bool KmsgReader::open(void* image, unsigned imageSize) {
    clear();
    if (!image || imageSize < 0x10) return false;
    hdr = (KmsgHeader*)image;
    recs = (KmsgRecord*)((unsigned char*)image + 0x10);
    size = imageSize;
    if (hdr->magic != 0x47534d4b) {                 // "KMSG"
        clear();
        return false;
    }
    if (hdr->version == 1 && hdr->zero == 0) return true;
    clear();
    return false;
}

void KmsgReader::clear() { hdr = 0; recs = 0; size = 0; }

bool KmsgReader::lookup(unsigned key, MsgRecord* out) {
    KmsgRecord* r = find(key);
    if (!r || !out) return false;
    decode(out, r);
    return true;
}

void KmsgReader::decode(MsgRecord* out, const KmsgRecord* rec) {
    out->key = rec->key;
    for (int i = 0; i < 10; i++) {
        out->col[i].lang = getEncoding(i);
        out->col[i].text = (const char*)ptr(rec->col[i].offset);
        out->col[i].len = rec->col[i].len;
    }
}

KmsgRecord* KmsgReader::find(unsigned key) {
    int lo = 0;
    int hi = (int)hdr->count - 1;
    int mid = (lo + hi) / 2;
    if (hi >= 0) {
        KmsgRecord* base = recs;
        do {
            if (key == base[mid].key)
                return (KmsgRecord*)((unsigned char*)*(KmsgRecord* volatile*)&recs + mid * 0x54);
            if (key < base[mid].key)
                hi = mid - 1;
            else
                lo = mid + 1;
            mid = (lo + hi) / 2;
        } while (lo <= hi);
    }
    return 0;
}

void* KmsgReader::ptr(unsigned offset) {
    if (offset == 0) return 0;
    return (unsigned char*)hdr + offset;
}

// KmsgInterp::KmsgInterp()
extern "C" KmsgInterp* _ZN10KmsgInterpC2Ev(KmsgInterp* t) {
    *(void***)t = data_0211af7c;
    _ZN10KmsgReaderD1Ev(&t->reader);
    t->poolBuf = 0; t->poolSize = 0; t->poolUsed = 0; t->cmds = 0; t->cmdCount = 0;
    t->clear();
    return t;
}

// KmsgInterp::~KmsgInterp()
extern "C" KmsgInterp* _ZN10KmsgInterpD1Ev(KmsgInterp* t) {
    *(void***)t = data_0211af7c;
    t->clear();
    _ZN10KmsgReaderC2Ev(&t->reader);
    return t;
}

// KmsgInterp deleting destructor
extern "C" KmsgInterp* _ZN10KmsgInterpD0Ev(KmsgInterp* t) {
    *(void***)t = data_0211af7c;
    t->clear();
    _ZN10KmsgReaderC2Ev(&t->reader);
    operator_delete_array(t);
    return t;
}

bool KmsgInterp::open(void* kmsg, unsigned kmsgSize, void* work, unsigned workSize) {
    clear();
    if (!reader.open(kmsg, kmsgSize)) return false;
    func_0208e670(this, work, workSize);
    return true;
}

void KmsgInterp::clear() {
    reset(this);
    reader.clear();
    poolBuf = 0; poolSize = 0; poolUsed = 0; cmds = 0; cmdCount = 0;
    ctx = 0; key = 0; lang = -1; error = 0;
}

#pragma dont_inline off
bool KmsgInterp::run(unsigned k, int l, MsgCtx* c) {
    reset(this);
    RunRecord rec;
    RunCol* it = rec.col;
    do {
        _ZN6CursorC2Ev(it);
        it++;
    } while (it < rec.col + 10);
    if (!reader.lookup(k, (MsgRecord*)&rec)) return false;
    RunCol* col = &rec.col[l];
    if (!col->text) return false;
    key = k; lang = l; ctx = c;
    MsgParser p;
    Cls_0211ee28__ct(&p);
    bool ok = func_020a2430(&p, (MsgCol*)col, this);
    ctx = 0;
    if (!ok) {
        Cls_0211ee28__dt1(&p);
        return false;
    }
    bool r = error == 0;
    Cls_0211ee28__dt1(&p);
    return r;
}

// ---- the KmsgInterp vtable slots (its 8-byte header ends the previous unit): 23 script-command
// handlers, then the destructor pair; the two zero words are the next vtable's header ----
extern "C" void Cls_0211af74_vf00();
extern "C" void Cls_0211ad54__ct();
extern "C" void Cls_0211ad74__ct();
extern "C" void Cls_0211ae14__ct();
extern "C" void Cls_0211ad94__ct();
extern "C" void Cls_0211adb4__ct();
extern "C" void Cls_0211add4__ct();
extern "C" void Cls_0211adf4__ct();
extern "C" void Cls_0211ad34__ct();
extern "C" void Cls_0211ae34__ct();
extern "C" void Cls_0211ae54__ct();
extern "C" void Cls_0211af74_vf11();
extern "C" void Cls_0211ae74__ct();
extern "C" void Cls_0211ae94__ct();
extern "C" void Cls_0211af74_vf14();
extern "C" void Cls_0211af74_vf15();
extern "C" void Cls_0211aeb4__ct();
extern "C" void Cls_0211aed4__ct();
extern "C" void Cls_0211aef4__ct();
extern "C" void Cls_0211af14__ct();
extern "C" void Cls_0211af34__ct();
extern "C" void Cls_0211af54__ct();
extern "C" void _ZN4Pool7setFlagEv();

extern "C" void* data_0211af7c[27] = {
    (void*)Cls_0211af74_vf00,
    (void*)Cls_0211ad54__ct,
    (void*)Cls_0211ad74__ct,
    (void*)Cls_0211ae14__ct,
    (void*)Cls_0211ad94__ct,
    (void*)Cls_0211adb4__ct,
    (void*)Cls_0211add4__ct,
    (void*)Cls_0211adf4__ct,
    (void*)Cls_0211ad34__ct,
    (void*)Cls_0211ae34__ct,
    (void*)Cls_0211ae54__ct,
    (void*)Cls_0211af74_vf11,
    (void*)Cls_0211ae74__ct,
    (void*)Cls_0211ae94__ct,
    (void*)Cls_0211af74_vf14,
    (void*)Cls_0211af74_vf15,
    (void*)Cls_0211aeb4__ct,
    (void*)Cls_0211aed4__ct,
    (void*)Cls_0211aef4__ct,
    (void*)Cls_0211af14__ct,
    (void*)Cls_0211af34__ct,
    (void*)Cls_0211af54__ct,
    (void*)_ZN4Pool7setFlagEv,
    (void*)_ZN10KmsgInterpD1Ev,
    (void*)_ZN10KmsgInterpD0Ev,
    0,
    0,
};
