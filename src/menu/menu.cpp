#include "menu/menu.h"
#include "characters/roster.h"
#include "fonts.h"
#include "graphics/canvas.h"
#include "menu/layout.h"
#include "menu/preview.h"

#include <algorithm>

const float OPEN_TIME = 0.32f;
const float CLOSE_TIME = 0.16f;
const float JOIN_TIME = 0.25f;
const float AWAY_LIMIT = 3.0f;
const int ICON_POWER = 0xe140;
const int ICON_DOWNLOAD = 0xe0b2;
const int ICON_SWITCH_OFF = 0xe18b;
const int ICON_SWITCH_ON = 0xe18c;
const int ICON_BIN = 0xe18e;
const int ICON_BACK = 0xe048;
const int ICON_POINTER = 0xe1c3;

static Font loadFont(const unsigned char *data, int size, int pixels, int *codepoints, int count) {
    Font font = LoadFontFromMemory(".ttf", data, size, pixels * SMOOTHING, codepoints, count);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    return font;
}

Menu loadMenu() {
    Menu menu = {};
    menu.text = loadFont(INTER_TTF, sizeof(INTER_TTF), TEXT_SIZE, nullptr, 0);
    menu.title = loadFont(INTER_TTF, sizeof(INTER_TTF), TITLE_SIZE, nullptr, 0);

    std::vector<int> icons = {ICON_POWER, ICON_DOWNLOAD, ICON_SWITCH_OFF, ICON_SWITCH_ON, ICON_BIN,
                              ICON_BACK, ICON_POINTER};
    for (int i = 0; i < ACTION_COUNT; i++) {
        int icon = actionInfo((Action)i).icon;
        if (icon) icons.push_back(icon);
    }
    menu.icons = loadFont(ICONS_TTF, sizeof(ICONS_TTF), ICON_SIZE, icons.data(), (int)icons.size());

    for (int type = 0; type < (int)TYPES.size(); type++) menu.chosen.push_back(firstOfType(type));
    menu.portraits.resize(CHARACTERS.size());
    return menu;
}

void unloadMenu(Menu &menu) {
    UnloadFont(menu.text);
    UnloadFont(menu.title);
    UnloadFont(menu.icons);
    for (RenderTexture2D portrait : menu.portraits) UnloadRenderTexture(portrait);
}

// Everything the character does by itself, plus jumping.
static std::vector<Action> availableActions(const Character &character) {
    std::vector<Action> actions = {Action::Hop};
    for (Action action : character.habits)
        if (std::find(actions.begin(), actions.end(), action) == actions.end())
            actions.push_back(action);
    return actions;
}

static MenuButton roundButton(MenuChoice choice, const std::string &label, int icon, Vector2 centre,
                              float radius) {
    return {choice, label, icon, centre, radius, 0, 0, false, 1, false};
}

// Below the ring, `place` steps to the left of the middle.
static MenuButton dockButton(MenuChoice::Type type, const std::string &label, int icon, int place) {
    return roundButton({type, Action::Idle, 0}, label, icon,
                       onCircle(90 + place * DOCK_STEP, DOCK_DISTANCE), 19);
}

static MenuButton updateButton(const std::string &label) {
    return dockButton(MenuChoice::Update, label, ICON_DOWNLOAD, -2);
}

static std::vector<MenuButton> createActionPage(const Menu &menu) {
    std::vector<MenuButton> buttons;
    std::vector<Action> actions = availableActions(CHARACTERS[menu.character]);
    for (size_t i = 0; i < actions.size(); i++) {
        const ActionInfo &info = actionInfo(actions[i]);
        buttons.push_back(roundButton({MenuChoice::Perform, actions[i], 0}, info.label, info.icon,
                                      onCircle(-90 + 360.0f * i / actions.size(), ACTION_DISTANCE), 21));
    }
    MenuButton characters = roundButton({MenuChoice::OpenCharacters, Action::Idle, menu.character},
                                        "Characters", 0, onCircle(-90, DOCK_DISTANCE), 19);
    characters.stretch = 44;
    buttons.push_back(characters);
    buttons.push_back(dockButton(MenuChoice::Quit, "Quit", ICON_POWER, 0));
    std::string followLabel = menu.follows ? "Follow mouse: on" : "Follow mouse: off";
    if (menu.follows && !menu.followLimit.empty()) followLabel = menu.followLimit;
    MenuButton follow = dockButton(MenuChoice::Follow, followLabel, ICON_POINTER, -1);
    follow.marked = menu.follows;
    buttons.push_back(follow);
    if (!menu.updateLabel.empty()) buttons.push_back(updateButton(menu.updateLabel));
    if (menu.canSetUp) {
        bool on = menu.startsAtLogin;
        buttons.push_back(dockButton(MenuChoice::StartAtLogin,
                                     on ? "Start at login: on" : "Start at login: off",
                                     on ? ICON_SWITCH_ON : ICON_SWITCH_OFF, 1));
        buttons.push_back(dockButton(MenuChoice::Uninstall, "Uninstall", ICON_BIN, 2));
    }
    return buttons;
}

static MenuButton portraitButton(int character, const std::string &label, Vector2 centre, float radius,
                                 bool marked) {
    MenuButton button = roundButton({MenuChoice::Browse, Action::Idle, character}, label, 0, centre, radius);
    button.marked = marked;
    return button;
}

// Down the left side of the preview, and what doesn't fit there down the right.
static void addVariants(std::vector<MenuButton> &buttons, const Menu &menu, int type) {
    int count = (int)TYPES[type].variants.size(), left = std::min(count, VARIANTS_PER_SIDE);
    for (int i = 0; i < count; i++) {
        bool onLeft = i < left;
        int row = onLeft ? i : i - left, rows = onLeft ? left : count - left;
        float step = fminf(VARIANT_STEP, VARIANT_STEP * VARIANTS_PER_SIDE / rows);
        float y = PREVIEW_CENTRE.y + (row - (rows - 1) / 2.0f) * step;
        float x = sqrtf(VARIANT_DISTANCE * VARIANT_DISTANCE - y * y);
        int character = firstOfType(type) + i;
        buttons.push_back(portraitButton(character, CHARACTERS[character].name, {onLeft ? -x : x, y},
                                         step * 0.42f, character == menu.browsed));
    }
}

static std::vector<MenuButton> createCharacterPage(const Menu &menu) {
    int count = (int)TYPES.size(), current = typeOf(menu.browsed);
    std::vector<MenuButton> buttons = {
        roundButton({MenuChoice::Back, Action::Idle, 0}, "Back", ICON_BACK, {0, BACK_Y}, 17)};
    addVariants(buttons, menu, current);

    float step = fminf(TYPE_STEP, TYPES_WIDTH / count);
    for (int type = 0; type < count; type++) {
        bool marked = type == current;
        buttons.push_back(portraitButton(marked ? menu.browsed : menu.chosen[type], TYPES[type].name,
                                         {(type - (count - 1) / 2.0f) * step, TYPE_Y}, step * 0.41f,
                                         marked));
    }

    MenuButton select = roundButton({MenuChoice::Switch, Action::Idle, menu.browsed}, "Select", 0,
                                    {0, SELECT_Y}, 16);
    select.stretch = 34;
    buttons.push_back(select);
    return buttons;
}

static void showPage(Menu &menu, MenuPage page) {
    menu.page = page;
    menu.awayTime = 0;
    menu.browsed = menu.character;
    menu.browseTime = 0;
    menu.buttons = page == MenuPage::Actions ? createActionPage(menu) : createCharacterPage(menu);
}

static void turnTo(Menu &menu, MenuPage page) {
    menu.progress = 0;
    showPage(menu, page);
}

static void browse(Menu &menu, int character) {
    if (character == menu.browsed) return;
    menu.browsed = character;
    menu.browseTime = 0;
    std::vector<MenuButton> buttons = createCharacterPage(menu);
    // Buttons that stay in place keep their state, new ones pop up.
    for (MenuButton &button : buttons) {
        button.shown = 0;
        for (const MenuButton &before : menu.buttons)
            if (Vector2Equals(before.centre, button.centre)) {
                button.shown = before.shown;
                button.hover = before.hover;
            }
    }
    menu.buttons = buttons;
}

void openMenu(Menu &menu, int character) {
    menu.open = true;
    menu.character = character;
    showPage(menu, MenuPage::Actions);
}

static bool isOver(const MenuButton &button, Vector2 mouse) {
    Vector2 offset = Vector2Subtract(mouse, button.centre);
    offset.x -= Clamp(offset.x, -button.stretch, button.stretch);
    return Vector2Length(offset) <= button.radius + 3;
}

void setUpdateLabel(Menu &menu, const std::string &label) {
    if (label == menu.updateLabel) return;
    menu.updateLabel = label;
    if (menu.page != MenuPage::Actions) return;
    for (MenuButton &button : menu.buttons) {
        if (button.choice.type != MenuChoice::Update) continue;
        button.label = label;
        return;
    }
    menu.buttons.push_back(updateButton(label));
    menu.buttons.back().shown = 0;
}

MenuChoice updateMenu(Menu &menu, Vector2 mouse, bool mouseInside, bool clicked, float dt) {
    menu.progress += dt / (menu.open ? OPEN_TIME : -CLOSE_TIME);
    menu.progress = Clamp(menu.progress, 0, 1);
    if (!menu.open) return {};
    menu.browseTime += dt;

    MenuButton *hovered = nullptr;
    for (MenuButton &button : menu.buttons) {
        button.shown = fminf(button.shown + dt / JOIN_TIME, 1);
        bool over = mouseInside && isOver(button, mouse);
        if (over) hovered = &button;
        if (!over && button.confirming) {
            button.confirming = false;
            button.label = "Uninstall";
        }
        button.hover = Lerp(button.hover, over ? 1.0f : 0.0f, fminf(18 * dt, 1));
    }

    menu.awayTime = mouseInside ? 0 : menu.awayTime + dt;
    MenuChoice choice = {};
    if (clicked && hovered) choice = hovered->choice;
    // The character page is a solid panel, where a near miss shouldn't close it.
    if (clicked && !hovered && menu.page == MenuPage::Actions) choice.type = MenuChoice::Close;
    if (choice.type == MenuChoice::Uninstall && !hovered->confirming) {
        hovered->confirming = true;
        hovered->label = "Click again to uninstall";
        return {};
    }
    if (menu.awayTime > AWAY_LIMIT) choice.type = MenuChoice::Close;

    switch (choice.type) {
        case MenuChoice::None: return {};
        case MenuChoice::OpenCharacters: turnTo(menu, MenuPage::Characters); return {};
        case MenuChoice::Back: turnTo(menu, MenuPage::Actions); return {};
        case MenuChoice::Browse: browse(menu, choice.character); return {};
        default: break;
    }
    menu.open = false;
    return choice;
}
