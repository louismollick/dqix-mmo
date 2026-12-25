#pragma once

#include "Memory/SafeAllocator.h"



struct Struct_020fdc4c {
    unsigned short unknown_0_;
    unsigned short unknown_2_;
#if !defined(jpn)
    const char* pMapName_4_;
#endif
    SafeAllocator* unknown_8_;
    unsigned int blinkTimer_c_;
    char* pSubScreenDisplay_10_;
};

extern Struct_020fdc4c data_020fdc4c;
