#if defined(jpn)
#define R(j,u) (j)
#define func_02045f3c func_02046c78
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include <Resource/GameResources.h>

struct ItemTable_0201099c_10;
struct Struct_0201099c_23 { short unknown_0_[3]; };
struct Struct_0201730c_4 { short unknown_0_; signed char unknown_2_; char unknown_3_[9]; int x_c_; int unknown_10_; char unknown_14_[8]; };
struct Struct_ov005_0215acc0 { char unknown_0_[0xdf4]; ItemTable_0201099c_10* pItemTable_df4_; char unknown_df8_[R(0x1f10,0x1f98)]; Struct_0201730c_4 itemSlots_2d90_[24]; char unknown_3030_[0xddc]; Struct_0201099c_23 digitGlyphs_3e0c_[20]; };
struct Struct_ov005_0215acc0_2 { char unknown_0_[R(0x4f8,0x4fc)]; int memberIndex_4fc_; };
extern "C" void* GetMessageWindow_020421a0();
extern "C" void* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" Struct_ov005_0215acc0_2* GetEquipMenu_ov017_021a193c(int*);
extern "C" int GetEquipRestrictions_020dd4c4(signed char, void*);
#if defined(jpn)
extern "C" void func_02045f3c(void*, Struct_0201099c_23*, int, int, int, int, int, int);
#else
extern "C" void func_02045f3c(void*, Struct_0201099c_23*, int, int, int, int, int, int, int, int);
#endif
#define REG_GEOMETRY ((volatile unsigned int*)0x04000444)

// USA: DrawEquipMenuItemCounts_ov005_0215acc0
extern "C" ARM void DrawEquipMenuItemCounts_ov005_0215acc0(Struct_ov005_0215acc0* equipMenuUI) {
    void* messageWindow = GetMessageWindow_020421a0();
    int y;
    int x;
    for (int i = 8; i < 24; i++) {
        Struct_0201730c_4* cell = &equipMenuUI->itemSlots_2d90_[i];
        int itemId = cell->unknown_0_;
        if (itemId >= 0) {
            int count = cell->unknown_2_;
            x = cell->x_c_ >> 12;
            y = cell->unknown_10_ >> 12;
            int tens = cell->unknown_2_ / 10;
            int ones = count % 10;
            int color = 0x7fff;
            if (cell->unknown_0_ > 0) {
                void* itemData = FindItemData_020dedd0(equipMenuUI->pItemTable_df4_, (short)itemId);
                if (itemData && GetEquipRestrictions_020dd4c4((signed char)GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3])->memberIndex_4fc_, itemData)) color = 0x1ce7;
            }
            REG_GEOMETRY[0] = 0;
            REG_GEOMETRY[0x2f] = 1;
            REG_GEOMETRY[11] = 0;
            REG_GEOMETRY[11] = 0;
            REG_GEOMETRY[11] = 0xffc01000;
#if defined(jpn)
            if (tens) func_02045f3c(messageWindow, &equipMenuUI->digitGlyphs_3e0c_[tens + 10], x + 11, y + 16, color, 8, 0, 0);
#else
            if (tens) func_02045f3c(messageWindow, &equipMenuUI->digitGlyphs_3e0c_[tens + 10], x + 11, y + 12, color, 8, 0, 0, 0, 17);
#endif
#if defined(jpn)
            func_02045f3c(messageWindow, &equipMenuUI->digitGlyphs_3e0c_[ones + 10], x + 17, y + 16, color, 8, 0, 0);
#else
            func_02045f3c(messageWindow, &equipMenuUI->digitGlyphs_3e0c_[ones + 10], x + 17, y + 12, color, 8, 0, 0, 0, 17);
#endif
            REG_GEOMETRY[0x30] = 0;
            REG_GEOMETRY[1] = 1;
        }
    }
}
