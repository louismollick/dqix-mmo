#pragma once

struct Struct_020fdc60 {
    unsigned char slideState_0_;
    unsigned char requestedState_1_;
    unsigned char flags_2_;
    unsigned char unknown_3_;
    unsigned short showTime_4_;
    unsigned char unknown_6_[0xe];
};

extern "C" void HidePartyMemberPanel_0201fbe0(Struct_020fdc60 *panel, int isForced);

extern Struct_020fdc60 gPartyMemberPanels_020fdc60[4];
