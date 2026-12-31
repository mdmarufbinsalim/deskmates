#pragma once

#include "animation/action.h"
#include "raylib.h"

#include <string>
#include <vector>

const float MENU_RADIUS = 212;

struct MenuChoice {
    enum Type {
        None, Close, Quit, Update, StartAtLogin, Follow, Uninstall, Perform, Switch,
        OpenCharacters, Browse, Back,  // these stay within the menu
    } type;
    Action action;
    int character;
};

struct MenuButton {
    MenuChoice choice;
    std::string label;
    int icon;
    Vector2 centre;
    float radius;
    float stretch;  // half the length of its straight sides, 0 when round
    float hover;
    bool confirming;  // the next click on it counts
    float shown;  // 0 to 1, for buttons that join an open menu
    bool marked;  // what is selected or turned on
};

enum class MenuPage { Actions, Characters };

struct Menu {
    Font text, title, icons;
    std::vector<RenderTexture2D> portraits;  // of each character, empty until it is made
    std::vector<MenuButton> buttons;
    MenuPage page;
    int character;
    std::vector<int> chosen;  // the variant to show first, for each type
    int browsed;  // on the character page
    float browseTime;  // since it was brought up
    std::string updateLabel;  // set with setUpdateLabel
    bool canSetUp;  // shows the buttons for starting at login and uninstalling
    bool startsAtLogin;
    bool follows;
    std::string followLimit;  // the label while something limits it, otherwise empty
    bool open;
    float progress;  // 0 closed, 1 open
    float awayTime;
};

Menu loadMenu();
void unloadMenu(Menu &menu);
void openMenu(Menu &menu, int character);

// Shows an update button unless empty, also when the menu is already open.
void setUpdateLabel(Menu &menu, const std::string &label);

// `mouse` is relative to the menu's centre.
MenuChoice updateMenu(Menu &menu, Vector2 mouse, bool mouseInside, bool clicked, float dt);

// Draws around (0, 0) with premultiplied alpha.
void drawMenu(const Menu &menu);
