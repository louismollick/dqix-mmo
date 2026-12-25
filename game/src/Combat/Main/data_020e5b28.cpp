#include <globaldefs.h>

#pragma define_section initcode ".init" RX

extern "C" void __register_global_object(void* arg0, void* arg1, void* arg2);
extern "C" void* ConstructLocalWireless_0202c794(void* wireless);
extern "C" ARM void* func_0202c7a8(void* arg0);
extern "C" ARM void* ConstructLocalWirelessPacketQueue_0202c7bc(void* packetQueue);
extern "C" ARM void* func_0202c814(void* arg0);

extern int gLocalWireless_020fefec;
extern int data_020fefe0;
extern int gLocalWirelessPacketQueue_02100044;
extern int data_020fefd4;

// USA: func_020e5b28
extern "C" __declspec(initcode) ARM void __sinit_020e5b28(void) {
    ConstructLocalWireless_0202c794(&gLocalWireless_020fefec);
    __register_global_object(&gLocalWireless_020fefec, (void*)func_0202c7a8, &data_020fefe0);
    ConstructLocalWirelessPacketQueue_0202c7bc(&gLocalWirelessPacketQueue_02100044);
    __register_global_object(&gLocalWirelessPacketQueue_02100044, (void*)func_0202c814, &data_020fefd4);
}
