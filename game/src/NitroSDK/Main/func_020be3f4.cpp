#include <globaldefs.h>

unsigned int DisableIRQInterrupts();
unsigned int SetIRQInterruptState(int mask);
extern "C" void* SetCurrentSoundArchive_020bd42c(void* archive);
extern "C" int GetLoadedSoundFile_020bd8ac(unsigned int fileId);
extern "C" void SetLoadedSoundFile_020bd8d4(unsigned int fileId, int loadedAddress);

// USA: ForgetLoadedSoundFile_020be3f4
extern "C" ARM void ForgetLoadedSoundFile_020be3f4(int fileData, void* archive, unsigned int fileId) {
    if (archive == NULL) return;
    void* previousArchive;
    unsigned int priorState = DisableIRQInterrupts();
    previousArchive = SetCurrentSoundArchive_020bd42c(archive);
    int loadedAddress = GetLoadedSoundFile_020bd8ac(fileId);
    if (fileData == loadedAddress) {
        SetLoadedSoundFile_020bd8d4(fileId, 0);
    }
    SetCurrentSoundArchive_020bd42c(previousArchive);
    SetIRQInterruptState(priorState);
}
