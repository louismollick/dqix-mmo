#include <globaldefs.h>

extern "C" int GetSkillStrengthBonus_02085fb4(unsigned char* memberData);
extern "C" int GetSkillAgilityBonus_02086020(unsigned char* memberData);
extern "C" int GetSkillResilienceBonus_0208608c(unsigned char* memberData);
extern "C" int GetSkillDeftnessBonus_020860f8(unsigned char* memberData);
extern "C" int GetSkillCharmBonus_02086164(unsigned char* memberData);
extern "C" int GetSkillMagicalMendingBonus_020861d0(unsigned char* memberData);
extern "C" int GetSkillMagicalMightBonus_0208623c(unsigned char* memberData);
extern "C" int GetSkillMaxHPBonus_020862a8(unsigned char* memberData);
extern "C" int GetSkillMaxMPBonus_02086314(unsigned char* memberData);
extern "C" unsigned int func_02084e4c(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3);

struct Struct_02084a64 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int : 2;
};

struct Struct_02084a64_2 {
    struct Struct_02084a64 strengthAgilityAndResilience_0_;
    struct Struct_02084a64 deftnessCharmAndMagicalMending_4_;
    struct Struct_02084a64 magicalMightMaxHPAndMaxMP_8_;
};

#if defined(jpn)
enum { Enum_02084a64_0 = 0x98 };
#else
enum { Enum_02084a64_0 = 0 };
#endif

// USA: ApplySeed_02084a64
extern "C" ARM int ApplySeed_02084a64(unsigned char* memberData, int actionId) {
    int vocation = *(int*)(memberData + 0x950 - Enum_02084a64_0);
    struct Struct_02084a64_2* seedBonus = (struct Struct_02084a64_2*)(memberData + 0x850 - Enum_02084a64_0) + vocation;
    unsigned int gain = 0;
    int isNotSeed = 0;

    switch (actionId) {
    case 421: {
        int strengthSkillBonus = GetSkillStrengthBonus_02085fb4(memberData);
        int strengthTotal = strengthSkillBonus + ((struct Struct_02084a64*)(memberData + 0x91c - Enum_02084a64_0))->unknown_0_0_ + seedBonus->strengthAgilityAndResilience_0_.unknown_0_0_;
        unsigned int strengthGain = func_02084e4c((unsigned int)memberData, strengthTotal, 2, 999);
        seedBonus->strengthAgilityAndResilience_0_.unknown_0_0_ += strengthGain;
        gain = strengthGain;
        break;
    }
    case 423: {
        int agilitySkillBonus = GetSkillAgilityBonus_02086020(memberData);
        int agilityTotal = agilitySkillBonus + ((struct Struct_02084a64*)(memberData + 0x91c - Enum_02084a64_0))->unknown_1_2_ + seedBonus->strengthAgilityAndResilience_0_.unknown_1_2_;
        unsigned int agilityGain = func_02084e4c((unsigned int)memberData, agilityTotal, 2, 999);
        seedBonus->strengthAgilityAndResilience_0_.unknown_1_2_ += agilityGain;
        gain = agilityGain;
        break;
    }
    case 424: {
        int resilienceSkillBonus = GetSkillResilienceBonus_0208608c(memberData);
        int resilienceTotal = resilienceSkillBonus + ((struct Struct_02084a64*)(memberData + 0x91c - Enum_02084a64_0))->unknown_2_4_ + seedBonus->strengthAgilityAndResilience_0_.unknown_2_4_;
        unsigned int resilienceGain = func_02084e4c((unsigned int)memberData, resilienceTotal, 2, 999);
        seedBonus->strengthAgilityAndResilience_0_.unknown_2_4_ += resilienceGain;
        gain = resilienceGain;
        break;
    }
    case 422: {
        int deftnessSkillBonus = GetSkillDeftnessBonus_020860f8(memberData);
        int deftnessTotal = deftnessSkillBonus + ((struct Struct_02084a64*)(memberData + 0x920 - Enum_02084a64_0))->unknown_0_0_ + seedBonus->deftnessCharmAndMagicalMending_4_.unknown_0_0_;
        unsigned int deftnessGain = func_02084e4c((unsigned int)memberData, deftnessTotal, 2, 999);
        seedBonus->deftnessCharmAndMagicalMending_4_.unknown_0_0_ += deftnessGain;
        gain = deftnessGain;
        break;
    }
    case 428: {
        int charmSkillBonus = GetSkillCharmBonus_02086164(memberData);
        int charmTotal = charmSkillBonus + ((struct Struct_02084a64*)(memberData + 0x920 - Enum_02084a64_0))->unknown_1_2_ + seedBonus->deftnessCharmAndMagicalMending_4_.unknown_1_2_;
        unsigned int charmGain = func_02084e4c((unsigned int)memberData, charmTotal, 2, 999);
        seedBonus->deftnessCharmAndMagicalMending_4_.unknown_1_2_ += charmGain;
        gain = charmGain;
        break;
    }
    case 426: {
        int magicalMendingSkillBonus = GetSkillMagicalMendingBonus_020861d0(memberData);
        int magicalMendingTotal = magicalMendingSkillBonus + ((struct Struct_02084a64*)(memberData + 0x920 - Enum_02084a64_0))->unknown_2_4_ + seedBonus->deftnessCharmAndMagicalMending_4_.unknown_2_4_;
        unsigned int magicalMendingGain = func_02084e4c((unsigned int)memberData, magicalMendingTotal, 2, 999);
        seedBonus->deftnessCharmAndMagicalMending_4_.unknown_2_4_ += magicalMendingGain;
        gain = magicalMendingGain;
        break;
    }
    case 425: {
        int magicalMightSkillBonus = GetSkillMagicalMightBonus_0208623c(memberData);
        int magicalMightTotal = magicalMightSkillBonus + ((struct Struct_02084a64*)(memberData + 0x924 - Enum_02084a64_0))->unknown_0_0_ + seedBonus->magicalMightMaxHPAndMaxMP_8_.unknown_0_0_;
        unsigned int magicalMightGain = func_02084e4c((unsigned int)memberData, magicalMightTotal, 2, 999);
        seedBonus->magicalMightMaxHPAndMaxMP_8_.unknown_0_0_ += magicalMightGain;
        gain = magicalMightGain;
        break;
    }
    case 262: {
        int maxHPSkillBonus = GetSkillMaxHPBonus_020862a8(memberData);
        int maxHPTotal = maxHPSkillBonus + ((struct Struct_02084a64*)(memberData + 0x924 - Enum_02084a64_0))->unknown_1_2_ + seedBonus->magicalMightMaxHPAndMaxMP_8_.unknown_1_2_;
        unsigned int maxHPGain = func_02084e4c((unsigned int)memberData, maxHPTotal, 3, 999);
        seedBonus->magicalMightMaxHPAndMaxMP_8_.unknown_1_2_ += maxHPGain;
        gain = maxHPGain;
        break;
    }
    case 263: {
        int maxMPSkillBonus = GetSkillMaxMPBonus_02086314(memberData);
        int maxMPTotal = maxMPSkillBonus + ((struct Struct_02084a64*)(memberData + 0x924 - Enum_02084a64_0))->unknown_2_4_ + seedBonus->magicalMightMaxHPAndMaxMP_8_.unknown_2_4_;
        unsigned int maxMPGain = func_02084e4c((unsigned int)memberData, maxMPTotal, 3, 999);
        seedBonus->magicalMightMaxHPAndMaxMP_8_.unknown_2_4_ += maxMPGain;
        gain = maxMPGain;
        break;
    }
    case 427: {
        unsigned short skillPoints = *(unsigned short*)(memberData + 0x564);
        unsigned int skillPointGain = func_02084e4c((unsigned int)memberData, skillPoints, 2, 2600);
        unsigned short addedSkillPoints = (unsigned short)skillPointGain;
        *(unsigned short*)(memberData + 0x564) = *(unsigned short*)(memberData + 0x564) + addedSkillPoints;
        gain = skillPointGain;
        break;
    }
    default:
        isNotSeed = 1;
        break;
    }

    return isNotSeed ? -1 : (int)gain;
}
