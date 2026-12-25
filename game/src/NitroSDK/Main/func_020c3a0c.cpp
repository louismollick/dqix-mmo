#include <globaldefs.h>
void AwaitDMACompletion(int);

unsigned int DisableIRQInterrupts(void);
unsigned int SetIRQInterruptState(int mask);

extern int gIsMainDisplayOn_020f226c;

// USA: SetGraphicsDMAChannel_020c3a0c
extern "C" ARM int SetGraphicsDMAChannel_020c3a0c(int dmaChannel) {
    int previousDMAChannel = *(int*)((char*)&gIsMainDisplayOn_020f226c + 4);
    if (previousDMAChannel != -1) {
        AwaitDMACompletion((int)(previousDMAChannel));
    }
    unsigned int priorState = DisableIRQInterrupts();
    *(int*)((char*)&gIsMainDisplayOn_020f226c + 4) = dmaChannel;
    SetIRQInterruptState(priorState);
    return previousDMAChannel;
}
