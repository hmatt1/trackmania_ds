// Overlay 2, 0x0210f0e8..0x0210f770 (.text), 0x0212d254..0x0212d264 (.data): one translation unit, all ARM code.
//
// TriggerMarker (vtable 0x0212d254): the base of the box trigger's marker (src/collision/challenge_finish_box_part.cpp derives
// ChallengeFinishBoxPart from it; src/overlay2/ov002_track_object_handlers_data.cpp holds one). Its constructor makes a model (model, a Visual3d with
// the id it is given), places it with a matrix (place: the rows normalized) and puts it in the first layer; the
// destructor takes it out. updateVisible shows it as the trigger's (trigger) flag bit 2 says. The functions come in
// the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <nitro/fx/fx_vec.h>

// The object has no -1 temporaries of add (src/resources/name_table.h).
#define UNK_020069B8_NO_FUNC_02044DB4

#include "application.h"
#include "graphics_manager.h"
#include "visual3d.h"
#include "trigger.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// ShopBlockListScreen::setModelName (src/menus/shop_block_list_screen.h has it inline, the key by value; the ROM calls the main module's
// copy). REVISIT: the constructor hands it its own id parameter without a copy (the address its caller passed), which
// the by-value declaration cannot give; declared by its mangled name with the key by reference (as
// src/overlay3/background_crossfader.cpp declares 0x0203dc64).
extern "C" void _ZN19ShopBlockListScreen12setModelNameEP8Visual3d6NameIdI13GraphicsNamesE(
    Visual3d* v, const NameId<GraphicsNames>& key);

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: a trigger's visible marker: ChallengeFinishBoxPart makes it with the model "Misc/Marker/Marker"; it
//   puts the model in the first layer at the trigger's matrix and shows it while the trigger's markerVisible is set
//   (updateVisible). Was Unk_ov002_0210f624.
// EVIDENCE: place: copies the matrix to the model with its rows normalised (was func_0210f128); updateVisible: the
//   model's visibility from trigger->markerVisible (was func_0210f228); triggerMarkerSetMatrix/SetPosition: the
//   model's matrix/position, from ChallengeFinishBoxTrigger's setMatrix/setPosition (were func_ov002_0210f0e8,
//   func_ov002_0210f104).
struct TriggerMarker {
    RefPtr<Visual3d> model;  // EVIDENCE: the Visual3d the constructor makes for the id and puts in the first layer; place and the setters move it, updateVisible shows it. Was unk_04.
    Trigger* trigger;  // EVIDENCE: the constructor's trigger; updateVisible shows the model as its markerVisible says. Was unk_08.

    // REVISIT: c is the matrix place() puts the model at; int keeps the name the main module's
    // src/collision/challenge_finish_box_part.cpp calls.
    TriggerMarker(Trigger* trigger_, int unused, int placeMatrix, NameId<GraphicsNames> id);
    virtual ~TriggerMarker();
    void place(const MtxFx43* matrix);
    u8 updateVisible();
};

extern "C" {
void triggerMarkerSetMatrix(TriggerMarker* self, const MtxFx43* matrix);
void triggerMarkerSetPosition(TriggerMarker* self, const VecFx32* pos);
}

static inline void normalizeVec(VecFx32* v) { // Was Unk_ov002_0210f624_normalize.
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        v->x = 0;
        v->y = 0;
        v->z = FX32_ONE;
    } else {
        VEC_Normalize(v, v);
    }
}

TriggerMarker::TriggerMarker(Trigger* trigger_, int unused, int placeMatrix, NameId<GraphicsNames> id) {
    trigger = trigger_;
    model = new (visual3dPool) Visual3d();
    _ZN19ShopBlockListScreen12setModelNameEP8Visual3d6NameIdI13GraphicsNamesE(model, id);
    place((const MtxFx43*)placeMatrix);
    application->getLayer(0)->addVisual(model);
}

TriggerMarker::~TriggerMarker() {
    application->getLayer(0)->removeVisual(model);
    model = (Visual3d*)0;
}

// REVISIT: returning the flag gives the ROM's registers (the value in r0); src/collision/challenge_finish_box_part.cpp declares it void.
u8 TriggerMarker::updateVisible() {
    u8 shown = trigger->markerVisible;
    model->visible = shown;
    return shown;
}

// REVISIT: the constructor is its one caller here and the ROM keeps the call; the pragma stands for whatever kept it
// from being inlined (as in src/network/network_game.cpp).
#pragma auto_inline off
void TriggerMarker::place(const MtxFx43* matrix) {
    MI_CpuCopyFast(matrix, &model->matrix, sizeof(MtxFx43));
    VecFx32* rows = (VecFx32*)&model->matrix;
    normalizeVec(&rows[0]);
    normalizeVec(&rows[1]);
    normalizeVec(&rows[2]);
}
#pragma auto_inline reset

void triggerMarkerSetPosition(TriggerMarker* self, const VecFx32* pos) {
    VecFx32* position = (VecFx32*)self->model->matrix.m[3];
    position->x = pos->x;
    position->y = pos->y;
    position->z = pos->z;
}

void triggerMarkerSetMatrix(TriggerMarker* self, const MtxFx43* matrix) {
    MI_CpuCopyFast(matrix, &self->model->matrix, sizeof(MtxFx43));
}
