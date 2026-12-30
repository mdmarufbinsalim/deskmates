#include "menu/menu.h"
#include "characters/roster.h"
#include "fonts.h"
#include "graphics/canvas.h"
#include "menu/layout.h"
#include "menu/portrait.h"

#include <algorithm>

const float OPEN_TIME = 0.32f;
const float CLOSE_TIME = 0.16f;
const float AWAY_LIMIT = 3.0f;
const int ICON_POWER = 0xe140;
const int ICON_DOWNLOAD = 0xe0b2;

static Font loadFont(const unsigned char *data, int size, int pixels, int *codepoints, int count) {
    Font font = LoadFontFromMemory(".ttf", data, size, pixels * SMOOTHING, codepoints, count);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    return font;
}

Menu loadMenu(const std::vector<CharacterModel> &models) {
    Menu menu = {};
    menu.text = loadFont(INTER_TTF, sizeof(INTER_TTF), TEXT_SIZE, nullptr, 0);

    std::vector<int> icons = {ICON_POWER, ICON_DOWNLOAD};
    for (int i = 0; i < ACTION_COUNT; i++) icons.push_back(actionInfo((Action)i).icon);
    menu.icons = loadFont(ICONS_TTF, sizeof(ICONS_TTF), ICON_SIZE, icons.data(), (int)icons.size());

    for (size_t i = 0; i < models.size(); i++)
        menu.portraits.push_back(renderPortrait(CHARACTERS[i], models[i]));
    return menu;
}

void unloadMenu(Menu &menu) {
    UnloadFont(menu.text);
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

static std::vector<MenuButton> createButtons(const Character &character,
                                             const std::string &updateLabel) {
    std::vector<MenuButton> buttons;
    std::vector<Action> actions = availableActions(character);
    for (size_t i = 0; i < actions.size(); i++) {
        const ActionInfo &info = actionInfo(actions[i]);
        buttons.push_back({{MenuChoice::Perform, actions[i], 0}, info.label, info.icon,
                           -90 + 360.0f * i / actions.size(), ACTION_DISTANCE, 21, 0});
    }
    int count = (int)CHARACTERS.size();
    for (int i = 0; i < count; i++)
        buttons.push_back({{MenuChoice::Switch, Action::Idle, i}, CHARACTERS[i].name, 0,
                           -90 + (i - (count - 1) / 2.0f) * DOCK_STEP, DOCK_DISTANCE, 24, 0});
    buttons.push_back({{MenuChoice::Quit, Action::Idle, 0}, "Quit", ICON_POWER,
                       90, DOCK_DISTANCE, 19, 0});
    if (!updateLabel.empty())
        buttons.push_back({{MenuChoice::Update, Action::Idle, 0}, updateLabel, ICON_DOWNLOAD,
                           90 - DOCK_STEP, DOCK_DISTANCE, 19, 0});
    return buttons;
}

void openMenu(Menu &menu, int character) {
    menu.open = true;
    menu.awayTime = 0;
    menu.character = character;
    menu.buttons = createButtons(CHARACTERS[character], menu.updateLabel);
}

MenuChoice updateMenu(Menu &menu, Vector2 mouse, bool mouseInside, bool clicked, float dt) {
    menu.progress += dt / (menu.open ? OPEN_TIME : -CLOSE_TIME);
    menu.progress = Clamp(menu.progress, 0, 1);
    if (!menu.open) return {};

    MenuButton *hovered = nullptr;
    for (MenuButton &button : menu.buttons) {
        Vector2 centre = onCircle(button.angle, button.distance);
        bool over = mouseInside && Vector2Distance(mouse, centre) <= button.radius + 3;
        if (over) hovered = &button;
        button.hover = Lerp(button.hover, over ? 1.0f : 0.0f, fminf(18 * dt, 1));
    }

    menu.awayTime = mouseInside ? 0 : menu.awayTime + dt;
    MenuChoice choice = {};
    if (clicked) choice = hovered ? hovered->choice : MenuChoice{MenuChoice::Close, {}, 0};
    if (menu.awayTime > AWAY_LIMIT) choice.type = MenuChoice::Close;

    if (choice.type == MenuChoice::Switch) openMenu(menu, choice.character);
    else if (choice.type != MenuChoice::None) menu.open = false;
    return choice;
}
