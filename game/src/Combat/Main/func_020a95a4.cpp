#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct Struct_0208660c;
struct ItemBag_02061c04_23;
struct Struct_020838c4;
struct SoundEffectManager_02108760_2;

struct Struct_020a95a4_7 {
    unsigned char unknown_0_[0x23c];
};

struct Struct_020a95a4_8 {
    unsigned char unknown_0_[0xc];
    unsigned char unknown_c_[0x130];
    unsigned char unknown_13c_[0x98];
    unsigned char unknown_1d4_[0xe04 - 0x1d4];
    unsigned char unknown_e04_[0xc];
    unsigned char unknown_e10_[0xbc];
    unsigned char unknown_ecc_[0x5e];
    unsigned char unknown_f2a_[0xf68 - 0xf2a];
    int depositedGold_f68_;
    int gold_f6c_;
    int extraRosterSlots_f70_;
    int miniMedalsHandedInCount_f74_;
    unsigned char unknown_f78_[4];
    unsigned char unknown_f7c_;
    unsigned char npcCompanionKind_f7d_;
    unsigned char unknown_f7e_[2];
    Struct_020a95a4_7 pattyMembers_f80_[13];
    unsigned char pattyMemberCount_2c8c_;
    unsigned char trickSlots_2c8d_[7];
    unsigned int returnZoneId_2c94_;
};

struct Struct_020a95a4 {
    unsigned char unknown_0_[0x1b48];
    int suiteGuestBits_1b48_;
    int suiteGuestEventBits_1b4c_;
};

struct Struct_020a95a4_2 {
    unsigned char unknown_0_[RG(0x840, 0x860)];
    Struct_020a95a4 questersRest_840_;
    unsigned char unknown_2390_[RG(0x2774 - 0x2390, 0x27b4 - 0x23b0)];
    Vector3i shipPosition_2774_;
    int shipRotation_2780_;
    short shipFeatureId_2784_;
    unsigned short shipZoneId_2786_;
    unsigned char isShipAtSea_2788_;
    unsigned char unknown_2789_[0x2794 - 0x2789];
    int stepsUntilEncounter_2794_;
    unsigned char unknown_2798_[0x27b4 - 0x2798];
    unsigned short starflightStop_27b4_;
    unsigned short unknown_27b6_;
    unsigned char unknown_27b8_[0x27d0 - 0x27b8];
    unsigned char starflightDepartureCount_27d0_;
};

struct Struct_020a95a4_3 {
    unsigned char unknown_0_[0x4a8];
    unsigned char acceptedQuestBits_4a8_[0x1a];
};

struct Struct_ov004_02170174 {
    unsigned char unknown_0_[6];
};

struct Struct_020a95a4_4 {
    unsigned char unknown_0_[RG(0x63dc, 0x617c)];
    unsigned char unknown_63dc_;
    unsigned char unknown_63dd_[RG(0x74fe - 0x63dd, 0x72be - 0x617d)];
    Struct_ov004_02170174 unknown_74fe_;
    unsigned char unknown_7504_[RG(0x7e74 - 0x7504, 0x7c34 - 0x72c4)];
    int unknown_7e74_;
};

struct Struct_020a95a4_5 {
    unsigned char unknown_0_[0x454];
    unsigned char heldItems_454_[0x10];
    unsigned char unknown_464_[0x568 - 0x464];
    short unknown_568_;
    unsigned char unknown_56a_[RG(0x94c - 0x56a, 0x8b4 - 0x56a)];
    int unknown_94c_;
    unsigned char unknown_950_[0x964 - 0x950];
};

struct Struct_020a95a4_6 {
    Struct_020a95a4_7 pattyMembers_0_[13];
    unsigned char pattyMemberCount_1d0c_;
    unsigned char ownPartyOrder_1d0d_[4];
    unsigned char ownPartyCount_1d11_;
    struct Struct_01ff85b8 { unsigned char unknown_0_[0x12]; } heldItems_1d12_[4];
    unsigned char unknown_1d5a_[2];
    unsigned char itemBag_1d5c_[0x1d4];
    unsigned short equipmentItemIds_1f30_[0x3f0];
    unsigned char equipmentCounts_2710_[0x3f0];
    unsigned char unknown_2b00_[8];
    unsigned char importantBag_2b08_[0x128];
    int gold_2c30_;
    int depositedGold_2c34_;
    int extraRosterSlots_2c38_;
    int miniMedalsHandedInCount_2c3c_;
    int unknown_2c40_;
    unsigned char trickSlots_2c44_[7];
    unsigned char unknown_2c4b_;
    unsigned short returnZoneId_2c4c_;
    unsigned short unknown_2c4e_;
    unsigned short zoneIdAndPosition_2c50_[4];
    unsigned char musicVolumeLevel_2c58_;
    unsigned char soundEffectVolumeLevel_2c59_;
    unsigned char npcCompanionKind_2c5a_;
    unsigned char unknown_2c5b_;
    unsigned short shipZoneId_2c5c_;
    short shipFeatureId_2c5e_;
    Vector3i shipPosition_2c60_;
    int shipRotation_2c6c_;
    int stepsUntilEncounter_2c70_;
    unsigned char isShipAtSea_2c74_;
    unsigned char starflightStop_2c75_;
    unsigned char unknown_2c76_;
    unsigned char starflightDepartureCount_2c77_;
    Struct_ov004_02170174 playerId_2c78_;
    unsigned char unknown_2c7e_[2];
    int suiteGuestBits_2c80_;
    int suiteGuestEventBits_2c84_;
    unsigned char acceptedQuestBits_2c88_[0x1a];
    unsigned char isGuestSave_2ca2_;
    unsigned char unknown_2ca3_[5];
};

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void* func_0202ae18(void);
extern "C" Struct_020a95a4_2* GetZone3D_02012fe4(void);
extern "C" Struct_020a95a4_3* GetQuestManager_02094d6c(void);
extern "C" void func_020a93e0(char* arg0);
extern "C" void BuildPartyMemberData_02082d6c(void* memberData, void* pattyMember);
extern "C" int RemoveHeldItem_020838c4(struct Struct_020838c4* memberData, int itemId);
extern "C" void func_020a093c(struct Struct_0208660c* arg0, int arg1, int arg2, short arg3);
extern "C" int RemoveItemFromBag_020a0a08(struct ItemBag_02061c04_23* bag, int itemId, int count);
extern "C" void func_0207c258(void* arg0);
extern "C" unsigned short* GetEquipmentBagItemIds_0207c5f8(unsigned char* bag, unsigned int category);
extern "C" unsigned char* GetEquipmentBagCounts_0207c60c(void* bag, unsigned int category);
extern "C" short GetEquipmentBagCapacity_0207c620(unsigned char* bag, unsigned int category);
extern "C" void func_0207c6a8(unsigned char* arg0, unsigned int arg1, unsigned char arg2);
extern "C" unsigned short* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);
extern "C" void SetMusicVolumeLevel_0209ca70(void* manager, int volumeLevel);
extern "C" void SetSoundEffectVolumeLevel_0205e9f4(struct SoundEffectManager_02108760_2* manager, int volumeLevel);

extern unsigned char gMusicManager_02109bf4[];
extern unsigned char gSoundEffectManager_02108760[];

// USA: func_020a95a4
#if defined(jpn)
extern "C" ARM int func_020a95a4(Struct_020a95a4_6* arg0, Struct_020a95a4_5* arg1) {
#else
extern "C" ARM int func_020a95a4(Struct_020a95a4_6* arg0, Struct_020a95a4_5* arg1, unsigned char* arg2) {
#endif
    GameState* var0 = GameState::GetInstance();
    Struct_020a95a4_8* var1 = static_cast<Struct_020a95a4_8*>(GetParty_02010828(var0));
    func_0202ae18();
    Struct_020a95a4_2* var2 = GetZone3D_02012fe4();
    GetGameResources();
    Struct_020a95a4_3* var3 = GetQuestManager_02094d6c();
#if !defined(jpn)
    func_020a93e0((char*)arg0);
#endif

    for (int var4 = 0; var4 < arg0->ownPartyCount_1d11_; var4++) {
        unsigned char var5 = arg0->ownPartyOrder_1d0d_[var4];
        Struct_020a95a4_7* var6 = &arg0->pattyMembers_0_[arg0->pattyMemberCount_1d0c_ + var4];
        Struct_020a95a4_5* var7 = NULL;
        int var8;
        for (var8 = 0; var8 < 4; var8++) {
            if (var5 == arg1[var8].unknown_568_) {
                var7 = &arg1[var8];
                break;
            }
        }
        if (var7 == NULL) {
            for (var8 = 0; var8 < 4; var8++) {
                if (arg1[var8].unknown_568_ < 0) {
                    var7 = &arg1[var8];
                }
            }
        }
        if (var7 != NULL) {
            BuildPartyMemberData_02082d6c(var7, var6);
            var7->unknown_568_ = var5;
            memcpy(var7->heldItems_454_, &arg0->heldItems_1d12_[var4], 0x10);
            RemoveHeldItem_020838c4((struct Struct_020838c4*)var7, 0x5612);
            if (var5 == 0) {
                var7->unknown_94c_ = 5;
            }
        }
    }

    var1->pattyMemberCount_2c8c_ = arg0->pattyMemberCount_1d0c_;
    memcpy(var1->pattyMembers_f80_, arg0->pattyMembers_0_, arg0->pattyMemberCount_1d0c_ * sizeof(Struct_020a95a4_7));
    memcpy(var1->unknown_f78_, arg0->ownPartyOrder_1d0d_, 4);
    var1->unknown_f7c_ = arg0->ownPartyCount_1d11_;
    memcpy(var1->unknown_0_, arg0->itemBag_1d5c_, sizeof(arg0->itemBag_1d5c_));
    func_020a093c((struct Struct_0208660c*)var1->unknown_0_, (int)var1->unknown_c_, (int)var1->unknown_13c_, 0x98);
    RemoveItemFromBag_020a0a08((struct ItemBag_02061c04_23*)var1->unknown_0_, 0x5612, 0x63);

    int var9 = 0;
    func_0207c258(var1->unknown_1d4_);
    for (int var10 = 0; var10 < 8; var10++) {
        unsigned short* var11 = GetEquipmentBagItemIds_0207c5f8(var1->unknown_1d4_, var10);
        unsigned char* var12 = GetEquipmentBagCounts_0207c60c(var1->unknown_1d4_, var10);
        short var13 = GetEquipmentBagCapacity_0207c620(var1->unknown_1d4_, var10);
        memcpy(var11, &arg0->equipmentItemIds_1f30_[var9], var13 * 2);
        memcpy(var12, &arg0->equipmentCounts_2710_[var9], var13);
        var9 += var13;
        func_0207c6a8(var1->unknown_1d4_, var10, arg0->unknown_2b00_[var10]);
    }

    memcpy(var1->unknown_e04_, arg0->importantBag_2b08_, sizeof(arg0->importantBag_2b08_));
    func_020a093c((struct Struct_0208660c*)var1->unknown_e04_, (int)var1->unknown_e10_, (int)var1->unknown_ecc_, 0x5e);
    var1->gold_f6c_ = arg0->gold_2c30_;
    var1->depositedGold_f68_ = arg0->depositedGold_2c34_;
    var1->extraRosterSlots_f70_ = arg0->extraRosterSlots_2c38_;
    var1->miniMedalsHandedInCount_f74_ = arg0->miniMedalsHandedInCount_2c3c_;
    memcpy(var1->trickSlots_2c8d_, arg0->trickSlots_2c44_, sizeof(arg0->trickSlots_2c44_));
    Struct_020a95a4_4* var14 = (Struct_020a95a4_4*)var0;
    var1->returnZoneId_2c94_ = arg0->returnZoneId_2c4c_;
    var14->unknown_7e74_ = arg0->returnZoneId_2c4c_;
    memcpy(GetPitfallZoneIdAndPosition_020120a0((char*)var0, 0), arg0->zoneIdAndPosition_2c50_, sizeof(arg0->zoneIdAndPosition_2c50_));
    SetMusicVolumeLevel_0209ca70(gMusicManager_02109bf4, arg0->musicVolumeLevel_2c58_);
    SetSoundEffectVolumeLevel_0205e9f4((struct SoundEffectManager_02108760_2*)gSoundEffectManager_02108760, arg0->soundEffectVolumeLevel_2c59_);
    var1->npcCompanionKind_f7d_ = arg0->npcCompanionKind_2c5a_;
    var14->unknown_63dc_ = arg0->unknown_2c5b_;
    var2->shipZoneId_2786_ = arg0->shipZoneId_2c5c_;
    var2->shipFeatureId_2784_ = arg0->shipFeatureId_2c5e_;
    var2->shipPosition_2774_ = arg0->shipPosition_2c60_;
    var2->shipRotation_2780_ = arg0->shipRotation_2c6c_;
    var2->stepsUntilEncounter_2794_ = arg0->stepsUntilEncounter_2c70_;
    var2->isShipAtSea_2788_ = arg0->isShipAtSea_2c74_;
    var2->starflightStop_27b4_ = arg0->starflightStop_2c75_;
    var2->unknown_27b6_ = arg0->unknown_2c76_;
    var2->starflightDepartureCount_27d0_ = arg0->starflightDepartureCount_2c77_;
    var14->unknown_74fe_ = arg0->playerId_2c78_;
    Struct_020a95a4* var15 = &var2->questersRest_840_;
    var15->suiteGuestBits_1b48_ = arg0->suiteGuestBits_2c80_;
    var15->suiteGuestEventBits_1b4c_ = arg0->suiteGuestEventBits_2c84_;
    memcpy(var3->acceptedQuestBits_4a8_, arg0->acceptedQuestBits_2c88_, sizeof(arg0->acceptedQuestBits_2c88_));
#if !defined(jpn)
    *arg2 = arg0->isGuestSave_2ca2_;
#endif
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
