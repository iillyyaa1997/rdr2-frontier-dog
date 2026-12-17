#include "dog/bitelog.h"

#include <map>

#include "core/log.h"
#include "dog/behaviour.h"
#include "game/game.h"
#include "mod/context.h"

namespace fd::bitelog {

using namespace game;

static std::map<Ped, const char*> g_sentBy;   // target -> the rule that sent the dog (until the target is gone)
static std::map<Ped, int> g_fightLogged;      // target -> when the fight was logged (once a minute at most)
static std::map<Ped, bool> g_bitLogged;       // people the dog hurt, logged once each
static int g_next = 0;

static const char* kind(Ped p) {
    if (!PED::IS_PED_HUMAN(p)) return ENTITY::_GET_IS_PREDATOR(p) ? "predator" : "animal";
    return PED::IS_PED_MALE(p) ? "man" : "woman";
}

std::string who(Ped p) {
    if (!exists(p)) return "gone";
    Ped pl = player();
    char buf[512];
    if (!PED::IS_PED_HUMAN(p)) {
        std::snprintf(buf, sizeof buf, "%s %d model 0x%08X, %.0f m from Arthur, fights Arthur %d", kind(p), p,
                      ENTITY::GET_ENTITY_MODEL(p), dist(p, pl), int(PED::IS_PED_IN_COMBAT(p, pl)));
        return buf;
    }
    Hash weapon = 0;
    WEAPON::GET_CURRENT_PED_WEAPON(p, &weapon, false, 0, false);
    Hash rel = PED::GET_PED_RELATIONSHIP_GROUP_HASH(p);
    const char* group = rel == MISC::GET_HASH_KEY("REL_COP") ? " lawman" : (rel == MISC::GET_HASH_KEY("REL_GANG_DUTCHS") ? " gang" : "");
    std::snprintf(buf, sizeof buf,
                  "%s%s %d model 0x%08X population %d mission %d, attitude to Arthur %d, fights Arthur %d (melee %d), "
                  "armed %d (weapon in hand 0x%08X, shooting %d), hurt Arthur %d, fleeing %d, %.0f m from Arthur",
                  kind(p), group, p, ENTITY::GET_ENTITY_MODEL(p), ENTITY::GET_ENTITY_POPULATION_TYPE(p),
                  int(ENTITY::IS_ENTITY_A_MISSION_ENTITY(p)), PED::GET_RELATIONSHIP_BETWEEN_PEDS(p, pl),
                  int(PED::IS_PED_IN_COMBAT(p, pl)), int(PED::IS_PED_IN_MELEE_COMBAT(p)), int(WEAPON::IS_PED_ARMED(p, 4)),
                  weapon, int(PED::IS_PED_SHOOTING(p)), int(ENTITY::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(pl, p, true, false)),
                  int(PED::IS_PED_FLEEING(p)), dist(p, pl));
    return buf;
}

static std::string arthur() {
    char buf[160];
    std::snprintf(buf, sizeof buf, "Arthur: mission %d, town %d, AutoAttack %d, own initiative allowed %d", int(onMission()),
                  int(inTown(pos(player()))), int(ctx().feature("AutoAttack")), int(behaviour::autonomyAllowed()));
    return buf;
}

void sent(Ped target, const char* rule) {
    if (!target || !exists(target)) return;
    bool again = g_sentBy.count(target) && g_sentBy[target] == rule;
    g_sentBy[target] = rule;
    g_fightLogged[target] = now();
    if (!again) FD_INFO("bite: %s sends the dog at %s. %s", rule, who(target).c_str(), arthur().c_str());
}

bool sentByMod(Ped target) { return g_sentBy.count(target) > 0; }

void tick(Ped dog) {
    int t = now();
    if (t < g_next) return;
    g_next = t + 500;
    for (auto it = g_sentBy.begin(); it != g_sentBy.end();)
        it = exists(it->first) ? std::next(it) : g_sentBy.erase(it);
    for (auto it = g_bitLogged.begin(); it != g_bitLogged.end();)
        it = exists(it->first) ? std::next(it) : g_bitLogged.erase(it);
    for (auto it = g_fightLogged.begin(); it != g_fightLogged.end();)
        it = exists(it->first) ? std::next(it) : g_fightLogged.erase(it);
    if (!exists(dog) || !PED::IS_PED_IN_COMBAT(dog, 0)) return;
    int peds[128];
    int n = worldGetAllPeds(peds, 128);
    for (int i = 0; i < n; ++i) {
        Ped p = peds[i];
        if (p == dog || p == player() || !exists(p) || dist(p, dog) > 60.0f) continue;
        bool fights = PED::IS_PED_IN_COMBAT(dog, p);
        // a fight no rule of the mod started: the game sent the dog itself (its group / threat reactions)
        if (fights && !g_sentBy.count(p) && t - g_fightLogged[p] > 60000) {
            g_fightLogged[p] = t;
            FD_INFO("bite: the game itself has the dog fight %s. %s", who(p).c_str(), arthur().c_str());
        }
        if (PED::IS_PED_HUMAN(p) && !g_bitLogged.count(p) && ENTITY::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(p, dog, true, false)) {
            g_bitLogged[p] = true;
            auto s = g_sentBy.find(p);
            FD_INFO("bite: the dog bit %s - sent by %s. %s", who(p).c_str(), s != g_sentBy.end() ? s->second : "the game itself",
                    arthur().c_str());
        }
    }
}

}  // namespace fd::bitelog
