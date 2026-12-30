#pragma once

bool platformInit();

// On the whole desktop. The position inside the window lags behind when it moves.
void platformCursor(int &x, int &y);

// Circle inside the window that takes clicks; the rest passes them through.
void platformSetClickArea(int x, int y, int radius);
