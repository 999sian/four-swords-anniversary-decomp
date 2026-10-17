#pragma once
// DtLk container reader (see docs/STRING_XREFS.md). Layout: {+0 base, +4 table, +8 size, +12 valid}.
struct DatalinkReader {
    unsigned char* base;   // +0  start of the DtLk image
    struct Entry { unsigned int offset, size; };
    Entry*         table;  // +4  base + 0x10: {offset,size} pairs
    unsigned int   size;   // +8  total image size
    unsigned char  valid;  // +12 set by open() once checkHeader passes

    DatalinkReader();
    ~DatalinkReader();
    bool open(void* image, unsigned int imageSize);
    void clear();
    void* getDataBuffer(int idx);
    unsigned int getDataSize(int idx);
    static bool checkHeader(const void* image, unsigned int imageSize);
};
unsigned short crc16_x25(const unsigned char* p, unsigned int n);
