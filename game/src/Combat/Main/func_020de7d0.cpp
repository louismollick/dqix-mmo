#include <globaldefs.h>

struct Struct_020de7d0 {
    unsigned int unknown_0_[8];
};

struct Struct_020de714 {
    unsigned short count_0_;
    unsigned char unknown_2_[10];
    struct Struct_020de7d0* pEntries_c_;
};

typedef void (*Type_020de714)(struct Struct_020de714*, struct Struct_020de7d0*);

// USA: ForEachItemFileEntry_020de7d0
extern "C" ARM int ForEachItemFileEntry_020de7d0(struct Struct_020de714* fileTable, Type_020de714 callback) {
    int count;
    struct Struct_020de7d0* entry;
    int i;

    entry = fileTable->pEntries_c_;
    if (entry == NULL || (count = fileTable->count_0_) == 0 || callback == NULL) return 0;
    for (i = 0; i < count; i++, entry++) {
        callback(fileTable, entry);
    }
    return 1;
}
