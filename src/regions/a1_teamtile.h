// Helper for src/regions/a1_rules.cpp (needs a1_rules.h first).
#pragma once

// Tiles 0x176.. are the team-coloured floor tiles; true when `tile` is the one of `e`'s team.
static inline s32 Ent_IsTeamTile(const Ent* e, s32 tile) { return (u32)(tile - 0x176) == e->bits2; }
