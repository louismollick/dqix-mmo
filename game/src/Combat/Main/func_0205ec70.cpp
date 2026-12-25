#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0205ec70_3 {
    unsigned short opcode_0_;
    short operand_2_;
    union {
        short unknown_0_[4];
        unsigned char unknown1_0_[4];
        int unknown2_0_;
        char* unknown3_0_;
    } operands_4_;
    Struct_0205ec70_3* pNext_c_;
};

struct Struct_0205ec70 {
    unsigned short opcode_0_;
    union {
        short unknown_0_;
        unsigned char unknown1_0_;
    } operand_2_;
    union {
        int unknown_0_[4];
        short unknown1_0_[8];
        unsigned char unknown2_0_[16];
    } operands_4_;
    Struct_0205ec70* pNext_14_;
    int nextDeferredAction_18_;
};

struct Struct_0205ec70_2 {
    int parameterIndex_0_;
    int packedOpcode_4_;
    int opcode_8_;
};

// USA: ParseConditionsAndActions_0205ec70
extern "C" ARM void ParseConditionsAndActions_0205ec70(SafeAllocator* allocator, int parameterCount, const Script::Parameter* parameters, Struct_0205ec70_3** outConditions, Struct_0205ec70** outActions) {
    Struct_0205ec70_3* lastCondition = 0;
    Struct_0205ec70* lastAction = 0;
    Struct_0205ec70_2 parseState;
    parseState.parameterIndex_0_ = 0;

    while (parseState.parameterIndex_0_ < parameterCount) {
        parseState.packedOpcode_4_ = parameters->ToInt();
        parameters++;
        parseState.opcode_8_ = parseState.packedOpcode_4_ >> 16;

        if (parseState.opcode_8_ < 100 || parseState.opcode_8_ >= 500) {
            Struct_0205ec70_3* condition = (Struct_0205ec70_3*)allocator->Allocate(sizeof(Struct_0205ec70_3));
            if (condition == 0) return;
            if (*outConditions == 0) *outConditions = condition;
            else lastCondition->pNext_c_ = condition;

            switch (parseState.opcode_8_) {
            case 29: {
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operands_4_.unknown_0_[0] = parseState.packedOpcode_4_;
                condition->operands_4_.unknown_0_[1] = (parameters++)->ToInt();
                int openedDoorFacingDegrees = (parameters++)->ToInt();
                float openedDoorFacingRadians = 3.14159274f * openedDoorFacingDegrees / 180.0f;
                if (openedDoorFacingRadians > 3.14159274f * 2.0f) openedDoorFacingRadians -= 3.14159274f * 2.0f;
                else if (openedDoorFacingRadians < 0.0f) openedDoorFacingRadians += 3.14159274f * 2.0f;
                condition->operand_2_ = (int)(4096.0f * openedDoorFacingRadians);
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 32:
            case 33: {
                int packedGestureIds = (parameters++)->ToInt();
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operands_4_.unknown1_0_[0] = (unsigned int)packedGestureIds >> 24;
                condition->operands_4_.unknown1_0_[1] = (unsigned int)packedGestureIds >> 16;
                condition->operands_4_.unknown1_0_[2] = (unsigned int)packedGestureIds >> 8;
                condition->operands_4_.unknown1_0_[3] = packedGestureIds;
                parseState.parameterIndex_0_ += 1;
                break;
            }
            case 44: case 47: case 48: case 49: case 70: case 73: case 75: case 76: case 83: case 90: case 500:
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                condition->operands_4_.unknown_0_[0] = (parameters++)->ToInt();
                parseState.parameterIndex_0_ += 1;
                break;
            case 85:
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                condition->operands_4_.unknown2_0_ = (parameters++)->ToInt();
                parseState.parameterIndex_0_ += 1;
                break;
            case 46: {
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                int packedStatThreshold = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[0] = packedStatThreshold >> 16;
                condition->operands_4_.unknown_0_[1] = packedStatThreshold;
                parseState.parameterIndex_0_ += 1;
                break;
            }
            case 66: {
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                int packedItemIdAndCount = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[0] = packedItemIdAndCount >> 16;
                condition->operands_4_.unknown_0_[1] = packedItemIdAndCount;
                parseState.parameterIndex_0_ += 1;
                break;
            }
            case 50:
            case 82: {
                unsigned short equipOpcode = parseState.opcode_8_;
                int packedTrousersAndArmIds = (parameters++)->ToInt();
                int packedShoesAndHelmetIds = (parameters++)->ToInt();
                int packedWeaponAndShieldIds = (parameters++)->ToInt();
                int accessoryId = (parameters++)->ToInt();
                condition->opcode_0_ = equipOpcode;
                condition->operand_2_ = 1;
                condition->operands_4_.unknown_0_[0] = parseState.packedOpcode_4_;
                condition->operands_4_.unknown_0_[1] = packedTrousersAndArmIds >> 16;
                condition->operands_4_.unknown_0_[2] = packedTrousersAndArmIds;
                condition->operands_4_.unknown_0_[3] = packedShoesAndHelmetIds >> 16;
                parseState.parameterIndex_0_ += 4;
                Struct_0205ec70_3* secondCondition = (Struct_0205ec70_3*)allocator->Allocate(sizeof(Struct_0205ec70_3));
                secondCondition->opcode_0_ = equipOpcode;
                secondCondition->operand_2_ = 2;
                secondCondition->operands_4_.unknown_0_[0] = packedShoesAndHelmetIds;
                secondCondition->operands_4_.unknown_0_[1] = packedWeaponAndShieldIds >> 16;
                secondCondition->operands_4_.unknown_0_[2] = packedWeaponAndShieldIds;
                secondCondition->operands_4_.unknown_0_[3] = accessoryId;
                condition->pNext_c_ = secondCondition;
                condition = secondCondition;
                break;
            }
            case 69:
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                condition->operands_4_.unknown3_0_ = (char*)allocator->Allocate(11);
                memcpy(condition->operands_4_.unknown3_0_, (parameters++)->ToString(), 11);
                parseState.parameterIndex_0_ += 1;
                break;
            case 52: case 55: case 62: case 63: {
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                int packedFlagOrQuestCheck = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[0] = packedFlagOrQuestCheck >> 16;
                condition->operands_4_.unknown_0_[1] = packedFlagOrQuestCheck;
                parseState.parameterIndex_0_ += 1;
                break;
            }
            case 53: case 54: case 56: case 57: case 58: case 59: case 60: case 61: {
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                int packedQuestIdAndState = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[0] = packedQuestIdAndState >> 16;
                condition->operands_4_.unknown_0_[1] = packedQuestIdAndState;
                int packedExtraOperands = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[2] = packedExtraOperands >> 16;
                condition->operands_4_.unknown_0_[3] = packedExtraOperands;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 64:
            case 65: {
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operands_4_.unknown_0_[0] = parseState.packedOpcode_4_;
                int packedMiddleFlagIndices = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[1] = packedMiddleFlagIndices >> 16;
                condition->operands_4_.unknown_0_[2] = packedMiddleFlagIndices;
                int packedLastFlagIndex = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[3] = packedLastFlagIndex >> 16;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 74:
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = (parameters++)->ToInt();
                parseState.parameterIndex_0_ += 1;
                break;
            case 78: {
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                int packedCounterCheck = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[0] = packedCounterCheck >> 16;
                condition->operands_4_.unknown_0_[1] = packedCounterCheck;
                int comparisonMode = (parameters++)->ToInt();
                condition->operands_4_.unknown_0_[2] = comparisonMode;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 79:
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operands_4_.unknown1_0_[0] = parseState.packedOpcode_4_;
                condition->operand_2_ = (parameters++)->ToInt();
                parseState.parameterIndex_0_ += 1;
                break;
            case 91:
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operands_4_.unknown1_0_[0] = parseState.packedOpcode_4_;
                condition->operand_2_ = (parameters++)->ToInt();
                parseState.parameterIndex_0_ += 1;
                break;
            default:
                condition->opcode_0_ = parseState.opcode_8_;
                condition->operand_2_ = parseState.packedOpcode_4_;
                break;
            }

            condition->pNext_c_ = 0;
            lastCondition = condition;
        } else {
            Struct_0205ec70* action = (Struct_0205ec70*)allocator->Allocate(sizeof(Struct_0205ec70));
            if (action == 0) return;
            if (*outActions == 0) *outActions = action;
            else lastAction->pNext_14_ = action;

            switch (parseState.opcode_8_) {
            case 116: case 117: case 118: case 130: case 131: case 133: case 134: case 135: case 138:
            case 144: case 149: case 150: case 155: case 158: case 159: case 176: case 177: case 179:
            case 180: case 226: case 230: case 232:
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                action->operands_4_.unknown1_0_[0] = (parameters++)->ToInt() >> 16;
                parseState.parameterIndex_0_ += 1;
                break;
            case 122: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                float entryX = (parameters++)->ToFloat();
                float entryY = (parameters++)->ToFloat();
                float entryZ = (parameters++)->ToFloat();
                action->operands_4_.unknown_0_[0] = (int)(entryX > 0 ? entryX * 4096.0f + 0.5f : entryX * 4096.0f - 0.5f);
                action->operands_4_.unknown_0_[1] = (int)(entryY > 0 ? entryY * 4096.0f + 0.5f : entryY * 4096.0f - 0.5f);
                action->operands_4_.unknown_0_[2] = (int)(entryZ > 0 ? entryZ * 4096.0f + 0.5f : entryZ * 4096.0f - 0.5f);
                parseState.parameterIndex_0_ += 3;
                break;
            }
            case 132: case 148: case 214:
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                action->operands_4_.unknown1_0_[0] = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[1] = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[2] = (parameters++)->ToInt();
                parseState.parameterIndex_0_ += 3;
                break;
            case 123: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                float entryFacing = (parameters++)->ToFloat();
                action->operands_4_.unknown1_0_[0] = (short)(entryFacing > 0 ? (short)(entryFacing * 4096.0f + 0.5f) : (short)(entryFacing * 4096.0f - 0.5f));
                parseState.parameterIndex_0_ += 1;
                break;
            }
            case 108: case 109: case 136: case 152: case 153: case 154: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operands_4_.unknown1_0_[0] = parseState.packedOpcode_4_;
                action->operands_4_.unknown1_0_[1] = (parameters++)->ToInt();
                int doorFacingDegrees = (parameters++)->ToInt();
                float doorFacingRadians = 3.14159274f * doorFacingDegrees / 180.0f;
                if (doorFacingRadians > 3.14159274f * 2.0f) doorFacingRadians -= 3.14159274f * 2.0f;
                else if (doorFacingRadians < 0.0f) doorFacingRadians += 3.14159274f * 2.0f;
                action->operand_2_.unknown_0_ = (int)(4096.0f * doorFacingRadians);
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 139:
            case 140:
                action->opcode_0_ = parseState.opcode_8_;
                action->operands_4_.unknown_0_[0] = (parameters++)->ToInt();
                parseState.parameterIndex_0_ += 1;
                break;
            case 143: {
                action->opcode_0_ = parseState.opcode_8_;
                int boxMaxX = (int)((parameters++)->ToFloat() * 4096.0f);
                int boxMaxY = (int)((parameters++)->ToFloat() * 4096.0f);
                int boxMaxZ = (int)((parameters++)->ToFloat() * 4096.0f);
                int boxMinX = (int)((parameters++)->ToFloat() * 4096.0f);
                int boxMinY = (int)((parameters++)->ToFloat() * 4096.0f);
                int boxMinZ = (int)((parameters++)->ToFloat() * 4096.0f);
                int boxAngleDeg = (parameters++)->ToInt();
                action->operand_2_.unknown_0_ = 1;
                action->operands_4_.unknown_0_[0] = (unsigned short)parseState.packedOpcode_4_;
                action->operands_4_.unknown_0_[1] = boxMaxX;
                action->operands_4_.unknown_0_[2] = boxMaxY;
                action->operands_4_.unknown_0_[3] = boxMaxZ;
                Struct_0205ec70* secondAction = (Struct_0205ec70*)allocator->Allocate(sizeof(Struct_0205ec70));
                secondAction->opcode_0_ = action->opcode_0_;
                secondAction->operand_2_.unknown_0_ = 2;
                secondAction->operands_4_.unknown_0_[3] = boxAngleDeg;
                secondAction->operands_4_.unknown_0_[0] = boxMinX;
                secondAction->operands_4_.unknown_0_[1] = boxMinY;
                secondAction->operands_4_.unknown_0_[2] = boxMinZ;
                action->pNext_14_ = secondAction;
                action->nextDeferredAction_18_ = 0;
                action = secondAction;
                parseState.parameterIndex_0_ += 7;
                break;
            }
            case 156:
            case 157: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                int packedItemSwap = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[0] = packedItemSwap >> 16;
                action->operands_4_.unknown1_0_[1] = packedItemSwap;
                parseState.parameterIndex_0_ += 1;
                break;
            }
            case 167: case 168: case 169: case 171: case 172: case 174: case 196: case 200: case 201:
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown1_0_ = parseState.packedOpcode_4_;
                action->operands_4_.unknown2_0_[0] = (parameters++)->ToInt() >> 16;
                parseState.parameterIndex_0_ += 1;
                break;
            case 178: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown1_0_ = parseState.packedOpcode_4_;
                int packedMapTypeAndQuality = (parameters++)->ToInt();
                action->operands_4_.unknown2_0_[0] = packedMapTypeAndQuality >> 16;
                action->operands_4_.unknown2_0_[1] = packedMapTypeAndQuality;
                action->operands_4_.unknown1_0_[1] = (parameters++)->ToInt();
                int packedMapLocation = (parameters++)->ToInt();
                action->operands_4_.unknown2_0_[4] = packedMapLocation >> 16;
                parseState.parameterIndex_0_ += 3;
                break;
            }
            case 188: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                int packedCounterChange = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[0] = packedCounterChange >> 16;
                action->operands_4_.unknown1_0_[1] = packedCounterChange;
                int counterOperation = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[2] = counterOperation;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 189:
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown1_0_ = (unsigned short)parseState.packedOpcode_4_ != 0;
                break;
            case 190: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                int packedCounterAndRandomLow = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[0] = packedCounterAndRandomLow >> 16;
                action->operands_4_.unknown1_0_[1] = packedCounterAndRandomLow;
                int randomHigh = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[2] = randomHigh;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 195:
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown1_0_ = parseState.packedOpcode_4_;
                action->operands_4_.unknown2_0_[0] = (parameters++)->ToInt() >> 16;
                parseState.parameterIndex_0_ += 1;
                break;
            case 207: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                int packedFirstNPCIndices = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[0] = packedFirstNPCIndices >> 16;
                action->operands_4_.unknown1_0_[1] = packedFirstNPCIndices;
                int packedLastNPCIndices = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[2] = packedLastNPCIndices >> 16;
                action->operands_4_.unknown1_0_[3] = packedLastNPCIndices;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 213: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operands_4_.unknown1_0_[0] = parseState.packedOpcode_4_;
                int packedCureAndRecoveryAmount = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[1] = packedCureAndRecoveryAmount >> 16;
                action->operands_4_.unknown1_0_[2] = packedCureAndRecoveryAmount;
                int recoveryTargetMode = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[3] = recoveryTargetMode;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 215: {
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                int packedFirstStopIds = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[0] = packedFirstStopIds >> 16;
                action->operands_4_.unknown1_0_[1] = packedFirstStopIds;
                int packedLastStopIds = (parameters++)->ToInt();
                action->operands_4_.unknown1_0_[2] = packedLastStopIds >> 16;
                action->operands_4_.unknown1_0_[3] = packedLastStopIds;
                parseState.parameterIndex_0_ += 2;
                break;
            }
            case 220:
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = (parseState.packedOpcode_4_ & 0xff00) >> 8;
                action->operands_4_.unknown2_0_[0] = parseState.packedOpcode_4_;
                break;
            default:
                action->opcode_0_ = parseState.opcode_8_;
                action->operand_2_.unknown_0_ = parseState.packedOpcode_4_;
                break;
            }

            action->pNext_14_ = 0;
            action->nextDeferredAction_18_ = 0;
            lastAction = action;
        }

        parseState.parameterIndex_0_++;
    }
}
