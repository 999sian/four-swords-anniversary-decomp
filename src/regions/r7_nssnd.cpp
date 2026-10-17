// Slice R7, NNS_SndArc accessors, 0x020c05c4-0x020c0844.  See r7_nssnd.h for the layouts.
#include "r7_nssnd.h"

NNS_SND_ARC* g_sndArc;   // 0x021848b0

// rom: 0x020c05c4 NNS_SndArcSetCurrent
NNS_SND_ARC* NNS_SndArcSetCurrent(NNS_SND_ARC* arc)
{
    NNS_SND_ARC* old = g_sndArc;
    g_sndArc = arc;
    return old;
}

// rom: 0x020c05dc NNS_SndArcGetCurrent
NNS_SND_ARC* NNS_SndArcGetCurrent(void)
{
    return g_sndArc;
}

// The six record accessors.  Each loads its own sub-table slot from the arc+0x98 directory,
// adds it to the directory to reach the table, bounds-checks the index against the table's
// own count, and then resolves entry[i] the same way the slot was resolved.  They are written
// out six times rather than through a helper because the ROM has six separate bodies, each
// with its own literal pool.

// rom: 0x020c05ec NNS_SndArcGetSeqInfo
u8* NNS_SndArcGetSeqInfo(s32 index)
{
    NNS_SND_ARC* arc = g_sndArc;
    u8* dir = arc->dir;
    u32 slot = *(u32*)(dir + SND_DIR_SEQ);
    u8* table = dir;
    if (slot == 0) table = 0; else table = table + slot;
    u32 entry;
    if (!table) return 0;
    if (index < 0) return 0;
    if (index >= *(u32*)table) return 0;
    entry = *(u32*)(table + 4 + index * 4);
    u8* res = arc->dir;
    if (entry == 0) res = 0; else res = res + entry;
    return res;
}

// rom: 0x020c0650 NNS_SndArcGetSeqArcInfo
u8* NNS_SndArcGetSeqArcInfo(s32 index)
{
    NNS_SND_ARC* arc = g_sndArc;
    u8* dir = arc->dir;
    u32 slot = *(u32*)(dir + SND_DIR_SEQARC);
    u8* table = dir;
    if (slot == 0) table = 0; else table = table + slot;
    u32 entry;
    if (!table) return 0;
    if (index < 0) return 0;
    if (index >= *(u32*)table) return 0;
    entry = *(u32*)(table + 4 + index * 4);
    u8* res = arc->dir;
    if (entry == 0) res = 0; else res = res + entry;
    return res;
}

// rom: 0x020c06b4 NNS_SndArcGetBankInfo
u8* NNS_SndArcGetBankInfo(s32 index)
{
    NNS_SND_ARC* arc = g_sndArc;
    u8* dir = arc->dir;
    u32 slot = *(u32*)(dir + SND_DIR_BANK);
    u8* table = dir;
    if (slot == 0) table = 0; else table = table + slot;
    u32 entry;
    if (!table) return 0;
    if (index < 0) return 0;
    if (index >= *(u32*)table) return 0;
    entry = *(u32*)(table + 4 + index * 4);
    u8* res = arc->dir;
    if (entry == 0) res = 0; else res = res + entry;
    return res;
}

// rom: 0x020c0718 NNS_SndArcGetWaveArcInfo
u8* NNS_SndArcGetWaveArcInfo(s32 index)
{
    NNS_SND_ARC* arc = g_sndArc;
    u8* dir = arc->dir;
    u32 slot = *(u32*)(dir + SND_DIR_WAVE);
    u8* table = dir;
    if (slot == 0) table = 0; else table = table + slot;
    u32 entry;
    if (!table) return 0;
    if (index < 0) return 0;
    if (index >= *(u32*)table) return 0;
    entry = *(u32*)(table + 4 + index * 4);
    u8* res = arc->dir;
    if (entry == 0) res = 0; else res = res + entry;
    return res;
}

// rom: 0x020c077c NNS_SndArcGetPlayerInfo
u8* NNS_SndArcGetPlayerInfo(s32 index)
{
    NNS_SND_ARC* arc = g_sndArc;
    u8* dir = arc->dir;
    u32 slot = *(u32*)(dir + SND_DIR_PLAYER);
    u8* table = dir;
    if (slot == 0) table = 0; else table = table + slot;
    u32 entry;
    if (!table) return 0;
    if (index < 0) return 0;
    if (index >= *(u32*)table) return 0;
    entry = *(u32*)(table + 4 + index * 4);
    u8* res = arc->dir;
    if (entry == 0) res = 0; else res = res + entry;
    return res;
}

// rom: 0x020c07e0 NNS_SndArcGetGroupInfo
u8* NNS_SndArcGetGroupInfo(s32 index)
{
    NNS_SND_ARC* arc = g_sndArc;
    u8* dir = arc->dir;
    u32 slot = *(u32*)(dir + SND_DIR_GROUP);
    u8* table = dir;
    if (slot == 0) table = 0; else table = table + slot;
    u32 entry;
    if (!table) return 0;
    if (index < 0) return 0;
    if (index >= *(u32*)table) return 0;
    entry = *(u32*)(table + 4 + index * 4);
    u8* res = arc->dir;
    if (entry == 0) res = 0; else res = res + entry;
    return res;
}

// rom: 0x020c0844 NNS_SndArcGetFirstSymbol
u8* NNS_SndArcGetFirstSymbol(void)
{
    NNS_SND_ARC* arc = g_sndArc;
    u8* dir = arc->dir;
    u32 slot = *(u32*)(dir + SND_DIR_SEQ);
    u8* table = dir;
    if (slot == 0) table = 0; else table = table + slot;
    if (!table) return 0;
    return *(u8**)table;
}
