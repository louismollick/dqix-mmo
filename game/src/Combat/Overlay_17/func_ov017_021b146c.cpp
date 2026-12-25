#include <globaldefs.h>

#if defined(jpn)
#define REGION_FIELD_0 0x924
#define REGION_FIELD_1 0x4ec
#else
#define REGION_FIELD_0 0xb44
#define REGION_FIELD_1 0x6fc
#endif


struct Struct_ov017_021b146c;
extern "C" void ResetKrakPotTask_ov017_021b14a0(struct Struct_ov017_021b146c* node);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

// USA: QueueKrakPotTask_ov017_021b146c
extern "C" ARM void QueueKrakPotTask_ov017_021b146c(void* gameResources, unsigned char isOpenedFromRecordsMenu) {
	ResetKrakPotTask_ov017_021b14a0((struct Struct_ov017_021b146c*)*(void**)((char*)gameResources + 0x3000 + REGION_FIELD_0));
	*(unsigned char*)((char*)*(void**)((char*)gameResources + 0x3000 + REGION_FIELD_0) + 0x49) = isOpenedFromRecordsMenu;
	AppendToQueue_020469b4((struct Queue_0201bdac_2*)*(void**)((char*)gameResources + 0x3000 + REGION_FIELD_1),
	                 (struct QueueNode_0201bdac*)*(void**)((char*)gameResources + 0x3000 + REGION_FIELD_0));
}
