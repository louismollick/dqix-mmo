#include <globaldefs.h>
typedef int (*Type_ov016_0218f6a0)(void*);
// USA: FinishMovieFileReader_ov016_0218f6a0
extern "C" ARM int FinishMovieFileReader_ov016_0218f6a0(void* reader) {
    return (*(Type_ov016_0218f6a0*)(*(char**)reader + 0x14))(reader);
}
