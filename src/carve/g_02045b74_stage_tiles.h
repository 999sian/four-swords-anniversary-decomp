#ifndef G_02045B74_STAGE_TILES_H
#define G_02045B74_STAGE_TILES_H
namespace StageTileData {
extern "C" unsigned char g_tiles[0x1000];
}
extern "C" void func_02015b10(...);
static inline void Stage_ClearTiles(void) { func_02015b10(0, StageTileData::g_tiles, sizeof(StageTileData::g_tiles)); }
#endif
