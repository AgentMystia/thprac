#pragma once

union SDL_Event;
namespace THPrac::Sdl {
inline bool enabled = false;
inline int locale = -1;
inline double interval = 1.0 / 60.0;
void filter_keyboard(bool (&keys)[256]);
void pointer_event(const SDL_Event& event);
void close_overlay();
}
