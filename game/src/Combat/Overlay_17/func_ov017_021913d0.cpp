#if defined(jpn)
enum {Enum_ov017_021913d0_2976=0x980, Enum_ov017_021913d0_3936=0x8c, Enum_ov017_021913d0_28672=0x7c00, Enum_ov017_021913d0_1792=0x4f0};
#else
enum {Enum_ov017_021913d0_2976=0xba0, Enum_ov017_021913d0_3936=0xf60, Enum_ov017_021913d0_28672=0x7000, Enum_ov017_021913d0_1792=0x700};
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void func_ov017_0218f574(int* arg0, int arg1, int arg2, int arg3);
struct Struct_ov017_021913d0;
extern "C" void func_ov017_021c1e40(struct Struct_ov017_021913d0* arg0);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);
extern "C" void SendNPCCompanion_ov017_021ce400(int npcCompanionKind, int zoneId);

struct Struct_ov017_021913d0_2 { int x_0_; int y_4_; int z_8_; };

// USA: QueueNPCCompanionLoad_ov017_021913d0
extern "C" ARM void QueueNPCCompanionLoad_ov017_021913d0(unsigned char* gameResources, int npcCompanionKind) {
    if (npcCompanionKind > 0) {
        unsigned char* companionLoadTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021913d0_2976);
        if (companionLoadTask[2] == 0) {
            if (companionLoadTask[0xb] == 0) {
                GameState* gameState = GameState::GetInstance();
                GameObject* firstMember = gameState->GetPartyMemberByIndex(0);
                struct Struct_ov017_021913d0_2 firstMemberPosition = *(struct Struct_ov017_021913d0_2*)((char*)firstMember + 0x44);
                int* companionPosition = (int*)((char*)gameState + Enum_ov017_021913d0_3936 + Enum_ov017_021913d0_28672);
                func_ov017_0218f574(companionPosition, firstMemberPosition.x_0_, firstMemberPosition.y_4_, firstMemberPosition.z_8_);
            }
            func_ov017_021c1e40((struct Struct_ov017_021913d0*)companionLoadTask);
            companionLoadTask[0xb] = (unsigned char)npcCompanionKind;
            struct Queue_0201bdac_2* queue = *(struct Queue_0201bdac_2**)(gameResources + 0x3000 + Enum_ov017_021913d0_1792);
            AppendToQueue_020469b4(queue, (struct QueueNode_0201bdac*)companionLoadTask);
        }
        func_0202ae18();
        if (IsNotLocalWirelessGuest_0202c508()) {
            unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
            SendNPCCompanion_ov017_021ce400(npcCompanionKind, (unsigned short)*zone);
        }
    }
}
