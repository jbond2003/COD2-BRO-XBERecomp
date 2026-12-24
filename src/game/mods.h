// The mods folder as mods.cpp finds it, for the other files that read from it.
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace mods {

std::string Lower(std::string s);
std::string Trim(const std::string& s);
std::string Utf8(const std::filesystem::path& p);
std::string Text(uint32_t at);  // the text at a guest address, empty for 0
std::filesystem::path Root();
std::vector<std::filesystem::path> Mods();  // each mod's folder, in the order they are taken
std::filesystem::path FindFile(const std::filesystem::path& dir, const std::string& name);  // in any case

}  // namespace mods
