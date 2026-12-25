#if defined(jpn)
enum { Enum_ov017_021c05f4_1788 = 0x4ec, Enum_ov017_021c05f4_396 = 0x180, Enum_ov017_021c05f4_2456 = 0x868, Enum_ov017_021c05f4_2876 = 0x91c };
#else
enum { Enum_ov017_021c05f4_1788 = 0x6fc, Enum_ov017_021c05f4_396 = 0x18c, Enum_ov017_021c05f4_2456 = 0x998, Enum_ov017_021c05f4_2876 = 0xb3c };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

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



extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void* func_020d6c00(void);
extern "C" void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" int IsControllable_02039820(void* object);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
struct Struct_0203402c;
extern "C" int IsInPitfall_0203402c(Struct_0203402c* gameObject);
struct GlobalFlags_02012de8;
extern "C" int func_02046708(GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" int IsOnLadder_02039d7c(char* object);
extern "C" int ReadBrightnessRegister_020c39c8(volatile unsigned short* reg);
struct SoundEffectManager_02108760;
extern "C" int PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
struct TimedMessageQueue_020d7aa0_2;
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2* queue);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* SaveBMDJEntryVisibility_02017c58(void* zone);
extern "C" void InitBattleRecordsTask_ov017_021c0760(unsigned char* task, unsigned char isOpenedFromField);
struct Queue_02046a3c_2;
struct QueueNode_02046a3c;
extern "C" void InsertAfterQueueHead_02046a3c(Queue_02046a3c_2*, QueueNode_02046a3c*);

extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: QueueBattleRecordsTask_ov017_021c05f4
extern "C" ARM void QueueBattleRecordsTask_ov017_021c05f4(void* gameResources, unsigned char isOpenedFromField, unsigned char listId, int isSelectPressRequired) {
    void* messageWindow = GetMessageWindow_020421a0();
    if (isSelectPressRequired != 0) {
        GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
        void* globalFlags = func_020d6c00();
        void* flagManager = func_0205ec34();
        if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x119a) == 0) return;
        if (IsQueueEmpty_02046b08((void**)*(void**)((char*)gameResources + 0x3000 + Enum_ov017_021c05f4_1788)) == 0) return;
        if (IsControllable_02039820(currentLeader) == 0) return;
        if (IsPerformingGesture_020535c8((signed char*)currentLeader) != 0) return;
        if (*(int*)((char*)currentLeader + Enum_ov017_021c05f4_396) & 1) return;
        if (IsInPitfall_0203402c((Struct_0203402c*)currentLeader) != 0 ||
            *(short*)((char*)currentLeader + 0xac) != 0 ||
            *(int*)((char*)messageWindow + Enum_ov017_021c05f4_2456) != 0) return;
        if (func_02046708((GlobalFlags_02012de8*)globalFlags, 0x800) != 0) return;
        if (IsOnLadder_02039d7c((char*)currentLeader) != 0) return;
        if (ReadBrightnessRegister_020c39c8((volatile unsigned short*)0x400006c) != 0) return;
        if (g_keyManager.TestKeysPressed(4) == 0) return;
        *(unsigned short*)((char*)currentLeader + 0xb2) = 0;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    } else {
        if (*(int*)((char*)messageWindow + Enum_ov017_021c05f4_2456) != 0) ResetMessageWindow_02043204((char*)messageWindow);
    }

    void* timedMessageQueue = GetTimedMessageQueue_020d7a50();
    ClearTimedMessageQueue_020d7aa0((TimedMessageQueue_020d7aa0_2*)timedMessageQueue);
    SaveBMDJEntryVisibility_02017c58(GetZone3D_02012fe4());

    InitBattleRecordsTask_ov017_021c0760((unsigned char*)*(void**)((char*)gameResources + 0x3000 + Enum_ov017_021c05f4_2876), isOpenedFromField);
    char* taskPointerBase = (char*)gameResources + 0x3000;
    *((unsigned char*)*(void**)(taskPointerBase + Enum_ov017_021c05f4_2876) + 0x24) = listId;
    InsertAfterQueueHead_02046a3c((Queue_02046a3c_2*)(*(void**)(taskPointerBase + Enum_ov017_021c05f4_1788)), (QueueNode_02046a3c*)(*(void**)(taskPointerBase + Enum_ov017_021c05f4_2876)));
}
