#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

struct Struct_ov017_021b06b0_3 {
    char unknown_0_[0xa]; unsigned char step_a_; char unknown_b_;
    signed char joiningPlayerIndex_c_; char unknown_d_[0x25 - 0xd]; unsigned char sendStep_25_;
#if defined(jpn)
    char unknown_26_[0x218 - 0x26]; void* pWorldState_288_;
#else
    char unknown1_26_[0x288 - 0x26]; void* pWorldState_288_;
#endif
};
#if defined(jpn)
struct Struct_ov031_0224e1d0 { char unknown_0_[0x27c4]; short shipFeatureId_2784_; short shipZoneId_2786_; unsigned char isShipAtSea_2788_; };
#else
struct Struct_ov031_0224e1d0 { char unknown_0_[0x2784]; short shipFeatureId_2784_; short shipZoneId_2786_; unsigned char isShipAtSea_2788_; };
#endif
struct Struct_ov017_021b06b0_2 { unsigned short zoneId_0_; Vector3fix16 position_2_; };
extern "C" Struct_ov031_0224e1d0* GetZone3D_02012fe4();
extern "C" void* func_0202ae24();
extern "C" void SendDayTimer_ov017_021cdaa0();
extern "C" void SendGrottoInfo_ov017_021cf730(int, int);
extern "C" void func_ov017_021cfc74(unsigned char);
extern "C" void func_ov017_021d2184(unsigned char);
extern "C" Struct_ov017_021b06b0_2* GetPitfallZoneIdAndPosition_020120a0(char*, unsigned int);
extern "C" void SendPitfallEvent_ov017_021d360c(int, unsigned char, unsigned short, Vector3fix16);
extern "C" void QueueShipPositionPacket_ov017_021d1a18(int, int, int, int);
extern "C" int AreAllOutgoingPacketsSent_0205e488(void*);
extern "C" void func_ov017_021cdc24(unsigned char, unsigned int);
extern "C" void func_ov017_021d22d4(unsigned char, unsigned short, void*);
struct Struct_ov017_021b06b0 { unsigned int sendOffset_0_; char unknown_4_[0x18 - 0x4]; };

inline Struct_ov017_021b06b0& inline_ov017_021b06b0() {
    static Struct_ov017_021b06b0 s;
    return s;
}

// USA: SendWorldStateToJoiningPlayer_ov017_021b06b0
extern "C" ARM unsigned char SendWorldStateToJoiningPlayer_ov017_021b06b0(Struct_ov017_021b06b0_3* joinTask) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov031_0224e1d0* zone = GetZone3D_02012fe4();
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    void* packetQueue = func_0202ae24();
    if (joinTask->sendStep_25_ == 0) {
        SendDayTimer_ov017_021cdaa0();
        SendGrottoInfo_ov017_021cf730(joinTask->joiningPlayerIndex_c_, 1);
        func_ov017_021cfc74(grotto->unknown_0[3]);
        func_ov017_021d2184(joinTask->joiningPlayerIndex_c_);
        for (int i = 0; i < 4; ++i) {
            Struct_ov017_021b06b0_2* zoneIdAndPosition = GetPitfallZoneIdAndPosition_020120a0((char*)gameState, i);
            if (zoneIdAndPosition) SendPitfallEvent_ov017_021d360c(0, i, zoneIdAndPosition->zoneId_0_, zoneIdAndPosition->position_2_);
        }
        if (zone->isShipAtSea_2788_) QueueShipPositionPacket_ov017_021d1a18(1, -1, 1, 0);
        else QueueShipPositionPacket_ov017_021d1a18(zone->shipZoneId_2786_, zone->shipFeatureId_2784_, 0, 0);
        joinTask->sendStep_25_ = 1;
    } else if (joinTask->sendStep_25_ == 1) {
        if (AreAllOutgoingPacketsSent_0205e488(packetQueue)) {
            inline_ov017_021b06b0().sendOffset_0_ = 0;
            joinTask->sendStep_25_ = 2;
        }
    } else if (joinTask->sendStep_25_ == 2) {
        unsigned int flagOffset = inline_ov017_021b06b0().sendOffset_0_;
        for (int i = 0; i < 48; ++i) {
            func_ov017_021cdc24(joinTask->joiningPlayerIndex_c_, flagOffset);
            inline_ov017_021b06b0().sendOffset_0_ += 14;
            flagOffset = inline_ov017_021b06b0().sendOffset_0_;
            if (flagOffset >= 253) break;
        }
        joinTask->sendStep_25_ = 3;
    } else if (joinTask->sendStep_25_ == 3) {
        if (AreAllOutgoingPacketsSent_0205e488(packetQueue)) {
            if (inline_ov017_021b06b0().sendOffset_0_ >= 253) {
                inline_ov017_021b06b0().sendOffset_0_ = 0;
                joinTask->sendStep_25_ = 4;
            } else joinTask->sendStep_25_ = 2;
        }
    } else if (joinTask->sendStep_25_ == 4) {
        unsigned int worldStateOffset = inline_ov017_021b06b0().sendOffset_0_;
        for (int i = 0; i < 48; ++i) {
            func_ov017_021d22d4(joinTask->joiningPlayerIndex_c_, worldStateOffset, joinTask->pWorldState_288_);
            inline_ov017_021b06b0().sendOffset_0_ += 14;
            worldStateOffset = inline_ov017_021b06b0().sendOffset_0_;
            if (worldStateOffset >= 736) break;
        }
        joinTask->sendStep_25_ = 5;
    } else if (joinTask->sendStep_25_ == 5) {
        if (AreAllOutgoingPacketsSent_0205e488(packetQueue)) {
            if (inline_ov017_021b06b0().sendOffset_0_ >= 736) return 11;
            joinTask->sendStep_25_ = 4;
        }
    }
    return joinTask->step_a_;
}
