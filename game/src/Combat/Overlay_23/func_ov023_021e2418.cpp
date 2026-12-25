#include <globaldefs.h>

extern "C" void* FindLayoutGroup_ov023_021db4e4(void*, short);
extern "C" void* FindLayoutElement_ov023_021e2450(void* layout, int elementId);

// USA: FindLayoutGroupFirstElement_ov023_021e2418
extern "C" ARM void* FindLayoutGroupFirstElement_ov023_021e2418(void* layout, short groupId) {
    void* group = FindLayoutGroup_ov023_021db4e4(layout, groupId);
    if (group != 0) {
        unsigned short elementCount = *(unsigned short*)((char*)group + 0x2);
        if (elementCount != 0) {
            void* elementIds = *(void**)((char*)group + 0x4);
            if (elementIds != 0) {
                short firstElementId = *(short*)elementIds;
                return FindLayoutElement_ov023_021e2450(layout, firstElementId);
            }
        }
    }
    return 0;
}
