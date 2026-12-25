#include <globaldefs.h>
#include <Resource/GameResources.h>
#include <Resource/ResourceNodeInsertion.h>

struct QueueNode_02046a3c;
struct Queue_02046a3c_2;
extern "C" void InsertAfterQueueHead_02046a3c(struct Queue_02046a3c_2* queue, struct QueueNode_02046a3c* node);
extern "C" void ResetEquipMenuTask_ov017_021a124c(unsigned char* task);

// USA: OpenEquipMenu_ov017_021a120c
extern "C" ARM void OpenEquipMenu_ov017_021a120c(GameResources* resources, int mode, int memberIndex) {
    ResetEquipMenuTask_ov017_021a124c((unsigned char*)resources->unknown_ptr_array_36fc[3]);
    ((Struct_ov017_021a120c*)resources->unknown_ptr_array_36fc[3])->mode_20_ = mode;
    ((Struct_ov017_021a120c*)resources->unknown_ptr_array_36fc[3])->memberIndex_21_ = memberIndex;
    InsertAfterQueueHead_02046a3c((Queue_02046a3c_2*)resources->unknown_ptr_array_36fc[0],
                        (QueueNode_02046a3c*)resources->unknown_ptr_array_36fc[3]);
}
