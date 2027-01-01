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
//
// For compilers that support precompilation, includes "wx/wx.h".
//#define wxMSVC_VERSION_ABI_COMPAT
#include <wx/wxprec.h>
//#include <wx/msw/wx.rc>
#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

#include <wx/evtloop.h>
#include <wx/rawbmp.h>
#include <wx/stdpaths.h>

#include "main_gr_encoder.h"
#include "../spell_gr_encoder_core.h"
#include "../spell_palette.h"
#include "../other.h"

// define console params
void GrEncoderApp::OnInitCmdLine(wxCmdLineParser& parser)
{
	wxAppConsole::OnInitCmdLine(parser); // add --help (-h)

	parser.AddOption("d","dithering_limit","Minimum color distance to use dithering (default: 0).",wxCMD_LINE_VAL_NUMBER);
	parser.AddOption("t","threads","Threads count (default: 0 - auto).",wxCMD_LINE_VAL_NUMBER);
	parser.AddParam("SourceDataPath",wxCMD_LINE_VAL_STRING,wxCMD_LINE_OPTION_MANDATORY);
}

// load console params
bool GrEncoderApp::OnCmdLineParsed(wxCmdLineParser& parser)
{
	if(!parser.Found("d",&m_dither_limit))
		m_dither_limit = 0;

	if(!parser.Found("t",&m_threads_count))
		m_threads_count = 0;

	m_input_path = std::filesystem::path(parser.GetParam(0).ToStdWstring());

	return wxAppConsole::OnCmdLineParsed(parser);
}

wxIMPLEMENT_APP_CONSOLE(GrEncoderApp);
bool GrEncoderApp::OnInit()
{
	if(!wxAppConsole::OnInit())
		return false;

	// for saving PNG file (among other stuff)
	wxInitAllImageHandlers();

	std::cout << "Spellcross graphics encoder." << std::endl;

	// make list of tasks
	std::filesystem::path dir;
	auto path = m_input_path;
	if(std::filesystem::is_directory(path))
	{
		// directory mode: load all info
		dir = path;
		if(fs_list_dir(path,"*.info",true,false,NULL,&m_task_list))
		{
			std::cerr << "Failed to list directory: " << path << std::endl;
			return false;
		}
	}
	else if(std::filesystem::is_regular_file(path) && path.extension() == ".info")
	{
		// single file mode
		dir = path.parent_path();
		m_task_list.push_back(path);
	}
	else
	{
		std::cout << "Input path is not valid: " << path << std::endl;
		return(false);
	}

	std::cout << "Encoding " << m_task_list.size() << " resources..." << std::endl;

	Bind(wxEVT_THREAD,&GrEncoderApp::OnThreadEvent,this,wxID_PROC_THREAD);

	// build tasks
	ProcTh::Params params;
	params.spell_data = NULL;
	params.x_offset = 0;
	params.y_offset = 0;
	params.dither_randomize = m_dither_limit;
	params.target_dir = dir;
	params.mutex = &m_mutex;
	params.list = &m_task_list;
	params.failed_list = &m_task_failed_list;

	// start processign threads
	int cores = std::min(wxThread::GetCPUCount(),8);
	if(m_threads_count > 0)
		cores = m_threads_count;
	//auto cores = 1;
	m_threads.clear();
	m_thread_active = 0;
	for(int k = 0; k < cores; k++)
	{
		auto th_proc = new ProcTh(this,wxID_PROC_THREAD,params);
		m_threads.push_back(th_proc);
		if(th_proc->Create() != wxTHREAD_NO_ERROR)
		{
			std::cout << "Couldn't create processing thread!" << std::endl;
			return(false);
		}
		m_thread_active++;
	}
	for(auto& th : m_threads)
	{
		if(th->Run() != wxTHREAD_NO_ERROR)
		{
			std::cout << "Couldn't run processing thread!" << std::endl;
			return(false);
		}
	}

    return(true);
}
int GrEncoderApp::OnExit()
{
    return(0);
}


// mod builder event
void GrEncoderApp::OnThreadEvent(wxThreadEvent& event)
{
	auto what = event.GetInt();
	if (what == ProcTh::Event::DONE)
	{
		// processing done
		m_thread_active--;
		if (!m_thread_active)
		{
			std::string msg = "Encoding done!";
			if (!m_task_failed_list.empty())
			{
				msg += " Encoding of following resources failed:\n";
				for (auto& item : m_task_failed_list)
					msg += string_format(" %s\n", item.c_str());
			}
			std::cout << msg << std::endl;
			GetMainLoop()->Exit(m_task_failed_list.empty() ? EXIT_SUCCESS : EXIT_FAILURE);
		}
	}
	else if (what == ProcTh::Event::STATUS)
	{
		// status bar
		auto* data = event.GetPayload<ProcTh::Status*>();
		if(!data)
			return;
		std::string status_msg = merge_text_lines(data->status,", ");
		std::cout << status_msg << std::endl;
		delete data;
	}

}