#include <globaldefs.h>

struct ActionEffectList_ov024_021f6a1c;
extern "C" void AppendActionEffect_ov024_021f6a1c(struct ActionEffectList_ov024_021f6a1c* effects, void* effect);

struct Struct_ov024_021fd088 { unsigned int unknown_0_[3]; };

// USA: AppendStatusChanceEffect_ov024_021fd088
extern "C" ARM void AppendStatusChanceEffect_ov024_021fd088(void* tacticAI, float statusChance, int statusEffect) {
	char* tacticAIBytes = (char*)tacticAI;
	struct Struct_ov024_021fd088 effect = *(struct Struct_ov024_021fd088*)(tacticAIBytes + 0x65c);
	short amount = *(short*)(*(char**)(tacticAIBytes + 0x64c) + 0x32);
	*(float*)&effect.unknown_0_[0] = (float)amount;
	unsigned char effectChance = ((unsigned char*)&effect)[7];
	((unsigned char*)&effect)[4] = (unsigned char)statusEffect;
	int scaledChance = (int)((float)effectChance * statusChance / 100.0f);
	((unsigned char*)&effect)[8] = 5;
	((unsigned char*)&effect)[7] = (unsigned char)scaledChance;
	AppendActionEffect_ov024_021f6a1c((struct ActionEffectList_ov024_021f6a1c*)*(void**)(tacticAIBytes + 0x658), &effect);
}
