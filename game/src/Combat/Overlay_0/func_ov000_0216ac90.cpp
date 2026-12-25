#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/Script.h"

extern "C" void AppendBACTCommand_ov000_02169b78(void*);

struct BACTParseState_ov000_02184264_2 {
    unsigned char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct BACTParseState_ov000_02184264_2 gBACTParseState_ov000_02184264;

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };
struct Struct_0201c3a4 { unsigned char unknown_0_[0x8]; };

struct Struct_ov000_0216ac90 {
    int opcode_0_;
    int pNext_4_;
    unsigned char selector_8_;
    char* pFileName_c_;
};

// USA: AppendBACTApplyCharaFileCommand_ov000_0216ac90
extern "C" ARM int AppendBACTApplyCharaFileCommand_ov000_0216ac90(struct Struct_0201c1c8* params) {
    struct Struct_ov000_0216ac90* command = (struct Struct_ov000_0216ac90*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(sizeof(struct Struct_ov000_0216ac90));
    command->opcode_0_ = 0;
    command->pNext_4_ = 0;
    command->opcode_0_ = 0x21;
    command->selector_8_ = (unsigned char)((Script::Parameter*)params)->ToInt();
    char* fileName = (char*)((Script::Parameter*)((struct Struct_0201c3a4*)((char*)params + 8)))->ToString();
    char* fileNameCopy = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(strlen(fileName) + 1);
    command->pFileName_c_ = fileNameCopy;
    strcpy(fileNameCopy, fileName);
    AppendBACTCommand_ov000_02169b78(command);
    return 1;
}
