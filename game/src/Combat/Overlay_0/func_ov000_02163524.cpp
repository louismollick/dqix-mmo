#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov000_02163524_3748 = 0xe20 };
#else
enum { Enum_ov000_02163524_3748 = 0xea4 };
#endif

// USA: GetCombatantSlots_ov000_02163524
extern "C" ARM int GetCombatantSlots_ov000_02163524(void* battleScene) {
    return *(int*)((char*)battleScene + Enum_ov000_02163524_3748);
}
