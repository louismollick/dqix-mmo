#include <globaldefs.h>

#if defined(jpn)
#define REGION_FIELD_0 0x3920
#define REGION_FIELD_1 0x34ec
#else
#define REGION_FIELD_0 0x3b40
#define REGION_FIELD_1 0x36fc
#endif


struct Struct_ov003_0217ef24;
extern "C" void ResetInnReceptionTask_ov003_0217ef24(struct Struct_ov003_0217ef24* task);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

// USA: QueueInnReceptionTask_ov017_0218d77c
extern "C" ARM void QueueInnReceptionTask_ov017_0218d77c(char* gameResources, int entryMode) {
	ResetInnReceptionTask_ov003_0217ef24(*(struct Struct_ov003_0217ef24**)(gameResources + REGION_FIELD_0));
	*(int*)((char*)(*(void**)(gameResources + REGION_FIELD_0)) + 0x8) = entryMode;
	AppendToQueue_020469b4(*(struct Queue_0201bdac_2**)(gameResources + REGION_FIELD_1), *(struct QueueNode_0201bdac**)(gameResources + REGION_FIELD_0));
}
