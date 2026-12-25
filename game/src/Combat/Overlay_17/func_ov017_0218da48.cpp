#include <globaldefs.h>

int fix32cos(int);
int fix32sin(int);
extern "C" int func_ov017_0218db14(void* arg0, int* arg1, int arg2, int arg3, unsigned char arg4);

// USA: ScaleLeaderSpeedByInputDirection_ov017_0218da48
extern "C" ARM int ScaleLeaderSpeedByInputDirection_ov017_0218da48(void* gameResources, int angle, int speedScale, int dotThreshold, unsigned char isInputIgnored) {
	int direction[3];
	int cosine = fix32cos(angle);
	int sine = fix32sin(angle);
	direction[0] = sine;
	direction[1] = 0;
	direction[2] = cosine;
	return func_ov017_0218db14(gameResources, direction, speedScale, dotThreshold, isInputIgnored);
}
