#if defined(jpn)
#define R(j,u) (j)
#define func_ov013_021864f0 func_ov013_02187820
#define func_ov013_0218678c func_ov013_02187ab8
#define func_ov013_0218683c func_ov013_02187b68
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#pragma opt_arithtransformation off

extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" int GetVocationSkill_020dd11c(unsigned int vocation, unsigned int index);

// USA: SetSkillPointAllocationMember_ov013_02184b4c
extern "C" ARM void SetSkillPointAllocationMember_ov013_02184b4c(void* allocationWindows, void* member) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    unsigned char* memberBytes = (unsigned char*)member;
    unsigned char* memberData;
    unsigned short remainingSkillPoints;
    int vocation;
    int row;

    if (member == 0) return;

    memberData = (unsigned char*)func_02053c6c(memberBytes);
    *(void**)(allocationWindowsBytes + R(0x62c,0x6a4)) = *(void**)(memberBytes + 0x134);

    remainingSkillPoints = *(unsigned short*)(memberData + 0x564);
    *(int*)(allocationWindowsBytes + R(0x5f4,0x66c)) = remainingSkillPoints;
    *(int*)(allocationWindowsBytes + R(0x5f0,0x668)) = remainingSkillPoints;

    vocation = *(int*)(memberData + R(0x8b8,0x950));
    {
        unsigned int vocationIndex = vocation & 0xff;
        allocationWindowsBytes[R(0x630,0x6a8)] = (unsigned char)vocation;
        *(int*)(allocationWindowsBytes + R(0x638,0x6b0)) = *(unsigned short*)(memberData + 0x16c + vocationIndex * 2);
    }
    {
        unsigned char* revocationCountBase = memberData + allocationWindowsBytes[R(0x630,0x6a8)];
        *(int*)(allocationWindowsBytes + R(0x640,0x6b8)) = revocationCountBase[0x186];
    }

    *(unsigned short*)(allocationWindowsBytes + R(0x648,0x6c0)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x134) + 0x30);
    *(unsigned short*)(allocationWindowsBytes + R(0x64c,0x6c4)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x134) + 0x32);
    *(unsigned short*)(allocationWindowsBytes + R(0x64e,0x6c6)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x134) + 0x34);
    *(unsigned short*)(allocationWindowsBytes + R(0x650,0x6c8)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x134) + 0x36);
    *(unsigned short*)(allocationWindowsBytes + R(0x652,0x6ca)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x134) + 0x38);

    if (allocationWindowsBytes[R(0x5cc,0x640)] != 0) {
        *(unsigned short*)(allocationWindowsBytes + R(0x646,0x6be)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x138));
        *(unsigned short*)(allocationWindowsBytes + R(0x64a,0x6c2)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x138) + 2);
    } else {
        *(unsigned short*)(allocationWindowsBytes + R(0x646,0x6be)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x130) + 4);
        *(unsigned short*)(allocationWindowsBytes + R(0x64a,0x6c2)) = *(unsigned short*)(*(unsigned char**)(memberBytes + 0x130) + 6);
    }

    if (*(int*)(allocationWindowsBytes + R(0x640,0x6b8)) != 0) allocationWindowsBytes[R(0x63c,0x6b4)] = 1;
    *(int*)(allocationWindowsBytes + R(0x5f8,0x670)) = 0x64;

    for (row = 0; row < 5; row++) {
        (allocationWindowsBytes + row)[R(0x631,0x6a9)] = (unsigned char)GetVocationSkill_020dd11c(allocationWindowsBytes[R(0x630,0x6a8)], (unsigned char)row);
        (allocationWindowsBytes + row)[R(0x624,0x69c)] = 0;
        {
            unsigned char skill = (allocationWindowsBytes + row)[R(0x631,0x6a9)];
            unsigned char* skillPointsBase = memberData + skill;
            *(int*)(allocationWindowsBytes + R(0x5fc,0x674) + row * 4) = skillPointsBase[0x464];
        }
    }
}
