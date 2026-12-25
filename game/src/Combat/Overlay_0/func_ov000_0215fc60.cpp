#include <globaldefs.h>

struct Struct_ov000_0215fc60 { char unknown_0_[0xfe]; unsigned short monsterId_fe_; };

// USA: GetUnwinnableBattleKind_ov000_0215fc60
extern "C" ARM int GetUnwinnableBattleKind_ov000_0215fc60(char* battle) {
    unsigned short monsterId = ((struct Struct_ov000_0215fc60*)(battle + 0x8100))->monsterId_fe_;
    if (monsterId == 0x320) return 1;
    if (monsterId == 0x321) return 2;
    return 0;
}
