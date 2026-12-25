#include <globaldefs.h>

enum { Enum_ov025_021def30_30474 = 0x770a, Enum_ov025_021def30_21976 = 0x55d8, Enum_ov025_021def30_3756 = 0xeac, Enum_ov025_021def30_30476 = 0x770c };

// USA: AdvanceToNextBattleAction_ov025_021def30
extern "C" ARM void AdvanceToNextBattleAction_ov025_021def30(unsigned char* battleScene) {
    if (*(unsigned short*)(battleScene+Enum_ov025_021def30_30474) == 0) {
        *(int*)(battleScene+Enum_ov025_021def30_21976) += 1;
    }
    *(int*)(battleScene+Enum_ov025_021def30_3756) = 1;
    *(int*)(battleScene+Enum_ov025_021def30_30476) = 0;
}
