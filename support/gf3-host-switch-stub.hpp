#pragma once
#include <cstdint>
using Result = uint32_t;
#define R_FAILED(x) ((x) != 0)
#define CONTROLLER_P1_AUTO 0
#define KEY_PLUS (1u << 10)
inline void* consoleInit(void*) { return nullptr; }
inline void consoleExit(void*) {}
inline void consoleUpdate(void*) {}
inline Result romfsInit() { return 0; }
inline void romfsExit() {}
inline bool appletMainLoop() { return false; }
inline void hidScanInput() {}
inline uint64_t hidKeysDown(int) { return 0; }

struct PadState {};
#define HidNpadStyleSet_NpadStandard 1u
#define HidNpadButton_Plus (1ull << 10)
inline void padConfigureInput(unsigned, unsigned) {}
inline void padInitializeDefault(PadState*) {}
inline void padUpdate(PadState*) {}
inline uint64_t padGetButtonsDown(const PadState*) { return 0; }
