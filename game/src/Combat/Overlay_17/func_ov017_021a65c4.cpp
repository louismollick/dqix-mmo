#include <globaldefs.h>
#include "Resource/GameResources.h"

struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_ov017_021a65c4;

extern "C" void func_ov017_021a6608(Struct_ov017_021a65c4* arg0);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);

#if defined(jpn)
static const int kList=0x4ec, kNode=0x96c;
#else
static const int kList=0x6fc, kNode=0xb8c;
#endif

// USA: QueueArrivalEffectTask_ov017_021a65c4
extern "C" ARM void QueueArrivalEffectTask_ov017_021a65c4(void* gameResources, unsigned char arrivalKind, int isBattleManagerKept) {
	GameResources* resources = GetGameResources();
	char* resourcesBase = (char*)resources + 0x3000;
	Queue_0201bdac_2* queue = *(Queue_0201bdac_2**)(resourcesBase + kList);
	Struct_ov017_021a65c4* task = *(Struct_ov017_021a65c4**)(resourcesBase + kNode);
	func_ov017_021a6608(task);
	*((unsigned char*)task + 0xc) = arrivalKind;
	if (isBattleManagerKept != 0) {
		*((unsigned char*)task + 0xb) = 1;
	}
	AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)task);
}
