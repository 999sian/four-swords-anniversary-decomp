// rom: 0x02090708 _ZN10WmBssEntry7isValidEv
// rom: 0x020907a0 _ZN10WmBssEntry7getNumAEv
// rom: 0x020907d8 _ZN10WmBssEntry7getNumBEv
// rom: 0x02090810 _ZN10WmBssEntry11getUserSizeEv
// rom: 0x0209083c _ZN10WmBssEntry11getUserDataEv
// rom: 0x02090868 _ZN10WmBssEntry3setEPK9WmBssDescj
// rom: 0x0209096c _ZN10WmBssEntry5clearEv
// rom: 0x0209099c _ZN10WmBssEntry4tickEv
#include "s6_WmBeacon.h"
extern "C" void MI_CpuFill8(void*, unsigned, unsigned); // 0x02015b94

inline bool WmBssEntry::a() {
    unsigned len = bss.gameInfoLength;
    if (len >= 16 && len <= 128 && len == bss.gameInfo.userGameInfoLength + 16 && bss.gameInfo.magicNumber == 1) return true;
    return false;
}

inline bool WmBssEntry::b() {
    bool ok = false;
    unsigned len = bss.gameInfoLength;
    if (a()) {
        if (bss.length == (len + 65) >> 1) ok = true;
    }
    return ok;
}

bool WmBssEntry::isValid() {
    if (empty || !b()) return false;
    if (bss.gameInfo.userGameInfoLength >= 8) {
        if (*(unsigned*)bss.gameInfo.userGameInfo == 0x464e4b) return true;
    }
    return false;
}

unsigned short WmBssEntry::getNumA() {
    if (bss.gameInfo.userGameInfoLength >= 8 && isValid()) return *(unsigned short*)(bss.gameInfo.userGameInfo + 4) + 1;
    return 0;
}

unsigned short WmBssEntry::getNumB() {
    if (bss.gameInfo.userGameInfoLength >= 8 && *(unsigned*)bss.gameInfo.userGameInfo == 0x464e4b) return *(unsigned short*)(bss.gameInfo.userGameInfo + 6) + 1;
    return 0;
}

unsigned WmBssEntry::getUserSize() {
    unsigned n = bss.gameInfo.userGameInfoLength;
    if (n >= 8 && *(unsigned*)bss.gameInfo.userGameInfo == 0x464e4b) return n - 8;
    return n;
}

const void* WmBssEntry::getUserData() {
    if (bss.gameInfo.userGameInfoLength >= 8 && *(unsigned*)bss.gameInfo.userGameInfo == 0x464e4b) return bss.gameInfo.userGameInfo + 8;
    return bss.gameInfo.userGameInfo;
}

void WmBssEntry::set(const WmBssDesc* src, unsigned int o) {
    clear();
    bss = *src;
    owner = o;
    ttl = 180;
    empty = 0;
}

void WmBssEntry::clear() {
    empty = 1;
    MI_CpuFill8(&bss, 0, sizeof(bss));
    owner = 0;
    ttl = 0;
}

void WmBssEntry::tick() {
    if (empty) return;
    if (--ttl > 0) return;
    clear();
}
