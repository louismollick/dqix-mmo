#include <globaldefs.h>

struct Struct_02093b54 {
    char unknown_0_[48];
};
struct Notice_02093ad8 {
    Struct_02093b54 name_0_;
    short noticeId_30_;
    signed char memberIndex_32_;
    unsigned char unknown_33_;
};

struct NoticeQueue_02093a58 {
    Notice_02093ad8 notices_0_[8];
    Notice_02093ad8 heldNotices_1a0_[8];
    char unknown_340_[0x3cb - 0x340];
    signed char noticeCount_3cb_;
    signed char heldNoticeCount_3cc_;
    unsigned char flags_3cd_;
};

extern "C" void MoveNotices_02093ad8(void*, Notice_02093ad8* source, Notice_02093ad8* destination, int count);

extern "C" ARM void MoveHeldNoticesToQueue_02093a98(char* noticeQueueBytes) {
    NoticeQueue_02093a58* noticeQueue = reinterpret_cast<NoticeQueue_02093a58*>(noticeQueueBytes);
    MoveNotices_02093ad8(noticeQueue, noticeQueue->heldNotices_1a0_, noticeQueue->notices_0_, noticeQueue->heldNoticeCount_3cc_);
    noticeQueue->noticeCount_3cb_ = noticeQueue->heldNoticeCount_3cc_;
    noticeQueue->heldNoticeCount_3cc_ = 0;
    noticeQueue->flags_3cd_ &= ~4;
}
