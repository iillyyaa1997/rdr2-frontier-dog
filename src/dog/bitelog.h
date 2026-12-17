// Every time the dog goes for someone the log says who it was, what they were doing, what Arthur was doing and what
// sent the dog: one of the mod's rules or the game on its own (his plan 11.12, D3: «dog bites people» reports from
// players and from his own play could not be traced - the log only ever said «goes for the man fighting Arthur»).
#pragma once
#include <string>

#include "sdk/natives.gen.h"

namespace fd::bitelog {
void sent(Ped target, const char* rule);  // the mod sent the dog at the target (call where the combat task is given)
bool sentByMod(Ped target);               // one of the mod's rules sent the dog at the target
void tick(Ped dog);                       // fights the game started on its own, and people the dog actually bit
std::string who(Ped p);                   // a one-line description of a ped for the log
}
