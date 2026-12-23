#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdio>
using Result = uint32_t;
using u64 = uint64_t;
#define R_FAILED(x) ((x) != 0)
#define PIXEL_FORMAT_RGBA_8888 1u
#define RGBA8(r,g,b,a) (((r)&0xffu)|(((g)&0xffu)<<8)|(((b)&0xffu)<<16)|(((a)&0xffu)<<24))
#define HidNpadStyleSet_NpadStandard 1u
#define HidNpadButton_A (1ull << 0)
#define HidNpadButton_B (1ull << 1)
#define HidNpadButton_X (1ull << 2)
#define HidNpadButton_Y (1ull << 3)
#define HidNpadButton_Left (1ull << 12)
#define HidNpadButton_Up (1ull << 13)
#define HidNpadButton_Right (1ull << 14)
#define HidNpadButton_Down (1ull << 15)
#define HidNpadButton_Plus (1ull << 10)
struct PadState {};
struct NWindow {};
struct Framebuffer { bool initialized = false; };
inline uint32_t host_pixels[1280*720]{};
inline int host_loop_counter = 0;
inline int host_pad_counter = 0;
inline Result romfsInit() { return 0; }
inline void romfsExit() {}
inline Result fsdevMountSdmc() { return 1; }
inline NWindow* nwindowGetDefault() { static NWindow w; return &w; }
inline Result framebufferCreate(Framebuffer* fb, NWindow*, uint32_t, uint32_t, uint32_t, uint32_t) { fb->initialized = true; return 0; }
inline Result framebufferMakeLinear(Framebuffer*) { return 0; }
inline void framebufferClose(Framebuffer*) {}
inline void* framebufferBegin(Framebuffer*, uint32_t* stride) { if(stride) *stride=1280*4; return host_pixels; }
inline void framebufferEnd(Framebuffer*) { FILE* f=std::fopen("/tmp/gf3farm_preview.rgba","wb"); if(f){std::fwrite(host_pixels,1,sizeof(host_pixels),f);std::fclose(f);} }
inline void padConfigureInput(unsigned, unsigned) {}
inline void padInitializeDefault(PadState*) {}
inline void padUpdate(PadState*) {}
inline u64 padGetButtonsDown(const PadState*) { return host_pad_counter++ == 0 ? HidNpadButton_A : 0; }
inline bool appletMainLoop() { return host_loop_counter++ == 0; }
