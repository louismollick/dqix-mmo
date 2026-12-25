#include <globaldefs.h>

struct MenuLayout_02080fa8;
extern "C" void ShowMenuLayoutText_02080b40(void* menuLayout, int textId);
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8* menuLayout, int textId, int value);

// USA: ShowPartyPlanningPageNumber_ov003_0215f5e8
extern "C" ARM void ShowPartyPlanningPageNumber_ov003_0215f5e8(void* menuLayout, int pageIndex, int itemCount) {
    if (itemCount <= 4) {
        return;
    }
    int paddedCount = itemCount + 3;
    paddedCount = paddedCount & ~3u;
    ShowMenuLayoutText_02080b40(menuLayout, 0xd3);
    ShowMenuLayoutText_02080b40(menuLayout, 0xd4);
    ShowMenuLayoutText_02080b40(menuLayout, 0xd5);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 0xd4, pageIndex + 1);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 0xd5, paddedCount / 4);
}
