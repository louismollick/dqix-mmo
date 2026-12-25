#include <globaldefs.h>

struct MenuLayoutTextEntryList_0207f524;
extern "C" void SetMenuLayoutTextEntryFlags_0207f7ac(struct MenuLayoutTextEntryList_0207f524*, int, int);

// USA: HideMenuLayoutText_02080b2c
extern "C" ARM void HideMenuLayoutText_02080b2c(void* menuLayout, int textId) {
    SetMenuLayoutTextEntryFlags_0207f7ac((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 4), textId, 1);
}
