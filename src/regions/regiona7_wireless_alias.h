#pragma once
// Preserve the CameraUpdate source name while exposing its mapped linker symbol.
#define CameraUpdate(...) CameraUpdate_legacy(void); extern "C" void Wireless_Update(void)
