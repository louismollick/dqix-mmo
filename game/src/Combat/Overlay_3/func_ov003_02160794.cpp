#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_02160794_1136 = 0x298 };
enum { Enum_ov003_02160794_804 = 0x20c };
#else
enum { Enum_ov003_02160794_1136 = 0x470 };
enum { Enum_ov003_02160794_804 = 0x324 };
#endif

extern short gNameTextFirstIds_ov003_0217f420[3];

extern "C" void GetMenuLayoutTextOffset_02080828(void* menuLayout, int textId, short* outX, short* outY);
extern "C" void SetMenuLayoutTextOffset_02080854(void* menuLayout, int textId, int x, int y);

struct Struct_020809a0;
extern "C" ARM void func_020809a0(struct Struct_020809a0* arg0, int arg1, short arg2, short arg3);

// USA: SetNameTextSizes_ov003_02160794
extern "C" ARM void SetNameTextSizes_ov003_02160794(void* pattyMenu) {
    short* activeCursorTextId = *(short**)((char*)pattyMenu + Enum_ov003_02160794_1136);
    if (activeCursorTextId == 0) {
        return;
    }
    void* menuLayout = *(void**)((char*)pattyMenu + Enum_ov003_02160794_804);
    for (int i = 0; i < 3; i++) {
        short* currentCursorTextId = *(short**)((char*)pattyMenu + Enum_ov003_02160794_1136);
        short textId = gNameTextFirstIds_ov003_0217f420[i];
        short cursorTextId = *currentCursorTextId;
        if (textId > cursorTextId) {
            continue;
        }
        if (cursorTextId >= textId + 4) {
            continue;
        }
        for (int j = 0; j < 4; j++) {
            short x, y;
            GetMenuLayoutTextOffset_02080828(menuLayout, textId, &x, &y);
            SetMenuLayoutTextOffset_02080854(menuLayout, textId, x, y);
            func_020809a0((struct Struct_020809a0*)menuLayout, textId, 0xd0, 0xa);
            textId = (short)(textId + 1);
        }
    }
}
