#include <globaldefs.h>
#include "GameState/GameState.h"

#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif


struct GlobalFlags_02012de8 { unsigned int bits_0_; };

extern "C" void* func_020d6c00(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0205ec34(void);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" int func_02094b5c(void* arg0, int arg1);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void func_020a8ac8(unsigned char* arg0, int arg1);
extern "C" void func_020a8c4c(void* arg0, unsigned char arg1);
extern "C" void LiftPartyMember_020a8b0c(void* lift, int partyMemberIndex);
extern "C" void func_020a8d08(void* arg0, int arg1);
extern "C" void func_020a87d0(void* arg0);
struct Struct_020a84e0 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    unsigned char unknown_4_;
    unsigned char unknown_5_;
};
extern "C" void func_020a8874(struct Struct_020a84e0* arg0);
extern "C" void func_020a88e8(void* arg0);
extern "C" void func_020aeb34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

// USA: UpdateZoneMechanisms_020a84e0
extern "C" ARM void UpdateZoneMechanisms_020a84e0() {
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    struct GlobalFlags_02012de8* globalFlags = (struct GlobalFlags_02012de8*)func_020d6c00();
    Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
    int flagManager = (int)func_0205ec34();
    unsigned char* party;
    int i;
    GameObject* partyMember;
    int featureIndex = 0;
    for (;;) {
        Struct_020134e0::Struct_02018300* feature = GetZoneFeature_0201e664((Struct_020134e0*)(&zone->substruct_6c_), featureIndex);
        featureIndex++;
        if (!feature) {
            break;
        }
        if (feature->type_4_ != 0xc) {
            continue;
        }
        unsigned char* mechanism = (unsigned char*)&feature->typeData_2c_.unknown7_0_;
        party = (unsigned char*)GetParty_02010828(gameState);
        i = 0;
        while (i < *(unsigned char*)(party + 0xf7c)) {
            partyMember = gameState->GetPartyMemberByIndex(*(unsigned char*)(party + 0xf78 + i));
            if (partyMember) {
                if (!func_02046708(globalFlags, 0x200000) &&
                    func_02094b5c(feature, partyMember->obj3D_.unknown_4_) != 0) {
                    switch (mechanism[0]) {
                    case 2:
                        func_020a8ac8(mechanism, partyMember->obj3D_.unknown_4_ & 0xff);
                        break;
                    case 3:
                        func_020a8c4c(mechanism, partyMember->obj3D_.unknown_4_ & 0xff);
                        break;
                    }
                }
                switch (mechanism[0]) {
                case 2:
                    LiftPartyMember_020a8b0c(mechanism, partyMember->obj3D_.unknown_4_ & 0xff);
                    break;
                case 3:
                    func_020a8d08(mechanism, partyMember->obj3D_.unknown_4_ & 0xff);
                    break;
                }
            }
            i++;
        }
        if (!func_02046708(globalFlags, 0x200000) &&
            func_02094b5c(feature, GetOwnPartyLeaderObjectIndex_020100b0(gameState)) != 0) {
            if (mechanism[0] == 1) {
                func_020a87d0(mechanism);
            }
        } else {
            if (mechanism[0] == 1) {
                func_020a8874((struct Struct_020a84e0*)mechanism);
            }
        }
        if (mechanism[0] == 1) {
            func_020a88e8(mechanism);
        }
    }
    if (zone->currentZoneID_ != 0x1644) {
        return;
    }
    if (func_0206dfb0(flagManager, (unsigned char*)flagManager + 0x8c, 0x384) == 0) {
        return;
    }
    func_020aeb34();
}
