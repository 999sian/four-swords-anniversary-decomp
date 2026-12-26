#pragma once
#include "a5_item_oam.h"
// The item sprite tables as typed const data. The .cpp still declares data_020de04c as an
// untyped `void(...)` symbol, so the typed view goes in its own namespace (same C symbol).
namespace a5tbl {
extern "C" const A5ItemDesc data_020de04c[];    // per-kind sprite pieces
extern "C" const A5ItemOffset data_020ddcb8[];  // per-kind {x, y} offsets
}
