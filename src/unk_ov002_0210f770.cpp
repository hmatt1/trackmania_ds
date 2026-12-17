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
    std::string name;  // See src/unk_020a6154.h. Was unk_04.
    MtxFx43 matrix;  // See src/unk_020a6154.h. Was unk_10.
    MtxFx43 savedMatrix;  // See src/unk_020a6154.h. Was unk_40.
    s32 playerMask;  // a bit per player
    u16 unk_74;
    s32 insideMask;
    u16 cullIndex;  // See src/unk_020a6154.h. Was unk_7C.
    u8 enabled : 1;
    u8 unk_7E_1 : 1;  // to be dropped (triggerListReset)
    u8 markerVisible : 1;
    u8 cameraTrigger : 1;  // See src/unk_020a6154.h; triggerListUpdate skips it unless testCameraTriggers. Was unk_7E_3.
    u8 unk_7E_4 : 1;

    virtual ~TriggerView();
    virtual void setPosition(const VecFx32* v);
    virtual void setMatrix(const MtxFx43* m);
    virtual void vf4(fx32 scale);
    virtual void resetPoint(int playerIndex, const VecFx32* v);
    virtual void testPoint(int playerIndex, const VecFx32* v);
    virtual void update(const VecFx32* v);
    virtual void reset();
    virtual void drawDebug(const MtxFx43* m);
    virtual u8 isDebugDrawn();
    virtual void setDebugDrawn(u8 v);
};

// A vector copied member by member.
// REVISIT: the game's vector class is not known; a user copy constructor gives the ROM's word-by-word copies.
// EVIDENCE: the vector type of TriggerList's functions. Was Unk_ov002_0212e518_Vec.
struct TriggerListVec : VecFx32 {
    TriggerListVec() {}
    TriggerListVec(const TriggerListVec& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
#define POS(mtx) (*(const TriggerListVec*)(mtx)->m[3])

// A player (src/unk_ov002_02110e00.h); only its movement is read here.
// EVIDENCE: a view of Player (velocity at 0x94). Was Unk_ov002_0212e518_Player.
struct PlayerVelocityView {
    u8 unk_00[0x94];
    TriggerListVec velocity;  // See src/unk_ov002_02110e00.h (Player::velocity). Was unk_94.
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
//   Workbench sessions 20261123-000950, 20261210-141258/141300: TriggerList's constructor added itself to
//   TrackObjectSetup's list (addElement, once per race or editor load); none of the three slots (TriggerList's
//   startGroup, sort, moveGroup) ran in any session, the editor ones included.
struct MovableObjectList {
    virtual void startGroup() = 0;
    virtual void sort() = 0;
    virtual void moveGroup(const MtxFx43* transform, BOOL sort_) = 0;
};

struct TrackObjectSetup {
    void removeElement(MovableObjectList* list);
    void addElement(MovableObjectList* list);
};

extern "C" {
extern TrackObjectSetup* trackObjectSetup;
extern RaceTrack* raceTrack;

void poolRelease(ObjectPool* pool);
MtxFx43* getPlayerCarMatrix(PlayerVelocityView* self);
s32 raceTrackGetFollowedPlayer(RaceTrack* self);
}

// ---- the list ----

typedef TriggerView* Unk_ov002_0212e518_P;

// EVIDENCE: the trigger list's arrays (the triggers, each one's previous and next index), as FileLoadRequestSlots.
//   Was Unk_ov002_0212e518_Arr.
struct TriggerListSlots {
    Unk_ov002_0212e518_P* entries;  // EVIDENCE: the triggers (func_reset makes capacity of them; get returns &entries[index]), as FileLoadRequestSlots. Was unk_00.
    s16* prev;  // EVIDENCE: each entry's previous entry, -1 free (erase relinks through it), as FileLoadRequestSlots. Was unk_04.
    s16* next;  // EVIDENCE: each entry's next entry, -1 free (the iterators step through it), as FileLoadRequestSlots. Was unk_08.
};

// The list's iterator (vtable 0x0212d280), as the file system's (src/unk_020f5720.h).
// EVIDENCE: as above: TriggerList's loops walk the triggers with it. Was Unk_ov002_0212e518_IterT (and the typedef
//   Unk_ov002_0212e518_Iter, now TriggerListIter).
// EVIDENCE (slots): as SlotListIter's (src/unk_020f5720.h): next steps once (the loops step with next(0) or
//   advance(0)), advance n + 1 times (both return an iterator one entry past where they stepped to, which no loop
//   uses), get returns the trigger. Were vf0, vf1, vf2.
// REVISIT: a class template with its constructor, next and get defined out of the class and explicitly instantiated
// where the ROM has their copies (the constructor after triggerListClear, get and next after triggerListFind),
// and advance left to the vtable (last in the object). As a template its vtable comes after the class's in .data (as a
// plain class with a key function it came first, being smaller); what the original had is not known.
template <class T>
struct TriggerListIterT {
    s16 index;  // EVIDENCE: the entry it is at (get returns slots->entries[index]; next/advance follow slots->next), as SlotListIter. Was unk_04.
    TriggerListSlots* slots;  // EVIDENCE: the list's arrays (begin/end pass &slots), as SlotListIter. Was unk_08.
    TriggerListIterT(s16 i, TriggerListSlots* a);
    virtual TriggerListIterT next(int);
    virtual TriggerListIterT advance(int n) {
        for (n++; n != 0; n--) {
            index = slots->next[index];
        }
        return TriggerListIterT(slots->next[index], slots);
    }
    virtual T* get();
};

template <class T>
TriggerListIterT<T>::TriggerListIterT(s16 index_, TriggerListSlots* slots_) : index(index_), slots(slots_) {}

template <class T>
TriggerListIterT<T> TriggerListIterT<T>::next(int) {
    index = slots->next[index];
    return TriggerListIterT(slots->next[index], slots);
}

template <class T>
T* TriggerListIterT<T>::get() {
    return &slots->entries[index];
}

typedef TriggerListIterT<Unk_ov002_0212e518_P> TriggerListIter;

// A list of up to capacity triggers: count of them, from head to tail, and a free entry freeSlot.
// EVIDENCE: as above: TriggerList's storage (127 slots, linked by index; triggerListAdd pushes into it). Was
//   Unk_ov002_0212e518_List.
struct TriggerSlotList {
    u32 capacity;  // EVIDENCE: the entries the arrays have room for (func_reset's m, 127); push_back fails at count == capacity. Was unk_00.
    u32 count;  // EVIDENCE: counted up by push_back, down by erase / pop_front; clear pops until 0. Was unk_04.
    s16 head;  // EVIDENCE: the first entry (begin, pop_front). Was unk_08.
    s16 tail;  // EVIDENCE: the last entry (push_back links after it). Was unk_0A.
    s16 freeSlot;  // EVIDENCE: the entry push_back fills next (func_findFree), also end(). Was unk_0C.
    TriggerListSlots slots;  // EVIDENCE: the entries and their links (func_reset makes them). Was unk_10.

    // REVISIT: through a local pointer, as the file system's lists.
    TriggerSlotList() {
        TriggerSlotList* list = this;
        list->capacity = 0;
        list->count = 0;
        list->head = 0;
        list->tail = 0;
        list->freeSlot = 0;
        list->slots.entries = 0;
        list->slots.prev = 0;
        list->slots.next = 0;
    }
    // Room for capacity_ entries, all free.
    void func_reset(u32 capacity_) {
        delete[] slots.entries;
        delete[] slots.prev;
        delete[] slots.next;
        slots.entries = new Unk_ov002_0212e518_P[capacity_];
        slots.prev = new s16[capacity_];
        slots.next = new s16[capacity_];
        for (u32 i = 0; i < capacity_; i++) {
            slots.next[i] = -1;
            slots.prev[i] = slots.next[i];
        }
        capacity = capacity_;
        count = 0;
        head = 0;
        freeSlot = head;
        tail = freeSlot;
    }
    TriggerListIter begin() { return TriggerListIter(head, &slots); }
    TriggerListIter end() { return TriggerListIter(freeSlot, &slots); }
    // REVISIT: defined out of the class, before triggerListAdd (its copy follows that function in the ROM).
    s16 func_findFree(int skip);

    bool push_back(const Unk_ov002_0212e518_P& entry) {
        if (count == capacity) {
            return false;
        }
        // REVISIT: a statement that makes no code (an assertion?): with it the calls in push_back stay calls (findFree,
        // placement new), as in the ROM.
        ((void)0);
        Unk_ov002_0212e518_P* n = new (&slots.entries[freeSlot]) Unk_ov002_0212e518_P(entry);
        *n = entry;
        if (count != 0) {
            slots.prev[freeSlot] = tail;
        } else {
            slots.prev[freeSlot] = -1;
        }
        slots.next[tail] = freeSlot;
        tail = freeSlot;
        freeSlot = func_findFree(freeSlot);
        slots.next[tail] = freeSlot;
        count++;
        return true;
    }
    TriggerListIter erase(s16 slot) {
        slots.entries[slot].~Unk_ov002_0212e518_P();
        if (freeSlot == -1) {
            freeSlot = slot;
            slots.next[tail] = freeSlot;
        }
        if (slot == tail && count > 1) {
            tail = slots.prev[slot];
        }
        s16 prev = slots.prev[slot];
        s16 next = slots.next[slot];
        slots.prev[slot] = -1;
        slots.next[slot] = -1;
        if (slot == head) {
            head = next;
            if (head == -1) {
                head = freeSlot;
            }
            if (count == 1) {
                tail = head;
            }
            slots.prev[head] = -1;
        }
        if (prev != -1) {
            slots.next[prev] = next;
        }
        if (next != -1) {
            slots.prev[next] = prev;
        }
        count--;
        return TriggerListIter(next, &slots);
    }
    void pop_front() {
        if (count != 0) {
            slots.entries[head].~Unk_ov002_0212e518_P();
            if (freeSlot == -1) {
                freeSlot = head;
            }
            s16 n = slots.next[head];
            if (n == -1) {
                n = freeSlot;
            }
            if (count == 1) {
                tail = n;
            }
            slots.next[head] = -1;
            slots.prev[head] = -1;
            slots.prev[n] = -1;
            if (count != 1) {
                slots.next[tail] = freeSlot;
            }
            head = n;
            count--;
        }
    }
    void clear() {
        while (count != 0) {
            pop_front();
        }
    }
    ~TriggerSlotList() {
        clear();
        delete[] slots.entries;
        delete[] slots.prev;
        delete[] slots.next;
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
// EVIDENCE: by raceSetup->environment: how far ahead of the local car triggerListUpdate tests the triggers. Was
//   data_ov002_0212b72c.
static const fx32 triggerLookAhead[3] = {0x3000, 0x3800, 0x2000};

// EVIDENCE: holds the track's triggers (up to 127): CameraTriggerHandler, the challenge handlers and raceTrackMake*
//   hand theirs over (triggerListAdd); each frame triggerListUpdate tests the local player's car against them.
//   Was Unk_ov002_0212e518.
struct TriggerList : MovableObjectList {
    TriggerSlotList triggers;  // EVIDENCE: the triggers triggerListAdd pushes and every loop here walks (127 slots). Was unk_04.
    std::vector<u32> unk_20;
    std::vector<u32> unk_2C;
    std::vector<CollisionVertex> unk_38;
    // EVIDENCE: triggerListUpdate tests the triggers marked cameraTrigger (CameraTriggerPart's) only while set; the
    //   constructor and InGameMode::enter (src/unk_02091efc.cpp) clear it, nothing sets it. Was unk_44.
    u8 testCameraTriggers;
    s32 unk_48;
    u8 unk_4C;
    s32 groupStart;  // EVIDENCE: startGroup stores the trigger count; moveGroup moves only the triggers after that many. Was unk_50.
    u8 showDebug;  // EVIDENCE: when set triggerListUpdate sets DebugDraw's colour and calls drawDebug on the enabled triggers. Was unk_54.

    TriggerList();
    virtual void startGroup();
    virtual void sort();
    virtual void moveGroup(const MtxFx43* transform, BOOL sort_);
    virtual ~TriggerList();
};

extern "C" {
// EVIDENCE: the one TriggerList (made and deleted in src/unk_02091efc.cpp). Was data_ov002_0212e518.
TriggerList* triggerList;

void triggerListClear(TriggerList* self);
void triggerListReset(TriggerList* self);
void triggerListUpdate(TriggerList* self);
void triggerListResetPoint(TriggerList* self, s32 playerIndex, VecFx32* pos);
TriggerView* triggerListFind(TriggerList* self, const char* name);
void triggerListAdd(TriggerList* self, TriggerView* trigger);
}

TriggerList::TriggerList() : testCameraTriggers(0), unk_48(0), unk_4C(0), showDebug(0) {
    unk_20.resize(16);
    for (std::vector<u32>::iterator it = unk_20.begin(); it != unk_20.end(); ++it) {
        *it = 0;
    }
    triggers.func_reset(127);
    trackObjectSetup->addElement(this);
}

TriggerList::~TriggerList() {
    for (TriggerListIter it = triggers.begin(); it.index != triggers.end().index; it.next(0)) {
        delete *it.get();
    }
    delete[] triggers.slots.entries;
    delete[] triggers.slots.prev;
    delete[] triggers.slots.next;
    triggers.slots.entries = 0;
    triggers.slots.prev = 0;
    triggers.slots.next = 0;
    triggers.capacity = 0;
    triggers.count = 0;
    trackObjectSetup->removeElement(this);
    poolRelease(&FinishLineTriggerPool<0>::s_pool);
    poolRelease(&CheckpointTriggerPool<0>::s_pool);
}

s16 TriggerSlotList::func_findFree(int skip) {
    for (u32 i = 0; i < capacity; i++) {
        if (slots.next[i] == -1 && slots.prev[i] == -1 && i != skip) {
            return i;
        }
    }
    return -1;
}

// EVIDENCE: appends the trigger to the list; CameraTriggerHandler::create, the challenge handlers and
//   raceTrackMakeCheckpoints/MakeFinishLine call it with each trigger they make. Was func_ov002_02110230.
extern "C" void triggerListAdd(TriggerList* self, TriggerView* trigger) {
    self->triggers.push_back(trigger);
}

template TriggerListIter TriggerListIter::next(int);

template Unk_ov002_0212e518_P* TriggerListIter::get();

// EVIDENCE: the first trigger whose name equals name; RaceState::onFinishLine looks up "cp%d" with it.
//   Was func_ov002_0211015c.
extern "C" TriggerView* triggerListFind(TriggerList* self, const char* name) {
    for (TriggerListIter it = self->triggers.begin(); it.index != self->triggers.end().index; it.advance(0)) {
        TriggerView* trigger = *it.get();
        if (strcmp(trigger->name.c_str(), name) == 0) {
            return trigger;
        }
    }
    return 0;
}

// EVIDENCE: calls every trigger's resetPoint with a player index and position; Player::load, placeAtStart and
//   reset call it with the player's index and start position. Was func_ov002_021100e0.
extern "C" void triggerListResetPoint(TriggerList* self, s32 playerIndex, VecFx32* pos) {
    for (TriggerListIter it = self->triggers.begin(); it.index != self->triggers.end().index; it.advance(0)) {
        (*it.get())->resetPoint(playerIndex, pos);
    }
}

// EVIDENCE: called every frame by the race update (src/unk_01fffa74.cpp); tests the local player's car against
//   every trigger (testPoint), then calls update and, in debug, drawDebug. Was func_ov002_0210fdb4.
extern "C" void triggerListUpdate(TriggerList* self) {
    s32 mode = raceSetup->environment;
    PlayerManager* players = playerManager;
    s32 n = players->players.size();
    TriggerListVec cam = POS(getPlayerCarMatrix((PlayerVelocityView*)playerManagerGetLocalPlayer(players)));
    if (self->showDebug) {
        if (debugDraw == 0) {
            debugDraw = new DebugDraw();
        }
        DebugDraw* debugDraw_ = debugDraw;
        debugDraw_->color.r = FX32_ONE;
        debugDraw_->color.g = 0x666;
        debugDraw_->color.b = 0x666;
        debugDraw_->color.a = 0xb33;
    }
    self->unk_4C = 0;
    PlayerVelocityView* list[8];
    for (s32 i = 0; i < n; i++) {
        list[i] = (PlayerVelocityView*)players->players[i];
    }
    s32 local = raceTrackGetFollowedPlayer(raceTrack);
    for (TriggerListIter it = self->triggers.begin(); it.index != self->triggers.end().index; it.next(0)) {
        TriggerView* trigger = *it.get();
        if (self->testCameraTriggers == 0 && trigger->cameraTrigger) {
            continue;
        }
        s32 mask = trigger->playerMask;
        for (s32 i = 0; i < n; i++) {
            if (i == local) {
                PlayerVelocityView* pl = list[i];
                if (mask & (1 << i)) {
                    // REVISIT: through a pointer, for the ROM's copy (from a base register).
                    const TriggerListVec* mv = &pl->velocity;
                    TriggerListVec dir = *mv;
                    TriggerListVec pos = POS(getPlayerCarMatrix(pl));
                    fx32 lookAhead = triggerLookAhead[mode];
                    if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
                        dir.x = 0;
                        dir.y = 0;
                        dir.z = FX32_ONE;
                    } else {
                        VEC_Normalize(&dir, &dir);
                    }
                    pos.x += FX_Mul(dir.x, lookAhead);
                    pos.y += FX_Mul(dir.y, lookAhead);
                    pos.z += FX_Mul(dir.z, lookAhead);
                    trigger->testPoint(i, &pos);
                }
                break;
            }
        }
        trigger->update(&cam);
        if (self->showDebug && trigger->enabled && trigger->isDebugDrawn()) {
            trigger->drawDebug(&trigger->matrix);
        }
    }
}

// EVIDENCE: resets every trigger (reset), then deletes the ones marked (unk_7E_1); the race restart
//   (src/unk_ov002_021134b8.cpp) calls it. Was func_ov002_0210fc08.
extern "C" void triggerListReset(TriggerList* self) {
    for (TriggerListIter it = self->triggers.begin(); it.index != self->triggers.end().index; it.next(0)) {
        (*it.get())->reset();
    }
    TriggerListIter it = self->triggers.begin();
    while (it.index != self->triggers.end().index) {
        TriggerView* trigger = *it.get();
        if (trigger->unk_7E_1) {
            it = self->triggers.erase(it.index);
            delete trigger;
        } else {
            it.next(0);
        }
    }
}

template TriggerListIter::TriggerListIterT(s16 i, TriggerListSlots* a);

// EVIDENCE: deletes every trigger and empties the list; RaceState::restart calls it before raceTrackMakeFinishLines/
//   MakeCheckpoints make them again. Was func_ov002_0210faa0.
extern "C" void triggerListClear(TriggerList* self) {
    TriggerListIter it = self->triggers.begin();
    while (it.index != self->triggers.end().index) {
        TriggerView* trigger = *it.get();
        it = self->triggers.erase(it.index);
        delete trigger;
    }
}

// Triggers added from now on are the ones moveGroup moves.
// EVIDENCE: records the trigger count; moveGroup moves only the triggers added after it. Was vf0.
// NOTE: slots 0..2 of MovableObjectList; no caller of them is known yet (trackObjectSetup's list holds TriggerList).
void TriggerList::startGroup() {
    groupStart = triggers.count;
}

// Sorts the triggers by address.
inline void Unk_ov002_0212e518_sort(TriggerSlotList* list) {
    if (list->count == 0) {
        return;
    }
    if (list->count == 1) {
        return;
    }
    for (u32 i = 0; i < list->count - 1; i++) {
        s16 idx = list->head;
        for (s16 j = list->count - 1 - i; j > 0; j--) {
            Unk_ov002_0212e518_P* entry = &list->slots.entries[idx];
            if (list->slots.entries[list->slots.next[idx]] < *entry) {
                Unk_ov002_0212e518_P t;
                memcpy(&t, entry, sizeof(t));
                memcpy(&list->slots.entries[idx], &list->slots.entries[list->slots.next[idx]], sizeof(t));
                memcpy(&list->slots.entries[list->slots.next[idx]], &t, sizeof(t));
            }
            idx = list->slots.next[idx];
        }
    }
}

// EVIDENCE: sorts the triggers by address (Unk_ov002_0212e518_sort). Was vf1.
void TriggerList::sort() {
    Unk_ov002_0212e518_sort(&triggers);
}

// Moves the triggers added since startGroup by transform (and sorts them all when asked).
// EVIDENCE: as above: concatenates m to each new trigger's saved matrix and resets it. Was vf2.
void TriggerList::moveGroup(const MtxFx43* transform, BOOL sort_) {
    s32 n = 0;
    for (TriggerListIter it = triggers.begin(); it.index != triggers.end().index; it.next(0), n++) {
        if (n >= groupStart) {
            MtxFx43 matrix;
            MI_CpuCopyFast(&(*it.get())->savedMatrix, &matrix, sizeof(MtxFx43));
            MTX_Concat43(&matrix, transform, &matrix);
            MI_CpuCopyFast(&matrix, &(*it.get())->savedMatrix, sizeof(MtxFx43));
            (*it.get())->reset();
        }
    }
    if (sort_) {
        Unk_ov002_0212e518_sort(&triggers);
    }
}

