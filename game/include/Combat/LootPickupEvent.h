#pragma once

#include "Memory/SafeAllocator.h"
#include "Graphics/Vector.h"

struct QueueNode_0201bdac;
struct Struct_02012fa4;

struct Struct_ov017_021986fc {
    signed char type_0_;
    unsigned char unknown_1_, unknown_2_, unknown_3_;
    QueueNode_0201bdac* unknown_4_;
    unsigned char step_8_, hostReply_9_;
    unsigned short stepTimer_a_;
    short itemId_c_, unknown_e_;
    int unknown_10_;
    Vector3fix unknown_14_;
    int unknown_20_, unknown_24_;
    Struct_02012fa4* unknown_28_;
    SafeAllocator spriteAllocator_2c_;
};

extern "C" void ResetFieldItemSpotPickupTask_ov017_021ae800(Struct_ov017_021986fc* task);

