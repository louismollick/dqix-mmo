#pragma once

#include <globaldefs.h>
#include "Graphics/SPRSprite.h"

struct SPRSpriteNames_0204719c
{
    int unknown_0_;
    void* unknown_4_;
};

struct Struct_02012fa4
{
    unsigned int unknown_0_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned int unknown_8_;
    unsigned int unknown_c_;
    unsigned int unknown_10_;
    SPRSpriteNames_0204719c unknown_14_;
    unsigned int unknown_1c_[25];
    unsigned short tint_80_;
    unsigned short alpha_82_;
    unsigned char unknown_84_0_ : 1;
    unsigned char unknown_84_1_ : 1;
    unsigned char unknown_84_2_ : 1;
    unsigned char unknown_84_3_ : 5;
};

struct Struct_020133cc
{
    unsigned short containerId_0_;
    short state_2_;
    short unknown_4_;
    unsigned char unknown_6_[2];
    Struct_02012fa4 sprites_8_[2];
    Struct_02012fa4 pieces_118_[4];
    unsigned char unknown_338_[0x30];
};


