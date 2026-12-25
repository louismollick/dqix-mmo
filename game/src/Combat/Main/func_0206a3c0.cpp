#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/EntryGetterTypes.h"
#include "std_library_functions.h"

#if defined(jpn)
#define data_020f0934 data_020f0a2c
#define data_020f093d data_020f0a54
#define data_020f0943 data_020f0a5a
#define data_020f0949 data_020f0abb
#define data_020f0950 data_020f0ac2
#define data_020f0956 data_020f0ac8
#define data_020f095c data_020f0ace
#define data_020f0963 data_020f0ad5
#define data_020f096a data_020f0adc
#define data_020f0972 data_020f0ae4
extern const char data_020e88a5[][3];
extern const unsigned short data_020e884a[];
#endif

struct NPCManager_0203dce4_2;
struct NPC_0203de84_2;
struct SoundEffectManager_02108760;
struct Struct_0203de84 { int unknown_0_[3]; };
extern "C" NPCManager_0203dce4_2* GetNPCManager_0203cf4c();
extern "C" NPC_0203dce4* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2*, int);
extern "C" void GetNPCPosition_020406f8(Struct_0203de84*, NPC_0203de84_2*);
extern "C" int StringStartsWith_020d857c(signed char*, signed char*);
extern "C" int StringStartsWithIgnoreCase_020d85dc(const char*, const char*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" int ParseDecimal_02005a94(const char*);
extern "C" void SetMessageWindowRect_02042b98(void*, int, int, int, int);
extern const char data_020f0934[], data_020f093d[], data_020f0943[], data_020f0949[];
extern const char data_020f0950[], data_020f0956[], data_020f095c[], data_020f0963[];
extern const char data_020f096a[], data_020f0972[];

struct Struct_0206a3c0
{
#if defined(jpn)
    char unknown_0_[0x708];
#else
    char unknown1_0_[0x838];
#endif
    int npcIndex_838_;
    int savedNPCFacing_83c_;
    int unknown_840_;
    int npcTargetFacing_844_;
    char unknown_848_[0x18];
    int characterWidth_860_;
    int lineHeight_864_;
    char unknown_868_[0x14];
    unsigned short textColor_87c_;
#if defined(jpn)
    char unknown_74e_[0x39];
#else
    char unknown_87e_[0xdb];
#endif
    unsigned char markTicksLeft_959_;
    char unknown_95a_[2];
    unsigned char isQuestionMark_95c_;
#if defined(jpn)
    char unknown_78b_[0x56];
#else
    char unknown_95d_[0x54];
#endif
    unsigned char isFrameVisible_9b1_;
    char unknown_9b2_[4];
    unsigned char isTurningNPC_9b6_;
    unsigned char isMarkVisible_9b7_;
    unsigned char isTextCentered_9b8_;
    char unknown_9b9_[2];
    unsigned char unknown_9bb_;
};
struct Struct_0206a3c0_2
{
#if defined(jpn)
    char unknown_0_[0x874];
#else
    char unknown1_0_[0x9a4];
#endif
    int lineCount_9a4_;
#if defined(jpn)
    char unknown_878_[0x788];
#else
    char unknown_9a8_[0x658];
#endif
    Struct_0206a3c0 unknown_1000_;
};

// JPN: ApplyMessageStartTags_0206a3c0
// USA: ApplyMessageStartTags_0206a3c0
extern "C" ARM const char* ApplyMessageStartTags_0206a3c0(Struct_0206a3c0_2* window, const char* text)
{
    unsigned char isTagFound = 1;
    window->unknown_1000_.isTurningNPC_9b6_ = (unsigned char)isTagFound;
    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    NPC_0203dce4* npc = GetNPCByIndex_0203dce4(GetNPCManager_0203cf4c(), window->unknown_1000_.npcIndex_838_);
    if (currentLeader != NULL && npc != NULL)
    {
        Struct_0203de84 leaderPosition;
        Struct_0203de84 npcPosition;
        Struct_0203de84 outPosition;
        leaderPosition = *(Struct_0203de84*)&currentLeader->obj3D_.position_;
        GetNPCPosition_020406f8(&outPosition, (NPC_0203de84_2*)npc);
        npcPosition = outPosition;
        window->unknown_1000_.npcTargetFacing_844_ = fix32ReduceAngle0To2Pi(fix32_Atan2(leaderPosition.unknown_0_[0] - npcPosition.unknown_0_[0], leaderPosition.unknown_0_[2] - npcPosition.unknown_0_[2]));
        window->unknown_1000_.isTurningNPC_9b6_ = 1;
    }
    window->unknown_1000_.markTicksLeft_959_ = 0;
    window->unknown_1000_.isMarkVisible_9b7_ = 0;
    while (isTagFound)
    {
        if (StringStartsWith_020d857c((signed char*)text, (signed char*)data_020f0934))
        {
            window->unknown_1000_.npcTargetFacing_844_ = window->unknown_1000_.savedNPCFacing_83c_;
            window->unknown_1000_.isTurningNPC_9b6_ = 0;
            text += 8;
        }
        else if (StringStartsWith_020d857c((signed char*)text, (signed char*)data_020f093d))
        {
            window->unknown_1000_.markTicksLeft_959_ = 60;
            window->unknown_1000_.isMarkVisible_9b7_ = 1;
            window->unknown_1000_.isQuestionMark_95c_ = 0;
            text += 5;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 6, 0);
        }
        else if (StringStartsWith_020d857c((signed char*)text, (signed char*)data_020f0943))
        {
            window->unknown_1000_.markTicksLeft_959_ = 60;
            window->unknown_1000_.isMarkVisible_9b7_ = 1;
            window->unknown_1000_.isQuestionMark_95c_ = 1;
            text += 5;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 28, 0);
        }
        else if (StringStartsWithIgnoreCase_020d85dc(text, data_020f0949))
        {
            unsigned char isRectIncomplete;
            int rectOffset = 6;
            int rectTagEnd = rectOffset;
            isRectIncomplete = 0;
            while (text[rectTagEnd] != '>')
            {
                if (text[rectTagEnd] == 0) return text + rectTagEnd;
                rectTagEnd++;
            }
            int x = ParseDecimal_02005a94(text + 6);
            while (text[rectOffset] != ',')
            {
                if (text[rectOffset] == '>')
                {
                    text += rectOffset + 1;
                    isRectIncomplete = 1;
                    break;
                }
                rectOffset++;
            }
            if (isRectIncomplete) return text;
            rectOffset++;
            int y = ParseDecimal_02005a94(text + rectOffset);
            while (text[rectOffset] != ',')
            {
                if (text[rectOffset] == '>')
                {
                    text += rectOffset + 1;
                    isRectIncomplete = 1;
                    break;
                }
                rectOffset++;
            }
            if (isRectIncomplete) return text;
            rectOffset++;
            int width = ParseDecimal_02005a94(text + rectOffset);
            while (text[rectOffset] != ',')
            {
                if (text[rectOffset] == '>')
                {
                    text += rectOffset + 1;
                    isRectIncomplete = 1;
                    break;
                }
                rectOffset++;
            }
            if (isRectIncomplete) return text;
            int height = ParseDecimal_02005a94(text + (rectOffset + 1));
            if (x < 0) x = 0;
            if (x > 256) x = 256;
            if (y < 0) y = 0;
            if (y > 192) y = 192;
            if (width < 0) width = 256 - x;
            if (width > 256) width = 256 - x;
            if (height < 0) height = 192 - y;
            if (height > 192) height = 192 - y;
            SetMessageWindowRect_02042b98(window, x, y, width, height);
            text += rectTagEnd + 1;
        }
        else if (StringStartsWithIgnoreCase_020d85dc(text, data_020f0950))
        {
            window->unknown_1000_.isFrameVisible_9b1_ = 0;
            text += 5;
        }
        else if (StringStartsWithIgnoreCase_020d85dc(text, data_020f0956))
        {
            window->unknown_1000_.isTextCentered_9b8_ = 1;
            text += 5;
        }
        else if (StringStartsWithIgnoreCase_020d85dc(text, data_020f095c))
        {
            int lineCountTagEnd = 6;
            int lineCount = ParseDecimal_02005a94(text + 6);
            while (text[lineCountTagEnd] != '>')
            {
                if (text[lineCountTagEnd] == 0) return text + lineCountTagEnd;
                lineCountTagEnd++;
            }
            if (lineCount < 1) lineCount = 1;
            window->lineCount_9a4_ = lineCount;
            text += lineCountTagEnd + 1;
        }
        else if (StringStartsWithIgnoreCase_020d85dc(text, data_020f0963))
        {
            int glyphSizeOffset = 6;
            int glyphSizeTagEnd = glyphSizeOffset;
            while (text[glyphSizeTagEnd] != '>')
            {
                if (text[glyphSizeTagEnd] == 0) return text + glyphSizeTagEnd;
                glyphSizeTagEnd++;
            }
            int characterWidth = ParseDecimal_02005a94(text + 6);
            if (characterWidth <= 0) characterWidth = 12;
            while (text[glyphSizeOffset] != ',')
            {
                if (text[glyphSizeOffset] == '>')
                {
                    text += glyphSizeOffset + 1;
                    break;
                }
                glyphSizeOffset++;
            }
            int lineHeight = ParseDecimal_02005a94(text + (glyphSizeOffset + 1));
            if (lineHeight <= 0) lineHeight = 16;
            window->unknown_1000_.characterWidth_860_ = characterWidth;
            window->unknown_1000_.lineHeight_864_ = lineHeight;
            text += glyphSizeTagEnd + 1;
        }
        else if (StringStartsWithIgnoreCase_020d85dc(text, data_020f096a))
        {
            int colorOffset = 7;
            int colorTagEnd = colorOffset;
            while (text[colorTagEnd] != '>')
            {
                if (text[colorTagEnd] == 0) return text + colorTagEnd;
                colorTagEnd++;
            }
            unsigned char isColorTagConsumed = 0;
#if defined(jpn)
            char colorCode[3] = {};
            signed char colorIndex = 0;
            memcpy(colorCode, text + 7, 2);
            for (; data_020e88a5[colorIndex][0]; colorIndex++) {
                if (memcmp(colorCode, data_020e88a5[colorIndex], 2) == 0) {
                    window->unknown_1000_.textColor_87c_ = data_020e884a[colorIndex];
                    text += colorTagEnd + 1;
                    isColorTagConsumed = 1;
                    break;
                }
            }
            if (isColorTagConsumed) continue;
#endif
            int red = ParseDecimal_02005a94(text + 7);
            if (red < 0) red = 255;
            if (red > 255) red = 255;
            while (text[colorOffset] != ',')
            {
                if (text[colorOffset] == '>')
                {
                    text += colorOffset + 1;
                    isColorTagConsumed = 1;
                    break;
                }
                colorOffset++;
            }
            if (isColorTagConsumed) continue;
            colorOffset++;
            int green = ParseDecimal_02005a94(text + colorOffset);
            if (green < 0) green = 255;
            if (green > 255) green = 255;
            while (text[colorOffset] != ',')
            {
                if (text[colorOffset] == '>')
                {
                    text += colorOffset + 1;
                    isColorTagConsumed = 1;
                    break;
                }
                colorOffset++;
            }
            if (isColorTagConsumed) continue;
            int blue = ParseDecimal_02005a94(text + (colorOffset + 1));
            if (blue < 0) blue = 255;
            if (blue > 255) blue = 255;
            window->unknown_1000_.textColor_87c_ = (red >> 3) | ((green >> 3) << 5) | ((blue >> 3) << 10);
            text += colorTagEnd + 1;
        }
        else if (StringStartsWithIgnoreCase_020d85dc(text, data_020f0972))
        {
            window->unknown_1000_.unknown_9bb_ = 0;
            text += 6;
        }
        else isTagFound = 0;
    }
    return text;
}

#if defined(jpn)
#undef SetMessageWindowRect_02042b98
#undef data_020f0934
#undef data_020f093d
#undef data_020f0943
#undef data_020f0949
#undef data_020f0950
#undef data_020f0956
#undef data_020f095c
#undef data_020f0963
#undef data_020f096a
#undef data_020f0972
#endif
