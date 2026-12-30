#pragma once

#include "characters/model.h"

#include <memory>
#include <vector>

struct Workshop;

// Makes the models in the background and keeps the ones used last.
struct Library {
    struct Entry {
        CharacterModel model;
        bool loaded, wanted;
        unsigned used;  // higher when used more recently
    };
    std::vector<Entry> entries;  // same order as CHARACTERS
    std::shared_ptr<Workshop> workshop;
    unsigned clock;
};

// Starts to make each model once, so that all of them can have a portrait.
Library openLibrary();
void closeLibrary(Library &library);

// Takes in a model that is finished. Returns its character, or -1. Call once per
// frame. Pointers to models that weren't asked for lately stop being valid.
int receiveModel(Library &library);

// Returns null until the model is there.
const CharacterModel *findModel(Library &library, int character);
// Waits for it.
const CharacterModel *needModel(Library &library, int character);
