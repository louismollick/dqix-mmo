#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" short func_ov023_021f6f10(void* arg0);
extern "C" void* GetMenuObjectStringList_ov023_021fa598(void* object);

struct StringListEntry_02072a68 { short id_0_; void* pText_4_; };
struct StringList_02072a68_2 { struct StringListEntry_02072a68* unknown_0_; short capacity_4_; };
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);

// USA: FindMenuObjectString_ov023_021f63ac
extern "C" ARM void* FindMenuObjectString_ov023_021f63ac(void* menu, int objectId, int stringId) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* object = FindMenuObjectById_ov023_021f6880(objectList, objectId);
    if (object == NULL) return NULL;
    if (func_ov023_021f6f10(object) != 4) return NULL;
    struct StringList_02072a68_2* stringList = (struct StringList_02072a68_2*)GetMenuObjectStringList_ov023_021fa598(object);
    return FindStringInList_02072a68(stringList, (short)stringId);
}
