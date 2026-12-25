#include <globaldefs.h>

// USA: GetNextActionResultMessage_ov000_0215e9b8
extern "C" ARM void* GetNextActionResultMessage_ov000_0215e9b8(void* battle) {
	unsigned char messageCount = *((unsigned char*)battle + 0x8e03);
	if (messageCount >= 0xfc) {
		return 0;
	}
	return (char*)battle + 0x5480 + messageCount * 8;
}
