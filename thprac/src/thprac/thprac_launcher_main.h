#pragma once
#ifndef THPRAC_PORTABLE
#include "thprac_Launcher_games_def.h"
#endif

namespace THPrac {
enum LauncherTrigger {
    LAUNCHER_NOTHING = 0,
	LAUNCHER_RESTART,
	LAUNCHER_CLOSE,
    LAUNCHER_MINIMIZE,
    LAUNCHER_RESET,
};

int GuiLauncherMain();
void GuiLauncherMainSwitchTab(const char* tab);
void GuiLauncherMainTrigger(LauncherTrigger trigger);
void GuiLauncherLocaleInit();
// void DisableWinKey();
// void DisableDisableWinKey();
#ifndef THPRAC_PORTABLE
bool RunSteamGame(THGameSig& gameSig);
#endif
void GuiLauncherHotkeyInit();
void InitLocaleAndChore();
}
