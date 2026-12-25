#include <globaldefs.h>
#include "NitroSDK/Memory.h"

struct ScriptValue_ov011_02184c30;
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void SetMenuOutsideTouchAction_ov023_021f6e90(char* objectList, int index, const void* action);

struct Struct_ov011_021882d4 {
    unsigned char objectCount_0_;
    unsigned char unknown_1_;
    unsigned short objectIds_2_[8];
    short scriptEntryId_12_;
    short callbackIndex_14_;
};

// USA: SetCurrentMenuOutsideTouchAction_ov011_021882d4
extern "C" ARM int SetCurrentMenuOutsideTouchAction_ov011_021882d4(struct ScriptValue_ov011_02184c30* params, int numParams) {
    Struct_ov011_021882d4 action;
    int i;
    VectorizedMemset(&action, 0, sizeof(action));
    action.scriptEntryId_12_ = -1;
    action.callbackIndex_14_ = -1;

    int index = func_ov011_02184c30(params);
    action.scriptEntryId_12_ = (unsigned short)func_ov011_02184c30((struct ScriptValue_ov011_02184c30*)((char*)params + 8));
    {
        struct ScriptValue_ov011_02184c30* callbackParam = (struct ScriptValue_ov011_02184c30*)((char*)params + 0x10);
        params = (struct ScriptValue_ov011_02184c30*)((char*)params + 0x18);
        action.callbackIndex_14_ = (unsigned short)func_ov011_02184c30(callbackParam);
    }

    action.objectCount_0_ = (unsigned char)(numParams - 3);
    for (i = 0; i < action.objectCount_0_; i++) {
        int objectId = func_ov011_02184c30(params);
        params = (struct ScriptValue_ov011_02184c30*)((char*)params + 8);
        if (i < 8) action.objectIds_2_[i] = (unsigned short)objectId;
    }

    SetMenuOutsideTouchAction_ov023_021f6e90((char*)GetMenuObjectList_ov011_021849c8(GetCurrentMenu_ov017_021b2164()), index, &action);
    return 1;
}
