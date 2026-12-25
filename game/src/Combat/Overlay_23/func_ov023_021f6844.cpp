#include <globaldefs.h>

struct MenuObject_ov023_021f6844_2 {
    char unknown_0_[0x8];
    unsigned short heapId_8_;
    char unknown_a_[0x18 - 0x8 - 0x2];
    struct MenuObject_ov023_021f6844_2* pNext_18_;
};

struct MenuObjectList_ov023_021f6844 {
    struct MenuObject_ov023_021f6844_2* pHead_0_;
};

extern "C" void RemoveMenuObject_ov023_021f67ec(struct MenuObjectList_ov023_021f6844* objectList, struct MenuObject_ov023_021f6844_2* object);

// USA: RemoveMenuObjectsInHeap_ov023_021f6844
extern "C" ARM void RemoveMenuObjectsInHeap_ov023_021f6844(struct MenuObjectList_ov023_021f6844* objectList, unsigned short heapId) {
    struct MenuObject_ov023_021f6844_2* object = objectList->pHead_0_;
    while (object != 0) {
        struct MenuObject_ov023_021f6844_2* next = object->pNext_18_;
        if (object->heapId_8_ == heapId) {
            RemoveMenuObject_ov023_021f67ec(objectList, object);
        }
        object = next;
    }
}
