#include <globaldefs.h>

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

struct Struct_020e455c_2;
extern "C" void FinishGrottoBossIntro_020e455c(struct Struct_020e455c_2* task);
extern "C" void func_020a1e54(int arg0);

// USA: EndGrottoBossIntroTask_ov004_0216fa48
extern "C" ARM void EndGrottoBossIntroTask_ov004_0216fa48(struct Struct_020e455c_2* task) {
	FinishGrottoBossIntro_020e455c(task);
	if (*((unsigned char*)task + 0xf) != 0) {
		func_020a1e54(1);
		*((unsigned char*)task + 0xf) = 0;
	}
}
