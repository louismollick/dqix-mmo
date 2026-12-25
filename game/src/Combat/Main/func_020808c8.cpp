#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char*);

struct StringList_02072a68_2;
struct MenuLayoutTextEntryList_0207f524 {
    void* pEntries_0_;
    short count_4_;
    short unknown_6_;
};

struct Struct_020808c8 {
    StringList_02072a68_2* pStringList_0_;
    MenuLayoutTextEntryList_0207f524 textEntries_4_;
};

extern "C" void* FindMenuLayoutTextEntry_0207f6ac(struct MenuLayoutTextEntryList_0207f524* textEntries, int textId);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" int GetFontForFontSize_02042190(int fontSize);
extern "C" int func_020420e8(void* arg0, int arg1);

struct Struct_020808c8_2 {
    const char* pText_0_;
    char unknown_4_[0xa - 4];
    short width_a_;
    short height_c_;
    short stringId_e_;
    char unknown_10_[0x12 - 0x10];
    unsigned char entryType_12_;
    unsigned char fontSize_13_0_ : 4;
    unsigned char unknown_13_4_ : 4;
};

// USA: GetMenuLayoutTextSize_020808c8

extern "C" ARM void GetMenuLayoutTextSize_020808c8(void* menuLayout, int textId, short* outWidth, short* outHeight) {
    Struct_020808c8* layout = static_cast<Struct_020808c8*>(menuLayout);
    struct Struct_020808c8_2* textEntry = (struct Struct_020808c8_2*)FindMenuLayoutTextEntry_0207f6ac(&layout->textEntries_4_, textId);
    if (textEntry == NULL) {
        return;
    }

#if !defined(jpn)
    int font = GetFontForFontSize_02042190(textEntry->fontSize_13_0_);
#endif
    int entryType = textEntry->entryType_12_;

    switch (entryType) {
    case 0: {
        void* text = FindStringInList_02072a68(layout->pStringList_0_, textEntry->stringId_e_);
        if (text == NULL) {
            return;
        }
#if defined(jpn)
        int characterCount = func_020d2ff0((const char*)text) >> 1;
        int fontSize = textEntry->fontSize_13_0_;
        *outWidth = (short)(characterCount * fontSize);
#else
        *outWidth = (short)func_020420e8(text, font);
#endif
        *outHeight = textEntry->fontSize_13_0_;
        break;
    }
    case 1:
        *outWidth = textEntry->width_a_;
        *outHeight = textEntry->height_c_;
        break;
    case 4: {
        if (textEntry->pText_0_ == NULL) {
            return;
        }
#if defined(jpn)
        int characterCount = func_020d2ff0(textEntry->pText_0_) >> 1;
        int fontSize = textEntry->fontSize_13_0_;
        *outWidth = (short)(characterCount * fontSize);
#else
        *outWidth = (short)func_020420e8(const_cast<char*>(textEntry->pText_0_), font);
#endif
        *outHeight = textEntry->fontSize_13_0_;
        break;
    }
    default:
        *outHeight = 0;
        *outWidth = 0;
        break;
    }
}
