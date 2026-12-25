#if defined(jpn)
#define func_0204f7e8 func_02050cc0
#endif
#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct Struct_ov023_021f8240_8
{
    int x_0_;
    int y_4_;
    int unknown_8_;
};

class Struct_ov023_021f8240
{
public:
    unsigned short unknown_4_;
    unsigned short id_6_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
    unsigned char flags_c_;
    char unknown_d_[3];
    const char* unknown_10_;
    Struct_ov023_021f8240* unknown_14_;
    Struct_ov023_021f8240* unknown_18_;
    int unknown_1c_;

    virtual void inline_ov023_021f8240_38();
    virtual void inline_ov023_021f8240_39();
    virtual void inline_ov023_021f8240_40();
    virtual void inline_ov023_021f8240_41();
    virtual void inline_ov023_021f8240_42();
    virtual void inline_ov023_021f8240_43();
    virtual void inline_ov023_021f8240_44();
    virtual void inline_ov023_021f8240_45();
    virtual Struct_ov023_021f8240_8 inline_ov023_021f8240_46();
    virtual void inline_ov023_021f8240_47();
    virtual void inline_ov023_021f8240_48();
    virtual void inline_ov023_021f8240_49();
    virtual void inline_ov023_021f8240_50();
    virtual void inline_ov023_021f8240_51();
    virtual void inline_ov023_021f8240_52();
    virtual void inline_ov023_021f8240_53();
    virtual void inline_ov023_021f8240_54();
    virtual void inline_ov023_021f8240_55();
    virtual void inline_ov023_021f8240_56();
    virtual void inline_ov023_021f8240_57();
    virtual void inline_ov023_021f8240_58();
    virtual void inline_ov023_021f8240();
    virtual void inline_ov023_021f8240_2();
    virtual void inline_ov023_021f8240_3();
    virtual void inline_ov023_021f8240_4();
    virtual void inline_ov023_021f8240_5();
    virtual void inline_ov023_021f8240_6();
    virtual void inline_ov023_021f8240_7();
    virtual void inline_ov023_021f8240_8();
    virtual void inline_ov023_021f8240_9();
    virtual void inline_ov023_021f8240_10();
    virtual void inline_ov023_021f8240_11();
    virtual void inline_ov023_021f8240_12();
    virtual void inline_ov023_021f8240_13();
    virtual void inline_ov023_021f8240_14();
    virtual void inline_ov023_021f8240_15();
    virtual void inline_ov023_021f8240_16();
    virtual void inline_ov023_021f8240_17();
    virtual void inline_ov023_021f8240_18();
    virtual void inline_ov023_021f8240_19();
    virtual void inline_ov023_021f8240_20();
    virtual void inline_ov023_021f8240_21();
    virtual void inline_ov023_021f8240_22();
    virtual void inline_ov023_021f8240_23();
    virtual void inline_ov023_021f8240_24();
    virtual void inline_ov023_021f8240_25();
    virtual void inline_ov023_021f8240_26();
    virtual void inline_ov023_021f8240_27();
    virtual void inline_ov023_021f8240_28();
    virtual void inline_ov023_021f8240_29();
    virtual void inline_ov023_021f8240_30();
    virtual void inline_ov023_021f8240_31();
    virtual void inline_ov023_021f8240_32();
    virtual void inline_ov023_021f8240_33();
    virtual void inline_ov023_021f8240_34();
    virtual unsigned char inline_ov023_021f8240_35();
    virtual void inline_ov023_021f8240_36(int);
    virtual int inline_ov023_021f8240_37();
};

class Struct_ov023_021f8240_2 : public Struct_ov023_021f8240
{
public:
    const char* pText_20_;
    Struct_ov023_021f8240_8 unknown_24_;
    short unknown_30_;
    short unknown_32_;
    unsigned short windowId_34_;
    unsigned short stringListId_36_;
    short stringId_38_;
    unsigned short unknown_3a_;
    unsigned short unknown_3c_;
    unsigned short unknown_3e_;
    unsigned short unknown_40_;
    short xOffset_42_;
    unsigned char fontSize_44_0_ : 4;
    unsigned char unknown_44_4_ : 4;
    unsigned char unknown_45_0_ : 1;
#if defined(jpn)
    unsigned char alignment_45_1_ : 7;
#else
    unsigned char alignment_45_1_ : 6;
    unsigned char isCapitalized_45_7_ : 1;
#endif
};

class Struct_ov023_021f8240_3 : public Struct_ov023_021f8240
{
public:
    Struct_ov023_021f8240_8 unknown_20_;
    int unknown_2c_;
    unsigned short windowId_30_;
    unsigned short unknown_32_;
    unsigned short unknown_34_;
    unsigned short unknown_36_;
    unsigned short unknown_38_;
    unsigned char fontSize_3a_0_ : 4;
    unsigned char unknown_3a_4_ : 4;
    unsigned char isRightAligned_3b_;
    unsigned char digitCount_3c_;
    unsigned char isZeroPadded_3d_;
};

class Struct_ov023_021f8240_4 : public Struct_ov023_021f8240
{
public:
    char unknown_20_[4];
    unsigned short windowId_24_;
    unsigned short unknown_26_;
    unsigned short unknown_28_;
    unsigned short unknown_2a_;
    unsigned short unknown_2c_;
    unsigned char unknown_2e_;
};

struct Struct_ov023_021f8240_5
{
    char unknown_0_[0xb4];
    short characterAdvance_b4_;
    short lineHeight_b6_;
    char unknown_b8_[0xe0 - 0xb8];
};

class Struct_ov023_021f8240_6 : public Struct_ov023_021f8240
{
public:
    Struct_ov023_021f8240_5 textWindow_20_;
    unsigned short unknown_100_;
    unsigned short unknown_102_;
    short unknown_104_;
    short unknown_106_;
    unsigned char unknown_108_;
    char unknown_109_;
    unsigned char unknown_10a_;
    char unknown_10b_;
    unsigned short characterSpacing_10c_;
    unsigned short lineSpacing_10e_;
};

struct Struct_ov023_021f68b8;
struct StringList_02072a68_2;
struct Struct_ov023_021f8240_7;

extern "C" Struct_ov023_021f68b8* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" Struct_ov023_021f8240* GetMenuObjectByIndex_ov023_021f68b8(Struct_ov023_021f68b8* objectList, int index);
extern "C" unsigned short func_ov023_021f6f10(Struct_ov023_021f8240* arg0);
extern "C" Struct_ov023_021f8240* FindMenuObjectById_ov023_021f6880(Struct_ov023_021f68b8* objectList, int id);
extern "C" StringList_02072a68_2* GetMenuObjectStringList_ov023_021fa598(Struct_ov023_021f8240* object);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" int GetFontForFontSize_02042190(int fontSize);
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void func_02046608(void* arg0, int, const char* arg2, char* arg3, int, int, unsigned char);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" void func_0204f41c(Struct_ov023_021f8240_5* arg0, short arg1, short arg2, const char* arg3, unsigned char arg4,
                              unsigned char arg5, unsigned short* arg6, unsigned short* arg7, int);
extern "C" void func_ov023_021f8c48(unsigned char*, unsigned short);
extern "C" void func_ov023_021f8c58(unsigned char*, unsigned short);
extern "C" void func_0204f7e8(Struct_ov023_021f8240_5* arg0, short arg1, short arg2, int arg3, unsigned char arg4,
                              unsigned char arg5, unsigned short* arg6, unsigned short* arg7, int, int, int, int);
extern "C" void func_ov023_021fbcb0(Struct_ov023_021f8240_3* arg0, unsigned short arg1);
extern "C" void func_ov023_021fbcb8(void* arg0, unsigned short arg1);
extern "C" unsigned short func_ov023_021fc4fc(Struct_ov023_021f8240_4* arg0);
extern "C" unsigned short func_ov023_021fc504(Struct_ov023_021f8240_7* arg0);
extern "C" void FillTextWindowRect_0204f914(Struct_ov023_021f8240_5* textWindow, unsigned char colorIndex, short left, short top, short right,
                              short bottom);
extern "C" Struct_ov023_021f8240* GetNextMenuObject_ov023_021f6f18(void* object);

#if defined(jpn)
extern "C" int func_020d2ff0(const char*);
extern "C" void func_02050678(Struct_ov023_021f8240_5*, short, short, const char*, int, unsigned char, unsigned short*, unsigned short*);
#endif

// USA: DrawMenuWindowContents_ov023_021f8240
extern "C" ARM void DrawMenuWindowContents_ov023_021f8240(Struct_ov023_021f8240_6* window, void* menu)
{
#if defined(jpn)
    short var0 = *(short*)((char*)window + 0xc8) * 8;
#endif
    Struct_ov023_021f68b8* objectList = GetMenuObjectList_ov011_021849c8(menu);
    for (Struct_ov023_021f8240* object = GetMenuObjectByIndex_ov023_021f68b8(objectList, 0); object != NULL;
         object = GetNextMenuObject_ov023_021f6f18(object))
    {
        int drawKind = 0;
        if (!(object->flags_c_ & 8))
        {
            switch (func_ov023_021f6f10(object))
            {
            case 8:
                drawKind = 1;
                break;
            case 15:
                drawKind = 2;
                break;
            case 19:
                drawKind = 3;
                break;
            }
        }
        if (drawKind == 1)
        {
            Struct_ov023_021f8240_2* textLabel = (Struct_ov023_021f8240_2*)object;
            int font;
#if !defined(jpn)
            const char* text;
#endif
            int isCapitalized;
#if defined(jpn)
            unsigned char fontSize;
#else
            unsigned char fontSize;
#endif
            if (textLabel->windowId_34_ != window->id_6_)
                continue;
#if defined(jpn)
            const char* text = textLabel->pText_20_;
#else
            text = textLabel->pText_20_;
#endif
            if (text == NULL)
            {
                Struct_ov023_021f8240* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, textLabel->stringListId_36_);
                if (stringListObject != NULL && func_ov023_021f6f10(stringListObject) == 4)
                    text = FindStringInList_02072a68(GetMenuObjectStringList_ov023_021fa598(stringListObject), textLabel->stringId_38_);
            }
            if (text == NULL)
                continue;
            Struct_ov023_021f8240_8 labelPosition = textLabel->inline_ov023_021f8240_46();
            fontSize = textLabel->fontSize_44_0_;
            unsigned char textColorIndex = textLabel->inline_ov023_021f8240_35();
            short characterAdvance = window->characterSpacing_10c_ + fontSize;
            short lineHeight = window->lineSpacing_10e_ + fontSize;
            window->textWindow_20_.characterAdvance_b4_ = characterAdvance;
            window->textWindow_20_.lineHeight_b6_ = lineHeight;
#if defined(jpn)
            short var14 = textLabel->xOffset_42_;
            int var15 = func_020d2ff0(text);
            int var16 = (var15 * fontSize) >> 1;
            switch (textLabel->alignment_45_1_)
            {
            case 1: labelPosition.x_0_ = var14 * 4096; break;
            case 3: labelPosition.x_0_ = ((var0 - var16) >> 1) * 4096; break;
            case 2: labelPosition.x_0_ = (var14 + (var0 - var16)) * 4096; break;
            }
            int var17 = labelPosition.x_0_ / 4096.0f;
            int var18 = labelPosition.y_4_ / 4096.0f;
#else
            isCapitalized = textLabel->isCapitalized_45_7_;
            font = GetFontForFontSize_02042190(textLabel->fontSize_44_0_);
            char capitalizedText[0x100] = {0};
            char formattedText[0x100] = {0};
            if (isCapitalized)
            {
                CopyCapitalizedText_0206819c(text, capitalizedText, font);
                func_02046608(GetMessageWindow_020421a0(), 10, capitalizedText, formattedText, 0x400, 0, 0);
                text = formattedText;
            }
            int textWidth = func_020420e8(text, font);
            int textX = labelPosition.x_0_ / 4096.0f;
            int textY = labelPosition.y_4_ / 4096.0f;
            switch (textLabel->alignment_45_1_)
            {
            case 1:
                break;
            case 3:
                textX -= textWidth >> 1;
                break;
            case 2:
                textX -= textWidth;
                break;
            }
#endif
            unsigned short drawnTextWidth;
            unsigned short drawnTextHeight;
#if defined(jpn)
            func_02050678(&window->textWindow_20_, var17, var18, text, fontSize, textColorIndex, &drawnTextWidth, &drawnTextHeight);
#else
            func_0204f41c(&window->textWindow_20_, textX, textY, text, fontSize, textColorIndex, &drawnTextWidth, &drawnTextHeight, 0);
#endif
            func_ov023_021f8c48((unsigned char*)textLabel, drawnTextWidth);
            func_ov023_021f8c58((unsigned char*)textLabel, drawnTextHeight);
        }
        else if (drawKind == 2)
        {
            Struct_ov023_021f8240_3* numberLabel = (Struct_ov023_021f8240_3*)object;
            if (numberLabel->windowId_30_ != window->id_6_)
                continue;
            unsigned char numberFontSize = numberLabel->fontSize_3a_0_;
            int value = numberLabel->inline_ov023_021f8240_37();
            unsigned char isRightAligned = numberLabel->isRightAligned_3b_;
            unsigned char digitCount = numberLabel->digitCount_3c_;
            unsigned char numberColorIndex = numberLabel->inline_ov023_021f8240_35();
            Struct_ov023_021f8240_8 numberPosition = numberLabel->inline_ov023_021f8240_46();
            unsigned char isZeroPadded = numberLabel->isZeroPadded_3d_;
            window->textWindow_20_.characterAdvance_b4_ = numberFontSize;
            window->textWindow_20_.lineHeight_b6_ = numberFontSize + 1;
            int numberX = numberPosition.x_0_ / 4096.0f;
            int numberY = numberPosition.y_4_ / 4096.0f;
            unsigned short drawnNumberWidth;
            unsigned short drawnNumberHeight;
            func_0204f7e8(&window->textWindow_20_, numberX, numberY, value, numberFontSize, numberColorIndex, &drawnNumberWidth, &drawnNumberHeight, isRightAligned, digitCount, 0, isZeroPadded);
            func_ov023_021fbcb0(numberLabel, drawnNumberWidth);
            func_ov023_021fbcb8(numberLabel, drawnNumberHeight);
        }
        else if (drawKind == 3)
        {
            Struct_ov023_021f8240_4* filledRect = (Struct_ov023_021f8240_4*)object;
            if (filledRect->windowId_24_ != window->id_6_)
                continue;
            unsigned char rectColorIndex = filledRect->inline_ov023_021f8240_35();
            Struct_ov023_021f8240_8 rectPosition = filledRect->inline_ov023_021f8240_46();
            unsigned short left = rectPosition.x_0_ / 4096.0f;
            unsigned short top = rectPosition.y_4_ / 4096.0f;
            unsigned short right = func_ov023_021fc4fc(filledRect) + left;
            unsigned short bottom = func_ov023_021fc504((Struct_ov023_021f8240_7*)filledRect) + top;
            FillTextWindowRect_0204f914(&window->textWindow_20_, rectColorIndex, left, top, right, bottom);
        }
    }
}
