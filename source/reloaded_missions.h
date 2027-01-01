// Spellcross Reloaded: expose original tactical missions stored in COMMON.FS.
// The ISO installer imports FS archives; the map editor's file dialog needs
// loose .DEF/.DTA files. Never overwrite previously exported/edited maps.
#pragma once

#include "fs_archive.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <string>

namespace reloaded_missions {
namespace fs = std::filesystem;

inline bool IsMissionFile(const std::string& filename) {
    std::string name = filename;
    std::transform(name.begin(), name.end(), name.begin(),
        [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    if (name.empty() || name[0] != 'M' ||
        name.find('/') != std::string::npos ||
        name.find('\\') != std::string::npos ||
        name.find(':') != std::string::npos) return false;
    const auto extension = fs::path(name).extension().string();
    return extension == ".DEF" || extension == ".DTA";
}

inline bool EnsureExtracted(FSarchive* common, const fs::path& directory,
                            std::string& error) {
    if (!common) {
        error = "COMMON.FS is not loaded.";
        return false;
    }
    std::error_code ec;
    fs::create_directories(directory, ec);
    if (ec) {
        error = "Cannot create original missions folder: " + ec.message();
        return false;
    }

    unsigned found = 0;
    for (const auto* record : common->GetFiles()) {
        if (!record || !IsMissionFile(record->name)) continue;
        ++found;
        const auto output = directory / record->name;
        if (fs::exists(output, ec)) {
            if (ec || !fs::is_regular_file(output)) {
                error = "Original mission destination is not a regular file: " + output.string();
                return false;
            }
            continue; // Never replace a user's edits.
        }
        const auto* bytes = common->GetFileData(record->name.c_str());
        if (!bytes) {
            error = "Cannot read original mission " + record->name + " from COMMON.FS.";
            return false;
        }
        std::ofstream out(output, std::ios::binary | std::ios::trunc);
        if (!out || !out.write(reinterpret_cast<const char*>(bytes->data()),
                               static_cast<std::streamsize>(bytes->size()))) {
            error = "Cannot export original mission " + output.string();
            return false;
        }
    }
    if (!found) {
        error = "No M*.DEF or M*.DTA missions found in COMMON.FS.";
        return false;
    }
    return true;
}
} // namespace reloaded_missions
