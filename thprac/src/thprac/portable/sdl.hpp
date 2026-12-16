#pragma once

union SDL_Event;
namespace THPrac::Sdl {
inline bool enabled = false;
inline int locale = -1;
inline double interval = 1.0 / 60.0;
void filter_keyboard(bool (&keys)[256]);
void filter_scancodes(unsigned char (&keys)[256]);
void pointer_wheel(float amount);
void pointer_event(const SDL_Event& event);
void reset_input();
void pointer_position(int type, float x, float y);
bool captures_pointer();
bool captures_keyboard();
void close_overlay();
}
