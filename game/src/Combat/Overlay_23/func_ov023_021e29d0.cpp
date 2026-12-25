#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int IsLayoutGroupShown_ov023_021e2c38(void* layout, int groupId);
extern "C" void* FindLayoutGroupFirstElement_ov023_021e2418(void* layout, int groupId);
struct Struct_ov023_021e2868;
extern "C" void GetLayoutElementPosition_ov023_021e2b5c(struct Struct_ov023_021e2868* layout, int elementId, short* x, short* y);

// USA: FindTouchedLayoutGroup_ov023_021e29d0
extern "C" ARM int FindTouchedLayoutGroup_ov023_021e29d0(char* layout) {
    if (g_touchInput.pressed_ == 0) return -1;

    int touchX, touchY;
    g_touchInput.GetTouchPoint(&touchX, &touchY);

    unsigned short groupCount = *(unsigned short*)(layout + 0x14);
    char* groups = *(char**)(layout + 8);
    unsigned short groupIndex;
    for (groupIndex = 0; groupIndex < groupCount; groupIndex++) {
        short groupId = *(short*)(groups + groupIndex * 0x18);
        if (!IsLayoutGroupShown_ov023_021e2c38(layout, groupId)) continue;

        groupId = *(short*)(groups + groupIndex * 0x18);
        void* element = FindLayoutGroupFirstElement_ov023_021e2418(layout, groupId);
        if (element == 0 || *((unsigned char*)element + 2) == 0) continue;

        short elementId = *(short*)element;
        short elementX, elementY;
        GetLayoutElementPosition_ov023_021e2b5c((struct Struct_ov023_021e2868*)layout, elementId, &elementX, &elementY);
        short width = *(short*)((char*)element + 8);
        short height = *(short*)((char*)element + 0xa);
        short right = elementX + width;
        short bottom = elementY + height;
        if (elementY > touchY) continue;
        if (touchY >= bottom) continue;
        if (elementX > touchX) continue;
        if (touchX < right) {
            return *(short*)(groups + groupIndex * 0x18);
        }
    }
    return -1;
}
