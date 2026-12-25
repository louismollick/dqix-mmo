#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov000_02171674_156 = 0xdc };
#else
enum { Enum_ov000_02171674_156 = 0x9c };
#endif

// USA: GetPanelSpell_ov000_02171674
extern "C" ARM int GetPanelSpell_ov000_02171674(void* panel, int index) {
    if (index < 0 || index >= 0x42) return 0;
    return *(int*)((char*)panel + Enum_ov000_02171674_156 + (index << 2));
}
