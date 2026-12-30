#pragma once

#include "buddy/buddy.h"

// Fetching is a chain of actions: Fetch, FetchChase, FetchPick, FetchCarry and FetchDrop.
void startFetch(Buddy &buddy);
// Starts what follows the current action. False when there is nothing more to do.
bool continueFetch(Buddy &buddy);
void updateFetch(Buddy &buddy, float dt);
bool isFetching(const Buddy &buddy);
