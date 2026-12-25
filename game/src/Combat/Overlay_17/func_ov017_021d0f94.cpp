#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021d0f94_1788 = 0x4ec, Enum_ov017_021d0f94_2880 = 0x920, Enum_ov017_021d0f94_2016 = 0x768 };
#else
enum { Enum_ov017_021d0f94_1788 = 0x6fc, Enum_ov017_021d0f94_2880 = 0xb40, Enum_ov017_021d0f94_2016 = 0x7e0 };
#endif

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
extern "C" int func_ov003_0217f278(int* arg0);

extern "C" void ReceiveGuestRecord_ov003_02171fe8(void* tagMode, void* senderIndex, void* recordChunk, int chunkSize, unsigned char chunkOffset);

struct Struct_ov017_021d0f94 {
    unsigned char unknown_0_[0x4];
    unsigned char unknown_4_;
    unsigned char unknown_5_;
    unsigned char unknown_6_0_ : 7;
    unsigned char unknown_7_;
};

// USA: func_ov017_021d0f94
extern "C" ARM void func_ov017_021d0f94(void* arg0, struct Struct_ov017_021d0f94* arg1, int arg2, char* arg3, struct LocalWireless_0202c1a4* arg4) {
    signed char var0 = GetOwnProtagonistObjectIndex_0202c1a4(arg4);
    if (arg1->unknown_4_ != var0) return;

    struct QueueNode_02015438** var1 = *(struct QueueNode_02015438***)(arg3 + 0x3000 + Enum_ov017_021d0f94_1788);
    if (GetQueueHeadType_02046b24(var1) != 0x2a) return;

    int* var2 = *(int**)(arg3 + 0x3000 + Enum_ov017_021d0f94_2880);
    int var3 = func_ov003_0217f278(var2);
    if (var3 == 0) return;

    ReceiveGuestRecord_ov003_02171fe8((char*)var3 + Enum_ov017_021d0f94_2016, arg0, &arg1->unknown_7_, arg1->unknown_6_0_, arg1->unknown_5_);
}
