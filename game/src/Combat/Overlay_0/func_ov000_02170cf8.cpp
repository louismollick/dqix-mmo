#include <globaldefs.h>
#include "Resource/ActionDataTables.h"

#if defined(jpn)
#define REGION_OFFSET_0 0xdc
#define REGION_OFFSET_1 0x1e4
#else
#define REGION_OFFSET_0 0x9c
#define REGION_OFFSET_1 0x1a4
#endif

extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);

struct Struct_ov000_02170cf8 {
    char unknown_0_[4];
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
};

// USA: FindPanelActionData_ov000_02170cf8
extern "C" ARM void* FindPanelActionData_ov000_02170cf8(char* panel, int actionId) {
    if (actionId == 0) {
        return 0;
    }
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    if (actionTables == 0) {
        return 0;
    }
    void* action = FindActionData_02079e2c((char*)actionTables, (short)actionId);
    if (action != 0) {
        return action;
    }
    struct Struct_ov000_02170cf8** spells = (struct Struct_ov000_02170cf8**)(panel + REGION_OFFSET_0);
    for (unsigned short i = 0; i < 0x42; i++) {
        struct Struct_ov000_02170cf8* spell = spells[i];
        if (spell != 0 && spell->id_4_0_ == actionId) {
            return spell;
        }
    }
    struct Struct_ov000_02170cf8** abilities = (struct Struct_ov000_02170cf8**)(panel + REGION_OFFSET_1);
    for (unsigned short i = 0; i < 0x93; i++) {
        struct Struct_ov000_02170cf8* ability = abilities[i];
        if (ability != 0 && ability->id_4_0_ == actionId) {
            return ability;
        }
    }
    return 0;
}
