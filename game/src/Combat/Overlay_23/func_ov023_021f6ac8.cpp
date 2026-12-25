#include <globaldefs.h>
#include "Input/Input.h"

extern "C" void* FindMenuObjectById_ov023_021f6880(void** objectList, int id);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" void StartMenuCallback_ov011_02184a40(void* menu, int callbackIndex);

struct Struct_ov023_021f6ac8 {
    unsigned char objectCount_0_;
    char unknown_1_;
    unsigned short objectIds_2_[8];
    short scriptEntryId_12_;
    short callbackIndex_14_;
};

struct Struct_ov023_021f6ac8_2 {
    char unknown_0_[0x30];
    Struct_ov023_021f6ac8 outsideTouchActions_30_[3];
};

class Struct_ov023_021f6ac8_3 {
public:
    virtual void inline_ov023_021f6ac8_39(); virtual void inline_ov023_021f6ac8_40(); virtual void inline_ov023_021f6ac8_41(); virtual void inline_ov023_021f6ac8_42();
    virtual void inline_ov023_021f6ac8_43(); virtual void inline_ov023_021f6ac8_44(); virtual void inline_ov023_021f6ac8_45(); virtual void inline_ov023_021f6ac8_46();
    virtual void inline_ov023_021f6ac8_47(); virtual void inline_ov023_021f6ac8_48(); virtual void inline_ov023_021f6ac8_49(); virtual void inline_ov023_021f6ac8_50();
    virtual void inline_ov023_021f6ac8_51(); virtual void inline_ov023_021f6ac8_52(); virtual void inline_ov023_021f6ac8_53(); virtual void inline_ov023_021f6ac8_54();
    virtual void inline_ov023_021f6ac8_55(); virtual void inline_ov023_021f6ac8_56(); virtual void inline_ov023_021f6ac8_57(); virtual void inline_ov023_021f6ac8_58();
    virtual void inline_ov023_021f6ac8_59(); virtual void inline_ov023_021f6ac8_60(); virtual void inline_ov023_021f6ac8_61(); virtual void inline_ov023_021f6ac8_62();
    virtual void inline_ov023_021f6ac8_63(); virtual void inline_ov023_021f6ac8(); virtual void inline_ov023_021f6ac8_2(); virtual void inline_ov023_021f6ac8_3();
    virtual void inline_ov023_021f6ac8_4(); virtual void inline_ov023_021f6ac8_5(); virtual void inline_ov023_021f6ac8_6(); virtual void inline_ov023_021f6ac8_7();
    virtual void inline_ov023_021f6ac8_8(); virtual void inline_ov023_021f6ac8_9(); virtual void inline_ov023_021f6ac8_10(); virtual void inline_ov023_021f6ac8_11();
    virtual void inline_ov023_021f6ac8_12(); virtual void inline_ov023_021f6ac8_13(); virtual void inline_ov023_021f6ac8_14(); virtual void inline_ov023_021f6ac8_15();
    virtual void inline_ov023_021f6ac8_16(); virtual void inline_ov023_021f6ac8_17(); virtual void inline_ov023_021f6ac8_18(); virtual void inline_ov023_021f6ac8_19();
    virtual void inline_ov023_021f6ac8_20(); virtual void inline_ov023_021f6ac8_21(); virtual void inline_ov023_021f6ac8_22(); virtual void inline_ov023_021f6ac8_23();
    virtual void inline_ov023_021f6ac8_24(); virtual void inline_ov023_021f6ac8_25(); virtual void inline_ov023_021f6ac8_26(); virtual void inline_ov023_021f6ac8_27();
    virtual void inline_ov023_021f6ac8_28(); virtual void inline_ov023_021f6ac8_29(); virtual void inline_ov023_021f6ac8_30(); virtual void inline_ov023_021f6ac8_31();
    virtual void inline_ov023_021f6ac8_32(); virtual void inline_ov023_021f6ac8_33(); virtual void inline_ov023_021f6ac8_34(); virtual void inline_ov023_021f6ac8_35();
#if defined(jpn)
    virtual void inline_ov023_021f6ac8_36();
#else
    virtual void inline_ov023_021f6ac8_36(); virtual void inline_ov023_021f6ac8_37();
#endif
    virtual int inline_ov023_021f6ac8_38();
};

// USA: RunMenuOutsideTouchActions_ov023_021f6ac8
extern "C" ARM int RunMenuOutsideTouchActions_ov023_021f6ac8(void* objectList, void* menu) {
    if (g_touchInput.pressed_ != 0) {
        struct Struct_ov023_021f6ac8_2* list = (struct Struct_ov023_021f6ac8_2*)objectList;
        int i;
        for (i = 0; i < 3; i++) {
            struct Struct_ov023_021f6ac8* action = &list->outsideTouchActions_30_[i];
            if (action->objectCount_0_ == 0) continue;

            int isObjectTouched = 0;
            int j;
            for (j = 0; j < action->objectCount_0_ && !isObjectTouched; j++) {
                void* foundObject = FindMenuObjectById_ov023_021f6880((void**)objectList, action->objectIds_2_[j]);
                if (foundObject != 0) {
                    Struct_ov023_021f6ac8_3* object = (Struct_ov023_021f6ac8_3*)foundObject;
                    if (object->inline_ov023_021f6ac8_38() != 0) {
                        isObjectTouched = 1;
                    }
                }
            }

            if (isObjectTouched) continue;

            if (action->scriptEntryId_12_ > 0) QueueMenuScriptEntry_ov011_021848a0(menu, action->scriptEntryId_12_);
            if (action->callbackIndex_14_ > 0) StartMenuCallback_ov011_02184a40(menu, action->callbackIndex_14_);
            return 1;
        }
    }
    return 0;
}
