#include <globaldefs.h>

struct MenuLayoutTextEntry_0207f6ac;
struct MenuLayoutTextEntryList_0207f524;
extern "C" struct MenuLayoutTextEntry_0207f6ac* FindMenuLayoutTextEntry_0207f6ac(struct MenuLayoutTextEntryList_0207f524*, int);

// USA: SetMenuLayoutTextOffset_02080854
extern "C" ARM void SetMenuLayoutTextOffset_02080854(void* menuLayout, int textId, int x, int y) {
    struct MenuLayoutTextEntry_0207f6ac* textEntry = FindMenuLayoutTextEntry_0207f6ac((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 0x4), textId);
    if (textEntry != NULL) {
        *(short*)((char*)textEntry + 0x6) = x;
        *(short*)((char*)textEntry + 0x8) = y;
    }
}
