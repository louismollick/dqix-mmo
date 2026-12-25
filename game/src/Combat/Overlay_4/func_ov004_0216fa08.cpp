#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

// USA: InitGrottoBossIntroTask_ov004_0216fa08
extern "C" ARM void InitGrottoBossIntroTask_ov004_0216fa08(void* task) {
    ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
    unsigned char* taskBytes = (unsigned char*)task;
    taskBytes[0] = 0x36;
    *(short*)(taskBytes + 8) = 0;
    taskBytes[0xa] = 0;
    *(short*)(taskBytes + 0xc) = -1;
    taskBytes[0xe] = 0;
    taskBytes[0xf] = 0;
}
