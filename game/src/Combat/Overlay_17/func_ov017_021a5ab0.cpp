#include <globaldefs.h>

extern void* gFieldMenu_ov017_021d83ac;
extern "C" void RebuildMemberListWindows_ov002_0215b6c0(void*);

// USA: RebuildFieldMenuMemberListWindows_ov017_021a5ab0
extern "C" ARM void RebuildFieldMenuMemberListWindows_ov017_021a5ab0(void*) {
	if (gFieldMenu_ov017_021d83ac != 0) {
		RebuildMemberListWindows_ov002_0215b6c0(gFieldMenu_ov017_021d83ac);
	}
}
