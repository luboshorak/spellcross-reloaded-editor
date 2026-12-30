///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 3.10.1-0-g8feb16b3)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/string.h>
#include <wx/bitmap.h>
#include <wx/event.h>
#include <wx/thread.h>

#include <mutex>
#include <vector>
#include <map>
#include <filesystem>


//#include "spellcross.h"
//#include "spell_palette.h"

///////////////////////////////////////////////////////////////////////////

class SpellData;

class ProcTh : public wxThread
{
public:

	enum Event : int
	{
		STATUS,
		DONE
	};

	class Status
	{
	public:
		std::vector<std::string> status;
		wxBitmap src;
	};

	class Params
	{
	public:
		std::mutex *mutex;
		std::vector<std::filesystem::path> *list;
		std::vector<std::string>* failed_list;
		std::filesystem::path target_dir;
		int x_offset;
		int y_offset;
		int dither_randomize;
		SpellData *spell_data;
	};

	ProcTh(wxEvtHandler* evt_handler, int evt_handler_id, Params& config);
	virtual ExitCode Entry();

private:
	wxEvtHandler* m_evt_handler;
	int m_evt_handler_id;
	Params m_config;

	void SetStatusCallback(std::vector<std::string> &info, wxBitmap *src=NULL);
};


// graphic resource metadata
class SpellGresInfo {
public:
	enum class Format : int {
		LZ = 0,
		GFK,
		DTA,
		PNM,
		FSU
	};

	enum class RegenPalPreset : int{
		NONE = 0,
		INFO_FS
	};

	std::string m_last_error;
	
	std::filesystem::path path;
	std::string info_name;
	std::string name;
	std::string raw_name;
	std::string img_name;
	std::string raw_img_name;
	std::vector<std::string> img_names;
	std::string pal_name;
	std::string colors_str;
	Format format;
	int alpha_threshold;
	int x_size;
	int y_size;
	int x_offset;
	int y_offset;
	int land_type;
	int shadow_color[3];
	bool is_transparent;
	int center_width;
	bool is_tree_auto_y_offset;
	int resampling;
	double gamma;
	double chroma;
	double hue;
	bool regen_pal;
	RegenPalPreset regen_pal_preset;
	bool save_pal;
	int name_overlay_color;
	int name_overlay_bg_color;
	bool add_fake_hud_pixel;
	int fake_hud_pixel_color;
	int fake_hud_pixel_y;
	bool crop_x;

	static const std::map<int,std::string> c_resampling;
	static const std::map<Format,std::string> c_format;
	static const std::map<int,std::string> c_format_menu;
	static const std::map<int,std::string> c_regen_palette_presets;

	SpellGresInfo();
	void Clear();
	void ParseNames();
	int LoadInfo(std::filesystem::path path);
	int SaveInfo(std::filesystem::path path="");
	bool isLoaded();
	bool isPNM() {return(format == Format::PNM);};
	bool isUnitsFSU() { return(format == Format::FSU); };
	bool isDTA() { return(format == Format::DTA); };
};
