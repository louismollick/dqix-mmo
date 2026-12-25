#include <globaldefs.h>
#include "Input/Input.h"

extern "C" void* FindLayoutGroup_ov023_021db4e4(void* layout, int groupId);
extern "C" void* FindLayoutGroupFirstElement_ov023_021e2418(void* layout, int groupId);
struct Struct_ov023_021e2868;
extern "C" void GetLayoutElementPosition_ov023_021e2b5c(struct Struct_ov023_021e2868* layout, int elementId, short* x, short* y);

// USA: FindTouchHeldLayoutGroup_ov023_021e2868
extern "C" ARM int FindTouchHeldLayoutGroup_ov023_021e2868(void* layout) {
    if (g_touchInput.isRepeatValid_ == 0 || g_touchInput.currentReading_.isHeld == 0) return 0;

    int touchX, touchY;
    g_touchInput.GetTouchPoint(&touchX, &touchY);

    char* parentGroup;
    unsigned short groupIndex;
    for (groupIndex = 0, parentGroup = *(char**)((char*)layout + 8); groupIndex < *(unsigned short*)((char*)layout + 0x14); groupIndex++, parentGroup = *(char**)((char*)layout + 8) + groupIndex * 0x18) {
        if (*(short*)(parentGroup + 0xe) == 0 || !(*(unsigned char*)(parentGroup + 0x16) & 2)) continue;

        void* childGroup = FindLayoutGroup_ov023_021db4e4(layout, *(short*)(parentGroup + 0xe));
        while (childGroup != 0) {
            void* element = FindLayoutGroupFirstElement_ov023_021e2418(layout, *(short*)childGroup);
            if (element == 0) {
                childGroup = FindLayoutGroup_ov023_021db4e4(layout, *(short*)((char*)childGroup + 0x12));
                continue;
            }
            short elementX, elementY;
            GetLayoutElementPosition_ov023_021e2b5c((struct Struct_ov023_021e2868*)layout, *(short*)element, &elementX, &elementY);
            if (elementX > touchX || touchX > elementX + *(short*)((char*)element + 8)) {
                childGroup = FindLayoutGroup_ov023_021db4e4(layout, *(short*)((char*)childGroup + 0x12));
                continue;
            }
            if (elementY > touchY || touchY > elementY + *(short*)((char*)element + 0xa)) {
                childGroup = FindLayoutGroup_ov023_021db4e4(layout, *(short*)((char*)childGroup + 0x12));
                continue;
            }
            return *(short*)childGroup;
        }
    }
    return 0;
}
