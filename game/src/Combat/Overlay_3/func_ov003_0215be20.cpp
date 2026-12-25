#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
enum { Enum_ov003_0215be20_2400 = 0x960 };
#include "std_library_functions.h"

struct TextWindowManager_0205d5d0;
extern "C" void BuildChurchMemberListText_ov003_0215b964(void* church, void* buffer, int hasFrame);

// USA: RefreshChurchMemberListText_ov003_0215be20
extern "C" ARM void RefreshChurchMemberListText_ov003_0215be20(void* church) {
	memset(*(void**)((char*)church + 0x7c), 0, Enum_ov003_0215be20_2400);
	BuildChurchMemberListText_ov003_0215b964(church, *(void**)((char*)church + 0x7c), 0);
	SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)church + 0xf4), 2, *(int*)((char*)church + 0x7c), 1, 0);
}
