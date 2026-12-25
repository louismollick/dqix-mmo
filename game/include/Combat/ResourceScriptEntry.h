#pragma once

#include "Resource/Script.h"

struct Struct_02082064 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_0201099c {
    unsigned int requiredExperience_0_0_ : 32;
    unsigned short level_4_0_ : 7;
    unsigned short skillPoints_4_7_ : 9;
    unsigned short unknown_6_;
    Struct_02082064 strengthAgilityAndResilience_8_;
    Struct_02082064 deftnessCharmAndMagicalMending_c_;
    Struct_02082064 magicalMightMaxHPAndMaxMP_10_;
};

struct LevelEntries_0201099c_2 {
    Struct_0201099c requestedLevelEntry_0_;
    Struct_0201099c reachedLevelEntry_14_;
    Struct_0201099c levelUpGains_28_;
    unsigned char attributeSusceptibilities_3c_[0x16];
};

extern Script::OpcodeLookupEntry data_020f0ff8[];

extern "C" int ReadLevelEntries_02082490(void *destination, void *scriptData, unsigned int scriptSize, int level, int experience);
