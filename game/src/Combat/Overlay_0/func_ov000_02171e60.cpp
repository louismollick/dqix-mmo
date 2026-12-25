#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;

struct Struct_0203c108_3 {
    char unknown_0_[0x14];
    short unknown_14_;
    short unknown_16_;
};
extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);

extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" int func_ov000_02171210(void* arg0, void* arg1);

struct Struct_ov000_02171e60_2 {
    char unknown_0_[0xf7c];
    unsigned char memberCount_f7c_;
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" void ExpandInflectionTags_020e4864(const char* text, char* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
struct MessageWindow_02021b84;
extern "C" struct MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void func_02046608(struct MessageWindow_02021b84* arg0, int arg1, const char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);

struct Struct_ov000_0215767c_8 {
    int unknown_0_;
    const char* unknown_4_;
    char unknown_8_[0xe];
    short unknown_16_;
    short itemId_18_;
};

struct Struct_ov000_02171e60 {
    char unknown_0_[4];
    struct Struct_0201099c_3* pStringList_4_;
    char unknown_8_[8];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[4];
    signed char enemyTargetSlot_1d_;
    char unknown_1e_[3];
    signed char allyTargetRow_21_;
    signed char itemIndex_22_;
    char unknown_23_[0xb];
    signed char targetMemberIndex_2e_;
    char unknown_2f_[0x1d];
    int memberIndex_4c_;
    struct Struct_0203c108_3 commandText_50_;
    char unknown_68_[LOW_REGION(0x3c8, 0x388)];
    struct Struct_ov000_0215767c_8* items_3f0_[16];
};

// USA: ChoosePanelItem_ov000_02171e60
extern "C" ARM void ChoosePanelItem_ov000_02171e60(struct Struct_ov000_02171e60* panel) {
    struct Struct_ov000_0215767c_8* item = panel->items_3f0_[panel->itemIndex_22_];
    if (item->itemId_18_ <= 0) {
        panel->windowStackTop_18_++;
        panel->windowStack_10_[panel->windowStackTop_18_] = 0xe;
        panel->enemyTargetSlot_1d_ = 0;
        SetSpriteText_0203c108(&panel->commandText_50_, ((char*)((StringList*)(panel->pStringList_4_))->GetString(5)));
        return;
    }
    void* action = FindActionData_02079e2c((char*)GetActionTables_020797dc(), item->unknown_16_);
    if (action == NULL) {
        panel->windowStackTop_18_++;
        panel->windowStack_10_[panel->windowStackTop_18_] = 0xe;
        panel->enemyTargetSlot_1d_ = 0;
        SetSpriteText_0203c108(&panel->commandText_50_, ((char*)((StringList*)(panel->pStringList_4_))->GetString(5)));
        return;
    }
    panel->windowStackTop_18_++;
    panel->windowStack_10_[panel->windowStackTop_18_] = func_ov000_02171210(action, panel);
    if (panel->windowStack_10_[panel->windowStackTop_18_] == 0x13) {
        panel->allyTargetRow_21_ = 0;
        panel->targetMemberIndex_2e_ = panel->memberIndex_4c_;
        if (((struct Struct_ov000_02171e60_2*)GetParty_02010828(GameState::GetInstance()))->memberCount_f7c_ == 1) {
            panel->windowStack_10_[panel->windowStackTop_18_] = 100;
        }
    }
#if defined(jpn)
    SetSpriteText_0203c108(&panel->commandText_50_, (char*)item->unknown_4_);
#else
    char itemText[0x80];
    __clear(itemText, 0x80);
    char capitalizedItemName[0x80];
    __clear(capitalizedItemName, 0x80);
    ExpandInflectionTags_020e4864(item->unknown_4_, itemText, 1, 0, 0, 0);
    CopyCapitalizedText_0206819c(itemText, capitalizedItemName, 0);
    func_02046608(GetMessageWindow_020421a0(), 10, capitalizedItemName, itemText, 0x100, 0, 0);
    SetSpriteText_0203c108(&panel->commandText_50_, itemText);
#endif
}
