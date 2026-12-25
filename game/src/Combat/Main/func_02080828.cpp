#include <globaldefs.h>

struct MenuLayoutTextEntry_0207f6ac;
struct MenuLayoutTextEntryList_0207f524;
extern "C" struct MenuLayoutTextEntry_0207f6ac* FindMenuLayoutTextEntry_0207f6ac(struct MenuLayoutTextEntryList_0207f524*, int);

// USA: GetMenuLayoutTextOffset_02080828
extern "C" ARM void GetMenuLayoutTextOffset_02080828(void* menuLayout, int textId, short* outX, short* outY) {
    struct MenuLayoutTextEntry_0207f6ac* textEntry = FindMenuLayoutTextEntry_0207f6ac((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 0x4), textId);
    if (textEntry != NULL) {
        *outX = *(short*)((char*)textEntry + 0x6);
        *outY = *(short*)((char*)textEntry + 0x8);
    }
}
