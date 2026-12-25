#if defined(jpn)
enum { Enum_020120f0_29950 = 0x72be };
#else
enum { Enum_020120f0_29950 = 0x74fe };
#endif

#include <globaldefs.h>
#include "Util/Random.h"

extern "C" int GetCurrentTime_020cf1a8(int time);
extern "C" void GetMACAddress_020c99ac(void* macAddress);
unsigned long long GetCurrentTimestamp(void);
extern "C" unsigned long long _u32_div_f(unsigned int arg0, unsigned int arg1);
extern char gPlayerIdRandomName_020ef0ca;

// USA: GeneratePlayerId_020120f0
extern "C" ARM void GeneratePlayerId_020120f0(unsigned char* gameState) {
    struct Random random;
    CreateRandom(&random, &gPlayerIdRandomName_020ef0ca, 0);

    int time[3];
    GetCurrentTime_020cf1a8((int)time);

    unsigned char macAddress[6];
    GetMACAddress_020c99ac(macAddress);

    unsigned long long seeds[6];
    seeds[0] = (unsigned int)time[0];
    seeds[1] = (unsigned int)time[1];
    seeds[2] = (unsigned int)time[2];

    seeds[3] = (unsigned int)_u32_div_f((unsigned int)GetCurrentTimestamp() << 6, 0x82ea);
    seeds[4] = (unsigned int)_u32_div_f((unsigned int)GetCurrentTimestamp() * 0xfa00, 0x82ea);

    int macValue = (macAddress[5] << 24) | (macAddress[4] << 16) | (macAddress[3] << 8) | macAddress[2];
    seeds[5] = (long long)macValue;

    int i;
    for (i = 0; i < 6; i++) {
        SeedRandom(&random, seeds[i]);
        *(gameState + i + Enum_020120f0_29950) = (unsigned char)NextRandom(&random);
    }
}
