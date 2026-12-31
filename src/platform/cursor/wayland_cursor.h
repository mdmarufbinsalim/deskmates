#pragma once

// Wayland has no common way to ask where the mouse is, but most desktops have their
// own. This picks the right one and listens to it in the background.

struct CursorPosition {
    float x, y;  // from 0 to 1, across all monitors
};

void startWaylandCursor();
void stopWaylandCursor();
// False while the desktop doesn't tell.
bool readWaylandCursor(CursorPosition &position);
