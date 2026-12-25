#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif
#if defined(jpn)
#define func_ov023_021f6524 func_ov004_02168f08
#define func_ov023_021f6600 func_ov004_02168ed8
#define func_ov023_021f6680 func_ov004_02168fa4
#endif

struct MenuGrid_ov004_02153e20;
struct Struct_ov004_021700e0 { int unknown_0_, unknown_4_, unknown_8_; };

class Struct_ov004_02169658_3 {
public:
    char unknown_4_[0x8];
    unsigned char flags_c_;
    char unknown_d_[0x13];
    void* pText_20_;

    virtual void inline_ov004_02169658_12();
    virtual void inline_ov004_02169658_13();
    virtual void inline_ov004_02169658_14();
    virtual void inline_ov004_02169658_15();
    virtual void inline_ov004_02169658_16();
    virtual void inline_ov004_02169658_17();
    virtual void inline_ov004_02169658_18();
    virtual void inline_ov004_02169658_19(struct Struct_ov004_021700e0* arg0);
    virtual void inline_ov004_02169658_20();
    virtual void inline_ov004_02169658_21();
    virtual void inline_ov004_02169658_22();
    virtual void inline_ov004_02169658_23();
    virtual void inline_ov004_02169658_24();
    virtual void inline_ov004_02169658_25();
    virtual void inline_ov004_02169658_26();
    virtual void inline_ov004_02169658_27();
    virtual void inline_ov004_02169658_28();
    virtual void inline_ov004_02169658_29(int arg0);
    virtual void inline_ov004_02169658_30();
    virtual void inline_ov004_02169658_31(int arg0);
    virtual void inline_ov004_02169658_32();
    virtual void inline_ov004_02169658(int arg0);
    virtual void inline_ov004_02169658_2();
    virtual void inline_ov004_02169658_3();
    virtual void inline_ov004_02169658_4();
    virtual void inline_ov004_02169658_5();
    virtual void inline_ov004_02169658_6();
    virtual void inline_ov004_02169658_7();
    virtual void inline_ov004_02169658_8();
    virtual void inline_ov004_02169658_9();
    virtual void inline_ov004_02169658_10();
    virtual void inline_ov004_02169658_11(int arg0);
};

struct Struct_ov004_02169658 {
    #if defined(jpn)
 char unknown_0_[0x18];
#else
 char unknown1_0_[0x198];
#endif
    unsigned char isOwnRecordsShown_198_;
};

struct Struct_ov004_02169658_2 {
    char unknown_0_[0x1be];
    short defaultCallback_1be_;
};

extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" Struct_ov004_02169658_3* func_ov023_021f6524(void* arg0, int arg1);
extern "C" Struct_ov004_02169658_3* FindMenuTextLabel_ov004_02168a6c(void* menu, int id);
extern "C" Struct_ov004_02169658_3* FindMenuNumber_ov004_02168a38(void* menu, int id);
extern "C" Struct_ov004_02169658_3* func_ov004_02168ad4(void* arg0, int arg1);
extern "C" int SetMenuGridCell_ov023_021f9b30(struct MenuGrid_ov004_02153e20* grid, unsigned short objectId, unsigned int row, unsigned int column);
#if defined(jpn)
extern "C" void func_ov004_02168ed8(void* arg0, int arg1, int arg2);
#else
extern "C" void func_ov023_021f6600(void* arg0, int arg1, int arg2);
#endif
extern "C" void SetMenuGridCursorRow_ov023_021f9ba8(void* grid, int row);
#if defined(jpn)
extern "C" void* func_ov004_02168fa4(void*, int);
extern "C" void RedrawMenuWindow_ov023_021f809c(void*, void*);
#else
extern "C" int func_ov023_021f6680(void* arg0, int arg1);
#endif
extern "C" void ShowPlayerRecords_ov004_02169b4c(void* menu);

extern struct Struct_ov004_021700e0 gPalsCursorPosition_ov004_021700e0;
extern struct Struct_ov004_02169658* gPalsMenu_ov004_02171030;

// USA: ShowOwnRecords_ov004_02169658
extern "C" ARM int ShowOwnRecords_ov004_02169658(struct Struct_ov004_02169658_2* menu) {
    unsigned char* ownName = func_02053c6c((unsigned char*)GameState::GetInstance()->GetUnknownGameObject()) + 0x3c;
    Struct_ov004_02169658_3* grid = func_ov023_021f6524(menu, 0x64);
    int i;
    for (i = 0; i < 8; i++) {
        Struct_ov004_02169658_3* nameLabel = FindMenuTextLabel_ov004_02168a6c(menu, i + 0xc8);
        Struct_ov004_02169658_3* colonLabel = FindMenuTextLabel_ov004_02168a6c(menu, i + 0xd8);
        Struct_ov004_02169658_3* hoursNumber = FindMenuNumber_ov004_02168a38(menu, i + 0xd0);
        Struct_ov004_02169658_3* minutesNumber = FindMenuNumber_ov004_02168a38(menu, i + 0xe0);
        if (i == 0) {
            nameLabel->pText_20_ = ownName;
            nameLabel->flags_c_ &= ~8;
            SetMenuGridCell_ov023_021f9b30((struct MenuGrid_ov004_02153e20*)grid, (unsigned short)(i + 0xc8), (unsigned short)i, 0);
            nameLabel->inline_ov004_02169658_31(0);
        } else {
            nameLabel->flags_c_ |= 8;
            SetMenuGridCell_ov023_021f9b30((struct MenuGrid_ov004_02153e20*)grid, 0, (unsigned short)i, 0);
            nameLabel->inline_ov004_02169658_31(0);
        }
        colonLabel->flags_c_ |= 8;
        hoursNumber->flags_c_ |= 8;
        minutesNumber->flags_c_ |= 8;
    }
    func_ov023_021f6600(menu, 2, 8);
    SetMenuGridCursorRow_ov023_021f9ba8(grid, 0);
    func_ov023_021f6600(menu, 0x14, 4);
#if defined(jpn)
    void* window = func_ov004_02168fa4(menu, 0x14);
    if (window) RedrawMenuWindow_ov023_021f809c(window, menu);
#else
    func_ov023_021f6680(menu, 0x14);
#endif
    grid->inline_ov004_02169658(0);
    Struct_ov004_02169658_3* firstNameLabel = FindMenuTextLabel_ov004_02168a6c(menu, 0xc8);
    firstNameLabel->inline_ov004_02169658_29(0);
    firstNameLabel->inline_ov004_02169658_11(0);
    Struct_ov004_02169658_3* cursorSprite = func_ov004_02168ad4(menu, 2);
    struct Struct_ov004_021700e0 spritePosition = gPalsCursorPosition_ov004_021700e0;
    cursorSprite->inline_ov004_02169658_19(&spritePosition);
    gPalsMenu_ov004_02171030->isOwnRecordsShown_198_ = 1;
    ShowPlayerRecords_ov004_02169b4c(menu);
    menu->defaultCallback_1be_ = 0;
    return 0;
}
