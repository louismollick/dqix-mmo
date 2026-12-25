#include <globaldefs.h>

extern "C" unsigned int func_02003418(void* arg0, void* arg1, const char* arg2, void* arg3);
extern "C" void func_02003c3c(void*, void*, void*);

struct Struct_02003c80 {
    char* pBuffer_0_;
    unsigned int bufferSize_4_;
    int writtenLength_8_;
};

// USA: FormatArgumentListToBuffer_02003c80
extern "C" ARM unsigned int FormatArgumentListToBuffer_02003c80(char* buffer, unsigned int bufferSize, const char* format, void* formatArgs) {
    struct Struct_02003c80 bufferWriter;
    bufferWriter.pBuffer_0_ = buffer;
    bufferWriter.bufferSize_4_ = bufferSize;
    bufferWriter.writtenLength_8_ = 0;
    unsigned int formattedLength = func_02003418((void*)func_02003c3c, &bufferWriter, format, formatArgs);
    if (buffer == 0) {
        return formattedLength;
    }
    if (formattedLength < bufferSize) {
        buffer[formattedLength] = 0;
        return formattedLength;
    }
    if (bufferSize != 0) {
        *(buffer + bufferSize - 1) = 0;
    }
    return formattedLength;
}
