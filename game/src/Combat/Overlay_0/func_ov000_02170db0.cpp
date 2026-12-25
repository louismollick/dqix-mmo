#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"


struct Struct_ov000_02170db0_2 {
    char unknown1_0_[0x94c];
    int tactic_94c_;
};

struct Struct_0201099c_3;
extern "C" struct Struct_ov000_02170db0_2* func_02053c6c(unsigned char* arg0);

struct Struct_0203c108_3 {
    char unknown1_0_[0x10];
    int priority_10_;
    short unknown_14_;
};
extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);

extern "C" void __clear(void* arg0, int arg1);

struct Struct_ov000_02170db0_3 {
    char unknown_0_[4];
    struct Struct_0201099c_3* pStringList_4_;
    char unknown_8_[0x1c - 0x8];
    signed char commandType_1c_;
    char unknown_1d_[0x26 - 0x1d];
    unsigned short actionId_26_;
    char unknown_28_[0x2c - 0x28];
    short itemId_2c_;
    char unknown_2e_[0x4c - 0x2e];
    int memberIndex_4c_;
    struct Struct_0203c108_3 commandText_50_;
};

struct Struct_ov000_02170cf8 {
    void* unknown_0_;
};

struct Struct_ov000_02170db0 {
    char unknown_0_[4];
    void* pName_4_;
    char unknown_8_[0x18 - 0x8];
    short itemId_18_;
};

extern "C" struct Struct_ov000_02170cf8* FindPanelActionData_ov000_02170cf8(struct Struct_ov000_02170db0_3* panel, int actionId);
extern "C" struct Struct_ov000_02170db0* func_ov000_02171d90(struct Struct_ov000_02170db0_3* arg0, int arg1);
extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int* panel);
extern "C" int PickIncapacitatedPanelStatusText_ov000_02171a74(struct Struct_ov000_02170db0_3* panel, char* statusText);
extern "C" void ExpandInflectionTags_020e4864(void* text, char* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void func_02046608(int arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void SendPartyMemberPanelStats_ov000_0217616c(struct Struct_ov000_02170db0_3* panel);

extern char data_ov000_02183ff4[];

// USA: RefreshPartyMemberPanelCommandText_ov000_02170db0
extern "C" ARM void RefreshPartyMemberPanelCommandText_ov000_02170db0(struct Struct_ov000_02170db0_3* panel) {
    struct Struct_ov000_02170cf8* action = FindPanelActionData_ov000_02170cf8(panel, panel->actionId_26_);
    struct Struct_ov000_02170db0* item = func_ov000_02171d90(panel, panel->itemId_2c_);
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), panel->memberIndex_4c_);
    if (member == NULL) {
        return;
    }
    struct Struct_ov000_02170db0_2* memberData = func_02053c6c((unsigned char*)member);
    panel->commandText_50_.priority_10_ = 1;
    if (IsPanelMemberIncapacitated_ov000_021719f8((int*)panel)) {
        char stateTextBuffer[0x80];
        __clear(stateTextBuffer, sizeof(stateTextBuffer));
        if (PickIncapacitatedPanelStatusText_ov000_02171a74(panel, stateTextBuffer) >= 0) {
            SetSpriteText_0203c108(&panel->commandText_50_, stateTextBuffer);
        }
    } else if (memberData != NULL && (signed char)memberData->tactic_94c_ != 5 && panel->commandType_1c_ != 6) {
        char* tacticName = (char*)((int)((StringList*)(panel->pStringList_4_))->GetString((short)((signed char)memberData->tactic_94c_ + 0x753e)));
        if (tacticName != NULL) {
            SetSpriteText_0203c108(&panel->commandText_50_, tacticName);
        } else {
            SetSpriteText_0203c108(&panel->commandText_50_, data_ov000_02183ff4);
        }
    } else if (action != NULL) {
        char expandedActionName[0x80];
        char capitalizedActionName[0x80];
        __clear(expandedActionName, sizeof(expandedActionName));
        __clear(capitalizedActionName, sizeof(capitalizedActionName));
        ExpandInflectionTags_020e4864(action->unknown_0_, expandedActionName, 1, 0, 0, 0);
        CopyCapitalizedText_0206819c(expandedActionName, capitalizedActionName, 0);
        SetSpriteText_0203c108(&panel->commandText_50_, capitalizedActionName);
    } else if (item != NULL) {
        if (item->itemId_18_ > 0) {
            char itemText[0x80];
            char capitalizedItemName[0x80];
            __clear(itemText, sizeof(itemText));
            __clear(capitalizedItemName, sizeof(capitalizedItemName));
            ExpandInflectionTags_020e4864(item->pName_4_, itemText, 1, 0, 0, 0);
            CopyCapitalizedText_0206819c(itemText, capitalizedItemName, 0);
            func_02046608(GetMessageWindow_020421a0(), 10, capitalizedItemName, itemText, 0x100, 0, 0);
            SetSpriteText_0203c108(&panel->commandText_50_, itemText);
        }
    } else if (panel->commandType_1c_ == 6) {
        SetSpriteText_0203c108(&panel->commandText_50_, (char*)((int)((StringList*)(panel->pStringList_4_))->GetString(0x7531)));
    } else {
        SetSpriteText_0203c108(&panel->commandText_50_, data_ov000_02183ff4);
    }
    SendPartyMemberPanelStats_ov000_0217616c(panel);
}
