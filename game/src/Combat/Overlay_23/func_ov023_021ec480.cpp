#include <globaldefs.h>
#include <std_library_functions.h>
#include <NitroSDK/ColorEffects.h>
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#define GUIDE_WINDOW_MAIN_SCREEN 8
#define GUIDE_WINDOW_NO_DIMMING 0x20
#define GUIDE_WINDOW_OPENING 0x40
#define GUIDE_WINDOW_TITLE_SCROLLING 0x80
#define GUIDE_WINDOW_SHOWN 0x100
#define GUIDE_WINDOW_UNK_400 0x400
#define GUIDE_WINDOW_UNK_800 0x800

#define REG_BLDCNT 0x04000050
#define REG_BLDCNT_SUB 0x04001050

struct GameResources;
struct TextWindowManager_0205d81c;
struct MusicManager_02109bf4_2;
struct TextWindowManager_0205d6a0;
struct Struct_0201099c_3;

struct Struct_ov023_021ec480_3 {
    char unknown_0_[0x1c];
    unsigned char unknown_1c_0_ : 4;
    unsigned char unknown_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov023_021ec480_4 {
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif
    int isOpen_998_;
#if defined(jpn)
    char unknown_86c_[0x17de - 0x86c];
#else
    char unknown_99c_[0x19ae - 0x99c];
#endif
    unsigned char unknown_19ae_;
    char unknown_19af_[0x19b2 - 0x19af];
    unsigned char unknown_19b2_;
#if defined(jpn)
    char unknown_17e3_[0x17f9 - 0x17e3];
#else
    char unknown_19b3_[0x19c8 - 0x19b3];
#endif
    unsigned char unknown_19c8_;
};

struct Struct_ov023_021ec480 {
    void* unknown_0_;
    char unknown_4_[0x18];
    char* unknown_1c_;
    void* unknown_20_;
    int unknown_24_;
    unsigned char unknown_28_;
    char unknown_29_;
    char unknown_2a_[0x10];
    unsigned char unknown_3a_;
    unsigned char unknown_3b_;
    unsigned int unknown_3c_;
    unsigned int unknown_40_;
    Struct_ov023_021ec480_3 unknown_44_[2];
    Struct_ov023_021ec480_3 unknown_84_[2];
    char unknown_c4_[0xbc];
    char unknown_180_[3][0xe0];
    void* unknown_420_;
    void* unknown_424_;
    void* unknown_428_;
    void* unknown_42c_;
    unsigned char unknown_430_;
    unsigned char unknown_431_;
    unsigned char unknown_432_;
    unsigned char unknown_433_;
    int unknown_434_;
    unsigned short unknown_438_;
};

struct Struct_ov023_021ec480_2 {
    unsigned char unknown_0_[2];
};

extern unsigned char data_ov023_021fd844[];
extern char gSoundEffectManager_02108760[];
extern char gMusicManager_02109bf4[];

extern "C" Struct_ov023_021ec480_4* GetMessageWindow_020421a0();
int IsBrightnessTransitionActive(GameResources* resources);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c* windowManager, int windowId, int palette);
extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2* manager, int jingleIndex);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
extern "C" int IsAccoladeAdvancePressed_ov023_021ed014(struct Struct_ov023_021ec480* arg0);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void ResetMessageWindow_02043204(char* window);

extern "C" {
int TrySkipAccoladeAnimation_ov023_021ed064(Struct_ov023_021ec480* display);
void StartAccoladeBanner_ov023_021ecbbc(Struct_ov023_021ec480* display);
void func_ov023_021ed194(Struct_ov023_021ec480* arg0);
void OpenAccoladeDescriptionWindow_ov023_021ed354(Struct_ov023_021ec480* display);
void OpenAccoladeAwardWindow_ov023_021ed4b8(Struct_ov023_021ec480* display);
void OpenAccoladesUnlockedWindow_ov023_021ed600(Struct_ov023_021ec480* display);
void* func_0205ec34();
#if defined(jpn)
void StartMessage_0204500c(Struct_ov023_021ec480_4* window, const char* text, int arg2);
#else
void StartMessage_0204500c(Struct_ov023_021ec480_4* window, const char* text, int arg2, int arg3);
#endif
}

static inline int inline_ov023_021ec480(Struct_ov023_021ec480* arg0)
{
    return IsAccoladeAdvancePressed_ov023_021ed014(arg0);
}

// USA: UpdateAccoladeShow_ov023_021ec480
extern "C" ARM void UpdateAccoladeShow_ov023_021ec480(Struct_ov023_021ec480* arg0)
{
#if defined(jpn)
 enum {Enum_ov023_021ec480_2400=0x800};
#else
 enum {Enum_ov023_021ec480_2400=0x960};
#endif
    GameResources* resources = GetGameResources();
    Struct_ov023_021ec480_4* messageWindow = GetMessageWindow_020421a0();
    if (arg0->unknown_432_ >= 1 && arg0->unknown_432_ <= 3 && TrySkipAccoladeAnimation_ov023_021ed064(arg0))
    {
        arg0->unknown_432_ = 4;
        return;
    }
    unsigned char step = arg0->unknown_432_;
    if (step == 0)
    {
        if (IsBrightnessTransitionActive(resources))
            return;
        if (!(arg0->unknown_438_ & GUIDE_WINDOW_NO_DIMMING))
        {
            if (arg0->unknown_84_[1].unknown_1c_0_ == 0)
                ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT, 0x17, -8);
            else
                ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT_SUB, 0x17, -8);
        }
        int soundSet = 0x8c;
        if (arg0->unknown_430_ == 2 || (arg0->unknown_430_ == 7 && (arg0->unknown_438_ & GUIDE_WINDOW_MAIN_SCREEN)))
            soundSet = 0x1b4;
        LoadExtraSoundSet_0205ebc0(gSoundEffectManager_02108760, soundSet, soundSet);
        StartAccoladeBanner_ov023_021ecbbc(arg0);
        arg0->unknown_432_++;
    }
    if (step == 1)
    {
        if (arg0->unknown_438_ & GUIDE_WINDOW_OPENING)
            return;
        func_ov023_021ed194(arg0);
        arg0->unknown_438_ |= GUIDE_WINDOW_TITLE_SCROLLING;
        PlayExtraSoundEffect_0205ebfc(gSoundEffectManager_02108760, 0, 0);
        arg0->unknown_432_++;
    }
    if (step == 2)
    {
        if (arg0->unknown_438_ & GUIDE_WINDOW_TITLE_SCROLLING)
            return;
        OpenAccoladeDescriptionWindow_ov023_021ed354(arg0);
        OpenAccoladeAwardWindow_ov023_021ed4b8(arg0);
        unsigned char windowIds[2];
        *(Struct_ov023_021ec480_2*)windowIds = *(Struct_ov023_021ec480_2*)&data_ov023_021fd844[0xa];
        for (int i = 0; i < 2; i++)
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)arg0->unknown_c4_, windowIds[i], 0);
        QueueJingle_0209c830((MusicManager_02109bf4_2*)gMusicManager_02109bf4, 0x40);
        arg0->unknown_432_++;
    }
    if (step == 3)
    {
        arg0->unknown_438_ |= GUIDE_WINDOW_SHOWN;
        step++;
        arg0->unknown_432_++;
    }
    if (step == 4)
    {
        if (!(arg0->unknown_438_ & GUIDE_WINDOW_SHOWN))
            return;
        if (arg0->unknown_438_ & GUIDE_WINDOW_UNK_400)
        {
            void* flagManager = func_0205ec34();
            if (arg0->unknown_28_ == arg0->unknown_24_ - 1 && func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x119a) &&
                IsJinglePlaying_0209ca2c(gMusicManager_02109bf4))
                return;
        }
        if (inline_ov023_021ec480(arg0))
            arg0->unknown_432_++;
    }
    if (step == 5)
    {
        int nextEntryIndex = arg0->unknown_28_ + 1;
        if (nextEntryIndex < arg0->unknown_24_)
        {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)arg0->unknown_c4_, 1);
            arg0->unknown_28_ = nextEntryIndex;
            arg0->unknown_432_ = 1;
            StartAccoladeBanner_ov023_021ecbbc(arg0);
            return;
        }
        arg0->unknown_432_++;
    }
    if (step == 6)
    {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)arg0->unknown_c4_, 0);
        UnloadExtraSoundSet_0205ebec(gSoundEffectManager_02108760);
        if (!(arg0->unknown_438_ & GUIDE_WINDOW_NO_DIMMING))
        {
            if (arg0->unknown_84_[1].unknown_1c_0_ == 0)
                ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT, 0x17, 0);
            else
                ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT_SUB, 0x17, 0);
        }
        if (arg0->unknown_430_ == 0 || arg0->unknown_430_ == 1)
            ColorEffect_ConfigureAlphaBlend(REG_BLDCNT, 1, 2, 0xf, 0x1f);
        if (arg0->unknown_438_ & GUIDE_WINDOW_UNK_400)
        {
            void* flagManager = func_0205ec34();
            if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x119a))
            {
                arg0->unknown_432_++;
                return;
            }
        }
        else if (arg0->unknown_438_ & GUIDE_WINDOW_UNK_800)
        {
            arg0->unknown_432_ = 10;
            return;
        }
        arg0->unknown_431_ = 2;
        arg0->unknown_432_ = 0;
    }
    if (step == 7)
    {
        if (arg0->unknown_84_[1].unknown_1c_0_ == 0)
        {
            memset(arg0->unknown_1c_, 0, Enum_ov023_021ec480_2400);
            AppendText_02042058(arg0->unknown_1c_, ((StringList*)((Struct_0201099c_3*)arg0->unknown_4_))->GetString(1000));
            AppendText_02042058(arg0->unknown_1c_, ((StringList*)((Struct_0201099c_3*)arg0->unknown_4_))->GetString(1002));
            messageWindow->isOpen_998_ = 1;
#if defined(jpn)
            StartMessage_0204500c(messageWindow, arg0->unknown_1c_, 0);
#else
            StartMessage_0204500c(messageWindow, arg0->unknown_1c_, 0, 0xe3);
#endif
            messageWindow->unknown_19b2_ = 0;
            messageWindow->unknown_19c8_ = 0;
            messageWindow->unknown_19ae_ = 0;
        }
        else
        {
            OpenAccoladesUnlockedWindow_ov023_021ed600(arg0);
            unsigned char windowIds[2];
            *(Struct_ov023_021ec480_2*)windowIds = *(Struct_ov023_021ec480_2*)&data_ov023_021fd844[4];
            for (int i = 0; i < 2; i++)
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)arg0->unknown_c4_, windowIds[i], 0);
        }
        QueueJingle_0209c830((MusicManager_02109bf4_2*)gMusicManager_02109bf4, 0x40);
        arg0->unknown_432_++;
    }
    if (step == 8)
    {
        messageWindow->unknown_19ae_ = 0;
        if (IsJinglePlaying_0209ca2c(gMusicManager_02109bf4))
            return;
        arg0->unknown_432_++;
        step++;
    }
    if (step == 9)
    {
        if (arg0->unknown_438_ & GUIDE_WINDOW_UNK_800)
        {
            if (inline_ov023_021ec480(arg0))
            {
                arg0->unknown_432_++;
                step++;
            }
        }
        else
        {
            step = 11;
            arg0->unknown_432_ = 11;
        }
    }
    if (step == 10)
    {
        memset(arg0->unknown_1c_, 0, Enum_ov023_021ec480_2400);
        AppendText_02042058(arg0->unknown_1c_, ((StringList*)((Struct_0201099c_3*)arg0->unknown_4_))->GetString(1001));
        AppendText_02042058(arg0->unknown_1c_, ((StringList*)((Struct_0201099c_3*)arg0->unknown_4_))->GetString(1002));
        messageWindow->isOpen_998_ = 1;
#if defined(jpn)
        StartMessage_0204500c(messageWindow, arg0->unknown_1c_, 0);
#else
        StartMessage_0204500c(messageWindow, arg0->unknown_1c_, 0, 0xe3);
#endif
        messageWindow->unknown_19b2_ = 0;
        messageWindow->unknown_19c8_ = 0;
        messageWindow->unknown_19ae_ = 0;
        QueueJingle_0209c830((MusicManager_02109bf4_2*)gMusicManager_02109bf4, 0x40);
        arg0->unknown_432_++;
    }
    if (step == 11)
    {
        messageWindow->unknown_19ae_ = 0;
        if (IsJinglePlaying_0209ca2c(gMusicManager_02109bf4))
            return;
        if (!inline_ov023_021ec480(arg0))
            return;
        if (arg0->unknown_84_[1].unknown_1c_0_ == 0)
        {
            ResetMessageWindow_02043204((char*)messageWindow);
            arg0->unknown_431_ = 2;
            arg0->unknown_432_ = 0;
            return;
        }
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)arg0->unknown_c4_, 0);
        arg0->unknown_431_ = 2;
        arg0->unknown_432_ = 0;
    }
}
