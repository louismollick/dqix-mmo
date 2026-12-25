#include <globaldefs.h>
#include <Graphics/Vector.h>
#include <std_library_functions.h>

struct Struct_ov004_021561b0 {
    virtual void inline_ov004_021561b0_14();
    virtual void inline_ov004_021561b0_24();
    virtual void inline_ov004_021561b0_26();
    virtual void inline_ov004_021561b0_27();
    virtual void inline_ov004_021561b0_28();
    virtual void inline_ov004_021561b0_29();
    virtual void inline_ov004_021561b0_30();
    virtual void inline_ov004_021561b0_31(const Vector3fix*);
    virtual Vector3fix inline_ov004_021561b0_32();
    virtual void inline_ov004_021561b0_33();
    virtual void inline_ov004_021561b0_34();
    virtual void inline_ov004_021561b0_35();
    virtual void inline_ov004_021561b0_36();
    virtual void inline_ov004_021561b0_37();
    virtual void inline_ov004_021561b0_38();
    virtual void inline_ov004_021561b0_39();
    virtual void inline_ov004_021561b0_40();
    virtual void inline_ov004_021561b0_41();
    virtual void inline_ov004_021561b0_42();
    virtual void inline_ov004_021561b0_43();
    virtual void inline_ov004_021561b0_44();
    virtual void inline_ov004_021561b0_45();
    virtual void inline_ov004_021561b0_46();
    virtual void inline_ov004_021561b0_47();
    virtual void inline_ov004_021561b0_48();
    virtual void inline_ov004_021561b0_49();
    virtual void inline_ov004_021561b0_50();
    virtual void inline_ov004_021561b0_51();
    virtual void inline_ov004_021561b0_52();
    virtual void inline_ov004_021561b0();
    virtual void inline_ov004_021561b0_2();
    virtual void inline_ov004_021561b0_3();
    virtual void inline_ov004_021561b0_4();
    virtual void inline_ov004_021561b0_5();
    virtual void inline_ov004_021561b0_6();
    virtual void inline_ov004_021561b0_7();
    virtual void inline_ov004_021561b0_8();
    virtual void inline_ov004_021561b0_9();
    virtual void inline_ov004_021561b0_10();
    virtual void inline_ov004_021561b0_11();
    virtual void inline_ov004_021561b0_12();
    virtual void inline_ov004_021561b0_13();
    virtual void inline_ov004_021561b0_15();
    virtual void inline_ov004_021561b0_16();
    virtual void inline_ov004_021561b0_17();
    virtual void inline_ov004_021561b0_18();
    virtual void inline_ov004_021561b0_19();
    virtual void inline_ov004_021561b0_20();
    virtual void inline_ov004_021561b0_21();
    virtual void inline_ov004_021561b0_22();
    virtual void inline_ov004_021561b0_23(const Vector3fix*);
    virtual Vector3fix inline_ov004_021561b0_25();
    char unknown_4_[8];
    unsigned char flags_c_;
    char unknown_d_[0x20 - 0xd];
    char* pText_20_;
    char unknown_24_[0x104 - 0x24];
    short page_104_, pageCount_106_;
};
struct MenuGrid_ov004_02153e20 {
    char unknown_0_[0x5c];
    short page_5c_, pageCount_5e_;
    unsigned char unknown_60_;
    unsigned char isConfirmSoundEnabled_61_;
};
struct Struct_ov004_021561b0_2 { char text_0_[0x100]; };
struct Struct_ov004_021561b0_3 {
    Struct_ov004_021561b0_2 nameBuffers_0_[15];
    Struct_ov004_021561b0_2 formatBuffer_f00_;
};
struct Struct_ov004_021707c8 {
    Struct_ov004_021561b0_3* unknown_0_;
    void* unknown_4_;
    short* unknown_8_;
    void* pAccoladeTable_c_;
};
struct StringList_02072a68_2;
extern Struct_ov004_021707c8 data_ov004_021707c8;
extern char data_ov004_02170398[];
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void*);
extern "C" StringList_02072a68_2* GetMenuObjectStringList_ov023_021fa598(void*);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void func_02046608(void*, int, void*, char*, int, int, unsigned char);
extern "C" char* func_020d2f88(char*, char*);
extern "C" void SetMenuGridCell_ov023_021f9b30(MenuGrid_ov004_02153e20*, short, unsigned int, unsigned int);
typedef void (*Type_ov004_021561b0)(MenuGrid_ov004_02153e20*, unsigned short, unsigned int, unsigned int);
typedef void (*Type_ov004_021561b0_2)(char*, unsigned short, unsigned short);
extern "C" void MoveMenuGridCursorToFilledCell_ov023_021f9d14(MenuGrid_ov004_02153e20*, void*);
extern "C" void SetMenuWindowTextSpacing_ov023_021f8960(char*, short, unsigned short);
extern "C" void RedrawMenuWindow_ov023_021f809c(void*, void*);
extern "C" int func_ov004_021560e8(void*);

// USA: RefreshAccoladeList_ov004_021561b0
extern "C" ARM int RefreshAccoladeList_ov004_021561b0(void* menu) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    short page;
    MenuGrid_ov004_02153e20* grid = (MenuGrid_ov004_02153e20*)FindMenuObjectById_ov023_021f6880(objectList, 3);
    if (!grid) return 0;
    if (func_ov023_021f6f10(grid) != 7) return 0;
    page = grid->page_5c_;
    short pageCount = grid->pageCount_5e_;
    void* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, 11);
    if (!stringListObject) return 0;
    if (func_ov023_021f6f10(stringListObject) != 4) return 0;
    StringList_02072a68_2* stringList = GetMenuObjectStringList_ov023_021fa598(stringListObject);
    memset(data_ov004_021707c8.unknown_0_, 0, 0x1000);
    short pageStartIndex = page * 12;
    int shownCount = 0;
    Struct_ov004_021561b0_3* textBuffers = data_ov004_021707c8.unknown_0_;
    int cursorShift;
    for (short i = 0; i < 12; i++) {
        int labelId = i + 0x6e;
        Struct_ov004_021561b0* nameLabel = (Struct_ov004_021561b0*)FindMenuObjectById_ov023_021f6880(objectList, labelId);
        if (!nameLabel || func_ov023_021f6f10(nameLabel) != 8) continue;
        nameLabel->pText_20_ = NULL;
        nameLabel->flags_c_ &= ~8;
        int listIndex = i + pageStartIndex;
        if (data_ov004_021707c8.unknown_8_[listIndex] > 0) {
            void* messageWindow = GetMessageWindow_020421a0();
            memset(textBuffers->formatBuffer_f00_.text_0_, 0, 0x100);
            void* accoladeName = FindStringInList_02072a68(stringList, data_ov004_021707c8.unknown_8_[listIndex]);
            func_02046608(messageWindow, 0, accoladeName, textBuffers->formatBuffer_f00_.text_0_, 0x60, 0, 0);
            Vector3fix labelPosition = nameLabel->inline_ov004_021561b0_32();
            Vector3fix cursorOffset = nameLabel->inline_ov004_021561b0_25();
            int labelY = (i / 2 * 20) << 12;
            cursorShift = 0;
            if (func_020d2f88(textBuffers->formatBuffer_f00_.text_0_, data_ov004_02170398)) {
                labelY -= 0x5000;
                cursorShift = 0x5000;
            }
            labelPosition.y = labelY + 0x8000;
            nameLabel->inline_ov004_021561b0_31(&labelPosition);
            cursorOffset.y = cursorShift - 0x3000;
            nameLabel->inline_ov004_021561b0_23(&cursorOffset);
            char* nameBuffer = data_ov004_021707c8.unknown_0_->nameBuffers_0_[i].text_0_;
            memcpy(nameBuffer, textBuffers->formatBuffer_f00_.text_0_, 0x100);
            ((Type_ov004_021561b0)SetMenuGridCell_ov023_021f9b30)(grid, (unsigned short)labelId, (unsigned short)(i >> 1), i & 1);
            nameLabel->pText_20_ = nameBuffer;
            shownCount++;
        } else {
            SetMenuGridCell_ov023_021f9b30(grid, 0, (unsigned short)(i >> 1), i & 1);
            nameLabel->flags_c_ |= 8;
        }
    }
    if (shownCount == 0) SetMenuGridCell_ov023_021f9b30(grid, 0x6e, 0, 0);
    MoveMenuGridCursorToFilledCell_ov023_021f9d14(grid, menu);
    grid->isConfirmSoundEnabled_61_ = 0;
    Struct_ov004_021561b0* listWindow = (Struct_ov004_021561b0*)FindMenuObjectById_ov023_021f6880(objectList, 0x33);
    if (!listWindow) return 0;
    if (func_ov023_021f6f10(listWindow) != 6) return 0;
    ((Type_ov004_021561b0_2)SetMenuWindowTextSpacing_ov023_021f8960)((char*)listWindow, 0, 0xffff);
    listWindow->page_104_ = page;
    listWindow->pageCount_106_ = pageCount;
    RedrawMenuWindow_ov023_021f809c(listWindow, menu);
    func_ov004_021560e8(menu);
    return 0;
}
