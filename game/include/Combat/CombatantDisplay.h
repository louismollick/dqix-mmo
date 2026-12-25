#pragma once

struct Struct_020fdc60_2 {
    unsigned char unknown_0_[16];
    float y_10_;
};

extern "C" void DrawPartyMemberPanelStat_0201fdd0(Struct_020fdc60_2* panel, int panelIndex, int memberIndex,
                             int value, int maxValue, int numberX, int numberY,
                             int gaugeX, int gaugeY, int gaugeFillMetatileIndex, int gaugeBaseMetatileIndex,
                             unsigned int statIndex);
extern "C" void DrawPartyMemberPanelHP_0201fca0(Struct_020fdc60_2* panel, int panelIndex, int memberIndex);
extern "C" void DrawPartyMemberPanelMP_0201fd38(Struct_020fdc60_2* panel, int panelIndex, int memberIndex);

