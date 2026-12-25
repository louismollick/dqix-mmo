#include <globaldefs.h>

struct Struct_0201099c_6 {
    int unknown_0_;
    short count_4_;
    short capacity_6_;
    short version_8_;
    char unknown_a_[2];
    int unknown_c_;
    short maleNameCount_10_;
    char unknown_12_[2];
    int unknown_14_;
    short femaleNameCount_18_;
};

// USA: ClearPresetTable_02089db4
extern "C" ARM void ClearPresetTable_02089db4(struct Struct_0201099c_6* table) {
    table->unknown_0_ = 0;
    table->count_4_ = 0;
    table->capacity_6_ = 0;
    table->version_8_ = 0;
    table->unknown_c_ = 0;
    table->maleNameCount_10_ = 0;
    table->unknown_14_ = 0;
    table->femaleNameCount_18_ = 0;
}
