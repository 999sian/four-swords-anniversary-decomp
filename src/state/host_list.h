#pragma once
// The list of hosts a player can join (Cls_0212640C, s16_b3.cpp): Obj is the screen, Rec a host it has found.
// Obj::rec are the slots, Obj::ent points to the used ones in the order they're listed.

enum {
    HOST_SLOTS = 4,
    HOST_NAME_SIZE = 14,                    // bytes of UTF-16
    HOST_TEXTS = 2,                         // a host's texts: its name and how many players it has
    SFX_HOST_FOUND = 0x43
};

// Rec's fields
#define HOST_BSSID(host)        ((host)->id)        // MAC address
#define HOST_LAYER(host)        ((host)->pal)       // in g_layers
#define HOST_FIRST_TEXT(host)   ((host)->spr)
#define HOST_LINK_LEVEL(host)   ((host)->arg1)      // the strongest signal is listed first
#define HOST_PLAYERS(host)      ((host)->arg2)
#define HOST_IN_LAST_SCAN(host) ((host)->live)      // removed from the list otherwise
#define HOST_TIMES_SEEN(host)   ((host)->f1c)       // can be chosen after more than 8

#define gHostLayers             data_020ded24       // by slot: 0x23, 0x27, 0x29, 0x2b
#define HostLayers              PalTab

#define HostList_AddOrUpdate    _Z13func_020b0800P3ObjPhPvjhh
#define HostList_ShowHost       func_020b09f4       // (list, host, row)
#define HostList_Sort           func_020b0c38
#define isSameBssid             sameId
#define MI_CpuCopy8             func_02015d0c       // (src, dst, size)
