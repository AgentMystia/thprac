

namespace THPrac {
    namespace SSS
    {
    void SSS_UI(int version);
#ifdef THPRAC_PORTABLE
    void SSS_Update(int ver, ImVec2 player);
    void ReleaseTexture();
#else
    void SSS_Update(int ver);
#endif


    // void RenderBlindView(int dx_ver, DWORD device, ImVec2 plpos, ImVec2 plpos_ofs, ImVec2 stagepos, float zoom);
    // void SSS_UI(int version = -1);
    // void TH20_ChangeStone();

    }

}