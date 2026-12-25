#if defined(jpn)
enum { Enum_ov017_021b65e0_2816 = 0x8e0, Enum_ov017_021b65e0_1788 = 0x4ec };
#else
enum { Enum_ov017_021b65e0_2816 = 0xb00, Enum_ov017_021b65e0_1788 = 0x6fc };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
struct LocalWireless_0202b2f0;
extern "C" int IsLocalWirelessPlayerConnected_0202bd34(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);

struct Struct_ov017_021b65e0;
extern "C" void func_ov017_021b6790(Struct_ov017_021b65e0* arg0);

struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

// USA: QueuePattyMenuTask_ov017_021b65e0
extern "C" ARM void QueuePattyMenuTask_ov017_021b65e0(unsigned char* gameResources, int isPavo) {
	GameState* gameState = GameState::GetInstance();
	void* wireless = func_0202ae18();
	bool hasAllPlayerObjects = true;
	if (isPavo == 0 && IsLocalWirelessOn_0202b7d8((int*)wireless) && IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
		for (int i = 0; i < 4; i++) {
			if (IsLocalWirelessPlayerConnected_0202bd34((struct LocalWireless_0202b2f0*)wireless, i)) {
				if (gameState->GetGameObjectByIndex(i) == NULL) {
					hasAllPlayerObjects = false;
				}
			}
		}
	}
	if (!hasAllPlayerObjects) {
		return;
	}
	func_ov017_021b6790(*(Struct_ov017_021b65e0**)(gameResources + 0x3000 + Enum_ov017_021b65e0_2816));
	*(unsigned char*)((char*)(*(Struct_ov017_021b65e0**)(gameResources + 0x3000 + Enum_ov017_021b65e0_2816)) + 0x1c) = isPavo;
	AppendToQueue_020469b4(*(struct Queue_0201bdac_2**)(gameResources + 0x3000 + Enum_ov017_021b65e0_1788), (struct QueueNode_0201bdac*)(*(Struct_ov017_021b65e0**)(gameResources + 0x3000 + Enum_ov017_021b65e0_2816)));
	wireless = func_0202ae18();
	if (IsNotLocalWirelessGuest_0202c508(wireless) == 0) {
		return;
	}
	if (isPavo == 0) {
		*(unsigned char*)((char*)wireless + 0x1000 + 0x11) = 0;
	}
}
