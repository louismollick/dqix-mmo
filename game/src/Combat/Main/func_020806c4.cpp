#include <globaldefs.h>

struct MenuLayoutTextEntryList_0207f524;
extern "C" void ClearMenuLayoutTextEntryFlags_0207f7cc(struct MenuLayoutTextEntryList_0207f524* textEntries, int textId, int flags);

// USA: SetMenuLayoutTextSelectable_020806c4
extern "C" ARM void SetMenuLayoutTextSelectable_020806c4(void* menuLayout, int textId) {
    ClearMenuLayoutTextEntryFlags_0207f7cc((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 4), textId, 2);
}
