#if defined(jpn)
#define R(j,u) (j)
#define data_ov006_02160010 data_ov006_02161364
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include <std_library_functions.h>

class GameState {
public:
    static GameState* GetInstance();
};

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x454];
    unsigned short heldItems_454_[8];
};

struct GameObject {
    char unknown_0_[R(0x144, 0x150)];
    Struct_ov005_0215840c_2* unknown_150_;
};

struct Struct_ov000_02182a74 {
    char unknown_0_[0xf78];
    unsigned char unknown_f78_[4];
    unsigned char memberCount_f7c_;
};

struct KrakPotMenu_ov006_02157a60 {
    char unknown_0_[R(0x40, 0x48)];
    short** unknown_48_;
    unsigned char** unknown_4c_;
    unsigned short* pEntryCounts_50_;
    char unknown_54_[0x20];
    char unknown_74_[R(0xd4, 0xd8)];
    char unknown_14c_[0xc];
};

extern "C" Struct_ov000_02182a74* GetParty_02010828(GameState* gameState);
extern "C" void* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" short GetEquipmentBagCapacity_0207c620(unsigned char* bag, unsigned int category);
extern "C" short* GetEquipmentBagItemIds_0207c5f8(unsigned char* bag, unsigned int category);
extern "C" unsigned char* GetEquipmentBagCounts_0207c60c(void* bag, unsigned int category);
extern "C" void func_ov006_02158fd8(KrakPotMenu_ov006_02157a60* arg0, unsigned int arg1, short arg2, unsigned char arg3);
extern "C" void SetKrakPotRecipeList_ov006_0215373c(void* recipeLookup, void* recipeList);
extern "C" void func_ov006_021537c8(void* arg0, short** arg1, unsigned char** arg2, unsigned short* arg3);

extern "C" const unsigned short gKrakPotItemListCapacities_ov006_0215fffe[9];
extern "C" const int data_ov006_02160010[8];

// USA: BuildKrakPotItemLists_ov006_02158de0
extern "C" ARM void BuildKrakPotItemLists_ov006_02158de0(KrakPotMenu_ov006_02157a60* menu) {
    unsigned short listCapacities[9];
    memcpy(listCapacities, gKrakPotItemListCapacities_ov006_0215fffe, sizeof(listCapacities));

    for (unsigned char i = 0; i < 9; i++) {
        unsigned short capacity = listCapacities[i];
        memset(menu->unknown_48_[i], -1, capacity * 2);
        memset(menu->unknown_4c_[i], 0, capacity);
        menu->pEntryCounts_50_[i] = 0;
    }
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_02182a74* party = GetParty_02010828(gameState);
    for (unsigned short i = 0; i < 0x98; i++)
        func_ov006_02158fd8(menu, 8, *(short*)((char*)party + 0xc + i * 2), *((char*)party + 0x13c + i));
    for (unsigned char i = 0; i < party->memberCount_f7c_; i++) {
        GameObject* characterBase = (GameObject*)GetPartyMemberBaseByIndex_0200ff1c(gameState, party->unknown_f78_[i]);
        if (characterBase != 0) {
            unsigned short* heldItems = characterBase->unknown_150_->heldItems_454_;
            for (unsigned char j = 0; j < 8; j++)
                func_ov006_02158fd8(menu, 8, heldItems[j], 1);
        }
    }
    for (unsigned char i = 0; i < 8; i++) {
        int category = data_ov006_02160010[i];
        short bagCapacity = GetEquipmentBagCapacity_0207c620((unsigned char*)party + 0x1d4, category);
        short* bagItemIds = GetEquipmentBagItemIds_0207c5f8((unsigned char*)party + 0x1d4, category);
        unsigned char* bagItemCounts = GetEquipmentBagCounts_0207c60c((char*)party + 0x1d4, category);
        for (short j = 0; j < bagCapacity; j++)
            func_ov006_02158fd8(menu, i, bagItemIds[j], bagItemCounts[j]);
    }
    SetKrakPotRecipeList_ov006_0215373c(menu->unknown_74_, menu->unknown_14c_);
    func_ov006_021537c8(menu->unknown_74_, menu->unknown_48_, menu->unknown_4c_, menu->pEntryCounts_50_);
}
