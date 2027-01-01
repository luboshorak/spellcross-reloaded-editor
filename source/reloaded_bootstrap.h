// Source selection for the standalone and bundled Spellcross Reloaded Editor.
#pragma once

#include "reloaded_sources.h"
#include "iso_download.h"
#include "forms/form_config.h"
#include <wx/choicdlg.h>
#include <wx/dirdlg.h>
#include <wx/filedlg.h>
#include <wx/msgdlg.h>
#include <wx/utils.h>

namespace reloaded_bootstrap {
using namespace reloaded_sources;

inline fs::path ConfigFile(const fs::path& executableDir) {
    return executableDir / "config.ini";
}

inline std::string ConfigValue(const fs::path& path) {
    const auto utf8 = path.u8string();
    return std::string(utf8.begin(), utf8.end());
}

inline SourceFiles DiscoverGame(const fs::path& executableDir) {
    const auto workspace = FindWorkspaceRoot(executableDir);
    for (const auto& candidate : {
            workspace / "config.ini",
            workspace / "spellcross-remaster-main" / "source" / "config.ini",
            workspace / "spellcross-remaster-main" / "builds" / "x64" / "Release" / "config.ini",
            workspace / "spellcross-map-edit-main" / "source" / "config.ini",
            workspace / "spellcross-map-edit-main" / "config.ini"}) {
        if (candidate == ConfigFile(executableDir) || !IsFile(candidate)) continue;
        CSimpleIniA gameIni;
        gameIni.SetUnicode();
        if (gameIni.LoadFile(candidate.wstring().c_str()) != SI_OK) continue;
        auto files = ConfiguredFiles(gameIni, candidate);
        if (Complete(files)) return files;
    }

    for (const auto& location : Ancestors(executableDir)) {
        for (const auto& dir : {location / "game_data" / "DATA", location / "DATA",
                location / "data" / "DATA", location / "spellcross-map-edit-main" / "game_data" / "DATA"}) {
            SourceFiles files;
            DiscoverIn(files, dir);
            if (Complete(files)) return files;
        }
    }
    return {};
}

inline bool SelectArchives(wxWindow* parent, SourceFiles& files) {
    for (const auto& req : Archives) {
        if (!req.required || files.contains(Lower(req.name))) continue;
        const wxString name = wxString::FromUTF8(req.name);
        for (;;) {
            wxFileDialog dialog(parent, "Locate " + name, wxEmptyString, name,
                name + "|" + name + "|All files (*.*)|*.*", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
            if (dialog.ShowModal() != wxID_OK) return false;
            const fs::path selected(dialog.GetPath().ToStdWstring());
            if (!IsArchive(selected, req.name)) {
                wxMessageBox("Select the original " + name + " archive.", "Spellcross game data",
                    wxOK | wxICON_WARNING, parent);
                continue;
            }
            files.emplace(Lower(req.name), selected);
            DiscoverIn(files, selected.parent_path());
            break;
        }
    }
    return Complete(files);
}

inline bool SelectSources(wxWindow* parent, const fs::path& root,
                          SourceFiles& files, fs::path& mod, bool allowModChange) {
    for (;;) {
        wxArrayString choices;
        choices.Add("Select an ISO image (.iso) without mounting it");
        choices.Add("Import from a CD, mounted ISO, or extracted CD folder");
        choices.Add("Use an existing Spellcross DATA folder");
        choices.Add("Select individual game archives");
        choices.Add("Download CZ ISO (Spellcross_CS.iso) and import");
        choices.Add("Download EN ISO (Spellcross_EN.iso) and import");
        const int modIndex = static_cast<int>(choices.size());
        const bool modOptions = allowModChange && Complete(files);
        if (modOptions) {
            choices.Add("Select a mod's MAKE folder");
            if (!mod.empty()) choices.Add("Clear the configured mod folder");
        }

        wxSingleChoiceDialog dialog(parent, "Choose where the editor should get the original game data.",
            "Spellcross Reloaded Editor - game data", choices);
        dialog.SetSelection(0);
        if (dialog.ShowModal() != wxID_OK) return false;

        const int option = dialog.GetSelection();
        if (modOptions && option >= modIndex) {
            if (option == modIndex + 1) {
                mod.clear();
                return true;
            }
            wxDirDialog directory(parent, "Select a mod's MAKE folder", wxString(mod.wstring()),
                wxDD_DEFAULT_STYLE | wxDD_DIR_MUST_EXIST);
            if (directory.ShowModal() != wxID_OK) continue;
            mod = fs::path(directory.GetPath().ToStdWstring());
            return true;
        }

        SourceFiles selected;
        std::string error;
        const auto imports = root / "game_data" / "imports";
        if (option == 4 || option == 5) {
            fs::path image;
            if (!DownloadOriginalSpellcrossIso(root, option == 4, image))
                continue;
            wxBusyCursor busy;
            ImportGameData(image, true, imports, selected, error);
        } else if (option == 0) {
            wxFileDialog image(parent, "Select an original Spellcross ISO", wxEmptyString, wxEmptyString,
                "ISO images (*.iso)|*.iso|All files (*.*)|*.*", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
            if (image.ShowModal() != wxID_OK) continue;
            wxBusyCursor busy;
            ImportGameData(fs::path(image.GetPath().ToStdWstring()), true, imports, selected, error);
        } else if (option == 3) {
            if (!SelectArchives(parent, selected)) continue;
        } else {
            wxDirDialog directory(parent, option == 1 ? "Select the CD root or CD DATA folder" :
                "Select the installed game root or DATA folder", wxEmptyString,
                wxDD_DEFAULT_STYLE | wxDD_DIR_MUST_EXIST);
            if (directory.ShowModal() != wxID_OK) continue;
            const fs::path path(directory.GetPath().ToStdWstring());
            if (option == 1) {
                wxBusyCursor busy;
                ImportGameData(path, false, imports, selected, error);
            } else {
                const auto data = FileIn(path, "COMMON.FS").empty() ? path / "DATA" : path;
                DiscoverIn(selected, data);
                DiscoverIn(selected, data / "CD");
            }
        }

        if (Complete(selected)) {
            files = std::move(selected);
            // A mod selected for a different edition must be enabled explicitly.
            mod.clear();
            return true;
        }
        if (error.empty()) {
            for (const auto& req : Archives) {
                if (req.required && !selected.contains(Lower(req.name))) {
                    error = std::string("The selected source is missing ") + req.name + ".";
                    break;
                }
            }
        }
        wxMessageBox(wxString::FromUTF8(error.c_str()), "Spellcross game data",
            wxOK | wxICON_WARNING, parent);
    }
}

inline bool Prepare(CSimpleIniA& ini, const fs::path& executableDir, SpellConfig& config,
                    wxWindow* parent = nullptr, bool chooseSource = false) {
    const auto assets = FindEditorAssets(executableDir);
    if (assets.empty()) {
        wxMessageBox("Editor support data are missing. Reinstall the editor with its bundled data folder.",
            "Spellcross Reloaded Editor", wxOK | wxICON_ERROR, parent);
        return false;
    }

    const auto iniPath = ConfigFile(executableDir);
    auto files = ConfiguredFiles(ini, iniPath);
    auto mod = ResolveValue(iniPath, ini.GetValue("SPELCROS", "mod_path", ""));
    if (!IsDir(mod)) mod.clear();
    if (!chooseSource && !Complete(files)) {
        if (!files.empty() || ini.GetValue("FILES", "common_fs", nullptr)) {
            if (wxMessageBox("Configured game archives are incomplete. Choose a new source? "
                             "Existing data will be preserved.", "Spellcross game data",
                             wxYES_NO | wxNO_DEFAULT | wxICON_WARNING, parent) != wxYES)
                return false;
        } else {
            files = DiscoverGame(executableDir);
        }
    }
    if (chooseSource || !Complete(files)) {
        const auto workspace = FindWorkspaceRoot(executableDir);
        const auto root = IsFile(workspace / "Spellcross.exe") ? workspace : executableDir;
        if (!SelectSources(parent, root, files, mod, chooseSource)) return false;
    }

    const auto data = files.at("common.fs").parent_path();
    const auto cd = files.at("info.fs").parent_path();
    CSimpleIniA updated;
    updated.SetUnicode();
    std::string settings;
    ini.Save(settings);
    updated.LoadData(settings);
    for (const auto& req : Archives) {
        const auto it = files.find(Lower(req.name));
        const auto value = it == files.end() ? std::string() : ConfigValue(it->second);
        updated.SetValue("FILES", req.key, value.c_str(), nullptr, true);
    }
    updated.Delete("FILES", "movies_fs");
    updated.SetValue("SPELCROS", "spell_path", ConfigValue(data).c_str(), nullptr, true);
    updated.SetValue("SPELCROS", "spellcd_path", ConfigValue(cd).c_str(), nullptr, true);
    updated.SetValue("SPELCROS", "mod_path", ConfigValue(mod).c_str(), nullptr, true);
    if (updated.SaveFile(iniPath.wstring().c_str()) != SI_OK) {
        wxMessageBox("Cannot save the editor configuration beside its executable.",
            "Spellcross game data", wxOK | wxICON_ERROR, parent);
        return false;
    }

    settings.clear();
    updated.Save(settings);
    ini.Reset();
    ini.LoadData(settings);
    ArchiveOverrides() = std::move(files);

    config.spell_path = data;
    config.spell_cd_path = cd;
    config.spell_mod_path = mod;
    config.spec_data_path = assets;
    config.units_aux_data_path = assets / "units.fsa";
    for (const auto* terrain : {"T11", "PUST", "DEVAST"}) {
        const auto section = std::string("TERRAIN::") + terrain;
        const auto context = ResolveValue(iniPath, ini.GetValue(section.c_str(), "context_path", ""));
        config.context_path[terrain] = IsFile(context) ? context : assets / (std::string(terrain) + ".con");
    }
    config.hide_map_warnings = ini.GetBoolValue("STATE", "hide_map_load_warnings", false);
    return true;
}

} // namespace reloaded_bootstrap
