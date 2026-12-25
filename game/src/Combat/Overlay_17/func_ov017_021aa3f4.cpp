#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_ov017_021aa3f4 {
    unsigned char type_0_;
    unsigned char unknown_1_[7];
    unsigned short storyChapter_8_;
    unsigned short storyStep_a_;
    unsigned short storySubStep_c_;
};

// USA: ResetStoryProgressTask_ov017_021aa3f4
extern "C" ARM void ResetStoryProgressTask_ov017_021aa3f4(Struct_ov017_021aa3f4* task) {
    ResetQueueNode_0204693c((QueueNode_0204693c*)task);
    task->type_0_ = 0x19;
    task->storyChapter_8_ = 0;
    task->storyStep_a_ = 0;
    task->storySubStep_c_ = 0;
}
