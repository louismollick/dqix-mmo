#include <globaldefs.h>

extern "C" void EndBookshelfTask_ov017_021ac32c(void* task);

// USA: func_ov017_021aca00
extern "C" ARM void func_ov017_021aca00(unsigned char* arg0) {
    arg0[1] = 1;
    EndBookshelfTask_ov017_021ac32c(arg0);
}
