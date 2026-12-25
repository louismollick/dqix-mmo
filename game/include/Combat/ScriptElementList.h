#pragma once

class SafeAllocator;

struct Struct_0208d550 {
    void* unknown_0_;
    short unknown_4_;
    short unknown_6_;
    const short* pQuestNumbers_8_;
    short questNumberCount_c_;
    unsigned short textMask_e_;
};

struct Struct_02108fc0 {
    SafeAllocator* pAllocator_0_;
    Struct_0208d550* pQuestMessages_4_;
};

extern Struct_02108fc0 data_02108fc0;

extern "C" void LoadQuestMessages_0208d860(Struct_0208d550* questMessages, SafeAllocator* allocator,
                                           const void* fileData, unsigned int fileSize,
                                           const short* questNumbers, short questNumberCount,
                                           unsigned short textMask);
