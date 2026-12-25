#include <globaldefs.h>

struct Struct_ov004_021536e0 { int unknown_0_, unknown_4_, unknown_8_; };

class Struct_ov004_021536e0_2 {
public:
    virtual void inline_ov004_021536e0(); virtual void inline_ov004_021536e0_2(); virtual void inline_ov004_021536e0_3(); virtual void inline_ov004_021536e0_4();
    virtual void inline_ov004_021536e0_5(); virtual void inline_ov004_021536e0_6(); virtual void inline_ov004_021536e0_7();
    virtual void inline_ov004_021536e0_8(const Struct_ov004_021536e0& arg0);
    virtual Struct_ov004_021536e0 inline_ov004_021536e0_9();
};

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" Struct_ov004_021536e0_2* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int GetMenuTextLabelStringId_ov023_021f6378(void* menu, int id);
extern "C" void* FindMenuObjectString_ov023_021f63ac(void* menu, int objectId, int stringId);

// USA: MoveMenuObjectToEmptyTextLabel_ov004_021536e0
extern "C" ARM void MoveMenuObjectToEmptyTextLabel_ov004_021536e0(void* menu, int objectId, int labelId) {
    Struct_ov004_021536e0_2* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), objectId);
    if (!object) return;
    char* labelText = (char*)FindMenuObjectString_ov023_021f63ac(menu, 4, GetMenuTextLabelStringId_ov023_021f6378(menu, labelId));
    if (labelText != 0 && *labelText != 0) return;
    Struct_ov004_021536e0_2* label = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), labelId);
    if (!label) return;
    const Struct_ov004_021536e0& labelPosition = label->inline_ov004_021536e0_9();
    object->inline_ov004_021536e0_8(labelPosition);
}
