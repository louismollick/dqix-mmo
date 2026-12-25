#pragma once

struct MessageWindow_02021b84;

extern "C" void UpdateMessageWindow_02065990(MessageWindow_02021b84* window, int tickCount);
extern "C" void func_02043040(MessageWindow_02021b84* arg0);
extern "C" void func_020430b0(MessageWindow_02021b84* arg0);

#if defined(jpn)
extern "C" int func_02069430(void* arg0, unsigned short arg1);
extern "C" int func_02069444(void* arg0, unsigned short arg1);
#else
extern "C" bool IsControlCode_02044494(void* window, void* text);
extern "C" int GetControlCodeParamCount_02044420(void* arg0, void* arg1);
#endif
