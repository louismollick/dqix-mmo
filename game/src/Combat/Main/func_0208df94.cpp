#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_0208dc84_2;
extern "C" void CopySkillEntry_0208e000(struct Struct_0208dc84_2* destination, struct Struct_0208dc84_2* source);

struct Struct_0208df94 {
    short unknown_0_;
    unsigned short unknown_2_;
    int unknown_4_;
#if defined(jpn)
    int unknown_8_;
#endif
    struct Struct_0208df94* pNext_8_;
};

struct Struct_0208dc84 {
    struct Struct_0208df94* pFirstEntry_0_;
    short count_4_;
};

// USA: AppendSkillEntry_0208df94
extern "C" ARM void AppendSkillEntry_0208df94(struct Struct_0208dc84* skillEntries, SafeAllocator* allocator, struct Struct_0208dc84_2* entry) {
    struct Struct_0208df94* newEntry = (struct Struct_0208df94*)allocator->Allocate(sizeof(Struct_0208df94));
    struct Struct_0208df94* lastEntry = skillEntries->pFirstEntry_0_;
    if (lastEntry != NULL) {
        while (lastEntry->pNext_8_ != NULL) {
            lastEntry = lastEntry->pNext_8_;
        }
        CopySkillEntry_0208e000((struct Struct_0208dc84_2*)newEntry, entry);
        lastEntry->pNext_8_ = newEntry;
    } else {
        skillEntries->pFirstEntry_0_ = newEntry;
        CopySkillEntry_0208e000((struct Struct_0208dc84_2*)newEntry, entry);
    }
    skillEntries->count_4_++;
}
