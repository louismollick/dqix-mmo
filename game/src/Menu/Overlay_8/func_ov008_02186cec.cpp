#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_ov008_02186cec {
    unsigned char unknown_0_[0x744];
    unsigned char entryIds_744_[8];
    unsigned char entryCount_74c_;
    unsigned char unknown_74d_[0xb18 - 0x74d];
    unsigned int flags_b18_;
};

extern "C" {
    char* func_0205ec34();
    bool func_0206dfb0(void*, void*, int);

    void BuildBattleRecordsMenuEntries_ov008_02186cec(Struct_ov008_02186cec* battleRecords) {
        battleRecords->entryCount_74c_ = 0;
        for (int i = 0; i < 8; ++i)
            battleRecords->entryIds_744_[i] = 0xff;

        battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 0;
        battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 1;
        battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 2;

        char* flagManager = func_0205ec34();
        if (func_0206dfb0(flagManager, flagManager + 0x8c, 0x1198))
            battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 3;
        if (battleRecords->flags_b18_ & 0x2000)
            battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 4;
        if (func_0206dfb0(flagManager, flagManager + 0x8c, 0x119d))
            battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 5;
        if (func_0206dfb0(flagManager, flagManager + 0x8c, 0x119b))
            battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 6;
        if (battleRecords->flags_b18_ & 4)
            battleRecords->entryIds_744_[battleRecords->entryCount_74c_++] = 7;
    }
}
