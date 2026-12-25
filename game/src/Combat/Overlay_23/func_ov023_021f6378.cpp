#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" unsigned short func_ov023_021f6f10(void*);

// USA: GetMenuTextLabelStringId_ov023_021f6378
extern "C" ARM int GetMenuTextLabelStringId_ov023_021f6378(void* menu, int id) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    char* label = (char*)FindMenuObjectById_ov023_021f6880(objectList, id);
    if (!label) return 0;
    int type = func_ov023_021f6f10(label);
    int stringId;
    if (type != 8) stringId = 0;
    else stringId = *(unsigned short*)(label + 0x38);
    return stringId;
}
