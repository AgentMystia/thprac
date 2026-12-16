#pragma once
#include "hooks.hpp"
#include <cstdint>
#include <memory>
#include "thprac_games_hooks.h"

namespace th15 {
namespace sdl { struct ApplicationState; }
struct GameInput;
}
namespace THPrac::TH15 {
    extern const std::unique_ptr<th15::sdl::ApplicationState>& game_state;
    extern th15::GameInput& game_input;
}

#if defined(MOD_UNIT_Main)
namespace { struct Options; int run(const Options&); }
namespace THPrac::TH15 {
MOD_HOOK_DECL(run, BEFORE_CALL, &th15::desktop::state, 0, 2)
void pace(uint64_t& next, uint64_t interval);
}
#elif defined(MOD_UNIT_BrowserRuntime)
#include "ApplicationState.hpp"
#include "GameInput.hpp"
namespace th15::sdl { namespace {
    bool sample_and_tick();
    extern std::unique_ptr<ApplicationState> app;
    extern GameInput controls;
} }
namespace THPrac::TH15 {
    const std::unique_ptr<th15::sdl::ApplicationState>& game_state = th15::sdl::app;
    th15::GameInput& game_input = th15::sdl::controls;
}
#include <eagler/input/LauncherKeyboard.hpp>
namespace th15::desktop { void shutdown(); }
namespace th15::sdl { namespace { void poll_events(); } }
namespace THPrac::TH15 {
MOD_HOOK_DECL(th15::sdl::poll_events, BEFORE_CALL, &eagler::input::LauncherKeyboard::Handle)
void pointer_event(const SDL_Event& event);
MOD_HOOK_DECL(th15::sdl::sample_and_tick, BEFORE_STORE, &th15::TitleKeyboard::format)
void filter_keyboard(bool (&keys)[256]);
}
#elif defined(MOD_UNIT_Renderer)
#include "Renderer.hpp"
#include <SDL3/SDL.h>
#endif
