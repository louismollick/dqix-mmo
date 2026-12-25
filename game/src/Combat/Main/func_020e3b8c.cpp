#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020e3b8c_15364 = 0x39e4, Enum_020e3b8c_14084 = 0x34f4 };
#else
enum { Enum_020e3b8c_15364 = 0x3c04, Enum_020e3b8c_14084 = 0x3704 };
#endif


struct QueueNode_02046b38_2 {
    char unknown_0_[4];
    struct QueueNode_02046b38_2* pNext_4_;
};
struct Queue_02046b38 {
    struct QueueNode_02046b38_2* pHead_0_;
};
extern "C" int IsNodeInQueue_02046b38(struct Queue_02046b38* queue, struct QueueNode_02046b38_2* node);

struct Struct_020e3b8c {
    char unknown_0_[0x14];
    int unknown_14_[2];
};
extern "C" void func_020e3ed8(struct Struct_020e3b8c* arg0);

struct VocationLevelTask_020e3b8c_2 {
    unsigned char type_0_;
    unsigned char unknown_1_[7];
    unsigned char isSentToOtherConsoles_8_;
    unsigned char memberIndex_9_;
    unsigned short level_a_;
    int vocation_c_;
    int experience_10_;
    int loadTaskIds_14_[2];
    int step_1c_;
    int flags_20_;
    unsigned char isFullRestore_24_;
};
extern "C" void ResetVocationLevelTask_020e3c34(struct VocationLevelTask_020e3b8c_2* task);

struct QueueNode_0201bdac {
    char unknown_0_[2];
    unsigned char isQueued_2_;
    char unknown_3_;
    struct QueueNode_0201bdac* pNext_4_;
};
struct Queue_0201bdac_2 {
    struct QueueNode_0201bdac* pHead_0_;
    struct QueueNode_0201bdac* pTail_4_;
};
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

extern "C" void RemoveFromQueue_02046a8c(void* queue, void* node);

// USA: func_020e3b8c
extern "C" ARM void func_020e3b8c(char* arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, unsigned char arg7)
{
    struct VocationLevelTask_020e3b8c_2* var0 = (struct VocationLevelTask_020e3b8c_2*)(arg0 + Enum_020e3b8c_15364 + arg1 * (int)sizeof(struct VocationLevelTask_020e3b8c_2));

    if (IsNodeInQueue_02046b38(*(struct Queue_02046b38**)(arg0 + Enum_020e3b8c_14084), (struct QueueNode_02046b38_2*)var0)) {
        func_020e3ed8((struct Struct_020e3b8c*)var0);
        RemoveFromQueue_02046a8c(*(void**)(arg0 + Enum_020e3b8c_14084), var0);
    }

    ResetVocationLevelTask_020e3c34(var0);

    var0->memberIndex_9_ = (unsigned char)arg1;
    var0->level_a_ = (unsigned short)arg2;
    var0->vocation_c_ = arg3;
    var0->isSentToOtherConsoles_8_ = (arg4 != 0) ? 1 : 0;
    var0->flags_20_ = arg5;
    var0->experience_10_ = arg6;
    var0->isFullRestore_24_ = arg7;

    AppendToQueue_020469b4(*(struct Queue_0201bdac_2**)(arg0 + Enum_020e3b8c_14084), (struct QueueNode_0201bdac*)var0);
}
