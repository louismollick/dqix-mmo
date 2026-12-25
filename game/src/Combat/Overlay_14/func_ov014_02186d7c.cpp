#include <globaldefs.h>

struct MenuLayout_0207fcb8;
extern "C" unsigned int ClearMenuLayoutBGScreenData_0207fcb8(MenuLayout_0207fcb8*);
struct MenuLayout_0207fd44_2;
extern "C" unsigned int FlushMenuLayoutBGScreenData_0207fd44(MenuLayout_0207fd44_2*);
struct MenuLayout_0207fd00;
extern "C" unsigned int DrawMenuLayoutWindows_0207fd00(MenuLayout_0207fd00*);
extern "C" unsigned int FillBGUnderMenuLayoutWindows_0207fe80(unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void func_ov014_02186e2c(unsigned int);

// USA: RedrawDefeatedMonsterList_ov014_02186d7c
extern "C" ARM void RedrawDefeatedMonsterList_ov014_02186d7c(unsigned int defeatedMonsterList) {
    if (*(unsigned char*)((char*)defeatedMonsterList + 0x17a) != 0) {
        ClearMenuLayoutBGScreenData_0207fcb8((MenuLayout_0207fcb8*)(*(unsigned int*)((char*)defeatedMonsterList + 0xc0)));
        DrawMenuLayoutWindows_0207fd00((MenuLayout_0207fd00*)(*(unsigned int*)((char*)defeatedMonsterList + 0xc0)));
        FillBGUnderMenuLayoutWindows_0207fe80(*(unsigned int*)((char*)defeatedMonsterList + 0xc0), 1, 0, 1);
        FlushMenuLayoutBGScreenData_0207fd44((MenuLayout_0207fd44_2*)(*(unsigned int*)((char*)defeatedMonsterList + 0xc0)));
        func_ov014_02186e2c(defeatedMonsterList);
    }
}
