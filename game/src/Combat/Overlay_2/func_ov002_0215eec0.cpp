#include <globaldefs.h>

extern "C" void* __clear(void* arg0, int arg1);
extern "C" void GetActionDescription_020dd040(int actionId, char* buffer);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void func_02046608(int arg0, int arg1, void* arg2, int arg3, int arg4, int arg5, unsigned char arg6);

struct Struct_ov002_0215eec0 {
    unsigned int actionId_0_0_ : 12;
    unsigned int unknown_1_4_ : 20;
};

// USA: BuildActionDescriptionWindowText_ov002_0215eec0
#if defined(jpn)
extern "C" ARM void BuildActionDescriptionWindowText_ov002_0215eec0(unsigned char* menu, char* buffer) {
    if (buffer) {
        *(short*)(menu + 0x1a00 + 0xee) = -1;

        int cursorIndex = *(short*)(menu + 0x1a00 + 0xc2);
        if (cursorIndex >= 0 && cursorIndex < 0x20) {
            void* actionData = *(void**)(menu + cursorIndex * 4 + 0x22d0);
            struct Struct_ov002_0215eec0* actionIdField = (struct Struct_ov002_0215eec0*)((char*)actionData + 4);
            *(short*)(menu + 0x1a00 + 0xee) = actionIdField->actionId_0_0_;
        }

        GetActionDescription_020dd040(*(short*)(menu + 0x1a00 + 0xee), buffer);
    }
}
#else
extern "C" ARM void BuildActionDescriptionWindowText_ov002_0215eec0(unsigned char* menu, int buffer) {
    char description[0x100];

    if (buffer) {
        *(short*)(menu + 0x1c00 + 0x26) = -1;

        int cursorIndex = *(short*)(menu + 0x1b00 + 0xfa);
        if (cursorIndex >= 0 && cursorIndex < 0x20) {
            void* actionData = *(void**)(menu + cursorIndex * 4 + 0x24a0);
            struct Struct_ov002_0215eec0* actionIdField = (struct Struct_ov002_0215eec0*)((char*)actionData + 4);
            *(short*)(menu + 0x1c00 + 0x26) = actionIdField->actionId_0_0_;
        }

        __clear(description, 0x100);
        GetActionDescription_020dd040(*(short*)(menu + 0x1c00 + 0x26), description);

        int messageWindow = GetMessageWindow_020421a0();
        func_02046608(messageWindow, 0xc, description, buffer, 0x74, 0, 0);
    }
}
#endif
