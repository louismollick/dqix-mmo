#include <globaldefs.h>
#include "Resource/GameResources.h"

// USA: func_ov001_02156858
extern "C" ARM int func_ov001_02156858(void*) {
	char* var0 = (char*)GetGameResources();
	return *(unsigned char*)(var0 + 0x42e2);
}
