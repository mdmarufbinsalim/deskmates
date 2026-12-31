#pragma once

bool platformInit();

// On the whole desktop. The position inside the window lags behind when it moves.
// False when the mouse may have moved on unseen, which only happens on Wayland.
bool platformCursor(int &x, int &y);

// Turn this on while the cursor is needed over the windows of other programs.
void platformTrackCursor(bool track);
// A short label for what keeps that from working fully, or null.
const char *platformTrackingLimit();

// Circle inside the window that takes clicks; the rest passes them through.
void platformSetClickArea(int x, int y, int radius);
