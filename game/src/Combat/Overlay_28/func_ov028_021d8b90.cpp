#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_ov028_021d98b8 {
    float unknown_0_;
    unsigned int unknown_4_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
};

struct VRAMBankSwitch_020979c0 {
    unsigned int unknown_0_[8];
};

struct Struct_ov028_021d8b90 {
    Struct_ov028_021d98b8 lineList_0_;
    unsigned char unknown_c_[0x10];
    unsigned char isMainSaved_1c_;
    unsigned char isSubSaved_1d_;
    VRAMBankSwitch_020979c0 bankSwitch_20_;
    unsigned int pCharacterData_40_;
    SafeAllocator allocator_44_;
    unsigned int savedMainScreenLayers_58_;
    unsigned int savedSubScreenLayers_5c_;
    unsigned int scrollY_60_;
    unsigned int lineY_64_;
    unsigned int unclearedScrollY_68_;
    unsigned short nextLineIndex_6c_;
    unsigned char isUploadPending_6e_;
    int loadTaskId_70_;
    unsigned int savedFlags_74_;
    unsigned int savedFlags_78_;
    unsigned int savedFlags_7c_;
    unsigned char state_80_;
    unsigned char step_81_;
};

extern "C" void InitVRAMBankSwitch_020979c0(VRAMBankSwitch_020979c0* bankSwitch, unsigned char layoutId);
extern "C" Struct_ov028_021d98b8* func_ov028_021d98b8(Struct_ov028_021d98b8* arg0);

static inline unsigned int inline_ov017_021a86d0(void) {
    return (*(volatile unsigned int*)0x4000000 & 0x1f00) >> 8;
}

static inline unsigned int inline_ov028_021d8b90(void) {
    return (*(volatile unsigned int*)0x4001000 & 0x1f00) >> 8;
}

// USA: ResetStaffRollPlayer_ov028_021d8b90
extern "C" ARM void ResetStaffRollPlayer_ov028_021d8b90(Struct_ov028_021d8b90* staffRollPlayer) {
    func_ov028_021d98b8(&staffRollPlayer->lineList_0_);
    staffRollPlayer->isMainSaved_1c_ = 0;
    staffRollPlayer->isSubSaved_1d_ = 0;
    InitVRAMBankSwitch_020979c0(&staffRollPlayer->bankSwitch_20_, 0);
    staffRollPlayer->pCharacterData_40_ = 0;
    staffRollPlayer->allocator_44_.ResetAllocatorPointer();
    staffRollPlayer->savedMainScreenLayers_58_ = inline_ov017_021a86d0();
    staffRollPlayer->savedSubScreenLayers_5c_ = inline_ov028_021d8b90();
    staffRollPlayer->scrollY_60_ = 0;
    staffRollPlayer->lineY_64_ = 0;
    staffRollPlayer->nextLineIndex_6c_ = 0;
    staffRollPlayer->unclearedScrollY_68_ = 0;
    staffRollPlayer->isUploadPending_6e_ = 0;
    staffRollPlayer->loadTaskId_70_ = -1;
    staffRollPlayer->savedFlags_74_ = 0;
    staffRollPlayer->savedFlags_78_ = 0;
    staffRollPlayer->savedFlags_7c_ = 0;
    staffRollPlayer->state_80_ = 0;
    staffRollPlayer->step_81_ = 0;
}
