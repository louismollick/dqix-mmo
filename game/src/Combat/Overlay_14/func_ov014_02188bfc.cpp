#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

struct Struct_ov014_02188bfc {
    char unknown_0_[0x14];
    short monsterListId_14_;
    short step_16_;
    int unknown_18_;
    SafeAllocator* pAllocator_1c_;
};

struct Struct_ov014_021845ec;
extern "C" bool ResetMonsterHauntsLoad_ov014_02188d10(Struct_ov014_021845ec*);
struct Struct_ov014_021844c4;
extern "C" bool func_ov014_02188bd0(Struct_ov014_021844c4*);
extern "C" bool UpdateMonsterHauntsLoad_ov014_02188c34(Struct_ov014_02188bfc* monsterHaunts);

// USA: StartMonsterHauntsLoad_ov014_02188bfc
extern "C" ARM bool StartMonsterHauntsLoad_ov014_02188bfc(Struct_ov014_02188bfc* monsterHaunts, SafeAllocator* allocator, short monsterListId) {
    ResetMonsterHauntsLoad_ov014_02188d10((Struct_ov014_021845ec*)monsterHaunts);
    func_ov014_02188bd0((Struct_ov014_021844c4*)monsterHaunts);
    monsterHaunts->monsterListId_14_ = monsterListId;
    monsterHaunts->pAllocator_1c_ = allocator;
    monsterHaunts->step_16_ = 1;
    return UpdateMonsterHauntsLoad_ov014_02188c34(monsterHaunts);
}
