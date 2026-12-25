#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"


struct Struct_0201c1c8;
extern "C" int func_020d2ff0(char const*);
extern "C" char* strcpy(char* arg0, const char* arg1);

struct Struct_0208dc84;
struct Struct_0208dc84_2;
extern "C" void AppendSkillEntry_0208df94(struct Struct_0208dc84* skillEntries, SafeAllocator* allocator, struct Struct_0208dc84_2* entry);

struct Struct_02108fd4 {
    unsigned short* unknown_0_;
    unsigned short* unknown_4_;
    void* pSkillEntries_8_;
    void* pAllocator_c_;
};
extern struct Struct_02108fd4 data_02108fd4;

struct Struct_0208dc84_3 {
    unsigned short unknown_0_0_ : 2;
    unsigned short requiredPoints_0_2_ : 7;
    unsigned short skill_1_1_ : 6;
    unsigned short hasSkillIcon_1_7_ : 1;
};

struct Struct_0208dc84_4 {
    short id_0_;
    struct Struct_0208dc84_3 unknown_2_;
    int pName_4_;
    int unknown_8_;
};

// USA: RunAppendSkillEntryCommand_0208dc84
extern "C" ARM int RunAppendSkillEntryCommand_0208dc84(char* params
) {
    struct Struct_0208dc84_4 entry;
    char* name;
    void* stringCopy;

    entry.id_0_ = -1;
    entry.unknown_2_.unknown_0_0_ = 0;
    entry.unknown_2_.requiredPoints_0_2_ = 0;
    entry.unknown_2_.skill_1_1_ = 0;
    entry.unknown_2_.hasSkillIcon_1_7_ = 0;
    entry.pName_4_ = 0;
    entry.unknown_8_ = 0;

    if (data_02108fd4.unknown_4_ != 0) {
        unsigned short i;
        entry.id_0_ = (short)((Script::Parameter*)((struct Struct_0201c1c8*)params))->ToInt();
        name = (char*)(void*)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 8)))->ToString();
        entry.unknown_2_.unknown_0_0_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x10)))->ToInt();
        entry.unknown_2_.skill_1_1_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x18)))->ToInt();
        entry.unknown_2_.requiredPoints_0_2_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x20)))->ToInt();
        entry.unknown_2_.hasSkillIcon_1_7_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x28)))->ToInt();
        for (i = 0; i < *data_02108fd4.unknown_0_; i++) {
            if (data_02108fd4.unknown_4_[i] == entry.unknown_2_.skill_1_1_) {
                if (name != 0) {
                    stringCopy = ((SafeAllocator*)data_02108fd4.pAllocator_c_)->Allocate((unsigned int)(func_020d2ff0(name) + 1));
                    entry.pName_4_ = (int)stringCopy;
                    if (stringCopy != 0) {
                        strcpy((char*)stringCopy, name);
                    }
                }
                AppendSkillEntry_0208df94((struct Struct_0208dc84*)data_02108fd4.pSkillEntries_8_,
                                                (SafeAllocator*)data_02108fd4.pAllocator_c_,
                                                (struct Struct_0208dc84_2*)&entry);
                break;
            }
        }
    } else {
        entry.id_0_ = (short)((Script::Parameter*)((struct Struct_0201c1c8*)params))->ToInt();
        name = (char*)(void*)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 8)))->ToString();
        if (name != 0) {
            stringCopy = ((SafeAllocator*)data_02108fd4.pAllocator_c_)->Allocate((unsigned int)(func_020d2ff0(name) + 1));
            entry.pName_4_ = (int)stringCopy;
            if (stringCopy != 0) {
                strcpy((char*)stringCopy, name);
            }
        }
        entry.unknown_2_.unknown_0_0_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x10)))->ToInt();
        entry.unknown_2_.skill_1_1_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x18)))->ToInt();
        entry.unknown_2_.requiredPoints_0_2_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x20)))->ToInt();
        entry.unknown_2_.hasSkillIcon_1_7_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)(params + 0x28)))->ToInt();
        AppendSkillEntry_0208df94((struct Struct_0208dc84*)data_02108fd4.pSkillEntries_8_,
                                        (SafeAllocator*)data_02108fd4.pAllocator_c_,
                                        (struct Struct_0208dc84_2*)&entry);
    }
    return 1;
}
