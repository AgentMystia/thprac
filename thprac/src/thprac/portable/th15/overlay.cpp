#include "portable/th15/direct_hooks.hpp"
#include "imgui.h"
#include "backends/imgui_impl_opengl3.h"
#include <SDL3/SDL.h>
#include <eagler/presentation/SdlGameViewport.hpp>
#include <cfloat>
#include <deque>
#include <algorithm>
#include "thprac_gui_impl_win32.h"
#include "thprac_games.h"
#include "RuntimePaths.hpp"
#include "thprac_launcher_cfg.h"
#include <filesystem>

namespace THPrac {
#if defined(THPRAC_PORTABLE) && !defined(_WIN32)
std::string LauncherGetDataDir() { return th15::sdl::paths::save() + "/"; }
namespace Gui {
const char* LocaleFontPath() {
#ifdef __EMSCRIPTEN__
    return "/unifont.otf";
#else
    return th15::sdl::paths::unifont.c_str();
#endif
}
}
#else
std::wstring LauncherGetDataDir() { return std::filesystem::path(reinterpret_cast<const char8_t*>(th15::sdl::paths::saves.c_str())).wstring() + L"\\"; }
#endif
static bool previous[256];
namespace TH15 {

void filter_keyboard(bool (&keys)[256])
{
    if (!g_gameGuiContext) return;
    std::copy_n(keys,256,previous);
    if (!g_input_opt.g_enable_keyhook) return;
    GetKeyboardState_Changed(keys);
}
}

namespace {
struct Pointer {
    struct Sample { ImVec2 pos; bool down; };
    ImVec2 pos{-FLT_MAX,-FLT_MAX};
    bool down=false;
    SDL_TouchID touch=0;
    SDL_FingerID finger=0;
    float wheel=0, horizontal=0;
    std::deque<Sample> pending;

    void button(bool pressed) {
        if (pressed==down) return;
        if (pending.size()>=64) { *this={}; return; }
        down=pressed;
        pending.push_back({pos,down});
    }
};
Pointer pointer;
}

namespace Gui {
void ImplWin32UpdateMousePos(bool)
{
    auto& io = ImGui::GetIO();
    std::copy_n(previous, 256, io.KeysDown);
    auto& p = pointer;
    // ImGui 1.82 polls once per frame. A drag ends after its final position reaches the active widget.
    Pointer::Sample sample{p.pos, p.down};
    if (!p.pending.empty()) {
        sample = p.pending.front();
        if (!sample.down && io.MouseDown[0] &&
            (sample.pos.x != io.MousePos.x || sample.pos.y != io.MousePos.y))
            sample.down = true;
        else p.pending.pop_front();
    }
    io.MousePos = sample.pos;
    io.MouseDown[0] = sample.down;
    io.MouseWheel += p.wheel;
    io.MouseWheelH += p.horizontal;
    p.wheel = p.horizontal = 0;
}
}

namespace TH15 {
void pointer_event(const SDL_Event& event) {
    if (!g_gameGuiContext) return;
    auto& p=pointer;
    switch (event.type) {
    case SDL_EVENT_WINDOW_FOCUS_LOST:
    case SDL_EVENT_WINDOW_MINIMIZED:
    case SDL_EVENT_WILL_ENTER_BACKGROUND:
        std::fill_n(previous,256,false);
        g_input_opt.reset();
        g_fast_re_opt.fast_retry_count_down=0;
        p={};
        return;
    case SDL_EVENT_WINDOW_MOUSE_LEAVE:
        if (!p.down) p.pos={-FLT_MAX,-FLT_MAX};
        return;
    case SDL_EVENT_FINGER_DOWN:
    case SDL_EVENT_FINGER_MOTION:
    case SDL_EVENT_FINGER_UP:
    case SDL_EVENT_FINGER_CANCELED: {
        const auto& t=event.tfinger;
        if (t.touchID==SDL_MOUSE_TOUCHID) return;
        const auto view=eagler::presentation::SdlGameViewport(SDL_GL_GetCurrentWindow());
        const float x=view.TouchX(t.x), y=view.TouchY(t.y);
        if (event.type==SDL_EVENT_FINGER_DOWN) {
            if (x<0 || x>=1 || y<0 || y>=1) return;
            if (p.down) return;
            p.touch=t.touchID;
            p.finger=t.fingerID;
        } else if (!p.touch || p.touch!=t.touchID || p.finger!=t.fingerID) return;
        if (event.type==SDL_EVENT_FINGER_CANCELED) { p={}; return; }
        p.pos={x*640.f,y*480.f};
        if (event.type!=SDL_EVENT_FINGER_MOTION) p.button(event.type==SDL_EVENT_FINGER_DOWN);
        if (event.type==SDL_EVENT_FINGER_UP) {
            p.touch=p.finger=0;
            p.pos={-FLT_MAX,-FLT_MAX};
        }
        return;
    }
    case SDL_EVENT_MOUSE_WHEEL:
        if (!p.touch && event.wheel.which!=SDL_TOUCH_MOUSEID) {
            const float direction=event.wheel.direction==SDL_MOUSEWHEEL_FLIPPED ? -1.f : 1.f;
            p.wheel+=direction*event.wheel.y;
            p.horizontal+=direction*event.wheel.x;
        }
        return;
    case SDL_EVENT_MOUSE_MOTION:
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
        const bool motion=event.type==SDL_EVENT_MOUSE_MOTION;
        if (p.touch || (motion ? event.motion.which : event.button.which)==SDL_TOUCH_MOUSEID) return;
        if (!motion && event.button.button!=SDL_BUTTON_LEFT) return;
        float x=motion?event.motion.x:event.button.x, y=motion?event.motion.y:event.button.y;
        if (!eagler::presentation::GamePointer(SDL_GL_GetCurrentWindow(),x,y)) return;
        if (event.type==SDL_EVENT_MOUSE_BUTTON_DOWN && (x<0 || x>=640 || y<0 || y>=480)) return;
        p.pos={x,y};
        if (!motion) p.button(event.type==SDL_EVENT_MOUSE_BUTTON_DOWN);
        return;
    }
    }
}

MOD_HOOK(th15::desktop::shutdown, HEAD)
void close_overlay() {
    if (!g_gameGuiContext) return;
    auto* saved=ImGui::GetCurrentContext();
    ImGui::SetCurrentContext(g_gameGuiContext);
    SSS::ReleaseTexture();
    ReleaseCursor();
    Gui::ImplWin32Shutdown();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui::DestroyContext(g_gameGuiContext);
    if (saved!=g_gameGuiContext) ImGui::SetCurrentContext(saved);
    g_gameGuiContext=nullptr;
    pointer={};
    std::fill_n(previous,256,false);
}
}
}
