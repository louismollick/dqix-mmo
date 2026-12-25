#include <globaldefs.h>

#if defined(jpn)
#define func_020c9bf0 func_020cb6bc
#endif

#define IME (*(volatile unsigned short*)0x04000208)
#define IF (*(volatile unsigned long*)0x04000214)
#define IE_TIMER0 0x8
#define IE_FIFO_RECV 0x40000
#define IE_CARD_IREQ 0x100000
#define IE_ALL 0x3fffff

#define VBLANK_COUNT (*(volatile unsigned long*)0x027ffc3c)
#define BOOT_TYPE (*(volatile unsigned short*)0x027ffc40)
#define BOOT_TYPE_MULTIBOOT 2

#define DISPCNT (*(volatile unsigned int*)0x04000000)
#define DISPCNTSUB (*(volatile unsigned int*)0x04001000)

#define PM_SUCCESS 0
#define PM_LCD_ALL 2
#define PM_BACKLIGHT_OFF 0
#define PM_LCD_POWER_ON 1
#define PM_LED_ON 1
#define PM_TRIGGER_CARD 0x8
#define PM_TRIGGER_CARTRIDGE 0x10

#define BACKLIGHT_RECOVER_TOP_ON 0x40
#define BACKLIGHT_RECOVER_BOTTOM_ON 0x80

#define RETRY_WAIT_CYCLES 0xa3a47
#define LCD_POWER_WAIT_CYCLES 0x360000

struct Struct_020cef0c;

struct Struct_021117ec_5
{
    unsigned short unknown_0_;
    unsigned long unknown_4_;
    unsigned long unknown_8_;
    volatile int hasWoken_c_;
    unsigned long unknown_10_;
    Struct_020cef0c* pWakeCallbacks_14_;
    Struct_020cef0c* pSleepCallbacks_18_;
};

extern Struct_021117ec_5 gPowerControl_021117ec;

static inline int inline_020ce89c()
{
    const unsigned short var0 = IME;
    IME = 0;
    return var0;
}

static inline int inline_020ce89c_2()
{
    const unsigned short var0 = IME;
    IME = 1;
    return var0;
}

static inline int inline_020ce89c_3(int arg0)
{
    const unsigned short var0 = IME;
    IME = arg0;
    return var0;
}

static inline unsigned long inline_020ce89c_4()
{
    return VBLANK_COUNT;
}

extern "C" void BusyWait_020c976c(unsigned long cycles);
extern "C" void func_020c9bf0();
extern "C" int func_020d135c();
extern "C" int func_020ceba8(int arg0, int arg1, int arg2, int arg3);
extern "C" void func_020cef0c(Struct_020cef0c* arg0);
int DisableIRQInterrupts();
int SetIRQInterruptState(int);
unsigned int DisableSpecificInterrupts(unsigned int mask);
unsigned int SetSpecificInterruptsEnabled(unsigned int mask);
int Is64BitTimerInitialized();
extern "C" int func_020cede0();
extern "C" unsigned long func_020ce810(int* arg0, int* arg1);
extern "C" unsigned long func_020ce6d0(int arg0, int arg1);
extern "C" unsigned long func_020ce614(int arg0);
extern "C" unsigned long func_020ce45c(int arg0, int arg1);
extern "C" unsigned long func_020ce7a4();

// USA: SleepUntilWoken_020ce89c
extern "C" ARM void SleepUntilWoken_020ce89c(int wakeCauses, int arg1, unsigned short arg2)
{
    int savedInterruptMaster;
    int savedInterruptState;
    unsigned int savedInterruptMask;
    int isHaltNeeded = false;
    int var4;
    int var5;
    unsigned long mainDisplayControl;
    unsigned long subDisplayControl;
    int isScreenPowerOn;

    func_020cef0c(gPowerControl_021117ec.pSleepCallbacks_18_);

    savedInterruptMaster = inline_020ce89c();
    savedInterruptState = DisableIRQInterrupts();
    savedInterruptMask = DisableSpecificInterrupts(IE_ALL);
    SetSpecificInterruptsEnabled(IE_FIFO_RECV | (Is64BitTimerInitialized() ? IE_TIMER0 : 0));
    SetIRQInterruptState(savedInterruptState);
    inline_020ce89c_2();

    if (wakeCauses & PM_TRIGGER_CARD)
    {
        if (BOOT_TYPE == BOOT_TYPE_MULTIBOOT)
            wakeCauses &= ~PM_TRIGGER_CARD;
    }
    if (wakeCauses & PM_TRIGGER_CARTRIDGE)
    {
        if (!func_020d135c())
            wakeCauses &= ~PM_TRIGGER_CARTRIDGE;
    }

    mainDisplayControl = DISPCNT;
    subDisplayControl = DISPCNTSUB;
    isScreenPowerOn = func_020cede0();
    if (func_020ce810(&var4, &var5) != PM_SUCCESS)
        do
            BusyWait_020c976c(RETRY_WAIT_CYCLES);
        while (func_020ce810(&var4, &var5) != PM_SUCCESS);
    if (func_020ce6d0(PM_LCD_ALL, PM_BACKLIGHT_OFF) != PM_SUCCESS)
        do
            BusyWait_020c976c(RETRY_WAIT_CYCLES);
        while (func_020ce6d0(PM_LCD_ALL, PM_BACKLIGHT_OFF) != PM_SUCCESS);

    {
        volatile unsigned long vblankCount = inline_020ce89c_4();
        while (vblankCount == inline_020ce89c_4())
        {
        }
        vblankCount = inline_020ce89c_4();
        DISPCNT = DISPCNT & ~0x30000;
        DISPCNTSUB = DISPCNTSUB & ~0x10000;
        while (vblankCount == inline_020ce89c_4())
        {
        }
        vblankCount = inline_020ce89c_4();
        while (vblankCount == inline_020ce89c_4())
        {
        }
    }

    gPowerControl_021117ec.hasWoken_c_ = false;
    func_020ce45c(
        (unsigned short)(wakeCauses | (var4 ? BACKLIGHT_RECOVER_TOP_ON : 0) | (var5 ? BACKLIGHT_RECOVER_BOTTOM_ON : 0)),
        (unsigned short)(arg1 | arg2));
    if (!gPowerControl_021117ec.hasWoken_c_)
        do
            func_020c9bf0();
        while (!gPowerControl_021117ec.hasWoken_c_);

    if ((wakeCauses & PM_TRIGGER_CARD) && (IF & IE_CARD_IREQ))
        isHaltNeeded = true;

    if (!isHaltNeeded)
    {
        if (isScreenPowerOn == PM_LCD_POWER_ON)
        {
            while (func_020ceba8(PM_LCD_POWER_ON, PM_LED_ON, true, true) != true)
            {
            }
        }
        else
        {
            if (func_020ce614(PM_LED_ON) != PM_SUCCESS)
                do
                    BusyWait_020c976c(RETRY_WAIT_CYCLES);
                while (func_020ce614(PM_LED_ON) != PM_SUCCESS);
        }
        DISPCNT = mainDisplayControl;
        DISPCNTSUB = subDisplayControl;
    }

    BusyWait_020c976c(LCD_POWER_WAIT_CYCLES);

    DisableIRQInterrupts();
    SetSpecificInterruptsEnabled(savedInterruptMask);
    SetIRQInterruptState(savedInterruptState);
    inline_020ce89c_3(savedInterruptMaster);

    if (isHaltNeeded)
        func_020ce7a4();

    func_020cef0c(gPowerControl_021117ec.pWakeCallbacks_14_);
}
