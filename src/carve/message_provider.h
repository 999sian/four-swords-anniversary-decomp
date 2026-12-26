#pragma once

#include "s5_Cursor.h"

class Prov {
public:
    virtual int vf0(Cursor* cursor, int id, int arg);
};

struct MsgSetup {
    unsigned int id;
    unsigned char pad004[0x20];
    unsigned int rowsOn[4];
    unsigned int rowsOff[4];
    unsigned char pad044[8];
    unsigned char decA[0x1ec];
    unsigned int tableA, countA;
    unsigned char decB[0x1ec];
    unsigned int tableB, countB;
    unsigned int slots[4];
    unsigned int limitLo, limitHi;
    int count;
};

extern "C" int func_020a2b14(const MsgSetup* self, int language, Prov* provider);
