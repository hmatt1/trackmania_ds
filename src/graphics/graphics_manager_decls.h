// The graphics manager's pointer as the class (graphicsManagerObject, src/graphics/graphics_manager.cpp; DTCM). Light: the
// class is only named here (src/graphics/graphics_manager.h has GraphicsManager, and includes this file).
#ifndef GRAPHICS_MANAGER_DECLS_H
#define GRAPHICS_MANAGER_DECLS_H

struct GraphicsManager;

// NitroMain's own pointer to the GraphicsManager it creates (as the class, where graphicsManager is the same object as
// GraphicsManagerBase); NitroMain and many files call the class's functions through it.
extern "C" GraphicsManager* graphicsManagerObject;

#endif
