#include <globaldefs.h>

struct Struct_ov004_0216920c_7;

class Struct_ov004_0216920c_8 {
public:
    char unknown_4_[0x8];
    unsigned char flags_c_;
    char unknown_d_[0x13];
    void* pText_20_;
    char unknown_24_[0x19];
    unsigned char isZeroPadded_3d_;
    char unknown_3e_[0x1e];
    short page_5c_;
    short pageCount_5e_;

    virtual void inline_ov004_0216920c_30();
    virtual void inline_ov004_0216920c_31();
    virtual void inline_ov004_0216920c_32();
    virtual void inline_ov004_0216920c_33();
    virtual void inline_ov004_0216920c_34();
    virtual void inline_ov004_0216920c_35();
    virtual void inline_ov004_0216920c_36();
    virtual void inline_ov004_0216920c_37();
    virtual void inline_ov004_0216920c_38();
    virtual void inline_ov004_0216920c_39();
    virtual void inline_ov004_0216920c_40();
    virtual void inline_ov004_0216920c_41();
    virtual void inline_ov004_0216920c_42();
    virtual void inline_ov004_0216920c_43();
    virtual void inline_ov004_0216920c_44();
    virtual void inline_ov004_0216920c_45();
    virtual void inline_ov004_0216920c_46();
    virtual void inline_ov004_0216920c_47(int arg0);
    virtual void inline_ov004_0216920c_48();
    virtual void inline_ov004_0216920c_49(int arg0);
    virtual void inline_ov004_0216920c_50();
    virtual void inline_ov004_0216920c_51(int arg0);
    virtual void inline_ov004_0216920c_52();
    virtual void inline_ov004_0216920c_53();
    virtual void inline_ov004_0216920c_54();
    virtual void inline_ov004_0216920c_55();
    virtual void inline_ov004_0216920c_56();
    virtual void inline_ov004_0216920c_57();
    virtual void inline_ov004_0216920c();
    virtual void inline_ov004_0216920c_2();
    virtual void inline_ov004_0216920c_3();
    virtual void inline_ov004_0216920c_4(int arg0);
    virtual void inline_ov004_0216920c_5();
    virtual void inline_ov004_0216920c_6();
    virtual void inline_ov004_0216920c_7();
    virtual void inline_ov004_0216920c_8();
    virtual void inline_ov004_0216920c_9();
    virtual void inline_ov004_0216920c_10();
    virtual void inline_ov004_0216920c_11();
    virtual void inline_ov004_0216920c_12();
    virtual void inline_ov004_0216920c_13();
    virtual void inline_ov004_0216920c_14();
    virtual void inline_ov004_0216920c_15();
    virtual void inline_ov004_0216920c_16();
    virtual void inline_ov004_0216920c_17();
    virtual void inline_ov004_0216920c_18();
    virtual void inline_ov004_0216920c_19();
    virtual void inline_ov004_0216920c_20();
    virtual void inline_ov004_0216920c_21();
    virtual void inline_ov004_0216920c_22();
    virtual void inline_ov004_0216920c_23();
    virtual void inline_ov004_0216920c_24();
    virtual void inline_ov004_0216920c_25();
    virtual void inline_ov004_0216920c_26();
    virtual void inline_ov004_0216920c_27();
    virtual void inline_ov004_0216920c_28();
    virtual void inline_ov004_0216920c_29(int arg0);
};

struct Struct_ov004_0216920c {
    char unknown_0_[6];
    char name_6_[11];
    unsigned char sharedTimeMinutes_11_;
    unsigned short sharedTimeHours_12_0_ : 14;
    unsigned short isInUse_13_6_ : 1;
    char unknown_14_[0x2c - 0x14];
};

struct Struct_ov004_0216920c_2 {
    unsigned char unknown_0_;
    char unknown_1_[3];
    struct Struct_ov004_0216920c palRecords_4_[16];
};

struct Struct_ov004_0216920c_3 { char unknown_0_[0x30]; };

struct Struct_ov004_0216920c_4 {
#if defined(jpn)
    char unknown_0_[0x10];
#else
    struct Struct_ov004_0216920c_3 nameBuffers_0_[8];
    char unknown_180_[0x10];
#endif
    struct Struct_ov004_0216920c_2* pPalsList_190_;
    char unknown_194_[4];
    unsigned char isOwnRecordsShown_198_;
};

struct Struct_ov004_0216920c_5 {
    char unknown_0_[0x1b4];
    int pCallbacks_1b4_;
    unsigned int callbackCount_1b8_;
    char unknown_1bc_[2];
    short defaultCallback_1be_;
};

extern "C" Struct_ov004_0216920c_8* func_ov023_021f6524(void* arg0, int arg1);
extern "C" void func_ov023_021f6600(void*, int, int);
extern "C" Struct_ov004_0216920c_8* FindMenuTextLabel_ov004_02168a6c(void* menu, int id);
extern "C" Struct_ov004_0216920c_8* FindMenuNumber_ov004_02168a38(void* menu, int id);
extern "C" void func_02042764(void*, void*, int);
extern "C" int SetMenuGridCell_ov023_021f9b30(struct Struct_ov004_0216920c_7* grid, unsigned short objectId, unsigned int row, unsigned int column);
extern "C" void func_ov023_021f65d4(void*, int, int);
extern "C" void SetMenuGridCursorWrapped_ov023_021f9da0(void*, unsigned char);
extern "C" void ShowPlayerRecords_ov004_02169b4c(void*);
extern "C" void SetMenuWindowPageNumbers_ov023_021f6630(int, int, short, short);

extern struct Struct_ov004_0216920c_4* gPalsMenu_ov004_02171030;

#if defined(jpn)
extern "C" Struct_ov004_0216920c_8* func_ov004_02168f08(void*, int);
extern "C" void func_ov004_02168ed8(void*, int, int);
extern "C" void func_ov004_02168eac(void*, int, int);
struct Struct_ov004_0216920c_6 {
    char unknown_0_[0x104];
    short page_104_;
    short pageCount_106_;
};
extern "C" Struct_ov004_0216920c_6* func_ov004_02168fa4(void*, int);
extern "C" void RedrawMenuWindow_ov023_021f809c(void*, void*);
#define func_ov023_021f6524 func_ov004_02168f08
#define func_ov023_021f6600 func_ov004_02168ed8
#define func_ov023_021f65d4 func_ov004_02168eac
#endif

// USA: RefreshPalsList_ov004_0216920c
extern "C" ARM int RefreshPalsList_ov004_0216920c(struct Struct_ov004_0216920c_5* menu) {
    struct Struct_ov004_0216920c_2* palsList = gPalsMenu_ov004_02171030->pPalsList_190_;
    if (!palsList) return 0;
    Struct_ov004_0216920c_8* grid = func_ov023_021f6524(menu, 0x64);
    short page = grid->page_5c_;
    int emptyRowCount = 0;
    short pageCount = grid->pageCount_5e_;
    func_ov023_021f6600(menu, 2, 8);
    int i;
    for (i = 0; i < 8; i++) {
        Struct_ov004_0216920c_8* nameLabel = FindMenuTextLabel_ov004_02168a6c(menu, i + 0xc8);
        Struct_ov004_0216920c_8* colonLabel = FindMenuTextLabel_ov004_02168a6c(menu, i + 0xd8);
        Struct_ov004_0216920c_8* hoursNumber = FindMenuNumber_ov004_02168a38(menu, i + 0xd0);
        Struct_ov004_0216920c_8* minutesNumber = FindMenuNumber_ov004_02168a38(menu, i + 0xe0);
        struct Struct_ov004_0216920c* palRecord = &palsList->palRecords_4_[page * 8 + i];
        if (palRecord->isInUse_13_6_) {
#if defined(jpn)
            nameLabel->pText_20_ = palRecord->name_6_;
#else
            struct Struct_ov004_0216920c_3* nameBuffer = &gPalsMenu_ov004_02171030->nameBuffers_0_[i];
            func_02042764(palRecord->name_6_, nameBuffer, 1);
            nameLabel->pText_20_ = nameBuffer;
#endif
            hoursNumber->inline_ov004_0216920c_29(palRecord->sharedTimeHours_12_0_);
            minutesNumber->inline_ov004_0216920c_29(palRecord->sharedTimeMinutes_11_);
            minutesNumber->isZeroPadded_3d_ = 1;
            nameLabel->flags_c_ &= ~8;
            colonLabel->flags_c_ &= ~8;
            hoursNumber->flags_c_ &= ~8;
            minutesNumber->flags_c_ &= ~8;
            SetMenuGridCell_ov023_021f9b30((struct Struct_ov004_0216920c_7*)grid, (unsigned short)(i + 0xc8), (unsigned short)i, 0);
            nameLabel->inline_ov004_0216920c_49(3);
        } else {
            nameLabel->flags_c_ |= 8;
            colonLabel->flags_c_ |= 8;
            hoursNumber->flags_c_ |= 8;
            minutesNumber->flags_c_ |= 8;
            SetMenuGridCell_ov023_021f9b30((struct Struct_ov004_0216920c_7*)grid, 0, (unsigned short)i, 0);
            nameLabel->inline_ov004_0216920c_49(3);
            emptyRowCount++;
        }
    }
    if (emptyRowCount == 8) {
        func_ov023_021f65d4(menu, 2, 8);
        SetMenuGridCursorWrapped_ov023_021f9da0(grid, 0);
    }
    func_ov023_021f65d4(menu, 0x14, 4);
    gPalsMenu_ov004_02171030->isOwnRecordsShown_198_ = 0;
    ShowPlayerRecords_ov004_02169b4c(menu);
    grid->inline_ov004_0216920c_51(3);
    Struct_ov004_0216920c_8* firstNameLabel = FindMenuTextLabel_ov004_02168a6c(menu, 0xc8);
    firstNameLabel->inline_ov004_0216920c_47(0xd);
    firstNameLabel->inline_ov004_0216920c_4(0xd);
#if defined(jpn)
    Struct_ov004_0216920c_6* window = func_ov004_02168fa4(menu, 0x14);
    if (window) {
        window->page_104_ = page;
        window->pageCount_106_ = pageCount;
        RedrawMenuWindow_ov023_021f809c(window, menu);
    }
#else
    SetMenuWindowPageNumbers_ov023_021f6630((int)menu, 0x14, page, pageCount);
#endif
    if (menu->pCallbacks_1b4_ != 0 && menu->callbackCount_1b8_ > 0xf) {
        menu->defaultCallback_1be_ = 0xf;
    }
    return 0;
}
