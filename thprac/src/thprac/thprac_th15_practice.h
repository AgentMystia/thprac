#pragma once
#include "thprac_gui_components.h"
#include <algorithm>
#include <cstdio>

namespace THPrac::TH15 {
    class THGuiPrac : public Gui::GameGuiWnd {
#ifdef THPRAC_PORTABLE
    public:
#endif
        THGuiPrac() noexcept
        {
            *mMode = 1;
            *mLife = 8;
            *mBomb = 8;
            *mPower = 400;
            *mValue = 10000;

            SetFade(0.8f, 0.1f);
            SetStyle(ImGuiStyleVar_WindowRounding, 0.0f);
            SetStyle(ImGuiStyleVar_WindowBorderSize, 0.0f);
            OnLocaleChange();
        }
#ifndef THPRAC_PORTABLE
        SINGLETON(THGuiPrac)
    public:
        void State(int state);
    private:
        bool HasShield() const;
#else
        int Warp() { return *mWarp; }

        void BeginPractice(int difficulty, int character)
        {
            // Extra labels are identical across the four rank columns.
            mDiffculty = (difficulty >= 0 && difficulty < 4) ? difficulty : 0;
            mCharacter = character;
            SetFade(0.8f, 0.1f);
            Open();
        }
    private:
        int mCharacter = 0;
        bool HasShield() const { return mCharacter == 3; }
#endif
    public:
        void CancelPractice()
        {
            Close();
            *mNavFocus = 0;
        }

        template <class Params>
        void WritePractice(Params& out)
        {
            out.mode = *mMode;
            out.stage = *mStage;
            out.section = out.mode ? CalcSection() : 0;
            out.phase = out.mode && SpellPhase() ? *mPhase : 0;
            out.dlg = SectionHasDlg(out.section) && *mDlg;

            out.score = *mScore;
            out.doremy_normal_1_phase = *mDoremyNormal1Phase;
            out.enhanced_para = *mEnhanced_para;
            out.life = *mLife;
            out.life_fragment = *mLifeFragment;
            out.bomb = *mBomb;
            out.bomb_fragment = *mBombFragment;
            out.power = *mPower;
            out.value = *mValue;
            out.graze = *mGraze;
            out.reisen_shield = out.mode && HasShield() ? *mReisenShield : 0;
        }

    protected:
        virtual void OnLocaleChange() override
        {
            SetTitle(S(TH_MENU));
            switch (Gui::LocaleGet()) {
            case Gui::LOCALE_ZH_CN:
                SetSizeRel(0.5f, 0.81f);
                SetPosRel(0.4f, 0.14f);
                SetItemWidthRel(-0.100f);
                SetAutoSpacing(true);
                break;
            case Gui::LOCALE_EN_US:
                SetSizeRel(0.6f, 0.75f);
                SetPosRel(0.35f, 0.165f);
                SetItemWidthRel(-0.100f);
                SetAutoSpacing(true);
                break;
            case Gui::LOCALE_JA_JP:
                SetSizeRel(0.56f, 0.81f);
                SetPosRel(0.37f, 0.14f);
                SetItemWidthRel(-0.105f);
                SetAutoSpacing(true);
                break;
            default:
                break;
            }
        }
        virtual void OnContentUpdate() override
        {
#ifdef THPRAC_PORTABLE
            // Localized captions can be wider than the original fixed margin.
            float margin = 0;
            for (auto id : { TH_MODE, TH_STAGE, TH_WARP, TH_MID_STAGE, TH_END_STAGE,
                    TH_NONSPELL, TH_SPELL, TH_PHASE, TH_CHAPTER, TH_LIFE, TH_LIFE_FRAGMENT,
                    TH_BOMB, TH_BOMB_FRAGMENT, TH_POWER, TH_VALUE, TH_GRAZE,
                    TH_SCORE, TH15_REISEN_SHIELD, TH_BT_PHASE, TH_ENHANCEMENT_VALUE })
                margin = (std::max)(margin, ImGui::CalcTextSize(S(id)).x);
            ImGui::PushItemWidth(-margin - ImGui::GetStyle().ItemInnerSpacing.x - 2);
#endif
            ImGui::TextUnformatted(S(TH_MENU));
            ImGui::Separator();

            PracticeMenu();
#ifdef THPRAC_PORTABLE
            ImGui::PopItemWidth();
#endif
        }
        const th_glossary_t* SpellPhase()
        {
            auto section = CalcSection();
            switch (section)
            {
            default:
                break;
            case TH15_ST6_BOSS11:
                return TH_SPELL_PHASE2;
            case TH15_ST7_END_S9:
                return TH15_SPELL_PHASE_EXTRA_TIMEOUT;
            case TH15_ST7_END_S10:
                return TH15_SPELL_PHASE_EXTRA_LAST;
            case TH15_ST5_MID1:
                return TH15_ITS_LUNATIC_TIME;
            case TH15_ST3_BOSS1:
                return TH15_ST3_NORMAL1_TYPE;
            case TH15_ST8_AB_TEST:
                return TH15_AB_5PHASE;
            case 10000 + 5 * 100 + 8:
                return TH_PHASE_INF_MODE_TH15_LASERS;
            case 10000 + 5 * 100 + 10:
                return TH_PHASE_INF_MODE;
            case TH15_ST6_STARS:
                return TH_PHASE_INF_MODE;
            case TH15_ST6_BOSS4:
                return TH_SPELL_PHASE1;
            case TH15_ST6_BOSS6:
                if (mDiffculty>=2)
                    return TH15_ST6_BOSS6_PHASE;
                return nullptr;
            case TH15_ST5_BOSS4:
                return TH_TIMEOUT_SETTING;
            case 10000 + 3 * 100 + 3:
                return TH_STAGE_SKIP_HALF;
            case 10000 + 4 * 100 + 2:
                return TH_STAGE_SKIP_HALF;
            }
            return nullptr;
        }
        void PracticeMenu()
        {
            mMode();
            if (mStage())
                *mSection = *mChapter = *mPhase = 0;
            if (*mMode == 1) {
                int mbs = -1;
                if (*mStage == 5) { // Counting from 0
                    mbs = 2;
                    if (*mWarp == 2)
                        *mWarp = 0;
                }
                if (mWarp(mbs))
                    *mSection = *mChapter = *mPhase = 0;
                if (*mWarp) {
                    SectionWidget();
                    mPhase(TH_PHASE, SpellPhase());
                    auto section = CalcSection();
                    if (section == TH15_ST3_BOSS1 && *mPhase>=2){
                        mDoremyNormal1Phase();
                    } else if (section == TH15_ST6_BOSS6 && *mPhase==1 && mDiffculty >= 2){
                        mEnhanced_para();
                    }
                }

                mLife();

                if (*mStage == 6) {
                    mLifeFragment.SetBound(0, 5);
                } else {
                    mLifeFragment.SetBound(0, 3);
                }
                mLifeFragment();
                mBomb();
                mBombFragment();
                auto power_str = std::to_string((float)(*mPower) / 100.0f).substr(0, 4);
                mPower(power_str.c_str());
                mValue();
                mValue.RoundDown(10);
                mGraze();
                mScore();
                mScore.RoundDown(10);

                if (HasShield())
                    mReisenShield();
            }

            mNavFocus();
        }
        int CalcSection()
        {
            int chapterId = 0;
            switch (*mWarp) {
            case 1: // Chapter
                // Chapter Id = 10000 + Stage * 100 + Section
                chapterId += (*mStage + 1) * 100;
                chapterId += *mChapter;
                chapterId += 10000; // Base of chapter ID is 1000.
                return chapterId;
                break;
            case 2:
            case 3: // Mid boss & End boss
                return th_sections_cba[*mStage][*mWarp - 2][*mSection];
                break;
            case 4:
            case 5: // Non-spell & Spellcard
                return th_sections_cbt[*mStage][*mWarp - 4][*mSection];
                break;
            default:
                return 0;
                break;
            }
        }
        bool SectionHasDlg(int32_t section)
        {
            switch (section) {
            case TH15_ST1_BOSS1:
            case TH15_ST2_BOSS1:
            case TH15_ST3_BOSS1:
            case TH15_ST4_BOSS1:
            case TH15_ST5_BOSS1:
            case TH15_ST6_BOSS1:
            case TH15_ST7_END_NS1:
            case TH15_ST7_MID1:
                return true;
            default:
                return false;
            }
        }
        void SectionWidget()
        {
            static int Morbius = 0;
            const char _MorbStr[] = "MORBIUS";
            if (Morbius < 7) {
                if (Gui::KeyboardInputUpdate(_MorbStr[Morbius]))
                    Morbius++;
            } else {
                th_sections_str[::THPrac::Gui::LocaleGet()][mDiffculty][TH15_ST5_MID1] = "it's morbin time";
            }

            static char chapterStr[256] {};
            auto& chapterCounts = mChapterSetup[*mStage];

            switch (*mWarp) {
            case 1: // Chapter
                mChapter.SetBound(1, chapterCounts[0] + chapterCounts[1]);

                if (chapterCounts[1] == 0 && chapterCounts[0] != 0) {
                    std::snprintf(chapterStr, sizeof chapterStr, S(TH_STAGE_PORTION_N), *mChapter);
                } else if (*mChapter <= chapterCounts[0]) {
                    std::snprintf(chapterStr, sizeof chapterStr, S(TH_STAGE_PORTION_1), *mChapter);
                } else {
                    std::snprintf(chapterStr, sizeof chapterStr, S(TH_STAGE_PORTION_2), *mChapter - chapterCounts[0]);
                };

                mChapter(chapterStr);
                break;
            case 2:
            case 3: // Mid boss & End boss
                if (mSection(TH_WARP_SELECT[*mWarp],
                        th_sections_cba[*mStage][*mWarp - 2],
                        th_sections_str[::THPrac::Gui::LocaleGet()][mDiffculty]))
                    *mPhase = 0;
                if (SectionHasDlg(th_sections_cba[*mStage][*mWarp - 2][*mSection]))
                    mDlg();
                break;
            case 4:
            case 5: // Non-spell & Spellcard
                if (mSection(TH_WARP_SELECT[*mWarp],
                        th_sections_cbt[*mStage][*mWarp - 4],
                        th_sections_str[::THPrac::Gui::LocaleGet()][mDiffculty]))
                    *mPhase = 0;
                if (SectionHasDlg(th_sections_cbt[*mStage][*mWarp - 4][*mSection]))
                    mDlg();
                break;
            default:
                break;
            }
        }

        Gui::GuiCombo mMode { TH_MODE, TH_MODE_SELECT };
        Gui::GuiCombo mStage { TH_STAGE, TH_STAGE_SELECT };
        Gui::GuiCombo mWarp { TH_WARP, TH_WARP_SELECT };
        Gui::GuiCombo mSection { TH_MODE };
        Gui::GuiCombo mPhase { TH_PHASE };
        Gui::GuiCheckBox mDlg { TH_DLG };

        Gui::GuiSlider<float, ImGuiDataType_Float> mDoremyNormal1Phase{ TH_BT_PHASE,-3.14159265f,3.14159265f,0.01f,1.0f };
        Gui::GuiSlider<float, ImGuiDataType_Float> mEnhanced_para { TH_ENHANCEMENT_VALUE, 0.0f, 1.0f, 0.01f, 1.0f };

        Gui::GuiSlider<int, ImGuiDataType_S32> mChapter { TH_CHAPTER, 0, 0 };
        Gui::GuiDrag<int64_t, ImGuiDataType_S64> mScore { TH_SCORE, 0, 9999999990, 10, 100000000 };
        Gui::GuiSlider<int, ImGuiDataType_S32> mLife { TH_LIFE, 0, 8 };
        Gui::GuiSlider<int, ImGuiDataType_S32> mLifeFragment { TH_LIFE_FRAGMENT, 0, 2 };
        Gui::GuiSlider<int, ImGuiDataType_S32> mBomb { TH_BOMB, 0, 8 };
        Gui::GuiSlider<int, ImGuiDataType_S32> mBombFragment { TH_BOMB_FRAGMENT, 0, 4 };
        Gui::GuiSlider<int, ImGuiDataType_S32> mPower { TH_POWER, 0, 400 };
        Gui::GuiDrag<int, ImGuiDataType_S32> mValue { TH_VALUE, 0, 999990, 10, 100000 };
        Gui::GuiDrag<int, ImGuiDataType_S32> mGraze { TH_GRAZE, 0, 999999, 1, 100000 };

        Gui::GuiSlider<int, ImGuiDataType_S32> mReisenShield { TH15_REISEN_SHIELD, 0, 3 };

        Gui::GuiNavFocus mNavFocus { TH_STAGE, TH_MODE, TH_WARP, TH_DLG,
            TH_MID_STAGE, TH_END_STAGE, TH_NONSPELL, TH_SPELL, TH_PHASE, TH_CHAPTER,
            TH_SCORE, TH_LIFE, TH_LIFE_FRAGMENT, TH_BOMB, TH_BOMB_FRAGMENT,
            TH_POWER, TH_VALUE, TH_GRAZE, TH15_REISEN_SHIELD };

        int mChapterSetup[7][2] {
            { 2, 4 },
            { 3, 3 },
            { 3, 3 },
            { 3, 3 },
            { 4, 6 },
            { 4, 0 },
            { 5, 4 },
        };

        int mDiffculty = 0;
    };
}
