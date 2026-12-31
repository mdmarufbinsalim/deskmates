#pragma once

// GNOME on Wayland only tells its own extensions where the mouse is.
bool isGnomeWayland();

// Adds or updates the extension that passes it on. GNOME loads it at the next login.
bool addGnomeExtension();
bool hasGnomeExtension();
void removeGnomeExtension();
