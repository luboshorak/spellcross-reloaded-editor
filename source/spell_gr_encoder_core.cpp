///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 3.10.1-0-g8feb16b3)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "spell_gr_encoder_core.h"
#ifndef NO_SPELLDATA
#include "spellcross.h"
#endif
#include "sprites.h"
#include "other.h"
#include "wx_other.h"
#include "LZ_spell.h"
#include "fsu_archive.h"
#include "spell_graphics.h"
#include "spell_palette.h"

#include <wx/rawbmp.h>

#include <filesystem>
#include <string>




// encoder thread constructor
ProcTh::ProcTh(wxEvtHandler* evt_handler, int evt_handler_id, Params& config)
{
	m_evt_handler = evt_handler;
	m_evt_handler_id = evt_handler_id;
	m_config = config;
}

// encoder thread entry point
wxThread::ExitCode ProcTh::Entry()
{

	while(true)
	{
		// try get task
		std::filesystem::path path;
		m_config.mutex->lock();
		if(!m_config.list->empty())
		{
			path = m_config.list->back();
			m_config.list->pop_back();
		}
		m_config.mutex->unlock();
		// done?
		if(path.empty())
			break;

		// try read meta file
		SpellGresInfo info;
		if(info.LoadInfo(path))
		{
			m_config.mutex->lock();
			//if(!m_config.list->empty())
				m_config.failed_list->push_back(path.filename().string());
			m_config.mutex->unlock();
			continue;
		}

		// will regenerate palette?
		bool regen_pal = info.regen_pal && info.regen_pal_preset != SpellGresInfo::RegenPalPreset::NONE;

		// try load palette
		SpellPalette pal;
		auto pal_path = std::filesystem::path(path).parent_path().append(info.pal_name);
		if(pal.LoadInfo(pal_path) && !regen_pal)
		{
			m_config.mutex->lock();
			//if(!m_config.list->empty())
				m_config.failed_list->push_back(path.filename().string());
			m_config.mutex->unlock();
			continue;
		}

		// expand generic file names
		info.ParseNames();

		// for each frame in case of animations:
		std::vector<std::unique_ptr<SpellGraphicItem>> gres_list;
		std::vector<std::string> img_names = {info.img_name};
		if(info.isPNM())
			img_names = info.img_names;
		if (img_names.empty())
		{
			std::lock_guard lock(*m_config.mutex);
			m_config.failed_list->push_back(path.filename().string() + ": no animation frames");
			continue;
		}
		for(auto &img_name: img_names)
		{
			int frame_id = &img_name - img_names.data();

			// try read image file
			wxBitmap source;
			auto image_path = std::filesystem::path(path).parent_path().append(img_name).wstring();
			if(!source.LoadFile(image_path,wxBITMAP_TYPE_PNG))
			{
				std::lock_guard lock(*m_config.mutex);
				m_config.failed_list->push_back(path.filename().string() + ": " + img_name);
				break;
			}

			// show status
			std::vector<std::string> status;
			if(info.isPNM())
				status.push_back(string_format("%s (frame %d)",info.info_name.c_str(),frame_id));
			else
				status.push_back(info.info_name);
			status.push_back(string_format("size = %d x %d",source.GetWidth(),source.GetHeight()));
			status.push_back((info.is_transparent)?"transparent":"solid");
			status.push_back(info.pal_name);
			status.push_back(info.colors_str);
			SetStatusCallback(status, &source);

			if(regen_pal)
			{
				// preprocess image only
				SpellGraphicItem gres;
				std::vector<ImgQuantize::Pixel> buffer;
				gres.Encode(source,buffer,true,info.name,
					&pal,info.gamma,info.chroma,info.hue,
					info.x_size,info.y_size,(wxImageResizeQuality)info.resampling);

				// remove transparents
				if(info.is_transparent)
					std::erase_if(buffer,[](ImgQuantize::Pixel &pix){ return(pix.isTransparent());});

				// make palette template
				auto pal_name = std::filesystem::path(info.name).stem().concat(".PAL").string();
				pal.Clear();
				if(info.regen_pal_preset == SpellGresInfo::RegenPalPreset::INFO_FS)
				{
					pal.InsertBlank(pal_name, 0, 192, info.colors_str);
				}
				int colors_count = pal.GetUsedCount();

				// generate palette
				auto colors = ImgQuantize::GenMedianCutPalette(buffer,colors_count);

				// try assign colors
				pal.AssignColors(colors);

				// generate palette name if not present
				pal.m_name = std::filesystem::path(info.name).stem().string();
				if(info.pal_name.empty())
					info.pal_name = std::filesystem::path(info.name).stem().concat(".palinfo").string();
			}

			if(info.save_pal)
			{
				// save palette chunks
				m_config.mutex->lock();

				// save meta data in case palette name was added
				info.SaveInfo();
				// save palette metadata
				if(!info.pal_name.empty())
				{
					auto palinfo_path = std::filesystem::path(m_config.target_dir).append(info.pal_name);
					pal.SaveInfo(palinfo_path);
				}
				// save palette chunks
				pal.SaveChunks(m_config.target_dir);

				m_config.mutex->unlock();
			}

			// define usable range of palette
			pal.ClearUserRange();
			pal.AddUserRangeStr(info.colors_str);

			// encode image
			int* shadow_color = NULL;
			if(info.isUnitsFSU())
				shadow_color = info.shadow_color;
			gres_list.push_back(std::make_unique<SpellGraphicItem>());
			auto &gres = gres_list.back();
			std::vector<ImgQuantize::Pixel> buffer;
			gres->Encode(source,buffer,false,info.name,
				&pal,info.gamma,info.chroma,info.hue,
				info.x_size,info.y_size,(wxImageResizeQuality)info.resampling,
				m_config.dither_randomize,info.alpha_threshold,shadow_color,0xFD,
				info.add_fake_hud_pixel, -1, info.fake_hud_pixel_y, info.fake_hud_pixel_color);

			// render overlay name string
#ifndef NO_SPELLDATA
			if(info.name_overlay_color > 0)
			{
				auto font = m_config.spell_data->font7;
				std::string name = std::filesystem::path(info.name).stem().string();
				auto &pixels = gres->pixels;
				font->Render(pixels.data(), pixels.data() + pixels.size(), gres->x_size, 0, 0, gres->x_size, gres->y_size,
					name, info.name_overlay_color, info.name_overlay_bg_color, SpellFont::FontShadow::BGCOLOR);
			}
#endif


			// just collect frames for animations
			if(info.isPNM() && frame_id < info.img_names.size() - 1)
				continue;

			// auto y-offset for trees?
			int y_offset = info.y_offset;
			if(info.is_tree_auto_y_offset)
				y_offset -= (gres->y_size - 26);

			// auto centering to given width?
			int x_offset = info.x_offset;
			if(info.center_width)
				x_offset += (info.center_width - gres->x_size)/2;

			// save to file
			auto save_path = std::filesystem::path(m_config.target_dir).append(info.name);
			if(info.isPNM())
			{
				// PNM animation: all frames encoded
				auto x_ofs = info.x_offset + m_config.x_offset;
				auto y_ofs = info.y_offset + m_config.y_offset;
				auto err = AnimPNM::Encode(save_path, gres_list, x_ofs, y_ofs);
				if(err)
				{
					m_config.mutex->lock();
					//if(!m_config.list->empty())
						m_config.failed_list->push_back(path.filename().string());
					m_config.mutex->unlock();
					continue;
				}

			}
			else if(info.isUnitsFSU())
			{
				// UNITS.FSU sprite
				auto x_ofs = info.x_offset + m_config.x_offset;
				auto y_ofs = info.y_offset + m_config.y_offset;
				std::string errstr;
				auto err = FSU_sprite::SaveSprite(save_path,gres->pixels,gres->x_size,x_ofs,y_ofs,0xFD,info.crop_x,&errstr);
				if(err)
				{
					m_config.mutex->lock();
					//if(!m_config.list->empty())
						m_config.failed_list->push_back(string_format("%s: %s", path.filename().string(), errstr));
					m_config.mutex->unlock();
					continue;
				}
			}
			else if(info.isDTA())
			{
				// sprite DTA sprites

				auto err = Sprite::SaveSprite(save_path, gres->pixels, gres->x_size, x_offset, y_offset, info.land_type);
				if(err)
				{
					m_config.mutex->lock();
					//if(!m_config.list->empty())
						m_config.failed_list->push_back(path.filename().string());
					m_config.mutex->unlock();
					continue;
				}
			}
			else
			{
				// general graphic resource
				if(gres->Export(save_path))
				{
					m_config.mutex->lock();
					//if(!m_config.list->empty())
						m_config.failed_list->push_back(path.filename().string());
					m_config.mutex->unlock();
					continue;
				}
			}

		}
	}

	// signalize we are done
	auto evt = new wxThreadEvent(wxEVT_THREAD,m_evt_handler_id);
	evt->SetInt(Event::DONE);
	m_evt_handler->QueueEvent(evt);

	return(0);
}

// status bar callback
void ProcTh::SetStatusCallback(std::vector<std::string>& info, wxBitmap *src)
{
	auto evt = new wxThreadEvent(wxEVT_THREAD,m_evt_handler_id);
	evt->SetInt(Event::STATUS);
	auto payload = new Status();
	payload->status = info;
	if(src)
		payload->src = *src;
	evt->SetPayload(payload);
	m_evt_handler->QueueEvent(evt);
}








//------------------------------------------------------------------------------------------------------------------------
// Graphic resource meta file loader
//------------------------------------------------------------------------------------------------------------------------
const std::map<int,std::string> SpellGresInfo::c_resampling = {
	{wxIMAGE_QUALITY_NEAREST,"Nearest"},
	{wxIMAGE_QUALITY_BILINEAR,"Bilinear"},
	{wxIMAGE_QUALITY_BICUBIC,"Bicubic"}
};
const std::map<int,std::string> SpellGresInfo::c_format_menu = {
	{(int)SpellGresInfo::Format::DTA,"Sprite DTA"},
	{(int)SpellGresInfo::Format::GFK,"Projectile GFK"},
	{(int)SpellGresInfo::Format::LZ,"LZ compressed"},
	{(int)SpellGresInfo::Format::FSU,"UNITS.FSU sprites"},
	{(int)SpellGresInfo::Format::PNM,"PNM animation"}
};
const std::map<SpellGresInfo::Format,std::string> SpellGresInfo::c_format = {
	{SpellGresInfo::Format::DTA,"DTA"},
	{SpellGresInfo::Format::GFK,"GFK"},
	{SpellGresInfo::Format::LZ,"LZ"},
	{SpellGresInfo::Format::FSU,"UNITS.FSU"},
	{SpellGresInfo::Format::PNM,"PNM"}
};
const std::map<int,std::string> SpellGresInfo::c_regen_palette_presets = {
	{(int)SpellGresInfo::RegenPalPreset::NONE,"None"},
	{(int)SpellGresInfo::RegenPalPreset::INFO_FS,"INFO.FS"}
};

SpellGresInfo::SpellGresInfo()
{
	Clear();
}

// clear metadata
void SpellGresInfo::Clear()
{
	path = "";
	info_name = "";
	name = "";
	raw_name = "";
	img_name = "";
	raw_img_name = "";
	pal_name = "";
	colors_str = "0-255";
	format = Format::DTA;
	x_size = 0;
	y_size = 0;
	x_offset = 0;
	y_offset = 0;
	center_width = 0;
	is_tree_auto_y_offset = false;
	is_transparent = false;
	shadow_color[0] = -1;
	shadow_color[1] = -1;
	shadow_color[2] = -1;
	gamma = 1.0;
	chroma = 0.0;
	hue = 0.0;
	alpha_threshold = 128;
	resampling = wxIMAGE_QUALITY_NEAREST;
	regen_pal = false;
	regen_pal_preset = RegenPalPreset::NONE;
	save_pal = false;
	name_overlay_color = 0;
	name_overlay_bg_color = 223;
	add_fake_hud_pixel = false;
	fake_hud_pixel_color = 128;
	fake_hud_pixel_y = 0;
	crop_x = false;

	m_last_error.clear();
}

// parse raw names to actual names
void SpellGresInfo::ParseNames()
{
	auto stem = path.stem();
	if(stem.has_extension())
		stem = stem.stem();
	name = strrep(raw_name,"*",stem.string());
	img_name = strrep(raw_img_name,"*",stem.string());
}

// is loaded?
bool SpellGresInfo::isLoaded()
{
	return(!path.empty() && !info_name.empty() && !name.empty() && !img_name.empty() /*&& !pal_name.empty()*/);
}

// try load metadata from info file
int SpellGresInfo::LoadInfo(std::filesystem::path path)
{
	Clear();
	m_last_error.clear();

	// try read meta file
	std::string infostr;
	if(loadstr(path, infostr))
	{
		m_last_error = string_format("Failed loading file \"%s\"!",path);
		return(1);
	}
	auto info = get_text_lines(infostr, true);

	this->path = path;
	info_name = std::filesystem::path(path).filename().string();
	std::string stem = path.stem().string();

	// resource file name
	raw_name = name = info_get_string(info,"name");
	if(name.empty())
	{
		Clear();
		m_last_error = string_format("Missing 'name' item in \"%s\"!",path);
		return(1);
	}
	name = strrep(name,"*",stem);

	// resource image name
	raw_img_name = img_name = info_get_string(info,"image");
	if(img_name.empty())
	{
		Clear();
		m_last_error = string_format("Missing 'image' item in \"%s\"!",path);
		return(1);
	}
	img_name = strrep(img_name,"*",stem);

	// palette name (palinfo)
	pal_name = info_get_string(info,"palette");
	/*if(pal_name.empty())
	{
		Clear();
		m_last_error = string_format("Missing 'palette' item in \"%s\"!",path);
		return(1);
	}*/

	// used colors list
	colors_str = info_get_string(info,"colors");
	if(colors_str.empty())
	{
		Clear();
		m_last_error = string_format("Missing 'colors' range item in \"%s\"!",path);
		return(1);
	}


	auto x_size_str = info_get_string(info,"xsize");
	auto y_size_str = info_get_string(info,"ysize");
	if(x_size_str.empty() || y_size_str.empty())
	{
		Clear();
		m_last_error = string_format("Missing 'xsize' or 'ysize' items in \"%s\"!",path);
		return(1);
	}
	x_size = std::atoi(x_size_str.c_str());
	y_size = std::atoi(y_size_str.c_str());
	is_transparent = std::atoi(info_get_string(info,"transparent").c_str());

	auto format_str = info_get_string(info,"format","");
	auto fmt_it = std::ranges::find_if(c_format,[format_str](const auto& pair) {return(iequals(pair.second,format_str));});
	if(fmt_it == c_format.end())
	{
		Clear();
		m_last_error = string_format("Unknown or missing 'format' item value '%s' in \"%s\"!",format_str,path);
		return(1);
	}
	format = fmt_it->first;

	auto x_offset_str = info_get_string(info,"xoffset");
	x_offset = std::atoi(x_offset_str.c_str());
	auto y_offset_str = info_get_string(info,"yoffset");
	y_offset = std::atoi(y_offset_str.c_str());

	// resampling mode
	auto res_str = info_get_string(info, "resampling","nearest");
	auto res_it = std::ranges::find_if(c_resampling,[res_str](const auto &pair){return(iequals(pair.second,res_str));});
	if(res_it == c_resampling.end())
	{
		Clear();
		m_last_error = string_format("Unknown or missing 'resampling' item value '%s' in \"%s\"!",res_str,path);
		return(1);
	}
	resampling = res_it->first;

	// preprocessing color corrections
	gamma = info_get_real(info,"gamma",1.0);
	chroma = info_get_real(info,"chroma",0.0);
	hue = info_get_real(info,"hue",0.0);

	// non-zero to enable image centering to given width
	center_width = info_get_int(info,"center_to_width",0);

	// enable automatic y-offset for trees (y_offset is then just extra relative offset to automatic value)
	is_tree_auto_y_offset = !!info_get_int(info,"tree_auto_y_offset",0);

	// sprite land type code
	auto landtype_str = info_get_string(info,"landtype");
	land_type = std::atoi(landtype_str.c_str());

	// alpha channel threshold
	alpha_threshold = info_get_int(info,"alpha_threshold",128);

	// auto regen palette on export?
	regen_pal = info_get_int(info,"regen_palette",0);

	// regen palette mode
	auto regen_pal_preset_str = info_get_string(info,"regen_palette_preset","none");
	auto regen_pal_preset_it = std::ranges::find_if(c_regen_palette_presets,[regen_pal_preset_str](const auto& pair) {return(iequals(pair.second,regen_pal_preset_str));});
	if(regen_pal_preset_it == c_regen_palette_presets.end())
	{
		Clear();
		m_last_error = string_format("Unknown or missing 'regen_palette_preset' item value '%s' in \"%s\"!",regen_pal_preset_str,path);
		return(1);
	}
	regen_pal_preset = (RegenPalPreset)regen_pal_preset_it->first;

	// auto save palettes on export?
	save_pal = info_get_int(info,"export_palette",0);

	auto shadow_color_str = info_get_string(info,"shadow_color");
	auto shadow_colors_list = get_text_lines(shadow_color_str,true,',');
	if(!shadow_color_str.empty() && shadow_colors_list.size() != 3)
	{
		Clear();
		m_last_error = string_format("Missing or invalid 'shadow_color' item value '%s' in \"%s\"!",shadow_color_str,path);
		return(1);
	}
	if(!shadow_color_str.empty())
		for(auto &colstr: shadow_colors_list)
			shadow_color[&colstr - shadow_colors_list.data()] = std::atoi(colstr.c_str());

	// try read image names (optional for PNM format)
	img_names = info_get_text_vector(info, "images");

	// overlay name generator color index (0 to disable)
	name_overlay_color = info_get_int(info, "name_overlay_color", 0);

	// fake HUD pixel parameters
	add_fake_hud_pixel = info_get_int(info, "fake_hud_pixel_enable",0);
	fake_hud_pixel_color = info_get_int(info, "fake_hud_pixel_color",128);
	fake_hud_pixel_y = info_get_int(info, "fake_hud_pixel_y",0);

	// crop x-axis left to valid bounds
	crop_x = info_get_int(info, "crop_x",0);

	return(0);
}

// try save metadata to info file
int SpellGresInfo::SaveInfo(std::filesystem::path path)
{
	if(path.empty())
		path = this->path;

	std::string info = "// Spellcross graphics resource meta data file (autogenerated by Spellcross Map Editor)\n";

	info += info_make_string("name",raw_name);
	info += info_make_string("image",raw_img_name);

	auto fmt_it = c_format.find(format);
	if(fmt_it == c_format.end())
		return(1);
	info += info_make_string("format",fmt_it->second);

	info += info_make_int("xsize",x_size);
	info += info_make_int("ysize",y_size);
	info += info_make_int("xoffset",x_offset);
	info += info_make_int("yoffset",y_offset);

	auto res_it = c_resampling.find(resampling);
	if(res_it == c_resampling.end())
		return(1);
	info += info_make_string("resampling",res_it->second);

	info += info_make_real("gamma",gamma);
	info += info_make_real("chroma",chroma);
	info += info_make_real("hue",hue);

	info += info_make_int("center_to_width",center_width);
	info += info_make_int("tree_auto_y_offset",!!is_tree_auto_y_offset);
	info += info_make_int("landtype",land_type);
	info += info_make_int("transparent",!!is_transparent);
	info += info_make_int("alpha_threshold",alpha_threshold);

	std::vector<int> sh_colors(std::begin(shadow_color),std::end(shadow_color));
	info += info_make_string("shadow_color",merge_vector(sh_colors,","));

	info += info_make_string("palette",pal_name);
	info += info_make_int("regen_palette",!!regen_pal);

	auto pal_preset_it = c_regen_palette_presets.find((int)regen_pal_preset);
	if(pal_preset_it == c_regen_palette_presets.end())
		return(1);
	info += info_make_string("regen_palette_preset",pal_preset_it->second);

	info += info_make_int("export_palette",save_pal);

	info += info_make_string("colors",colors_str);

	info += info_make_int("name_overlay_color",name_overlay_color);

	// fake HUD pixel parameters
	info += info_make_int("fake_hud_pixel_enable",add_fake_hud_pixel);
	info += info_make_int("fake_hud_pixel_color",fake_hud_pixel_color);
	info += info_make_int("fake_hud_pixel_y",fake_hud_pixel_y);

	// crop x-axis left to valid bounds
	info += info_make_int("crop_x",crop_x);

	if(!img_names.empty())
	{
		info += info_make_text_vector("images",img_names);
	}

	// try save
	return(savestr(path,info));
}
