#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

class Struct_ov004_0216b390 {
public:
    virtual void inline_ov004_0216b390(); virtual void inline_ov004_0216b390_2(); virtual void inline_ov004_0216b390_3(); virtual void inline_ov004_0216b390_4();
    virtual void inline_ov004_0216b390_5(); virtual void inline_ov004_0216b390_6(); virtual void inline_ov004_0216b390_7();
    virtual void inline_ov004_0216b390_8(Vector3i* arg0);
    virtual Vector3i inline_ov004_0216b390_9();
};

extern "C" int GetMenuTextLabelWidth_ov004_0216af24(void* menu, int id);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" Struct_ov004_0216b390* FindMenuObjectById_ov023_021f6880(void* objectList, int id);

// USA: PlaceTitleWifiIcon_ov004_0216b390
extern "C" ARM void PlaceTitleWifiIcon_ov004_0216b390(void* menu, int labelId, int iconYIndex) {
    Vector3i afterLabelPosition;
    Vector3i iconPosition;

    int labelWidth = GetMenuTextLabelWidth_ov004_0216af24(menu, (short)labelId);
    Struct_ov004_0216b390* label = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), labelId);
    if (!label) return;

    const Vector3i& labelPosition = label->inline_ov004_0216b390_9();
    afterLabelPosition = labelPosition;
    afterLabelPosition.x = afterLabelPosition.x + ((labelWidth + 0xa) << 12);

    Struct_ov004_0216b390* icon = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xc);
    if (!icon) return;

    const Vector3i& currentIconPosition = icon->inline_ov004_0216b390_9();
    iconPosition = currentIconPosition;
    iconPosition.x = afterLabelPosition.x;

    if (iconYIndex == 0) iconPosition.y = 0x24000;
    else if (iconYIndex == 1) iconPosition.y = 0x34000;
    else if (iconYIndex == 2) iconPosition.y = 0x42000;
    else if (iconYIndex == 3) iconPosition.y = 0x1b000;

    icon->inline_ov004_0216b390_8(&iconPosition);
    *((unsigned char*)icon + 0x3a) = 0;
}
