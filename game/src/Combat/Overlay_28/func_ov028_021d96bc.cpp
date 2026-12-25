#include <globaldefs.h>

extern "C" void func_ov028_021d9494(void* arg0);
extern "C" void func_ov028_021d9530(void* arg0, void* arg1);
extern "C" void func_ov028_021d9668(void* arg0);

struct Struct_020c93bc;
extern "C" void ZeroInitializeVCounterAlarm_020c93bc(struct Struct_020c93bc* alarm);
extern "C" void SetRepeatingVCounterAlarm_020c93d0(void*, int, int, void*, void*);

extern int gStaffRollPlayer_ov028_021d9b14;
extern int gStaffRollVCounterAlarm_ov028_021d9aec;

// USA: func_ov028_021d96bc
extern "C" ARM void func_ov028_021d96bc(void* arg0) {
    func_ov028_021d9494(&gStaffRollPlayer_ov028_021d9b14);
    func_ov028_021d9530(&gStaffRollPlayer_ov028_021d9b14, arg0);
    ZeroInitializeVCounterAlarm_020c93bc((struct Struct_020c93bc*)&gStaffRollVCounterAlarm_ov028_021d9aec);
    SetRepeatingVCounterAlarm_020c93d0(&gStaffRollVCounterAlarm_ov028_021d9aec, 0xd7, 0x1e, (void*)func_ov028_021d9668, &gStaffRollPlayer_ov028_021d9b14);
}
