#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdio>
using Result = uint32_t;
using u64 = uint64_t;
using u32 = uint32_t;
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
#define HidTouchAttribute_Start (1u << 0)
#define HidTouchAttribute_End (1u << 1)
struct PadState {};
struct NWindow {};
struct Framebuffer { bool initialized = false; };
struct HidTouchState { uint64_t delta_time=0; uint32_t attributes=0, finger_id=0, x=0, y=0, diameter_x=0, diameter_y=0, rotation_angle=0, reserved=0; };
struct HidTouchScreenState { uint64_t sampling_number=0; int32_t count=0; uint32_t reserved=0; HidTouchState touches[16]{}; };
struct AudioOutBuffer { AudioOutBuffer* next=nullptr; void* buffer=nullptr; uint64_t buffer_size=0, data_size=0, data_offset=0; };
inline uint32_t host_pixels[1280*720]{};
inline int host_loop_counter = 0;
inline int host_touch_counter = 0;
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
inline u64 padGetButtonsDown(const PadState*) { return 0; }
inline bool appletMainLoop() { return host_loop_counter++ < 8; }
inline Result hidInitializeTouchScreen() { return 0; }
inline size_t hidGetTouchScreenStates(HidTouchScreenState* out, size_t) {
    const int step = host_touch_counter++;
    auto send = [&](uint32_t attr, uint32_t x, uint32_t y) {
        out->count=1; out->touches[0].attributes=attr; out->touches[0].x=x; out->touches[0].y=y; return size_t(1);
    };
    if (step == 0) return send(HidTouchAttribute_Start, 640, 350);
    if (step == 2) return send(HidTouchAttribute_Start, 150, 650);
    if (step == 3) return send(0, 150, 650);
    if (step == 4) return send(HidTouchAttribute_End, 300, 315);
    if (step == 5) return send(HidTouchAttribute_Start, 300, 315);
    if (step == 6) return send(HidTouchAttribute_End, 300, 315);
    out->count=0;
    return 0;
}
inline Result audoutInitialize() { return 1; }
inline Result audoutStartAudioOut() { return 1; }
inline Result audoutStopAudioOut() { return 0; }
inline void audoutExit() {}
inline Result audoutAppendAudioOutBuffer(AudioOutBuffer*) { return 1; }
inline Result audoutGetReleasedAudioOutBuffer(AudioOutBuffer**, u32* count) { *count=0; return 0; }
