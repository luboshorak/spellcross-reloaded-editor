#pragma once
#include "fs_archive.h"
#include <wx/msgdlg.h>
#include "reloaded_sources.h"
#include <fstream>
#include <map>

// Collect only missing or possibly truncated members while the normal graphics loader owns the
// decoded bytes. Never publish anything until all archives have loaded.
class StandaloneCache {
    using Path = std::filesystem::path;
    Path root;
    std::map<Path, std::vector<uint8_t>> missing;
    std::map<Path, std::vector<uint8_t>> truncated;
    bool started = false;
    wxString problem;

    // A changed file may be an intentional edit. Only flag a strict byte
    // prefix of the original (including an empty file) as possible truncation.
    static bool isPrefix(const Path& path, const std::vector<uint8_t>& bytes) {
        const auto size = std::filesystem::file_size(path);
        if (size >= bytes.size()) return false;
        if (!size) return true;
        std::vector<uint8_t> disk(static_cast<size_t>(size));
        std::ifstream in(path, std::ios::binary);
        if (!in.read(reinterpret_cast<char*>(disk.data()), disk.size()))
            throw std::runtime_error("Cannot check " + path.string());
        return std::equal(disk.begin(), disk.end(), bytes.begin());
    }

    static bool publish(const Path& path, const std::vector<uint8_t>& bytes, bool replace) {
        std::filesystem::create_directories(path.parent_path());
        return reloaded_sources::WriteViaPartial(path, replace, [&](FILE* out) {
            return bytes.empty() || fwrite(bytes.data(), 1, bytes.size(), out) == bytes.size();
        });
    }

public:
    explicit StandaloneCache(Path dir) : root(std::move(dir)) {}

    void inspect(FSarchive& archive) {
        namespace fs = std::filesystem;
        try {
            // COMMON starts each load, including a retry with new source paths.
            const auto name = archive.GetFSname(false);
            if (_stricmp(name.c_str(), "COMMON") == 0) {
                missing.clear();
                truncated.clear();
                problem.clear();
                started = false;
            }
            if (!problem.empty()) return;
            const auto dir = root / name;
            if (fs::exists(dir)) started = true;
            for (const auto* member : archive.GetFiles()) {
                const auto& leaf = member->name;
                if (leaf.empty() || leaf == "." || leaf == ".." ||
                    leaf.find_first_of("/\\:") != std::string::npos ||
                    leaf.back() == '.' || leaf.back() == ' ') {
                    problem = "Invalid file name in FS archive.";
                    return;
                }
                const auto target = dir / leaf;
                if (!fs::exists(target)) {
                    missing.try_emplace(target, member->data);
                    continue;
                }
                if (!fs::is_regular_file(target)) {
                    problem = "Incomplete data. Please restore or move this entry and restart:\n" +
                        wxString(target.wstring());
                    return;
                }
                if (isPrefix(target, member->data))
                    truncated.try_emplace(target, member->data);
            }
        } catch (const std::exception& e) {
            problem = wxString::FromUTF8(e.what());
        }
    }

    bool prepare() {
        const wxString title = "Spellcross Map Editor";
        if (!problem.empty()) {
            wxMessageBox(problem, title, wxOK | wxICON_ERROR);
            return false;
        }
        if (missing.empty() && truncated.empty()) return true;
        if (!truncated.empty()) {
            wxString files;
            for (const auto& entry : truncated)
                files += "\n" + wxString(entry.first.wstring());
            if (wxMessageBox("These files appear truncated:" + files +
                    "\n\nOverwrite the listed files from the archives and add missing files? "
                    "Choose No to exit without changes.", title,
                    wxYES_NO | wxNO_DEFAULT | wxICON_WARNING) != wxYES)
                return false;
        } else if (started && wxMessageBox(
                wxString::Format("Incomplete data in %s.\n%zu files are missing.\n\n"
                    "Extract only the missing files? Existing files will be kept.\n"
                    "Choose No to exit without extracting.", root.wstring().c_str(), missing.size()),
                title, wxYES_NO | wxNO_DEFAULT | wxICON_WARNING) != wxYES)
            return false;
        try {
            for (const auto& entry : truncated) {
                if (!isPrefix(entry.first, entry.second) ||
                    !publish(entry.first, entry.second, true)) {
                    wxMessageBox("Cannot restore " + wxString(entry.first.wstring()),
                        title, wxOK | wxICON_ERROR);
                    return false;
                }
            }
            for (const auto& entry : missing) {
                if (!publish(entry.first, entry.second, false)) {
                    wxMessageBox("Cannot create file without overwriting existing data:\n" +
                        wxString(entry.first.wstring()), title, wxOK | wxICON_ERROR);
                    return false;
                }
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::FromUTF8(e.what()), title, wxOK | wxICON_ERROR);
            return false;
        }
        missing.clear();
        truncated.clear();
        return true;
    }
};
