// Overlay 2, 0x0210f770..0x021108dc (.text), 0x0212b72c..0x0212b738 (.rodata), 0x0212d264..0x0212d2c8 (.data),
// 0x0212c2b4..0x0212c3d8 (.init, the __sinit), 0x0212c724..0x0212c728 (.ctor), 0x0212e518..0x0212e594 (.bss): one
// translation unit, all ARM code.
//
// TriggerList (triggerList, made and deleted in src/unk_02091efc.cpp): the list of the track's
// triggers (src/unk_ov002_0211e7ac.cpp and main's src/unk_020a6b5c.cpp hand them over with triggerListAdd), up to
// 127 in a list linked by index, as the file system's lists (src/unk_020f5720.h). Each frame (triggerListUpdate)
// it tells each trigger where the local player's car is heading (testPoint) and where the player of playerManagerGetLocalPlayer is (update); it moves the triggers
// by a matrix (moveGroup), sorts them by address (sort), finds one by name (triggerListFind) and drops the ones marked
// for it (triggerListReset). It is one of the elements of trackObjectSetup (src/unk_ov002_0211e7ac.cpp).
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include <nitro.h>
#include <string.h>
#include <string>
#include <vector>

#include "unk_020578d4.h"
#include "unk_020f5728.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// A trigger (main's Trigger, src/unk_020a6154.h).
// EVIDENCE: the list's partial view of Trigger (same fields and slots). Was Unk_ov002_0212e518_T.
// REVISIT: a view of Trigger: update is called here with the camera player's position, which that header's update
// does not take.
struct TriggerView {
    std::string unk_04;
    MtxFx43 unk_10;
    MtxFx43 unk_40;
    s32 playerMask;  // a bit per player
    u16 unk_74;
    s32 insideMask;
    u16 unk_7C;
    u8 enabled : 1;
    u8 unk_7E_1 : 1;  // to be dropped (triggerListReset)
    u8 markerVisible : 1;
    u8 unk_7E_3 : 1;  // left alone by triggerListUpdate unless unk_44
    u8 unk_7E_4 : 1;

    virtual ~TriggerView();
    virtual void setPosition(const VecFx32* v);
    virtual void setMatrix(const MtxFx43* m);
    virtual void vf4(fx32 s);
    virtual void resetPoint(int i, const VecFx32* v);
    virtual void testPoint(int i, const VecFx32* v);
    virtual void update(const VecFx32* v);
    virtual void reset();
    virtual void drawDebug(const MtxFx43* m);
    virtual u8 isDebugDrawn();
    virtual void setDebugDrawn(u8 v);
};

// A vector copied member by member.
// REVISIT: the game's vector class is not known; a user copy constructor gives the ROM's word-by-word copies.
struct Unk_ov002_0212e518_Vec : VecFx32 {
    Unk_ov002_0212e518_Vec() {}
    Unk_ov002_0212e518_Vec(const Unk_ov002_0212e518_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};
#define POS(mtx) (*(const Unk_ov002_0212e518_Vec*)(mtx)->m[3])

// A player (src/unk_ov002_02110e00.h); only its movement is read here.
struct Unk_ov002_0212e518_Player {
    u8 unk_00[0x94];
    Unk_ov002_0212e518_Vec unk_94;  // the car's movement in the last frame
};

// The race object (raceTrack).
struct RaceTrack;

struct CollisionVertex {
    fx32 x;
    fx32 y;
    fx32 z;
};

// What trackObjectSetup holds (src/unk_ov002_0211e7ac.cpp): its three functions are pure.
// EVIDENCE: an interface of lists of placed objects that move together: startGroup marks the objects added from
//   then on, moveGroup moves those by a matrix, sort orders them (TriggerList, its one implementation, does that
//   for its triggers). TrackObjectSetup's list holds them. Was Unk_027e0bb0_Elem.
struct MovableObjectList {
    virtual void startGroup() = 0;
    virtual void sort() = 0;
    virtual void moveGroup(const MtxFx43* m, BOOL sort) = 0;
};

struct TrackObjectSetup {
    void removeElement(MovableObjectList* e);
    void addElement(MovableObjectList* e);
};

extern "C" {
extern TrackObjectSetup* trackObjectSetup;
extern RaceTrack* raceTrack;

void poolRelease(ObjectPool* pool);
MtxFx43* getPlayerCarMatrix(Unk_ov002_0212e518_Player* p);
s32 raceTrackGetFollowedPlayer(RaceTrack* p);
}

// ---- the list ----

typedef TriggerView* Unk_ov002_0212e518_P;

// EVIDENCE: the trigger list's arrays (the triggers, each one's previous and next index), as FileLoadRequestSlots.
//   Was Unk_ov002_0212e518_Arr.
struct TriggerListSlots {
    Unk_ov002_0212e518_P* unk_00;
    s16* unk_04;  // the previous entry
    s16* unk_08;  // the next entry
};

// The list's iterator (vtable 0x0212d280), as the file system's (src/unk_020f5720.h).
// EVIDENCE: as above: TriggerList's loops walk the triggers with it. Was Unk_ov002_0212e518_IterT (and the typedef
//   Unk_ov002_0212e518_Iter, now TriggerListIter).
// EVIDENCE (slots): as SlotListIter's (src/unk_020f5720.h): next steps once (the loops step with next(0) or
//   advance(0)), advance n + 1 times, get returns the trigger. Were vf0, vf1, vf2.
// REVISIT: a class template with its constructor, next and get defined out of the class and explicitly instantiated
// where the ROM has their copies (the constructor after triggerListClear, get and next after triggerListFind),
// and advance left to the vtable (last in the object). As a template its vtable comes after the class's in .data (as a
// plain class with a key function it came first, being smaller); what the original had is not known.
template <class T>
struct TriggerListIterT {
    s16 unk_04;
    TriggerListSlots* unk_08;
    TriggerListIterT(s16 i, TriggerListSlots* a);
    virtual TriggerListIterT next(int);
    virtual TriggerListIterT advance(int n) {
        for (n++; n != 0; n--) {
            unk_04 = unk_08->unk_08[unk_04];
        }
        return TriggerListIterT(unk_08->unk_08[unk_04], unk_08);
    }
    virtual T* get();
};

template <class T>
TriggerListIterT<T>::TriggerListIterT(s16 i, TriggerListSlots* a) : unk_04(i), unk_08(a) {}

template <class T>
TriggerListIterT<T> TriggerListIterT<T>::next(int) {
    unk_04 = unk_08->unk_08[unk_04];
    return TriggerListIterT(unk_08->unk_08[unk_04], unk_08);
}

template <class T>
T* TriggerListIterT<T>::get() {
    return &unk_08->unk_00[unk_04];
}

typedef TriggerListIterT<Unk_ov002_0212e518_P> TriggerListIter;

// A list of up to unk_00 triggers: unk_04 of them, head unk_08, tail unk_0A, a free entry unk_0C.
// EVIDENCE: as above: TriggerList's storage (127 slots, linked by index; triggerListAdd pushes into it). Was
//   Unk_ov002_0212e518_List.
struct TriggerSlotList {
    u32 unk_00;
    u32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    TriggerListSlots unk_10;

    // REVISIT: through a local pointer, as the file system's lists.
    TriggerSlotList() {
        TriggerSlotList* l = this;
        l->unk_00 = 0;
        l->unk_04 = 0;
        l->unk_08 = 0;
        l->unk_0A = 0;
        l->unk_0C = 0;
        l->unk_10.unk_00 = 0;
        l->unk_10.unk_04 = 0;
        l->unk_10.unk_08 = 0;
    }
    // Room for n entries, all free.
    void func_reset(u32 m) {
        delete[] unk_10.unk_00;
        delete[] unk_10.unk_04;
        delete[] unk_10.unk_08;
        unk_10.unk_00 = new Unk_ov002_0212e518_P[m];
        unk_10.unk_04 = new s16[m];
        unk_10.unk_08 = new s16[m];
        for (u32 i = 0; i < m; i++) {
            unk_10.unk_08[i] = -1;
            unk_10.unk_04[i] = unk_10.unk_08[i];
        }
        unk_00 = m;
        unk_04 = 0;
        unk_08 = 0;
        unk_0C = unk_08;
        unk_0A = unk_0C;
    }
    TriggerListIter begin() { return TriggerListIter(unk_08, &unk_10); }
    TriggerListIter end() { return TriggerListIter(unk_0C, &unk_10); }
    // REVISIT: defined out of the class, before triggerListAdd (its copy follows that function in the ROM).
    s16 func_findFree(int skip);

    bool push_back(const Unk_ov002_0212e518_P& e) {
        if (unk_04 == unk_00) {
            return false;
        }
        // REVISIT: a statement that makes no code (an assertion?): with it the calls in push_back stay calls (findFree,
        // placement new), as in the ROM.
        ((void)0);
        Unk_ov002_0212e518_P* n = new (&unk_10.unk_00[unk_0C]) Unk_ov002_0212e518_P(e);
        *n = e;
        if (unk_04 != 0) {
            unk_10.unk_04[unk_0C] = unk_0A;
        } else {
            unk_10.unk_04[unk_0C] = -1;
        }
        unk_10.unk_08[unk_0A] = unk_0C;
        unk_0A = unk_0C;
        unk_0C = func_findFree(unk_0C);
        unk_10.unk_08[unk_0A] = unk_0C;
        unk_04++;
        return true;
    }
    TriggerListIter erase(s16 i) {
        unk_10.unk_00[i].~Unk_ov002_0212e518_P();
        if (unk_0C == -1) {
            unk_0C = i;
            unk_10.unk_08[unk_0A] = unk_0C;
        }
        if (i == unk_0A && unk_04 > 1) {
            unk_0A = unk_10.unk_04[i];
        }
        s16 prev = unk_10.unk_04[i];
        s16 next = unk_10.unk_08[i];
        unk_10.unk_04[i] = -1;
        unk_10.unk_08[i] = -1;
        if (i == unk_08) {
            unk_08 = next;
            if (unk_08 == -1) {
                unk_08 = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = unk_08;
            }
            unk_10.unk_04[unk_08] = -1;
        }
        if (prev != -1) {
            unk_10.unk_08[prev] = next;
        }
        if (next != -1) {
            unk_10.unk_04[next] = prev;
        }
        unk_04--;
        return TriggerListIter(next, &unk_10);
    }
    void pop_front() {
        if (unk_04 != 0) {
            unk_10.unk_00[unk_08].~Unk_ov002_0212e518_P();
            if (unk_0C == -1) {
                unk_0C = unk_08;
            }
            s16 n = unk_10.unk_08[unk_08];
            if (n == -1) {
                n = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = n;
            }
            unk_10.unk_08[unk_08] = -1;
            unk_10.unk_04[unk_08] = -1;
            unk_10.unk_04[n] = -1;
            if (unk_04 != 1) {
                unk_10.unk_08[unk_0A] = unk_0C;
            }
            unk_08 = n;
            unk_04--;
        }
    }
    void clear() {
        while (unk_04 != 0) {
            pop_front();
        }
    }
    ~TriggerSlotList() {
        clear();
        delete[] unk_10.unk_00;
        delete[] unk_10.unk_04;
        delete[] unk_10.unk_08;
    }
};

// ---- the pools ----

// REVISIT: two pools of triggers named "gaTrigger" (15 and 10 blocks) that the destructor empties; the race object
// (0x021134b8.., __sinit 0x0212c3d8) makes them too, under the same guards. As in src/unk_ov002_0211e7ac.cpp they are
// class templates' static members (defined in the reverse of the order the __sinit makes them); the race object's
// unit has to use the same names. CheckpointTriggerPool and FinishLineTriggerPool: src/unk_ov002_021134b8.cpp's
// CheckpointTrigger and FinishLineTrigger allocate from them (Were Unk_ov002_0212e528_T, Unk_ov002_0212e560_T).
template <int N>
struct FinishLineTriggerPool {
    static ObjectPool s_pool;
};

template <int N>
ObjectPool FinishLineTriggerPool<N>::s_pool(10, "gaTrigger");

template <int N>
struct CheckpointTriggerPool {
    static ObjectPool s_pool;
};

template <int N>
ObjectPool CheckpointTriggerPool<N>::s_pool(15, "gaTrigger");

// ---- the unit ----

// How far ahead of the local player's car the triggers are told it is, by the game mode (raceSetup->environment).
static const fx32 data_ov002_0212b72c[3] = {0x3000, 0x3800, 0x2000};

// EVIDENCE: holds the track's triggers (up to 127): CameraTriggerHandler, the challenge handlers and raceTrackMake*
//   hand theirs over (triggerListAdd); each frame triggerListUpdate tests the local player's car against them.
//   Was Unk_ov002_0212e518.
struct TriggerList : MovableObjectList {
    TriggerSlotList unk_04;
    std::vector<u32> unk_20;
    std::vector<u32> unk_2C;
    std::vector<CollisionVertex> unk_38;
    u8 unk_44;  // every trigger, also those with unk_7E_3
    s32 unk_48;
    u8 unk_4C;
    s32 unk_50;  // how many triggers moveGroup leaves where they are
    u8 unk_54;

    TriggerList();
    virtual void startGroup();
    virtual void sort();
    virtual void moveGroup(const MtxFx43* m, BOOL sort);
    virtual ~TriggerList();
};

extern "C" {
// EVIDENCE: the one TriggerList (made and deleted in src/unk_02091efc.cpp). Was data_ov002_0212e518.
TriggerList* triggerList;

void triggerListClear(TriggerList* p);
void triggerListReset(TriggerList* p);
void triggerListUpdate(TriggerList* p);
void triggerListResetPoint(TriggerList* p, s32 a, VecFx32* pos);
TriggerView* triggerListFind(TriggerList* p, const char* name);
void triggerListAdd(TriggerList* p, TriggerView* t);
}

TriggerList::TriggerList() : unk_44(0), unk_48(0), unk_4C(0), unk_54(0) {
    unk_20.resize(16);
    for (std::vector<u32>::iterator it = unk_20.begin(); it != unk_20.end(); ++it) {
        *it = 0;
    }
    unk_04.func_reset(127);
    trackObjectSetup->addElement(this);
}

TriggerList::~TriggerList() {
    for (TriggerListIter it = unk_04.begin(); it.unk_04 != unk_04.end().unk_04; it.next(0)) {
        delete *it.get();
    }
    delete[] unk_04.unk_10.unk_00;
    delete[] unk_04.unk_10.unk_04;
    delete[] unk_04.unk_10.unk_08;
    unk_04.unk_10.unk_00 = 0;
    unk_04.unk_10.unk_04 = 0;
    unk_04.unk_10.unk_08 = 0;
    unk_04.unk_00 = 0;
    unk_04.unk_04 = 0;
    trackObjectSetup->removeElement(this);
    poolRelease(&FinishLineTriggerPool<0>::s_pool);
    poolRelease(&CheckpointTriggerPool<0>::s_pool);
}

s16 TriggerSlotList::func_findFree(int skip) {
    for (u32 i = 0; i < unk_00; i++) {
        if (unk_10.unk_08[i] == -1 && unk_10.unk_04[i] == -1 && i != skip) {
            return i;
        }
    }
    return -1;
}

// EVIDENCE: appends the trigger to the list; CameraTriggerHandler::create, the challenge handlers and
//   raceTrackMakeCheckpoints/MakeFinishLine call it with each trigger they make. Was func_ov002_02110230.
extern "C" void triggerListAdd(TriggerList* p, TriggerView* t) {
    p->unk_04.push_back(t);
}

template TriggerListIter TriggerListIter::next(int);

template Unk_ov002_0212e518_P* TriggerListIter::get();

// EVIDENCE: the first trigger whose name (unk_04) equals name; RaceState::onFinishLine looks up "cp%d" with it.
//   Was func_ov002_0211015c.
extern "C" TriggerView* triggerListFind(TriggerList* p, const char* name) {
    for (TriggerListIter it = p->unk_04.begin(); it.unk_04 != p->unk_04.end().unk_04; it.advance(0)) {
        TriggerView* e = *it.get();
        if (strcmp(e->unk_04.c_str(), name) == 0) {
            return e;
        }
    }
    return 0;
}

// EVIDENCE: calls every trigger's resetPoint with a player index and position; Player::load, placeAtStart and
//   reset call it with the player's index and start position. Was func_ov002_021100e0.
extern "C" void triggerListResetPoint(TriggerList* p, s32 a, VecFx32* pos) {
    for (TriggerListIter it = p->unk_04.begin(); it.unk_04 != p->unk_04.end().unk_04; it.advance(0)) {
        (*it.get())->resetPoint(a, pos);
    }
}

// EVIDENCE: called every frame by the race update (src/unk_01fffa74.cpp); tests the local player's car against
//   every trigger (testPoint), then calls update and, in debug, drawDebug. Was func_ov002_0210fdb4.
extern "C" void triggerListUpdate(TriggerList* p) {
    s32 mode = raceSetup->environment;
    PlayerManager* players = playerManager;
    s32 n = players->players.size();
    Unk_ov002_0212e518_Vec cam = POS(getPlayerCarMatrix((Unk_ov002_0212e518_Player*)playerManagerGetLocalPlayer(players)));
    if (p->unk_54) {
        if (debugDraw == 0) {
            debugDraw = new DebugDraw();
        }
        DebugDraw* s = debugDraw;
        s->color.r = FX32_ONE;
        s->color.g = 0x666;
        s->color.b = 0x666;
        s->color.a = 0xb33;
    }
    p->unk_4C = 0;
    Unk_ov002_0212e518_Player* list[8];
    for (s32 i = 0; i < n; i++) {
        list[i] = (Unk_ov002_0212e518_Player*)players->players[i];
    }
    s32 local = raceTrackGetFollowedPlayer(raceTrack);
    for (TriggerListIter it = p->unk_04.begin(); it.unk_04 != p->unk_04.end().unk_04; it.next(0)) {
        TriggerView* e = *it.get();
        if (p->unk_44 == 0 && e->unk_7E_3) {
            continue;
        }
        s32 mask = e->playerMask;
        for (s32 i = 0; i < n; i++) {
            if (i == local) {
                Unk_ov002_0212e518_Player* pl = list[i];
                if (mask & (1 << i)) {
                    // REVISIT: through a pointer, for the ROM's copy (from a base register).
                    const Unk_ov002_0212e518_Vec* mv = &pl->unk_94;
                    Unk_ov002_0212e518_Vec dir = *mv;
                    Unk_ov002_0212e518_Vec pos = POS(getPlayerCarMatrix(pl));
                    fx32 d = data_ov002_0212b72c[mode];
                    if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
                        dir.x = 0;
                        dir.y = 0;
                        dir.z = FX32_ONE;
                    } else {
                        VEC_Normalize(&dir, &dir);
                    }
                    pos.x += FX_Mul(dir.x, d);
                    pos.y += FX_Mul(dir.y, d);
                    pos.z += FX_Mul(dir.z, d);
                    e->testPoint(i, &pos);
                }
                break;
            }
        }
        e->update(&cam);
        if (p->unk_54 && e->enabled && e->isDebugDrawn()) {
            e->drawDebug(&e->unk_10);
        }
    }
}

// EVIDENCE: resets every trigger (reset), then deletes the ones marked (unk_7E_1); the race restart
//   (src/unk_ov002_021134b8.cpp) calls it. Was func_ov002_0210fc08.
extern "C" void triggerListReset(TriggerList* p) {
    for (TriggerListIter it = p->unk_04.begin(); it.unk_04 != p->unk_04.end().unk_04; it.next(0)) {
        (*it.get())->reset();
    }
    TriggerListIter it = p->unk_04.begin();
    while (it.unk_04 != p->unk_04.end().unk_04) {
        TriggerView* e = *it.get();
        if (e->unk_7E_1) {
            it = p->unk_04.erase(it.unk_04);
            delete e;
        } else {
            it.next(0);
        }
    }
}

template TriggerListIter::TriggerListIterT(s16 i, TriggerListSlots* a);

// EVIDENCE: deletes every trigger and empties the list; RaceState::restart calls it before raceTrackMakeFinishLines/
//   MakeCheckpoints make them again. Was func_ov002_0210faa0.
extern "C" void triggerListClear(TriggerList* p) {
    TriggerListIter it = p->unk_04.begin();
    while (it.unk_04 != p->unk_04.end().unk_04) {
        TriggerView* e = *it.get();
        it = p->unk_04.erase(it.unk_04);
        delete e;
    }
}

// Triggers added from now on are the ones moveGroup moves.
// EVIDENCE: records the trigger count; moveGroup moves only the triggers added after it. Was vf0.
// NOTE: slots 0..2 of MovableObjectList; no caller of them is known yet (trackObjectSetup's list holds TriggerList).
void TriggerList::startGroup() {
    unk_50 = unk_04.unk_04;
}

// Sorts the triggers by address.
inline void Unk_ov002_0212e518_sort(TriggerSlotList* l) {
    if (l->unk_04 == 0) {
        return;
    }
    if (l->unk_04 == 1) {
        return;
    }
    for (u32 i = 0; i < l->unk_04 - 1; i++) {
        s16 idx = l->unk_08;
        for (s16 j = l->unk_04 - 1 - i; j > 0; j--) {
            Unk_ov002_0212e518_P* a = &l->unk_10.unk_00[idx];
            if (l->unk_10.unk_00[l->unk_10.unk_08[idx]] < *a) {
                Unk_ov002_0212e518_P t;
                memcpy(&t, a, sizeof(t));
                memcpy(&l->unk_10.unk_00[idx], &l->unk_10.unk_00[l->unk_10.unk_08[idx]], sizeof(t));
                memcpy(&l->unk_10.unk_00[l->unk_10.unk_08[idx]], &t, sizeof(t));
            }
            idx = l->unk_10.unk_08[idx];
        }
    }
}

// EVIDENCE: sorts the triggers by address (Unk_ov002_0212e518_sort). Was vf1.
void TriggerList::sort() {
    Unk_ov002_0212e518_sort(&unk_04);
}

// Moves the triggers added since startGroup by m (and sorts them all when asked).
// EVIDENCE: as above: concatenates m to each new trigger's saved matrix and resets it. Was vf2.
void TriggerList::moveGroup(const MtxFx43* m, BOOL sort) {
    s32 n = 0;
    for (TriggerListIter it = unk_04.begin(); it.unk_04 != unk_04.end().unk_04; it.next(0), n++) {
        if (n >= unk_50) {
            MtxFx43 t;
            MI_CpuCopyFast(&(*it.get())->unk_40, &t, sizeof(MtxFx43));
            MTX_Concat43(&t, m, &t);
            MI_CpuCopyFast(&t, &(*it.get())->unk_40, sizeof(MtxFx43));
            (*it.get())->reset();
        }
    }
    if (sort) {
        Unk_ov002_0212e518_sort(&unk_04);
    }
}

