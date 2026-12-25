#if defined(jpn)
enum { Enum_ov017_021b5348_68 = 0x40, Enum_ov017_021b5348_772 = 0x300, Enum_ov017_021b5348_776 = 0x304 };
#else
enum { Enum_ov017_021b5348_68 = 0x44, Enum_ov017_021b5348_772 = 0x304, Enum_ov017_021b5348_776 = 0x308 };
#endif

#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
struct Struct_020534ac_2;
struct Struct_020534ac;
extern "C" void __clear(void* arg0, int arg1);
struct Struct_0209c0c0 {
    unsigned short ids_0_[12];
    unsigned short count_18_;
};
extern "C" ARM unsigned short CopyZoneMonsterIds_0209c0c0(struct Struct_0209c0c0* source, struct Struct_0209c0c0* destination);
struct FieldMonsterList_020287b4_4;
extern "C" void ResetFieldMonsterList_0206ee60(struct FieldMonsterList_020287b4_4* fieldMonsterList);
struct Struct_02013fb4;
extern "C" void RunFieldMonsterDataScript_0206ee80(void* fieldMonsterList, void* monsterAllocator, struct Struct_02013fb4* fileData, int fileSize, void* monsterIds, short monsterIdCount);
extern "C" void FinishZoneMonsterLoad_ov017_021b5648(void* task);

extern char gMonsterBattleDataOverridesPath_ov017_021d7bdc;

struct Struct_ov017_021b5348_2 {
    char unknown_0_[8];
    void* pActiveZone_8_;
    int loadTaskId_c_;
    unsigned char step_10_;
};

struct Struct_ov017_021b5348 {
    char unknown_0_[Enum_ov017_021b5348_776];
    unsigned char fieldMonsterCount_308_;
};

// USA: LoadFieldMonsterData_ov017_021b5348
extern "C" ARM void LoadFieldMonsterData_ov017_021b5348(struct Struct_ov017_021b5348_2* task) {
    void* activeZone;
    GameState::GetInstance();
    int loader = (int)BackgroundLoader::GetInstance();
    func_0202ae18();
    if (!((BackgroundLoader*)(loader))->GetTaskStatus((int)(task->loadTaskId_c_))) {
        return;
    }

    activeZone = task->pActiveZone_8_;
    if (((BackgroundLoader*)((struct Struct_020534ac_2*)loader))->GetDetailedTaskStatus((int)(task->loadTaskId_c_)) == 2) {
        int fileSize, fileData;
        ((BackgroundLoader*)((struct Struct_020534ac*)loader))->GetLoadedFileByID((int)(task->loadTaskId_c_), (void**)(&fileData), (unsigned int*)(&fileSize));
        if (fileData != 0) {
            char* activeZoneBytes = (char*)task->pActiveZone_8_;
            unsigned short monsterIds[12];
            __clear(monsterIds, 0x18);
            short monsterCount = (short)CopyZoneMonsterIds_0209c0c0((struct Struct_0209c0c0*)(activeZoneBytes + Enum_ov017_021b5348_68), (struct Struct_0209c0c0*)monsterIds);
            ResetFieldMonsterList_0206ee60((struct FieldMonsterList_020287b4_4*)((char*)activeZone + Enum_ov017_021b5348_772));
            void* monsterAllocator = *(void**)((char*)task->pActiveZone_8_ + 0x10);
            RunFieldMonsterDataScript_0206ee80((char*)activeZone + Enum_ov017_021b5348_772, monsterAllocator, (struct Struct_02013fb4*)fileData, (short)fileSize, monsterIds, monsterCount);
        }
    }

    ((BackgroundLoader*)(loader))->RemoveTask((int)(task->loadTaskId_c_));
    task->loadTaskId_c_ = -1;
    int var8 = 0;
    if (((struct Struct_ov017_021b5348*)activeZone)->fieldMonsterCount_308_ > var8) {
        task->loadTaskId_c_ = ((BackgroundLoader*)(loader))->QueueLoadFile((const char*)((int)&gMonsterBattleDataOverridesPath_ov017_021d7bdc), (SafeAllocator*)(0));
        task->step_10_ = 8;
    } else {
        FinishZoneMonsterLoad_ov017_021b5648(task);
    }
}
