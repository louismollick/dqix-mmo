#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* GetEffectManager_02057924(void);
extern "C" void* func_0202ae18(void);
extern "C" void StopGesture_020531f0(void* gameObject);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
struct Struct_02039df4;
extern "C" void PlaySafePassageEffect_ov017_021c2b6c(void* task);
extern "C" void func_ov017_021c2e50(char* arg0);
extern "C" void func_ov017_021c2ea4(unsigned char* arg0);
extern "C" int CountActiveEffectSlots_02058618(void* arg0);
unsigned long long GetCurrentTimestamp(void);
extern "C" unsigned long long _ll_udiv(unsigned long long arg0, unsigned int arg1, unsigned int arg2);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void func_ov017_021c310c(void* arg0);
extern "C" void LoadFileTables_020a0c0c(void);

// USA: UpdateSafePassageTask_ov017_021c2f3c
#pragma optimize_for_size off
extern "C" ARM void UpdateSafePassageTask_ov017_021c2f3c(unsigned char* task) {
    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    void* effectManager = GetEffectManager_02057924();
    void* wireless = func_0202ae18();

    if (currentLeader == 0) task[0x8c] = 3;
    unsigned char state = task[0x8c];
    if (state == 0) {
        if (currentLeader != 0) {
            StopGesture_020531f0(currentLeader);
            DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
        }

        if (((Object3D*)((struct Struct_02039df4*)currentLeader))->GetField06() == 0x2710 ||
            ((Object3D*)((struct Struct_02039df4*)currentLeader))->GetField06() == 0x2774) {
            task[0x8c] = 2;
            return;
        }

        if (task[0x94] == 0) { task[0x8c] = 1; return; }
        if (task[0x94] != 1) return;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0) {
            task[0x8c] = 2;
            return;
        }
        task[0x8c] = 3;
        return;
    }

    if (state == 1) {
        PlaySafePassageEffect_ov017_021c2b6c(task);
        if (*(void**)(task + 0x90) != 0) task[0x8c] = 2;
        return;
    }
    if (state == 2) {
        if (task[0x94] == 0) {
            func_ov017_021c2e50((char*)task);
            return;
        }
        if (task[0x94] == 1) func_ov017_021c2ea4(task);
        return;
    }
    if (state != 3) return;

    if (*(void**)(task + 0x90) != 0) {
        if (CountActiveEffectSlots_02058618(effectManager) > 0) return;
    }

    unsigned long long elapsedTicks = GetCurrentTimestamp() - *(unsigned long long*)(task + 0x98);
    unsigned long long elapsedTime = _ll_udiv(elapsedTicks << 6, 0x82ea, 0);
    if (elapsedTime < 0x4b0) return;

    task[0x1] = 1;
    func_ov017_021c310c(task);
    if (task[0x96] != 0) LoadFileTables_020a0c0c();
    if (currentLeader != 0) EnablePlayerControl_020397c0(currentLeader);
}
