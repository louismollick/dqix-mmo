#define R(j,u) (u)
#include <globaldefs.h>


extern "C" int func_02053c6c(unsigned char* arg0);

// USA: ApplySkillPointAllocation_ov013_02184c8c
extern "C" ARM void ApplySkillPointAllocation_ov013_02184c8c(unsigned char* allocationWindows, unsigned char* member) {
    if (member == 0 || *(unsigned char*)(allocationWindows + R(0x5ec,0x664)) == 0) return;

    unsigned char* memberData = (unsigned char*)func_02053c6c(member);
    *(unsigned short*)(memberData + 0x564) = *(int*)(allocationWindows + R(0x5f4,0x66c));

    for (int row = 0; row < 5; row++) {
        unsigned char* skillBase = allocationWindows + row;
        unsigned char skill = skillBase[R(0x631,0x6a9)];
        int newSkillPoints = *(int*)(allocationWindows + R(0x5fc,0x674) + row * 4) + *(int*)(allocationWindows + R(0x610,0x688) + row * 4);
        *(unsigned char*)(memberData + skill + 0x464) = (unsigned char)newSkillPoints;
    }
}
