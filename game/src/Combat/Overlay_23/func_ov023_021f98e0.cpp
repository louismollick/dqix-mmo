#include <globaldefs.h>

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};
extern "C" void Vector3fix_Add(struct Struct_ov009_0218aa28* arg0, struct Struct_ov009_0218aa28* arg1, struct Struct_ov009_0218aa28* arg2);

struct Menu_ov011_02184a18;
extern "C" unsigned short GetMenuCursorObjectId_ov011_02184a18(struct Menu_ov011_02184a18* menu);

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void StartMenuCallback_ov011_02184a40(void* menu, int callbackIndex);

extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int GetMenuGridCursorIndex_ov023_021f9bc8(void* grid);
extern "C" unsigned short func_ov023_021f6f10(void* arg0);
extern "C" struct Struct_ov009_0218aa28 GetMenuTextPosition_ov023_021f8b78(void* textObject, void* menu);

class Struct_ov023_021f98e0_2 {
public:
    virtual void inline_ov023_021f98e0_45(); virtual void inline_ov023_021f98e0_46(); virtual void inline_ov023_021f98e0_47(); virtual void inline_ov023_021f98e0_48();
    virtual void inline_ov023_021f98e0_49(); virtual void inline_ov023_021f98e0_50(); virtual void inline_ov023_021f98e0_51(); virtual void inline_ov023_021f98e0_52();
    virtual struct Struct_ov009_0218aa28 inline_ov023_021f98e0_53();
    virtual void inline_ov023_021f98e0_54(); virtual void inline_ov023_021f98e0_55(); virtual void inline_ov023_021f98e0_56(); virtual void inline_ov023_021f98e0_57();
    virtual void inline_ov023_021f98e0_58(); virtual void inline_ov023_021f98e0_59(); virtual void inline_ov023_021f98e0_60(); virtual void inline_ov023_021f98e0();
    virtual void inline_ov023_021f98e0_2(); virtual void inline_ov023_021f98e0_3(); virtual void inline_ov023_021f98e0_4();
    virtual int inline_ov023_021f98e0_5();
    virtual void inline_ov023_021f98e0_6(); virtual void inline_ov023_021f98e0_7(); virtual void inline_ov023_021f98e0_8(); virtual void inline_ov023_021f98e0_9();
    virtual void inline_ov023_021f98e0_10(); virtual void inline_ov023_021f98e0_11(); virtual void inline_ov023_021f98e0_12(); virtual void inline_ov023_021f98e0_13();
    virtual void inline_ov023_021f98e0_14(); virtual void inline_ov023_021f98e0_15(); virtual void inline_ov023_021f98e0_16(); virtual void inline_ov023_021f98e0_17();
    virtual void inline_ov023_021f98e0_18(); virtual void inline_ov023_021f98e0_19(); virtual void inline_ov023_021f98e0_20(); virtual void inline_ov023_021f98e0_21();
    virtual void inline_ov023_021f98e0_22(); virtual void inline_ov023_021f98e0_23(); virtual void inline_ov023_021f98e0_24(); virtual void inline_ov023_021f98e0_25();
    virtual void inline_ov023_021f98e0_26(); virtual void inline_ov023_021f98e0_27(); virtual void inline_ov023_021f98e0_28(); virtual void inline_ov023_021f98e0_29();
    virtual void inline_ov023_021f98e0_30(); virtual void inline_ov023_021f98e0_31(); virtual void inline_ov023_021f98e0_32(); virtual void inline_ov023_021f98e0_33();
    virtual void inline_ov023_021f98e0_34(); virtual void inline_ov023_021f98e0_35();
    virtual struct Struct_ov009_0218aa28 inline_ov023_021f98e0_36();
};

class Struct_ov023_021f98e0 {
public:
    virtual void inline_ov023_021f98e0_37(); virtual void inline_ov023_021f98e0_38(); virtual void inline_ov023_021f98e0_39(); virtual void inline_ov023_021f98e0_40();
    virtual void inline_ov023_021f98e0_41(); virtual void inline_ov023_021f98e0_42(); virtual void inline_ov023_021f98e0_43();
    virtual void inline_ov023_021f98e0_44(struct Struct_ov009_0218aa28* arg0);
};

// USA: MoveMenuCursorToSelection_ov023_021f98e0
extern "C" ARM void MoveMenuCursorToSelection_ov023_021f98e0(void* grid, void* menu) {
    unsigned short cursorObjectId = GetMenuCursorObjectId_ov011_02184a18((struct Menu_ov011_02184a18*)menu);
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    Struct_ov023_021f98e0* cursorObject = (Struct_ov023_021f98e0*)FindMenuObjectById_ov023_021f6880(objectList, cursorObjectId);

    unsigned short selectedObjectId = (*(unsigned short**)((char*)grid + 0x20))[GetMenuGridCursorIndex_ov023_021f9bc8(grid)];
    Struct_ov023_021f98e0_2* selectedObject = (Struct_ov023_021f98e0_2*)FindMenuObjectById_ov023_021f6880(objectList, selectedObjectId);

    if (cursorObject != 0 && selectedObject != 0) {
        if (func_ov023_021f6f10(selectedObject) == 0) {
            struct Struct_ov009_0218aa28 spritePosition = selectedObject->inline_ov023_021f98e0_53();
            struct Struct_ov009_0218aa28 cursorOffset = selectedObject->inline_ov023_021f98e0_36();
            Vector3fix_Add(&spritePosition, (struct Struct_ov009_0218aa28*)((char*)grid + 0x2c), &spritePosition);
            Vector3fix_Add(&spritePosition, &cursorOffset, &spritePosition);
            cursorObject->inline_ov023_021f98e0_44(&spritePosition);
        } else if (func_ov023_021f6f10(selectedObject) == 8) {
            struct Struct_ov009_0218aa28 textPosition = GetMenuTextPosition_ov023_021f8b78(selectedObject, menu);
            struct Struct_ov009_0218aa28 cursorOffset = selectedObject->inline_ov023_021f98e0_36();
            Vector3fix_Add(&textPosition, (struct Struct_ov009_0218aa28*)((char*)grid + 0x2c), &textPosition);
            Vector3fix_Add(&textPosition, &cursorOffset, &textPosition);
            cursorObject->inline_ov023_021f98e0_44(&textPosition);
        } else if (func_ov023_021f6f10(selectedObject) == 1) {
            struct Struct_ov009_0218aa28 objectPosition = selectedObject->inline_ov023_021f98e0_53();
            struct Struct_ov009_0218aa28 cursorOffset = selectedObject->inline_ov023_021f98e0_36();
            Vector3fix_Add(&objectPosition, (struct Struct_ov009_0218aa28*)((char*)grid + 0x2c), &objectPosition);
            Vector3fix_Add(&objectPosition, &cursorOffset, &objectPosition);
            cursorObject->inline_ov023_021f98e0_44(&objectPosition);
        }

        int callbackIndex = selectedObject->inline_ov023_021f98e0_5();
        if (callbackIndex > 0) {
            StartMenuCallback_ov011_02184a40(menu, callbackIndex);
        }
    }

    *(int*)((char*)grid + 0x38) = 0;
}
