#include <globaldefs.h>

struct Struct_ov016_0218e00c {
    void* pFirstEntry_0_;
    int entryCount_4_;
    int pAllocator_8_;
};

// USA: InitMovieList_ov016_0218e00c
extern "C" ARM void InitMovieList_ov016_0218e00c(Struct_ov016_0218e00c* list) {
    list->pFirstEntry_0_ = NULL;
    list->entryCount_4_ = 0;
    list->pAllocator_8_ = 0;
}
