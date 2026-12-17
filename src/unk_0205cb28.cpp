// 0x0205cb28..0x0205cc9c (.text), 0x020de6b8..0x020de6c8 (.data): one translation unit, Thumb.
//
// XmlNode, a node of a tree (src/unk_020de370.h): its constructor, its destructor (taking itself out of its
// parent and deleting its children), inserting a child after another (or last) and taking a child out. The
// object's functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_020de370.h"

XmlNode::XmlNode() : firstChild(0), next(0), parent(0), lastChild(0) {}

XmlNode::~XmlNode() {
    if (parent != 0) {
        parent->removeChild(this);
    }
    XmlNode* firstChild_ = firstChild;
    while (firstChild_ != 0) {
        XmlNode* next_ = firstChild_->next;
        delete firstChild_;
        firstChild_ = next_;
    }
}

BOOL XmlNode::insertChild(XmlNode* child, XmlNode* after) {
    if (child == 0) {
        return FALSE;
    }
    if (child->parent != 0) {
        child->parent->removeChild(child);
    }
    child->parent = this;
    XmlNode* firstChild_ = firstChild;
    if (firstChild_ == 0) {
        firstChild = child;
        lastChild = child;
        return TRUE;
    }
    if (after == 0) {
        lastChild->next = child;
        lastChild = child;
    } else {
        for (; firstChild_ != 0; firstChild_ = firstChild_->next) {
            if (firstChild_ == after) {
                child->next = firstChild_->next;
                firstChild_->next = child;
                if (firstChild_ == lastChild) {
                    lastChild = child;
                }
                return TRUE;
            }
        }
        lastChild->next = child;
        lastChild = child;
    }
    return TRUE;
}

BOOL XmlNode::removeChild(XmlNode* child) {
    if (child == 0) {
        return FALSE;
    }
    XmlNode* prev = 0;
    BOOL found = FALSE;
    for (XmlNode* firstChild_ = firstChild; firstChild_ != 0; firstChild_ = firstChild_->next) {
        if (firstChild_ == child) {
            if (prev != 0) {
                prev->next = child->next;
            } else {
                firstChild = child->next;
            }
            if (child == lastChild) {
                lastChild = prev;
            }
            child->next = 0;
            child->parent = 0;
            found = TRUE;
            break;
        }
        prev = firstChild_;
    }
    return found;
}
