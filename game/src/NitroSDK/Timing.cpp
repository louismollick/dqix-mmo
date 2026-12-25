#include "NitroSDK/Timing.h"
#include "NitroSDK/Interrupts.h"
#include "NitroSDK/DTCM.h"
#include <globaldefs.h>
#include <asmhacks.h>






extern "C"
{
    // something like abort() (never returns)
    void func_020c9be0();
}

void MarkAlarmInitializationFlagBit(int bit)
{
    data_02111634 |= (1 << bit);
}

int Is64BitTimerInitialized()
{
    return data_02111638.isInitialized;
}

/** Nothing to set: the idle context looks at the first alarm (host/os.cpp). */
void MarkNextAlarmToSound(Alarm*) {}

void InitializeActiveAlarmList()
{
    if (data_02111648.isInitialized)
        return;

    data_02111648.isInitialized = true;
    MarkAlarmInitializationFlagBit(1);
    data_02111648.pFirstAlarm = NULL;
    data_02111648.pLastAlarm = NULL;
    DisableSpecificInterrupts(IRQ_MASK_TIMER_1_OVERFLOW);
}

int IsAlarmListInitialized()
{
    return data_02111648.isInitialized;
}

void ZeroInitializeAlarm(Alarm* alarm)
{
    alarm->completionProc = NULL;
    alarm->unknown_8 = 0;
}

void RegisterAlarm(Alarm* alarm, uint64_t ringTime)
{
    if (alarm->alarmIntervalLength != 0)
    {
        uint64_t now = GetCurrentTimestamp();
        ringTime = alarm->alarmIntervalResidue;
        if (alarm->alarmIntervalResidue < now)
        {
            uint64_t blockCount = (now - alarm->alarmIntervalResidue) / alarm->alarmIntervalLength;
            ringTime = alarm->alarmIntervalResidue + alarm->alarmIntervalLength * (blockCount + 1);
        }
    }
    alarm->alarmTime = ringTime;

    Alarm* loopAlarm = data_02111648.pFirstAlarm;
    if (loopAlarm != NULL)
    {
        do
        {
            if ((int64_t)(ringTime - loopAlarm->alarmTime) < 0)
            {
                alarm->pPrev = loopAlarm->pPrev;
                loopAlarm->pPrev = alarm;
                alarm->pNext = loopAlarm;

                if (alarm->pPrev != NULL)
                {
                    alarm->pPrev->pNext = alarm;
                }
                else
                {
                    data_02111648.pFirstAlarm = alarm;
                    MarkNextAlarmToSound(alarm);
                }
                return;
            }
            loopAlarm = loopAlarm->pNext;
        } while (loopAlarm != NULL);
    }

    // If we get here, this alarm is to go at the end of the list
    alarm->pNext = NULL;
    Alarm* prevAlarm = data_02111648.pLastAlarm;
    data_02111648.pLastAlarm = alarm;
    alarm->pPrev = prevAlarm;
    if (prevAlarm != NULL)
    {
        prevAlarm->pNext = alarm;
    }
    else
    {
        data_02111648.pLastAlarm = alarm;
        data_02111648.pFirstAlarm = alarm;
        MarkNextAlarmToSound(alarm);
    }
}

void SetTimeout(Alarm* alarm, uint64_t numTicks,
    Alarm::PFNCompletion callback, ProcessorContext** ppContext)
{
    if (alarm == NULL || alarm->completionProc != NULL)
        func_020c9be0();

    int priorState = DisableIRQInterrupts();
    alarm->alarmIntervalLength = 0;
    alarm->completionProc = callback;
    alarm->ppContext = ppContext;

    uint64_t now = GetCurrentTimestamp();
    RegisterAlarm(alarm, numTicks + now);
    SetIRQInterruptState(priorState);
}

void SetInterval(Alarm *alarm, uint64_t residue, uint64_t interval,
    Alarm::PFNCompletion callback, ProcessorContext **ppContext)
{
    if (alarm == NULL || alarm->completionProc != NULL)
        func_020c9be0();

    int priorState = DisableIRQInterrupts();
    alarm->alarmIntervalLength = interval;
    alarm->alarmIntervalResidue = residue;
    alarm->completionProc = callback;
    alarm->ppContext = ppContext;

    RegisterAlarm(alarm, 0);
    SetIRQInterruptState(priorState);
}

void CancelAlarm(Alarm *alarm)
{
    int priorState = DisableIRQInterrupts();

    if (alarm->completionProc == NULL)
    {
        SetIRQInterruptState(priorState);
        return;
    }

    Alarm* nextAlarm = alarm->pNext;
    if (nextAlarm == NULL)
        data_02111648.pLastAlarm = alarm->pPrev;
    else
        nextAlarm->pPrev = alarm->pPrev;

    if (alarm->pPrev != NULL)
        alarm->pPrev->pNext = nextAlarm;
    else // this is the first alarm
    {
        data_02111648.pFirstAlarm = nextAlarm;
        if (nextAlarm != NULL)
            MarkNextAlarmToSound(nextAlarm);
    }

    alarm->completionProc = NULL;
    alarm->alarmIntervalLength = 0;
    SetIRQInterruptState(priorState);
}

void Timer1OverflowInterruptRoutine(int)
{
    HandleTimer1Overflow();
}

void HandleTimer1Overflow()
{
    DTCM_DATA_INTERRUPTS_FIRED |= IRQ_MASK_TIMER_1_OVERFLOW;
    uint64_t now = GetCurrentTimestamp();

    Alarm* firstAlarm = data_02111648.pFirstAlarm;
    if (firstAlarm == NULL)
        return;

    if (now < firstAlarm->alarmTime)
    {
        MarkNextAlarmToSound(firstAlarm);
    }
    else
    {
        Alarm* next = firstAlarm->pNext;
        data_02111648.pFirstAlarm = next;
        if (next == NULL)
            data_02111648.pLastAlarm = NULL;
        else
            next->pPrev = NULL;

        Alarm::PFNCompletion callback = firstAlarm->completionProc;
        if (firstAlarm->alarmIntervalLength == 0)
            firstAlarm->completionProc = NULL;
        if (callback != NULL)
            callback(firstAlarm->ppContext);
        
        if (firstAlarm->alarmIntervalLength != 0)
        {
            firstAlarm->completionProc = callback; // why is this necessary?
            RegisterAlarm(firstAlarm, 0);
        }

        if (data_02111648.pFirstAlarm != NULL)
            MarkNextAlarmToSound(data_02111648.pFirstAlarm);
    }
}