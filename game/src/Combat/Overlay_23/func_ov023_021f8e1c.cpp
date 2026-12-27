#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Graphics/SPRSprite.h"


struct Struct_ov023_021f8e1c {
    int x_0_;
    int y_4_;
    int z_8_;
};

static inline const Struct_ov023_021f8e1c* inline_ov023_021f8e1c_35(const Struct_ov023_021f8e1c& arg0) { return &arg0; }

class Struct_ov023_021f8e1c_3 {
public:
    virtual void inline_ov023_021f8e1c_36(); virtual void inline_ov023_021f8e1c_37(); virtual void inline_ov023_021f8e1c_38(); virtual void inline_ov023_021f8e1c_39();
    virtual void inline_ov023_021f8e1c_40(); virtual void inline_ov023_021f8e1c_43(); virtual void inline_ov023_021f8e1c_44(); virtual void inline_ov023_021f8e1c_45();
    virtual Struct_ov023_021f8e1c inline_ov023_021f8e1c_46();
    virtual void inline_ov023_021f8e1c_47(); virtual void inline_ov023_021f8e1c_48(); virtual void inline_ov023_021f8e1c_49(); virtual void inline_ov023_021f8e1c_50();
    virtual void inline_ov023_021f8e1c_51(); virtual void inline_ov023_021f8e1c_52(); virtual void inline_ov023_021f8e1c_53();
    virtual int inline_ov023_021f8e1c_54();
    virtual void inline_ov023_021f8e1c_55();
    virtual int inline_ov023_021f8e1c_56();
    virtual void inline_ov023_021f8e1c_57(); virtual void inline_ov023_021f8e1c_58(); virtual void inline_ov023_021f8e1c_59(); virtual void inline_ov023_021f8e1c_60();
    virtual void inline_ov023_021f8e1c_61(); virtual void inline_ov023_021f8e1c_62(); virtual void inline_ov023_021f8e1c_63(); virtual void inline_ov023_021f8e1c_64();
    virtual void inline_ov023_021f8e1c_65(); virtual void inline_ov023_021f8e1c_66(); virtual void inline_ov023_021f8e1c(); virtual void inline_ov023_021f8e1c_2();
    virtual void inline_ov023_021f8e1c_3();
    virtual int inline_ov023_021f8e1c_4();
    virtual void inline_ov023_021f8e1c_5(); virtual void inline_ov023_021f8e1c_6(); virtual void inline_ov023_021f8e1c_7(); virtual void inline_ov023_021f8e1c_8();
    virtual void inline_ov023_021f8e1c_9(); virtual void inline_ov023_021f8e1c_10(); virtual void inline_ov023_021f8e1c_11(); virtual void inline_ov023_021f8e1c_12();
    virtual void inline_ov023_021f8e1c_13(); virtual void inline_ov023_021f8e1c_14(); virtual void inline_ov023_021f8e1c_15(); virtual void inline_ov023_021f8e1c_16();
    virtual void inline_ov023_021f8e1c_17(); virtual void inline_ov023_021f8e1c_18(); virtual void inline_ov023_021f8e1c_19(); virtual void inline_ov023_021f8e1c_20();
    virtual void inline_ov023_021f8e1c_21(); virtual void inline_ov023_021f8e1c_22(); virtual void inline_ov023_021f8e1c_23(); virtual void inline_ov023_021f8e1c_24();
    virtual void inline_ov023_021f8e1c_25(); virtual void inline_ov023_021f8e1c_26(); virtual void inline_ov023_021f8e1c_27(); virtual void inline_ov023_021f8e1c_28();
    virtual void inline_ov023_021f8e1c_29(); virtual void inline_ov023_021f8e1c_30(); virtual void inline_ov023_021f8e1c_31(); virtual void inline_ov023_021f8e1c_32();

    virtual void inline_ov023_021f8e1c_33();
    virtual int inline_ov023_021f8e1c_34();

    char unknown_4_[0x2c];
    short touchOffsetX_30_;
    short touchOffsetY_32_;
};

struct Struct_ov023_021f8e1c_2 {
    char unknown_0_[6];
    unsigned short id_6_;
    char unknown_8_[4];
    unsigned char flags_c_;
    char unknown_d_[0x13];
    unsigned short* pCells_20_;
    unsigned short rowCount_24_;
    unsigned short columnCount_26_;
    unsigned short cursorRow_28_;
    unsigned short cursorColumn_2a_;
    Struct_ov023_021f8e1c unknown_2c_;
    int isCursorUpdatePending_38_;
    unsigned short xScriptEntryId_3c_;
    unsigned short yScriptEntryId_3e_;
    unsigned short confirmCallbackIndex_40_;
    unsigned short confirmScriptEntryId_42_;
    unsigned short cancelScriptEntryId_44_;
    unsigned short cancelCallbackIndex_46_;
    unsigned short pageChangeCallbackIndex_48_;
    unsigned short selectCallbackIndex_4a_;
    unsigned short upCallbackIndex_4c_;
    unsigned short downCallbackIndex_4e_;
    unsigned short yCallbackIndex_50_;
    unsigned short xCallbackIndex_52_;
    unsigned short rightCallbackIndex_54_;
    unsigned short leftCallbackIndex_56_;
    unsigned short lCallbackIndex_58_;
    unsigned short rCallbackIndex_5a_;
    short page_5c_;
    short pageCount_5e_;
    unsigned char isCursorWrapped_60_;
    unsigned char hasConfirmSound_61_;
    unsigned char isXConfirm_62_;
};

struct Struct_ov011_02184a00;
struct Menu_ov011_02184bd8;
struct Menu_ov011_02184bcc;
struct MenuObject_ov004_02153978;
struct Struct_02047a5c;
struct Struct_02047a3c;
struct SoundEffectManager_02108760;

extern "C" unsigned short GetActiveMenuGrid_ov011_02184a00(struct Struct_ov011_02184a00* menu);
extern "C" int ReadBrightnessRegister_020c39c8(volatile unsigned short* reg);
extern "C" void* GetMenuObjectSprite_ov023_021f7318(void* object);
extern "C" unsigned short GetMenuTextLabelDrawnWidth_ov023_021f8c50(unsigned char* label);
extern "C" unsigned short GetMenuTextLabelDrawnHeight_ov023_021f8c60(unsigned char* label);
extern "C" unsigned int GetMenuObjectId_ov023_021f6f08(struct MenuObject_ov004_02153978* object);
extern "C" int IsMenuGridRefreshPending_ov011_02184bd8(struct Menu_ov011_02184bd8* menu);
extern "C" void ClearMenuGridRefreshPending_ov011_02184bcc(struct Menu_ov011_02184bcc* menu);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void* FindMenuWindowForText_ov023_021f9cb8(void* grid, void* menu, void* textObject);

extern "C" void __clear(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" void StartMenuCallback_ov011_02184a40(void* menu, int callbackIndex);
extern "C" int GetMenuGridCursorIndex_ov023_021f9bc8(void* grid);
extern "C" Struct_ov023_021f8e1c_3* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" void HighlightMenuTextLabel_ov023_021f88b8(void* window, void* menu, int textLabelId);
extern "C" Struct_ov023_021f8e1c GetMenuTextPosition_ov023_021f8b78(void* textObject, void* menu);
extern "C" void MoveMenuCursorToSelection_ov023_021f98e0(void* grid, void* menu);
extern "C" int GetTouchedPageStep_ov023_021f9da8(void* grid, void* menu, int touchX, int touchY);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern unsigned int gMenuDirectionRepeatTimer_ov023_021fff24;
extern const unsigned short data_ov023_021fd922[];

static inline int inline_ov023_021f8e1c_41() { return ReadBrightnessRegister_020c39c8((volatile unsigned short*)0x400006c); }
static inline int inline_ov023_021f8e1c_42() { return ReadBrightnessRegister_020c39c8((volatile unsigned short*)0x400106c); }

// USA: UpdateMenuGrid_ov023_021f8e1c
extern "C" ARM void UpdateMenuGrid_ov023_021f8e1c(Struct_ov023_021f8e1c_2* grid, void* menu) {
    if (grid->id_6_ != GetActiveMenuGrid_ov011_02184a00((struct Struct_ov011_02184a00*)menu)) {
        return;
    }
    if (grid->flags_c_ & 0x10) {
        return;
    }
    GetMenuGridCursorIndex_ov023_021f9bc8(grid);

    int cursorRow;
    int pageChange;
    int cellIndex;
    int isScreenFaded = 0;
    if (inline_ov023_021f8e1c_41() != 0 && inline_ov023_021f8e1c_42() != 0) {
        isScreenFaded = 1;
    }

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    int isConfirmed = 0;
    cursorRow = grid->cursorRow_28_;
    int cursorColumn = grid->cursorColumn_2a_;

    unsigned short keyScriptEntryIds[5];
    __clear(keyScriptEntryIds, sizeof(keyScriptEntryIds));
    keyScriptEntryIds[1] = grid->yScriptEntryId_3e_;
    keyScriptEntryIds[2] = grid->xScriptEntryId_3c_;
    unsigned short keyCallbackIndices[5];
    keyCallbackIndices[0] = grid->selectCallbackIndex_4a_;
    keyCallbackIndices[1] = grid->yCallbackIndex_50_;
    keyCallbackIndices[2] = grid->xCallbackIndex_52_;
    keyCallbackIndices[3] = grid->lCallbackIndex_58_;
    keyCallbackIndices[4] = grid->rCallbackIndex_5a_;

    if (!isScreenFaded) {
        for (int i = 0; i < 5; i++) {
            if (g_keyManager.TestKeysPressed(data_ov023_021fd922[i])) {
                int hasAction = 0;
                if (keyScriptEntryIds[i] != 0) {
                    QueueMenuScriptEntry_ov011_021848a0(menu, keyScriptEntryIds[i]);
                    hasAction = 1;
                }
                if (keyCallbackIndices[i] != 0) {
                    StartMenuCallback_ov011_02184a40(menu, keyCallbackIndices[i]);
                    hasAction = 1;
                }
                if (hasAction) {
                    return;
                }
            }
        }
    }

    int isXConfirmPressed = 0;
    if (grid->isXConfirm_62_ != 0) {
        if (g_keyManager.TestKeysPressed(0x400)) {
            isXConfirmPressed = 1;
        }
    }
    if (g_keyManager.TestKeysPressed(1) || isXConfirmPressed) {
        isConfirmed = 1;
    }
    int isUpPressed = g_keyManager.TestKeysPressed(0x40);
    int isDownPressed = g_keyManager.TestKeysPressed(0x80);
    int isLeftPressed = g_keyManager.TestKeysPressed(0x20);
    int isRightPressed = g_keyManager.TestKeysPressed(0x10);

    if (isConfirmed == 0) {
        unsigned int deltaTime = GameState::GetInstance()->GetEffectiveDeltaTime();
        if (g_keyManager.TestKeysHeld(0x40)) {
            if (gMenuDirectionRepeatTimer_ov023_021fff24 < deltaTime) {
                isUpPressed = 1;
            } else {
                gMenuDirectionRepeatTimer_ov023_021fff24 -= deltaTime;
            }
        } else if (g_keyManager.TestKeysHeld(0x80)) {
            if (gMenuDirectionRepeatTimer_ov023_021fff24 < deltaTime) {
                isDownPressed = 1;
            } else {
                gMenuDirectionRepeatTimer_ov023_021fff24 -= deltaTime;
            }
        } else if (g_keyManager.TestKeysHeld(0x20)) {
            if (gMenuDirectionRepeatTimer_ov023_021fff24 < deltaTime) {
                isLeftPressed = 1;
            } else {
                gMenuDirectionRepeatTimer_ov023_021fff24 -= deltaTime;
            }
        } else if (g_keyManager.TestKeysHeld(0x10)) {
            if (gMenuDirectionRepeatTimer_ov023_021fff24 < deltaTime) {
                isRightPressed = 1;
            } else {
                gMenuDirectionRepeatTimer_ov023_021fff24 -= deltaTime;
            }
        } else {
            gMenuDirectionRepeatTimer_ov023_021fff24 = 500;
        }
    }

    int hasCursorMoved = 0;
    if (isUpPressed) {
        cursorRow--;
        if (grid->upCallbackIndex_4c_ != 0) {
            StartMenuCallback_ov011_02184a40(menu, grid->upCallbackIndex_4c_);
            return;
        }
    } else if (isDownPressed) {
        cursorRow++;
        if (grid->downCallbackIndex_4e_ != 0) {
            StartMenuCallback_ov011_02184a40(menu, grid->downCallbackIndex_4e_);
            return;
        }
    } else if (isLeftPressed) {
        cursorColumn--;
        if (grid->leftCallbackIndex_56_ != 0) {
            StartMenuCallback_ov011_02184a40(menu, grid->leftCallbackIndex_56_);
            return;
        }
    } else if (isRightPressed) {
        cursorColumn++;
        if (grid->rightCallbackIndex_54_ != 0) {
            StartMenuCallback_ov011_02184a40(menu, grid->rightCallbackIndex_54_);
            return;
        }
    }

    pageChange = 0;
    if (grid->isCursorWrapped_60_ != 0) {
        int firstRow;
        for (firstRow = 0; firstRow < grid->rowCount_24_; firstRow++) {
            if (grid->pCells_20_[firstRow * grid->columnCount_26_ + grid->cursorColumn_2a_] != 0) {
                break;
            }
        }
        int lastRow;
        for (lastRow = grid->rowCount_24_ - 1; lastRow >= 0; lastRow--) {
            if (grid->pCells_20_[lastRow * grid->columnCount_26_ + grid->cursorColumn_2a_] != 0) {
                break;
            }
        }
        int firstColumn;
        for (firstColumn = 0; firstColumn < grid->columnCount_26_; firstColumn++) {
            if (grid->pCells_20_[grid->cursorRow_28_ * grid->columnCount_26_ + firstColumn] != 0) {
                break;
            }
        }
        int lastColumn;
        for (lastColumn = grid->columnCount_26_ - 1; lastColumn >= 0; lastColumn--) {
            if (grid->pCells_20_[grid->cursorRow_28_ * grid->columnCount_26_ + lastColumn] != 0) {
                break;
            }
        }
        if (cursorRow < firstRow) {
            cursorRow = lastRow;
        } else if (lastRow < cursorRow) {
            cursorRow = firstRow;
        } else if (cursorColumn < firstColumn) {
            cursorColumn = firstColumn;
            pageChange = -1;
            if (grid->pageCount_5e_ == 1) {
                cursorColumn = lastColumn;
            }
        } else if (lastColumn < cursorColumn) {
            cursorColumn = lastColumn;
            pageChange = 1;
            if (grid->pageCount_5e_ == 1) {
                cursorColumn = firstColumn;
            }
        }
    } else {
        if (cursorRow < 0) {
            cursorRow = 0;
        } else if (grid->rowCount_24_ <= cursorRow) {
            cursorRow = grid->rowCount_24_ - 1;
        } else if (cursorColumn < 0) {
            cursorColumn = 0;
            pageChange = -1;
        } else if (grid->columnCount_26_ <= cursorColumn) {
            cursorColumn = grid->columnCount_26_ - 1;
            pageChange = 1;
        }
    }

    int cursorIndex = cursorRow * grid->columnCount_26_ + cursorColumn;
    if (grid->pageCount_5e_ == 1) {
        pageChange = 0;
    }
    if (grid->pCells_20_[cursorIndex] == 0) {
        cursorRow = grid->cursorRow_28_;
        cursorColumn = grid->cursorColumn_2a_;
    }
    if (cursorRow != grid->cursorRow_28_ || cursorColumn != grid->cursorColumn_2a_) {
        hasCursorMoved = 1;
        Struct_ov023_021f8e1c_3* object = FindMenuObjectById_ov023_021f6880(objectList, grid->pCells_20_[GetMenuGridCursorIndex_ov023_021f9bc8(grid)]);
        void* window = FindMenuWindowForText_ov023_021f9cb8(grid, menu, object);
        if (window != 0) {
            HighlightMenuTextLabel_ov023_021f88b8(window, menu, 0x8000);
        }
    }

    if (hasCursorMoved == 0 && g_touchInput.pressed_ != 0) {
        int touchX;
        int touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        pageChange = GetTouchedPageStep_ov023_021f9da8(grid, menu, touchX, touchY);
        if (pageChange == 0) {
            int x;
            int y;
            int width;
            int height;
            int cellCount = grid->columnCount_26_ * grid->rowCount_24_;
            for (cellIndex = 0; cellIndex < cellCount; cellIndex++) {
                x = y = width = height = 0;
                if (grid->pCells_20_[cellIndex] == 0) {
                    continue;
                }
                Struct_ov023_021f8e1c_3* object = FindMenuObjectById_ov023_021f6880(objectList, grid->pCells_20_[cellIndex]);
                if (object == 0) {
                    continue;
                }
                Struct_ov023_021f8e1c position = object->inline_ov023_021f8e1c_46();
                if (func_ov023_021f6f10(object) == 0) {
                    x = (int)(position.x_0_ / 4096.0f);
                    y = (int)(position.y_4_ / 4096.0f);
                    void* sprite = GetMenuObjectSprite_ov023_021f7318(object);
                    width = ((SPRSprite*)((struct Struct_02047a5c*)sprite))->GetTextureWidth(0);
                    height = ((int)((SPRSprite*)((struct Struct_02047a3c*)sprite))->GetTextureHeight(0));
                } else if (func_ov023_021f6f10(object) == 8) {
                    const Struct_ov023_021f8e1c* textPosition = inline_ov023_021f8e1c_35(GetMenuTextPosition_ov023_021f8b78(object, menu));
                    position.x_0_ = textPosition->x_0_;
                    position.y_4_ = textPosition->y_4_;
                    position.z_8_ = textPosition->z_8_;
                    x = (int)(position.x_0_ / 4096.0f) + object->touchOffsetX_30_;
                    y = (int)(position.y_4_ / 4096.0f) + object->touchOffsetY_32_;
                    width = GetMenuTextLabelDrawnWidth_ov023_021f8c50((unsigned char*)object);
                    height = GetMenuTextLabelDrawnHeight_ov023_021f8c60((unsigned char*)object);
                }
                if (x < touchX && touchX <= x + width && y < touchY && touchY <= y + height) {
                    cursorColumn = cellIndex % grid->columnCount_26_;
                    cursorRow = cellIndex / grid->columnCount_26_;
                    object = FindMenuObjectById_ov023_021f6880(objectList, grid->pCells_20_[cursorRow * grid->columnCount_26_ + cursorColumn]);
                    if (object != 0 && func_ov023_021f6f10(object) == 8 && object->inline_ov023_021f8e1c_34() == 0) {
                        void* window = FindMenuWindowForText_ov023_021f9cb8(grid, menu, object);
                        if (window != 0) {
                            HighlightMenuTextLabel_ov023_021f88b8(window, menu, (unsigned short)GetMenuObjectId_ov023_021f6f08((struct MenuObject_ov004_02153978*)object));
                        }
                    } else if (cursorRow == grid->cursorRow_28_ && cursorColumn == grid->cursorColumn_2a_) {
                        isConfirmed = 1;
                    }
                    break;
                }
            }
        }
    }

    if (cursorRow != grid->cursorRow_28_ || cursorColumn != grid->cursorColumn_2a_) {
        grid->cursorRow_28_ = cursorRow;
        grid->cursorColumn_2a_ = cursorColumn;
        grid->isCursorUpdatePending_38_ = 1;
    }
    if (IsMenuGridRefreshPending_ov011_02184bd8((struct Menu_ov011_02184bd8*)menu)) {
        grid->isCursorUpdatePending_38_ = 1;
        ClearMenuGridRefreshPending_ov011_02184bcc((struct Menu_ov011_02184bcc*)menu);
    }
    if (grid->isCursorUpdatePending_38_) {
        MoveMenuCursorToSelection_ov023_021f98e0(grid, menu);
    }

    if (pageChange != 0) {
        grid->page_5c_ += pageChange;
        if (grid->pageCount_5e_ <= grid->page_5c_) {
            grid->page_5c_ = 0;
        } else if (grid->page_5c_ < 0) {
            grid->page_5c_ = grid->pageCount_5e_ - 1;
        }
        if (grid->pageChangeCallbackIndex_48_ != 0) {
            StartMenuCallback_ov011_02184a40(menu, grid->pageChangeCallbackIndex_48_);
        }
        return;
    }

    if (!isScreenFaded && !isConfirmed) {
        extern void ObserveGrid(void*, void*, unsigned short*, int);
        extern bool PickGrid(void*, void*, int, int, int, bool);
        int count = grid->columnCount_26_ * grid->rowCount_24_;
        ObserveGrid(grid, menu, grid->pCells_20_, count);
        isConfirmed = PickGrid(grid, menu, grid->page_5c_, GetMenuGridCursorIndex_ov023_021f9bc8(grid), count,
                               !(isUpPressed || isDownPressed || isLeftPressed || isRightPressed));
    }
    if (isUpPressed || isDownPressed || isLeftPressed || isRightPressed) {
        return;
    }

    if (isConfirmed != 0) {
        if (isScreenFaded) {
            return;
        }
        cursorColumn = grid->cursorColumn_2a_;
        cursorRow = grid->cursorRow_28_;
        Struct_ov023_021f8e1c_3* object = FindMenuObjectById_ov023_021f6880(objectList, grid->pCells_20_[cursorRow * grid->columnCount_26_ + cursorColumn]);
        int hasAction = 0;
        if (object != 0) {
            int entryOrCallbackId = object->inline_ov023_021f8e1c_54();
            if (entryOrCallbackId > 0) {
                QueueMenuScriptEntry_ov011_021848a0(menu, entryOrCallbackId);
                hasAction = 1;
            }
            entryOrCallbackId = object->inline_ov023_021f8e1c_56();
            if (entryOrCallbackId > 0) {
                StartMenuCallback_ov011_02184a40(menu, entryOrCallbackId);
                hasAction = 1;
            }
        }
        if (grid->confirmScriptEntryId_42_ != 0) {
            QueueMenuScriptEntry_ov011_021848a0(menu, grid->confirmScriptEntryId_42_);
        }
        if (grid->confirmCallbackIndex_40_ != 0) {
            StartMenuCallback_ov011_02184a40(menu, grid->confirmCallbackIndex_40_);
        }
        if (hasAction && grid->hasConfirmSound_61_ != 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        }
    }

    if (g_keyManager.TestKeysPressed(2)) {
        if (isScreenFaded) {
            return;
        }
        if (grid->cancelScriptEntryId_44_ != 0) {
            QueueMenuScriptEntry_ov011_021848a0(menu, grid->cancelScriptEntryId_44_);
        }
        if (grid->cancelCallbackIndex_46_ != 0) {
            StartMenuCallback_ov011_02184a40(menu, grid->cancelCallbackIndex_46_);
        }
    }

    if (g_keyManager.TestKeysPressed(0x400)) {
        if (grid->isXConfirm_62_ == 0 && !isScreenFaded) {
            cursorColumn = grid->cursorColumn_2a_;
            cursorRow = grid->cursorRow_28_;
            Struct_ov023_021f8e1c_3* object = FindMenuObjectById_ov023_021f6880(objectList, grid->pCells_20_[cursorRow * grid->columnCount_26_ + cursorColumn]);
            int hasAction = 0;
            if (object != 0) {
                int callbackIndex = object->inline_ov023_021f8e1c_4();
                if (callbackIndex > 0) {
                    StartMenuCallback_ov011_02184a40(menu, callbackIndex);
                    hasAction = 1;
                }
            }
            if (hasAction && grid->hasConfirmSound_61_ != 0) {
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            }
        }
    }
}
