#pragma once

// Upgrade the legacy void declaration to the filesystem command signature.
#define func_02010374(...) func_02010374_legacy(void); extern "C" int func_02010374(const char* path)
