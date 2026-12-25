#include <globaldefs.h>


extern "C" int func_ov004_02153c74(void* arg0);
extern "C" int func_ov004_02154984(void* arg0);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void*);
extern "C" void MoveMenuCursorToSelection_ov023_021f98e0(void*, void*);
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);
extern "C" unsigned short GetMenuGridCursorColumn_ov023_021f9bc0(struct MenuGrid_ov004_021549e4_4* grid);
extern "C" unsigned int GetMenuGridCell_ov023_021f9b6c(struct MenuGrid_ov004_021549e4_3* grid, unsigned int row, unsigned int column);
extern "C" void* FindMenuWindowForText_ov023_021f9cb8(void* grid, void* menu, void* textObject);
extern "C" void HighlightMenuTextLabel_ov023_021f88b8(void* window, void* menu, int textLabelId);
extern "C" void func_ov004_02153e20(void*);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_ov004_021549e4_8 { char unknown_0_[0x7c]; unsigned char sortOrder_7c_; };
extern struct Struct_ov004_021549e4_8* gWardrobeCompletion_ov004_021707c0;

class Struct_ov004_021549e4_6 {
public:
    virtual void inline_ov004_021549e4(); virtual void inline_ov004_021549e4_2(); virtual void inline_ov004_021549e4_3(); virtual void inline_ov004_021549e4_4();
    virtual void inline_ov004_021549e4_5(); virtual void inline_ov004_021549e4_6(); virtual void inline_ov004_021549e4_7(); virtual void inline_ov004_021549e4_8();
    virtual void inline_ov004_021549e4_9(); virtual void inline_ov004_021549e4_10(); virtual void inline_ov004_021549e4_11(); virtual void inline_ov004_021549e4_12();
    virtual void inline_ov004_021549e4_13(); virtual void inline_ov004_021549e4_14(); virtual void inline_ov004_021549e4_15(); virtual void inline_ov004_021549e4_16();
    virtual void inline_ov004_021549e4_17(); virtual void inline_ov004_021549e4_18(); virtual void inline_ov004_021549e4_19(); virtual void inline_ov004_021549e4_20();
    virtual void inline_ov004_021549e4_21(); virtual void inline_ov004_021549e4_22(); virtual void inline_ov004_021549e4_23(); virtual void inline_ov004_021549e4_24();
    virtual void inline_ov004_021549e4_25(); virtual void inline_ov004_021549e4_26(); virtual void inline_ov004_021549e4_27(); virtual void inline_ov004_021549e4_28();
    virtual void inline_ov004_021549e4_29(); virtual void inline_ov004_021549e4_30(); virtual void inline_ov004_021549e4_31(); virtual void inline_ov004_021549e4_32();
    virtual void inline_ov004_021549e4_33(); virtual void inline_ov004_021549e4_34(); virtual void inline_ov004_021549e4_35(); virtual void inline_ov004_021549e4_36();
    virtual void inline_ov004_021549e4_37(); virtual void inline_ov004_021549e4_38(); virtual void inline_ov004_021549e4_39(); virtual void inline_ov004_021549e4_40();
    virtual void inline_ov004_021549e4_41(); virtual void inline_ov004_021549e4_42(); virtual void inline_ov004_021549e4_43(); virtual void inline_ov004_021549e4_44();
    virtual void inline_ov004_021549e4_45(); virtual void inline_ov004_021549e4_46(); virtual void inline_ov004_021549e4_47(); virtual void inline_ov004_021549e4_48();
    virtual void inline_ov004_021549e4_49(); virtual void inline_ov004_021549e4_50(); virtual void inline_ov004_021549e4_51(); virtual void inline_ov004_021549e4_52();
    virtual void inline_ov004_021549e4_53(); virtual void inline_ov004_021549e4_54(); virtual void inline_ov004_021549e4_55(); virtual void inline_ov004_021549e4_56();
    virtual void inline_ov004_021549e4_57(); virtual void inline_ov004_021549e4_58(); virtual void inline_ov004_021549e4_59();
    virtual void* inline_ov004_021549e4_60();
};

struct Struct_ov004_021549e4 { void* unknown_0_; };
extern "C" short func_ov023_021e1da4(struct Struct_ov004_021549e4* arg0, int arg1);

struct MenuGrid_ov004_021549e4_5;
extern "C" void SetMenuGridCursorIndex_ov023_021f9bdc(struct MenuGrid_ov004_021549e4_5* grid, int index);

struct Struct_ov004_021549e4_7 {
    char unknown_0_[0x5c];
    short page_5c_;
    short pageCount_5e_;
};

// USA: ToggleWardrobeSortOrder_ov004_021549e4
extern "C" ARM int ToggleWardrobeSortOrder_ov004_021549e4(void* menu) {
    void* selectedItem = (void*)func_ov004_02153c74(menu);
    if (!selectedItem) return 0;

    gWardrobeCompletion_ov004_021707c0->sortOrder_7c_++;
    gWardrobeCompletion_ov004_021707c0->sortOrder_7c_ &= 1;

    func_ov004_02154984(menu);

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* sortListObject = FindMenuObjectById_ov023_021f6880(objectList, 0x39);
    if (!sortListObject) return 0;

    void* sortList = ((Struct_ov004_021549e4_6*)sortListObject)->inline_ov004_021549e4_60();
    if (!sortList) return 0;

    short sortedIndex = func_ov023_021e1da4((struct Struct_ov004_021549e4*)sortList, *(short*)((char*)selectedItem + 0x18));
    if (sortedIndex < 0) return 0;

    void* gridObjectList = GetMenuObjectList_ov011_021849c8(menu);
    void* gridObject = FindMenuObjectById_ov023_021f6880(gridObjectList, 0x2c);
    if (!gridObject) return 0;
    if (func_ov023_021f6f10(gridObject) != 7) return 0;

    struct Struct_ov004_021549e4_7* grid = (struct Struct_ov004_021549e4_7*)gridObject;
    short pageCount = grid->pageCount_5e_;
    grid->page_5c_ = (short)(sortedIndex / 16);
    grid->pageCount_5e_ = pageCount;
    short pageRemainder = (short)(sortedIndex % 16);
    unsigned short cursorIndex = (unsigned short)pageRemainder;
    SetMenuGridCursorIndex_ov023_021f9bdc((struct MenuGrid_ov004_021549e4_5*)gridObject, cursorIndex);

    MoveMenuCursorToSelection_ov023_021f98e0(gridObject, menu);

    unsigned int cursorRow = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)gridObject);
    unsigned short cursorColumn = GetMenuGridCursorColumn_ov023_021f9bc0((struct MenuGrid_ov004_021549e4_4*)gridObject);
    unsigned int cursorObjectId = GetMenuGridCell_ov023_021f9b6c((struct MenuGrid_ov004_021549e4_3*)gridObject, cursorRow, cursorColumn);

    void* textObjectList = GetMenuObjectList_ov011_021849c8(menu);
    void* textObject = FindMenuObjectById_ov023_021f6880(textObjectList, cursorObjectId);
    if (textObject) {
        if (func_ov023_021f6f10(textObject) == 8) {
            void* window = FindMenuWindowForText_ov023_021f9cb8(gridObject, menu, textObject);
            if (window) {
                HighlightMenuTextLabel_ov023_021f88b8(window, menu, 0x8000);
            }
        }
    }

    func_ov004_02153e20(menu);
    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    return 0;
}
