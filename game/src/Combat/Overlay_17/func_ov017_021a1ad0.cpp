#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct ActiveZone_020fdd44 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 2;
    unsigned short unknown_2_2_ : 1;
    unsigned short unknown_2_3_ : 13;
};
struct ActiveZone_02028bac;
struct FieldMonster_02076a8c_2;
struct Struct_ov017_021a1ad0 {
    Object3D obj3D_0_;
    char unknown_ac_[0x130 - 0xac];
    int state_130_;
    char unknown_134_[0x17d - 0x134];
    unsigned char monsterFlags_17d_;
};
struct Struct_ov017_021a1ad0_2 {
    Vector3fix maxCorner_0_;
    Vector3fix minCorner_c_;
};
union Struct_ov017_021a1ad0_3 {
    Vector3fix vector_0_;
    unsigned int unknown1_0_[3];
};
struct Struct_ov017_021a1ad0_4 {
    Vector3fix monsterPosition_0_;
    Struct_ov017_021a1ad0_3 boxCenter_c_;
    Struct_ov017_021a1ad0_2 box_18_;
    Struct_ov017_021a1ad0_3 memberPosition_30_;

    Struct_ov017_021a1ad0_4(const Vector3fix& arg0) : monsterPosition_0_(arg0) {}
};
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4();
extern "C" ActiveZone_020fdd44* GetActiveZoneByIndex_02028bac(ActiveZone_02028bac*, int);
extern "C" ActiveZone_020fdd44* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
extern "C" void UpdateFieldMonster_02076b58(FieldMonster_02076a8c_2*);
extern "C" int func_0201b5d8(int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void func_ov017_021c9544(int, int, int, int);
extern "C" int* func_0202ae18();
extern "C" unsigned short* GetZone3D_02012fe4();
extern "C" int IsNotLocalWirelessGuest_0202c508(int*);
extern "C" void func_02034104(Vector3fix*, GameObject*);
extern "C" int IsPointInBoundingBox_02031118(Vector3fix*, Struct_ov017_021a1ad0_2*);
extern "C" void InitFieldMonster_02076a8c(Struct_ov017_021a1ad0*);

// USA: UpdateFieldMonsters_ov017_021a1ad0
extern "C" ARM void UpdateFieldMonsters_ov017_021a1ad0() {
    GameState* gameState = GameState::GetInstance();
    ActiveZone_020fdd44* activeZones = GetActiveZones_02027ca4();
    int* wireless = func_0202ae18();
    unsigned short* zone = GetZone3D_02012fe4();
    if (IsNotLocalWirelessGuest_0202c508(wireless)) {
        int firstMonsterIndex;
        int i;
        ActiveZone_020fdd44* activeZone;
        for (i = 0; i < 4; i++) {
            activeZone = GetActiveZoneByIndex_02028bac((ActiveZone_02028bac*)activeZones, i);
            if (!activeZone->unknown_2_2_) continue;
            firstMonsterIndex = i * 12 + 0x70;
            int targetObjectIndex = -1;
            for (int j = 0; j < 12; j++) {
                Struct_ov017_021a1ad0* monster = (Struct_ov017_021a1ad0*)gameState->GetMaybeFieldMonsterByIndex(j + firstMonsterIndex);
                if (!monster || !monster->obj3D_0_.IsVisible()) continue;
                UpdateFieldMonster_02076b58((FieldMonster_02076a8c_2*)monster);
                int isRemovable = 1;
                if ((monster->monsterFlags_17d_ & 2) || (monster->monsterFlags_17d_ & 4) || func_0201b5d8(*zone)) isRemovable = 0;
                if (monster->monsterFlags_17d_ & 8) isRemovable = 0;
                if (!isRemovable) continue;
                int isFarFromMembers;
                {
                    GameObject* checkedMonster;
                    GameState* rangeCheckGameState = GameState::GetInstance();
                    checkedMonster = rangeCheckGameState->GetMaybeFieldMonsterByIndex(j + firstMonsterIndex);
                    if (!checkedMonster) isFarFromMembers = 0;
                    else {
                        Struct_ov017_021a1ad0_4 rangeCheck(checkedMonster->obj3D_.position_);
                        for (int k = 0; k < 4; k++) {
                            GameObject* member = rangeCheckGameState->GetMaybeWanderingMonsterByIndex(k);
                            if (!member) continue;
                            int memberZoneId = member->obj3D_.GetField06();
                            if (memberZoneId != checkedMonster->obj3D_.GetField06()) continue;
                            func_02034104(&rangeCheck.memberPosition_30_.vector_0_, member);
                            rangeCheck.boxCenter_c_ = rangeCheck.memberPosition_30_;
                            rangeCheck.box_18_.maxCorner_0_ = rangeCheck.boxCenter_c_.vector_0_;
                            rangeCheck.box_18_.maxCorner_0_.x += 0x19000;
                            rangeCheck.box_18_.maxCorner_0_.y += 0x19000;
                            rangeCheck.box_18_.maxCorner_0_.z += 0x19000;
                            rangeCheck.box_18_.minCorner_c_ = rangeCheck.boxCenter_c_.vector_0_;
                            rangeCheck.box_18_.minCorner_c_.x -= 0x19000;
                            rangeCheck.box_18_.minCorner_c_.y -= 0x19000;
                            rangeCheck.box_18_.minCorner_c_.z -= 0x19000;
                            if (IsPointInBoundingBox_02031118(&rangeCheck.monsterPosition_0_, &rangeCheck.box_18_)) {
                                isFarFromMembers = 0;
                                goto collisionComplete;
                            }
                        }
                        isFarFromMembers = 1;
                    }
                }
collisionComplete:
                if (isFarFromMembers && monster->state_130_ != 8 && monster->state_130_ != 9) {
                    InitFieldMonster_02076a8c(monster);
                    monster->obj3D_0_.MakeHidden();
                    if (IsLocalWirelessOn_0202b7d8(wireless) && activeZone) {
                        func_ov017_021c9544(activeZone->zoneId_0_, j, monster->obj3D_0_.unknown_2_, targetObjectIndex);
                    }
                }
            }
        }
    } else {
        ActiveZone_020fdd44* currentActiveZone = FindActiveZone_02028bd0(activeZones, *zone);
        if (!currentActiveZone) return;
        for (int i = 0; i < 12; i++) {
            Struct_ov017_021a1ad0* currentZoneMonster = (Struct_ov017_021a1ad0*)gameState->GetMaybeFieldMonsterByIndex(currentActiveZone->unknown_2_0_ * 12 + 0x70 + i);
            if (currentZoneMonster && currentZoneMonster->obj3D_0_.IsVisible()) UpdateFieldMonster_02076b58((FieldMonster_02076a8c_2*)currentZoneMonster);
        }
    }
}
