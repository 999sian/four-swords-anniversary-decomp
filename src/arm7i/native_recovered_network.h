#ifndef ARM7I_NATIVE_RECOVERED_NETWORK_H
#define ARM7I_NATIVE_RECOVERED_NETWORK_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct NetworkElements {
    const u8 *assoc; int assoc_len;
    const u8 *unused; int unused_len;
    const u8 *beacon; int beacon_len;
};
struct ParsedNetworkElements {
    const u8 *wpa; u32 wpaLength;
    const u8 *rsn; u32 rsnLength;
    const u8 *wmm;
    const u8 *vendorA; u32 vendorALength;
    const u8 *vendorB; u32 vendorBLength;
};
struct SecurityInfo {
    u32 protocol, pairwise, group, key_management;
    u32 capabilities, pmkid_count;
    const u8 *pmkids;
    u32 field1c;
};
void ARM7I_02FA8F10(u8 *context, const struct NetworkElements *ies);
void ARM7I_02FAA95C(void);
u8 *ARM7I_02FB8558(const u8 *path);
int ARM7I_02FA4C0C(const u8 *position, u32 length, struct ParsedNetworkElements *out);
int ARM7I_02FA7360(u8 *connection, u8 *peer, u8 *policy, const void *address, u32 flag);
int ARM7I_02FBEFC0(int drive);

#endif
