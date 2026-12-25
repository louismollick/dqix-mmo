#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
struct Struct_ov004_021707c8 { void* unknown_4_; void* unknown_8_; void* pAccoladeTable_c_; };
enum { Enum_ov004_02156a00_12 = 16, Enum_ov004_02156a00_0 = -0xc };
#else
struct Struct_ov004_021707c8 { void* unknown_0_; void* unknown_4_; void* unknown_8_; void* pAccoladeTable_c_; };
enum { Enum_ov004_02156a00_12 = 12, Enum_ov004_02156a00_0 = 0 };
#endif
extern Struct_ov004_021707c8 data_ov004_021707c8;
extern int gSoundEffectManager_02108760;

struct Struct_020a1698;
extern "C" void func_020a1698(struct Struct_020a1698*, void*);
extern "C" void func_020a1614(void* arg0, int arg1);
extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" short GetMenuGridCursorIndex_ov023_021f9bc8(void* grid);
extern "C" void* GetMenuObjectStringList_ov023_021fa598(void* object);
extern "C" void RedrawMenuWindow_ov023_021f809c(void* window, void* menu);
extern "C" void RefreshAccoladeList_ov004_021561b0(void* menu);
extern "C" void __clear(void* arg0, int arg1);
extern "C" ARM int GetEarnedAccoladeBits_020ac460(void* earnedBits);
struct MenuGrid_ov004_021549e4_5;
extern "C" void SetMenuGridCursorIndex_ov023_021f9bdc(struct MenuGrid_ov004_021549e4_5*, int);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760*, int, int);
struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2*, int);

struct Struct_ov004_02156a00 { unsigned int id_0_0_ : 9; char unknown_2_[4]; struct Struct_ov004_02156a00* pNext_8_; };
struct Struct_ov004_02156a00_2 { char unknown_0_[8]; struct Struct_ov004_02156a00* pSortedEntries_8_; char unknown_c_[4]; unsigned char sortOrder_10_; };
struct Struct_ov004_02156a00_3 { char unknown_0_[0x5c]; short page_5c_; short pageCount_5e_; };
struct Struct_ov004_02156a00_4 { char unknown_0_[0x49c]; unsigned char gender_49c_0_ : 1; };
struct Struct_ov004_02156a00_5 { char unknown_0_[0x150 + Enum_ov004_02156a00_0]; struct Struct_ov004_02156a00_4* pPartyMemberData_150_; };
struct Struct_ov004_02156a00_6 { char unknown_0_[0x20]; void* pText_20_; };
struct Struct_ov004_02156a00_7 { char unknown_0_[0x104]; short page_104_; short pageCount_106_; };

// USA: ToggleAccoladeSortOrder_ov004_02156a00
extern "C" ARM int ToggleAccoladeSortOrder_ov004_02156a00(void* menu) {
    int earnedBits[15];

    func_ov011_021845f8(menu, 4);
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    short pageCount;
    struct Struct_ov004_02156a00_3* grid = (struct Struct_ov004_02156a00_3*)FindMenuObjectById_ov023_021f6880(objectList, 3);
    if (grid == 0) {
        return 0;
    }
    if (func_ov023_021f6f10(grid) != 7) {
        return 0;
    }

    short pageStartIndex = grid->page_5c_ * Enum_ov004_02156a00_12;
    pageCount = grid->pageCount_5e_;
    int selectedIndex = GetMenuGridCursorIndex_ov023_021f9bc8(grid) + pageStartIndex;
    short selectedAccoladeId = ((short*)data_ov004_021707c8.unknown_8_)[selectedIndex];

    struct Struct_ov004_02156a00_5* protagonist = (struct Struct_ov004_02156a00_5*)GameState::GetInstance()->GetProtagonist();
    if (((struct Struct_ov004_02156a00_2*)data_ov004_021707c8.pAccoladeTable_c_)->sortOrder_10_ == 0 || ((struct Struct_ov004_02156a00_2*)data_ov004_021707c8.pAccoladeTable_c_)->sortOrder_10_ == 1) {
        func_020a1698((struct Struct_020a1698*)data_ov004_021707c8.pAccoladeTable_c_, (void*)(unsigned int)protagonist->pPartyMemberData_150_->gender_49c_0_);
    } else if (((struct Struct_ov004_02156a00_2*)data_ov004_021707c8.pAccoladeTable_c_)->sortOrder_10_ == 2) {
        func_020a1614(data_ov004_021707c8.pAccoladeTable_c_, ((struct Struct_ov004_02156a00_2*)data_ov004_021707c8.pAccoladeTable_c_)->sortOrder_10_);
    }

    memset(data_ov004_021707c8.unknown_4_, 0, 0x3c0);
    __clear(earnedBits, 0x3c);
    GetEarnedAccoladeBits_020ac460(earnedBits);

    int sortedCount = 0;
    for (struct Struct_ov004_02156a00* entry = ((struct Struct_ov004_02156a00_2*)data_ov004_021707c8.pAccoladeTable_c_)->pSortedEntries_8_; entry != 0; entry = entry->pNext_8_) {
        int accoladeId = entry->id_0_0_;
        if (earnedBits[accoladeId / 32] & (1 << (accoladeId % 32))) {
            ((short*)data_ov004_021707c8.unknown_4_)[sortedCount++] = (short)accoladeId;
        }
    }

    memcpy(data_ov004_021707c8.unknown_8_, data_ov004_021707c8.unknown_4_, 0x3c0);
    int sortedIndex = 0;
    for (int i = 0; i < 0x1e0; i++) {
        if (selectedAccoladeId == ((short*)data_ov004_021707c8.unknown_8_)[i]) {
            sortedIndex = i;
            break;
        }
    }

    grid->page_5c_ = (short)(sortedIndex / Enum_ov004_02156a00_12);
    grid->pageCount_5e_ = pageCount;
    SetMenuGridCursorIndex_ov023_021f9bdc((struct MenuGrid_ov004_021549e4_5*)grid, (unsigned short)(sortedIndex % Enum_ov004_02156a00_12));

    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);

    void* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, 0xa);
    if (stringListObject == 0) {
        return 0;
    }
    if (func_ov023_021f6f10(stringListObject) != 4) {
        return 0;
    }
    void* stringList = GetMenuObjectStringList_ov023_021fa598(stringListObject);

    void* sortOrderLabel = FindMenuObjectById_ov023_021f6880(objectList, 0x66);
    if (sortOrderLabel == 0) {
        return 0;
    }
    if (func_ov023_021f6f10(sortOrderLabel) != 8) {
        return 0;
    }
    ((struct Struct_ov004_02156a00_6*)sortOrderLabel)->pText_20_ = FindStringInList_02072a68((struct StringList_02072a68_2*)stringList, (short)(((struct Struct_ov004_02156a00_2*)data_ov004_021707c8.pAccoladeTable_c_)->sortOrder_10_ + 0x3e7));

    void* sortOrderWindow = FindMenuObjectById_ov023_021f6880(objectList, 0x34);
    if (sortOrderWindow == 0) {
        return 0;
    }
    if (func_ov023_021f6f10(sortOrderWindow) != 6) {
        return 0;
    }
    ((struct Struct_ov004_02156a00_7*)sortOrderWindow)->page_104_ = 0;
    ((struct Struct_ov004_02156a00_7*)sortOrderWindow)->pageCount_106_ = 1;
    RedrawMenuWindow_ov023_021f809c(sortOrderWindow, menu);
    RefreshAccoladeList_ov004_021561b0(menu);
    return 0;
}
