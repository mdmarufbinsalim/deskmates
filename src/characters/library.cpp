#include "characters/library.h"
#include "characters/roster.h"

#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>

const int MOST_LOADED = 3;  // the current one, the one browsed and the newest
const size_t MOST_WAITING = 2;  // finished shapes take a lot of memory

struct Workshop {
    std::mutex mutex;  // for everything but the thread
    std::condition_variable changed;
    std::deque<int> orders;
    std::deque<std::pair<int, CharacterShape>> finished;
    bool closed = false;
    std::thread thread;
};

static void work(Workshop &workshop) {
    std::unique_lock<std::mutex> lock(workshop.mutex);
    while (true) {
        workshop.changed.wait(lock, [&] {
            return workshop.closed ||
                   (!workshop.orders.empty() && workshop.finished.size() < MOST_WAITING);
        });
        if (workshop.closed) return;
        int character = workshop.orders.front();
        workshop.orders.pop_front();
        lock.unlock();
        CharacterShape shape = CHARACTERS[character].shape();
        lock.lock();
        workshop.finished.emplace_back(character, std::move(shape));
    }
}

Library openLibrary() {
    Library library = {};
    library.entries.resize(CHARACTERS.size());
    library.workshop = std::make_shared<Workshop>();
    for (int i = 0; i < (int)CHARACTERS.size(); i++) {
        library.workshop->orders.push_back(i);
        library.entries[i].wanted = true;
    }
    library.workshop->thread = std::thread(work, std::ref(*library.workshop));
    return library;
}

void closeLibrary(Library &library) {
    {
        std::lock_guard<std::mutex> lock(library.workshop->mutex);
        library.workshop->closed = true;
    }
    library.workshop->changed.notify_all();
    library.workshop->thread.join();
    for (Library::Entry &entry : library.entries)
        if (entry.loaded) unloadCharacter(entry.model);
}

static void add(Library &library, int character, CharacterShape shape) {
    Library::Entry &entry = library.entries[character];
    entry.wanted = false;
    if (entry.loaded) return;
    entry.model = loadCharacter(std::move(shape));
    entry.loaded = true;
}

static void dropOldest(Library &library, int except) {
    int loaded = 0;
    Library::Entry *oldest = nullptr;
    for (Library::Entry &entry : library.entries) {
        if (!entry.loaded) continue;
        loaded++;
        if (&entry == &library.entries[except]) continue;
        if (!oldest || entry.used < oldest->used) oldest = &entry;
    }
    if (loaded <= MOST_LOADED) return;
    unloadCharacter(oldest->model);
    oldest->loaded = false;
}

int receiveModel(Library &library) {
    Workshop &workshop = *library.workshop;
    std::pair<int, CharacterShape> arrived;
    {
        std::lock_guard<std::mutex> lock(workshop.mutex);
        if (workshop.finished.empty()) return -1;
        arrived = std::move(workshop.finished.front());
        workshop.finished.pop_front();
    }
    workshop.changed.notify_all();
    add(library, arrived.first, std::move(arrived.second));
    dropOldest(library, arrived.first);
    return arrived.first;
}

const CharacterModel *findModel(Library &library, int character) {
    Library::Entry &entry = library.entries[character];
    entry.used = ++library.clock;
    if (entry.loaded) return &entry.model;
    {
        // To the front, also when it is waiting its turn already.
        std::lock_guard<std::mutex> lock(library.workshop->mutex);
        std::deque<int> &orders = library.workshop->orders;
        for (size_t i = 0; i < orders.size(); i++)
            if (orders[i] == character) {
                orders.erase(orders.begin() + i);
                entry.wanted = false;
                break;
            }
        if (!entry.wanted) orders.push_front(character);
        entry.wanted = true;
    }
    library.workshop->changed.notify_all();
    return nullptr;
}

const CharacterModel *needModel(Library &library, int character) {
    Library::Entry &entry = library.entries[character];
    if (!entry.loaded) {
        bool wanted = entry.wanted;  // may still arrive from the workshop
        add(library, character, CHARACTERS[character].shape());
        entry.wanted = wanted;
    }
    entry.used = ++library.clock;
    return &entry.model;
}
