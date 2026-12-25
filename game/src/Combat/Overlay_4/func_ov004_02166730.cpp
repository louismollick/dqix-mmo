#include <globaldefs.h>

#if defined(jpn)
struct Struct_ov004_0217101c { unsigned int unknown_0_; char* pQuestList_4_; };
extern Struct_ov004_0217101c gQuestList_ov004_0217101c;
#define CONTEXT_VALUE gQuestList_ov004_0217101c.pQuestList_4_
#else
extern char* gQuestList_ov004_0217101c;
#define CONTEXT_VALUE gQuestList_ov004_0217101c
#endif
extern "C" void* func_ov023_021f6524(void* arg0, int arg1);

struct Struct_ov004_02166730 { char unknown_0_[0x5c]; short page_5c_; short pageCount_5e_; };

struct MenuGrid_ov004_021549e4_5;
extern "C" void SetMenuGridCursorIndex_ov023_021f9bdc(struct MenuGrid_ov004_021549e4_5* grid, int index);
extern "C" int MoveMenuCursorToSelection_ov023_021f98e0(void* grid, void* menu);

struct MenuGrid_ov004_021549e4_2;
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);
struct MenuGrid_ov004_021549e4_4;
extern "C" unsigned short GetMenuGridCursorColumn_ov023_021f9bc0(struct MenuGrid_ov004_021549e4_4* grid);
struct MenuGrid_ov004_021549e4_3;
extern "C" unsigned int GetMenuGridCell_ov023_021f9b6c(struct MenuGrid_ov004_021549e4_3* grid, unsigned int row, unsigned int column);

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
#if defined(jpn)
extern "C" unsigned int func_ov023_021f6f10(void* arg0);
#else
extern "C" int func_ov024_021f6f10(void* arg0);
#endif
extern "C" void* FindMenuWindowForText_ov023_021f9cb8(void* grid, void* menu, void* textObject);
extern "C" int HighlightMenuTextLabel_ov023_021f88b8(void* window, void* menu, int textLabelId);

// USA: MoveQuestListCursorToQuest_ov004_02166730
extern "C" ARM int MoveQuestListCursorToQuest_ov004_02166730(void* menu, short questNumber) {
    void* quest = *(void**)(CONTEXT_VALUE + 8);
    short questIndex = 0;
    while (quest != NULL) {
        if (*(short*)((char*)quest + 0) == questNumber) break;
        questIndex++;
        quest = *(void**)((char*)quest + 8);
    }

    short page = questIndex / 8;
    short cursorIndex = questIndex % 8;
    Struct_ov004_02166730* grid = (Struct_ov004_02166730*)func_ov023_021f6524(menu, 0x5b);
    if (grid) {
        short pageCount = grid->pageCount_5e_;
        grid->page_5c_ = page;
        grid->pageCount_5e_ = pageCount;
        SetMenuGridCursorIndex_ov023_021f9bdc((struct MenuGrid_ov004_021549e4_5*)grid, (unsigned short)cursorIndex);
        MoveMenuCursorToSelection_ov023_021f98e0(grid, menu);
    }

    unsigned int cursorRow = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)grid);
    unsigned short cursorColumn = GetMenuGridCursorColumn_ov023_021f9bc0((struct MenuGrid_ov004_021549e4_4*)grid);
    unsigned int cursorObjectId = GetMenuGridCell_ov023_021f9b6c((struct MenuGrid_ov004_021549e4_3*)grid, cursorRow, cursorColumn);

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* cursorObject = FindMenuObjectById_ov023_021f6880(objectList, cursorObjectId);
    if (!cursorObject) return (int)cursorObject;

#if defined(jpn)
    int objectType = func_ov023_021f6f10(cursorObject);
#else
    int objectType = func_ov024_021f6f10(cursorObject);
#endif
    if (objectType != 8) return objectType;

    void* window = FindMenuWindowForText_ov023_021f9cb8(grid, menu, cursorObject);
    if (!window) return (int)window;

    return HighlightMenuTextLabel_ov023_021f88b8(window, menu, 0x8000);
}
