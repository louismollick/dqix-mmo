#include <globaldefs.h>

#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;

extern "C" void* func_020d6c00();
extern "C" int func_02046708(GlobalFlags_02012de8* arg0, unsigned int arg1);

struct Struct_020fdc60_4 {
    unsigned char slideState_0_;
    unsigned char requestedState_1_;
    unsigned char flags_2_;
    unsigned char unknown_3_;
    unsigned short showTime_4_;
    char unknown_6_[0x14 - 6];
};

struct Struct_0201fc40 {
    unsigned char slideState_0_;
    unsigned char requestedState_1_;
    unsigned char flags_2_;
    unsigned char unknown_3_;
    unsigned short showTime_4_;
    char unknown_6_[0x14 - 6];
};

struct Struct_0201fbac {
    unsigned char slideState_0_;
    unsigned char requestedState_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    unsigned short showTime_4_;
    char unknown_6_[0x14 - 6];
};

struct Struct_020fdcb0_5 {
    char unknown_0_[0x1c];
    unsigned char hasStatsChanged_1c_;
    unsigned char hasLabelChanged_1d_;
};

struct Struct_02026f34 {
#if defined(jpn)
    char unknown1_0_[0x1a6];
#else
    char unknown_0_[0x1b2];
#endif
    unsigned short battleId_1b2_;
};

extern Struct_020fdc60_4 gPartyMemberPanels_020fdc60[4];
extern Struct_020fdcb0_5 gPartyStatsCache_020fdcb0[4];

extern "C" void ShowPartyMemberPanel_0201fbac(struct Struct_0201fbac* panel);
extern "C" void ShowPartyMemberPanelForTime_0201fc40(struct Struct_0201fc40* panel, int showTime);
extern "C" void UpdatePartyMemberPanelSlide_0201fa2c(Struct_020fdc60_4* panel, unsigned int deltaTime);
extern "C" void DrawPartyMemberPanelText_020200c0(int partyMemberIndex, void* metatile);

typedef void (*Type_02026f34)(Struct_020fdc60_4* obj, unsigned int arg, unsigned char id);

#if defined(jpn)
enum { Enum_02026f34_1880 = 0x6ac, Enum_02026f34_1884 = 0x6b0 };
#else
enum { Enum_02026f34_1880 = 0x758, Enum_02026f34_1884 = 0x75c };
#endif

// USA: UpdatePartyMemberPanels_02026f34
extern "C" ARM void UpdatePartyMemberPanels_02026f34(void* display) {
    unsigned char* subScreenDisplay = (unsigned char*)display;
    if (func_02046708((GlobalFlags_02012de8*)func_020d6c00(), 0x41)) return;

    GameState* gameState = GameState::GetInstance();
    unsigned int deltaTime = gameState->GetEffectiveDeltaTime();

    for (int i = 0; i < subScreenDisplay[Enum_02026f34_1884]; i++) {
        unsigned char* slotBase = subScreenDisplay + i;
        unsigned char partyMemberIndex = slotBase[Enum_02026f34_1880];
        Struct_020fdc60_4* panel;
        Struct_020fdcb0_5* stats;
        unsigned int memberBit = (unsigned char)(1 << partyMemberIndex);

        if (!(subScreenDisplay[0x55d] & memberBit)) continue;

        panel = (Struct_020fdc60_4*)((char*)gPartyMemberPanels_020fdc60 + i * 0x14);
        stats = (Struct_020fdcb0_5*)((char*)gPartyStatsCache_020fdcb0 + (partyMemberIndex << 5));
        void* partyMember = gameState->GetPartyMemberByIndex(partyMemberIndex);
        if (partyMember == NULL) continue;

        int showTime = 0;
        if (stats->hasStatsChanged_1c_) showTime = 0x7d0;

        if (stats->hasLabelChanged_1d_ || (subScreenDisplay[0x55e] & memberBit)) {
            DrawPartyMemberPanelText_020200c0((signed char)partyMemberIndex, (char*)subScreenDisplay + 0xe8 + partyMemberIndex * 0x28);
            subScreenDisplay[0x55e] &= ~memberBit;
        }

        if (gPartyMemberPanels_020fdc60[0].flags_2_ & 2) {
            ShowPartyMemberPanel_0201fbac((struct Struct_0201fbac*)panel);
        } else {
            if ((panel->flags_2_ & 1) && ((Struct_02026f34*)partyMember)->battleId_1b2_ == 0) {
                panel->flags_2_ &= ~1;
                panel->showTime_4_ = 0x7d0;
            } else if (((Struct_02026f34*)partyMember)->battleId_1b2_ != 0) {
                ShowPartyMemberPanel_0201fbac((struct Struct_0201fbac*)panel);
                panel->flags_2_ |= 1;
            } else if (showTime > 0 && (subScreenDisplay + partyMemberIndex)[0x558]) {
                ShowPartyMemberPanelForTime_0201fc40((struct Struct_0201fc40*)panel, showTime);
            }
        }
        ((Type_02026f34)UpdatePartyMemberPanelSlide_0201fa2c)(panel, deltaTime, partyMemberIndex);

        if (stats->hasStatsChanged_1c_) {
            (subScreenDisplay + partyMemberIndex)[0x558] = 1;
        }
        stats->hasLabelChanged_1d_ = 0;
        stats->hasStatsChanged_1c_ = 0;
    }
}
