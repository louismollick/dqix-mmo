#include <globaldefs.h>

#if defined(jpn)
#define func_02069fec func_02069ecc
#define PrepareLineMode 8
#else
#define PrepareLineMode 0
#endif
#include <std_library_functions.h>

extern "C" void __clear(void* arg0, unsigned long arg1);

struct Struct_0204500c_5
{
#if defined(jpn)
    char unknown_0_[0x17e0];
#else
    char unknown1_0_[0x19b0];
#endif
    unsigned char isTextDrawEnabled_19b0_;
};

struct Struct_ov015_0219050c
{
    char name_0_[0x18];
    int frameRate_18_;
};

struct Struct_02029634;
struct Struct_ov015_0218f3c4_2;
struct Struct_ov015_0218f408_2;

struct Struct_ov015_0218c03c_2
{
    char pScene_0_[0x34];
    unsigned short triangleCount_34_;
    unsigned short quadCount_36_;
    short motionEntryIndex_38_;
};

struct Struct_ov015_0219050c_2
{
    char unknown_0_[0x30];
    Struct_ov015_0218c03c_2* pCurrentModel_30_;
    char unknown_34_[0x194 - 0x34];
    int menuMode_194_;
    char unknown_198_[0x1a0 - 0x198];
    unsigned char isMemoryViewEnabled_1a0_;
    char unknown_1a1_[0x24c - 0x1a1];
    float fps_24c_;
    char unknown_250_[0x2c4 - 0x250];
    char textMenu_2c4_[0x80];
};

extern "C" Struct_0204500c_5* GetMessageWindow_020421a0();
extern "C" void func_02069fec(Struct_0204500c_5* arg0, const char* arg1, char* arg2);
#if defined(jpn)
extern "C" int ConvertTextToMessageGlyphs_02045d14(Struct_0204500c_5* arg0, const char* arg1, unsigned short* arg2, int arg3);
#else
extern "C" void ConvertTextToMessageGlyphs_02045d14(Struct_0204500c_5* window, const char* text, unsigned short* glyphCodes, int font);
#endif
#if defined(jpn)
extern "C" void func_02046c78(Struct_0204500c_5* arg0, unsigned short* arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
#else
extern "C" void func_02045f3c(Struct_0204500c_5* arg0, unsigned short* arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9);
#endif
extern "C" void* GetTextMenuEntry_0202a9ac(Struct_02029634* menu, int index);
extern "C" void* GetTextMenuEntryText_02029560(void* entry);
extern "C" Struct_ov015_0219050c* GetViewerAnimationRecord_ov015_0218f39c(Struct_ov015_0218c03c_2* model, void* animationName);
extern "C" float func_ov015_0218f3c4(Struct_ov015_0218f3c4_2* arg0);
extern "C" float func_ov015_0218f408(Struct_ov015_0218f408_2* arg0);
extern "C" void func_ov015_0218f794(Struct_ov015_0218c03c_2* arg0);

extern const char data_ov015_02194256[];
extern const char gTriangleCountFormat_ov015_02194261[];
extern const char gQuadCountFormat_ov015_0219426a[];
extern const char gBracketedAnimationNameFormat_ov015_02194273[];
extern const char gAnimationFrameRateFormat_ov015_0219427b[];
extern const char gAnimationFrameFormat_ov015_02194288[];
extern const char gNormalizedAnimationTimeFormat_ov015_02194295[];

#define PREPARE_TEXT()                                                    \
    {                                                                     \
        memset(glyphCodes, 0, sizeof(glyphCodes));                                    \
        Struct_0204500c_5* system = GetMessageWindow_020421a0();     \
        char converted[0x40] = {};                                        \
        func_02069fec(system, text, converted);                           \
        ConvertTextToMessageGlyphs_02045d14(system, converted, glyphCodes, PrepareLineMode);          \
    }

#if defined(jpn)
#define DRAW_LINE(x, y, color)                                                     \
    {                                                                              \
        messageWindow->isTextDrawEnabled_19b0_ = 1;                                                    \
        func_02046c78(messageWindow, &glyphCodes[1], x, y, color, 8, 0x14, 0);                  \
    }
#else
#define DRAW_LINE(x, y, color)                                                     \
    {                                                                              \
        messageWindow->isTextDrawEnabled_19b0_ = 1;                                                    \
        func_02045f3c(messageWindow, &glyphCodes[1], x, y, color, 8, 0x14, 0, 1, 0x11);       \
    }
#endif

// USA: DrawViewerInfoText_ov015_0219050c
extern "C" ARM void DrawViewerInfoText_ov015_0219050c(Struct_ov015_0219050c_2* scene)
{
    char text[0x20];
    unsigned short glyphCodes[0x20];

    Struct_0204500c_5* messageWindow = GetMessageWindow_020421a0();
    sprintf(text, data_ov015_02194256, (double)(scene->fps_24c_));
    PREPARE_TEXT();
    DRAW_LINE(0, 0xa0, 0x7fff);
    unsigned short triangleCount = 0;
    if (scene->pCurrentModel_30_ != NULL)
        triangleCount = scene->pCurrentModel_30_->triangleCount_34_;
    sprintf(text, gTriangleCountFormat_ov015_02194261, triangleCount);
    PREPARE_TEXT();
    DRAW_LINE(0, 0xaa, 0x7fff);
    unsigned short quadCount = 0;
    if (scene->pCurrentModel_30_ != NULL)
        quadCount = scene->pCurrentModel_30_->quadCount_36_;
    sprintf(text, gQuadCountFormat_ov015_0219426a, quadCount);
    PREPARE_TEXT();
    messageWindow->isTextDrawEnabled_19b0_ = 1;
#if defined(jpn)
    if (quadCount != 0)
        func_02046c78(messageWindow, &glyphCodes[1], 0, 0xb4, 0x1f, 8, 0x14, 0);
    else
        func_02046c78(messageWindow, &glyphCodes[1], 0, 0xb4, 0x7fff, 8, 0x14, 0);
#else
    if (quadCount != 0)
        func_02045f3c(messageWindow, &glyphCodes[1], 0, 0xb4, 0x1f, 8, 0x14, 0, 1, 0x11);
    else
        func_02045f3c(messageWindow, &glyphCodes[1], 0, 0xb4, 0x7fff, 8, 0x14, 0, 1, 0x11);
#endif
    if (scene->menuMode_194_ == 1)
    {
        void* textMenuEntry = GetTextMenuEntry_0202a9ac((Struct_02029634*)&scene->textMenu_2c4_, scene->pCurrentModel_30_->motionEntryIndex_38_);
        if (textMenuEntry == NULL)
            return;
        Struct_ov015_0219050c* animationRecord = GetViewerAnimationRecord_ov015_0218f39c(scene->pCurrentModel_30_, GetTextMenuEntryText_02029560(textMenuEntry));
        if (animationRecord == NULL)
            return;
        sprintf(text, gBracketedAnimationNameFormat_ov015_02194273, animationRecord->name_0_);
        PREPARE_TEXT();
        DRAW_LINE(0x96, 0x96, 0x7fff);
        sprintf(text, gAnimationFrameRateFormat_ov015_0219427b, (double)(animationRecord->frameRate_18_ / 4096.0f));
        PREPARE_TEXT();
        DRAW_LINE(0xa0, 0xa0, 0x7fff);
        sprintf(text, gAnimationFrameFormat_ov015_02194288, (double)(func_ov015_0218f3c4((Struct_ov015_0218f3c4_2*)scene->pCurrentModel_30_)));
        PREPARE_TEXT();
        DRAW_LINE(0xa0, 0xaa, 0x7fff);
        sprintf(text, gNormalizedAnimationTimeFormat_ov015_02194295, (double)(func_ov015_0218f408((Struct_ov015_0218f408_2*)scene->pCurrentModel_30_)));
        PREPARE_TEXT();
        DRAW_LINE(0xa0, 0xb4, 0x7fff);
    }
    if (scene->isMemoryViewEnabled_1a0_ && scene->pCurrentModel_30_ != NULL)
        func_ov015_0218f794(scene->pCurrentModel_30_);
}
