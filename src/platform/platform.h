#pragma once

bool platformInit();

// Circle inside the window that takes clicks; the rest passes them through.
void platformSetClickArea(int x, int y, int radius);
