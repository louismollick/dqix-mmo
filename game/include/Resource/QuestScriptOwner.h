#pragma once

class SafeAllocator;
struct Struct_02094d88;
struct Struct_020951d8;

struct Struct_020956b8 {
    char unknown_0_[0xa0];
    Struct_02094d88* pQuestRecords_a0_;
    Struct_020951d8* pCancelRecords_a4_;
};

extern "C" void LoadQuestRecords_020956b8(Struct_020956b8* questManager, SafeAllocator* allocator);
extern "C" void RunQuestCancelScript_0209576c(Struct_020956b8* questManager, SafeAllocator* allocator,
                             const void* fileData, unsigned int fileSize, unsigned char isAllQuestsIncluded);
