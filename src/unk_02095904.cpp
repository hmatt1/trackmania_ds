// 0x02095904..0x02097604 (.text), 0x020e1648..0x020e1a90 (.data): one translation unit, Thumb.
//
// NetworkFileTransfer, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x3d): it sends the files a
// race needs from one player's card to the others over the network layer, a file at a time in pieces of 0x1f0 bytes.
// vf3 makes the list of files (fileList: the track's texture batch, its sky, its scene, the cars' models, the HUD's
// graphics, ...), vf4 runs the transfer and handles the messages (types 17..19), vf5 frees what is left. The
// receiving side keeps each file in memory (fileSystem's createMemoryFile) and hands it to the loader its name's ending asks
// for (".hzc", ".dcsc", ".ncgr"). The functions come in the reverse of their order here, then the copies of the
// vector's templates.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>
#include <string.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_02046e5c.h"
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
#include "unk_0205e334.h"
#include "unk_0203df5c.h"
#include "unk_02042750.h"
#include "unk_020416bc.h"
#include "unk_020dd150.h"
#include "unk_020f35d0.h"
#include "unk_020f35ec.h"
#include "unk_020f5720.h"
#include "unk_020ffc44.h"
#include "unk_020935ac.h"

#include "unk_0204c114_impl.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// raceSetup's list (src/unk_02093890.cpp); only what this file reads.
struct RaceSetupPlayer {
    s32 kind;  // See src/unk_02093890.cpp. Was unk_00.
    s32 environment;  // See src/unk_02093890.cpp. Was unk_04.
    s32 carModel;  // See src/unk_02093890.cpp. Was unk_08.
    s32 ghostIndex;  // See src/unk_02093890.cpp. Was unk_0C.
};

struct RaceSetup {
    u8 unk_00[4];
    std::vector<RaceSetupPlayer> players;  // See src/unk_02093890.cpp. Was unk_04.
    u8 unk_10[0x10];
    s32 environment;  // See src/unk_02093890.cpp. Was unk_20.
    u8 unk_24[8];
    s32 trackNumber;  // See src/unk_02093890.cpp. Was unk_2C.

    // REVISIT: an inline getter stand-in. Written as players.at(i) in the call, at() comes after raceSetupGetEnvironmentName; the
    // ROM calls at() first, as an inline function's call comes out.
    RaceSetupPlayer& func_at(u32 i) { return players.at(i); }
};

// The list of three objects (src/unk_02091d48.cpp).
struct GameModes {
    u8 unk_00[0x10];
    GameModes();
    void leaveMode(int mode);
};

// EVIDENCE: a view of HeapControl (heapControl, src/unk_020771d0.cpp). Was Unk_020e061c_I.
struct HeapControlView {
    virtual void onModeEnter(int mode);
    virtual void onModeLeave();
    virtual void vf2();
    virtual void trimHeap();
};

struct RaceTrack {
    u8 unk_0000[0x5c];
    u32 pieceCount;  // See src/unk_ov002_021134b8.cpp. Was unk_005C.
    u8 pieces[0x23b4 - 0x60];  // See src/unk_ov002_021134b8.cpp (the pieces and the grid, as bytes). Was unk_0060.
    u8 maxDupIndex[127];  // See src/unk_ov002_021134b8.cpp. Was unk_23B4.
    u8 unk_2433[0x24c4 - 0x2433];
    RaceTrack();
    ~RaceTrack();
};

struct TrackPieceCatalog {
    u8 unk_00[0x18];
    TrackPieceCatalog();
    ~TrackPieceCatalog();
    void loadLayout(const char* envName);
    void clearPieces();
};

struct TrackLoader {
    u8 unk_000[0x2b4];
    u32 bitCount;  // See src/unk_ov002_02128c58.cpp. Was unk_2B4.
    u32 bitPos;  // See src/unk_ov002_02128c58.cpp. Was unk_2B8.
    TrackLoader() : bitCount(0), bitPos(0) {}
};

struct CameraManager {
    u8 unk_00[0x58];
    CameraManager();
    ~CameraManager();
};

struct TrackScene {
    u8 unk_00[0x104];
    TrackScene();
    ~TrackScene();
};

// REVISIT: a stand-in. The list trackLoaderListFiles fills is a vector of another type than unk_2C's: its
// destructor and erase_at_end are copies of their own (0x02097220, 0x020974d8). What its element or allocator is is
// not known; a class deriving from std::string gives the copies.
// EVIDENCE: a track file's path (see src/unk_ov002_02128c58.cpp's TrackFileName). Was Unk_0212a500_Str.
struct TrackFileName : std::string {};

extern "C" {
extern RaceSetup* raceSetup;
extern GameModes* gameModes;
extern HeapControlView* heapControl;
extern RaceTrack* raceTrack;
extern TrackPieceCatalog* trackPieceCatalog;
extern TrackLoader* trackLoader;
extern CameraManager* cameraManager;
extern TrackScene* trackScene;

void audioManagerUnloadSounds(AudioManager* self);
const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment);
const char* raceSetupGetTimeOfDayName(RaceSetup* self);
const char* raceSetupGetDifficultyName(RaceSetup* self);
void trackSceneSetLights(TrackScene* p);
void raceTrackLoad(RaceTrack* self);
void trackLoaderListFiles(TrackLoader* self, s32 trackNumber, const char* env, const char* mode,
                         std::vector<TrackFileName>* files, u8 count, void* pieces, void* unused);
}
static inline void loadLayout(TrackPieceCatalog* self, const char* env) {
    self->loadLayout(env);
}
static inline void clearPieces(TrackPieceCatalog* self) {
    self->clearPieces();
}

// ---- the unit ----

// The messages (types 17, 18, 19): kindAndValue's top four bits are a kind, its low 24 bits a value.
// EVIDENCE: message 17 (a file's start: kind 1, the file's index, its size and name; kind 3 the end) and the header
//   NetworkFileTransfer::update reads every message's type from. Was Unk_02097188_Msg.
struct FileTransferMsg {
    s32 type;  // EVIDENCE: 17, 18 or 19 (update dispatches on it). Was unk_00.
    u32 kindAndValue;  // EVIDENCE: kind << 28 | a 24-bit value (file index or offset). Was unk_04.
    s32 fileSize;  // EVIDENCE: the file's size (onFileStart keeps it as fileSize). Was unk_08.
    char fileName[0x80];  // EVIDENCE: the file's name (onFileStart creates the memory file by it). Was unk_0C.
};

// EVIDENCE: message 18, a player's answer (kind 1: has the start of file index; kind 3: has the file up to
//   offset). Was Unk_02097188_Msg8.
struct FileTransferAnswer {
    s32 type;  // EVIDENCE: 18. Was unk_00.
    u32 kindAndValue;  // EVIDENCE: kind << 28 | file index or offset. Was unk_04.
};

// EVIDENCE: message 19, a piece of 0x1f0 bytes of the file at an offset (kind 2). Was Unk_02097188_Msg19.
struct FileTransferPiece {
    s32 type;  // EVIDENCE: 19. Was unk_00.
    u32 kindAndValue;  // EVIDENCE: 2 << 28 | the piece's offset in the file. Was unk_04.
    u8 data[0x1f0];  // EVIDENCE: the piece's bytes (memcpy to/from the file at the offset). Was unk_08.
};

// EVIDENCE: the game state (0x3d) that sends the files a network race needs (the track's texture batch, sky and
//   scene, the cars' models, the HUD's graphics) from the host's card to the other players in pieces of 0x1f0 bytes
//   (messages 17 start, 18 answer, 19 piece) and hands each received file to its loader by its ending (".hzc",
//   ".dcsc", ".ncgr"); then switches to the network race (0x27). Was Unk_02097188.
struct NetworkFileTransfer : GameState {
    s32 state;  // EVIDENCE: 1 send a file's start, 2 receiving, 3 send its pieces, 4 done. Was unk_10.
    s32 offset;  // EVIDENCE: the offset reached in the file. Was unk_14.
    s32 pieceAhead;  // EVIDENCE: which of three pieces ahead is sent next. Was unk_18.
    s32 fileSize;  // EVIDENCE: the file's size (message 17's value). Was unk_1C.
    std::string fileName;  // EVIDENCE: the received file's name (message 17's text). Was unk_20.
    std::vector<std::string> fileList;  // EVIDENCE: the files to send, made by enter. Was unk_2C.
    s32 fileIndex;  // EVIDENCE: the index in fileList of the file being sent. Was unk_38.
    u8* sendData;  // EVIDENCE: the file being sent, read in by readFileToSend. Was unk_3C.
    void* receiveData;  // EVIDENCE: the file being received (fileSystem's createMemoryFile). Was unk_40.
    s32 doneFrames;  // EVIDENCE: frames left in state 4 before the switch to the race. Was unk_44.
    s32 playerMask;  // EVIDENCE: a bit per player (wirelessLayer->getPlayerMask()). Was unk_48.
    s32 otherPlayerCount;  // EVIDENCE: the number of other players (vf39), the answers to wait for. Was unk_4C.
    s32 answers[3];  // EVIDENCE: per other player: its answer (1, or the offset it has). Was unk_50.

    NetworkFileTransfer();
    virtual ~NetworkFileTransfer();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    void onFileStart(FileTransferMsg* msg, u32 from);
    void onAnswer(FileTransferMsg* msg, u32 from);
    void onFilePiece(FileTransferMsg* msg, u32 from);
    void readFileToSend();
};

// EVIDENCE: see the class. Was Unk_02097188::Unk_02097188.
NetworkFileTransfer::NetworkFileTransfer() : GameState(0x3d, -1), sendData(0), receiveData(0) {
}

NetworkFileTransfer::~NetworkFileTransfer() {
}

void NetworkFileTransfer::enter(int prevState) {
    char path[0x40];
    if (application->loadedOverlays & 1) {
        if (gameModes == 0) {
            gameModes = new GameModes;
        }
        gameModes->leaveMode(0);
    }
    if (application->loadedOverlays & 2) {
        if (gameModes == 0) {
            gameModes = new GameModes;
        }
        gameModes->leaveMode(1);
    }
    application->switchToOverlay2();
    application->showLoadingScreen(TRUE, 5, 1);
    if (networkLink->isHost()) {
        RaceSetup* setup = raceSetup;
        state = 1;
        u32 i;
        sprintf(path, "graphics/tracks/%s/texturebatch.nsbmd", raceSetupGetEnvironmentShortName(setup));
        fileList.push_back(std::string(path));
        sprintf(path, "graphics/sky/%s/sky_%s.nsbmd", raceSetupGetEnvironmentShortName(setup), raceSetupGetTimeOfDayName(setup));
        fileList.push_back(std::string(path));
        sprintf(path, "scenes/%s/%s/%d.dcsc", raceSetupGetEnvironmentShortName(setup), raceSetupGetDifficultyName(setup), setup->trackNumber);
        fileList.push_back(std::string(path));
        if (trackLoader == 0) {
            trackLoader = new TrackLoader;
        }
        if (trackPieceCatalog == 0) {
            trackPieceCatalog = new TrackPieceCatalog;
        }
        // REVISIT: the ROM reads trackPieceCatalog before it calls raceSetupGetEnvironmentShortName.
        TrackPieceCatalog* catalog = trackPieceCatalog;
        loadLayout(catalog, raceSetupGetEnvironmentShortName(setup));
        if (cameraManager == 0) {
            cameraManager = new CameraManager;
        }
        if (raceTrack == 0) {
            raceTrack = new RaceTrack;
        }
        if (trackScene == 0) {
            trackScene = new TrackScene;
        }
        trackSceneSetLights(trackScene);
        RaceTrack* track = raceTrack;
        raceTrackLoad(track);
        std::vector<TrackFileName> files;
        s32 n = setup->trackNumber;
        TrackLoader* loader = trackLoader;
        const char* env = raceSetupGetEnvironmentShortName(setup);
        trackLoaderListFiles(loader, n, env, raceSetupGetDifficultyName(setup), &files, track->pieceCount, track->pieces, track->maxDupIndex);
        for (int j = 0; j < files.size(); j++) {
            std::string s(files[j]);
            s.replace(0, 0, "graphics/");
            fileList.push_back(s);
        }
        delete trackScene;
        trackScene = 0;
        delete raceTrack;
        raceTrack = 0;
        delete cameraManager;
        cameraManager = 0;
        clearPieces(trackPieceCatalog);
        delete trackPieceCatalog;
        trackPieceCatalog = 0;
        for (i = 0; i < setup->players.size(); i++) {
            char buf[0x100];
            sprintf(buf, "graphics/cars/%s/%d/lod1.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment), setup->func_at(i).carModel);
            fileList.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/%d/lod3.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment), setup->func_at(i).carModel);
            fileList.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/lwheel.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment));
            fileList.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/rwheel.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment));
            fileList.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/shadow.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment));
            fileList.push_back(std::string(buf));
            if (setup->environment == 0) {
                sprintf(buf, "graphics/cars/%s/%d/fl.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment), setup->func_at(i).carModel);
                fileList.push_back(std::string(buf));
                sprintf(buf, "graphics/cars/%s/%d/fr.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment), setup->func_at(i).carModel);
                fileList.push_back(std::string(buf));
                sprintf(buf, "graphics/cars/%s/%d/rl.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment), setup->func_at(i).carModel);
                fileList.push_back(std::string(buf));
                sprintf(buf, "graphics/cars/%s/%d/rr.nsbmd", raceSetupGetEnvironmentName(setup, setup->environment), setup->func_at(i).carModel);
                fileList.push_back(std::string(buf));
            }
        }
        if (setup->environment == 0) {
            fileList.push_back(std::string("graphics/tracks/sta/stadiumside.nsbmd"));
            fileList.push_back(std::string("graphics/tracks/sta/stadiumscreen.nsbmd"));
            fileList.push_back(std::string("graphics/misc/stadiumgrass/stadiumgrass.nsbmd"));
        }
        sprintf(path, "graphics/2dmaps/common/hud/screen/MultiHUDBottomScreen.ncgr");
        fileList.push_back(std::string(path));
        sprintf(path, "graphics/2dmaps/common/hud/screen/BlankTextStrip.ncgr");
        fileList.push_back(std::string(path));
        sprintf(path, "graphics/2dmaps/common/hud/screen/pausebottomscreen.ncgr");
        fileList.push_back(std::string(path));
        fileList.push_back(std::string("graphics/misc/arrow/arrow.nsbmd"));
        fileList.push_back(std::string("graphics/network/font.nsbmd"));
        fileList.push_back(std::string("graphics/particles/ball.nsbmd"));
        fileList.push_back(std::string("graphics/particles/finesmoke.nsbmd"));
        fileList.push_back(std::string("graphics/particles/spray.nsbmd"));
        fileList.push_back(std::string("graphics/hud/backing.nsbmd"));
    } else {
        if (trackScene == 0) {
            trackScene = new TrackScene;
        }
        trackSceneSetLights(trackScene);
        delete trackScene;
        trackScene = 0;
        state = 0;
    }
    playerMask = wirelessLayer->getPlayerMask();
    otherPlayerCount = wirelessLayer->getOtherPlayerCount();
    answers[0] = answers[1] = answers[2] = 0;
    fileIndex = 0;
    pieceAhead = 0;
    sendData = 0;
}

void NetworkFileTransfer::update(int frames) {
    u32 size;
    u32 from;
    FileTransferMsg* msg;
    while ((msg = (FileTransferMsg*)networkLink->receive(&from, &size)) != 0) {
        s32 type = msg->type;
        if (type == 17) {
            onFileStart(msg, from);
        } else if (type == 18) {
            onAnswer(msg, from);
        } else if (type == 19) {
            onFilePiece(msg, from);
        }
        networkLink->release();
    }
    if (state == 1) {
        readFileToSend();
        offset = 0;
        pieceAhead = 0;
        FileTransferMsg message;
        message.type = 17;
        message.kindAndValue = fileIndex | 0x10000000;
        message.fileSize = fileSize;
        strcpy(message.fileName, fileList[fileIndex].c_str());
        wirelessLayer->send(&message, sizeof(message), 0);
    } else if (state == 3) {
        FileTransferPiece message;
        message.type = 19;
        s32 off = offset + pieceAhead * 0x1f0;
        message.kindAndValue = off | 0x20000000;
        s32 n = 0x1f0;
        if (off + n > fileSize) {
            n = fileSize - off;
        }
        if (n > 0) {
            memcpy(message.data, sendData + off, n);
        }
        pieceAhead++;
        if (pieceAhead == 3) {
            pieceAhead = 0;
        }
        wirelessLayer->send(&message, sizeof(message), 1);
    } else if (state == 2) {
        FileTransferAnswer message;
        message.type = 18;
        message.kindAndValue = offset | 0x30000000;
        wirelessLayer->send(&message, sizeof(message), 1);
    } else if (state == 4) {
        doneFrames--;
        if (doneFrames == 0) {
            application->showLoadingScreen(FALSE, 0, 1);
            switchMode(1, 0x27, 0);
            return;
        }
    }
    if (!networkLink->isConnected() ||
        (networkLink->isHost() && wirelessLayer->getPlayerMask() != playerMask)) {
        audioManager->fullUnload = 1;
        audioManagerUnloadSounds(audioManager);
        application->showLoadingScreen(FALSE, 0, 1);
        networkLink->end(0);
        switchMode(0, 0x3c, 0);
    }
    // REVISIT: the ROM reads graphicsManager before it calls vf30; written in one expression it reads it after.
    GraphicsManagerBase* gfx = graphicsManager;
    gfx->setLoadingSpriteCell(1, wirelessLayer->getLinkLevel() + 10);
}

void NetworkFileTransfer::leave(int nextState) {
    delete[] sendData;
    sendData = 0;
    if (receiveData != 0) {
        fileSystem->freeMemoryFile(receiveData);
    }
    receiveData = 0;
    std::string s;
    fileName.swap(s);  // std::string::swap: the copy kept is src/unk_020958a4.cpp's (0x020958d0)
    std::vector<std::string> emptyList;
    emptyList.swap(fileList);
    brightnessFadeSet(brightnessFade, 0x1000, 0x1000, 0x3f, 0x3f);
}

// EVIDENCE: handles message 17: a file's start (its name and size; allocates receiveData) or the end. Was
//   func_02095e64.
void NetworkFileTransfer::onFileStart(FileTransferMsg* msg, u32 from) {
    u32 kind = msg->kindAndValue >> 28;
    if (kind == 1) {
        offset = 0;
        state = 2;
        fileSize = msg->fileSize;
        if (receiveData == 0) {
            std::string s(msg->fileName);
            u32 len = strlen(s.c_str());
            if (strcmp(s.c_str() + len - 8, "_dup.hzc") == 0) {
                s.erase(len - 9, len);
                s.append(".hzc");
            }
            fileName = msg->fileName;
            receiveData = fileSystem->createMemoryFile(s.c_str(), fileSize);
        }
        FileTransferAnswer answer;
        answer.type = 18;
        answer.kindAndValue = (msg->kindAndValue & 0xffffff) | 0x10000000;
        wirelessLayer->send(&answer, sizeof(answer), 0);
    } else if (kind == 3) {
        state = 4;
        doneFrames = 8;
    }
}

// An answer (type 18): a player has the start of a file (kind 1) or has the file up to an offset (kind 3).
// EVIDENCE: handles message 18: a player's answer; when all have the file, the next one. Was func_02095d14.
void NetworkFileTransfer::onAnswer(FileTransferMsg* msg, u32 from) {
    s32 n = from;
    if (state == 1) {
        u32 w = msg->kindAndValue;
        if ((w >> 28) == 1 && (w & 0xffffff) == fileIndex) {
            s32 k = 0;
            for (s32 i = 1; i < n; i++) {
                if (((playerMask >> i) & 1) == 1) {
                    k++;
                }
            }
            answers[k] = 1;
        }
        BOOL all = TRUE;
        for (s32 i = 0; i < otherPlayerCount; i++) {
            if (answers[i] != 1) {
                all = FALSE;
            }
        }
        if (all) {
            answers[0] = answers[1] = answers[2] = 0;
            state = 3;
            pieceAhead = 0;
        }
    } else if (state == 3) {
        u32 w = msg->kindAndValue;
        if ((w >> 28) == 3) {
            s32 k = 0;
            for (s32 i = 1; i < n; i++) {
                if (((playerMask >> i) & 1) == 1) {
                    k++;
                }
            }
            answers[k] = w & 0xffffff;
            s32 min = 0xffffff;
            for (s32 i = 0; i < otherPlayerCount; i++) {
                if (answers[i] < min) {
                    min = answers[i];
                }
            }
            if (min >= offset + 0x1f0) {
                offset += 0x1f0;
                pieceAhead--;
                if (pieceAhead < 0) {
                    pieceAhead = 0;
                }
            }
            if (min >= fileSize) {
                delete[] sendData;
                sendData = 0;
                fileIndex++;
                if (fileIndex == fileList.size()) {
                    FileTransferMsg message;
                    message.type = 17;
                    message.kindAndValue = 0x30ffffff;
                    message.fileSize = 0xffffff;
                    wirelessLayer->send(&message, sizeof(message), 0);
                    state = 4;
                    doneFrames = 8;
                } else {
                    state = 1;
                }
                heapControl->trimHeap();
            }
        }
    }
}

// EVIDENCE: handles message 19: copies a piece at offset; at the end loads the file by its ending. Was
//   func_020959f4.
void NetworkFileTransfer::onFilePiece(FileTransferMsg* msg, u32 from) {
    if ((((FileTransferPiece*)msg)->kindAndValue & 0xffffff) != offset) {
        return;
    }
    u8* buf = (u8*)receiveData;
    if (buf == 0) {
        return;
    }
    s32 n = 0x1f0;
    if (offset + n > fileSize) {
        n = fileSize - offset;
    }
    memcpy(buf + offset, ((FileTransferPiece*)msg)->data, n);
    offset += 0x1f0;
    if (offset < fileSize) {
        return;
    }
    offset = fileSize;
    if (strncmp(fileName.c_str(), "graphics", 5) == 0) {
        fileName.erase(0, 9);
    }
    if (strncmp(fileName.c_str(), "scenes", 5) == 0) {
        fileName.erase(0, 7);
    }
    if (strncmp(fileName.c_str(), "2dmaps", 5) == 0) {
        fileName.erase(0, 14);
    }
    BOOL hzc = FALSE;
    BOOL dcsc = FALSE;
    BOOL ncgr = FALSE;
    u32 dot = fileName.rfind('.');
    if (dot != std::string::npos) {
        if (strcmp(fileName.c_str() + dot, ".hzc") == 0) {
            hzc = TRUE;
        } else if (strcmp(fileName.c_str() + dot, ".dcsc") == 0) {
            dcsc = TRUE;
        } else if (strcmp(fileName.c_str() + dot, ".ncgr") == 0) {
            ncgr = TRUE;
        }
        fileName.erase(dot, strlen(fileName.c_str()));
    }
    if (hzc) {
        RefPtr<CollisionShape> shape(
            CollisionWorldHolder<CollisionWorldBase>::s_instance->createTrimesh(NameId<GraphicsNames>(fileName.c_str()), 1));
    } else if (dcsc) {
        ResourceTable<ScriptTable>::Single::getInstance()->get(
            NameId<ScriptNames>(fileName.c_str()), 0);
    } else if (ncgr) {
        graphicsManager->loadMap(NameId<MapNames>(fileName.c_str()), 0);
    } else {
        graphicsManager->loadModel(NameId<GraphicsNames>(fileName.c_str()), 0);
    }
    fileSystem->freeMemoryFile(receiveData);
    receiveData = 0;
}

// EVIDENCE: reads fileList[fileIndex] from the card into sendData ("_dup.hzc" read as ".hzc"). Was func_02095904.
void NetworkFileTransfer::readFileToSend() {
    if (sendData != 0) {
        return;
    }
    answers[0] = answers[1] = answers[2] = 0;
    std::string s(fileList[fileIndex]);
    u32 len = strlen(s.c_str());
    if (strcmp(s.c_str() + len - 8, "_dup.hzc") == 0) {
        s.erase(len - 9, len);
        s.append(".hzc");
    }
    FileStream* file = fileSystem->open(s.c_str(), 1);
    if (file != 0) {
        fileSize = file->getSize();
        sendData = new u8[fileSize];
        file->read(sendData, fileSize);
        file->close();
        delete file;
    }
}
