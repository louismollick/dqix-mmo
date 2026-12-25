#include <globaldefs.h>
#include "NitroSDK/Interrupts.h"
#include "NitroSDK/Memory.h"

typedef void (*Type_020d42e0)(void* arg);

struct Struct_020d424c_2
{
    void* unknown_0_;
    void* unknown_4_;
    unsigned long* unknown_8_;
    unsigned long* unknown_c_;
    unsigned long* unknown_10_;
    unsigned short unknown_14_;
    unsigned short unknown_16_;
    Type_020d42e0 unknown_18_[0x2c];
    Type_020d42e0 unknown_c8_;
    Type_020d42e0 receiveCallbacks_cc_[16];
    void* receiveCallbackData_10c_[16];
    unsigned long unknown_14c_;
    unsigned short unknown_150_;
};

struct Struct_02114330
{
    unsigned short commandId_0_;
    unsigned short result_2_;
    unsigned short eventType_4_;
    unsigned short receiverIndex_6_;
    void* pReceiveBuffer_8_;
    void* pPacket_c_;
    unsigned short packetSize_10_;
    unsigned short remoteConsoleIndex_12_;
    unsigned char macAddress_14_[6];
    unsigned short sequenceNumber_1a_;
    void* pCallbackData_1c_;
    unsigned short localConsoleIndex_20_;
    unsigned short connectedMask_22_;
    unsigned char unknown_24_[24];
    unsigned short unknown_3c_;
    unsigned short unknown_3e_;
    unsigned short unknown_40_;
    unsigned short unknown_42_;
};

extern "C" void GetMACAddress_020c99ac(void* macAddress);
extern "C" int CheckWirelessDriverStarted_020d41e8();
extern "C" Struct_020d424c_2* GetWirelessDriver_020d41d8();
extern "C" unsigned short func_020d46fc();
extern "C" unsigned short GetLocalConsoleIndex_020d46cc();

// USA: SetWirelessReceiveCallback_020d4770
extern "C" ARM int SetWirelessReceiveCallback_020d4770(unsigned short receiverIndex, Type_020d42e0 callback, void* callbackData)
{
    int result;
    int priorState;
    Struct_02114330 notice;
    if (callback != NULL)
    {
        VectorizedMemset(&notice, 0, sizeof(Struct_02114330));
        notice.commandId_0_ = 0x82;
        notice.result_2_ = 0;
        notice.eventType_4_ = 25;
        notice.receiverIndex_6_ = receiverIndex;
        notice.pReceiveBuffer_8_ = NULL;
        notice.pPacket_c_ = NULL;
        notice.packetSize_10_ = 0;
        notice.sequenceNumber_1a_ = 0xffff;
        notice.pCallbackData_1c_ = callbackData;
        notice.remoteConsoleIndex_12_ = 0;
        GetMACAddress_020c99ac(notice.macAddress_14_);
    }
    priorState = DisableIRQInterrupts();
    result = CheckWirelessDriverStarted_020d41e8();
    if (result != 0)
    {
        SetIRQInterruptState(priorState);
        return result;
    }
    {
        Struct_020d424c_2* const wirelessDriver = GetWirelessDriver_020d41d8();
        wirelessDriver->receiveCallbacks_cc_[receiverIndex] = callback;
        wirelessDriver->receiveCallbackData_10c_[receiverIndex] = callbackData;
    }
    if (callback != NULL)
    {
        notice.connectedMask_22_ = func_020d46fc();
        notice.localConsoleIndex_20_ = GetLocalConsoleIndex_020d46cc();
        callback(&notice);
    }
    SetIRQInterruptState(priorState);
    return 0;
}
