#include <globaldefs.h>

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int AddElapsedPlayTime_020ac4f8(int isMultiplayerTimeIncluded);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" void QueueNotice_02094030(int* noticeQueue, short noticeId, short arg2, signed char memberIndex);
extern "C" void SendBattleRecords_ov017_021d1118(int recipientIndex, int sectionMask, int isForStoredRecords, int arg3);

struct Struct_ov017_021d1078 {
    char unknown_0_[4];
    unsigned char unknown_4_0_ : 7;
    unsigned char unknown_4_7_ : 1;
    unsigned char unknown_5_;
};

// USA: func_ov017_021d1078
extern "C" ARM void func_ov017_021d1078(int arg0, Struct_ov017_021d1078* arg1, void* arg2, void* arg3, void* arg4) {
    signed char var0 = GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)arg4);
    if (!arg1->unknown_4_7_) {
        if (var0 != arg1->unknown_4_0_) return;
        AddElapsedPlayTime_020ac4f8(IsLocalWirelessOn_0202b7d8((int*)arg4) != 0);
        SendBattleRecords_ov017_021d1118(arg0, 0xff, 0, 0);
        QueueNotice_02094030(GetNoticeQueue_020936f8(), 0x4e20, -1, arg0);
        return;
    }
    unsigned char var1 = 1;
    if (arg1->unknown_5_ == 1) var1 |= 4;
    SendBattleRecords_ov017_021d1118(arg0, var1, 1, arg1->unknown_5_);
}
