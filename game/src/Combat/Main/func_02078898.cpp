#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };

struct Struct_02039df4 { char unknown_0_[0x6]; unsigned short unknown_6_; };

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

struct Struct_02037d88_8;

extern "C" struct Struct_ov009_0218aa28 func_02034104(void* arg0);
extern "C" int fix32_Atan2(int arg0, int arg1);

extern char gSoundEffectManager_02108760;

struct Struct_02078898 {
    char unknown_0_[0x6];
    unsigned short unknown_6_;
    char unknown_8_[0x44 - 0x8];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0xb2 - 0x50];
    unsigned short moveSpeed_b2_;
    char unknown_b4_[0x166 - 0xb4];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x17c - 0x168];
    unsigned char isStoppedByWall_17c_;
};

#if defined(jpn)
enum { Enum_02078898_1844 = 0x524 };
#else
enum { Enum_02078898_1844 = 0x734 };
#endif

// USA: EnterFieldMonsterAlertState_02078898
extern "C" ARM int EnterFieldMonsterAlertState_02078898(struct Struct_02078898* monster) {
    GameState* gameState = GameState::GetInstance();
    unsigned short targetObjectIndex = monster->targetObjectIndex_166_;
    GameObject* targetObject = gameState->GetMaybeWanderingMonsterByIndex(targetObjectIndex);
    if (targetObject == 0) return 0;

    void* gameResources = GetGameResources();
    char* var4 = (char*)gameResources + 0x3000;
    void* eventTask = *(void**)(var4 + Enum_02078898_1844);

    GameObject* protagonist = gameState->GetProtagonist();
    unsigned short protagonistZoneId = ((Object3D*)((struct Struct_02039df4*)protagonist))->GetField06();
    unsigned short zoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
    if (protagonistZoneId == zoneId && *((unsigned char*)eventTask + 3) == 0) {
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 6, 0);
    }

    struct Struct_ov009_0218aa28 targetPosition = func_02034104(targetObject);
    struct Struct_ov009_0218aa28 direction;
    Vector3fix_Subtract((const Vector3fix*)&targetPosition, (const Vector3fix*)&monster->position_44_, (Vector3fix*)&direction);
    Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
    int angle = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);
    SetFacing_02033834((struct Struct_02033834_2*)monster, angle);

    monster->moveSpeed_b2_ = 0;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 0);
    ((Object3D*)((unsigned char*)monster))->DisableFlag(0x80);
    ((Object3D*)((struct Struct_02037d88_8*)monster))->SetInheritedAlpha(0x1f);
    monster->isStoppedByWall_17c_ = 0;
    return 1;
}
