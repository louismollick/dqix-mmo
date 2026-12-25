#include <globaldefs.h>
#include <NitroSDK/BGBases.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Interrupts.h"
#include "NitroSDK/Timing.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/Filesystem/FileAccessor.h"
#include "NitroSDK/Filesystem/LowNitroHandle.h"

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif


extern "C" int func_020d1fb0(int arg0, int arg1);
extern "C" void func_020d2038(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9);
extern "C" int func_020d1f70(int arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" int func_020d1ee4(int arg0, int arg1, int arg2, int arg3);
extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);
extern "C" void ClearSoundHandle_020bc078(int* handle);
extern "C" void RestoreInitialSoundHeapState_0203aa44(void* manager);
extern "C" void LoadSequence_0203aaf8(void* manager, int sequenceIndex, int heapState);
extern "C" void SetVBlankInterruptEnabled_020c3864(int isEnabled);
extern "C" void MapVRAMBanksToLCDC(int banks);
extern "C" void func_020ca458(int arg0, void* arg1, unsigned int arg2);
extern "C" void DisableLCDCMappedVRAMBanks(void);
extern "C" void SetMainDisplayAndBGMode_020c391c(int displayMode, int bgMode, int isBG03D);
extern "C" void LoadToSubOAM(const void* p, unsigned int off, unsigned int n);
extern "C" void ReleaseSubBGVRAMBanks(void);
extern "C" void ReleaseSubObjVRAMBanks(void);
extern "C" void MapVRAMBanksToSubObj(int banks);
extern "C" void MapVRAMBanksToSubBG(int banks);
extern "C" void SetSubBGMode_020c3984(unsigned int bgMode);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" unsigned int GetFreeMemoryStart_020c8534(int regionIndex);
extern "C" unsigned int GetFreeMemoryEnd_020c8520(int regionIndex);
extern "C" unsigned int GetMovieITCMSize_ov016_0218fc78(void);
extern "C" unsigned int GetMovieDTCMSize_ov016_0218fc84(void);
extern "C" void func_ov016_0218fc8c(unsigned int arg0, unsigned int arg1);
extern "C" void func_ov016_0218fcac(unsigned int arg0, unsigned int arg1);
extern "C" void* CreateMovieDecoder_ov016_0218e558(void* machine, int pictureBufferCount);
extern "C" unsigned int GetMovieFrameCount_ov016_0218e690(void* decoder);
extern "C" unsigned int func_ov016_0218e6a8(void* arg0);
extern "C" unsigned int GetMovieFrameRate_ov016_0218e678(void* decoder);
extern "C" unsigned int func_ov016_0218e660(void* arg0);
extern "C" unsigned int func_ov016_0218e750(void* arg0);
extern "C" int func_ov016_0218e6c0(void* arg0);
extern "C" void func_ov016_0218e6e4(void* arg0);
extern "C" int func_ov016_0218e708(void* arg0, void* arg1, int arg2, int arg3);
extern "C" int SkipMovieFrame_ov016_0218e72c(void* decoder);
extern "C" void DeleteMovieDecoder_ov016_0218e640(void* decoder);
extern "C" int func_ov016_0218e768(void* arg0, void* arg1);
extern "C" void DrawMovieSubtitle_ov016_0218e240(unsigned short* backBuffer, char* text, unsigned short color, int x, int y, unsigned char isCentered, int isOutlined, int visibleCharacterCount);
extern "C" void HandleVBlankInterrupt_02012bd8(void);
extern "C" void func_020d1f0c(int arg0, int arg1, int arg2, int arg3);
extern "C" void func_020d1fd0(int arg0, int arg1);
extern "C" void SendSoundCommands_020d24c4(int flags);
extern "C" void func_020c9778(int arg0, int arg1);
extern "C" void UpdateSound_020bbd9c(void);
extern "C" int SleepUntilWoken_020ce89c(int wakeCauses, int arg1, int arg2);
extern "C" int func_020c7dcc(void);
extern "C" void PlayStream_0203ad14(void*, int, void*, int);
extern "C" void PlaySequence_0203aba8(void* manager, int sequenceIndex, void* handle);
extern "C" void func_0203ae4c(void* arg0, int arg1, void* arg2);
extern "C" void StopStream_0203ad88(void* manager, void* handle, int fadeDuration);
extern "C" void StopSequence_0203ac10(void* manager, void* handle, int fadeDuration);

struct Struct_020e58dc_2 { int visibleCharacterCount_0_; int isSubScreen_4_; int unknown_8_; int unknown_c_; int text_10_; };
struct Struct_020e58dc { Struct_020e58dc_2* unknown_0_; int unknown_4_; int unknown_8_; };
extern "C" Struct_020e58dc_2* func_020e58dc(Struct_020e58dc* arg0, int arg1);

struct Struct_ov016_0218d2f4 {
	int skipMode_0_;
#if !defined(jpn)
	int subtitles_4_;
#endif
};

struct Struct_ov016_0218d2f4_2 {
	char unknown_0_[0x10];
#if defined(jpn)
	short unknown_10_;
#else
	unsigned char unknown_10_;
	char unknown_11_;
	short musicIndex_12_;
#endif
	unsigned int musicDelayMs_14_;
};

struct OAMEntry_021052b4 {
	int words01_0_;
	union {
		int words23_4_;
		unsigned short word2_4_;
	};
};

#if defined(jpn)
int data_ov016_0219d150;
int data_ov016_0219d144;
int gTwoScreenMovieBufferIndex_ov016_0219d148;
Struct_ov016_0218d2f4_2* data_ov016_0219d154;
short* data_ov016_0219d170;
int data_ov016_0219d16c;
unsigned int data_ov016_0219d168;
unsigned int data_ov016_0219d164;
int data_ov016_0219d160;
int gTwoScreenMovieFrameTickCount_ov016_0219d15c;
int gIsTwoScreenMovieSuspended_ov016_0219d158;
volatile int gIsTwoScreenMovieFramePresented_ov016_0219d174;
unsigned long long data_ov016_0219d178;
volatile unsigned long long data_ov016_0219d188;
unsigned long long data_ov016_0219d180;
Alarm data_ov016_0219d190;
extern int data_ov016_0219cfb4;
extern SafeAllocator* data_ov016_0219d0c0;
#define data_ov016_0219d0c8 data_ov016_0219d0c0
#else
int data_ov016_0219d14c;
int data_ov016_0219d144;
int gTwoScreenMovieBufferIndex_ov016_0219d148;
volatile int gIsTwoScreenMovieFramePresented_ov016_0219d174;
short* data_ov016_0219d170;
int data_ov016_0219d16c;
unsigned int data_ov016_0219d168;
unsigned int data_ov016_0219d164;
int data_ov016_0219d160;
int gTwoScreenMovieFrameTickCount_ov016_0219d15c;
int gIsTwoScreenMovieSuspended_ov016_0219d158;
Struct_ov016_0218d2f4_2* data_ov016_0219d154;
int data_ov016_0219d150;
unsigned long long data_ov016_0219d180;
unsigned long long data_ov016_0219d178;
volatile unsigned long long data_ov016_0219d188;
Alarm data_ov016_0219d190;
extern int data_ov016_0219d0c0;
extern SafeAllocator* data_ov016_0219d0c8;
#endif
extern char gMusicManager_02109bf4;
extern OAMEntry_021052b4 gOAMBuffer_021052b4[];
extern char gDTCMData_027e0000;

// USA: func_ov016_0218cf34
extern "C" ARM void func_ov016_0218cf34(void) {
    data_ov016_0219d188++;
}

// USA: func_ov016_0218cf58
extern "C" ARM void func_ov016_0218cf58(unsigned int arg0, unsigned int arg1) {
    unsigned int var0 = 0x00ffb0ff / arg0;

    unsigned int var2 = (data_ov016_0219d168 * arg1) << 1;
    unsigned int var3 = (arg1 >> 6) * (var0 << 1);

    CleanCacheRange(data_ov016_0219d170, var2);
    func_020d1fb0(1, 0);

    func_020d2038(0, 1, (int)data_ov016_0219d170, 1,
        0, (data_ov016_0219d168 * arg1) >> 1, 0x7f, 0, var0, 0x40);

    func_020d1f70(0, var3, var3, (int)func_ov016_0218cf34, 0);
    func_020d1ee4(1, 0, 1, 0);
    SendSoundCommands_020d24c4(1);
}

// USA: HandleTwoScreenMovieVBlankInterrupt_ov016_0218d034
extern "C" ARM void HandleTwoScreenMovieVBlankInterrupt_ov016_0218d034(void) {
    if (gIsTwoScreenMovieFramePresented_ov016_0219d174 == 0) {
        gIsTwoScreenMovieFramePresented_ov016_0219d174 = 1;
        if (gTwoScreenMovieBufferIndex_ov016_0219d148 == 0) {
            SetMainDisplayAndBGMode_020c391c(6, 0, 0);
            *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x1f00) | 0x1000;
        } else {
            SetMainDisplayAndBGMode_020c391c(2, 0, 0);
            *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x1f00) | 0x400;
        }
        gTwoScreenMovieBufferIndex_ov016_0219d148 ^= 1;
    }
    *(unsigned int*)((char*)&gDTCMData_027e0000 + 0x3000 + 0xff8) |= 1;
}

// USA: func_ov016_0218d0d4
#if defined(jpn)
extern "C" ARM void func_ov016_0218d0d4(void* arg0, void* arg1) {
#else
extern "C" ARM void func_ov016_0218d0d4(void* arg0, void* arg1, int arg2) {
#endif
    int var2;
    while (gIsTwoScreenMovieFramePresented_ov016_0219d174 == 0) {
    }
    while (gTwoScreenMovieFrameTickCount_ov016_0219d15c <= (var2 = data_ov016_0219d160)) {
        SleepCurrentContext(1);
    }
    data_ov016_0219d144 = 0;
    if (data_ov016_0219d164 < 2 ||
        gTwoScreenMovieFrameTickCount_ov016_0219d15c - var2 <= 1) {
#if !defined(jpn)
        Struct_020e58dc_2* var3 = func_020e58dc((Struct_020e58dc*)arg2, var2);
#endif
        unsigned short* var4;
        if (gTwoScreenMovieBufferIndex_ov016_0219d148 == 0) {
            var4 = (unsigned short*)0x06820000;
        } else {
            var4 = (unsigned short*)0x06800000;
        }
        func_ov016_0218e708(arg0, var4, 0x100, 0);
#if !defined(jpn)
        if (var3 != 0 && var3->isSubScreen_4_ == 0) {
            DrawMovieSubtitle_ov016_0218e240(var4, (char*)var3->text_10_, 0x7fff, 0, 0xa8, 1, 1, var3->visibleCharacterCount_0_);
            var3->visibleCharacterCount_0_ += 4;
        }
#endif
        if (gTwoScreenMovieBufferIndex_ov016_0219d148 == 0) {
            var4 = (unsigned short*)0x06600000;
        } else {
            var4 = (unsigned short*)GetSubBG2ScreenBase();
        }
        func_ov016_0218e708(arg1, var4, 0x100, 0);
#if !defined(jpn)
        if (var3 != 0 && var3->isSubScreen_4_ == 1) {
            DrawMovieSubtitle_ov016_0218e240(var4, (char*)var3->text_10_, 0xffff, 0, 0xa8, 1, 1, var3->visibleCharacterCount_0_);
            var3->visibleCharacterCount_0_ += 4;
        }
#endif
        gIsTwoScreenMovieFramePresented_ov016_0219d174 = 0;
    } else {
        SkipMovieFrame_ov016_0218e72c(arg0);
        SkipMovieFrame_ov016_0218e72c(arg1);
#if defined(jpn)
        gTwoScreenMovieBufferIndex_ov016_0219d148 ^= 1;
#endif
        data_ov016_0219d164 = 0;
    }
    data_ov016_0219d160++;
    data_ov016_0219d164++;
}

// USA: CountTwoScreenMovieFrameTick_ov016_0218d294
extern "C" ARM void CountTwoScreenMovieFrameTick_ov016_0218d294(void) {
	data_ov016_0219d144 = 1;
	if (gIsTwoScreenMovieSuspended_ov016_0219d158 == 0) gTwoScreenMovieFrameTickCount_ov016_0219d15c++;
}

// USA: func_ov016_0218d2bc
extern "C" ARM unsigned short func_ov016_0218d2bc(void) {
	unsigned short var0 = *(volatile unsigned short*)0x4000130;
	unsigned short var1 = *(volatile unsigned short*)0x27fffa8;
	return (unsigned short)(((var0 | var1) ^ 0x2fff) & 0x2fff);
}

// USA: PlayTwoScreenMovie_ov016_0218d2f4
extern "C" ARM void PlayTwoScreenMovie_ov016_0218d2f4(const char* topScreenPath, const char* bottomScreenPath, SafeAllocator* allocator, Struct_ov016_0218d2f4_2* entry,
	Struct_ov016_0218d2f4 arg4) {
	NitroVM bottomScreenMachine;
	NitroVM topScreenMachine;
	int i;
	int oamIndex;

#if defined(jpn)
	data_ov016_0219d154 = entry;
	data_ov016_0219d180 = 0;
	data_ov016_0219d150 = entry->unknown_10_ < 0 ? 1 : 0;
	data_ov016_0219cfb4 = arg4.skipMode_0_;
	WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
	WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
#else
	WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
	WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
	data_ov016_0219d154 = entry;
	data_ov016_0219d180 = 0;
	data_ov016_0219d150 = entry->musicIndex_12_ < 0 ? 1 : 0;
	data_ov016_0219d0c0 = arg4.skipMode_0_;
	ClearSoundHandle_020bc078(&data_ov016_0219d14c);
	if (data_ov016_0219d154->unknown_10_ == 0) {
		RestoreInitialSoundHeapState_0203aa44(&gMusicManager_02109bf4);
		LoadSequence_0203aaf8(&gMusicManager_02109bf4, data_ov016_0219d154->musicIndex_12_, 0);
	}
#endif

	SetInterruptHandler(1, (const void*)HandleTwoScreenMovieVBlankInterrupt_ov016_0218d034);
	EnableSpecificInterrupts(0x60078);
	{
		volatile unsigned short* interruptMasterEnable = (volatile unsigned short*)0x4000208;
		unsigned short oldIME = *interruptMasterEnable;
		*interruptMasterEnable = 1;
	}
	SetVBlankInterruptEnabled_020c3864(1);
	MapVRAMBanksToLCDC(0x1ff);
	func_020ca458(0, (void*)0x6800000, 0xa4000);
	DisableLCDCMappedVRAMBanks();
	func_020ca458(0xc0, (void*)0x7000000, 0x400);
	func_020ca458(0, (void*)0x5000000, 0x400);
	func_020ca458(0xc0, (void*)0x7000400, 0x400);
	func_020ca458(0, (void*)0x5000400, 0x400);
	MapVRAMBanksToLCDC(3);
	SetMainDisplayAndBGMode_020c391c(2, 0, 0);
	*(volatile unsigned short*)0x4000304 = *(volatile unsigned short*)0x4000304 | 0x8000;
	*(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x60) | 0x20;

	for (i = 0; i < 0x80; i++) {
		gOAMBuffer_021052b4[i].words01_0_ = 0;
		gOAMBuffer_021052b4[i].words23_4_ = 0;
	}
	oamIndex = 0;
	for (int i = 0; i < 0xc0; i += 0x40) {
		for (int j = 0; j < 0x100; j += 0x40, oamIndex++) {
			gOAMBuffer_021052b4[oamIndex].words01_0_ = (i & 0xff) | 0xc0000c00 | ((j & 0x1ff) << 16);
			gOAMBuffer_021052b4[oamIndex].word2_4_ = (j / 8 + (i / 8) * 32) | 0xf000;
		}
	}
	CleanInvalidateCacheRange((const void*)(gOAMBuffer_021052b4), 0x400);
	LoadToSubOAM(gOAMBuffer_021052b4, 0, 0x400);
	ReleaseSubBGVRAMBanks();
	ReleaseSubObjVRAMBanks();
	MapVRAMBanksToSubObj(8);
	MapVRAMBanksToSubBG(4);
	SetSubBGMode_020c3984(5);
	{
		volatile unsigned short* controlRegister = (volatile unsigned short*)0x400100c;
		*controlRegister = (*controlRegister & 0x43) | 0x84 | 0x4000;
		*controlRegister = *controlRegister & ~3;
		*controlRegister = *controlRegister & ~0x40;
		*(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x1f00) | 0x400;
	}
	WaitForVBlank_020c9820();
	data_ov016_0219d0c8 = allocator;
	WriteBrightnessRegister_020c39a0((short*)0x400006c, 0);
	WriteBrightnessRegister_020c39a0((short*)0x400106c, 0);

	int j;
	unsigned int blockSize;
	unsigned long long blockCount;
	int musicStartFrame;
	float framesPerSecond;
	unsigned char isFrameSkipped;
	int blocksPerFrame;
	int frameCount;
	int passCount;
	bool isSkipped;
	unsigned short previousKeys;
	unsigned int blockSampleCount;
	unsigned int freeITCMSize;
	unsigned int freeDTCMSize;
	unsigned int frameNumber;
	int isAudioStarted;
	void* bottomScreenDecoder;

	isAudioStarted = 0;
	previousKeys = 0;
	isSkipped = 0;
	freeITCMSize = GetFreeMemoryStart_020c8534(3);
	freeITCMSize = GetFreeMemoryEnd_020c8520(3) - freeITCMSize;
	if (freeITCMSize >= GetMovieITCMSize_ov016_0218fc78()) {
		freeITCMSize = GetMovieITCMSize_ov016_0218fc78();
	}
	freeDTCMSize = GetFreeMemoryStart_020c8534(4);
	freeDTCMSize = GetFreeMemoryEnd_020c8520(4) - freeDTCMSize;
	if (freeDTCMSize >= GetMovieDTCMSize_ov016_0218fc84()) {
		freeDTCMSize = GetMovieDTCMSize_ov016_0218fc84();
	}
	func_ov016_0218fc8c(GetFreeMemoryStart_020c8534(3), freeITCMSize);
	func_ov016_0218fcac(GetFreeMemoryStart_020c8534(4), freeDTCMSize);
	NitroVM_Initialize(&topScreenMachine);
	NitroVM_Initialize(&bottomScreenMachine);

	void* topScreenDecoder;
	if (NitroVM_PrepareReadFileByPath(&topScreenMachine, topScreenPath) &&
		NitroVM_PrepareReadFileByPath(&bottomScreenMachine, bottomScreenPath) &&
		(topScreenDecoder = CreateMovieDecoder_ov016_0218e558(&topScreenMachine, 6)) != 0 &&
		(bottomScreenDecoder = CreateMovieDecoder_ov016_0218e558(&bottomScreenMachine, 6)) != 0) {
		frameNumber = 0;

		passCount = 0;
		frameCount = GetMovieFrameCount_ov016_0218e690(topScreenDecoder);
		blockSampleCount = func_ov016_0218e6a8(topScreenDecoder);
		blocksPerFrame = (int)(((unsigned long long)func_ov016_0218e660(topScreenDecoder) << 24) /
			((unsigned long long)blockSampleCount * GetMovieFrameRate_ov016_0218e678(topScreenDecoder)));
		data_ov016_0219d168 = (blocksPerFrame + 1) * 7;
		data_ov016_0219d170 = (short*)data_ov016_0219d0c8->Allocate(data_ov016_0219d168 * blockSampleCount * 2);
		memset(data_ov016_0219d170, 0, data_ov016_0219d168 * blockSampleCount * 2);
		CleanDataCache();
		isFrameSkipped = 0;
		data_ov016_0219d188 = 0;
		data_ov016_0219d16c = 0;
		data_ov016_0219d178 = 0;
		gTwoScreenMovieBufferIndex_ov016_0219d148 = 0;
		gIsTwoScreenMovieFramePresented_ov016_0219d174 = 1;
		data_ov016_0219d160 = 0;
		gTwoScreenMovieFrameTickCount_ov016_0219d15c = 0;
		data_ov016_0219d164 = 0;
		ZeroInitializeAlarm(&data_ov016_0219d190);
		{
			unsigned long long now = GetCurrentTimestamp();
			unsigned long long frameMicroseconds = (0xf4240ULL << 24) / GetMovieFrameRate_ov016_0218e678(topScreenDecoder);
			unsigned long long interval = ((frameMicroseconds * 0x82ea) >> 6) / 1000;
			SetInterval(&data_ov016_0219d190, now + 5, (unsigned int)interval,
				(Alarm::PFNCompletion)CountTwoScreenMovieFrameTick_ov016_0218d294, 0);
		}
		data_ov016_0219d180 = (GetCurrentTimestamp() << 6) / 0x82ea;
		framesPerSecond = (float)GetMovieFrameRate_ov016_0218e678(topScreenDecoder) / 16777216.0f;
		musicStartFrame = 0;

		while (func_ov016_0218e6c0(topScreenDecoder)) {
			if (data_ov016_0219d150 == 0) {
				Struct_ov016_0218d2f4_2* entry = data_ov016_0219d154;
				unsigned long long nowMs = (GetCurrentTimestamp() << 6) / 0x82ea;
				if (data_ov016_0219d180 + entry->musicDelayMs_14_ <= nowMs) {
#if defined(jpn)
					PlayStream_0203ad14(&gMusicManager_02109bf4, entry->unknown_10_, 0, 0);
#else
					if (entry->unknown_10_ != 0) {
						PlayStream_0203ad14(&gMusicManager_02109bf4, entry->musicIndex_12_, 0, 0);
					} else {
						PlaySequence_0203aba8(&gMusicManager_02109bf4, entry->musicIndex_12_, &data_ov016_0219d14c);
					}
#endif
					UpdateSound_020bbd9c();
					data_ov016_0219d150 = 1;
					musicStartFrame = frameNumber;
				}
			}
			if ((*(unsigned short*)0x27fffa8 & 0x8000) >> 15) {
				gIsTwoScreenMovieSuspended_ov016_0219d158 = 1;
#if defined(jpn)
				func_0203ae4c(&gMusicManager_02109bf4, 1, 0);
				SleepUntilWoken_020ce89c(0xc, 0, 0);
				*(unsigned int*)(&gMusicManager_02109bf4 + 0xa8) =
					(unsigned int)(1000.0f * ((float)(frameNumber - musicStartFrame) / framesPerSecond));
				func_0203ae4c(&gMusicManager_02109bf4, 0, 0);
#else
				if (data_ov016_0219d154->unknown_10_ != 0) {
					func_0203ae4c(&gMusicManager_02109bf4, 1, 0);
					SleepUntilWoken_020ce89c(0xc, 0, 0);
					*(unsigned int*)(&gMusicManager_02109bf4 + 0xa8) =
						(unsigned int)(1000.0f * ((float)(frameNumber - musicStartFrame) / framesPerSecond));
					func_0203ae4c(&gMusicManager_02109bf4, 0, 0);
				} else {
					SleepUntilWoken_020ce89c(0xc, 0, 0);
				}
#endif
				gIsTwoScreenMovieSuspended_ov016_0219d158 = 0;
			}
			func_ov016_0218e6c0(bottomScreenDecoder);
			func_ov016_0218e6e4(topScreenDecoder);
			func_ov016_0218e6e4(bottomScreenDecoder);
			frameNumber++;

			if ((func_020c7dcc() & 0x40000000) || (func_020c7dcc() & 0x80000000)) {
				if (func_ov016_0218e660(topScreenDecoder) != 0) {
					blockCount = func_ov016_0218e750(topScreenDecoder);
					j = 0;
					blockSize = blockSampleCount * 2;
					for (; j < blockCount; j++) {
						if (isAudioStarted != 0) {
							unsigned long long queuedBlockCount;
							do {
								queuedBlockCount = data_ov016_0219d178 - data_ov016_0219d188;
							} while (data_ov016_0219d168 - queuedBlockCount == 0);
						}
						func_ov016_0218e768(topScreenDecoder, data_ov016_0219d170 + data_ov016_0219d16c);
						CleanCacheRange(data_ov016_0219d170 + data_ov016_0219d16c, blockSize);
						data_ov016_0219d16c = data_ov016_0219d16c + blockSampleCount;
						if (data_ov016_0219d16c == data_ov016_0219d168 * blockSampleCount) {
							data_ov016_0219d16c = 0;
						}
						data_ov016_0219d178 = data_ov016_0219d178 + 1;
					}
					if (isAudioStarted == 0 && frameNumber >= 6) {
						func_ov016_0218cf58(func_ov016_0218e660(topScreenDecoder), blockSampleCount);
						isAudioStarted = 1;
					}
				}
			}
			if (frameNumber >= 6 || func_ov016_0218e660(topScreenDecoder) == 0) {
				int queuedBlockCount = (int)(data_ov016_0219d178 - data_ov016_0219d188);
				if (gIsTwoScreenMovieSuspended_ov016_0219d158 != 0 ||
					(queuedBlockCount <= (blocksPerFrame + 1) * 3 && isFrameSkipped == 0 && func_ov016_0218e660(topScreenDecoder) != 0)) {
					SkipMovieFrame_ov016_0218e72c(topScreenDecoder);
					SkipMovieFrame_ov016_0218e72c(bottomScreenDecoder);
					isFrameSkipped = 1;
				} else {
#if defined(jpn)
					func_ov016_0218d0d4(topScreenDecoder, bottomScreenDecoder);
#else
					func_ov016_0218d0d4(topScreenDecoder, bottomScreenDecoder, arg4.subtitles_4_);
#endif
					isFrameSkipped = 0;
				}
			}

			{
				unsigned short keys = func_ov016_0218d2bc();
#if defined(jpn)
				if (data_ov016_0219cfb4 == 0) {
#else
				if (data_ov016_0219d0c0 == 0) {
#endif
					keys = (unsigned short)(keys & ~0xa);
				}
				if (keys != previousKeys) {
					previousKeys = keys;
					if (keys & 8) {
						if (isAudioStarted == 1) {
							func_020d1f0c(1, 0, 1, 0);
							func_020d1fd0(1, 0);
							SendSoundCommands_020d24c4(1);
						}
						while (func_ov016_0218d2bc() != 0) {
							func_020c9778(0, 1);
						}
						while ((func_ov016_0218d2bc() & 8) == 0) {
							func_020c9778(0, 1);
						}
						if (isAudioStarted == 1) {
							memset(data_ov016_0219d170, 0, data_ov016_0219d168 * blockSampleCount * 2);
							CleanDataCache();
							data_ov016_0219d178 = data_ov016_0219d178 - data_ov016_0219d188;
							data_ov016_0219d188 = 0;
							data_ov016_0219d16c = (int)data_ov016_0219d178 * blockSampleCount;
							if (data_ov016_0219d16c == data_ov016_0219d168 * blockSampleCount) {
								data_ov016_0219d16c = 0;
							}
							func_ov016_0218cf58(func_ov016_0218e660(topScreenDecoder), blockSampleCount);
						}
					} else if (keys & 2) {
						isSkipped = 1;
						break;
					}
				}
			}
			passCount = passCount + 1;
			if (passCount == frameCount) {
				break;
			}
		}

		if (isSkipped == 0) {
			unsigned int i;
			for (i = 0; i < 5; i++) {
#if defined(jpn)
				func_ov016_0218d0d4(topScreenDecoder, bottomScreenDecoder);
#else
				func_ov016_0218d0d4(topScreenDecoder, bottomScreenDecoder, arg4.subtitles_4_);
#endif
			}
		}
		while (gIsTwoScreenMovieFramePresented_ov016_0219d174 == 0) {
		}
		if ((func_020c7dcc() & 0x40000000) || (func_020c7dcc() & 0x80000000)) {
			if (isAudioStarted == 1) {
				func_020d1f0c(1, 0, 1, 0);
				func_020d1fd0(1, 0);
				SendSoundCommands_020d24c4(1);
			}
		}
		CancelAlarm(&data_ov016_0219d190);
		data_ov016_0219d0c8->Free(data_ov016_0219d170);
		DeleteMovieDecoder_ov016_0218e640(topScreenDecoder);
		DeleteMovieDecoder_ov016_0218e640(bottomScreenDecoder);
		NitroVM_FinishRead(&topScreenMachine);
		NitroVM_FinishRead(&bottomScreenMachine);
#if defined(jpn)
		if (data_ov016_0219d154->unknown_10_ > -1) {
			StopStream_0203ad88(&gMusicManager_02109bf4, 0, 0);
			UpdateSound_020bbd9c();
		}
#else
		if (data_ov016_0219d154->musicIndex_12_ > -1) {
			if (data_ov016_0219d154->unknown_10_ != 0) {
				StopStream_0203ad88(&gMusicManager_02109bf4, 0, 0);
			} else {
				StopSequence_0203ac10(&gMusicManager_02109bf4, &data_ov016_0219d14c, 0);
			}
			UpdateSound_020bbd9c();
		}
#endif
	}
	SetInterruptHandler(1, (const void*)HandleVBlankInterrupt_02012bd8);
}
