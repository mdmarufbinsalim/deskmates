#pragma once

#include "characters/character.h"

// The middle of the preview on the character page, from the menu's centre.
const Vector2 PREVIEW_CENTRE = {0, -42};
const float PREVIEW_SCALE = 1.2f;

// `time` is seconds since the character came up, which it does with a turn.
void drawPreview(const Character &character, const CharacterModel &model, float time,
                 RenderTexture2D canvas);
void showPreview(RenderTexture2D canvas, float time, Vector2 menuCentre);
