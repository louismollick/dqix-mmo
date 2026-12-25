// Copies by the DS's DMA channels: a plain copy, done at once (host/memory.cpp).
#include "NitroSDK/DMA.h"

extern "C" void RunDMA(int channel, unsigned int src, unsigned int dst, unsigned int control);

void ConfigureDMATransferAtomic(int channel, unsigned src, unsigned dst, unsigned ctrl) { RunDMA(channel, src, dst, ctrl); }
void ConfigureDMATransferSafeAtomic(int channel, unsigned src, unsigned dst, unsigned ctrl) { RunDMA(channel, src, dst, ctrl); }
void ConfigureDMATransfer(int channel, unsigned src, unsigned dst, unsigned ctrl) { RunDMA(channel, src, dst, ctrl); }
void ConfigureDMATransferSafe(int channel, unsigned src, unsigned dst, unsigned ctrl) { RunDMA(channel, src, dst, ctrl); }
