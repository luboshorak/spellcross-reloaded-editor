//=============================================================================
// Spellcross Map Editor
// ----------------------------------------------------------------------------
// Graphis encoder standalone app.
// 
// This code is part of Spellcross Map Editor project.
// (c) 2021-2026, Stanislav Maslan, s.maslan@seznam.cz
// url: https://github.com/smaslan/spellcross-map-edit
// Distributed under MIT license, https://opensource.org/licenses/MIT.
//=============================================================================
#pragma once

#include <filesystem>
#include <mutex>
#include <string>
#include <vector>
#include <wx/wx.h>
#include <wx/cmdline.h>

#include "../spell_gr_encoder_core.h"

// app entry point class
class GrEncoderApp : public wxAppConsole
{
private:
    void OnThreadEvent(wxThreadEvent& event);

	long m_threads_count;
    long m_dither_limit;
	std::filesystem::path m_input_path;
    
    std::mutex m_mutex;
    std::vector<std::filesystem::path> m_task_list;
    std::vector<std::string> m_task_failed_list;
    std::vector<ProcTh*> m_threads;
    int m_thread_active;

    const int wxID_PROC_THREAD = wxID_HIGHEST + 1;

public:
    virtual bool OnInit();
    virtual int OnExit();

    virtual void OnInitCmdLine(wxCmdLineParser& parser) override;
    virtual bool OnCmdLineParsed(wxCmdLineParser& parser) override;



};


