#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifdef THPRAC_PORTABLE
#include <cstdint>
#else
#include <Windows.h>
#endif
#include <functional>
#include <vector>

namespace THPrac {
bool LauncherToolsGuiUpd();

class THGuiTestReactionTest {
    enum TestState {
        NOT_BEGIN,
        WAIT_TIME,
        WAIT_TIME_PRESSED,
        REACT_TIME,
        TOO_EARLY,
        SHOW_RES,
    };
    enum TestType {
        PRESS,
        RELEASE
    };

public:
    THGuiTestReactionTest();
    bool GuiUpdate(bool ingame = false);
    void Reset();

private:
#ifdef THPRAC_PORTABLE
    struct Tick { int64_t QuadPart; } mTimeFreq, mPressTime, mWaitTime;
#else
    LARGE_INTEGER mTimeFreq;
    LARGE_INTEGER mPressTime;
    LARGE_INTEGER mWaitTime;
#endif
    int mFrameCount;

    TestState mTestState;
    TestType mTestType;
    int mTestTime;
    bool mShowProgressBar;

    int mCurTest;
    std::function<unsigned int(void)> mRndSeedGen;
    std::vector<float> mResults;
    std::vector<float> mFrameCounts;
};

}
