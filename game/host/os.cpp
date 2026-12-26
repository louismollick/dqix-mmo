// Interrupts, contexts and time, without a DS.
#include "host.h"
#include "NitroSDK/DTCM.h"
#include "NitroSDK/BiosData.h"

#define I_BIT 0x80
#define F_BIT 0x40
#define REGISTER(type, address) (*(volatile type*)(address))
#define VBLANK_COUNT REGISTER(unsigned int, 0x027ffc3c)

HostState gHost;

// ---- the processor's interrupt switches

static int setInterruptState(int mask, int to)
{
    int old = gHost.interruptState;
    gHost.interruptState = (old & ~mask) | to;
    if (gHost.pendingReplies != 0) DeliverReplies();
    return old & mask;
}
int EnableIRQInterrupts() { return setInterruptState(I_BIT, 0); }
int DisableIRQInterrupts() { return setInterruptState(I_BIT, I_BIT); }
int SetIRQInterruptState(int to) { return setInterruptState(I_BIT, to); }
int DisableIRQAndFIQInterrupts() { return setInterruptState(I_BIT | F_BIT, I_BIT | F_BIT); }
int SetIRQAndFIQInterruptState(int to) { return setInterruptState(I_BIT | F_BIT, to); }
int GetIRQInterruptState() { return gHost.interruptState & I_BIT; }
int GetProcessorMode() { return gHost.processorMode; }

// ---- interrupts

/** Runs a handler as the DS's dispatcher did, then switches to the contexts it woke. */
static void interrupt(void (*handler)())
{
    int state = gHost.interruptState, mode = gHost.processorMode;
    gHost.interruptState |= I_BIT;
    gHost.processorMode = 0x12;
    if (handler != NULL) handler();
    gHost.processorMode = mode;

    BlockedContextList& waiting = GetInterruptDataBlockedContextList();
    if (waiting.first != NULL)
    {
        for (ProcessorContext *c = waiting.first, *next; c != NULL; c = next)
        {
            next = c->pNextBlocked;
            c->blockState = CONTEXT_STATE_READY;
            c->containerBlockedQueue = NULL;
            c->pPrevBlocked = c->pNextBlocked = NULL;
        }
        waiting.first = waiting.last = NULL;
        gContextScheduler_02111304.unknown_0 = 1;
    }
    if (gContextScheduler_02111304.unknown_0 != 0)
    {
        gContextScheduler_02111304.unknown_0 = 0;
        SwitchContext();
    }
    gHost.interruptState = state;
}

static bool takes(unsigned int irq) { return (REGISTER(unsigned int, 0x04000210) & irq) != 0 && REGISTER(unsigned short, 0x04000208) != 0; }

static void passAlarms()
{
    while (data_02111648.pFirstAlarm != NULL && data_02111648.pFirstAlarm->alarmTime <= gHost.clock >> 6 &&
        !(gHost.interruptState & I_BIT) && gHost.processorMode != 0x12)
        interrupt(HandleTimer1Overflow);
}

void PassTime(unsigned int cycles)
{
    gHost.clock += cycles;
    if (gHost.pendingReplies != 0) DeliverReplies();
    if (data_02111648.isInitialized) passAlarms();
}

/** The answers come as interrupts, so only when the game takes those, and not inside another. */
void DeliverReplies()
{
    while (gHost.pendingReplies != 0 && !(gHost.interruptState & I_BIT) && gHost.processorMode != 0x12 && takes(IRQ_MASK_FIFO_RECEIVE_NOT_EMPTY))
        interrupt(HandleCommandReceivedFromArm7);
}

// The only scanline callbacks are after the picture, in this order.
// Keep them in the game's memory so a restored game resumes its uploads.
struct LineAlarm
{
    void (*run)(void*);
    void* userdata;
};
static LineAlarm* lineAlarms[3];

extern "C" void func_020c949c(LineAlarm* alarm)
{
    for (LineAlarm*& each : lineAlarms)
        if (each == alarm) each = NULL;
}
extern "C" void ZeroInitializeVCounterAlarm_020c93bc(LineAlarm* alarm) { func_020c949c(alarm); }

extern "C" void SetRepeatingVCounterAlarm_020c93d0(LineAlarm* alarm, int line, int, void (*run)(void*), void* userdata)
{
    *alarm = { run, userdata };
    switch (line)
    {
        case 192: lineAlarms[0] = alarm; break; // staged textures and dialogue
        case 215: lineAlarms[1] = alarm; break; // staff roll
        case 225: lineAlarms[2] = alarm; break; // loading indicator
        default: host_halt(7);
    }
    EnableSpecificInterrupts(IRQ_MASK_LCD_VCOUNTER_MATCH);
}

static void runLineAlarms()
{
    for (LineAlarm* alarm : lineAlarms)
        if (alarm) alarm->run(alarm->userdata);
}

/**
 * "Wait for an interrupt": the idle context runs this whenever every other
 * one waits. Time jumps to the next alarm or frame.
 */
extern "C" void WaitForInterrupt_020c9bf0(void)
{
    int state = gHost.interruptState;
    gHost.interruptState &= ~I_BIT;
    Alarm* alarm = data_02111648.pFirstAlarm;
    if (alarm != NULL && alarm->alarmTime << 6 <= gHost.nextVBlank)
    {
        if (gHost.clock < alarm->alarmTime << 6) gHost.clock = alarm->alarmTime << 6;
        interrupt(HandleTimer1Overflow);
    }
    else
    {
        CaptureGuestProgress();
        host_frame();
        if (gHost.clock < gHost.nextVBlank) gHost.clock = gHost.nextVBlank;
        gHost.nextVBlank += CYCLES_PER_FRAME;
        VBLANK_COUNT = VBLANK_COUNT + 1;
        ReadInput();
        UpdateParty();
        if (takes(IRQ_MASK_LCD_VBLANK)) interrupt(gDTCMData_027e0000.interruptProcTable[0]);
        if (takes(IRQ_MASK_LCD_VCOUNTER_MATCH)) interrupt(runLineAlarms);
    }
    gHost.interruptState = state;
}

/** The SDK's "never return" after a failed check. */
extern "C" void func_020c9be0(void) { host_halt(1); }
extern "C" void func_020c98f0(int parameter) { host_halt(0x100 | parameter); }
extern "C" void Halt(void) { PassTime(1000); }

extern "C" void WaitByLoop(int count) { PassTime(count * 4); }
extern "C" void BusyWait_020c976c(unsigned int cycles) { PassTime(cycles); }

// ---- contexts

/**
 * The end of SwitchContext: each context has its own stack outside the DS's
 * memory, which the server keeps while another runs.
 */
extern "C" void EnterContext(ProcessorContext* from, ProcessorContext* to)
{
    from->programStatusRegister = gHost.interruptState | 0x1f;
    gHost.interruptState = to->programStatusRegister & (I_BIT | F_BIT);
    from->resumeAddress = 0;
    host_switch(from, to, to->resumeAddress != 0);
}

void InitializeContextRegisters(ProcessorContext* context, unsigned int startAddress, unsigned int stackBottom)
{
    __builtin_memset(context, 0, 0x48);
    context->programStatusRegister = 0x1f;
    context->resumeAddress = startAddress; // 0 once it has run
    context->supervisorStackPointer = stackBottom;
    context->userModeRegisters[13] = stackBottom - 0x40;
}

extern "C" void StartGame();

/** Where a context starts: the server calls this on the context's new stack. */
extern "C" __attribute__((export_name("run_context"))) void RunContext(ProcessorContext* context)
{
    if (context == &data_021113d4) StartGame();
    else
    {
        typedef void (*Start)(unsigned int);
        ((Start)context->resumeAddress)(context->userModeRegisters[0]);
        ContextExecutionReturnProc();
    }
    host_halt(2);
}

// ---- time

void Initialize64BitTimer()
{
    data_02111638.isInitialized = true;
    MarkAlarmInitializationFlagBit(0);
}

/** Looking at the clock takes a moment, so a loop that waits for a time ends. */
uint64_t GetCurrentTimestamp()
{
    gHost.clock += 64;
    return gHost.clock >> 6;
}
unsigned short GetMain16BitTimerCounter() { return GetCurrentTimestamp(); }

// ---- lock owners: 0x40 to 0x7f, a bit each

int GenerateLockOwnerID()
{
    unsigned int* free = (unsigned int*)0x027fffb0;
    int word = free[0] != 0 ? 0 : 1;
    if (free[word] == 0) return -3;
    int bit = __builtin_clz(free[word]);
    free[word] &= ~(0x80000000u >> bit);
    return (word ? 0x60 : 0x40) + bit;
}
void ReleaseLockOwnerID(unsigned short id)
{
    ((unsigned int*)0x027fffb0)[id >= 0x60] |= 0x80000000u >> (id & 31);
}

// ---- arrays of objects

typedef void (*Destructor)(void*);
extern "C" void func_0200ee38(char* first, char* end, unsigned int size, Destructor destroy)
{
    while (end > first) destroy(end -= size);
}
extern "C" void* __cxa_vec_ctor(void* array, unsigned int count, unsigned int size, Destructor construct, Destructor)
{
    if (construct)
        for (unsigned int i = 0; i < count; i++) construct((char*)array + i * size);
    return array;
}
extern "C" void DestroyArrayElements_0200ef44(char* array, unsigned int count, unsigned int size, Destructor destroy)
{
    if (destroy) func_0200ee38(array, array + count * size, size, destroy);
}
extern "C" void __cxa_pure_virtual() { host_halt(3); }
extern "C" int __cxa_atexit(void (*)(void*), void*, void*) { return 0; }

// Each instance owns its entire lifetime. Exit must stop only this game.
extern "C" { void* __dso_handle; }
extern "C" __attribute__((noreturn)) void ExitProgram_0200159c(int code) {
    host_halt(0x200 | (code & 255));
}

// The three standard streams use the ARM debugger console. There is no debugger
// attached here. Report an I/O error with zero bytes transferred. In particular,
// a buffered FlushStream must be able to call the writer and handle its error.
extern "C" int func_0200d8cc(int, void*, unsigned int* count)
{
    *count = 0;
    return -1;
}
extern "C" int func_0200d91c(int, const void*, unsigned int* count)
{
    *count = 0;
    return -1;
}
extern "C" int func_0200d950() { return 0; } // close has no resources to release
