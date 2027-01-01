//=============================================================================
// Spellcross Reloaded
// https://github.com/luboshorak/spellcross-reloaded
// CPAL-1.0 applies only to designated project-owned contributions.
// Previously granted MIT and third-party rights remain in force.
//=============================================================================
/*
 * The contents of this file are subject to the Common Public Attribution License Version 1.0 (the "License"); you may not use this file except in compliance with the License. You may obtain a copy of the License at https://opensource.org/license/cpal-1-0. The License is based on the Mozilla Public License Version 1.1 but Sections 14 and 15 have been added to cover use of software over a computer network and provide for limited attribution for the Original Developer. In addition, Exhibit A has been modified to be consistent with Exhibit B.
 * Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY KIND, either express or implied. See the License for the specific language governing rights and limitations under the License.
 * The Original Code is Spellcross Reloaded restoration code covered by CPAL-1.0.
 * The Initial Developer and Original Developer of the Original Code is Luboš Horák. All portions of the code written by Luboš Horák and covered by this License are Copyright (c) 2026 Luboš Horák. All Rights Reserved.
 * Contributor: see docs/legal/AUTHORS.md and the Git history.
 * SPDX-License-Identifier: CPAL-1.0
 * Previously granted MIT rights are not withdrawn; see docs/legal/LICENSING.md.
 */
// Adapted from SR application/main_startup.cpp for user-selected downloads.
#pragma once
#include <wx/filedlg.h>
#include <wx/msgdlg.h>
#include <wx/progdlg.h>
#include <wx/utils.h>
#include <filesystem>
#include <fstream>
#include <memory>
#include <vector>
#ifdef _WIN32
#include <wininet.h>
#pragma comment(lib, "wininet.lib")
#endif

namespace reloaded_bootstrap {
    // Download a user-selected, public CZ/EN Spellcross ISO to a private cache.
    // The same ISO9660/INSTALL.DTA import pipeline handles downloaded and local
    // images; downloading must not bypass archive validation or per-file setup.
    inline bool DownloadOriginalSpellcrossIso(const std::filesystem::path& runtime_root,
        bool czech, std::filesystem::path& iso_path)
    {
        namespace fs = std::filesystem;
        const wchar_t* url = czech
            ? L"https://spellcross.czech-games.net/wp-content/uploads/ISO/Spellcross_CS.iso"
            : L"https://spellcross.czech-games.net/wp-content/uploads/ISO/Spellcross_EN.iso";
        const fs::path cache = runtime_root / "game_data" / "downloads";
        iso_path = cache / (czech ? L"Spellcross_CS.iso" : L"Spellcross_EN.iso");
        auto validIsoFile = [](const fs::path& p) -> bool
        {
            std::error_code ec;
            if (!fs::is_regular_file(p, ec) || ec || fs::file_size(p, ec) < 34816 || ec)
                return false;
            std::ifstream stream(p, std::ios::binary);
            char magic[5] = {};
            stream.seekg(32769); // ISO9660 primary volume descriptor signature
            stream.read(magic, sizeof(magic));
            return stream && std::memcmp(magic, "CD001", sizeof(magic)) == 0;
        };

        // Some Cloudflare configurations allow a human browser download but
        // challenge WinINet clients even when the ISO URL is a direct link.
        // Keep the original source wizard usable on HTTP 403/503/TLS errors:
        // the browser downloads the file, then our normal importer reads it.
        auto browserFallback = [&](const wxString& diagnosis) -> bool
        {
            wxMessageDialog message(nullptr,
                diagnosis + "\n\nThe host may require a browser (Cloudflare). "
                "Open the same direct ISO link in your default browser and "
                "then select the downloaded file for automatic import?",
                "Spellcross ISO download", wxYES_NO | wxICON_WARNING);
            message.SetYesNoLabels("Open browser", "Back to setup");
            if (message.ShowModal() != wxID_YES)
                return false;
            if (!wxLaunchDefaultBrowser(wxString(url)))
            {
                wxMessageBox("Could not open the web browser. "
                    "Please choose Select an ISO image file in the setup.",
                    "ISO download", wxOK | wxICON_WARNING);
                return false;
            }
            wxFileDialog select(nullptr, "Select the ISO downloaded by your browser",
                wxEmptyString, czech ? "Spellcross_CS.iso" : "Spellcross_EN.iso",
                "ISO images (*.iso)|*.iso|All files (*.*)|*.*",
                wxFD_OPEN | wxFD_FILE_MUST_EXIST);
            if (select.ShowModal() != wxID_OK)
                return false;
            const fs::path selected(select.GetPath().ToStdWstring());
            if (!validIsoFile(selected))
            {
                wxMessageBox("The selected file is not a complete ISO9660 image. "
                    "Check that the download is finished and select the actual ISO.",
                    "ISO download", wxOK | wxICON_ERROR);
                return false;
            }
            iso_path = selected;
            return true;
        };

        if (validIsoFile(iso_path))
        {
            wxMessageDialog cached(nullptr,
                "A previously downloaded Spellcross ISO is already available.\n\n"
                "Use it without downloading again?",
                "Spellcross ISO", wxYES_NO | wxICON_QUESTION);
            if (cached.ShowModal() == wxID_YES)
                return true;
        }

#ifndef _WIN32
        return browserFallback("Automatic ISO download is not supported on this platform.");
#else
        std::error_code ec;
        fs::create_directories(cache, ec);
        if (ec)
        {
            wxMessageBox("Cannot create the ISO cache folder.", "ISO download",
                wxOK | wxICON_ERROR);
            return false;
        }
        fs::path part = iso_path;
        part += L".part";
        // Never discard an interrupted download or replace an existing ISO silently.
        const bool replace = fs::exists(iso_path, ec);
        if (replace && wxMessageBox("Replace this cached image after downloading?\n" +
                wxString(iso_path.wstring()), "Spellcross ISO", wxYES_NO | wxNO_DEFAULT |
                wxICON_WARNING) != wxYES)
            return false;
        if (fs::exists(part, ec) || ec)
            return browserFallback("An unfinished ISO download already exists. It will be preserved.");

        // WinINet performs HTTPS verification and follows normal HTTP redirects.
        HINTERNET session = InternetOpenW(
            L"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 "
            L"(KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36",
            INTERNET_OPEN_TYPE_PRECONFIG,
            nullptr, nullptr, 0);
        if (!session)
        {
            return browserFallback(wxString::Format(
                "Cannot initialize HTTPS download (Windows error %lu).",
                static_cast<unsigned long>(GetLastError())));
        }
        DWORD timeout = 30000;
        InternetSetOptionW(session, INTERNET_OPTION_CONNECT_TIMEOUT, &timeout, sizeof(timeout));
        InternetSetOptionW(session, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeout, sizeof(timeout));
        const wchar_t* headers =
            L"Accept: */*\r\n"
            L"Accept-Language: cs-CZ,cs;q=0.9,en;q=0.8\r\n"
            L"Referer: https://spellcross.czech-games.net/\r\n";
        HINTERNET request = InternetOpenUrlW(session, url, headers,
            static_cast<DWORD>(-1), INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD |
            INTERNET_FLAG_NO_CACHE_WRITE, 0);
        if (!request)
        {
            const DWORD winError = GetLastError();
            InternetCloseHandle(session);
            return browserFallback(wxString::Format(
                "Windows could not open the ISO URL (WinINet error %lu).",
                static_cast<unsigned long>(winError)));
        }

        DWORD statusCode = 0;
        DWORD statusSize = sizeof(statusCode);
        const bool httpOk = HttpQueryInfoW(request, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER,
            &statusCode, &statusSize, nullptr) && statusCode >= 200 && statusCode < 300;
        if (!httpOk)
        {
            InternetCloseHandle(request);
            InternetCloseHandle(session);
            return browserFallback(wxString::Format(
                "The ISO server refused the automatic download (HTTP %lu).",
                static_cast<unsigned long>(statusCode)));
        }
        // Content-Length may be absent for chunked transfers. When supplied,
        // validate the exact byte count to catch a prematurely closed socket.
        wchar_t sizeText[48] = {};
        DWORD sizeTextLength = sizeof(sizeText);
        const bool hasLength = HttpQueryInfoW(request, HTTP_QUERY_CONTENT_LENGTH,
            sizeText, &sizeTextLength, nullptr) != FALSE;
        const unsigned long long expectedBytes = hasLength
            ? _wcstoui64(sizeText, nullptr, 10) : 0;
        std::ofstream output;
        if (httpOk)
            output.open(part, std::ios::binary | std::ios::trunc);

        auto progress = std::make_unique<wxProgressDialog>("Downloading Spellcross ISO",
            czech ? "Downloading Czech Spellcross ISO..." : "Downloading English Spellcross ISO...",
            100, nullptr, wxPD_APP_MODAL | wxPD_CAN_ABORT | wxPD_AUTO_HIDE);
        bool ok = httpOk && output.is_open();
        bool cancelled = false;
        unsigned long long received = 0;
        std::vector<char> chunk(256 * 1024);
        DWORD read = 0;
        while (ok)
        {
            if (!InternetReadFile(request, chunk.data(), static_cast<DWORD>(chunk.size()), &read))
            {
                ok = false;
                break;
            }
            if (!read) break;
            output.write(chunk.data(), read);
            if (!output)
            {
                ok = false;
                break;
            }
            received += read;
            if (!progress->Pulse(wxString::Format("Downloaded %.1f MiB",
                static_cast<double>(received) / (1024.0 * 1024.0))))
            {
                ok = false;
                cancelled = true;
                break;
            }
        }
        output.close();
        progress.reset(); // release the modal window before showing fallback UI
        InternetCloseHandle(request);
        InternetCloseHandle(session);
        if (ok && hasLength && expectedBytes != received)
            ok = false;

        // A completed HTTP transfer is not proof of a valid ISO. Never pass
        // a truncated/HTML error page to the importer, or replace a cached
        // image before the new image has passed validation.
        ok = ok && output && validIsoFile(part);
        if (ok)
        {
            ok = MoveFileExW(part.c_str(), iso_path.c_str(),
                (replace ? MOVEFILE_REPLACE_EXISTING : 0) | MOVEFILE_WRITE_THROUGH) != 0;
        }
        if (!ok)
        {
            fs::remove(part, ec);
            if (cancelled)
                return false;
            return browserFallback(
                "The ISO transfer was incomplete or did not contain a valid "
                "ISO9660 image. The existing ISO cache was not replaced.");
        }
        return true;
#endif
    }

} // namespace reloaded_bootstrap
