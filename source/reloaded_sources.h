// Spellcross Reloaded: portable data-source bootstrap for the upstream editor.
//
// Keeps resource discovery and original-CD installation separate from the
// upstream archive decoders. The INSTALL.DTA implementation is adapted from
// spellcross-reloaded/spellcross-map-edit-main/source/main.cpp (MIT).
#pragma once

#include "SimpleIni.h"
#include "iso9660_import.h"
#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace reloaded_sources {
namespace fs = std::filesystem;

inline bool IsFile(const fs::path& p) {
    std::error_code ec;
    return !p.empty() && fs::is_regular_file(p, ec) && !ec;
}

inline bool IsDir(const fs::path& p) {
    std::error_code ec;
    return !p.empty() && fs::is_directory(p, ec) && !ec;
}

inline std::string Lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

inline fs::path FileIn(const fs::path& dir, const std::string& wanted) {
    if (!IsDir(dir)) return {};
    // Fast case on the usual Windows filesystem.
    auto normal = dir / wanted;
    if (IsFile(normal)) return normal;
    std::error_code ec;
    for (const auto& item : fs::directory_iterator(dir, fs::directory_options::skip_permission_denied, ec)) {
        if (ec) break;
        if (item.is_regular_file(ec) && !ec &&
            Lower(item.path().filename().string()) == Lower(wanted)) return item.path();
        ec.clear();
    }
    return {};
}

inline std::vector<fs::path> Ancestors(fs::path path) {
    std::vector<fs::path> out;
    if (!IsDir(path)) path = path.parent_path();
    while (!path.empty()) {
        out.push_back(path);
        auto parent = path.parent_path();
        if (parent.empty() || parent == path) break;
        path = parent;
    }
    return out;
}

inline fs::path FindEditorAssets(const fs::path& exe_dir) {
    for (const auto& dir : Ancestors(exe_dir)) {
        for (const auto& c : {dir / "data", dir / "external" / "map-editor" / "data"}) {
            if (IsFile(c / "COMMON.fs") && IsFile(c / "units.fsa") &&
                IsFile(c / "font_spellcross_7pix.fnt")) return c;
        }
    }
    return {};
}

inline fs::path FindWorkspaceRoot(const fs::path& exe_dir) {
    for (const auto& dir : Ancestors(exe_dir)) {
        // Developer checkout.
        if (IsDir(dir / "spellcross-remaster-main") ||
            IsDir(dir / "spellcross-map-edit-main")) return dir;
        // Portable combined release: Spellcross.exe at the root, editor in
        // Editor/. Its root config.ini and game_data/ belong to both tools.
        if (IsFile(dir / "Spellcross.exe") &&
            IsFile(dir / "data" / "units.fsa")) return dir;
    }
    return exe_dir;
}

inline fs::path ResolveValue(const fs::path& ini_file, const char* value) {
    if (!value || !*value) return {};
    const std::string_view utf8(value);
    fs::path rel(std::u8string(utf8.begin(), utf8.end()));
    if (rel.is_absolute()) return rel.lexically_normal();
    auto a = ini_file.parent_path() / rel;
    if (IsFile(a) || IsDir(a)) return a.lexically_normal();
    // Reloaded configurations can store paths relative to the game runtime
    // root even when the INI was found inside its "source" subdirectory.
    auto b = ini_file.parent_path().parent_path() / rel;
    if (IsFile(b) || IsDir(b)) return b.lexically_normal();
    return a.lexically_normal();
}

struct ArchiveRequirement {
    const char* key;
    const char* name;
    bool required;
};

// The editor's research and sound tools require these two archives even
// though the game can start with fewer of its optional resources.
inline constexpr ArchiveRequirement Archives[] = {
    {"common_fs", "COMMON.FS", true}, {"info_fs", "INFO.FS", true},
    {"t11_fs", "T11.FS", true}, {"pust_fs", "PUST.FS", true},
    {"devast_fs", "DEVAST.FS", true}, {"units_fsu", "UNITS.FSU", true},
    {"texts_fs", "TEXTS.FS", true}, {"samples_fs", "SAMPLES.FS", true},
    {"research_fs", "RESEARCH.FS", true}, {"music_fs", "MUSIC.FS", false},
    {"movie_fs", "MOVIE.FS", false}, {"speaker_fs", "SPEAKER.FS", false}
};

using SourceFiles = std::map<std::string, fs::path>;

inline bool IsArchive(const fs::path& path, const char* name) {
    std::error_code ec;
    return IsFile(path) && Lower(path.filename().string()) == Lower(name) &&
           fs::file_size(path, ec) > 0 && !ec;
}

inline bool Complete(const SourceFiles& files) {
    return std::all_of(std::begin(Archives), std::end(Archives), [&](const auto& req) {
        return !req.required || files.contains(Lower(req.name));
    });
}

inline void DiscoverIn(SourceFiles& files, const fs::path& dir) {
    for (const auto& req : Archives) {
        const auto key = Lower(req.name);
        if (files.contains(key)) continue;
        auto path = FileIn(dir, req.name);
        if (key == "movie.fs" && path.empty()) path = FileIn(dir, "MOVIES.FS");
        if (IsArchive(path, req.name) || (key == "movie.fs" && IsArchive(path, "MOVIES.FS")))
            files.emplace(key, std::move(path));
    }
}

inline SourceFiles ConfiguredFiles(const CSimpleIniA& ini, const fs::path& iniPath) {
    SourceFiles files;
    for (const auto& req : Archives) {
        const auto key = Lower(req.name);
        auto path = ResolveValue(iniPath, ini.GetValue("FILES", req.key, ""));
        if (key == "movie.fs" && path.empty())
            path = ResolveValue(iniPath, ini.GetValue("FILES", "movies_fs", ""));
        if (IsArchive(path, req.name) || (key == "movie.fs" && IsArchive(path, "MOVIES.FS")))
            files.emplace(key, std::move(path));
    }

    const auto data = ResolveValue(iniPath, ini.GetValue("SPELCROS", "spell_path", ""));
    const auto cd = ResolveValue(iniPath, ini.GetValue("SPELCROS", "spellcd_path", ""));
    DiscoverIn(files, data);
    if (!data.empty()) DiscoverIn(files, data / "CD");
    DiscoverIn(files, cd);
    for (const auto* key : {"common.fs", "info.fs"}) {
        const auto it = files.find(key);
        if (it != files.end()) DiscoverIn(files, it->second.parent_path());
    }
    return files;
}

inline SourceFiles& ArchiveOverrides() {
    static SourceFiles paths;
    return paths;
}

inline fs::path FindOverriddenArchive(const std::string& filename) {
    auto it = ArchiveOverrides().find(Lower(filename));
    if (it == ArchiveOverrides().end() || !IsFile(it->second)) return {};
    return it->second;
}

inline fs::path FindInstallDta(const fs::path& selection) {
    auto p = FileIn(selection, "INSTALL.DTA");
    if (!p.empty()) return p;
    return FileIn(selection / "DATA", "INSTALL.DTA");
}

struct InstallEntry {
    std::string name;
    std::uint32_t offset = 0;
    std::uint32_t size = 0;
    std::uint32_t dir_index = 0;
};

inline bool ReadU32(std::ifstream& in, std::uint32_t& v) {
    unsigned char b[4] = {};
    in.read(reinterpret_cast<char*>(b), 4);
    if (!in) return false;
    v = static_cast<std::uint32_t>(b[0]) |
        (static_cast<std::uint32_t>(b[1]) << 8) |
        (static_cast<std::uint32_t>(b[2]) << 16) |
        (static_cast<std::uint32_t>(b[3]) << 24);
    return true;
}

inline bool ReadInstallIndex(const fs::path& src, std::vector<std::string>& dirs,
                            std::vector<InstallEntry>& entries, std::string& error) {
    dirs.clear();
    entries.clear();
    std::ifstream in(src, std::ios::binary);
    if (!in) { error = "Cannot open INSTALL.DTA"; return false; }
    std::error_code ec;
    const std::uintmax_t total = fs::file_size(src, ec);
    if (ec || total < 16) { error = "Invalid INSTALL.DTA size"; return false; }

    std::uint32_t block = 0, n_dirs = 0;
    if (!ReadU32(in, block) || !ReadU32(in, n_dirs) ||
        block < 4 || block > 1024 * 1024 || n_dirs == 0 || n_dirs > 1024) {
        error = "Invalid INSTALL.DTA directory table";
        return false;
    }
    for (std::uint32_t i = 0; i < n_dirs; ++i) {
        std::string name;
        bool terminated = false;
        for (int j = 0; j < 4096; ++j) {
            char ch = 0;
            in.get(ch);
            if (!in) { error = "Truncated INSTALL.DTA directory table"; return false; }
            if (ch == '\0') { terminated = true; break; }
            name.push_back(ch);
        }
        if (!terminated) { error = "Invalid directory name"; return false; }
        dirs.push_back(name);
    }
    const std::uint64_t count_pos = 4ull + block;
    if (count_pos + 4 > total) { error = "Directory table outside file"; return false; }
    in.seekg(static_cast<std::streamoff>(count_pos), std::ios::beg);
    std::uint32_t n_files = 0;
    if (!ReadU32(in, n_files) || n_files == 0 || n_files > 100000 ||
        count_pos + 4ull + 25ull * n_files > total) {
        error = "Invalid INSTALL.DTA file table";
        return false;
    }
    entries.reserve(n_files);
    for (std::uint32_t i = 0; i < n_files; ++i) {
        char raw[13] = {};
        in.read(raw, 13);
        if (!in) { error = "Truncated file record"; return false; }
        InstallEntry e;
        auto end = std::find(raw, raw + 13, '\0');
        e.name.assign(raw, end);
        if (!ReadU32(in, e.offset) || !ReadU32(in, e.size) || !ReadU32(in, e.dir_index) ||
            e.name.empty() || e.dir_index >= dirs.size() ||
            static_cast<std::uint64_t>(e.offset) + e.size > total) {
            error = "Invalid INSTALL.DTA file record";
            return false;
        }
        entries.push_back(e);
    }
    return true;
}

inline bool SegmentMatches(std::ifstream& src, const InstallEntry& e, const fs::path& dst) {
    std::error_code ec;
    if (!IsFile(dst) || fs::file_size(dst, ec) != e.size || ec) return false;
    std::ifstream old(dst, std::ios::binary);
    if (!old) return false;
    src.clear();
    src.seekg(e.offset, std::ios::beg);
    std::vector<char> left(1024 * 1024), right(left.size());
    std::uint64_t remain = e.size;
    while (remain > 0) {
        size_t n = static_cast<size_t>(std::min<std::uint64_t>(remain, left.size()));
        src.read(left.data(), static_cast<std::streamsize>(n));
        old.read(right.data(), static_cast<std::streamsize>(n));
        if (!src || !old || !std::equal(left.begin(), left.begin() + n, right.begin()))
            return false;
        remain -= n;
    }
    return true;
}

// Import only the DOS installer's DATA directory. Do not overwrite a matching
// archive; use a temporary .partial file before replacing a changed copy.
inline bool ExtractInstallDtaDataFiles(const fs::path& src, const fs::path& target,
                                       std::vector<fs::path>& imported, std::string& error) {
    imported.clear();
    std::vector<std::string> dirs;
    std::vector<InstallEntry> files;
    if (!ReadInstallIndex(src, dirs, files, error)) return false;

    std::error_code ec;
    fs::create_directories(target, ec);
    if (ec) { error = "Cannot create destination: " + ec.message(); return false; }
    std::ifstream in(src, std::ios::binary);
    if (!in) { error = "Cannot reopen INSTALL.DTA"; return false; }

    std::vector<char> buf(1024 * 1024);
    for (const auto& e : files) {
        if (Lower(dirs[e.dir_index]) != "data") continue;
        if (e.name == "." || e.name == ".." ||
            e.name.find('/') != std::string::npos ||
            e.name.find('\\') != std::string::npos ||
            e.name.find(':') != std::string::npos) continue;
        auto dst = target / e.name;
        if (SegmentMatches(in, e, dst)) { imported.push_back(dst); continue; }
        in.clear();
        in.seekg(e.offset, std::ios::beg);
        if (!in) { error = "Cannot seek to " + e.name; return false; }
        auto tmp = dst;
        tmp += ".partial";
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) { error = "Cannot create " + tmp.string(); return false; }
        std::uint64_t remain = e.size;
        while (remain) {
            size_t n = static_cast<size_t>(std::min<std::uint64_t>(remain, buf.size()));
            in.read(buf.data(), static_cast<std::streamsize>(n));
            out.write(buf.data(), static_cast<std::streamsize>(n));
            if (!in || !out) {
                out.close();
                fs::remove(tmp, ec);
                error = "Failed extracting " + e.name;
                return false;
            }
            remain -= n;
        }
        out.close();
        fs::remove(dst, ec);
        ec.clear();
        fs::rename(tmp, dst, ec);
        if (ec) {
            fs::remove(tmp, ec);
            error = "Cannot finalize " + dst.string();
            return false;
        }
        imported.push_back(dst);
    }
    if (imported.empty()) { error = "No DATA payload in INSTALL.DTA"; return false; }
    return true;
}

// Match the game's import isolation. Validate a fresh edition before making it
// available to the configuration, and never write to the mounted CD or ISO.
inline bool ImportGameData(const fs::path& input, bool fromIso, const fs::path& imports,
                           SourceFiles& files, std::string& error) {
    spellcross_iso::Reader iso;
    fs::path installer;
    if (fromIso) {
        if (!iso.Open(input, error)) return false;
    } else {
        installer = FindInstallDta(input);
        if (installer.empty()) {
            error = "INSTALL.DTA was not found. Select the CD root or its DATA folder.";
            return false;
        }
    }

    std::error_code ec;
    fs::create_directories(imports, ec);
    if (ec) {
        error = "Cannot create the game-data imports directory: " + ec.message();
        return false;
    }
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    fs::path destination;
    for (unsigned attempt = 0; attempt < 64; ++attempt) {
        auto candidate = imports / ("DATA-" + std::to_string(stamp) + "-" + std::to_string(attempt));
        if (fs::create_directory(candidate, ec)) {
            destination = std::move(candidate);
            break;
        }
        if (ec) break;
    }
    if (destination.empty()) {
        error = "Cannot create a separate folder for this import.";
        return false;
    }
    const auto failed = [&]() {
        std::error_code ignored;
        fs::remove_all(destination, ignored);
        return false;
    };

    if (fromIso) {
        installer = destination / "INSTALL.DTA.iso-import";
        if (!iso.ExtractDataFile("INSTALL.DTA", installer, error)) return failed();
    }

    std::vector<fs::path> extracted;
    if (!ExtractInstallDtaDataFiles(installer, destination, extracted, error)) return failed();
    if (fromIso && !fs::remove(installer, ec)) {
        error = "Cannot remove the temporary copy of INSTALL.DTA.";
        return failed();
    }

    const auto copySidecar = [&](const char* name, const char* target) {
        if (fromIso) {
            return !iso.HasDataFile(name) || iso.ExtractDataFile(name, destination / target, error);
        }
        const auto path = FileIn(installer.parent_path(), name);
        if (path.empty()) return true;
        fs::copy_file(path, destination / target, fs::copy_options::overwrite_existing, ec);
        if (!ec) return true;
        error = std::string("Cannot copy ") + name + ": " + ec.message();
        return false;
    };

    const bool hasMovie = fromIso ? iso.HasDataFile("MOVIE.FS") :
        !FileIn(installer.parent_path(), "MOVIE.FS").empty();
    if (!copySidecar("INFO.FS", "INFO.FS") || !copySidecar("SPEAKER.FS", "SPEAKER.FS") ||
        !copySidecar(hasMovie ? "MOVIE.FS" : "MOVIES.FS", "MOVIE.FS")) return failed();

    SourceFiles imported;
    DiscoverIn(imported, destination);
    for (const auto& req : Archives) {
        if (req.required && !imported.contains(Lower(req.name))) {
            error = std::string("The selected edition does not contain ") + req.name + ".";
            return failed();
        }
    }
    files = std::move(imported);
    return true;
}

} // namespace reloaded_sources
