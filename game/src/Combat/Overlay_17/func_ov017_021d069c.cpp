#include <globaldefs.h>

extern "C" int GetZone3D_02012fe4(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SendHostSyncOrRequest_ov017_021d0490(int recipientIndex);
extern "C" void SendPartyPositions_ov017_021c3e18(int isMoveInstant);
struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" void func_ov017_021bd2f0(void* arg0, void* arg1);

struct Struct_ov017_021d069c {
    unsigned char unknown_0_[4];
    unsigned char storyChapter_4_;
    unsigned char storyStep_5_;
    unsigned char storySubStep_6_;
    unsigned char recipientIndex_7_0_ : 2;
    unsigned char unknown_7_2_ : 1;
    unsigned char hostSyncType_7_3_ : 2;
    unsigned char unknown_7_5_ : 1;
    unsigned char unknown_7_6_ : 2;
    unsigned short hostZoneId_8_;
    unsigned short alternateZoneId_a_;
    unsigned short eventOrBattleId_c_;
    unsigned short doneFlagOffsetOrBattleZoneId_e_;
    unsigned short eventZoneId_10_;
    unsigned short hostSyncEventId_12_;
};

struct Struct_ov017_021d069c_2 {
    unsigned char hostSyncType_0_;
    unsigned char storyChapter_1_;
    unsigned char storyStep_2_;
    unsigned char storySubStep_3_;
    unsigned short hostZoneId_4_;
    unsigned short alternateZoneId_6_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    unsigned short eventOrBattleId_a_;
    unsigned short doneFlagOffsetOrBattleZoneId_c_;
    unsigned short eventZoneId_e_;
    unsigned short hostSyncEventId_10_;
};

// USA: func_ov017_021d069c
extern "C" ARM void func_ov017_021d069c(int arg0, struct Struct_ov017_021d069c* arg1, int arg2, unsigned char* arg3, struct LocalWireless_0202c1a4* arg4) {
#if defined(jpn)
 enum {Enum_ov017_021d069c_1844=0x524};
#else
 enum {Enum_ov017_021d069c_1844=0x734};
#endif
    GetZone3D_02012fe4();
    unsigned char* var0 = *(unsigned char**)((char*)arg3 + 0x3000 + Enum_ov017_021d069c_1844);
    if (IsNotLocalWirelessGuest_0202c508(arg4)) {
        SendHostSyncOrRequest_ov017_021d0490(arg0);
        SendPartyPositions_ov017_021c3e18(1);
        return;
    }
    if (arg0 != 0) {
        return;
    }
    if (GetOwnProtagonistObjectIndex_0202c1a4(arg4) != arg1->recipientIndex_7_0_) {
        return;
    }

    struct Struct_ov017_021d069c_2 var1;
    unsigned char var2 = arg1->hostSyncType_7_3_;
    var1.hostSyncType_0_ = var2;
    var1.storyChapter_1_ = arg1->storyChapter_4_;
    var1.storyStep_2_ = arg1->storyStep_5_;
    var1.storySubStep_3_ = arg1->storySubStep_6_;
    var1.hostZoneId_4_ = arg1->hostZoneId_8_;
    var1.alternateZoneId_6_ = arg1->alternateZoneId_a_;
    var1.unknown_8_ = arg1->unknown_7_5_;

    var2 = var2 & 0xff;
    if (var2 == 0) {
        var1.eventOrBattleId_a_ = (unsigned short)*(short*)((char*)arg1 + 0xc);
        var1.doneFlagOffsetOrBattleZoneId_c_ = arg1->doneFlagOffsetOrBattleZoneId_e_;
    } else if (var2 == 1) {
        var1.eventOrBattleId_a_ = arg1->eventOrBattleId_c_;
        var1.doneFlagOffsetOrBattleZoneId_c_ = arg1->doneFlagOffsetOrBattleZoneId_e_;
        var1.eventZoneId_e_ = arg1->eventZoneId_10_;
        var1.hostSyncEventId_10_ = arg1->hostSyncEventId_12_;
    }

    func_ov017_021bd2f0(var0, &var1);
}
