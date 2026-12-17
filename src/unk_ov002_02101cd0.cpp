// The track editor's screens (EditorUi, editorUi): the pieces bar and its folders (read from a
// Lua layout), the help texts, the zoom slider and the touch screen's buttons.
// Its object has no -1 temporaries of src/unk_020069b8.h in .data.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdlib.h>
#include <vector>

#include "unk_0208a960.h"
#include "unk_02047bfc.h"
#include "unk_02042600.h"
#include "unk_020ffc58.h"
#include "unk_02046e5c.h"
#include "unk_020e54c0.h"
#include "unk_02060a0c.h"
#include "unk_020f35d0.h"
#include <string.h>
#include <stdio.h>

// ---- declarations of external functions / data ----

struct TrackPiece {
    s32 id;  // See src/unk_ov002_02106a20.cpp. Was unk_00.
};

struct TrackEditor {
    u8 unk_000[0xa8];
    s32 editMode;  // See src/unk_020986dc.cpp. Was unk_A8.
    u8 unk_0AC[0xe7 - 0xac];
    u8 placingTestStart;  // See src/unk_020986dc.cpp. Was unk_E7.
    u8 unk_0E8[0x104 - 0xe8];
    s32 newPiece;  // See src/unk_020986dc.cpp. Was unk_104.
    s32 selectedPiece;  // See src/unk_020986dc.cpp. Was unk_108.

    void rotatePiece(int dir);
    BOOL liftSelectedPiece(int up);
    BOOL moveUp();
    BOOL moveDown();
    void onUndo();
    void onRedo();
    void toggleGrid();
    void centerCamera();
    void pickTestStart();
    void toggleTestDrive();
    void syncRaceTrack();
    void quit();
    void openLoadScreen(int unused);
    void fadeToState(s32 next_, BOOL hideTop_, BOOL hideBottom_);
    void setZoom(fx32 zoom_, int withZoomLimit);
    void setEditMode(int mode);
    void checkTrack();
    void takePiece(u32 id, BOOL keep);
};

extern const u32 Unk_0209d25c_keys[2][12];

void setMapPalette(Visual2dMap* self, const NameId<MapNames>& paletteName);

struct RaceTrack {
    u8 unk_00[4];
    TrackInfo trackInfo;  // See src/unk_ov002_021134b8.cpp. Was unk_0004.
};

// The message box (src/unk_020ce8c4.cpp).
struct EditorMessageScreen {
    static void setLine1ByName(const char* name);
    static void setLine1Shown(u8 hasLine1_);
    static void setNextScreen(s32 nextScreen_, u8 fadeToNext_);
};

// The sound effect names (src/unk_0203ddb0.cpp), made on first use; only the size and the two played here matter.
struct SoundEffectNames {
    u8 unk_00[0x24];
    u8 unk_24[8];
    u8 unk_2C[0x68 - 0x2c];
    SoundEffectNames();
};

struct EditorGrid {
    u8 unk_0000[0x2170];
    s32 pieceCount;  // See src/unk_ov002_0212437c.cpp. Was unk_2170.
};

// EVIDENCE: a folder of the pieces bar, read by editorUiReadFolder from the "TopFolder" table of
//   "screens/%s/TrackPieceLayout" (or "puz/%s/%d-Layout"): its entries are pieces or sub-folders. Was
//   Unk_ov002_02101cd0_Folder.
// REVISIT: read in an ARM block so that the copy of NameId<GeneralNames>'s default constructor that
// __cxa_vec_ctor gets for folderNames is ARM and comes right after editorUiReadFolder, as in the ROM (0x02103394).
#include <nitro/code32.h>
struct EditorFolder {
    NameId<GeneralNames> name;    // EVIDENCE: the Lua table's name ("TopFolder", ...). Was unk_00.
    NameId<GeneralNames> parent;  // EVIDENCE: the folder it was read from (button id 6 opens it). Was unk_04.
    u8 count;   // EVIDENCE: the number of entries read. Was unk_08.
    u8 scroll;  // EVIDENCE: buttons 31/32 move it when count > 5. Was unk_09.
    u8 folderCells[10];  // EVIDENCE: a sub-folder entry's cell (third field) in "...Folders". Was unk_0A.
    s16 pieceIds[10];    // EVIDENCE: the entry's piece id (255: a sub-folder, -1: empty). Was unk_14.
    NameId<GeneralNames> folderNames[10];  // EVIDENCE: a sub-folder entry's name. Was unk_28.
    u8 stock[10];  // EVIDENCE: puzzle mode: how many of the piece are left (placing takes one). Was unk_50.

    EditorFolder() : name(0), parent(0), count(0), scroll(0) {
        memset(pieceIds, -1, sizeof(pieceIds));
        memset(folderCells, 0, sizeof(folderCells));
        memset(stock, 0xff, sizeof(stock));
    }
};
#include <nitro/codereset.h>

// The track piece catalog (src/unk_ov002_021267d4.cpp).
struct TrackPieceInfo {
    u8 id;
    s32 shapeId;
    u8 cost;  // See src/unk_ov002_021267d4.cpp. Was unk_08.
    u8 envCost;  // See src/unk_ov002_021267d4.cpp. Was unk_09.
    fx32 groundOffsetX;  // See src/unk_ov002_021267d4.cpp. Was unk_0c.
    fx32 groundOffsetY;  // See src/unk_ov002_021267d4.cpp. Was unk_10.
    fx32 groundOffsetZ;  // See src/unk_ov002_021267d4.cpp. Was unk_14.
    fx32 raisedOffsetX;  // See src/unk_ov002_021267d4.cpp. Was unk_18.
    fx32 raisedOffsetY;  // See src/unk_ov002_021267d4.cpp. Was unk_1c.
    fx32 raisedOffsetZ;  // See src/unk_ov002_021267d4.cpp. Was unk_20.
    fx32 directionX;  // See src/unk_ov002_021267d4.cpp. Was unk_24.
    fx32 directionY;  // See src/unk_ov002_021267d4.cpp. Was unk_28.
    fx32 directionZ;  // See src/unk_ov002_021267d4.cpp. Was unk_2c.
    u8 comboParts[4];  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_30.
    char* name1;
    char* name2;
    fx32 triggerOffsetZ;  // See src/unk_ov002_021267d4.cpp. Was unk_3c.
    fx32 triggerOffsetY;  // See src/unk_ov002_021267d4.cpp. Was unk_40.
    fx32 triggerScaleX;  // See src/unk_ov002_021267d4.cpp. Was unk_44.
    fx32 triggerScaleY;  // See src/unk_ov002_021267d4.cpp. Was unk_48.

    TrackPieceInfo(u8 id_, s32 shapeId_, u8 cost_, u8 envCost_, char* name1_, char* name2_)
        : id(id_), shapeId(shapeId_), cost(cost_), envCost(envCost_),
          groundOffsetX(0), groundOffsetY(0), groundOffsetZ(0),
          raisedOffsetX(0), raisedOffsetY(0), raisedOffsetZ(0),
          directionX(0), directionY(0), directionZ(-0xFFF),
          name1(name1_), name2(name2_),
          triggerOffsetZ(0), triggerOffsetY(0), triggerScaleX(0x20000), triggerScaleY(0x18000) {
        memset(comboParts, 0xFF, sizeof(comboParts));
    }
};

struct TrackPieceCatalog {
    void addPiece(TrackPieceInfo* piece);
};

extern "C" {
struct EditorUi;
extern EditorUi* editorUi;

extern RaceTrack* raceTrack;
extern EditorGrid* editorGrid;
extern TrackPieceCatalog* trackPieceCatalog;
extern SoundEffectNames* soundEffectNames;
extern GraphicsManager* graphicsManagerObject;

void copyString(char* dst, const char* src);
void setNodeSpriteCell(NodeSprite* self, u8 cell);
const char* raceSetupGetDifficultyName(RaceSetup* self);
const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
u8 isBlockLocked(Progression* self, s32 environment, u32 pieceId);
// REVISIT: Menu::findNode returns RefPtr<MenuNode> (whose release() caches ptr before refCount--),
// whereas src/unk_0208a960.h declares it returning Unk_Ptr<MenuNode> (which reloads ptr from the stack in Thumb).
RefPtr<MenuNode> _ZN4Menu8findNodeEm(Menu* self, u32 id);

BOOL editorGridIsFull(EditorGrid* g);
RefPtr<Layer> _ZN11Application8getLayerEl(Application* self, s32 idx);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign, fx32 width);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const Unk_Vec2& pos);
MenuNode* makeSilentButton(UiFactory* self, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
MenuNode* makeSpriteNode(UiFactory* self, const NameId<SpriteNames>& res, int cell, const Unk_Vec2& pos);
void editorUiLoadLayout(EditorUi* self);
void _ZN11TrackEditor14openLoadScreenEi(TrackEditor* self);
void editorGridUndo(EditorGrid* g);
void editorGridRedo(EditorGrid* g);
s32 editorGridEnvCostLevel(EditorGrid* g);
s32 editorGridCostLevel(EditorGrid* g);

void editorUiHideBottom(EditorUi* self);
void editorUiDestroy(EditorUi* self);
void editorUiShowMode(EditorUi* self, s32 mode);
EditorFolder* editorUiReadFolder(EditorUi* self, LuaScript* doc, const char* name);
void editorUiShowFolder(EditorUi* self, EditorFolder* folder, u8 show);
void editorUiOpenFolder(EditorUi* self, const NameId<GeneralNames>& name);
void editorUiShowHelp(EditorUi* self, int help, int force);
void editorUiShowToolbar(EditorUi* self, u8 show);
void editorUiSetHelpIcon(EditorUi* self, s32 idx, u16 cell, const Unk_Vec2* pos);
}

// The x of the five piece buttons.
// EVIDENCE: the x of EditorUi's five piece buttons (scroll buttons, piece cursor, lock icons, stock texts). Was
//   data_ov002_0212b618.
static const s32 pieceButtonX[5] = {23, 56, 89, 122, 155};

// The help's icons by control scheme (controlScheme).
// EVIDENCE: the help's icon cells by controlScheme (editorUiSetHelpIcon). Was data_ov002_0212b62c.
static const s32 helpIconCells[2][4] = {{0, 1, 2, 3}, {4, 8, 2, 36}};

// EVIDENCE: "Editor/cell/StadiumBlocks" ... by environment: EditorUi's block cells. Was data_ov002_0212c9d8.
static const char* editorBlockCellNames[3] = {
    "Editor/cell/StadiumBlocks",
    "Editor/cell/DesertBlocks",
    "Editor/cell/RallyBlocks",
};

// EVIDENCE: "Editor/cell/StadiumFolders" ... by environment: EditorUi's folder cells. Was data_ov002_0212c9c0.
static const char* editorFolderCellNames[3] = {
    "Editor/cell/StadiumFolders",
    "Editor/cell/DesertFolders",
    "Editor/cell/RallyFolders",
};

// EVIDENCE: "Editor/cell/EditorStadium" ... by environment: EditorUi's setSpritePalette. Was data_ov002_0212c9cc.
static const char* editorPaletteNames[3] = {
    "Editor/cell/EditorStadium",
    "Editor/cell/EditorDesert",
    "Editor/cell/EditorRally",
};

// REVISIT: the environment (stadium/desert/rally) read in a one-pass loop: loaded before the object of the call
// it is an argument of, as in the ROM (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
// The original probably had an inline getter with a real test in it.
static inline s32 Unk_ov002_02101cd0_env() {
    s32 env;
    for (int i = 0; i < 1; i++) {
        env = raceSetup->environment;
    }
    return env;
}

// REVISIT: the help texts' positions; the ROM converts these from double at run time (_dfix) where others are folded
// to integers; a double local in an inline function keeps the conversion (a literal or a macro folds).
static inline fx32 Unk_ov002_02101cd0_FX(int v) {
    double d = (double)(v << 12) + 0.5;
    return (fx32)d;
}

// ---- the unit ----

// EVIDENCE: the track editor's screens: builds "Editor/cell/EditorTop", "editor/screen/ContextSensitiveTopBG",
//   "editor/screen/EditorBottomBG", the pieces bar from "screens/%s/TrackPieceLayout" ("Editor/cell/StadiumBlocks",
//   ...), the help texts "HelpCameraTitle".."HelpPuzzle2" and the touch screen's buttons; TrackEditor (the editor,
//   src/unk_020986dc.cpp) creates it at data_ov002_0212e240 and calls editorUiUpdate every frame. Was
//   Unk_ov002_0212e240.
struct EditorUi {
    TrackEditor* editor;  // EVIDENCE: TrackEditor::enter sets it to `this`; the buttons call its methods. Was unk_000.
    RefPtr<Layer> layer;  // EVIDENCE: the Layer the menus and backgrounds go on. Was unk_004.
    Unk_Ptr<Menu> touchMenu;  // EVIDENCE: Menu(layer, 0) holding every button; update() gives the button id. Was unk_008.
    Unk_Ptr<Menu> topMenu;    // EVIDENCE: Menu(layer, 1) holding the help texts and icons. Was unk_00C.
    RefPtr<Visual2dMap> bottomBg;  // EVIDENCE: "editor/screen/EditorBottomBG". Was unk_010.
    s32 deleteButtonId;  // EVIDENCE: button id 8 (mode 2, "HelpDeleteTitle"), editorUiShowMode. Was unk_014.
    s32 drawButtonId;    // EVIDENCE: button id 7 (mode 0, "HelpFreedrawTitle"), editorUiShowMode. Was unk_018.
    s32 selectButtonId;  // EVIDENCE: button id 9 (mode 3, "HelpSelectTitle"), editorUiShowMode. Was unk_01C.
    s32 undoButtonId;    // EVIDENCE: button id 11 calls editorGridUndo; editorUiEnableUndo. Was unk_020.
    s32 redoButtonId;    // EVIDENCE: button id 12 calls editorGridRedo; editorUiEnableRedo. Was unk_024.
    s32 upButtonId;      // EVIDENCE: button id 6 opens the folder's parent; disabled in the top folder. Was unk_028.
    Unk_Ptr<MenuNode> zoomSlider;  // EVIDENCE: button id 14, dragged in y; sets TrackEditor::zoom (40..150), then the camera. Was unk_02C.
    u8 sliderHeld;       // EVIDENCE: set on id 14, cleared when the touch ends. Was unk_030.
    u8 unk_031[3];
    s32 sliderGrab;      // EVIDENCE: the slider's y minus the touch's y when grabbed. Was unk_034.
    fx32 sliderLimit;    // EVIDENCE: the slider's lowest y is 61 + sliderLimit * 41 (editorUiSetSliderLimit sets it). Was unk_038.
    u8 controlScheme;    // EVIDENCE: the row of Unk_0209d25c_keys and of the help icons; from the profile's rightHanded. Was unk_03C.
    u8 pieceMoveButtonsShown;  // EVIDENCE: editorUiShowPieceMoveButtons. Was unk_03D, then cameraButtonsShown.
    u8 unk_03E[2];
    RefPtr<Visual2dMap> topBg;  // EVIDENCE: "editor/screen/ContextSensitiveTopBG". Was unk_040.
    Unk_Ptr<MenuNode> helpIcons[7];      // EVIDENCE: editorUiSetHelpIcon(idx >= 0). Was unk_044.
    TextNode* helpTitle;                 // EVIDENCE: editorUiShowHelp sets "Help...Title". Was unk_060.
    Unk_Ptr<MenuNode> helpTitleIcon;     // EVIDENCE: editorUiSetHelpIcon(-1). Was unk_064.
    TextNode* helpLines[3];              // EVIDENCE: "Help...1".."Help...3". Was unk_068.
    s32 helpId;          // EVIDENCE: the help shown (editorUiShowHelp's argument). Was unk_074.
    s32 helpTimer;       // EVIDENCE: 600 frames, then the camera help (21) again. Was unk_078.
    s32 toolbarTimer;    // EVIDENCE: 600 frames, then editorUiShowToolbar(0). Was unk_07C.
    Unk_Ptr<MenuNode> meter;  // EVIDENCE: its cell is meterLevel, blinking to 0 when editorGridIsFull. Was unk_080.
    s32 meterBlinkTimer;      // EVIDENCE: editorUiBlinkMeter (30 frames off, 30 on). Was unk_084.
    Unk_Ptr<MenuNode> lockIcons[5];  // EVIDENCE: shown over a piece button when isBlockLocked. Was unk_088.
    TextNode* pieceCountText;  // EVIDENCE: "%d" of EditorGrid::pieceCount (editorUiUpdateMeter). Was unk_09C.
    Unk_Ptr<MenuNode> pieceMoveButtons[4];  // EVIDENCE: ids 27/28 lift (TrackEditor::liftSelectedPiece), 29/30 turn
                                            //   (rotatePiece) the selected piece. Was unk_0A0, then cameraButtons.
    Unk_Ptr<MenuNode> pieceButtons[5];   // EVIDENCE: "Editor/cell/StadiumBlocks".. cells, ids 0..4. Was unk_0B0.
    Unk_Ptr<MenuNode> folderButtons[5];  // EVIDENCE: "Editor/cell/StadiumFolders".. cells. Was unk_0C4.
    Unk_Ptr<MenuNode> pieceCursor;       // EVIDENCE: moved to the chosen piece button's x. Was unk_0D8.
    Unk_Ptr<MenuNode> scrollRightButton; // EVIDENCE: id 32, scroll++. Was unk_0DC.
    Unk_Ptr<MenuNode> scrollLeftButton;  // EVIDENCE: id 31, scroll--. Was unk_0E0.
    s32 toolbarCount;                    // EVIDENCE: the number of toolbarButtons. Was unk_0E4.
    Unk_Ptr<MenuNode> toolbarButtons[6]; // EVIDENCE: slid in/out by editorUiShowToolbar (ids 20, 16, 17, 13, 5, 35). Was unk_0E8.
    Unk_Ptr<MenuNode> toolbarTab;        // EVIDENCE: id 35 toggles the toolbar. Was unk_100.
    u8 toolbarMoving;    // EVIDENCE: set by editorUiShowToolbar until the buttons stop moving. Was unk_104.
    u8 toolbarShown;     // EVIDENCE: editorUiShowToolbar's argument. Was unk_105.
    u8 unk_106[2];
    Unk_Ptr<MenuNode> moveUpButton;  // EVIDENCE: button id 33, which calls TrackEditor::moveUp (at piece move button 27's place). Was unk_108.
    Unk_Ptr<MenuNode> moveDownButton;  // EVIDENCE: button id 34, which calls TrackEditor::moveDown (at button 28's place). Was unk_10C.
    u8 moveButtonsShown;  // EVIDENCE: moveUpButton/moveDownButton shown (editorUiShowMoveButtons sets both and it; hidden with it cleared). Was unk_110.
    u8 unk_111[3];
    s32 meterLevel;      // EVIDENCE: max of the piece count (of 126) and the two costs, 0..10. Was unk_114.
    TextNode* stockTexts[5];  // EVIDENCE: puzzle mode: "%d" of EditorFolder::stock. Was unk_118.
    s32 selectedPiece;   // EVIDENCE: the piece id chosen on the pieces bar (0: none); TrackEditor places it. Was unk_12C.
    u8 buttonTouched;  // EVIDENCE: set when a touch pressed a button (editorUiUpdate); while that touch lasts editorUiUpdate keeps the input from TrackEditor, cleared on release. Was unk_130.
    u8 unk_131[3];
    std::vector<EditorFolder*> folders;  // EVIDENCE: every folder editorUiReadFolder made. Was unk_134.
    EditorFolder* currentFolder;  // EVIDENCE: the folder shown (editorUiOpenFolder). Was unk_140.
    u32 unk_144;
    u8 clearAllConfirmed;  // EVIDENCE: "QueryClearAll" screen (src/unk_020c2054.cpp) sets it to its yes. Was unk_148.
    u8 trackValid;         // EVIDENCE: the track check screen (src/unk_020c45f8.cpp) sets it when the track passes. Was unk_149.
    u8 unk_14A[2];
    s32 saveSlot;  // EVIDENCE: "CustomDataSaveTrackTitle" screen (src/unk_020ca6cc.cpp) sets the slot chosen. Was unk_14C.
    s32 loadSlot;  // EVIDENCE: "CustomDataLoadTrackTitle" screen (src/unk_020cac14.cpp) sets the slot chosen. Was unk_150.

    EditorUi();
    ~EditorUi();
};

EditorUi* editorUi;

// REVISIT: editorUiBlinkMeter's and editorUiIsOnPanel's bodies, which editorUiUpdate has inline although it
// comes before them in the source (the compiler inlines only what is defined above); static inline helpers here.
static inline void Unk_ov002_02101cd0_blinkCounter(EditorUi* self, s32 frames) {
    MenuNode* n = self->meter.ptr;
    if (n->sprites.size() == 0) {
        return;
    }
    NodeSprite& sprite = n->sprites[0];
    if (editorGridIsFull(editorGrid)) {
        self->meterBlinkTimer += frames;
        if (self->meterBlinkTimer < 30) {
            sprite.sprite.ptr->setCell(0);
            return;
        }
        if (self->meterBlinkTimer > 60) {
            self->meterBlinkTimer = 0;
        }
    } else {
        self->meterBlinkTimer = 0;
    }
    sprite.sprite.ptr->setCell(self->meterLevel);
}

// Whether a touch at (x, y) is on the editor's panels (not on the track).
static inline BOOL Unk_ov002_02101cd0_onPanel(EditorUi* self, s32 x, s32 y, BOOL a) {
    s32 limit = 230;
    if (a && !self->editor->placingTestStart) {
        BOOL keyHeld = inputDevice->isHeld(Unk_0209d25c_keys[self->controlScheme][10]);
        if (self->editor->selectedPiece != 0 || keyHeld) {
            limit = 195;
        }
    }
    return (y >= 160 || (y > 136 && x > 200) || (y < 32 && x < ((self->toolbarShown || self->toolbarMoving) ? 168 : 32)) || x > limit);
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

// EVIDENCE: plays SoundEffectNames at 0x24, "MENU_SELECT" (src/unk_0203ddb0.cpp's menuSelect). Was
//   Unk_ov002_02101cd0_playSound24.
static inline void playMenuSelectSound() {
    AudioManager* snd = audioManager;
    snd->playSound(soundEffectNamesGetInstance()->unk_24);
}

// EVIDENCE: plays SoundEffectNames at 0x2c, "MENU_ERROR" (src/unk_0203ddb0.cpp's menuError): the refusals (save with a
//   cheat on, a locked block or full grid, no parent folder). Was Unk_ov002_02101cd0_playSound2C.
static inline void playMenuErrorSound() {
    AudioManager* snd = audioManager;
    snd->playSound(soundEffectNamesGetInstance()->unk_2C);
}

EditorUi::EditorUi()
    : editor(0),
      layer(0),
      touchMenu(0),
      topMenu(0),
      bottomBg(0),
      deleteButtonId(0),
      drawButtonId(0),
      selectButtonId(0),
      undoButtonId(0),
      redoButtonId(0),
      upButtonId(0),
      sliderHeld(0),
      sliderGrab(0),
      sliderLimit(FX32_ONE),
      controlScheme(0),
      topBg(0),
      helpTitleIcon(0),
      helpId(36),
      helpTimer(600),
      toolbarMoving(0),
      toolbarShown(1),
      meterLevel(0),
      selectedPiece(0),
      buttonTouched(0),
      currentFolder(0),
      unk_144(0),
      saveSlot(-1) {
    for (int i = 0; i < 5; i++) {
        stockTexts[i] = 0;
    }
    SaveTables* saveTables_ = saveTables;
    controlScheme = ((Profile*)saveTables_->tables[saveTables_->profile * 3].table)->rightHanded == 0;
}

EditorUi::~EditorUi() {
    editorUiDestroy(this);
}

static inline BOOL Unk_ov002_02101cd0_busy(EditorUi* self) {
    return self->editor->newPiece != 0 || self->selectedPiece != 0;
}
static inline BOOL Unk_ov002_02101cd0_busy2(EditorUi* self) {
    return Unk_ov002_02101cd0_busy(self) || self->editor->placingTestStart != 0;
}

// The editor's frame: the blinking counter, the slide-in of the pieces bar, the zoom slider, then the touch screen's
// buttons (by id: 0..4 the folder's pieces, 31/32 the folder's scrolling, 33/34, 27..30 the piece move buttons).
// EVIDENCE: the editor UI's frame: blinks the meter, slides the toolbar, drags the zoom slider and runs the touch
//   screen's buttons (undo 11 -> editorGridUndo, redo 12 -> editorGridRedo, the pieces bar 0..4, ...); TrackEditor's
//   update calls it every frame and handles the touch itself when it returns 0. Was func_ov002_02105c3c.
extern "C" BOOL editorUiUpdate(EditorUi* ui, s32 dt) {
    Unk_ov002_02101cd0_blinkCounter(ui, dt);
    if (ui->toolbarMoving != 0 && !ui->toolbarButtons[0].ptr->isMoving()) {
        if (ui->toolbarShown != 0) {
            for (int i = 0; i < ui->toolbarCount; i++) {
                ui->toolbarButtons[i].ptr->inputEnabled = 1;
            }
        } else {
            ui->toolbarTab.ptr->setVisible(1);
        }
        ui->toolbarMoving = 0;
    }
    ui->toolbarTimer -= dt;
    if (ui->toolbarShown != 0 && ui->toolbarTimer <= 0) {
        ui->toolbarTimer = 600;
        editorUiShowToolbar(ui, 0);
    }
    if (ui->helpId != 21) {
        ui->helpTimer -= dt;
        if (ui->helpTimer <= 0) {
            editorUiShowHelp(ui, 21, 0);
        }
    }
    Input* in = inputDevice;
    BOOL held = in->isTouchStarted();
    if (ui->sliderHeld != 0) {
        if (in->isTouching()) {
            s32 x;
            s32 y = 0;
            in->getTouchPoint(0, &x, &y);
            fx32 sliderValue = ui->sliderGrab + (fx32)((double)(y << 12) + 0.5);
            fx32 maxY = FX_MulInline(ui->sliderLimit, FX32_CONST(41)) + FX32_CONST(61);
            if (sliderValue < FX32_CONST(61)) {
                sliderValue = FX32_CONST(61);
            }
            if (sliderValue > maxY) {
                sliderValue = maxY;
            }
            ui->zoomSlider.ptr->setPos(ui->zoomSlider.ptr->pos.x, sliderValue);
            fx32 val = FX32_CONST(40);
            val += FX_MulInline(FX_Div(sliderValue - FX32_CONST(61), FX32_CONST(41)), FX32_CONST(110));
            ui->editor->setZoom(val, 1);
        } else {
            ui->sliderHeld = 0;
        }
        return 1;
    }
    if (ui->buttonTouched != 0) {
        if (in->isTouching()) {
            TrackEditor* editor = ui->editor;
            return !Unk_ov002_02101cd0_busy2(ui);
        }
        ui->buttonTouched = 0;
    }
    if (in->isHeld(Unk_0209d25c_keys[ui->controlScheme][10])) {
        if (in->isTouching()) {
            s32 x;
            s32 y = 0;
            in->getTouchPoint(0, &x, &y);
            if (Unk_ov002_02101cd0_onPanel(ui, x, y, 0)) {
                return 1;
            }
        } else {
            ui->touchMenu.ptr->update();
            return 0;
        }
    }
    if (in->isTouching() && !held) {
        TrackEditor* editor = ui->editor;
        s32 mode = editor->editMode;
        // REVISIT: written as a negated && chain: the || form merges mode == 2 || mode == 3 into a range test.
        if (!(mode != 0 && editor->newPiece == 0 && editor->selectedPiece == 0 && editor->placingTestStart == 0 && mode != 2 && mode != 3)) {
            return 0;
        }
    }
    s32 id = ui->touchMenu.ptr->update();
    switch (id) {
    case 33:
        ui->editor->moveUp();
        ui->buttonTouched = 1;
        return 1;
    case 34:
        ui->editor->moveDown();
        ui->buttonTouched = 1;
        return 1;
    case 27:
        ui->editor->liftSelectedPiece(1);
        ui->buttonTouched = 1;
        return 1;
    case 28:
        ui->editor->liftSelectedPiece(0);
        ui->buttonTouched = 1;
        return 1;
    case 29:
        ui->editor->rotatePiece(0);
        ui->buttonTouched = 1;
        return 1;
    case 30:
        ui->editor->rotatePiece(1);
        ui->buttonTouched = 1;
        return 1;
    }
    if (in->isHeld(Unk_0209d25c_keys[ui->controlScheme][10]) ||
        (in->isTouching() && !held && (ui->editor->editMode == 0 || ui->editor->newPiece != 0 || ui->editor->selectedPiece != 0))) {
        return 0;
    }
    if (id != -1) {
    ui->selectedPiece = 0;
    ui->buttonTouched = 1;
    switch (id) {
    case 14: {
        ui->sliderHeld = 1;
        s32 x;
        s32 y = 0;
        in->getTouchPoint(0, &x, &y);
        // REVISIT: a one-pass loop loads the slider's y before the conversion, as in the ROM.
        fx32 top;
        for (int i = 0; i < 1; i++) {
            top = ui->zoomSlider.ptr->pos.y;
        }
        ui->sliderGrab = top - (fx32)((double)(y << 12) + 0.5);
        editorUiShowToolbar(ui, 0);
        break;
    }
    case 10:
        editorUiShowToolbar(ui, 0);
        ui->editor->toggleGrid();
        break;
    case 11:
        editorUiShowToolbar(ui, 0);
        editorGridUndo(editorGrid);
        ui->editor->onUndo();
        break;
    case 12:
        editorUiShowToolbar(ui, 0);
        editorGridRedo(editorGrid);
        ui->editor->onRedo();
        break;
    case 15:
        editorUiShowToolbar(ui, 0);
        ui->editor->centerCamera();
        break;
    case 9:
        editorUiShowToolbar(ui, 0);
        ui->editor->setEditMode(3);
        editorUiShowHelp(ui, id, 0);
        break;
    case 13:
        editorUiShowHelp(ui, id, 0);
        ui->editor->fadeToState(106, 0, 1);
        break;
    case 20:
        if (raceSetup->mode == 7) {
            break;
        }
        editorUiShowHelp(ui, id, 0);
        ui->editor->fadeToState(109, 0, 1);
        break;
    case 16:
        // The save button. With a cheat on (Progression::cheats) it only plays the error sound. Session
        // 20261217-135014 (cheats 0x1e): the save icon tapped, editorUiUpdate's playSound at 0x021061ec (f12641) and
        // no SaveTrackScreen; session 20261217-135433 (no cheats): fadeToState(113) at 0x0210620c (f5673), then
        // SaveTrackScreen (0x71) f5692.
        if (progression->cheats != 0) {
            playMenuErrorSound();
            break;
        }
        ui->saveSlot = -1;
        if (raceTrack->trackInfo.isValidated()) {
            ui->editor->fadeToState(113, 1, 1);
            break;
        }
        editorUiShowHelp(ui, id, 0);
        EditorMessageScreen::setNextScreen(113, 1);
        EditorMessageScreen::setLine1ByName("CustomDataSaveValidateMsg");
        EditorMessageScreen::setLine1Shown(1);
        ui->editor->fadeToState(151, 0, 1);
        break;
    case 17:
        if (savedTracks->savedCount() == 0) {
            editorUiShowHelp(ui, id, 0);
            EditorMessageScreen::setNextScreen(86, 1);
            EditorMessageScreen::setLine1ByName("CustomDataNoTracksMsg");
            EditorMessageScreen::setLine1Shown(1);
            ui->editor->fadeToState(151, 0, 1);
            break;
        }
        // REVISIT: the ROM sets up no argument (r1 is whatever it holds) for this function, whose name says it takes an
        // int; called through its symbol with none.
        _ZN11TrackEditor14openLoadScreenEi(ui->editor);
        break;
    case 7:
        editorUiShowToolbar(ui, 0);
        if (raceSetup->mode == 7) {
            break;
        }
        ui->editor->setEditMode(0);
        editorUiShowHelp(ui, id, 0);
        break;
    case 8:
        editorUiShowToolbar(ui, 0);
        ui->editor->setEditMode(2);
        editorUiShowHelp(ui, id, 0);
        break;
    case 5:
        editorUiShowHelp(ui, 5, 0);
        ui->editor->quit();
        return 1;
    case 18:
        editorUiShowToolbar(ui, 0);
        if (raceSetup->mode == 7) {
            ui->editor->toggleTestDrive();
            break;
        }
        ui->editor->pickTestStart();
        editorUiShowHelp(ui, id, 0);
        break;
    case 19: {
        editorUiShowToolbar(ui, 0);
        s32 mode = raceSetup->mode;
        if (mode != 7) {
            ui->editor->checkTrack();
        } else if (mode == 7) {
            ui->editor->toggleTestDrive();
        }
        break;
    }
    case 6:
        editorUiShowToolbar(ui, 0);
        editorUiShowHelp(ui, id, 0);
        ui->editor->takePiece(0, 0);
        if (ui->currentFolder->parent != NameId<GeneralNames>((const char*)0)) {
            editorUiOpenFolder(ui, ui->currentFolder->parent);
            playMenuSelectSound();
        } else {
            playMenuErrorSound();
        }
        break;
    case 31: {
        EditorFolder* folder = ui->currentFolder;
        if (folder->scroll == 0) {
            break;
        }
        folder->scroll--;
        editorUiShowFolder(ui, ui->currentFolder, 1);
        break;
    }
    case 32: {
        EditorFolder* folder = ui->currentFolder;
        if (folder->count - folder->scroll <= 3) {
            break;
        }
        folder->scroll++;
        editorUiShowFolder(ui, ui->currentFolder, 1);
        break;
    }
    case 35:
        editorUiShowToolbar(ui, ui->toolbarShown ? (u8)0 : (u8)1);
        ui->buttonTouched = 1;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4: {
        editorUiShowToolbar(ui, 0);
        s32 idx = id;
        EditorFolder* folder = ui->currentFolder;
        // REVISIT: the cast gives the ROM's signed compare (ble); editorUiShowFolder's same test is unsigned.
        if ((s32)folder->count > 5) {
            idx = id + (folder->scroll - 1);
        }
        u8 piece = folder->pieceIds[idx];
        if (piece == 255) {
            editorUiOpenFolder(ui, folder->folderNames[idx]);
            if (ui->currentFolder->pieceIds[0] == 255) {
                editorUiShowHelp(ui, 6, 0);
            }
            break;
        }
        RaceSetup* setup = raceSetup;
        if (setup->mode == 7 && folder->stock[idx] == 0) {
            ui->editor->setEditMode(3);
            ui->selectedPiece = 0;
            break;
        }
        editorUiShowHelp(ui, 0, 0);
        ui->pieceCursor.ptr->setVisible(0);
        BOOL busy = editorGridIsFull(editorGrid);
        Progression* prog = progression;
        BOOL locked = 0;
        if (raceSetup->mode != 7) {
            locked = isBlockLocked(prog, setup->environment, piece);
        }
        if (!(busy || locked) || prog->unk_00 != 0) {
            ui->selectedPiece = piece;
            ui->pieceCursor.ptr->setPos((fx32)((double)(pieceButtonX[id] << 12) + 0.5), FX32_CONST(160));
            ui->pieceCursor.ptr->setVisible(1);
            ui->editor->setEditMode(1);
        } else {
            ui->editor->setEditMode(3);
            ui->selectedPiece = 0;
            playMenuErrorSound();
        }
        break;
    }
    }
    return 1;
    }
    ui->selectedPiece = 0;
    if (ui->buttonTouched != 0 && in->isTouching()) {
        return 1;
    }
    ui->buttonTouched = 0;
    return 0;
}


// EVIDENCE: the meter's blinking alone (cell 0 for 30 frames while editorGridIsFull); the track check and clear-all
//   screens call it each frame. Was func_ov002_02105bac.
extern "C" void editorUiBlinkMeter(EditorUi* self, s32 frames) {
    Unk_ov002_02101cd0_blinkCounter(self, frames);
}

static inline fx32 Unk_ov002_02101cd0_lerp(fx32 a, fx32 b, fx32 t) {
    return a + FX_MulInline(t, b - a);
}

// EVIDENCE: sets sliderLimit (0 or above 1: 1) and, when it shrinks, pulls the zoom slider back inside it and passes
//   the new value to TrackEditor::setZoom, as dragging the slider does. Was func_ov002_02105b08.
extern "C" void editorUiSetSliderLimit(EditorUi* self, fx32 sliderLimit) {
    if (sliderLimit == self->sliderLimit) {
        return;
    }
    if (sliderLimit == 0 || sliderLimit > FX32_ONE) {
        self->sliderLimit = FX32_ONE;
        return;
    }
    if (sliderLimit < self->sliderLimit) {
        self->sliderLimit = sliderLimit;
        MenuNode* n = self->zoomSlider.ptr;
        fx32 y = n->pos.y;
        fx32 maxY = FX_MulInline(self->sliderLimit, FX32_CONST(41)) + FX32_CONST(61);
        if (y < FX32_CONST(61)) {
            y = FX32_CONST(61);
        }
        if (y > maxY) {
            y = maxY;
        }
        n->setPos(n->pos.x, y);
        fx32 val = FX32_CONST(40);
        val += FX_MulInline(FX_Div(y - FX32_CONST(61), FX32_CONST(41)), FX32_CONST(110));
        self->editor->setZoom(val, 0);
    } else {
        self->sliderLimit = sliderLimit;
    }
}

// EVIDENCE: whether a touch point is on the editor's panels (the bottom bar, the toolbar, the right column) rather
//   than on the track. Was func_ov002_02105a6c.
extern "C" BOOL editorUiIsOnPanel(EditorUi* self, s32 x, s32 y, BOOL a) {
    return Unk_ov002_02101cd0_onPanel(self, x, y, a);
}

// REVISIT: not inlined in the ROM (ARM copies called from editorUiBuild); auto_inline off keeps them out of
// line (as overlay 3's setMapScreen / setMapChars).
#include <nitro/code32.h>
#pragma auto_inline off
// EVIDENCE: overlay 2's copy of setMapScreen (screenName, hasScreen). Was func_ov002_02105a4c.
extern "C" void editorSetMapScreen(Visual2dMap* self, const Visual2dMap::H& screenName) {
    self->screenName = screenName;
    self->hasScreen = 1;
}

// EVIDENCE: overlay 2's copy of setMapChars (charsName, hasChars). Was func_ov002_02105a2c.
extern "C" void editorSetMapChars(Visual2dMap* self, const Visual2dMap::H& charsName) {
    self->charsName = charsName;
    self->hasChars = 1;
}
#pragma auto_inline reset
#include <nitro/codereset.h>

// The pieces bar's buttons' size (one pointer read for both stores).
static inline void Unk_ov002_02101cd0_size(MenuNode* self, fx32 w, fx32 h) {
    self->size.x = w;
    self->size.y = h;
}

// REVISIT: the buttons' two sound names read through inline getters into references in the loops' bodies: mwcc
// hoists them out of the loops and spills them after the other locals, as in the ROM.
static inline const Unk_02060e30_Name& Unk_ov002_02101cd0_snd1(UiFactory* self) {
    return self->selectSound;
}

static inline const Unk_02060e30_Name& Unk_ov002_02101cd0_snd2(UiFactory* self) {
    return self->moveSound;
}

// REVISIT: the resource manager read through an inline getter: its spill slot comes after the inline operator='s
// (docs/2026-11-30_mwcc_compiler_behaviour.md, "Stack slots: where a value goes", group 4).
static inline GraphicsManagerBase* Unk_ov002_02101cd0_res() {
    return graphicsManager;
}

// Builds the editor's screens: the top and bottom backgrounds, the help texts, the pieces bar and its folders, the
// buttons of the touch screen and the piece move buttons.
// EVIDENCE: makes the editor's screens: "editor/screen/ContextSensitiveTopBG", "editor/screen/EditorBottomBG", the
//   help texts, the pieces bar ("Editor/cell/StadiumBlocks", ...) and the buttons; TrackEditor::enter calls it right
//   after creating editorUi. Was func_ov002_02104000.
extern "C" void editorUiBuild(EditorUi* ui) {
    UiFactory* factory = uiFactory;
    ui->layer = _ZN11Application8getLayerEl(application, 0);
    GraphicsManagerBase* gfx = Unk_ov002_02101cd0_res();
    BOOL puzzle = raceSetup->mode == 7 ? TRUE : FALSE;
    gfx->setSpritePalette(NameId<SpriteNames>("Editor/cell/EditorTop"), 1);
    ui->topMenu = new Menu(_ZN11Application8getLayerEl(application, 0), 1);
    Visual2dMap::H bg("editor/screen/ContextSensitiveTopBG");
    if (ui->topBg.ptr != 0) {
        ui->topBg.ptr->visible = 0;
        ui->layer.ptr->removeVisual(ui->topBg.ptr);
    }
    ui->topBg = (Visual2dMap*)0;
    ui->topBg = new (mapPool) Visual2dMap();
    ui->topBg.ptr->bgLayer = 6;
    editorSetMapScreen(ui->topBg.ptr, bg);
    editorSetMapChars(ui->topBg.ptr, bg);
    setMapPalette(ui->topBg.ptr, Visual2dMap::H("editor/screen/help_all"));
    ui->topBg.ptr->func_02070a04(0, 1);
    ui->topBg.ptr->visible = 1;
    ui->layer.ptr->addVisual(ui->topBg.ptr);
    ui->helpTitle = makeText(factory, "", FX32_CONST(4), FX32_CONST(23), 1, 0, 0, FX32_CONST(252));
    ui->topMenu.ptr->addNode(Unk_Ptr<MenuNode>(ui->helpTitle));
    ui->helpTitleIcon = makeEntryNode(factory, 125, Unk_Vec2(0, 0));
    ui->topMenu.ptr->addNode(ui->helpTitleIcon);
    for (int i = 0; i < 3; i++) {
        ui->helpLines[i] = makeText(factory, "", FX32_CONST(100), FX32_CONST(30), 0, 0, 0, FX32_CONST(252));
        ui->topMenu.ptr->addNode(Unk_Ptr<MenuNode>(ui->helpLines[i]));
    }
    for (int i = 0; i < 7; i++) {
        ui->helpIcons[i] = makeEntryNode(factory, 125, Unk_Vec2(0, 0));
        ui->helpIcons[i].ptr->setVisible(0);
        ui->topMenu.ptr->addNode(ui->helpIcons[i]);
    }
    ui->meter = makeEntryNode(factory, 117, Unk_Vec2(FX32_CONST(115), FX32_CONST(173)));
    ui->topMenu.ptr->addNode(ui->meter);
    ui->pieceCountText = makeText(factory, "0", FX32_CONST(40), FX32_CONST(183), 1, 0, 0, FX32_CONST(252));
    ui->topMenu.ptr->addNode(Unk_Ptr<MenuNode>(ui->pieceCountText));
    gfx->setSpritePalette(NameId<SpriteNames>(editorPaletteNames[Unk_ov002_02101cd0_env()]), 0);
    ui->touchMenu = new Menu(_ZN11Application8getLayerEl(application, 0), 0);
    ui->pieceMoveButtons[0] = makeSilentButton(factory, 121, 27, 0, Unk_Vec2(FX32_CONST(206), 0));
    ui->pieceMoveButtons[1] = makeSilentButton(factory, 122, 28, 0, Unk_Vec2(FX32_CONST(206), FX32_CONST(33)));
    ui->pieceMoveButtons[2] = makeSilentButton(factory, 124, 30, 0, Unk_Vec2(FX32_CONST(202), FX32_CONST(72)));
    ui->pieceMoveButtons[3] = makeSilentButton(factory, 123, 29, 0, Unk_Vec2(FX32_CONST(202), FX32_CONST(104)));
    for (int i = 0; i < 4; i++) {
        ui->pieceMoveButtons[i].ptr->depth = 2;
        ui->touchMenu.ptr->addNode(ui->pieceMoveButtons[i]);
    }
    ui->scrollLeftButton = makeSilentButton(factory, 118, 31, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(pieceButtonX[0]), FX32_CONST(160)));
    ui->scrollLeftButton.ptr->unk_50 = 0;
    ui->scrollLeftButton.ptr->unk_51 = 0;
    ui->scrollLeftButton.ptr->setVisible(0);
    ui->touchMenu.ptr->addNode(ui->scrollLeftButton);
    ui->scrollRightButton = makeSilentButton(factory, 119, 32, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(pieceButtonX[4]), FX32_CONST(160)));
    ui->scrollRightButton.ptr->unk_50 = 0;
    ui->scrollRightButton.ptr->unk_51 = 0;
    ui->scrollRightButton.ptr->setVisible(0);
    ui->touchMenu.ptr->addNode(ui->scrollRightButton);
    s32 env = raceSetup->environment;
    const char* blocks = editorBlockCellNames[env];
    const char* folders = editorFolderCellNames[env];
    graphicsManager->loadSprite(NameId<SpriteNames>(blocks));
    graphicsManager->loadSprite(NameId<SpriteNames>(folders));
    for (int i = 0; i < 5; i++) {
        const Unk_02060e30_Name& selectSound = Unk_ov002_02101cd0_snd1(factory);
        const Unk_02060e30_Name& moveSound = Unk_ov002_02101cd0_snd2(factory);
        ui->pieceButtons[i] = makeSpriteNode(factory, NameId<SpriteNames>(blocks), 0,
                                      Unk_Vec2(Unk_ov002_02101cd0_FX(pieceButtonX[i]), FX32_CONST(160)));
        ui->pieceButtons[i].ptr->id = i;
        ui->pieceButtons[i].ptr->selectSound = selectSound;
        ui->pieceButtons[i].ptr->moveSound = moveSound;
        ui->pieceButtons[i].ptr->unk_50 = 0;
        ui->pieceButtons[i].ptr->unk_51 = 0;
        ui->pieceButtons[i].ptr->setVisible(0);
        ui->pieceButtons[i].ptr->depth = 2;
        Unk_ov002_02101cd0_size(ui->pieceButtons[i].ptr, FX32_CONST(32), FX32_CONST(32));
        ui->touchMenu.ptr->addNode(ui->pieceButtons[i]);
        ui->folderButtons[i] = makeSpriteNode(factory, NameId<SpriteNames>(folders), 0,
                                      Unk_Vec2(Unk_ov002_02101cd0_FX(pieceButtonX[i]), FX32_CONST(160)));
        ui->folderButtons[i].ptr->selectSound = selectSound;
        ui->folderButtons[i].ptr->moveSound = moveSound;
        ui->folderButtons[i].ptr->id = i;
        ui->folderButtons[i].ptr->unk_50 = 0;
        ui->folderButtons[i].ptr->unk_51 = 0;
        ui->folderButtons[i].ptr->setVisible(0);
        ui->folderButtons[i].ptr->depth = 2;
        Unk_ov002_02101cd0_size(ui->folderButtons[i].ptr, FX32_CONST(32), FX32_CONST(32));
        ui->touchMenu.ptr->addNode(ui->folderButtons[i]);
    }
    ui->pieceButtons[0].ptr->depth = -2;
    ui->pieceCursor = makeSilentButton(factory, 120, 0, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(pieceButtonX[0]), FX32_CONST(160)));
    ui->pieceCursor.ptr->depth = -4;
    ui->pieceCursor.ptr->inputEnabled = 0;
    ui->pieceCursor.ptr->setVisible(0);
    ui->touchMenu.ptr->addNode(ui->pieceCursor);
    editorUiLoadLayout(ui);
    bg.assign("editor/screen/EditorBottomBG");
    ui->bottomBg = new (mapPool) Visual2dMap();
    ui->bottomBg.ptr->bgLayer = 2;
    editorSetMapScreen(ui->bottomBg.ptr, bg);
    editorSetMapChars(ui->bottomBg.ptr, bg);
    setMapPalette(ui->bottomBg.ptr, bg);
    ui->bottomBg.ptr->visible = 1;
    ui->bottomBg.ptr->func_02070a04(0, 1);
    ui->layer.ptr->addVisual(ui->bottomBg.ptr);
    for (int i = 0; i < 5; i++) {
        ui->lockIcons[i] = makeEntryNode(factory, 115, Unk_Vec2(Unk_ov002_02101cd0_FX(pieceButtonX[i] + 4), FX32_CONST(162)));
        ui->lockIcons[i].ptr->depth = -2;
        ui->touchMenu.ptr->addNode(ui->lockIcons[i]);
    }
    Unk_Ptr<MenuNode> n = makeSilentButton(factory, 100, 6, 0, Unk_Vec2(FX32_CONST(1), FX32_CONST(160)));
    ui->upButtonId = n.ptr->id;
    ui->touchMenu.ptr->addNode(n);
    n = makeSilentButton(factory, 108, 11, 0, Unk_Vec2(FX32_CONST(211), FX32_CONST(137)));
    n.ptr->selectSound = factory->selectSound;
    n.ptr->moveSound = factory->moveSound;
    ui->undoButtonId = n.ptr->id;
    ui->touchMenu.ptr->addNode(n);
    n = makeSilentButton(factory, 109, 12, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(137)));
    n.ptr->selectSound = factory->selectSound;
    n.ptr->moveSound = factory->moveSound;
    ui->redoButtonId = n.ptr->id;
    ui->touchMenu.ptr->addNode(n);
    n = makeSilentButton(factory, 112, 9, 0, Unk_Vec2(FX32_CONST(188), FX32_CONST(161)));
    n.ptr->selectSound = factory->selectSound;
    n.ptr->moveSound = factory->moveSound;
    n.ptr->unk_51 = 1;
    ui->selectButtonId = n.ptr->id;
    ui->touchMenu.ptr->addNode(n);
    n = makeSilentButton(factory, 113, 7, 0, Unk_Vec2(FX32_CONST(211), FX32_CONST(161)));
    n.ptr->unk_51 = 1;
    n.ptr->selectSound = factory->selectSound;
    n.ptr->moveSound = factory->moveSound;
    ui->drawButtonId = n.ptr->id;
    ui->touchMenu.ptr->addNode(n);
    if (puzzle) {
        n.ptr->unk_51 = 0;
        n.ptr->inputEnabled = 0;
        setNodeSpriteCell(&n.ptr->sprites[0], 43);
    }
    n = makeSilentButton(factory, 114, 8, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(161)));
    n.ptr->unk_51 = 1;
    n.ptr->selectSound = factory->selectSound;
    n.ptr->moveSound = factory->moveSound;
    ui->deleteButtonId = n.ptr->id;
    ui->touchMenu.ptr->addNode(n);
    n = makeSilentButton(factory, 111, 19, 0, Unk_Vec2(FX32_CONST(232), 0));
    n.ptr->selectSound = factory->selectSound;
    n.ptr->moveSound = factory->moveSound;
    ui->touchMenu.ptr->addNode(n);
    n = makeSilentButton(factory, 110, 18, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(24)));
    n.ptr->selectSound = factory->selectSound;
    n.ptr->moveSound = factory->moveSound;
    ui->touchMenu.ptr->addNode(n);
    ui->zoomSlider = makeSilentButton(factory, 116, 14, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(80)));
    ui->touchMenu.ptr->addNode(ui->zoomSlider);
    ui->toolbarTimer = 600;
    ui->toolbarShown = 1;
    ui->toolbarTab = makeSilentButton(factory, 106, 35, 0, Unk_Vec2(0, 0));
    ui->toolbarTab.ptr->depth = 2;
    ui->toolbarTab.ptr->selectSound = factory->selectSound;
    ui->toolbarTab.ptr->moveSound = factory->moveSound;
    ui->touchMenu.ptr->addNode(ui->toolbarTab);
    ui->toolbarCount = 0;
    s32 x = 0;
    if (!puzzle) {
        ui->toolbarButtons[ui->toolbarCount++] = makeSilentButton(factory, 105, 20, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
        x += 24;
        ui->toolbarButtons[ui->toolbarCount++] = makeSilentButton(factory, 102, 16, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
        x += 24;
        ui->toolbarButtons[ui->toolbarCount++] = makeSilentButton(factory, 103, 17, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
        x += 24;
    }
    ui->toolbarButtons[ui->toolbarCount++] = makeSilentButton(factory, 104, 13, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
    ui->toolbarButtons[ui->toolbarCount++] = makeSilentButton(factory, 101, 5, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x + 24), 0));
    x += 48;
    ui->toolbarButtons[ui->toolbarCount++] = makeSilentButton(factory, 107, 35, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
    for (int i = 0; i < ui->toolbarCount; i++) {
        const Unk_02060e30_Name& selectSound = Unk_ov002_02101cd0_snd1(factory);
        const Unk_02060e30_Name& moveSound = Unk_ov002_02101cd0_snd2(factory);
        ui->toolbarButtons[i].ptr->selectSound = selectSound;
        ui->toolbarButtons[i].ptr->moveSound = moveSound;
        ui->touchMenu.ptr->addNode(ui->toolbarButtons[i]);
    }
    ui->moveUpButton = makeSilentButton(factory, 121, 33, 0, Unk_Vec2(FX32_CONST(206), 0));
    ui->moveUpButton.ptr->depth = 2;
    ui->touchMenu.ptr->addNode(ui->moveUpButton);
    ui->moveDownButton = makeSilentButton(factory, 122, 34, 0, Unk_Vec2(FX32_CONST(206), FX32_CONST(33)));
    ui->moveDownButton.ptr->depth = 2;
    ui->touchMenu.ptr->addNode(ui->moveDownButton);
    if (puzzle) {
        for (int i = 0; i < 5; i++) {
            u8 stock = ui->currentFolder->stock[i];
            if (stock != 255) {
                char buf[3];
                snprintf(buf, 3, "%d", stock);
                ui->stockTexts[i] = makeText(factory, buf, Unk_ov002_02101cd0_FX(pieceButtonX[i] + 4), FX32_CONST(174), 1, 0,
                                              0, FX32_CONST(252));
                ui->stockTexts[i]->depth = -2;
                ui->touchMenu.ptr->addNode(Unk_Ptr<MenuNode>(ui->stockTexts[i]));
            }
        }
    }
    editorUiShowToolbar(ui, 1);
    ui->moveUpButton.ptr->setVisible(0);
    ui->moveDownButton.ptr->setVisible(0);
    ui->moveButtonsShown = 0;
    ui->pieceMoveButtonsShown = 0;
    for (int i = 0; i < 4; i++) {
        ui->pieceMoveButtons[i].ptr->setVisible(0);
    }
    editorUiOpenFolder(ui, NameId<GeneralNames>("TopFolder"));
    if (puzzle) {
        editorUiShowHelp(ui, 24, 0);
    } else {
        editorUiShowHelp(ui, 21, 0);
    }
}

// EVIDENCE: hides the top screen's background and texts, then editorUiHideBottom. Was func_ov002_02103fdc.
extern "C" void editorUiHide(EditorUi* self) {
    if (self->topBg.ptr != 0) {
        self->topBg.ptr->visible = 0;
    }
    if (self->topMenu.ptr != 0) {
        self->topMenu.ptr->setNodesVisible(0);
    }
    editorUiHideBottom(self);
}

// EVIDENCE: hides the top screen's background and the help texts (topMenu) only. Was func_ov002_02103fbc.
extern "C" void editorUiHideTop(EditorUi* self) {
    if (self->topBg.ptr != 0) {
        self->topBg.ptr->visible = 0;
    }
    if (self->topMenu.ptr != 0) {
        self->topMenu.ptr->setNodesVisible(0);
    }
}

// EVIDENCE: hides the touch screen's buttons (touchMenu) and the bottom background. Was func_ov002_02103f2c.
extern "C" void editorUiHideBottom(EditorUi* self) {
    self->touchMenu.ptr->setNodesVisible(0);
    graphicsManagerObject->drawFrame();
    if (self->toolbarMoving != 0) {
        for (int i = 0; i < self->toolbarCount; i++) {
            self->toolbarButtons[i].ptr->finishMoves();
        }
        if (self->toolbarShown != 0) {
            for (int i = 0; i < self->toolbarCount - 1; i++) {
                self->toolbarButtons[i].ptr->inputEnabled = 1;
            }
        }
        self->toolbarMoving = 0;
    }
    if (self->bottomBg.ptr != 0) {
        self->bottomBg.ptr->visible = 0;
    }
}

// EVIDENCE: the reverse of editorUiHide: shows both screens again (reloading "Editor/cell/EditorTop" when asked), the
//   current folder and help; TrackEditor calls it when a menu screen (0x6a, 0x6d, 0x6e, 0x70, 0x71) returns. Was
//   func_ov002_02103e24.
extern "C" void editorUiShow(EditorUi* ui, BOOL reload) {
    if (reload) {
        graphicsManager->setSpritePalette(NameId<SpriteNames>("Editor/cell/EditorTop"), 1);
        graphicsManager->setSpritePalette(NameId<SpriteNames>(editorPaletteNames[Unk_ov002_02101cd0_env()]), 0);
    }
    if (ui->topBg.ptr != 0) {
        ui->topBg.ptr->visible = 1;
    }
    if (ui->bottomBg.ptr != 0) {
        ui->bottomBg.ptr->visible = 1;
    }
    if (ui->topMenu.ptr != 0) {
        ui->topMenu.ptr->setNodesVisible(1);
    }
    ui->touchMenu.ptr->setNodesVisible(1);
    ui->pieceMoveButtonsShown = 0;
    for (int i = 0; i < 4; i++) {
        ui->pieceMoveButtons[i].ptr->setVisible(0);
    }
    ui->moveUpButton.ptr->setVisible(0);
    ui->moveDownButton.ptr->setVisible(0);
    ui->moveButtonsShown = 0;
    editorUiShowToolbar(ui, ui->toolbarShown);
    editorUiOpenFolder(ui, ui->currentFolder->name);
    editorUiShowMode(ui, ui->editor->editMode);
    editorUiShowHelp(ui, ui->helpId, 1);
}

// EVIDENCE: drops every folder, node, menu and background; EditorUi's destructor calls it. Was func_ov002_02103a00.
extern "C" void editorUiDestroy(EditorUi* self) {
    for (int i = 0; i < self->folders.size(); i++) {
        delete self->folders[i];
    }
    for (int i = 0; i < 5; i++) {
        self->folderButtons[i].ptr->setVisible(0);
        self->folderButtons[i] = 0;
        self->pieceButtons[i].ptr->setVisible(0);
        self->pieceButtons[i] = 0;
    }
    self->pieceCursor = 0;
    self->scrollLeftButton = 0;
    self->scrollRightButton = 0;
    for (int i = 0; i < self->toolbarCount; i++) {
        self->toolbarButtons[i] = 0;
    }
    self->toolbarTab = 0;
    self->helpTitleIcon = 0;
    for (int i = 0; i < 7; i++) {
        self->helpIcons[i] = 0;
    }
    for (int i = 0; i < 3; i++) {
        self->helpLines[i] = 0;
    }
    self->helpTitle = 0;
    self->folders.clear();
    self->currentFolder = 0;
    if (self->topMenu.ptr != 0) {
        self->topMenu.ptr->removeAllNodes();
    }
    self->topMenu = 0;
    if (self->bottomBg.ptr != 0) {
        self->layer.ptr->removeVisual(self->bottomBg.ptr);
    }
    self->bottomBg = 0;
    if (self->touchMenu.ptr != 0) {
        self->touchMenu.ptr->removeAllNodes();
    }
    self->touchMenu = 0;
    if (self->topBg.ptr != 0) {
        self->layer.ptr->removeVisual(self->topBg.ptr);
    }
    self->topBg = 0;
    self->layer = 0;
}

// EVIDENCE: shows or hides pieceMoveButtons (ids 27..30) and hides the piece cursor when shown; TrackEditor shows
//   them when a piece is selected. Was func_ov002_021039a0, then editorUiShowCameraButtons.
extern "C" void editorUiShowPieceMoveButtons(EditorUi* self, u8 pieceMoveButtonsShown) {
    self->pieceMoveButtonsShown = pieceMoveButtonsShown;
    for (int i = 0; i < 4; i++) {
        self->pieceMoveButtons[i].ptr->setVisible(pieceMoveButtonsShown);
    }
    if (pieceMoveButtonsShown != 0) {
        self->pieceCursor.ptr->setVisible(0);
        self->moveUpButton.ptr->setVisible(0);
        self->moveDownButton.ptr->setVisible(0);
        self->moveButtonsShown = 0;
    }
}

// EVIDENCE: shows the draw (mode 0), delete (mode 2) or select (mode 3) button pressed and the others idle (none for
//   mode 1, placing a piece); TrackEditor calls it with its editMode. Was func_ov002_0210373c.
extern "C" void editorUiShowMode(EditorUi* self, s32 mode) {
    switch (mode) {
    case 2:
        self->touchMenu.ptr->findNode(self->deleteButtonId)->showPressedCells();
        self->touchMenu.ptr->findNode(self->drawButtonId)->showIdleCells();
        self->touchMenu.ptr->findNode(self->selectButtonId)->showIdleCells();
        break;
    case 0:
        self->touchMenu.ptr->findNode(self->deleteButtonId)->showIdleCells();
        self->touchMenu.ptr->findNode(self->drawButtonId)->showPressedCells();
        self->touchMenu.ptr->findNode(self->selectButtonId)->showIdleCells();
        break;
    case 1:
        self->touchMenu.ptr->findNode(self->deleteButtonId)->showIdleCells();
        self->touchMenu.ptr->findNode(self->drawButtonId)->showIdleCells();
        self->touchMenu.ptr->findNode(self->selectButtonId)->showIdleCells();
        break;
    case 3:
        self->touchMenu.ptr->findNode(self->deleteButtonId)->showIdleCells();
        self->touchMenu.ptr->findNode(self->drawButtonId)->showIdleCells();
        self->touchMenu.ptr->findNode(self->selectButtonId)->showPressedCells();
        break;
    }
}

// EVIDENCE: enables or greys out the undo button (undoButtonId); editorGridPushUndo enables it, editorGridUndo
//   disables it when the stack is empty. Was func_ov002_021036ec.
extern "C" void editorUiEnableUndo(EditorUi* self, u8 inputEnabled) {
    RefPtr<MenuNode> n = _ZN4Menu8findNodeEm(self->touchMenu.ptr, self->undoButtonId);
    if (inputEnabled != 0) {
        n.ptr->showIdleCells();
        n.ptr->inputEnabled = inputEnabled;
    } else {
        n.ptr->showDisabledCells();
        n.ptr->inputEnabled = inputEnabled;
    }
}

// EVIDENCE: enables or greys out the redo button (redoButtonId), as editorUiEnableUndo for the redo stack. Was
//   func_ov002_0210369c.
extern "C" void editorUiEnableRedo(EditorUi* self, u8 inputEnabled) {
    RefPtr<MenuNode> n = _ZN4Menu8findNodeEm(self->touchMenu.ptr, self->redoButtonId);
    if (inputEnabled != 0) {
        n.ptr->showIdleCells();
        n.ptr->inputEnabled = inputEnabled;
    } else {
        n.ptr->showDisabledCells();
        n.ptr->inputEnabled = inputEnabled;
    }
}

// EVIDENCE: writes EditorGrid::pieceCount to pieceCountText and sets meterLevel to the highest of the count (of 126)
//   and the grid's two costs, 0..10; the grid calls it after each add and remove. Was func_ov002_021035dc.
extern "C" void editorUiUpdateMeter(EditorUi* self) {
    EditorGrid* editorGrid_ = editorGrid;
    s32 cnt = editorGrid_->pieceCount;
    char buf[4];
    snprintf(buf, 4, "%d", cnt);
    self->pieceCountText->setText(buf);
    fx32 ratio = FX_Div((fx32)((double)(cnt << 12) + 0.5), FX32_CONST(126));
    fx32 level = FX_MulInline(ratio, FX32_CONST(10));
    if (level < 0) {
        level = 0;
    } else if (level >= FX32_CONST(10)) {
        level = FX32_CONST(10);
    }
    s32 bar = level >> 12;
    self->meterLevel = editorGridCostLevel(editorGrid_);
    s32 envLevel = editorGridEnvCostLevel(editorGrid_);
    if (envLevel > self->meterLevel) {
        self->meterLevel = envLevel;
    }
    if (bar > self->meterLevel) {
        self->meterLevel = bar;
    }
    self->editor->syncRaceTrack();
}

// EVIDENCE: puzzle mode: takes one from the stock of the piece's id in the folders (editorGridRedo of an add,
//   editorGridUndo of a remove). Was func_ov002_02103554.
extern "C" void editorUiOnPiecePlaced(EditorUi* self, TrackPiece* piece) {
    if (raceSetup->mode != 7 || piece == 0) {
        return;
    }
    bool found = false;
    for (int i = 0; i < self->folders.size(); i++) {
        EditorFolder* folder = (EditorFolder*)self->folders[i];
        for (int j = 0; j < 10; j++) {
            // REVISIT: see editorUiOnPieceRemoved.
            s32 id = folder->pieceIds[j];
            if (id == piece->id) {
                folder->stock[j]--;
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    editorUiShowFolder(self, self->currentFolder, 1);
}

// EVIDENCE: puzzle mode: gives one back to the stock of the piece's id (editorGridUndo of an add, editorGridClear).
//   Was func_ov002_021034cc.
extern "C" void editorUiOnPieceRemoved(EditorUi* self, TrackPiece* piece) {
    if (raceSetup->mode != 7 || piece == 0) {
        return;
    }
    bool found = false;
    for (int i = 0; i < self->folders.size(); i++) {
        EditorFolder* folder = self->folders[i];
        for (int j = 0; j < 10; j++) {
            // REVISIT: the id in a local gives the ROM's `cmp r2, r3` (written inline the operands swap).
            s32 id = folder->pieceIds[j];
            if (id == piece->id) {
                folder->stock[j]++;
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    editorUiShowFolder(self, self->currentFolder, 1);
}

// REVISIT: called (not inlined) from editorUiBuild in the ROM, its only caller; auto_inline off keeps it out of
// line.
#pragma auto_inline off
// EVIDENCE: loads "screens/%s/TrackPieceLayout" (or "puz/%s/%d-Layout" in puzzle mode) and reads its "TopFolder". Was
//   func_ov002_021033a0.
extern "C" void editorUiLoadLayout(EditorUi* self) {
    char buf[200];
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->mode != 7) {
        snprintf(buf, 200, "screens/%s/TrackPieceLayout", raceSetupGetEnvironmentShortName(raceSetup_));
    } else {
        snprintf(buf, 200, "puz/%s/%d-Layout", raceSetupGetDifficultyName(raceSetup_), raceSetup_->trackNumber);
    }
    LuaScriptPtr doc = ScriptLoader::getInstance()->load(ScriptName(buf));
    self->currentFolder = editorUiReadFolder(self, doc.ptr, "TopFolder");
    self->currentFolder->parent.assign(0);
    self->folders.push_back(self->currentFolder);
}
#pragma auto_inline reset

// EVIDENCE: reads one folder table of the layout script: sub-folders (recursively) and pieces, adding each piece to
//   trackPieceCatalog. Was func_ov002_02102f28.
extern "C" EditorFolder* editorUiReadFolder(EditorUi* self, LuaScript* doc, const char* name) {
    EditorFolder* folder;
    u8 count;
    s32 stock;
    s32 pieceId;
    u8 u8Val;
    u8 u9Val;
    const char* str2;
    char* name1;
    char* name2;
    s32 shapeId;
    TrackPieceCatalog* inst;
    const char* str1;
    const char* cell;
    LuaRef table = doc->getGlobal(name);
    if (table.isNil()) {
        return 0;
    }
    folder = new EditorFolder();
    folder->name = NameId<GeneralNames>(name);
    count = 0;
    s32 slot = 0;
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef entry = table.get(key);
        if (entry.isNil()) {
            if (slot == 0) {
                return 0;
            }
            return folder;
        }
        slot = entry.getNumber(0) >> 12;
        if (entry.getType(1) == 3) {
            const char* subName = entry.getString(1);
            cell = entry.getString(2);
            EditorFolder* sub = editorUiReadFolder(self, doc, subName);
            if (sub != 0) {
                count++;
                folder->folderCells[slot] = strtod(cell, NULL);
                folder->pieceIds[slot] = 255;
                folder->folderNames[slot] = NameId<GeneralNames>(subName);
                sub->parent = NameId<GeneralNames>(name);
                self->folders.push_back(sub);
            }
        } else if (entry.getType(1) == 4) {
            LuaRef sub = entry.get(1);
            s32 idx = 0;
            stock = 0;
            // The original reads the stock (puzzle mode) from the entry, not from its piece table.
            if (raceSetup->mode == 7) {
                stock = entry.getNumber(2) >> 12;
            }
            pieceId = (s32)strtod(sub.getString(0), NULL);
            if (slot >= 0) {
                count++;
                folder->pieceIds[slot] = pieceId;
                folder->stock[slot] = stock;
            }
            idx += 2;
            shapeId = sub.getNumber(1) >> 12;
            u8Val = 1;
            if (sub.getType(idx) == 2) {
                u8Val = (u8)(sub.getNumber(idx++) >> 12);
            }
            u9Val = 1;
            if (sub.getType(idx) == 2) {
                u9Val = (u8)(sub.getNumber(idx++) >> 12);
            }
            str1 = sub.getString(idx);
            str2 = NULL;
            idx = (s32)(idx + 1);
            if (sub.inRange(idx)) {
                str2 = sub.getString(idx);
                // The original compares with the multi-character constant '/0' (0x2f30), not '\0'.
                if (str2[0] == '/0') {
                    str2 = NULL;
                }
            }
            u32 len1 = strlen(str1);
            name1 = new char[len1 + 1];
            strncpy(name1, str1, len1);
            name1[len1] = 0;
            name2 = NULL;
            if (str2 != NULL) {
                u32 len2 = strlen(str2);
                name2 = new char[len2 + 1];
                strncpy(name2, str2, len2);
                name2[len2] = 0;
            }
            inst = trackPieceCatalog;
            inst->addPiece(new TrackPieceInfo((u8)pieceId, shapeId, u8Val, u9Val, name1, name2));
        }
    }
    folder->count = count;
    return folder;
}

// EVIDENCE: shows (or hides) a folder's entries on the five buttons of the pieces bar, with the lock icons and the
//   puzzle stock. Was func_ov002_02102d1c.
extern "C" void editorUiShowFolder(EditorUi* self, EditorFolder* folder, u8 show) {
    self->pieceCursor.ptr->setVisible(0);
    if (!show) {
        for (int i = 0; i < 5; i++) {
            self->folderButtons[i].ptr->setVisible(0);
            self->pieceButtons[i].ptr->setVisible(0);
            self->lockIcons[i].ptr->setVisible(0);
        }
        self->scrollLeftButton.ptr->setVisible(0);
        self->scrollRightButton.ptr->setVisible(0);
        return;
    }
    // REVISIT: `locked` set to 0 and then to the call's result gives the ROM's `movs r0, #0` before the test (an
    // inline getter with the test in it is the likely original); the declaration order (offset before i) gives
    // the ROM's registers.
    BOOL locked;
    int offset = 0;
    int i = 0;
    int end = 5;
    if (folder->count > 5) {
        i = 1;
        end = 4;
        offset = folder->scroll - 1;
        self->scrollLeftButton.ptr->setVisible(1);
        self->scrollRightButton.ptr->setVisible(1);
        if (raceSetup->mode == 7) {
            self->stockTexts[0]->setVisible(0);
            self->stockTexts[4]->setVisible(0);
        }
    }
    Progression* prog = progression;
    for (; i < end; i++) {
        int idx = i + offset;
        s16 piece = folder->pieceIds[idx];
        if (piece != -1) {
            if (piece == 255) {
                setNodeSpriteCell(&self->folderButtons[i].ptr->sprites[0], folder->folderCells[idx]);
                self->folderButtons[i].ptr->setVisible(1);
            } else {
                setNodeSpriteCell(&self->pieceButtons[i].ptr->sprites[0], (u8)piece);
                self->pieceButtons[i].ptr->setVisible(1);
                locked = 0;
                if (raceSetup->mode != 7) {
                    locked = isBlockLocked(prog, raceSetup->environment, (u8)folder->pieceIds[idx]);
                }
                if (locked) {
                    self->pieceButtons[i].ptr->selectSound = NameId<SoundNames>((const char*)0);
                } else {
                    self->pieceButtons[i].ptr->selectSound = uiFactory->selectSound;
                }
            }
            locked = 0;
            if (raceSetup->mode != 7) {
                locked = isBlockLocked(progression, raceSetup->environment, (u8)folder->pieceIds[idx]);
            }
            self->lockIcons[i].ptr->setVisible(locked != 0);
            if (raceSetup->mode == 7) {
                char buf[4];
                snprintf(buf, 4, "%d", folder->stock[idx]);
                self->stockTexts[i]->setText(buf);
            }
        } else {
            self->lockIcons[i].ptr->setVisible(0);
        }
    }
}

// EVIDENCE: makes the folder of that name current and shows it; the up button (id 6) is greyed out in the top folder.
//   Was func_ov002_02102c28.
extern "C" void editorUiOpenFolder(EditorUi* self, const NameId<GeneralNames>& name) {
    editorUiShowFolder(self, self->currentFolder, 0);
    EditorFolder* found = 0;
    for (int i = 0; i < self->folders.size(); i++) {
        EditorFolder* folder = (EditorFolder*)self->folders[i];
        if (folder->name == name) {
            found = folder;
            break;
        }
    }
    self->currentFolder = found;
    {
        RefPtr<MenuNode> n = _ZN4Menu8findNodeEm(self->touchMenu.ptr, self->upButtonId);
        if (self->currentFolder->parent == NameId<GeneralNames>((const char*)0)) {
            n.ptr->showDisabledCells();
            n.ptr->inputEnabled = 0;
        } else if (n.ptr->inputEnabled == 0) {
            n.ptr->inputEnabled = 1;
            n.ptr->showIdleCells();
        }
    }
    editorUiShowFolder(self, self->currentFolder, 1);
    if (raceSetup->mode != 7 && self->currentFolder->pieceIds[0] != 255) {
        editorUiShowHelp(self, 0, 0);
    }
}

// EVIDENCE: copies a name into raceTrack's TrackInfo::trackName; the save screen (src/unk_020ca6cc.cpp) passes the
//   entered name. Was func_ov002_02102bf8.
extern "C" void editorUiSetTrackName(EditorUi* self, char* name) {
    (void)self;
    TrackInfo* trackInfo = &raceTrack->trackInfo;
    memset(trackInfo->trackName, 0, 12);
    copyString(trackInfo->trackName, name);
}

// Shows the help for an item (by id) on the top screen: a title, up to three lines and the icons next to them.
// EVIDENCE: shows help number `help` on the top screen ("HelpCameraTitle", "HelpDeleteTitle", ... with their lines
//   and icons). Was func_ov002_02101e68.
extern "C" void editorUiShowHelp(EditorUi* self, int help, int force) {
    if (!force && help >= 0 && help <= 4 && self->helpId >= 0 && self->helpId <= 4) {
        return;
    }
    self->helpTimer = 600;
    self->helpId = help;
    for (int i = 0; i < 7; i++) {
        self->helpIcons[i].ptr->setVisible(0);
    }
    for (int i = 0; i < 3; i++) {
        self->helpLines[i]->setVisible(0);
    }
    Unk_Vec2 title(FX32_CONST(210), 0);
    switch (self->helpId) {
    case 21: {
        self->helpTitle->setTextByName("HelpCameraTitle");
        editorUiSetHelpIcon(self, -1, 18, &title);
        Unk_Vec2 icon0Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        editorUiSetHelpIcon(self, 0, (u8)helpIconCells[self->controlScheme][0], &icon0Pos);
        self->helpLines[0]->wrapWidth = FX32_CONST(160);
        self->helpLines[0]->setTextByName("HelpCamera1");
        self->helpLines[0]->setPos(FX32_CONST(51), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        Unk_Vec2 icon1Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 1, (u8)helpIconCells[self->controlScheme][1], &icon1Pos);
        Unk_Vec2 icon2Pos(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(93));
        editorUiSetHelpIcon(self, 2, 9, &icon2Pos);
        Unk_Vec2 icon3Pos(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 3, 2, &icon3Pos);
        self->helpLines[1]->wrapWidth = FX32_CONST(130);
        self->helpLines[1]->setTextByName("HelpCamera2");
        self->helpLines[1]->setPos(FX32_CONST(100), Unk_ov002_02101cd0_FX(100));
        self->helpLines[1]->setVisible(1);
        Unk_Vec2 icon4Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 4, (u8)helpIconCells[self->controlScheme][1], &icon4Pos);
        Unk_Vec2 icon5Pos(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        editorUiSetHelpIcon(self, 5, 9, &icon5Pos);
        Unk_Vec2 icon6Pos(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 6, (u8)helpIconCells[self->controlScheme][3], &icon6Pos);
        self->helpLines[2]->wrapWidth = FX32_CONST(130);
        self->helpLines[2]->setTextByName("HelpCamera3");
        self->helpLines[2]->setPos(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        self->helpLines[2]->setVisible(1);
        break;
    }
    case 18:
        self->helpTitle->setTextByName("HelpTestTitle");
        editorUiSetHelpIcon(self, -1, 19, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpTest1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 22: {
        self->helpTitle->setTextByName("HelpBlockPlacingTitle");
        editorUiSetHelpIcon(self, -1, 23, &title);
        Unk_Vec2 icon0Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        editorUiSetHelpIcon(self, 0, (u8)helpIconCells[self->controlScheme][0], &icon0Pos);
        self->helpLines[0]->wrapWidth = FX32_CONST(130);
        self->helpLines[0]->setTextByName("HelpBlockPlacing1");
        self->helpLines[0]->setPos(FX32_CONST(51), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        Unk_Vec2 icon1Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 1, 2, &icon1Pos);
        self->helpLines[1]->wrapWidth = FX32_CONST(130);
        self->helpLines[1]->setTextByName("HelpBlockPlacing2");
        self->helpLines[1]->setPos(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        self->helpLines[1]->setVisible(1);
        Unk_Vec2 icon4Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 4, (u8)helpIconCells[self->controlScheme][1], &icon4Pos);
        Unk_Vec2 icon5Pos(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        editorUiSetHelpIcon(self, 5, 9, &icon5Pos);
        Unk_Vec2 icon6Pos(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 6, (u8)helpIconCells[self->controlScheme][0], &icon6Pos);
        self->helpLines[2]->wrapWidth = FX32_CONST(130);
        self->helpLines[2]->setTextByName("HelpBlockPlacing3");
        self->helpLines[2]->setPos(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        self->helpLines[2]->setVisible(1);
        break;
    }
    case 23: {
        self->helpTitle->setTextByName("HelpPlacingVehicleTitle");
        editorUiSetHelpIcon(self, -1, 19, &title);
        Unk_Vec2 icon0Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        editorUiSetHelpIcon(self, 0, (u8)helpIconCells[self->controlScheme][0], &icon0Pos);
        self->helpLines[0]->wrapWidth = FX32_CONST(130);
        self->helpLines[0]->setTextByName("HelpPlacingVehicle1");
        self->helpLines[0]->setPos(FX32_CONST(51), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        Unk_Vec2 icon1Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 1, 2, &icon1Pos);
        self->helpLines[1]->wrapWidth = FX32_CONST(130);
        self->helpLines[1]->setTextByName("HelpPlacingVehicle2");
        self->helpLines[1]->setPos(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        self->helpLines[1]->setVisible(1);
        Unk_Vec2 icon4Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 4, (u8)helpIconCells[self->controlScheme][1], &icon4Pos);
        Unk_Vec2 icon5Pos(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        editorUiSetHelpIcon(self, 5, 9, &icon5Pos);
        Unk_Vec2 icon6Pos(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 6, (u8)helpIconCells[self->controlScheme][0], &icon6Pos);
        self->helpLines[2]->wrapWidth = FX32_CONST(130);
        self->helpLines[2]->setTextByName("HelpPlacingVehicle3");
        self->helpLines[2]->setPos(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        self->helpLines[2]->setVisible(1);
        break;
    }
    case 20:
        self->helpTitle->setTextByName("HelpObjectivesTitle");
        editorUiSetHelpIcon(self, -1, 27, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpObjectives1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        self->helpLines[1]->wrapWidth = FX32_CONST(220);
        self->helpLines[1]->setTextByName("HelpObjectives2");
        self->helpLines[1]->setPos(FX32_CONST(20), FX32_CONST(100));
        self->helpLines[1]->setVisible(1);
        break;
    case 19:
        self->helpTitle->setTextByName("HelpValidateTitle");
        editorUiSetHelpIcon(self, -1, 21, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpValidate1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 6: {
        self->helpTitle->setTextByName("HelpBlockTitle");
        editorUiSetHelpIcon(self, -1, 22, &title);
        Unk_Vec2 icon0Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        editorUiSetHelpIcon(self, 0, 5, &icon0Pos);
        self->helpLines[0]->wrapWidth = FX32_CONST(160);
        self->helpLines[0]->setTextByName("HelpBlock1");
        self->helpLines[0]->setPos(FX32_CONST(51), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        Unk_Vec2 icon1Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 1, 6, &icon1Pos);
        self->helpLines[1]->wrapWidth = FX32_CONST(130);
        self->helpLines[1]->setTextByName("HelpBlock2");
        self->helpLines[1]->setPos(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        self->helpLines[1]->setVisible(1);
        Unk_Vec2 icon4Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 4, 7, &icon4Pos);
        self->helpLines[2]->wrapWidth = FX32_CONST(130);
        self->helpLines[2]->setTextByName("HelpBlock3");
        self->helpLines[2]->setPos(FX32_CONST(51), Unk_ov002_02101cd0_FX(140));
        self->helpLines[2]->setVisible(1);
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        self->helpTitle->setTextByName("HelpDragDropTitle");
        editorUiSetHelpIcon(self, -1, 23, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpDragDrop1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 9:
        self->helpTitle->setTextByName("HelpSelectTitle");
        editorUiSetHelpIcon(self, -1, 26, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpSelect1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 25: {
        self->helpTitle->setTextByName("HelpSelect2Title");
        editorUiSetHelpIcon(self, -1, 26, &title);
        Unk_Vec2 icon0Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        editorUiSetHelpIcon(self, 0, 17, &icon0Pos);
        self->helpLines[0]->wrapWidth = FX32_CONST(130);
        self->helpLines[0]->setTextByName("HelpSelect2_1");
        self->helpLines[0]->setPos(FX32_CONST(51), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        Unk_Vec2 icon1Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 1, 14, &icon1Pos);
        Unk_Vec2 icon2Pos(Unk_ov002_02101cd0_FX(52), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 2, 32, &icon2Pos);
        self->helpLines[1]->wrapWidth = FX32_CONST(130);
        self->helpLines[1]->setTextByName("HelpSelect2_2");
        self->helpLines[1]->setPos(FX32_CONST(95), Unk_ov002_02101cd0_FX(100));
        self->helpLines[1]->setVisible(1);
        Unk_Vec2 icon4Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 4, 16, &icon4Pos);
        Unk_Vec2 icon5Pos(Unk_ov002_02101cd0_FX(52), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 5, 15, &icon5Pos);
        self->helpLines[2]->wrapWidth = FX32_CONST(130);
        self->helpLines[2]->setTextByName("HelpSelect2_3");
        self->helpLines[2]->setPos(FX32_CONST(95), Unk_ov002_02101cd0_FX(140));
        self->helpLines[2]->setVisible(1);
        break;
    }
    case 26: {
        self->helpTitle->setTextByName("HelpSelect3Title");
        editorUiSetHelpIcon(self, -1, 26, &title);
        Unk_Vec2 icon0Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        editorUiSetHelpIcon(self, 0, (u8)helpIconCells[self->controlScheme][0], &icon0Pos);
        self->helpLines[0]->wrapWidth = FX32_CONST(130);
        self->helpLines[0]->setTextByName("HelpSelect3_1");
        self->helpLines[0]->setPos(FX32_CONST(51), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        Unk_Vec2 icon1Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        editorUiSetHelpIcon(self, 1, 2, &icon1Pos);
        self->helpLines[1]->wrapWidth = FX32_CONST(130);
        self->helpLines[1]->setTextByName("HelpSelect3_2");
        self->helpLines[1]->setPos(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        self->helpLines[1]->setVisible(1);
        Unk_Vec2 icon4Pos(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 4, (u8)helpIconCells[self->controlScheme][1], &icon4Pos);
        Unk_Vec2 icon5Pos(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        editorUiSetHelpIcon(self, 5, 9, &icon5Pos);
        Unk_Vec2 icon6Pos(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        editorUiSetHelpIcon(self, 6, (u8)helpIconCells[self->controlScheme][0], &icon6Pos);
        self->helpLines[2]->wrapWidth = FX32_CONST(130);
        self->helpLines[2]->setTextByName("HelpSelect3_3");
        self->helpLines[2]->setPos(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        self->helpLines[2]->setVisible(1);
        break;
    }
    case 7:
        self->helpTitle->setTextByName("HelpFreedrawTitle");
        editorUiSetHelpIcon(self, -1, 28, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpFreedraw1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 13:
        self->helpTitle->setTextByName("HelpClearAllTitle");
        editorUiSetHelpIcon(self, -1, 30, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpClearAll1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 5:
        self->helpTitle->setTextByName("HelpExitTitle");
        editorUiSetHelpIcon(self, -1, 31, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpExit1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 17:
        self->helpTitle->setTextByName("HelpLoadTitle");
        editorUiSetHelpIcon(self, -1, 34, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpLoad1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 16:
        self->helpTitle->setTextByName("HelpSaveTitle");
        editorUiSetHelpIcon(self, -1, 33, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpSave1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        break;
    case 24:
        self->helpTitle->setTextByName("HelpPuzzleTitle");
        editorUiSetHelpIcon(self, -1, 35, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpPuzzle1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        self->helpLines[1]->wrapWidth = FX32_CONST(220);
        self->helpLines[1]->setTextByName("HelpPuzzle2");
        self->helpLines[1]->setPos(FX32_CONST(20), Unk_ov002_02101cd0_FX(105));
        self->helpLines[1]->setVisible(1);
        break;
    case 8:
        self->helpTitle->setTextByName("HelpDeleteTitle");
        editorUiSetHelpIcon(self, -1, 29, &title);
        self->helpLines[0]->wrapWidth = FX32_CONST(220);
        self->helpLines[0]->setTextByName("HelpDelete1");
        self->helpLines[0]->setPos(FX32_CONST(20), FX32_CONST(60));
        self->helpLines[0]->setVisible(1);
        self->helpLines[1]->wrapWidth = FX32_CONST(220);
        self->helpLines[1]->setTextByName("HelpDelete2");
        self->helpLines[1]->setPos(FX32_CONST(20), Unk_ov002_02101cd0_FX(100));
        self->helpLines[1]->setVisible(1);
        break;
    }
}

// EVIDENCE: places one help icon (idx -1: the title's) at a position with a cell. Was func_ov002_02101dfc.
extern "C" void editorUiSetHelpIcon(EditorUi* self, s32 idx, u16 cell, const Unk_Vec2* pos) {
    if (idx < 0) {
        NodeSprite& sprite = self->helpTitleIcon.ptr->sprites[0];
        sprite.sprite.ptr->visible = 1;
        sprite.sprite.ptr->setPos(pos->x, pos->y);
        sprite.sprite.ptr->setCell(cell);
    } else {
        NodeSprite& sprite = self->helpIcons[idx].ptr->sprites[0];
        self->helpIcons[idx].ptr->setVisible(1);
        sprite.sprite.ptr->setPos(pos->x, pos->y);
        sprite.sprite.ptr->setCell(cell);
    }
}

// EVIDENCE: slides the toolbar's buttons in (show) or out to the left (all but the tab button disabled); button 35
//   toggles it, toolbarTimer hides it. Was func_ov002_02101d0c.
extern "C" void editorUiShowToolbar(EditorUi* self, u8 show) {
    if (self->toolbarMoving != 0) {
        return;
    }
    if (show != 0) {
        for (int i = 0; i < self->toolbarCount; i++) {
            self->toolbarButtons[i].ptr->moveTo((fx32)((double)((i * 24) << 12) + 0.5), 0, 20);
        }
        self->toolbarTimer = 600;
    } else {
        for (int i = 0; i < self->toolbarCount; i++) {
            self->toolbarButtons[i].ptr->moveTo((fx32)((double)((i * 24 - self->toolbarCount * 24) << 12) + 0.5), 0, 20);
            if (i != self->toolbarCount - 1) {
                self->toolbarButtons[i].ptr->inputEnabled = 0;
            }
        }
    }
    self->toolbarMoving = 1;
    self->toolbarShown = show;
}

// EVIDENCE: shows or hides moveUpButton/moveDownButton and keeps it in moveButtonsShown (not shown while
//   pieceMoveButtonsShown); TrackEditor shows them while the shoulder key (shoulderKeyMode, Unk_0209d25c_keys[10]) is held (no new piece, not placing the
//   test start) and hides them otherwise.
//   Was func_ov002_02101cd0.
extern "C" void editorUiShowMoveButtons(EditorUi* self, u8 moveButtonsShown) {
    if (moveButtonsShown != 0 && self->pieceMoveButtonsShown != 0) {
        return;
    }
    self->moveUpButton.ptr->setVisible(moveButtonsShown);
    self->moveDownButton.ptr->setVisible(moveButtonsShown);
    self->moveButtonsShown = moveButtonsShown;
}
