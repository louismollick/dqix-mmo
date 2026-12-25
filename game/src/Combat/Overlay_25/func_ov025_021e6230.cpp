#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e6230_12 = 0x4 };
#else
enum { Enum_ov025_021e6230_12 = 0xc };
#endif

extern "C" int QueueResultDisplays_ov025_021e2f54(void*, int, int);

struct Struct_ov025_021ef988_19 {
    char unknown_0_[Enum_ov025_021e6230_12];
    char* pBACTState_c_;
};
extern struct Struct_ov025_021ef988_19 data_ov025_021ef988;

// USA: RunBACTQueueResultDisplaysCommand_ov025_021e6230
extern "C" ARM int RunBACTQueueResultDisplaysCommand_ov025_021e6230(void* command, int action, int arg2, int battle) {
    (void)command;
    (void)arg2;
    QueueResultDisplays_ov025_021e2f54(data_ov025_021ef988.pBACTState_c_ + 0x540, action, battle);
    return 1;
}
