#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define data_020ef6d0 data_020ef5c0
#define data_020ef6d3 data_020ef5c3
#endif

extern char data_020ef6d0;
extern char gUnknownTreasureMapInfoText_020ef6ca;
extern char data_020ef6d3;

struct Struct_020265a8 {
    char unknown_0_[0x5fc];
#if defined(jpn)
    char treasureNames_5fc_[3][0x24];
#else
    char treasureNames_5fc_[3][0x48];
#endif
    char dropRateTexts_6d4_[3][8];
};

extern "C" ARM void SetTreasureMapInfoTreasure_020265a8(char* display, int row, const char* treasureName, int dropRate) {
    Struct_020265a8* subScreenDisplay = reinterpret_cast<Struct_020265a8*>(display);
    if (static_cast<unsigned int>(row) >= 3) return;
    if (treasureName != NULL && *treasureName != 0) {
        strcpy(subScreenDisplay->treasureNames_5fc_[row], treasureName);
        sprintf(subScreenDisplay->dropRateTexts_6d4_[row], &data_020ef6d0, dropRate);
    } else {
        strcpy(subScreenDisplay->treasureNames_5fc_[row], &gUnknownTreasureMapInfoText_020ef6ca);
        strcpy(subScreenDisplay->dropRateTexts_6d4_[row], &data_020ef6d3);
    }
}
