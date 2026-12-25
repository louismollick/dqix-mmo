#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "NitroSDK/Timing.h"

#if defined(jpn)
#define func_ov016_0218c04c func_ov016_0218ca98
#define data_ov016_0219d0c8 data_ov016_0219d0c0
#endif

extern "C" unsigned int GetFreeMemoryStart_020c8534(int regionIndex);
extern "C" unsigned int GetFreeMemoryEnd_020c8520(int regionIndex);
extern "C" unsigned int GetMovieITCMSize_ov016_0218fc78(void);
extern "C" unsigned int GetMovieDTCMSize_ov016_0218fc84(void);
extern "C" void func_ov016_0218fc8c(void*, unsigned int);
extern "C" void func_ov016_0218fcac(void*, int);
struct NitroVM;
void NitroVM_Initialize(NitroVM*);
int NitroVM_PrepareReadFileByPath(NitroVM*, char const*);
void NitroVM_FinishRead(NitroVM*);
extern "C" void* CreateMovieDecoder_ov016_0218e558(void* machine, int pictureBufferCount);
extern "C" unsigned int GetMovieFrameCount_ov016_0218e690(void* decoder);
extern "C" unsigned int func_ov016_0218e6a8(void* arg0);
extern "C" unsigned int GetMovieFrameRate_ov016_0218e678(void* decoder);
extern "C" void* func_ov016_0218e660(void* arg0);
extern "C" unsigned int func_ov016_0218e750(void* arg0);
extern "C" int func_ov016_0218e6c0(void* arg0);
extern "C" void func_ov016_0218e6e4(void* arg0);
extern "C" void SkipMovieFrame_ov016_0218e72c(void* decoder);
extern "C" void DeleteMovieDecoder_ov016_0218e640(void* decoder);
extern "C" int func_ov016_0218e768(void* arg0, void* arg1);
extern "C" void func_ov016_0218bce8(void* arg0, unsigned int arg1);
#if defined(jpn)
extern "C" void func_ov016_0218bec4(void* arg0);
#else
extern "C" void func_ov016_0218bec4(void* arg0, int arg1);
#endif
extern "C" void func_020d1f0c(int arg0, int arg1, int arg2, int arg3);
extern "C" void func_020d1fd0(int arg0, int arg1);
extern "C" void SendSoundCommands_020d24c4(int flags);
extern "C" void func_020c9778(int arg0, int arg1);
extern "C" void UpdateSound_020bbd9c(void);
extern "C" int SleepUntilWoken_020ce89c(int wakeCauses, int arg1, int arg2);
extern "C" unsigned short ComputeCurrentKeys_ov016_0218ca70(void);
extern "C" int func_020c7dcc(void);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
void CleanDataCache(void);
void CleanCacheRange(const void* p, unsigned int n);
extern "C" void PlayStream_0203ad14(void*, int, void*, int);
struct MusicManager_0203aba8;
extern "C" void PlaySequence_0203aba8(MusicManager_0203aba8*, void*, void*);
extern "C" void func_0203ae4c(void* arg0, int arg1, void* arg2);
extern "C" void StopStream_0203ad88(void* manager, void* handle, int fadeDuration);
extern "C" void StopSequence_0203ac10(void* manager, void* handle, int fadeDuration);
struct Struct_02000c9c_8;
extern "C" int func_0200fb08(Struct_02000c9c_8*);

struct Struct_ov016_0218c04c {
	char unknown_0_[0x10];
#if defined(jpn)
	short unknown_10_;
#else
	unsigned char unknown_10_;
	char unknown_11_;
	short unknown_12_;
#endif
	unsigned int unknown_14_;
};

#if defined(jpn)
volatile int gIsMovieFramePresented_ov016_0219d0d4;
SafeAllocator* data_ov016_0219d0c8;
int data_ov016_0219d0c4;
int gMovieFrameIndex_ov016_0219d0dc;
int gMovieBufferIndex_ov016_0219d0d8;
int gMovieFrameTickCount_ov016_0219d0fc;
short* gMovieLeftAudioBuffer_ov016_0219d0f0;
short* gMovieRightAudioBuffer_ov016_0219d0ec;
int gMovieAudioWritePosition_ov016_0219d0e8;
unsigned int gMovieAudioBufferBlockCount_ov016_0219d0e4;
int gMovieFramesSinceSkipCount_ov016_0219d0e0;
int gIsMovieMusicStarted_ov016_0219d0d0;
int data_ov016_0219cfb4;
Struct_ov016_0218c04c* gPlayingMovieEntry_ov016_0219d0f4;
int gIsMovieSuspended_ov016_0219d0f8;
long long gMovieDecodedAudioBlockCount_ov016_0219d110;
volatile long long gMoviePlayedAudioBlockCount_ov016_0219d108;
unsigned long long gMovieStartTime_ov016_0219d100;
Alarm gMovieFrameAlarm_ov016_0219d118;
#else
SafeAllocator* data_ov016_0219d0c8;
int data_ov016_0219d0c0;
int data_ov016_0219d0c4;
int gMovieFrameTickCount_ov016_0219d0fc;
int gIsMovieSuspended_ov016_0219d0f8;
Struct_ov016_0218c04c* gPlayingMovieEntry_ov016_0219d0f4;
short* gMovieLeftAudioBuffer_ov016_0219d0f0;
short* gMovieRightAudioBuffer_ov016_0219d0ec;
int gMovieAudioWritePosition_ov016_0219d0e8;
unsigned int gMovieAudioBufferBlockCount_ov016_0219d0e4;
int gMovieFramesSinceSkipCount_ov016_0219d0e0;
int gMovieFrameIndex_ov016_0219d0dc;
int gMovieBufferIndex_ov016_0219d0d8;
volatile int gIsMovieFramePresented_ov016_0219d0d4;
int gIsMovieMusicStarted_ov016_0219d0d0;
int data_ov016_0219d0cc;
volatile long long gMoviePlayedAudioBlockCount_ov016_0219d108;
unsigned long long gMovieStartTime_ov016_0219d100;
long long gMovieDecodedAudioBlockCount_ov016_0219d110;
Alarm gMovieFrameAlarm_ov016_0219d118;
#endif
extern char gMusicManager_02109bf4;

// USA: func_ov016_0218c024
extern "C" ARM void func_ov016_0218c024(void) {
	data_ov016_0219d0c4 = 1;
	if (gIsMovieSuspended_ov016_0219d0f8 == 0) gMovieFrameTickCount_ov016_0219d0fc++;
}

// USA: func_ov016_0218c04c
#if defined(jpn)
extern "C" ARM void func_ov016_0218c04c(const char* arg0) {
#else
extern "C" ARM void func_ov016_0218c04c(const char* arg0, int arg1) {
#endif
	unsigned char var0[0x48];
	int var1;
	int var2;
	unsigned short var3;
	bool var4;
	int var5;
	int var6;
	int var7;
	unsigned char var8;
	float var9;
	int var10;
	void* var11;
	int var12;
	unsigned int var18;
	unsigned int var13;
	unsigned int var14;
	unsigned int var15;
	unsigned int var16;
	unsigned int var17;

	var12 = 0;
	var3 = 0;
	var4 = false;
	var16 = GetFreeMemoryStart_020c8534(3);
	var14 = GetFreeMemoryEnd_020c8520(3) - var16;
	if (var14 >= GetMovieITCMSize_ov016_0218fc78()) {
		var14 = GetMovieITCMSize_ov016_0218fc78();
	}
	var17 = GetFreeMemoryStart_020c8534(4);
	var15 = GetFreeMemoryEnd_020c8520(4) - var17;
	if (var15 >= GetMovieDTCMSize_ov016_0218fc84()) {
		var15 = GetMovieDTCMSize_ov016_0218fc84();
	}
	func_ov016_0218fc8c((void*)GetFreeMemoryStart_020c8534(3), var14);
	func_ov016_0218fcac((void*)GetFreeMemoryStart_020c8534(4), var15);
	NitroVM_Initialize((NitroVM*)var0);

	if (NitroVM_PrepareReadFileByPath((NitroVM*)var0, arg0)) {
	var11 = CreateMovieDecoder_ov016_0218e558(var0, 6);
	if (var11 != 0) {
		var18 = 0;

		var5 = 0;
		var6 = GetMovieFrameCount_ov016_0218e690(var11);
		var13 = func_ov016_0218e6a8(var11);
		var7 = (int)(((unsigned long long)(unsigned int)func_ov016_0218e660(var11) << 24) /
			((unsigned long long)var13 * GetMovieFrameRate_ov016_0218e678(var11)));
		gMovieAudioBufferBlockCount_ov016_0219d0e4 = (var7 + 1) * 7;
		gMovieLeftAudioBuffer_ov016_0219d0f0 = (short*)data_ov016_0219d0c8->Allocate(gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13 * 2);
		gMovieRightAudioBuffer_ov016_0219d0ec = (short*)data_ov016_0219d0c8->Allocate(gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13 * 2);
		memset(gMovieLeftAudioBuffer_ov016_0219d0f0, 0, gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13 * 2);
		memset(gMovieRightAudioBuffer_ov016_0219d0ec, 0, gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13 * 2);
		CleanDataCache();
		var8 = 0;
		gMoviePlayedAudioBlockCount_ov016_0219d108 = var8;
		gMovieAudioWritePosition_ov016_0219d0e8 = var8;
		gMovieDecodedAudioBlockCount_ov016_0219d110 = var8;
		gMovieBufferIndex_ov016_0219d0d8 = var8;
		gIsMovieFramePresented_ov016_0219d0d4 = 1;
		gMovieFrameIndex_ov016_0219d0dc = var8;
		gMovieFrameTickCount_ov016_0219d0fc = var8;
		gMovieFramesSinceSkipCount_ov016_0219d0e0 = var8;
		ZeroInitializeAlarm(&gMovieFrameAlarm_ov016_0219d118);
		{
			unsigned long long var19 = GetCurrentTimestamp();
			unsigned long long var20 = (0xf4240ULL << 24) / GetMovieFrameRate_ov016_0218e678(var11);
			unsigned long long var21 = ((var20 * 0x82ea) >> 6) / 1000;
			SetInterval(&gMovieFrameAlarm_ov016_0219d118, var19 + 5, (unsigned int)var21, (void (*)(ProcessorContext**))func_ov016_0218c024, (ProcessorContext**)0);
		}
		gMovieStartTime_ov016_0219d100 = (GetCurrentTimestamp() << 6) / 0x82ea;
		var9 = (float)GetMovieFrameRate_ov016_0218e678(var11) / 16777216.0f;
		var10 = 0;

		while (func_ov016_0218e6c0(var11)) {
			if (gIsMovieMusicStarted_ov016_0219d0d0 == 0) {
				Struct_ov016_0218c04c* var22 = gPlayingMovieEntry_ov016_0219d0f4;
				unsigned long long var23 = (GetCurrentTimestamp() << 6) / 0x82ea;
				if (gMovieStartTime_ov016_0219d100 + var22->unknown_14_ <= var23) {
#if defined(jpn)
					PlayStream_0203ad14(&gMusicManager_02109bf4, var22->unknown_10_, 0, 0);
#else
					if (var22->unknown_10_ != 0) {
						PlayStream_0203ad14(&gMusicManager_02109bf4, var22->unknown_12_, 0, 0);
					} else {
						PlaySequence_0203aba8((MusicManager_0203aba8*)&gMusicManager_02109bf4, (void*)var22->unknown_12_, &data_ov016_0219d0cc);
					}
#endif
					UpdateSound_020bbd9c();
					gIsMovieMusicStarted_ov016_0219d0d0 = 1;
					var10 = var18;
				}
			}
			if ((*(unsigned short*)0x27fffa8 & 0x8000) >> 15) {
#if defined(jpn)
				func_0203ae4c(&gMusicManager_02109bf4, 1, 0);
				gIsMovieSuspended_ov016_0219d0f8 = 1;
				SleepUntilWoken_020ce89c(0xc, 0, 0);
				*(unsigned int*)(&gMusicManager_02109bf4 + 0xa8) =
					(unsigned int)(1000.0f * ((float)(var18 - var10) / var9));
				func_0203ae4c(&gMusicManager_02109bf4, 0, 0);
#else
				gIsMovieSuspended_ov016_0219d0f8 = 1;
				if (gPlayingMovieEntry_ov016_0219d0f4->unknown_10_ != 0) {
					func_0203ae4c(&gMusicManager_02109bf4, 1, 0);
					SleepUntilWoken_020ce89c(0xc, 0, 0);
					*(unsigned int*)(&gMusicManager_02109bf4 + 0xa8) =
						(unsigned int)(1000.0f * ((float)(var18 - var10) / var9));
					func_0203ae4c(&gMusicManager_02109bf4, 0, 0);
				} else {
					SleepUntilWoken_020ce89c(0xc, 0, 0);
				}
#endif
				gIsMovieSuspended_ov016_0219d0f8 = 0;
			}
			func_ov016_0218e6e4(var11);
			var18++;

			if ((func_020c7dcc() & 0x40000000) || (func_020c7dcc() & 0x80000000)) {
				if (func_ov016_0218e660(var11) != 0) {
					unsigned long long var24 = func_ov016_0218e750(var11);
					int var25 = 0;
					for (; var25 < var24; var25++) {
						if (var12 != 0) {
							long long var28; do { var28 = gMovieDecodedAudioBlockCount_ov016_0219d110 - gMoviePlayedAudioBlockCount_ov016_0219d108; } while (gMovieAudioBufferBlockCount_ov016_0219d0e4 - var28 == 0);
						}
						func_ov016_0218e768(var11, gMovieLeftAudioBuffer_ov016_0219d0f0 + gMovieAudioWritePosition_ov016_0219d0e8);
						func_ov016_0218e768(var11, gMovieRightAudioBuffer_ov016_0219d0ec + gMovieAudioWritePosition_ov016_0219d0e8);
						CleanCacheRange(gMovieLeftAudioBuffer_ov016_0219d0f0 + gMovieAudioWritePosition_ov016_0219d0e8, var13 * 2);
						CleanCacheRange(gMovieRightAudioBuffer_ov016_0219d0ec + gMovieAudioWritePosition_ov016_0219d0e8, var13 * 2);
						gMovieAudioWritePosition_ov016_0219d0e8 = gMovieAudioWritePosition_ov016_0219d0e8 + var13;
						if (gMovieAudioWritePosition_ov016_0219d0e8 == gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13) {
							gMovieAudioWritePosition_ov016_0219d0e8 = 0;
						}
						gMovieDecodedAudioBlockCount_ov016_0219d110 = gMovieDecodedAudioBlockCount_ov016_0219d110 + 1;
					}
					if (var12 == 0 && var18 >= 6) {
						func_ov016_0218bce8(func_ov016_0218e660(var11), var13);
						var12 = 1;
					}
				}
			}
			if (var18 >= 6 || func_ov016_0218e660(var11) == 0) {
				int var29 = (int)(gMovieDecodedAudioBlockCount_ov016_0219d110 - gMoviePlayedAudioBlockCount_ov016_0219d108);
				if (gIsMovieSuspended_ov016_0219d0f8 != 0 ||
					(var29 <= (var7 + 1) * 3 && var8 == 0 && func_ov016_0218e660(var11) != 0)) {
					SkipMovieFrame_ov016_0218e72c(var11);
					var8 = 1;
				} else {
#if defined(jpn)
					func_ov016_0218bec4(var11);
#else
					func_ov016_0218bec4(var11, arg1);
#endif
					var8 = 0;
				}
			}

			{
				unsigned short var30 = ComputeCurrentKeys_ov016_0218ca70();
#if defined(jpn)
				if (data_ov016_0219cfb4 == 0) {
#else
				if (data_ov016_0219d0c0 == 0) {
#endif
					var30 &= ~0xa;
				}
				if (var30 != var3) {
					var3 = var30;
#if defined(jpn)
					if (data_ov016_0219cfb4 == 1) {
#else
					if (data_ov016_0219d0c0 == 1) {
#endif
						if ((var30 & 1) || (var30 & 2) || (var30 & 0x400) || (var30 & 0x800) || (var30 & 8)) {
							var4 = true;
							break;
						}
					} else if (var30 & 8) {
						if (var12 == 1) {
							func_020d1f0c(3, 0, 1, 0);
							func_020d1fd0(3, 0);
							SendSoundCommands_020d24c4(1);
						}
						while (ComputeCurrentKeys_ov016_0218ca70() != 0) {
							func_020c9778(0, 1);
						}
						while ((ComputeCurrentKeys_ov016_0218ca70() & 8) == 0) {
							func_020c9778(0, 1);
						}
						if (var12 == 1) {
							memset(gMovieLeftAudioBuffer_ov016_0219d0f0, 0, gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13 * 2);
							memset(gMovieRightAudioBuffer_ov016_0219d0ec, 0, gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13 * 2);
							CleanDataCache();
							gMovieDecodedAudioBlockCount_ov016_0219d110 = gMovieDecodedAudioBlockCount_ov016_0219d110 - gMoviePlayedAudioBlockCount_ov016_0219d108;
							gMoviePlayedAudioBlockCount_ov016_0219d108 = 0;
							gMovieAudioWritePosition_ov016_0219d0e8 = (int)gMovieDecodedAudioBlockCount_ov016_0219d110 * var13;
							if (gMovieAudioWritePosition_ov016_0219d0e8 == gMovieAudioBufferBlockCount_ov016_0219d0e4 * var13) {
								gMovieAudioWritePosition_ov016_0219d0e8 = 0;
							}
							func_ov016_0218bce8(func_ov016_0218e660(var11), var13);
						}
					} else if (var30 & 2) {
						var4 = true;
						break;
					}
				}
			}

#if defined(jpn)
			if (data_ov016_0219cfb4 == 1) {
#else
			if (data_ov016_0219d0c0 == 1) {
#endif
				int var31, var32, var33, var34;
				int var35;
				g_touchInput.RefreshState();
				g_touchInput.GetTouchPoint(&var1, &var2);
				var35 = (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) ? 1 : 0;
#if defined(jpn)
				var31 = 0x56; var32 = 0xb3; var33 = 0x67; var34 = 0x98;
#else
				switch (func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance())) {
				case 1:
					var31 = 0x4c; var32 = 0xbd; var33 = 0x67; var34 = 0x98;
					break;
				case 2:
					var31 = 0x4c; var32 = 0xbd; var33 = 0x5d; var34 = 0xa2;
					break;
				case 3:
					var31 = 0x42; var32 = 0xc7; var33 = 0x57; var34 = 0xa7;
					break;
				case 4:
					var31 = 0x56; var32 = 0xb3; var33 = 0x67; var34 = 0x98;
					break;
				case 5:
					var31 = 0x46; var32 = 0xc3; var33 = 0x5d; var34 = 0xa2;
					break;
				default:
					var31 = 0x4c; var32 = 0xbd; var33 = 0x67; var34 = 0x98;
					break;
				}
#endif
				if (var35) {
					if (var31 <= var1 && var1 <= var32 && var2 >= 0x88 && var2 <= 0x97) {
						var4 = true;
						break;
					}
					if (var33 <= var1 && var1 <= var34 && var2 >= 0x98 && var2 <= 0xa9) {
						var4 = true;
						break;
					}
				}
			}
			var5 = var5 + 1;
			if (var5 == var6) {
				break;
			}
		}

		if (!var4) {
			unsigned int var36;
			for (var36 = 0; var36 < 5; var36++) {
#if defined(jpn)
				func_ov016_0218bec4(var11);
#else
				func_ov016_0218bec4(var11, arg1);
#endif
			}
		}
		while (gIsMovieFramePresented_ov016_0219d0d4 == 0) {
		}
		if ((func_020c7dcc() & 0x40000000) || (func_020c7dcc() & 0x80000000)) {
			if (var12 == 1) {
				func_020d1f0c(3, 0, 1, 0);
				func_020d1fd0(3, 0);
				SendSoundCommands_020d24c4(1);
			}
		}
		CancelAlarm(&gMovieFrameAlarm_ov016_0219d118);
		data_ov016_0219d0c8->Free(gMovieLeftAudioBuffer_ov016_0219d0f0);
		data_ov016_0219d0c8->Free(gMovieRightAudioBuffer_ov016_0219d0ec);
		DeleteMovieDecoder_ov016_0218e640(var11);
		NitroVM_FinishRead((NitroVM*)var0);
#if defined(jpn)
		if (gPlayingMovieEntry_ov016_0219d0f4->unknown_10_ > -1) {
			StopStream_0203ad88(&gMusicManager_02109bf4, 0, 0);
			UpdateSound_020bbd9c();
		}
#else
		if (gPlayingMovieEntry_ov016_0219d0f4->unknown_12_ > -1) {
			if (gPlayingMovieEntry_ov016_0219d0f4->unknown_10_ != 0) {
				StopStream_0203ad88(&gMusicManager_02109bf4, 0, 0);
			} else {
				StopSequence_0203ac10(&gMusicManager_02109bf4, &data_ov016_0219d0cc, 0);
			}
			UpdateSound_020bbd9c();
		}
#endif
	}
}
}
