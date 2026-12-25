#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);

struct Struct_ov023_021f68b8 { void* pHead_0_; };
extern "C" void* GetMenuObjectByIndex_ov023_021f68b8(struct Struct_ov023_021f68b8* objectList, int index);

extern "C" unsigned int func_ov023_021f6f10(void* arg0);

struct MenuObject_ov004_02153978 { char unknown_0_[6]; unsigned short id_6_; };
extern "C" unsigned int GetMenuObjectId_ov023_021f6f08(struct MenuObject_ov004_02153978* object);

struct Struct_ov023_021f88b8 { char unknown_0_[0x45]; unsigned char isHighlighted_45_0_ : 1; };

extern "C" int GetNextMenuObject_ov023_021f6f18(void* object);

extern "C" void RedrawMenuWindow_ov023_021f809c(void* window, void* menu);

// USA: HighlightMenuTextLabel_ov023_021f88b8
extern "C" ARM void HighlightMenuTextLabel_ov023_021f88b8(void* window, void* menu, int textLabelId) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* object = GetMenuObjectByIndex_ov023_021f68b8((struct Struct_ov023_021f68b8*)objectList, 0);
    while (object != NULL) {
        unsigned int objectType = func_ov023_021f6f10(object);
        if (objectType == 8 && *(unsigned short*)((char*)object + 0x34) == *(unsigned short*)((char*)window + 0x6)) {
            unsigned int objectId = GetMenuObjectId_ov023_021f6f08((struct MenuObject_ov004_02153978*)object);
            if ((unsigned int)textLabelId == objectId) {
                ((struct Struct_ov023_021f88b8*)object)->isHighlighted_45_0_ = 1;
            } else {
                ((struct Struct_ov023_021f88b8*)object)->isHighlighted_45_0_ = 0;
            }
        }
        object = (void*)GetNextMenuObject_ov023_021f6f18(object);
    }
    RedrawMenuWindow_ov023_021f809c(window, menu);
}
