#include <globaldefs.h>

struct SpellTable_0209a9dc_2;
struct SpellEntry_0209a9dc_3 { unsigned short spellId_0_; unsigned short actionId_2_; };

extern "C" struct SpellEntry_0209a9dc_3* FindSpellEntry_0209a9dc(struct SpellTable_0209a9dc_2* table, int spellId);

// USA: GetSpellActionIds_0209acdc
extern "C" ARM int GetSpellActionIds_0209acdc(struct SpellTable_0209a9dc_2* spellTable, unsigned char* spellIds, unsigned int spellCount, unsigned short* outActionIds) {
    unsigned int i;
    int actionCount = 0;
    for (i = 0; i < spellCount; i++) {
        struct SpellEntry_0209a9dc_3* spellEntry = FindSpellEntry_0209a9dc(spellTable, spellIds[i]);
        if (spellEntry != NULL) {
            outActionIds[actionCount] = spellEntry->actionId_2_;
            actionCount++;
        }
    }
    return actionCount;
}
