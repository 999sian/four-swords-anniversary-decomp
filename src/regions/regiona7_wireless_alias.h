#pragma once
#include "regiona7_palette_overload.h"
// Preserve the CameraUpdate source name while exposing its mapped linker symbol.
#define CameraUpdate(...) CameraUpdate_legacy(void); extern "C" void Wireless_Update(void)
