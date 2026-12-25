#include <globaldefs.h>

// USA: LearnSpell_02083b60
extern "C" ARM void LearnSpell_02083b60(unsigned char* memberData, int spellId) {
    unsigned char* learnedSpells = memberData + 0x910;
    learnedSpells[spellId / 8] |= 1 << (spellId % 8);
}
