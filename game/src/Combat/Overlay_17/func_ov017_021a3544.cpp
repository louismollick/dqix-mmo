#include <globaldefs.h>

extern "C" {
    void UpdateTeleportTask_ov017_021acdf4(void*, void*);
    void UpdateEquipMenuTask_ov017_021a1284(void*, void*);
    void UpdateZoneLoadTask_ov017_0219e384(void*, void*);
    void func_ov017_021bb1a4(void*, void*);
    void UpdateTalkTask_ov017_021b8e8c(void*, void*);
    void UpdateDoorZoneChangeTask_ov017_021ab280(void*, void*);
    void UpdateBattleManager_ov017_021b790c(void*, void*);
    void UpdateFieldMenuTask_ov017_021a5600(void*, void*);
    void func_ov017_021bf534(void*, void*);
    void UpdateInnTask_ov017_021bacd8(void*, void*);
    void UpdateChurchTask_ov017_021ba998(void*, void*);
    void UpdateBankTask_ov003_0217e3b8(void*, void*);
    void UpdateShopTask_ov017_021b2ce8(void*, void*);
    void UpdatePartyMemberModelLoadTask_ov017_021b2fac(void*, void*);
    void UpdatePotOrBarrelLootTask_ov017_021b58b8(void*, void*);
    void UpdateBattleTransitionTask_ov017_021b6290(void*, void*);
    void UpdatePattyMenuTask_ov017_021b688c(void*, void*);
    void UpdateCompanionCreationTask_ov003_0217e6b0(void*, void*);
    void func_ov017_021aa41c(void*, void*);
    void UpdateDeadPartyMenuTask_ov017_021aa59c(void*, void*);
    void UpdateEvacTask_ov017_021abba8(void*, void*);
    void UpdateBookshelfTask_ov017_021ac3b0(void*, void*);
    void UpdateCallToArmsTask_ov017_021c01a4(void*, void*);
    void UpdateChestOpeningTask_ov017_021adcb0(void*, void*);
    void UpdateFieldItemSpotPickupTask_ov017_021ae85c(void*, void*);
    void UpdatePlayerJoinTask_ov017_021af66c(void*, void*);
    void UpdatePlayerLeaveTask_ov017_021b11d8(void*, void*);
    void UpdateDefeatedMonsterListTask_ov017_021c03a4(void*, void*);
    void UpdateBattleRecordsTask_ov017_021c0850(void*, void*);
    void UpdateInnReceptionTask_ov003_0217ef58(void*, void*);
    void UpdateKrakPotTask_ov017_021b1564(void*, void*);
    void UpdateWirelessTask_ov017_021b1e24(void*, void*);
    void UpdateMenuTask_ov017_021b228c(void*, void*);
    void UpdateAbbeyTask_ov017_021c1404(void*, void*);
    void UpdateProfileSettingsTask_ov017_021c17fc(void*, void*);
    void UpdateFieldObjectReloadTask_ov017_021c16cc(void*, void*);
    void UpdateWingsAndHaloTask_ov017_021bdc34(void*, void*);
    void UpdateGrottoDiscoveryTask_ov017_021be0c4(void*, void*);
    void UpdateGrottoNamePopupTask_ov017_021bec00(void*, void*);
    void UpdateStopFollowingTreasureMapTask_ov017_021bf014(void*, void*);
    void UpdateGrottoBossIntroTask_ov004_0216fa3c(void*, void*);
    void UpdateVehicleDepartureTask_ov017_021c1af0(void*, void*);
    void UpdateStarflightStopMenuTask_ov017_021a86d0(void*, void*);
    void UpdateShipPromptTask_ov017_021a9454(void*, void*);
    void UpdateBattleRecordsDialogTask_ov017_021a9768(void*, void*);
    void UpdateTreasureMapRewardTask_ov017_021a9bf8(void*, void*);
    void UpdatePartyHPToOneTask_ov017_021aa1ac(void*, void*);
    void UpdateArrivalEffectTask_ov017_021a6648(void*, void*);
    void UpdateStarflightBoardingTask_ov017_021a6c2c(void*, void*);
    void UpdateStarflightPromptTask_ov017_021a7378(void*, void*);
    void UpdateItemTransferReceiveTask_ov017_021a7e14(void*, void*);
    void UpdateNPCCompanionLoadTask_ov017_021c1e6c(void*, void*);
    void UpdateTreasureMapTask_020d80b0(void*, void*);
    void UpdateFieldPitfallTask_ov017_021c26ac(void*, void*);
    void UpdateMonsterSummonTask_ov017_021c2784(void*, void*);
    void UpdateSafePassageTask_ov017_021c2f3c(void*, void*);
    void UpdatePartyMemberMessageTask_ov017_021c3194(void*, void*);
    void UpdateEvacOfferTask_020d9870(void*, void*);
    void UpdateQuestCancelTask_020d9e44(void*, void*);
    void UpdateQuestMessageTask_020d9b34(void*, void*);
    void UpdateVocationLevelTask_020e3c94(void*, void*);
    void UpdateGuestGrottoExitTask_ov017_021be468(void*, void*);
}

struct Struct_ov017_021a3544;
extern "C" void func_ov017_021b4710(Struct_ov017_021a3544* arg0, void* arg1);
extern "C" void func_ov017_021acce4(void*, void*);
struct Struct_020dbcc4;
extern "C" void func_020dbcc4(struct Struct_020dbcc4* arg0, void* arg1);
extern "C" void UpdateRoomSelectTask_020dac94(void* task, void*);
struct Struct_ov017_021a3544_2;
extern "C" void func_ov017_021a7b38(Struct_ov017_021a3544_2* arg0, void* arg1);
struct Struct_ov017_021a3544_3;
extern "C" void func_ov017_021aef0c(Struct_ov017_021a3544_3* arg0, void* arg1);
struct Struct_ov017_021a3544_4;
extern "C" void func_ov017_021b8c84(Struct_ov017_021a3544_4* arg0, void* arg1);

// USA: UpdateTask_ov017_021a3544
extern "C" ARM void UpdateTask_ov017_021a3544(void* queue, void* task) {
    if (!task) return;

    switch (*(signed char*)task) {
    case 1:
        UpdateTeleportTask_ov017_021acdf4(task, queue);
        break;
    case 2:
        UpdateEquipMenuTask_ov017_021a1284(task, queue);
        break;
    case 3:
        UpdateZoneLoadTask_ov017_0219e384(task, queue);
        break;
    case 5:
        UpdateTalkTask_ov017_021b8e8c(task, queue);
        break;
    case 10:
        UpdateBattleManager_ov017_021b790c(task, queue);
        break;
    case 12:
        UpdateFieldMenuTask_ov017_021a5600(task, queue);
        break;
    case 13:
        func_ov017_021bf534(task, queue);
        break;
    case 14:
        func_ov017_021b8c84((Struct_ov017_021a3544_4*)task, queue);
        break;
    case 15:
        UpdateInnTask_ov017_021bacd8(task, queue);
        break;
    case 16:
        UpdateChurchTask_ov017_021ba998(task, queue);
        break;
    case 17:
        UpdateBankTask_ov003_0217e3b8(task, queue);
        break;
    case 4:
        func_ov017_021bb1a4(task, queue);
        break;
    case 18:
        UpdateShopTask_ov017_021b2ce8(task, queue);
        break;
    case 19:
        UpdatePartyMemberModelLoadTask_ov017_021b2fac(task, queue);
        break;
    case 20:
        func_ov017_021b4710((Struct_ov017_021a3544*)task, queue);
        break;
    case 21:
        UpdatePotOrBarrelLootTask_ov017_021b58b8(task, queue);
        break;
    case 22:
        UpdateBattleTransitionTask_ov017_021b6290(task, queue);
        break;
    case 23:
        UpdatePattyMenuTask_ov017_021b688c(task, queue);
        break;
    case 24:
        UpdateCompanionCreationTask_ov003_0217e6b0(task, queue);
        break;
    case 25:
        func_ov017_021aa41c(task, queue);
        break;
    case 26:
        UpdateDeadPartyMenuTask_ov017_021aa59c(task, queue);
        break;
    case 6:
        UpdateDoorZoneChangeTask_ov017_021ab280(task, queue);
        break;
    case 28:
        UpdateEvacTask_ov017_021abba8(task, queue);
        break;
    case 30:
        UpdateBookshelfTask_ov017_021ac3b0(task, queue);
        break;
    case 31:
        func_ov017_021acce4(task, queue);
        break;
    case 32:
        UpdateCallToArmsTask_ov017_021c01a4(task, queue);
        break;
    case 33:
        UpdateChestOpeningTask_ov017_021adcb0(task, queue);
        break;
    case 35:
        UpdateFieldItemSpotPickupTask_ov017_021ae85c(task, queue);
        break;
    case 37:
        func_ov017_021aef0c((Struct_ov017_021a3544_3*)task, queue);
        break;
    case 38:
        UpdatePlayerJoinTask_ov017_021af66c(task, queue);
        break;
    case 39:
        UpdatePlayerLeaveTask_ov017_021b11d8(task, queue);
        break;
    case 40:
        UpdateDefeatedMonsterListTask_ov017_021c03a4(task, queue);
        break;
    case 41:
        UpdateBattleRecordsTask_ov017_021c0850(task, queue);
        break;
    case 42:
        UpdateInnReceptionTask_ov003_0217ef58(task, queue);
        break;
    case 43:
        UpdateKrakPotTask_ov017_021b1564(task, queue);
        break;
    case 44:
        UpdateWirelessTask_ov017_021b1e24(task, queue);
        break;
    case 45:
        UpdateMenuTask_ov017_021b228c(task, queue);
        break;
    case 46:
        UpdateAbbeyTask_ov017_021c1404(task, queue);
        break;
    case 47:
        UpdateProfileSettingsTask_ov017_021c17fc(task, queue);
        break;
    case 48:
        UpdateFieldObjectReloadTask_ov017_021c16cc(task, queue);
        break;
    case 50:
        UpdateWingsAndHaloTask_ov017_021bdc34(task, queue);
        break;
    case 51:
        UpdateGrottoDiscoveryTask_ov017_021be0c4(task, queue);
        break;
    case 59:
        UpdateTreasureMapRewardTask_ov017_021a9bf8(task, queue);
        break;
    case 52:
        UpdateGrottoNamePopupTask_ov017_021bec00(task, queue);
        break;
    case 53:
        UpdateStopFollowingTreasureMapTask_ov017_021bf014(task, queue);
        break;
    case 54:
        UpdateGrottoBossIntroTask_ov004_0216fa3c(task, queue);
        break;
    case 55:
        UpdateVehicleDepartureTask_ov017_021c1af0(task, queue);
        break;
    case 56:
        UpdateStarflightStopMenuTask_ov017_021a86d0(task, queue);
        break;
    case 57:
        UpdateShipPromptTask_ov017_021a9454(task, queue);
        break;
    case 58:
        UpdateBattleRecordsDialogTask_ov017_021a9768(task, queue);
        break;
    case 60:
        UpdatePartyHPToOneTask_ov017_021aa1ac(task, queue);
        break;
    case 61:
        UpdateArrivalEffectTask_ov017_021a6648(task, queue);
        break;
    case 62:
        UpdateStarflightBoardingTask_ov017_021a6c2c(task, queue);
        break;
    case 63:
        UpdateStarflightPromptTask_ov017_021a7378(task, queue);
        break;
    case 64:
        func_ov017_021a7b38((Struct_ov017_021a3544_2*)task, queue);
        break;
    case 65:
        UpdateItemTransferReceiveTask_ov017_021a7e14(task, queue);
        break;
    case 66:
        UpdateNPCCompanionLoadTask_ov017_021c1e6c(task, queue);
        break;
    case 67:
        UpdateTreasureMapTask_020d80b0(task, queue);
        break;
    case 68:
        UpdateFieldPitfallTask_ov017_021c26ac(task, queue);
        break;
    case 69:
        UpdateMonsterSummonTask_ov017_021c2784(task, queue);
        break;
    case 70:
        UpdateSafePassageTask_ov017_021c2f3c(task, queue);
        break;
    case 71:
        UpdatePartyMemberMessageTask_ov017_021c3194(task, queue);
        break;
    case 72:
        UpdateEvacOfferTask_020d9870(task, queue);
        break;
    case 73:
        UpdateQuestCancelTask_020d9e44(task, queue);
        break;
    case 74:
        UpdateQuestMessageTask_020d9b34(task, queue);
        break;
    case 75:
        UpdateRoomSelectTask_020dac94(task, queue);
        break;
    case 76:
        func_020dbcc4((Struct_020dbcc4*)task, queue);
        break;
    case 77:
        UpdateVocationLevelTask_020e3c94(task, queue);
        break;
    case 78:
        UpdateGuestGrottoExitTask_ov017_021be468(task, queue);
        break;
    default:
        break;
    }
}
