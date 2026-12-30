#pragma once

#include "animation/action.h"
#include "characters/model.h"
#include "raylib.h"

#include <string>
#include <vector>

const float MENU_RADIUS = 212;

struct MenuChoice {
    enum Type { None, Close, Quit, Update, StartAtLogin, Uninstall, Perform, Switch } type;
    Action action;
    int character;
};

struct MenuButton {
    MenuChoice choice;
    std::string label;
    int icon;
    float angle, distance, radius;
    float hover;
    bool confirming;  // the next click on it counts
    float shown;  // 0 to 1, for buttons that join an open menu
};

struct Menu {
    Font text, icons;
    std::vector<RenderTexture2D> portraits;
    std::vector<MenuButton> buttons;
    int character;
    std::string updateLabel;  // set with setUpdateLabel
    bool canSetUp;  // shows the buttons for starting at login and uninstalling
    bool startsAtLogin;
    bool open;
    float progress;  // 0 closed, 1 open
    float awayTime;
};

Menu loadMenu(const std::vector<CharacterModel> &models);
void unloadMenu(Menu &menu);
void openMenu(Menu &menu, int character);

// Shows an update button unless empty, also when the menu is already open.
void setUpdateLabel(Menu &menu, const std::string &label);

// `mouse` is relative to the menu's centre.
MenuChoice updateMenu(Menu &menu, Vector2 mouse, bool mouseInside, bool clicked, float dt);

// Draws around (0, 0) with premultiplied alpha.
void drawMenu(const Menu &menu);
