#pragma once
// Wi-Fi beacon scan-result list (vtable-less 208-byte entries, 16 of them inside WmManager at +0xd04).
// WMBssDesc is the NitroSDK layout (192 bytes); "KNF\0" is the Four Swords user-game-info magic.
struct WmGameInfo {
    unsigned short magicNumber;         // bss+64
    unsigned char  ver, platform;
    unsigned int   ggid;
    unsigned short tgid;
    unsigned char  userGameInfoLength;  // bss+74
    unsigned char  attribute;
    unsigned short parentMaxSize, childMaxSize;
    unsigned char  userGameInfo[112];   // bss+80: 'K','N','F',0, u16 a (+84), u16 b (+86), payload (+88)
};
struct WmBssDesc {
    unsigned short length, rssi;
    unsigned char  bssid[6];
    unsigned short ssidLength;
    unsigned char  ssid[32];
    unsigned short capaInfo;
    unsigned short rateBasic, rateSupport;
    unsigned short beaconPeriod, dtimPeriod, channel, cfpPeriod, cfpMaxDuration;
    unsigned short gameInfoLength;      // bss+60
    unsigned short otherElementCount;
    WmGameInfo     gameInfo;
};
struct WmBssEntry {
    unsigned int unk0;                  // +0
    WmBssDesc    bss;                   // +4
    unsigned char empty;                // +196 1 = slot free
    unsigned int  owner;                // +200 set() arg
    int           ttl;                  // +204 ticks left (reset to 180 by set())
    bool isValid();                     // 0x02090708 (a() and b() are inlined there)
    bool a();                           // game-info length/magic sane
    bool b();                           // a() and bss.length agrees with gameInfoLength
    unsigned short getNumA();           // 0x020907a0
    unsigned short getNumB();           // 0x020907d8
    unsigned       getUserSize();       // 0x02090810
    const void*    getUserData();       // 0x0209083c
    void set(const WmBssDesc* src, unsigned int owner);  // 0x02090868
    void clear();                       // 0x0209096c
    void tick();                        // 0x0209099c
};
