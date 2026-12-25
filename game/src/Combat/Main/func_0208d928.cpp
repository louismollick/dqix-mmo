#include <globaldefs.h>

struct Struct_0208d594 {
    short questNumber_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
};

struct Struct_0208d594_2 {
    struct Struct_0208d594* pEntries_0_;
    short count_4_;
    short capacity_6_;
};

// USA: AppendQuestMessage_0208d928
extern "C" ARM void AppendQuestMessage_0208d928(struct Struct_0208d594_2 *questMessages, struct Struct_0208d594 *message) {
    struct Struct_0208d594 *entries = questMessages->pEntries_0_;
    struct Struct_0208d594 *entry;
    if (entries == NULL) return;
    if (questMessages->capacity_6_ <= questMessages->count_4_) return;
    entry = &entries[questMessages->count_4_];
    entry->questNumber_0_ = message->questNumber_0_;
    entry->unknown_4_ = message->unknown_4_;
    entry->unknown_8_ = message->unknown_8_;
    entry->unknown_c_ = message->unknown_c_;
    entry->unknown_10_ = message->unknown_10_;
    entry->unknown_14_ = message->unknown_14_;
    questMessages->count_4_++;
}
