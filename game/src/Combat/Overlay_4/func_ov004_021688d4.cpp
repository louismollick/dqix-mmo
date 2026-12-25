#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" int GetMessageWindow_020421a0();
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void* FindNPCById_0203df78(void* npcManager, int id);

struct Struct_0203de84;
struct NPC_0203de84_2;
extern "C" void GetNPCPosition_020406f8(struct Struct_0203de84* outPosition, struct NPC_0203de84_2* npc);

struct Struct_ov004_021688d4 { unsigned int components_0_[3]; };

extern "C" int FindNPCIndexById_0203dfdc(void* npcManager, int id);
struct Struct_02040a90;
extern "C" int func_02040a90(struct Struct_02040a90* arg0);

extern "C" int fix32_Atan2(int, int);
struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

extern "C" int func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void);

extern "C" int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask);
extern "C" void func_02011b3c(void* arg0, unsigned char arg1);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: StartCelestriaTalk_ov004_021688d4
extern "C" ARM int StartCelestriaTalk_ov004_021688d4(void) {
    char* messageWindow = (char*)(int)GetMessageWindow_020421a0();
    void* npcManager = GetNPCManager_0203cf4c();
    void* npc = FindNPCById_0203df78(npcManager, 6);
    if (npc) {
        GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
        struct Struct_ov004_021688d4 npcPosition;
        struct Struct_ov004_021688d4 leaderPosition;
        struct Struct_ov004_021688d4 npcPositionOutput;
        GetNPCPosition_020406f8((struct Struct_0203de84*)&npcPositionOutput, (struct NPC_0203de84_2*)npc);
        npcPosition = npcPositionOutput;
        leaderPosition = *(struct Struct_ov004_021688d4*)((char*)currentLeader + 0x44);

        int npcIndex = FindNPCIndexById_0203dfdc(npcManager, 6);
#if defined(jpn)
        *(int*)(messageWindow + 0x1708) = npcIndex;
#else
        *(int*)(messageWindow + 0x1838) = npcIndex;
#endif

        int npcFacing = func_02040a90((struct Struct_02040a90*)npc);
#if defined(jpn)
        *(int*)(messageWindow + 0x170c) = npcFacing;
#else
        *(int*)(messageWindow + 0x183c) = npcFacing;
#endif

        int deltaX = (int)npcPosition.components_0_[0] - (int)leaderPosition.components_0_[0];
        int deltaZ = (int)npcPosition.components_0_[2] - (int)leaderPosition.components_0_[2];
        int angle = fix32_Atan2(deltaX, deltaZ);
        int facing = fix32ReduceAngle0To2Pi(angle);
        SetFacing_02033834((struct Struct_02033834_2*)currentLeader, facing);
    }

    func_0202ae18();
    if (IsNotLocalWirelessGuest_0202c508()) {
        GameState* gameState = GameState::GetInstance();
        if (TestRealmOfTheMightyFlags_02011b50(gameState, 0x10)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        }
        func_02011b3c(gameState, 0x10);
    }
    return 0;
}
