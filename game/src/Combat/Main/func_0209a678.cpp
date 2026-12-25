#include <globaldefs.h>

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" void LearnSkillEntry_02083acc(unsigned char* memberData, int skillEntryId);

struct Struct_0209a678 {
#if defined(jpn)
    unsigned short unknown_0_0_ : 12;
    unsigned short unknown_1_4_ : 4;
#else
    unsigned short unknown1_0_0_ : 11;
    unsigned short unknown_1_3_ : 5;
#endif
    union {
        unsigned int unknown_0_0_ : 5;
        unsigned int unknown_0_;
    } unknown_4_;
    unsigned int unknown_8_;
};

struct Struct_0209a678_2 {
    unsigned char unknown_0_[0x464];
    unsigned char skillPoints_464_[0x20];
};

// USA: LearnNewSkillEntries_0209a678
extern "C" ARM int LearnNewSkillEntries_0209a678(char* skillTable, void* partyMember, unsigned short* outLearnedSkillEntryIds) {
    unsigned char* memberData = (unsigned char*)func_02053c6c((unsigned char*)partyMember);
    int firstEntryIndex = 0;
    int learnedCount = 0;
    int i;
    int j;
    for (i = 0; i < 0x1a; i++) {
        unsigned char skillPoints = ((Struct_0209a678_2*)memberData)->skillPoints_464_[(*(Struct_0209a678**)skillTable)[firstEntryIndex].unknown_4_.unknown_0_0_];
        int reachedEntryCount = 0;
        for (;;) {
            unsigned int requiredSkillPoints = ((*(Struct_0209a678**)skillTable)[firstEntryIndex + reachedEntryCount].unknown_4_.unknown_0_ << 20) >> 25;
            if (requiredSkillPoints >= skillPoints) {
                if (skillPoints == requiredSkillPoints) {
                    reachedEntryCount++;
                }
                break;
            }
            reachedEntryCount++;
        }
        int endEntryIndex = firstEntryIndex + reachedEntryCount;
        for (j = firstEntryIndex; j < endEntryIndex; j++) {
#if defined(jpn)
            Struct_0209a678* var9 = &(*(Struct_0209a678**)skillTable)[j];
            unsigned int var10 = var9->unknown_4_.unknown_0_;
            unsigned int var11 = (var10 << 15) >> 27;
            if (var11 != 0 &&
                ((Struct_0209a678_2*)memberData)->skillPoints_464_[var11] < ((var10 << 8) >> 25)) {
                continue;
            }
            unsigned short skillEntryId = var9->unknown_0_0_;
#else
            unsigned short skillEntryId = (*(Struct_0209a678**)skillTable)[j].unknown1_0_0_;
#endif
            if (HasLearnedSkillEntry_02083b00(memberData, skillEntryId) == 0) {
                LearnSkillEntry_02083acc(memberData, skillEntryId);
                outLearnedSkillEntryIds[learnedCount] = skillEntryId;
                learnedCount++;
            }
        }
        firstEntryIndex += 0xb;
    }
    return learnedCount;
}
