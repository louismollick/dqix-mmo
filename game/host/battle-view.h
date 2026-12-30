#pragma once

// Observations go to host memory only. Private result construction and public
// display are separate occurrences, even if they refer to the same result.
namespace BattleView {
enum Kind {
    Begin, Action, Actor, Target, Prepared, Hit, Redirect, Popup, Message, Clear,
    Summon, Withdraw, Experience, Gold, Level, Points, Drop, Finish, Entry, MessageKey, Lighting, Orbit
};

bool Enabled();
void Record(Kind, int a = 0, int b = 0, int c = 0, int d = 0);
void Start(const void* action);
void Result(Kind, const void* result, int source, int intended, int recipient, int index, int effect);
void Text(const char* expanded);
}
