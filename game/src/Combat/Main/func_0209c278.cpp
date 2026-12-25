#include <globaldefs.h>
extern "C" void ResetMusic_0209c20c(struct Struct_02109bf4_3*);

extern "C" void CloseSoundArchive_0203a950(void*);

// USA: ResetAndCloseMusicArchive_0209c278
extern "C" ARM void ResetAndCloseMusicArchive_0209c278(void* manager) {
    ResetMusic_0209c20c((struct Struct_02109bf4_3*)(manager));
    CloseSoundArchive_0203a950(manager);
}
