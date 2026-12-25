#include <globaldefs.h>

extern "C" void CallExceptionFailureHandler_0200efb8();

// USA: DestroyArrayElements_0200ef44
extern "C" ARM void DestroyArrayElements_0200ef44(unsigned char* elements, unsigned int elementCount,
    unsigned int elementSize, void (*destructor)(void*))
{
    if (destructor) {
        unsigned char* element = elements + elementCount * elementSize;
        try {
            if (elementCount) {
                do {
                    element -= elementSize;
                    destructor(element);
                } while (--elementCount);
            }
        } catch (...) {
            CallExceptionFailureHandler_0200efb8();
        }
    }
}
