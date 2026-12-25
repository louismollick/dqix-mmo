#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" int GetFontForFontSize_02042190(int fontSize);

struct Struct_ov004_0215e4e8 {
    char unknown_0_[0x20];
    void* pText_20_;
    char unknown_24_[0x36 - 0x24];
    unsigned short stringListId_36_;
    short stringId_38_;
    char unknown_3a_[0x44 - 0x3a];
    unsigned char fontSize_44_0_ : 4;
};

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" Struct_ov004_0215e4e8* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" unsigned int func_ov023_021f6f10(void* arg0);
extern "C" int func_020d2ff0(const char* arg0);
extern "C" void* GetMenuObjectStringList_ov023_021fa598(void* object);
extern "C" int func_020420e8(void* arg0, int arg1);

// USA: GetMenuTextLabelWidth_ov004_0215e4e8
extern "C" ARM int GetMenuTextLabelWidth_ov004_0215e4e8(void* menu, int id) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    Struct_ov004_0215e4e8* label = FindMenuObjectById_ov023_021f6880(objectList, id);
    if (!label) {
        return 0;
    }
    void* text = label->pText_20_;
    if (!text) {
        Struct_ov004_0215e4e8* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, label->stringListId_36_);
        if (func_ov023_021f6f10(stringListObject) == 4) {
            struct StringList_02072a68_2* stringList = (struct StringList_02072a68_2*)GetMenuObjectStringList_ov023_021fa598(stringListObject);
            text = FindStringInList_02072a68(stringList, label->stringId_38_);
        }
    }
    int width = 0;
    if (text) {
#if defined(jpn)
        unsigned int length = func_020d2ff0((const char*)text);
        width = (int)(length * label->fontSize_44_0_) >> 1;
#else
        width = func_020420e8(text, GetFontForFontSize_02042190(label->fontSize_44_0_));
#endif
    }
    return width;
}
