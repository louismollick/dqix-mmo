#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" void* SetActiveMenuGridAndClearCells_ov004_0216b1c4(void* menu, int gridId);
extern "C" void AddMenuTextLabel_ov004_0216afb0(void* menu, int id, int heapId, int windowId, int stringId, int x, int y, int fontSize, int isEnabled);
extern "C" int DrawTitleMenuWindow_ov004_0216b7bc(void* menu, int id, int characterDataOffset, int hasWideLineSpacing);
extern "C" int SetMenuGridFirstColumnCell_ov004_0216b2c8(void* menu, int gridId, int objectId, int row);
extern "C" void SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(void* menu, int objectId, int entryIdOrCallbackIndex, int isCallbackIndex);

extern unsigned char data_ov004_02171034[];

#if defined(jpn)
#define RESULT_OFFSET 0x10
#else
#define RESULT_OFFSET 0xc
#endif

// USA: func_ov004_0216c750
extern "C" ARM int func_ov004_0216c750(void* arg0) {
    void* var0 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 1);
    if (var0 != 0) {
        *(unsigned char*)((char*)var0 + 0xc) |= 8;
    }
    SetActiveMenuGridAndClearCells_ov004_0216b1c4(arg0, 0x12c);

    AddMenuTextLabel_ov004_0216afb0(arg0, 0x32, 2, 0xd4, 0x36, 0xa, 0xa, 0xc, 1);
    *(int*)&data_ov004_02171034[RESULT_OFFSET] = DrawTitleMenuWindow_ov004_0216b7bc(arg0, 0xd4, 0x60, 0);

    SetMenuGridFirstColumnCell_ov004_0216b2c8(arg0, 0x12c, 0x32, 0);

    SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(arg0, 0x32, 0xc9, 0);

    return 0;
}
