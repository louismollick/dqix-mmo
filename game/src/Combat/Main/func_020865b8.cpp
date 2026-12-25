#include <globaldefs.h>

struct Struct_0201099c_17 {
    char unknown_0_[0x111];
    unsigned char learnedSpells_111_[0x1000];
};

// USA: LearnPattyMemberSpell_020865b8
extern "C" ARM void LearnPattyMemberSpell_020865b8(struct Struct_0201099c_17* pattyMember, int spellId) {
    pattyMember->learnedSpells_111_[spellId / 8] |= 1 << (spellId % 8);
}
