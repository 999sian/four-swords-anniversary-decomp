// rom: 0x020a6278 _ZN14DatalinkReader11checkHeaderEPKvj
// rom: 0x020a6304 _Z9crc16_x25PKhj
// rom: 0x020a636c _ZN14DatalinkReaderC1Ev
// rom: 0x020a6384 _ZN14DatalinkReaderD1Ev
// rom: 0x020a6398 _ZN14DatalinkReader4openEPvj
// rom: 0x020a63d8 _ZN14DatalinkReader5clearEv
// rom: 0x020a63f0 _ZN14DatalinkReader13getDataBufferEi
// rom: 0x020a6438 _ZN14DatalinkReader11getDataSizeEi
#include "DatalinkReader.h"
extern "C" void __msl_assertion_failed(const char* expr, const char* file, const char* func, int line);
extern "C" int memcmp(const void*, const void*, unsigned);
extern "C" const char s_magic_DtLk[];
extern "C" const char s_expr_validate_0[];
extern "C" const char s_file_DatalinkReader_cpp_0[];
extern "C" const char s_func_getDataBuffer[];
extern "C" const char s_expr_validate_1[];
extern "C" const char s_file_DatalinkReader_cpp_1[];
extern "C" const char s_func_getDataSize[];

bool DatalinkReader::checkHeader(const void* image, unsigned int imageSize) {
    const unsigned char* h = (const unsigned char*)image;
    if (!h) return false;
    if (memcmp(h, s_magic_DtLk, 4) != 0) return false;
    if (h[4] != 1) return false;
    if (h[5] != 1) return false;
    if (*(unsigned int*)(h + 8) != imageSize) return false;
    unsigned int count = *(unsigned short*)(h + 6);
    return *(unsigned short*)(h + 12) == crc16_x25(h + 16 + count * 8, imageSize - 16 - count * 8);
}

unsigned short crc16_x25(const unsigned char* p, unsigned int n) {
    unsigned int crc = 0xffff;
    for (unsigned int i = 0; i < n; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++) {
            if (crc & 1) crc = (crc >> 1) ^ 0x8408; else crc >>= 1;
        }
    }
    return (unsigned short)(crc ^ 0xffff);
}

// DatalinkReader::DatalinkReader() / ~DatalinkReader(). A C++ definition emits both the
// complete and base copies, but the ROM keeps only the complete ones its callers reference.
extern "C" DatalinkReader* _ZN14DatalinkReaderC1Ev(DatalinkReader* r) {
    r->base = 0; r->table = 0; r->size = 0; r->valid = 0;
    return r;
}
extern "C" DatalinkReader* _ZN14DatalinkReaderD1Ev(DatalinkReader* r) {
    r->clear();
    return r;
}

bool DatalinkReader::open(void* image, unsigned int imageSize) {
    clear();
    if (!checkHeader(image, imageSize)) return false;
    base = (unsigned char*)image;
    table = (Entry*)(base + 16);
    size = imageSize;
    valid = 1;
    return true;
}

void DatalinkReader::clear() { base = 0; table = 0; size = 0; valid = 0; }

void* DatalinkReader::getDataBuffer(int idx) {
    if (!valid) __msl_assertion_failed(s_expr_validate_0, s_file_DatalinkReader_cpp_0, s_func_getDataBuffer, 103);
    return (unsigned char*)table + table[idx].offset;
}

unsigned int DatalinkReader::getDataSize(int idx) {
    if (!valid) __msl_assertion_failed(s_expr_validate_1, s_file_DatalinkReader_cpp_1, s_func_getDataSize, 111);
    return table[idx].size;
}
