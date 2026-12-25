#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ec84 func_0202e7f4
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif


struct Struct_020a75ec {
    Object3D obj3D_0_;
    short unknown_ac_;
    short targetFacing_ae_;
    char unknown_b0_[4];
    short maxMoveSpeed_b4_;
    char unknown_b6_[0x7a];
    unsigned int wrapFlags_130_;
    char unknown_134_[8];
    unsigned short swayAngle_13c_;
    short unknown_13e_;
    int swayOffset_140_;
    Vector3i previousPosition_144_;
    unsigned char unknown_150_;
    char unknown_151_[3];
    unsigned char isControllable_154_;
    char unknown_155_[5];
    unsigned char unknown_15a_;
};
struct Struct_020a75ec_2 { Object3D obj3D_0_; unsigned short fallSpeed_ac_; };
struct Queue_02038598_5;
struct Struct_02010604;
struct Struct_02015ef4;
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void UpdateGameObject_020332ac(Struct_020a75ec*);
extern "C" void UpdateShipMovementFromInput_020a78dc(Struct_020a75ec*);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void* GetParty_02010828(GameState*);
extern "C" void* func_020100bc(GameState*);
extern "C" int func_0202ec84(void*, Struct_02015ef4*, int*, int*);
extern "C" void* func_0205ec34();
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" int SetMotion_02033b88(Struct_02010604*, int);
extern "C" void func_ov017_021a93f0(GameResources*, int, int);

#if defined(jpn)
enum { Enum_020a75ec_10100 = 0x27b4, Enum_020a75ec_10112 = 0x27c0 };
#else
enum { Enum_020a75ec_10100 = 0x2774, Enum_020a75ec_10112 = 0x2780 };
#endif

// USA: UpdateShip_020a75ec
extern "C" ARM void UpdateShip_020a75ec(Struct_020a75ec* ship) {
    GameState* gameState = GameState::GetInstance();
    Zone3D* zone = GetZone3D_02012fe4();
    short maxMoveSpeed = ship->maxMoveSpeed_b4_;
    UpdateGameObject_020332ac(ship);
    ship->maxMoveSpeed_b4_ = maxMoveSpeed;
    UpdateShipMovementFromInput_020a78dc(ship);
    ship->swayAngle_13c_ += gameState->GetTickCount() * 364;
    ship->swayOffset_140_ = g_fixSinCosTable[((ship->swayAngle_13c_ >> 4) * 2 + 1)] >> 4;
    if (zone->currentZoneID_ != 10000) return;
    Vector3i position;
    int isWrapped = 0;
    position = ship->obj3D_0_.position_;
    ship->wrapFlags_130_ = 0;
    if (position.x >= 0x90000) {
        position.x -= 0x120000;
        ship->wrapFlags_130_ |= 1;
        isWrapped = 1;
    } else if (position.x < -0x90000) {
        position.x += 0x120000;
        ship->wrapFlags_130_ |= 2;
        isWrapped = 1;
    }
    if (position.z >= 0x70000) {
        position.z -= 0xe0000;
        ship->wrapFlags_130_ |= 4;
        isWrapped = 1;
    } else if (position.z < -0x70000) {
        position.z += 0xe0000;
        ship->wrapFlags_130_ |= 8;
        isWrapped = 1;
    }
    if (isWrapped) {
        ship->obj3D_0_.position_ = position;
        ship->previousPosition_144_ = position;
    }
    GameResources* gameResources = GetGameResources();
    void* taskQueue = gameResources->unknown_ptr_array_36fc[0];
    if (!IsTypeInQueue_02046b60((Queue_02038598_5*)taskQueue, 3) && !IsTypeInQueue_02046b60((Queue_02038598_5*)taskQueue, 1)) {
        unsigned char* partyBytes = (unsigned char*)GetParty_02010828(gameState);
        for (int i = 0; i < partyBytes[0xf7c]; i++) {
            Struct_020a75ec_2* partyMember = (Struct_020a75ec_2*)gameState->GetPartyMemberByIndex(*(partyBytes + 0xf78 + i));
            if (partyMember) {
                partyMember->obj3D_0_.position_ = ship->obj3D_0_.position_;
                partyMember->fallSpeed_ac_ = 0;
            }
        }
        *(Vector3i*)((char*)zone + Enum_020a75ec_10100) = ship->obj3D_0_.position_;
        *(int*)((char*)zone + Enum_020a75ec_10112) = ship->targetFacing_ae_;
    }
    int screenX;
    int screenY;
    void* camera = func_020100bc(gameState);
    int isShipTouched = 0;
    if (func_0202ec84(camera, (Struct_02015ef4*)&ship->obj3D_0_.position_, &screenX, &screenY) == 0) {
        int touchX;
        int touchY;
        if (g_touchInput.released_ && (unsigned int)g_touchInput.prevTimeHeld_ < 10) {
            touchX = g_touchInput.prevX_;
            touchY = g_touchInput.prevY_;
        }
        if (screenX - 16 < touchX && touchX < screenX + 16 && screenY - 20 < touchY && touchY < screenY + 8) isShipTouched = 1;
    }
#if !defined(jpn)
    unsigned char* flagManager = (unsigned char*)func_0205ec34();
#endif
    if (g_keyManager.TestKeysPressed(2) || isShipTouched) {
        if (IsQueueEmpty_02046b08((void**)taskQueue)
#if !defined(jpn)
            && func_0206dfb0((int)flagManager, flagManager + 0x8c, 43)
#endif
        ) {
            ship->unknown_15a_ = 0;
            ship->isControllable_154_ = 0;
            SetMotion_02033b88((Struct_02010604*)ship, 0);
            func_ov017_021a93f0(gameResources, 0, 1);
        }
    }
}
