// The hand held weapons, all of which every mission but the Liberator has (mission_weapons.cpp).
#pragma once

#include <cstdint>
#include <span>
#include <string>

struct X86Context;

namespace mission_weapons {

struct Weapon {
    const char* name;   // the game's
    const char* title;  // what it is called
};

std::span<const Weapon> All();
const Weapon* Find(const std::string& typed);  // by either, in any case, spaces and dashes aside

// To the player (his entity), with all the ammo he can carry; false in a mission without it. A gun takes the place of
// the one in hand when he has two, and comes up.
bool Give(X86Context& ctx, uint32_t player, const Weapon& weapon);
int GiveAll(X86Context& ctx, uint32_t player);  // how many
void FillAmmo(X86Context& ctx, uint32_t player);                // of every weapon he has

}  // namespace mission_weapons
