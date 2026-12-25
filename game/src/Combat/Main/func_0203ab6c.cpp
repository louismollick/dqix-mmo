#include <globaldefs.h>

extern "C" void* SetCurrentSoundArchive_020bd42c(void*);
extern "C" int func_020bdcc4(void*, int, int);

// USA: LoadSequenceDependencies_0203ab6c
extern "C" ARM int LoadSequenceDependencies_0203ab6c(void* manager, void* sequenceIndex) {
    char* managerBytes = (char*)manager;
    if (*(void**)managerBytes == NULL) return 0;
    SetCurrentSoundArchive_020bd42c(managerBytes + 0x4);
    func_020bdcc4(sequenceIndex, 6, *(int*)managerBytes);
    return 1;
}
