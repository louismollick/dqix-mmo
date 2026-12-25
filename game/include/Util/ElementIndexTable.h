#pragma once

struct Struct_02019568 {
    char unknown_0_[0x20];
};

struct Struct_020177d4 {
    char unknown_0_[0xc];
    struct Struct_02019568 *pRecords_c_;
    int entryCount_10_;
};

extern "C" Struct_02019568 *GetBMDJEntryRecord_0201f2a4(Struct_020177d4 *entryTable, int entryIndex);
