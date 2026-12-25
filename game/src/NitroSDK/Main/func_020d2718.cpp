#include <globaldefs.h>

unsigned int DisableIRQInterrupts();
unsigned int SetIRQInterruptState(int mask);

struct Struct_02112780_6 {
    unsigned int unknown_0_;
    unsigned int finishedBatchNumber_4_;
};
extern struct Struct_02112780_6 gSoundCommandQueue_02112780;


// USA: IsSoundCommandBatchDone_020d2718
extern "C" ARM int IsSoundCommandBatchDone_020d2718(unsigned int batchNumber) {
    unsigned int priorState = DisableIRQInterrupts();
    unsigned int finishedBatchNumber = gSoundCommandQueue_02112780.finishedBatchNumber_4_;
    int isDone;
    if (batchNumber > finishedBatchNumber) {
        if ((batchNumber - finishedBatchNumber) < 0x80000000u) {
            isDone = 0;
        } else {
            isDone = 1;
        }
    } else {
        isDone = (finishedBatchNumber - batchNumber) < 0x80000000u;
    }
    SetIRQInterruptState(priorState);
    return isDone;
}
