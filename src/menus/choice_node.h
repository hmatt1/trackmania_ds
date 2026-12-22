// toNodePtr (src/menus/choice_node.cpp): a text node's pointer as a counted node pointer, the C function the units
// pass their text nodes through to addNode. Its real form: see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
#ifndef CHOICE_NODE_H
#define CHOICE_NODE_H

#include "menus/ui_ptr.h"

struct MenuNode;

// The parameter: a text node (TextNode), held by the callers as a TextNode* or in a Ptr<MenuNode>.
extern "C" Ptr<MenuNode> toNodePtr(MenuNode* text);

#endif
