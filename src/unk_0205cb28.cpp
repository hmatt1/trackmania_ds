// 0x0205cb28..0x0205cc9c (.text), 0x020de6b8..0x020de6c8 (.data): one translation unit, Thumb.
//
// XmlNode, a node of a tree (src/unk_020de370.h): its constructor, its destructor (taking itself out of its
// parent and deleting its children), inserting a child after another (or last) and taking a child out. The
// object's functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_020de370.h"

XmlNode::XmlNode() : firstChild(0), next(0), parent(0), lastChild(0) {}

XmlNode::~XmlNode() {
    if (parent != 0) {
        parent->removeChild(this);
    }
    XmlNode* c = firstChild;
    while (c != 0) {
        XmlNode* next = c->next;
        delete c;
        c = next;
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
    XmlNode* p = firstChild;
    if (p == 0) {
        firstChild = child;
        lastChild = child;
        return TRUE;
    }
    if (after == 0) {
        lastChild->next = child;
        lastChild = child;
    } else {
        for (; p != 0; p = p->next) {
            if (p == after) {
                child->next = p->next;
                p->next = child;
                if (p == lastChild) {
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
    for (XmlNode* p = firstChild; p != 0; p = p->next) {
        if (p == child) {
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
        prev = p;
    }
    return found;
}
