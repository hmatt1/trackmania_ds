// 0x020b7f00..0x020b870c (.text), 0x020e30c0..0x020e30e8 (.data): one translation unit, Thumb.
//
// RetriesPanel (src/hud/retries_panel.h): raceHud's retriesPanel (overlay 2 calls these functions; the race result
// screens read retries through getRetries). create makes six texts: "Retries" and a number (retries, "%d"),
// "TargetText" and a number (target, "--" for 0xff), "BestTriesText" and a number (best, "--" for 0xff), on the
// layer race->topTree or, for 1, bottomTree. bestBlinkFrames and retriesBlinkFrames count down and blink the texts.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "menus/ui_nodes.h"
#include "hud/retries_panel.h"
#include "overlay2/ov002_race_hud.h"

#include <stdio.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
// The race object's two layers (unk_6F4, unk_6F8), out of line in 0x020b1070..0x020b5208.
Ptr<Menu> raceHudGetTopTree(RaceHud* race);
Ptr<Menu> raceHudGetBottomTree(RaceHud* race);
}

// ---- the unit (src/hud/retries_panel.h) ----

RetriesPanel::RetriesPanel() : shown(1), created(0), retries(0), target(0), best(0), bestBlinkFrames(0), retriesBlinkFrames(0) {
}

RetriesPanel::~RetriesPanel() {
}

void RetriesPanel::create(int mode) {
    UiFactory* fonts = uiFactory;
    RefPtr<Layer> unused = application->getLayer(0);
    // REVISIT: the condition as a select into a bool: the ROM computes it (0/1 in r0) before the ternary's
    // temporaries' flags are cleared; `mode == 1` written in the ternary or in a plain bool is tested after them.
    bool second = mode == 1 ? true : false;
    Ptr<Menu> layer = second ? raceHudGetBottomTree(raceHud) : raceHudGetTopTree(raceHud);
    retriesLabel = makeTextByName(fonts, "Retries", 0x80000, 0x4b000, 0, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(retriesLabel.ptr));
    retriesText = makeText(fonts, "", 0x80000, 0x63000, 2, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(retriesText.ptr));
    targetLabel = makeTextByName(fonts, "TargetText", 0x80000, 0x78000, 0, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(targetLabel.ptr));
    targetText = makeText(fonts, "", 0x80000, 0x8c000, 1, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(targetText.ptr));
    bestLabel = makeTextByName(fonts, "BestTriesText", 0x80000, 0xa5000, 0, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(bestLabel.ptr));
    bestText = makeText(fonts, "", 0x80000, 0xb9000, 1, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(bestText.ptr));
    setRetries(retries);
    setBest(best);
    setTarget(target);
    created = 1;
}

void RetriesPanel::destroy() {
    retriesLabel = 0;
    retriesText = 0;
    targetText = 0;
    targetLabel = 0;
    bestText = 0;
    bestLabel = 0;
}

void RetriesPanel::reset() {
    bestBlinkFrames = 0;
    retriesBlinkFrames = 0;
}

void RetriesPanel::update(s32 frames) {
    if (bestBlinkFrames != 0) {
        bestBlinkFrames--;
        if (bestBlinkFrames == 0) {
            bestLabel->setVisible(shown);
            bestText->setVisible(shown);
        } else if (shown && bestBlinkFrames % 10 == 0) {
            bestLabel->setVisible(!bestLabel->visible);
            bestText->setVisible(!bestText->visible);
        }
    }
    if (retriesBlinkFrames != 0) {
        retriesBlinkFrames--;
        if (retriesBlinkFrames == 0) {
            retriesText->setVisible(shown);
        } else if (shown && retriesBlinkFrames % 10 == 0) {
            retriesText->setVisible(!retriesText->visible);
        }
    }
}

void RetriesPanel::setShown(u8 shown_) {
    if (created) {
        shown = shown_;
        retriesLabel->setVisible(shown_);
        retriesText->setVisible(shown_);
        targetLabel->setVisible(shown_);
        targetText->setVisible(shown_);
        if (bestBlinkFrames == 0) {
            bestLabel->setVisible(shown_);
            bestText->setVisible(shown_);
        }
    }
}

void RetriesPanel::setRetries(s32 retries_) {
    retries = retries_;
    if (retriesText.ptr != 0) {
        char buf[5];
        snprintf(buf, sizeof(buf), "%d", retries_);
        retriesText->setText(buf);
    }
}

s32 RetriesPanel::getRetries() {
    return retries;
}

void RetriesPanel::blinkRetries(s32 retriesBlinkFrames_) {
    retriesBlinkFrames = retriesBlinkFrames_;
}

void RetriesPanel::setBest(s32 best_) {
    best = best_;
    if (bestText.ptr != 0) {
        if (best_ == 0xff) {
            bestText->setText("--");
        } else {
            char buf[5];
            snprintf(buf, sizeof(buf), "%d", best_);
            bestText->setText(buf);
        }
    }
}

void RetriesPanel::blinkBest(s32 bestBlinkFrames_) {
    bestBlinkFrames = bestBlinkFrames_;
}

void RetriesPanel::setTarget(s32 target_) {
    target = target_;
    if (targetText.ptr != 0) {
        if (target_ == 0xff) {
            targetText->setText("--");
        } else {
            char buf[5];
            snprintf(buf, sizeof(buf), "%d", target_);
            targetText->setText(buf);
        }
    }
}

