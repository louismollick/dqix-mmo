#include <globaldefs.h>

struct Struct_0208e06c_2 {
    short id_0_;
    short unknown_2_;
    int unknown_4_;
#if defined(jpn)
    int unknown_8_;
#endif
    struct Struct_0208e06c_2* pNext_8_;
};

struct Struct_0208e06c {
    struct Struct_0208e06c_2* pFirstEntry_0_;
};

// USA: FindSkillEntryById_0208e06c
extern "C" ARM struct Struct_0208e06c_2* FindSkillEntryById_0208e06c(struct Struct_0208e06c* skillEntries, int id) {
    struct Struct_0208e06c_2* entry;
    if (id < 0) {
        return NULL;
    }
    entry = skillEntries->pFirstEntry_0_;
    if (entry == NULL) {
        return NULL;
    }
    while (entry != NULL) {
        if (entry->id_0_ == id) {
            return entry;
        }
        entry = entry->pNext_8_;
    }
    return entry;
}
