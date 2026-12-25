#include <globaldefs.h>

struct Struct_0209a614_2 {
    unsigned short unknown_0_;
    unsigned short actionId_2_;
    char unknown_4_[8];
};
struct Struct_0209a614 {
    struct Struct_0209a614_2* pEntries_0_;
    int count_4_;
};

// USA: FindSkillEntryByActionId_0209a614
extern "C" ARM struct Struct_0209a614_2* FindSkillEntryByActionId_0209a614(struct Struct_0209a614* table, int actionId) {
    int i;
    for (i = 0; i < table->count_4_; i++) {
        if (actionId == table->pEntries_0_[i].actionId_2_) {
            return &table->pEntries_0_[i];
        }
    }
    return NULL;
}
