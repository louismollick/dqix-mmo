#include <globaldefs.h>

struct Struct_02093b54 {
#if defined(jpn)
    char unknown1_0_[11];
#else
    char unknown_0_[48];
#endif
};

struct Notice_02093ad8 {
    Struct_02093b54 name_0_;
#if defined(jpn)
    unsigned char unknown_b_;
#endif
    short noticeId_30_;
    signed char memberIndex_32_;
    unsigned char unknown_33_;
};

extern "C" void ResetNotice_02093980(char* noticeBytes);
extern "C" void CopyNotice_02093b54(Notice_02093ad8* destination, Notice_02093ad8* source);

// USA: MoveNotices_02093ad8
extern "C" ARM void MoveNotices_02093ad8(void* noticeQueue, Notice_02093ad8* source, Notice_02093ad8* destination, int count) {
    int destinationIndex;
    for (destinationIndex = 0; destinationIndex < 8; destinationIndex++) {
        ResetNotice_02093980((char*)(destination + destinationIndex));
    }
    int copyIndex;
    for (copyIndex = 0; copyIndex < count; copyIndex++) {
        CopyNotice_02093b54(destination + copyIndex, source + copyIndex);
    }
    int sourceIndex;
    for (sourceIndex = 0; sourceIndex < 8; sourceIndex++) {
        ResetNotice_02093980((char*)(source + sourceIndex));
    }
}
