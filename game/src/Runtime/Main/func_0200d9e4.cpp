#include <globaldefs.h>

// USA: ReadUnsignedVariableLengthInt_0200d9e4
extern "C" ARM void* ReadUnsignedVariableLengthInt_0200d9e4(void* encodedValue, int* decodedValue) {
    unsigned char* encodedValueBytes = (unsigned char*)encodedValue;
    unsigned int firstByte = encodedValueBytes[0];
    switch (firstByte & 1) {
    case 0:
        *decodedValue = firstByte >> 1;
        return encodedValueBytes + 1;
    default:
        unsigned int secondByte = encodedValueBytes[1];
        switch (firstByte & 2) {
        case 0:
            *decodedValue = secondByte | ((firstByte >> 2) << 8);
            return encodedValueBytes + 2;
        default:
            unsigned int thirdByte = encodedValueBytes[2];
            switch (firstByte & 4) {
            case 0:
                *decodedValue = thirdByte | (((firstByte >> 3) << 16) | (secondByte << 8));
                return encodedValueBytes + 3;
            default:
                unsigned int fourthByte = encodedValueBytes[3];
                *decodedValue = fourthByte | (((firstByte >> 3) << 24) | (secondByte << 16) | (thirdByte << 8));
                return encodedValueBytes + 4;
            }
        }
    }
}
