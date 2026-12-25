#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

extern "C" int GetSkillAdjustedMPCost_020dd290(void *member, unsigned int mpCost);
extern "C" void *GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380();
struct Struct_ov002_02157d40_2;
extern "C" void SetMessageNumber_020465c0(Struct_ov002_02157d40_2*, int, int);
struct Struct_0201099c_3;
extern "C" void func_02046608(void *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, unsigned char arg6);

#if defined(jpn)
#define RG(u, j) (j)
extern "C" void SetMessageNumberWidth_020465f0(Struct_ov002_02157d40_2*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(Struct_ov002_02157d40_2*, int, unsigned char);
extern "C" void func_020474a8(void *arg0, int arg1, int arg2, int arg3);
#else
#define RG(u, j) (u)
#endif

struct Struct_020fdcb0 { int unknown_0_; int currMP_4_; char unknown_8_[0x18]; };
extern Struct_020fdcb0 gPartyStatsCache_020fdcb0[];

// USA: BuildMPRequiredWindowText_ov002_0215f084
extern "C" ARM void BuildMPRequiredWindowText_ov002_0215f084(void *arg0, int arg1) {
    if (arg1 == 0) {
        return;
    }
    char *var0 = (char*)arg0;
    void *var1 = GameState::GetInstance();
    signed char var2 = *(signed char*)(var0 + RG(0x1c20, 0x1ae8));
    void *var3 = ((GameState*)var1)->GetPartyMemberByIndex(var2);
    if (var3 == 0) {
        return;
    }
    short var4 = *(short*)(var0 + RG(0x1bfa, 0x1ac2));
    void *var5 = 0;
    if (var4 >= 0) {
        if (var4 < 0x20) {
            var5 = *(void**)(var0 + 0x2000 + var4 * 4 + RG(0x4a0, 0x2d0));
        }
    }
    if (var5 == 0) {
        return;
    }
    struct Struct_ov002_0215f084 { unsigned int mpCost_0_0_ : 8; unsigned int unknown_1_0_ : 24; };
    unsigned int var6 = ((Struct_ov002_0215f084*)((char*)var5 + 8))->mpCost_0_0_;
    int var7 = GetSkillAdjustedMPCost_020dd290(var3, var6);
    short var8 = *(short*)((char*)var3 + 4);
    Struct_020fdcb0 *var9 = &gPartyStatsCache_020fdcb0[var8];
    void *var10 = GetMessageWindow_020421a0();
    ClearMessageParams_02046380();
    SetMessageNumber_020465c0((Struct_ov002_02157d40_2*)var10, 0, var7);
#if defined(jpn)
    SetMessageNumberWidth_020465f0((Struct_ov002_02157d40_2*)var10, 0, 3);
    SetMessageNumberAlignment_020465d8((Struct_ov002_02157d40_2*)var10, 0, 1);
#endif
    SetMessageNumber_020465c0((Struct_ov002_02157d40_2*)var10, 1, var9->currMP_4_);
#if defined(jpn)
    SetMessageNumberWidth_020465f0((Struct_ov002_02157d40_2*)var10, 1, 3);
    SetMessageNumberAlignment_020465d8((Struct_ov002_02157d40_2*)var10, 1, 0);
#endif
    int var11 = ((int)((StringList*)((Struct_0201099c_3*)(var0 + RG(0x20, 0x8))))->GetString(0xbb8));
#if defined(jpn)
    func_020474a8(var10, 0xa, var11, arg1);
#else
    func_02046608(var10, 0xa, var11, arg1, 0x100, 0, 0);
#endif
}
