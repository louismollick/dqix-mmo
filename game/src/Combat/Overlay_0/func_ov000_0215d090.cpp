#include <globaldefs.h>
#include "std_library_functions.h"
struct Struct_ov000_02157d14;
extern "C" void InitActionActor_ov000_02157d14(Struct_ov000_02157d14*);
extern "C" void InitActionTarget_ov000_02157cdc(void*);
extern "C" void InitBattleAction_ov000_02160030(void*);
// USA: ResetBattleActions_ov000_0215d090
extern "C" ARM void ResetBattleActions_ov000_0215d090(unsigned char* battle) {
    battle[0x8e00]=0; battle[0x8e01]=0; battle[0x8e02]=0; battle[0x8e03]=0;
    battle[0x8e82]=0;
    *(unsigned short*)(battle+0x8e52)=0; *(short*)(battle+0x8e50)=-1;
    battle[0x8e83]=0; *(int*)(battle+0x8e58)=0;
    battle[0x8e0c]=0; battle[0x8e0d]=0; battle[0x8e0e]=0; battle[0x8e0b]=0;
    battle[0x8e08]=0; battle[0x8e09]=0; battle[0x8e0a]=0; battle[0x8e0f]=0;
    battle[0x8e11]=0; battle[0x8e12]=0; battle[0x8e10]=0; battle[0x8e13]=0;
    battle[0x8e96]=0; *(int*)(battle+0x8e24)=0; *(unsigned short*)(battle+0x8e6e)=0;
    for(int i=0;i<0x48;i++) InitActionActor_ov000_02157d14((Struct_ov000_02157d14*)(battle+0x20+i*0x34));
    for(int i=0;i<0x88;i++) InitActionTarget_ov000_02157cdc(battle+0xec0+i*0x24);
    for(int i=0;i<0x168;i++) { memset(battle+0x21e0+i*0x24,0,0x20); *(int*)(battle+0x2200+i*0x24)=0; }
    for(int i=0;i<0xfc;i++) { *(short*)(battle+0x5480+i*8)=0; *(int*)(battle+0x5484+i*8)=0; }
    for(int i=0;i<0x48;i++) InitBattleAction_ov000_02160030(battle+0x821c+i*0x28);
    for(int i=0;i<0x14;i++) InitActionActor_ov000_02157d14((Struct_ov000_02157d14*)(battle+0x6380+i*0x34));
    for(int i=0;i<0x14;i++) InitActionTarget_ov000_02157cdc(battle+0x6790+i*0x24);
    for(int i=0;i<0x14;i++) { memset(battle+0x6a60+i*0x24,0,0x20); *(int*)(battle+0x6a80+i*0x24)=0; }
    for(int i=0;i<0x14;i++) InitBattleAction_ov000_02160030(battle+0x6060+i*0x28);
    for(int i=0;i<0x10;i++) InitActionActor_ov000_02157d14((Struct_ov000_02157d14*)(battle+0x6fb0+i*0x34));
    for(int i=0;i<0x10;i++) InitActionTarget_ov000_02157cdc(battle+0x72f0+i*0x24);
    for(int i=0;i<0x10;i++) { memset(battle+0x7530+i*0x24,0,0x20); *(int*)(battle+0x7550+i*0x24)=0; }
    for(int i=0;i<0x10;i++) InitBattleAction_ov000_02160030(battle+0x6d30+i*0x28);
    for(int i=0;i<0x10;i++) {
        InitBattleAction_ov000_02160030(battle+0x7770+i*0x28);
        InitActionActor_ov000_02157d14((Struct_ov000_02157d14*)(battle+0x79f0+i*0x34));
        InitActionTarget_ov000_02157cdc(battle+0x7d30+i*0x24);
        memset(battle+0x7f70+i*0x24,0,0x20);
        *(int*)(battle+0x7f90+i*0x24)=0;
    }
    *(int*)(battle+0x8e70)=0; battle[0x8e80]=0;
    *(int*)(battle+0x8e74)=0; battle[0x8e81]=0;
    *(int*)(battle+0x8e78)=0; *(int*)(battle+0x8e7c)=0;
}
