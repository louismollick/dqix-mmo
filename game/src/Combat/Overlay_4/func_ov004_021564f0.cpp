#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

#if defined(jpn)
#define func_ov024_021f6f10 func_ov023_021f6f10
extern "C" int func_ov023_021f6f10(void* arg0);
#endif

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov024_021f6f10(void* arg0);
extern "C" int GetMenuObjectStringList_ov023_021fa598(void*);
extern "C" int GetMenuGridCursorIndex_ov023_021f9bc8(void*);
extern "C" void RedrawMenuWindow_ov023_021f809c(void* window, void* menu);

extern "C" int GetMessageWindow_020421a0(void);

struct AccoladeEntry_020a15bc_2 { unsigned int id_0_0_ : 9; unsigned int unknown_1_1_ : 23; unsigned int pText_4_; unsigned int unknown_8_; };
struct AccoladeTable_020a15bc { struct AccoladeEntry_020a15bc_2* pEntries_0_; unsigned short unknown_4_; unsigned short count_6_; };
extern "C" struct AccoladeEntry_020a15bc_2* FindAccolade_020a15bc(struct AccoladeTable_020a15bc* table, int accoladeId);

struct StringListEntry_02072a68 { short id_0_; void* pText_4_; };
struct StringList_02072a68_2 { struct StringListEntry_02072a68* unknown_0_; short capacity_4_; };
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);

extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" int AppendText_02042058(char* buffer, const char* text);

extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" int func_02046608(void* arg0, int arg1, unsigned int arg2, void* arg3, int arg4, int arg5, unsigned char arg6);

#if defined(jpn)
struct Struct_ov004_021707c8 { char unknown_0_[4]; short* pAccoladeIds_8_; struct AccoladeTable_020a15bc* unknown_8_; };
extern "C" void func_02041f50(void* arg0, char* arg1);
extern "C" void AppendFontSizeTag_02041d9c(char* buffer, int fontSize);
extern "C" int func_020d2ff0(const char* arg0);
extern "C" void SetMenuWindowTextSpacing_ov023_021f8960(char* window, short characterSpacing, unsigned short lineSpacing);
#else
struct Struct_ov004_021707c8 { char unknown_0_[8]; short* pAccoladeIds_8_; struct AccoladeTable_020a15bc* pAccoladeTable_c_; };
#endif
extern Struct_ov004_021707c8 data_ov004_021707c8;

// USA: ShowSelectedAccolade_ov004_021564f0
extern "C" ARM int ShowSelectedAccolade_ov004_021564f0(void* menu) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);

    void* grid = FindMenuObjectById_ov023_021f6880(objectList, 3);
    if (!grid) {
        return 0;
    }
    if (func_ov024_021f6f10(grid) != 7) {
        return 0;
    }

    short page = *(short*)((char*)grid + 0x5c);
    short pageCount = *(short*)((char*)grid + 0x5e);

    void* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, 0xb);
    if (!stringListObject) {
        return 0;
    }
    if (func_ov024_021f6f10(stringListObject) != 4) {
        return 0;
    }

    struct StringList_02072a68_2* stringList = (struct StringList_02072a68_2*)GetMenuObjectStringList_ov023_021fa598(stringListObject);
    if (!data_ov004_021707c8.pAccoladeIds_8_) {
        return 0;
    }

#if defined(jpn)
    int selectedIndex = GetMenuGridCursorIndex_ov023_021f9bc8(grid) + (short)(page * 16);
    short accoladeId = data_ov004_021707c8.pAccoladeIds_8_[selectedIndex];

    struct AccoladeEntry_020a15bc_2* accolade = FindAccolade_020a15bc(data_ov004_021707c8.unknown_8_, accoladeId);
    if (accolade != NULL) {

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    char* textBuffer = *(char**)((char*)messageWindow + 0x28);

    void* nameLabel = FindMenuObjectById_ov023_021f6880(objectList, 0x82);
    if (!nameLabel) {
        return 0;
    }
    if (func_ov024_021f6f10(nameLabel) != 8) {
        return 0;
    }

    *(void**)((char*)nameLabel + 0x20) = 0;
    if (accoladeId > 0) {
        memset(textBuffer, 0, 0x800);
        void* accoladeName = FindStringInList_02072a68(stringList, accoladeId);
        func_02041f50(accoladeName, textBuffer + 0x700);
        int nameLength = func_020d2ff0(textBuffer + 0x700);
        int nameX = (0x80 - (nameLength / 2) * 12) / 2;
        int nameY = 6;
        if (nameLength != func_020d2ff0((const char*)accoladeName)) {
            nameY = 8;
        }
        AppendFontSizeTag_02041d9c(textBuffer, 0xc);
        AppendPositionTag_02041a90(textBuffer, nameX, nameY);
        AppendText_02042058(textBuffer, (const char*)accoladeName);
        *(void**)((char*)nameLabel + 0x20) = textBuffer;
    }

    void* nameWindow = FindMenuObjectById_ov023_021f6880(objectList, 0x35);
    if (!nameWindow) {
        return 0;
    }
    if (func_ov024_021f6f10(nameWindow) != 6) {
        return 0;
    }
    *(short*)((char*)nameWindow + 0x104) = page;
    *(short*)((char*)nameWindow + 0x106) = pageCount;
    RedrawMenuWindow_ov023_021f809c(nameWindow, menu);

    void* descriptionLabel = FindMenuObjectById_ov023_021f6880(objectList, 0x83);
    if (!descriptionLabel) {
        return 0;
    }
    if (func_ov024_021f6f10(descriptionLabel) != 8) {
        return 0;
    }

    *(void**)((char*)descriptionLabel + 0x20) = 0;
    if (accoladeId > 0) {
        *(void**)((char*)descriptionLabel + 0x20) = (void*)accolade->pText_4_;
    }

    void* descriptionWindow = FindMenuObjectById_ov023_021f6880(objectList, 0x36);
    if (!descriptionWindow) {
        return 0;
    }
    if (func_ov024_021f6f10(descriptionWindow) != 6) {
        return 0;
    }
    SetMenuWindowTextSpacing_ov023_021f8960((char*)descriptionWindow, 0, 8);
    *(short*)((char*)descriptionWindow + 0x104) = page;
    *(short*)((char*)descriptionWindow + 0x106) = pageCount;
    RedrawMenuWindow_ov023_021f809c(descriptionWindow, menu);

    }
#else
    int selectedIndex = GetMenuGridCursorIndex_ov023_021f9bc8(grid) + (short)(page * 12);
    short accoladeId = data_ov004_021707c8.pAccoladeIds_8_[selectedIndex];

    struct AccoladeEntry_020a15bc_2* accolade = FindAccolade_020a15bc(data_ov004_021707c8.pAccoladeTable_c_, accoladeId);
    if (accolade != NULL) {

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    char* textBuffer = *(char**)((char*)messageWindow + 0x5c);

    void* nameLabel = FindMenuObjectById_ov023_021f6880(objectList, 0x82);
    if (!nameLabel) {
        return 0;
    }
    if (func_ov024_021f6f10(nameLabel) != 8) {
        return 0;
    }

    *(void**)((char*)nameLabel + 0x20) = 0;
    if (accoladeId > 0) {
        memset(textBuffer, 0, 0x960);
        void* accoladeName = FindStringInList_02072a68(stringList, accoladeId);
        int freeWidth = 0xa0 - func_020420e8(accoladeName, 1);
        int nameX = freeWidth / 2;
        if (nameX < 0) {
            nameX = 0;
        }
        AppendPositionTag_02041a90(textBuffer, nameX, 6);
        if (accoladeName) {
            AppendText_02042058(textBuffer, (const char*)accoladeName);
        }
        *(void**)((char*)nameLabel + 0x20) = textBuffer;
    }

    void* nameWindow = FindMenuObjectById_ov023_021f6880(objectList, 0x35);
    if (!nameWindow) {
        return 0;
    }
    if (func_ov024_021f6f10(nameWindow) != 6) {
        return 0;
    }
    *(short*)((char*)nameWindow + 0x104) = page;
    *(short*)((char*)nameWindow + 0x106) = pageCount;
    RedrawMenuWindow_ov023_021f809c(nameWindow, menu);

    void* descriptionLabel = FindMenuObjectById_ov023_021f6880(objectList, 0x83);
    if (!descriptionLabel) {
        return 0;
    }
    if (func_ov024_021f6f10(descriptionLabel) != 8) {
        return 0;
    }

    *(void**)((char*)descriptionLabel + 0x20) = 0;
    if (accoladeId > 0) {
        memset(textBuffer, 0, 0x960);
        func_02046608(messageWindow, 0xc, accolade->pText_4_, textBuffer, 0xe3, 0, 1);
        *(void**)((char*)descriptionLabel + 0x20) = textBuffer;
    }

    void* descriptionWindow = FindMenuObjectById_ov023_021f6880(objectList, 0x36);
    if (!descriptionWindow) {
        return 0;
    }
    if (func_ov024_021f6f10(descriptionWindow) != 6) {
        return 0;
    }
    *(short*)((char*)descriptionWindow + 0x104) = page;
    *(short*)((char*)descriptionWindow + 0x106) = pageCount;
    RedrawMenuWindow_ov023_021f809c(descriptionWindow, menu);

    }
#endif
    return 0;
}
