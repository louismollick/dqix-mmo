#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Graphics/SPRSprite.h"

struct Struct_02000c9c_8;
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

extern const char data_ov000_02184184[];
extern const char data_ov000_02184186[];
extern const char data_ov000_02184188[];
extern const char gComboLineSpriteSuffix_ov000_0218418a[];
extern const char gComboTimesSignSpriteSuffix_ov000_02184190[];
extern const char gComboMultiplierOnePointTwoSpriteSuffix_ov000_02184193[];
extern const char gComboMultiplierOnePointFiveSpriteSuffix_ov000_02184197[];
extern const char gComboMultiplierOneCommaTwoSpriteSuffix_ov000_0218419b[];
extern const char gComboMultiplierOneCommaFiveSpriteSuffix_ov000_021841a0[];
extern const char gComboMultiplierTwoSpriteSuffix_ov000_021841a5[];
extern const char gComboDamageSpriteSuffix_ov000_021841a8[];
extern const char gComboEnglishHitsOneExclamationSpriteSuffix_ov000_021841ae[];
extern const char gComboEnglishHitsTwoExclamationsSpriteSuffix_ov000_021841b3[];
extern const char gComboFrenchDamageSpriteSuffix_ov000_021841b8[];
extern const char gComboFrenchHitsOneExclamationSpriteSuffix_ov000_021841c1[];
extern const char gComboFrenchHitsTwoExclamationsSpriteSuffix_ov000_021841c6[];
extern const char gComboGermanDamageSpriteSuffix_ov000_021841cb[];
extern const char gComboGermanHitsOneExclamationSpriteSuffix_ov000_021841d4[];
extern const char gComboGermanHitsTwoExclamationsSpriteSuffix_ov000_021841d9[];
extern const char gComboItalianDamageSpriteSuffix_ov000_021841de[];
extern const char gComboItalianHitsOneExclamationSpriteSuffix_ov000_021841e7[];
extern const char gComboItalianHitsTwoExclamationsSpriteSuffix_ov000_021841ec[];
extern const char gComboSpanishDamageSpriteSuffix_ov000_021841f1[];
extern const char gComboSpanishHitsOneExclamationSpriteSuffix_ov000_021841fa[];
extern const char gComboSpanishHitsTwoExclamationsSpriteSuffix_ov000_021841ff[];
extern const char gComboInvertedExclamationSpriteSuffix_ov000_02184204[];
extern const char gComboTwoInvertedExclamationsSpriteSuffix_ov000_02184209[];
extern const char gComboSpriteFileNameFormat_ov000_0218420e[];

struct Struct_ov000_0218214c {
    const char* unknown_0_;
    Struct_02012fa4* unknown_4_;
};


// USA: func_ov000_0218214c

extern "C" ARM void func_ov000_0218214c(Struct_02012fa4* arg0, SafeAllocator* arg1, const void* arg2) {
    char var5[0x28];
    Struct_ov000_0218214c var6[13];
    int var7;
    int var8;
    int var9;
    int var10 = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
    int var11;

    var9 = 2;
    var6[0].unknown_0_ = data_ov000_02184184;
    var6[1].unknown_0_ = data_ov000_02184186;
    var6[2].unknown_0_ = data_ov000_02184188;
    var6[3].unknown_0_ = gComboLineSpriteSuffix_ov000_0218418a;
    var6[4].unknown_0_ = gComboTimesSignSpriteSuffix_ov000_02184190;
    if (var10 == 1) {
        var6[5].unknown_0_ = gComboMultiplierOnePointTwoSpriteSuffix_ov000_02184193;
        var6[6].unknown_0_ = gComboMultiplierOnePointFiveSpriteSuffix_ov000_02184197;
    } else {
        var6[5].unknown_0_ = gComboMultiplierOneCommaTwoSpriteSuffix_ov000_0218419b;
        var6[6].unknown_0_ = gComboMultiplierOneCommaFiveSpriteSuffix_ov000_021841a0;
    }
    var6[7].unknown_0_ = gComboMultiplierTwoSpriteSuffix_ov000_021841a5;

    if (var10 == 1) {
        var6[8].unknown_0_ = gComboDamageSpriteSuffix_ov000_021841a8;
        var6[9].unknown_0_ = gComboEnglishHitsOneExclamationSpriteSuffix_ov000_021841ae;
        var6[10].unknown_0_ = gComboEnglishHitsTwoExclamationsSpriteSuffix_ov000_021841b3;
    } else if (var10 == 2) {
        var6[8].unknown_0_ = gComboFrenchDamageSpriteSuffix_ov000_021841b8;
        var6[9].unknown_0_ = gComboFrenchHitsOneExclamationSpriteSuffix_ov000_021841c1;
        var6[10].unknown_0_ = gComboFrenchHitsTwoExclamationsSpriteSuffix_ov000_021841c6;
    } else if (var10 == 3) {
        var6[8].unknown_0_ = gComboGermanDamageSpriteSuffix_ov000_021841cb;
        var6[9].unknown_0_ = gComboGermanHitsOneExclamationSpriteSuffix_ov000_021841d4;
        var6[10].unknown_0_ = gComboGermanHitsTwoExclamationsSpriteSuffix_ov000_021841d9;
    } else if (var10 == 4) {
        var6[8].unknown_0_ = gComboItalianDamageSpriteSuffix_ov000_021841de;
        var6[9].unknown_0_ = gComboItalianHitsOneExclamationSpriteSuffix_ov000_021841e7;
        var6[10].unknown_0_ = gComboItalianHitsTwoExclamationsSpriteSuffix_ov000_021841ec;
    } else if (var10 == 5) {
        var6[8].unknown_0_ = gComboSpanishDamageSpriteSuffix_ov000_021841f1;
        var6[9].unknown_0_ = gComboSpanishHitsOneExclamationSpriteSuffix_ov000_021841fa;
        var6[10].unknown_0_ = gComboSpanishHitsTwoExclamationsSpriteSuffix_ov000_021841ff;
        var6[11].unknown_0_ = gComboInvertedExclamationSpriteSuffix_ov000_02184204;
        var6[12].unknown_0_ = gComboTwoInvertedExclamationsSpriteSuffix_ov000_02184209;
        var9 = 0;
    }
    var11 = 13 - var9;

    for (var7 = 0; var7 < var11; var7++) {
        var6[var7].unknown_4_ = &arg0[var7];
    }

    for (var8 = 0; var8 < var11; var8++) {
        sprintf(var5, gComboSpriteFileNameFormat_ov000_0218420e, var6[var8].unknown_0_);
        unsigned int var12 = 0;
        const void* var13 = 0;
        GetFileInNarc(arg2, var5, &var13, &var12, 0);
        ((SPRSprite*)(var6[var8].unknown_4_))->LoadFromSPR((const void*)(var13), (SafeAllocator*)(arg1));
    }

    var6[0].unknown_4_->unknown_0_ = 0x3e;
    var6[1].unknown_4_->unknown_0_ = 0x3e;
    var6[2].unknown_4_->unknown_0_ = 0x3e;
}
