#include <globaldefs.h>

#include "Combat/CombatantRecovery.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/GameResources.h"

extern "C" void *GetZone3D_02012fe4(void);
struct Struct_02053f4c;
extern "C" void SetPartyMemberMinimapMarkerPosition_02053f4c(Struct_020236dc_2*, int, int);
extern "C" void SetPartyMemberMinimapZoneGroupNumber_02053f6c(void *, unsigned char);
extern "C" int func_0201b5d8(int);

struct Struct_02021f88 {
    unsigned char hasMapPosition_0_;
    unsigned char groupNumber_1_;
    unsigned char zoneCount_2_;
    unsigned char unknown_3_;
    short *pZoneIds_4_;
    int mapX_8_;
    int mapZ_c_;
    struct Struct_02021f88 *pNext_10_;
};

struct Struct_02026bdc {
#if defined(jpn)
    char unknown_0_[0x6a8];
#else
    char unknown1_0_[0x754];
#endif
    Struct_02021f88 *pZoneGroups_754_;
#if defined(jpn)
    char unknown_6ac_[0x9ca - 0x6ac];
#else
    char unknown_758_[0xa96 - 0x758];
#endif
    unsigned char invalidMapIconMask_a96_;
};

// USA: UpdatePartyMapIcons_02026bdc
extern "C" ARM void UpdatePartyMapIcons_02026bdc(void *subScreenDisplay, int isInvalidationCleared) {
    Struct_02026bdc *display = static_cast<Struct_02026bdc *>(subScreenDisplay);
    GameState *gameState             = GameState::GetInstance();
    for (int i = 0; i < 4; i++) {
        if (gameState->GetGameObjectByIndex(i) == 0) {
            continue;
        }
        if ((display->invalidMapIconMask_a96_ & (1 << i)) == 0) {
            continue;
        }
        GetGameResources();
        Struct_020236dc_2 *member = static_cast<Struct_020236dc_2 *>(GetPartyMemberBaseByIndex_0200ff1c(gameState, i));
        if (member == 0) {
            continue;
        }
        Zone3D *zone = static_cast<Zone3D *>(GetZone3D_02012fe4());
        if (&zone->substruct_c_ == 0 || zone->pUnknownStruct_8_ == 0) {
            return;
        }
        if ((member->obj3D_.unknown_0_ & 0x1000) != 0) {
            if (zone->currentZoneID_ == 10000 || zone->currentZoneID_ == 10100) {
                member->memberFlags_18c_ &= ~8;
                continue;
            }
        }
        Struct_02021f88 *group;
        int var6 = 0;
        if (isInvalidationCleared != 0) {
            display->invalidMapIconMask_a96_ &= ~(1 << i);
        }
        group      = display->pZoneGroups_754_;
        int zoneId = member->obj3D_.GetField06();
        if (zone->currentZoneID_ == 10000 || zone->currentZoneID_ == 10100) {
            if (zoneId < 20000 || zoneId > 29999) {
                zoneId = zoneId / 100 * 100;
            }
            while (group != 0 && var6 == 0) {
                for (int j = 0; j < group->zoneCount_2_ && var6 == 0; j++) {
                    int groupZoneId = static_cast<unsigned short>(group->pZoneIds_4_[j]);
                    if (groupZoneId < 20000 || groupZoneId > 29999) {
                        groupZoneId = groupZoneId / 100 * 100;
                    }
                    if (groupZoneId == zoneId) {
                        member->memberFlags_18c_ |= 8;
                        if (group->hasMapPosition_0_ == 0) {
                            member->memberFlags_18c_ &= ~0x10;
                        } else {
                            member->memberFlags_18c_ |= 0x10;
                            SetPartyMemberMinimapMarkerPosition_02053f4c(member, group->mapX_8_, group->mapZ_c_);
                            SetPartyMemberMinimapZoneGroupNumber_02053f6c(member, group->groupNumber_1_);
                        }
                        var6 = 1;
                    }
                }
                group = group->pNext_10_;
            }
        } else if (func_0201b5d8(zoneId) != 0) {
            GameObject *currentLeader = gameState->GetUnknownGameObject();
            if (currentLeader != 0) {
                int leaderZoneId = currentLeader->obj3D_.GetField06();
                if (leaderZoneId == zoneId) {
                    member->memberFlags_18c_ |= 8;
                    member->memberFlags_18c_ &= ~0x10;
                    var6 = 1;
                }
            }
        } else {
            while (group != 0 && var6 == 0) {
                for (int j = 0; j < group->zoneCount_2_ && var6 == 0; j++) {
                    if (zoneId == static_cast<unsigned short>(group->pZoneIds_4_[j])) {
                        member->memberFlags_18c_ |= 8;
                        if (group->hasMapPosition_0_ == 0) {
                            member->memberFlags_18c_ &= ~0x10;
                        } else {
                            member->memberFlags_18c_ |= 0x10;
                            SetPartyMemberMinimapMarkerPosition_02053f4c(member, group->mapX_8_, group->mapZ_c_);
                            SetPartyMemberMinimapZoneGroupNumber_02053f6c(member, group->groupNumber_1_);
                        }
                        var6 = 1;
                    }
                }
                group = group->pNext_10_;
            }
        }
        if (var6 == 0) {
            member->memberFlags_18c_ &= ~8;
        }
    }
}
