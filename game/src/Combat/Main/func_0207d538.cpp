#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Resource/GameStrings.h"

struct Struct_0207d538 { int unknown_0_[3]; };
struct Struct_0207d538_2 { char* pSingularText_0_; char* pPluralText_4_; int unknown_8_; };
struct MessageWindow_020465c0 {
    Struct_0207d538* unknown_0_;
    char unknown_4_[0x18 - 4];
    Struct_0207d538_2* pItemNoun_18_;
};
extern "C" int AddItem_0207d300(void*, int, int, int);
extern "C" void func_0207d2c4(void*, int);
extern "C" void ClearMessageParams_02046380(MessageWindow_020465c0*);
extern "C" void func_02046608(MessageWindow_020465c0*, int, const char*, char*, int, int, unsigned char);
extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState*);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" void* InitNoun_020e46c4(void*);
extern "C" void func_020dcf7c(int, void*);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);


// USA: CollectLoot_0207d538
extern "C" ARM int CollectLoot_0207d538(void* itemContext, int lootType, int itemIdOrGoldAmount, char* message) {
    if (lootType == 2) {
        short itemId = itemIdOrGoldAmount;
        int result = AddItem_0207d300(itemContext, itemId, 1, 0);
        switch (result) {
        case -1:
            return 0;
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        {
            MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
            ClearMessageParams_02046380(messageWindow);
            Struct_0207d538 leaderNoun;
            InitPartyMemberNoun_020e4bf4(&leaderNoun, GetOwnPartyLeaderObjectIndex_020100b0(GameState::GetInstance()));
            messageWindow->unknown_0_ = &leaderNoun;
            char singularText[0x80] = {};
            char pluralText[0x80] = {};
            Struct_0207d538_2 itemNoun;
            InitNoun_020e46c4(&itemNoun);
            itemNoun.pSingularText_0_ = singularText;
            itemNoun.pPluralText_4_ = pluralText;
            func_020dcf7c(itemId, &itemNoun);
            messageWindow->pItemNoun_18_ = &itemNoun;
            char* itemMessageTemplate = ((char*)GetGameString((eGameString)(0x54)));
            func_02046608(messageWindow, 12, itemMessageTemplate, message, 0xe3, 0, 1);
            break;
        }
        }
        if (result == -2) return 0;
        return 1;
    } else if (lootType == 1) {
        func_0207d2c4(itemContext, itemIdOrGoldAmount);
        MessageWindow_020465c0* goldMessageWindow = GetMessageWindow_020421a0();
        ClearMessageParams_02046380(goldMessageWindow);
        SetMessageNumber_020465c0(goldMessageWindow, 0, itemIdOrGoldAmount);
        char* goldMessageTemplate = ((char*)GetGameString((eGameString)(0x3f4)));
        func_02046608(goldMessageWindow, 12, goldMessageTemplate, message, 0xe3, 0, 1);
        return 1;
    } else {
        sprintf(message, ((char*)GetGameString((eGameString)(0x2d))));
        return 0;
    }
}
