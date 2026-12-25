#include <globaldefs.h>
#define REGION_FIELD 0x4328

// USA: GetArrowSprites_ov017_0218d268
extern "C" ARM int GetArrowSprites_ov017_0218d268(void* gameResources) {
	return *(int*)((char*)gameResources + REGION_FIELD);
}
