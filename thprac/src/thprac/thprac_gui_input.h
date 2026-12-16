#pragma once
#include <string>
#include <cstdint>
#if defined(THPRAC_PORTABLE) && !defined(_WIN32)
// Replay/configuration key IDs from the original VK and DIK tables, not SDL scancodes.
namespace THPrac {
enum : int {
    VK_BACK=0x08, VK_TAB=0x09, VK_RETURN=0x0d, VK_SHIFT=0x10, VK_CONTROL=0x11, VK_MENU=0x12,
    VK_CAPITAL=0x14, VK_KANA=0x15, VK_ESCAPE=0x1b, VK_CONVERT=0x1c, VK_NONCONVERT=0x1d, VK_SPACE=0x20,
    VK_PRIOR=0x21, VK_NEXT=0x22, VK_END=0x23, VK_HOME=0x24, VK_LEFT=0x25, VK_UP=0x26, VK_RIGHT=0x27,
    VK_DOWN=0x28, VK_INSERT=0x2d, VK_DELETE=0x2e, VK_LWIN=0x5b, VK_RWIN=0x5c, VK_APPS=0x5d,
    VK_NUMPAD0=0x60, VK_NUMPAD1=0x61, VK_NUMPAD2=0x62, VK_NUMPAD3=0x63, VK_NUMPAD4=0x64, VK_NUMPAD5=0x65,
    VK_NUMPAD6=0x66, VK_NUMPAD7=0x67, VK_NUMPAD8=0x68, VK_NUMPAD9=0x69, VK_MULTIPLY=0x6a, VK_ADD=0x6b,
    VK_SUBTRACT=0x6d, VK_DECIMAL=0x6e, VK_DIVIDE=0x6f, VK_F1=0x70, VK_F2=0x71, VK_F3=0x72, VK_F4=0x73,
    VK_F5=0x74, VK_F6=0x75, VK_F7=0x76, VK_F8=0x77, VK_F9=0x78, VK_F10=0x79, VK_F11=0x7a, VK_F12=0x7b,
    VK_F13=0x7c, VK_F14=0x7d, VK_F15=0x7e, VK_NUMLOCK=0x90, VK_SCROLL=0x91, VK_LSHIFT=0xa0,
    VK_RSHIFT=0xa1, VK_LCONTROL=0xa2, VK_RCONTROL=0xa3, VK_LMENU=0xa4, VK_RMENU=0xa5, VK_OEM_1=0xba,
    VK_OEM_PLUS=0xbb, VK_OEM_COMMA=0xbc, VK_OEM_MINUS=0xbd, VK_OEM_PERIOD=0xbe, VK_OEM_2=0xbf,
    VK_OEM_3=0xc0, VK_OEM_4=0xdb, VK_OEM_5=0xdc, VK_OEM_6=0xdd, VK_OEM_7=0xde, VK_OEM_102=0xe2,
    DIK_ESCAPE=0x01, DIK_1=0x02, DIK_2=0x03, DIK_3=0x04, DIK_4=0x05, DIK_5=0x06, DIK_6=0x07, DIK_7=0x08,
    DIK_8=0x09, DIK_9=0x0a, DIK_0=0x0b, DIK_MINUS=0x0c, DIK_EQUALS=0x0d, DIK_BACK=0x0e, DIK_TAB=0x0f,
    DIK_Q=0x10, DIK_W=0x11, DIK_E=0x12, DIK_R=0x13, DIK_T=0x14, DIK_Y=0x15, DIK_U=0x16, DIK_I=0x17,
    DIK_O=0x18, DIK_P=0x19, DIK_LBRACKET=0x1a, DIK_RBRACKET=0x1b, DIK_RETURN=0x1c, DIK_LCONTROL=0x1d,
    DIK_A=0x1e, DIK_S=0x1f, DIK_D=0x20, DIK_F=0x21, DIK_G=0x22, DIK_H=0x23, DIK_J=0x24, DIK_K=0x25,
    DIK_L=0x26, DIK_SEMICOLON=0x27, DIK_APOSTROPHE=0x28, DIK_GRAVE=0x29, DIK_LSHIFT=0x2a,
    DIK_BACKSLASH=0x2b, DIK_Z=0x2c, DIK_X=0x2d, DIK_C=0x2e, DIK_V=0x2f, DIK_B=0x30, DIK_N=0x31,
    DIK_M=0x32, DIK_COMMA=0x33, DIK_PERIOD=0x34, DIK_SLASH=0x35, DIK_RSHIFT=0x36, DIK_MULTIPLY=0x37,
    DIK_LMENU=0x38, DIK_SPACE=0x39, DIK_CAPITAL=0x3a, DIK_F1=0x3b, DIK_F2=0x3c, DIK_F3=0x3d, DIK_F4=0x3e,
    DIK_F5=0x3f, DIK_F6=0x40, DIK_F7=0x41, DIK_F8=0x42, DIK_F9=0x43, DIK_F10=0x44, DIK_NUMLOCK=0x45,
    DIK_SCROLL=0x46, DIK_NUMPAD7=0x47, DIK_NUMPAD8=0x48, DIK_NUMPAD9=0x49, DIK_SUBTRACT=0x4a,
    DIK_NUMPAD4=0x4b, DIK_NUMPAD5=0x4c, DIK_NUMPAD6=0x4d, DIK_ADD=0x4e, DIK_NUMPAD1=0x4f,
    DIK_NUMPAD2=0x50, DIK_NUMPAD3=0x51, DIK_NUMPAD0=0x52, DIK_DECIMAL=0x53, DIK_OEM_102=0x56,
    DIK_F11=0x57, DIK_F12=0x58, DIK_F13=0x64, DIK_F14=0x65, DIK_F15=0x66, DIK_KANA=0x70, DIK_CONVERT=0x79,
    DIK_NOCONVERT=0x7b, DIK_NUMPADENTER=0x9c, DIK_RCONTROL=0x9d, DIK_DIVIDE=0xb5, DIK_RMENU=0xb8,
    DIK_HOME=0xc7, DIK_UP=0xc8, DIK_UPARROW=0xc8, DIK_PRIOR=0xc9, DIK_LEFT=0xcb, DIK_LEFTARROW=0xcb,
    DIK_RIGHT=0xcd, DIK_RIGHTARROW=0xcd, DIK_END=0xcf, DIK_DOWN=0xd0, DIK_DOWNARROW=0xd0, DIK_NEXT=0xd1,
    DIK_INSERT=0xd2, DIK_DELETE=0xd3, DIK_LWIN=0xdb, DIK_RWIN=0xdc, DIK_APPS=0xdd,
};
}
#endif

namespace THPrac
{
	namespace Gui
	{
		// In-Game Input
		enum ingame_input_gen_t
		{
			INGAGME_INPUT_NONE,
				INGAGME_INPUT_GEN1,
				INGAGME_INPUT_GEN2,
		};
		bool InGameInputInit(ingame_input_gen_t gen, intptr_t reg1, intptr_t reg2, intptr_t reg3 = 0);
		bool InGameInputGet(int key);


		// Keyboard Input
		int  KeyboardInputUpdate(int v_key);
		void KeyboardInputUpdate();
		template<class... Args>
		int  KeyboardInputUpdate(int key, Args... rest);
		int  KeyboardInputGet(int v_key);
		bool KeyboardInputGetSingle(int v_key);
		bool KeyboardInputGetRaw(int v_key);

		bool InGameInputGetConfirm();
		
		// Menu Chords
		
		enum ChordKeys {
			ChordKey_Ctrl,
			ChordKey_Shift,
			ChordKey_Alt,
			ChordKey_Caps,
			ChordKey_Tab,
            ChordKey_Space,
            ChordKey_Backspace,
            ChordKey_F11,
            ChordKey_F12,
			ChordKey_Insert,
			ChordKey_Home,
			ChordKey_PgUp,
			ChordKey_Delete,
			ChordKey_End,
			ChordKey_PgDn,
            ChordKey_KEYBOARD_COUNT,
            ChordKey_DPad_Up = ChordKey_KEYBOARD_COUNT,
			ChordKey_DPad_Down,
			ChordKey_DPad_Left,
			ChordKey_DPad_Right,
			ChordKey_A,
			ChordKey_B,
			ChordKey_X,
			ChordKey_Y,
			ChordKey_L1,
			ChordKey_L2,
			ChordKey_R1,
			ChordKey_R2,
			ChordKey_Start,
			ChordKey_Select,
			ChordKey_HomeMenu,
			ChordKey_COUNT
		};

		void MenuChordInitArrays();
        bool MenuChordInitFromCfg();
        void MenuChordAutoSet();
        int GetChordPressedDuration(int chord);
        bool GetChordPressed(int chord);

        int GetBackspaceMenuChord();
        int GetAdvancedMenuChord();
        int GetSpecialMenuChord();
        int GetScreenshotChord();
        int GetLanguageChord();

		std::string HotkeyChordToLabel(int chord);
        int HotkeyChordToVK(int chord);
	}
}
