///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 3.10.1-0-g8feb16b3)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "form_gr_encode.h"

#include "sprites.h"
#include "other.h"
#include "wx_other.h"
#include "LZ_spell.h"
#include "graphics.h"

#include <wx/rawbmp.h>
#include <wx/filedlg.h>
#include <wx/dirdlg.h>
#include <wx/msgdlg.h>

#include <filesystem>
#include <string>

///////////////////////////////////////////////////////////////////////////

FormGResEncoder::FormGResEncoder(wxWindow* parent,SpellData* spell_data,wxWindowID id,const wxString& title,const wxPoint& pos,const wxSize& size,long style) : wxFrame(parent,id,title,pos,size,style)
{
	m_spell_data = spell_data;

	// === AUTO GENERATED START ===	
	// <wxFormsBuilder> - Section auto-inserted from 'forms.cpp' class 'FormGResEncoder' on 2026-11-13 18:06:10
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	this->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_MENU ) );
	
	m_menubar12 = new wxMenuBar( 0 );
	mmFile = new wxMenu();
	wxMenuItem* mmOpen;
	mmOpen = new wxMenuItem( mmFile, wxID_MM_OPEN, wxString( wxT("Open resource") ) + wxT('\t') + wxT("Ctrl+O"), wxEmptyString, wxITEM_NORMAL );
	mmFile->Append( mmOpen );
	
	wxMenuItem* mmOpenBatch;
	mmOpenBatch = new wxMenuItem( mmFile, wxID_MM_OPEN_BATCH, wxString( wxT("Load batch") ) + wxT('\t') + wxT("Ctrl+B"), wxEmptyString, wxITEM_NORMAL );
	mmFile->Append( mmOpenBatch );
	
	wxMenuItem* mmSave;
	mmSave = new wxMenuItem( mmFile, wxID_MM_SAVE, wxString( wxT("Save resource") ) + wxT('\t') + wxT("Ctrl+S"), wxEmptyString, wxITEM_NORMAL );
	mmFile->Append( mmSave );
	
	wxMenuItem* mmExportAll;
	mmExportAll = new wxMenuItem( mmFile, wxID_MM_SAVE_ALL, wxString( wxT("Save All Resource") ) + wxT('\t') + wxT("Ctrl+Shift+S"), wxEmptyString, wxITEM_NORMAL );
	mmFile->Append( mmExportAll );
	
	wxMenuItem* mmSavePal;
	mmSavePal = new wxMenuItem( mmFile, wxID_MM_SAVE_PAL, wxString( wxT("Save palette") ) + wxT('\t') + wxT("Ctrl+P"), wxEmptyString, wxITEM_NORMAL );
	mmFile->Append( mmSavePal );
	
	mmFile->AppendSeparator();
	
	wxMenuItem* mmExit;
	mmExit = new wxMenuItem( mmFile, wxID_MM_EXIT, wxString( wxT("Exit") ) + wxT('\t') + wxT("ESC"), wxEmptyString, wxITEM_NORMAL );
	mmFile->Append( mmExit );
	
	m_menubar12->Append( mmFile, wxT("File") );
	
	mmView = new wxMenu();
	mmViewFrame = new wxMenuItem( mmView, wxID_MM_VIEW_FRAME, wxString( wxT("View image frame") ) + wxT('\t') + wxT("Alt+F"), wxEmptyString, wxITEM_CHECK );
	mmView->Append( mmViewFrame );
	mmViewFrame->Check( true );
	
	mmViewRef = new wxMenuItem( mmView, wxID_MM_VIEW_REF, wxString( wxT("View references") ) + wxT('\t') + wxT("Alt+R"), wxEmptyString, wxITEM_CHECK );
	mmView->Append( mmViewRef );
	mmViewRef->Check( true );
	
	m_menubar12->Append( mmView, wxT("View") );
	
	this->SetMenuBar( m_menubar12 );
	
	sbar = this->CreateStatusBar( 1, wxSTB_SIZEGRIP, wxID_SBAR );
	wxBoxSizer* bSizer98;
	bSizer98 = new wxBoxSizer( wxVERTICAL );
	
	wxBoxSizer* bSizer101;
	bSizer101 = new wxBoxSizer( wxHORIZONTAL );
	
	wxBoxSizer* bSizer104;
	bSizer104 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText103 = new wxStaticText( this, wxID_ANY, wxT("Others resources:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText103->Wrap( -1 );
	bSizer104->Add( m_staticText103, 0, wxLEFT|wxTOP, 5 );
	
	lboxList = new wxListBox( this, wxID_LB_LIST, wxDefaultPosition, wxDefaultSize, 0, NULL, 0|wxVSCROLL );
	lboxList->SetMinSize( wxSize( 150,-1 ) );
	
	bSizer104->Add( lboxList, 1, wxBOTTOM|wxEXPAND|wxLEFT|wxRIGHT, 5 );
	
	
	bSizer101->Add( bSizer104, 0, wxEXPAND, 5 );
	
	m_staticline37 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_VERTICAL );
	bSizer101->Add( m_staticline37, 0, wxEXPAND, 5 );
	
	wxBoxSizer* bSizer99;
	bSizer99 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText99 = new wxStaticText( this, wxID_ANY, wxT("Source:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText99->Wrap( -1 );
	bSizer99->Add( m_staticText99, 0, wxLEFT|wxTOP, 5 );
	
	canvasSrc = new wxPanel( this, wxID_CANVAS_SRC, wxDefaultPosition, wxDefaultSize, wxFULL_REPAINT_ON_RESIZE|wxTAB_TRAVERSAL );
	bSizer99->Add( canvasSrc, 1, wxBOTTOM|wxEXPAND|wxLEFT|wxRIGHT, 5 );
	
	
	bSizer101->Add( bSizer99, 1, wxEXPAND, 5 );
	
	m_staticline33 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_VERTICAL );
	bSizer101->Add( m_staticline33, 0, wxEXPAND, 5 );
	
	wxBoxSizer* bSizer100;
	bSizer100 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText100 = new wxStaticText( this, wxID_ANY, wxT("Output:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText100->Wrap( -1 );
	bSizer100->Add( m_staticText100, 0, wxLEFT|wxTOP, 5 );
	
	canvasRes = new wxPanel( this, wxID_CANVAS_RES, wxDefaultPosition, wxDefaultSize, wxFULL_REPAINT_ON_RESIZE|wxTAB_TRAVERSAL );
	bSizer100->Add( canvasRes, 1, wxBOTTOM|wxEXPAND|wxLEFT|wxRIGHT, 5 );
	
	
	bSizer101->Add( bSizer100, 1, wxEXPAND, 5 );
	
	
	bSizer98->Add( bSizer101, 1, wxEXPAND, 5 );
	
	m_staticline34 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer98->Add( m_staticline34, 0, wxBOTTOM|wxEXPAND, 5 );
	
	m_staticText102 = new wxStaticText( this, wxID_ANY, wxT("Palette:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText102->Wrap( -1 );
	bSizer98->Add( m_staticText102, 0, wxLEFT, 5 );
	
	palette = new wxPanel( this, wxID_PALETTE, wxDefaultPosition, wxSize( -1,-1 ), wxFULL_REPAINT_ON_RESIZE|wxTAB_TRAVERSAL );
	palette->SetMaxSize( wxSize( -1,50 ) );
	
	bSizer98->Add( palette, 1, wxEXPAND | wxALL, 5 );
	
	m_staticline36 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer98->Add( m_staticline36, 0, wxEXPAND | wxALL, 5 );
	
	wxBoxSizer* bSizer102;
	bSizer102 = new wxBoxSizer( wxHORIZONTAL );
	
	wxBoxSizer* bSizer103;
	bSizer103 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText101 = new wxStaticText( this, wxID_ANY, wxT("Min color distance for dithering:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText101->Wrap( -1 );
	bSizer103->Add( m_staticText101, 0, wxLEFT, 5 );
	
	slideMinDither = new wxSlider( this, wxID_SLIDE_MIN_DITHER, 50, 0, 100, wxDefaultPosition, wxDefaultSize, wxSL_AUTOTICKS|wxSL_HORIZONTAL|wxSL_LABELS );
	slideMinDither->SetMinSize( wxSize( 200,-1 ) );
	
	bSizer103->Add( slideMinDither, 1, wxALL|wxEXPAND, 5 );
	
	
	bSizer102->Add( bSizer103, 0, wxEXPAND, 5 );
	
	m_staticline35 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_VERTICAL );
	bSizer102->Add( m_staticline35, 0, wxEXPAND|wxLEFT|wxRIGHT, 5 );
	
	wxBoxSizer* bSizer114;
	bSizer114 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText115 = new wxStaticText( this, wxID_ANY, wxT("Extra x-offset:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText115->Wrap( -1 );
	bSizer114->Add( m_staticText115, 0, wxRIGHT|wxLEFT, 5 );
	
	spinExtraXoffset = new wxSpinCtrl( this, wxID_SPIN_EX_OFS, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, -200, 200, 0 );
	spinExtraXoffset->SetMinSize( wxSize( 100,-1 ) );
	
	bSizer114->Add( spinExtraXoffset, 0, wxBOTTOM|wxRIGHT|wxLEFT, 5 );
	
	m_staticText116 = new wxStaticText( this, wxID_ANY, wxT("Extra y-offset:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText116->Wrap( -1 );
	bSizer114->Add( m_staticText116, 0, wxRIGHT|wxLEFT, 5 );
	
	spinExtraYoffset = new wxSpinCtrl( this, wxID_SPIN_EY_OFS, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, -200, 200, 0 );
	spinExtraYoffset->SetMinSize( wxSize( 100,-1 ) );
	
	bSizer114->Add( spinExtraYoffset, 0, wxBOTTOM|wxRIGHT|wxLEFT, 5 );
	
	
	bSizer102->Add( bSizer114, 0, wxEXPAND, 5 );
	
	m_staticline42 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_VERTICAL );
	bSizer102->Add( m_staticline42, 0, wxEXPAND | wxALL, 5 );
	
	wxBoxSizer* bSizer128;
	bSizer128 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText136 = new wxStaticText( this, wxID_ANY, wxT("Resource meta data (pop-up menu):"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText136->Wrap( -1 );
	bSizer128->Add( m_staticText136, 0, wxRIGHT|wxLEFT, 5 );
	
	wxBoxSizer* bSizer163;
	bSizer163 = new wxBoxSizer( wxHORIZONTAL );
	
	pgProperties1 = new wxPropertyGrid(this, wxID_PG_PROPS1, wxDefaultPosition, wxDefaultSize, wxPG_DEFAULT_STYLE);
	bSizer163->Add( pgProperties1, 1, wxEXPAND|wxBOTTOM|wxRIGHT|wxLEFT, 5 );
	
	pgProperties2 = new wxPropertyGrid(this, wxID_PG_PROPS2, wxDefaultPosition, wxDefaultSize, wxPG_DEFAULT_STYLE);
	bSizer163->Add( pgProperties2, 1, wxBOTTOM|wxRIGHT, 5 );
	
	
	bSizer128->Add( bSizer163, 1, wxEXPAND, 5 );
	
	
	bSizer102->Add( bSizer128, 1, wxEXPAND, 5 );
	
	btnRegen = new wxButton( this, wxID_BTN_REGEN, wxT("Regenerate"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer102->Add( btnRegen, 0, wxALL|wxEXPAND, 5 );
	
	btnRegenPalette = new wxButton( this, wxID_BTN_REGEN_PAL, wxT("Regenerate\nPalette"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer102->Add( btnRegenPalette, 0, wxALL|wxEXPAND, 5 );
	
	
	bSizer98->Add( bSizer102, 0, wxEXPAND, 5 );
	
	
	this->SetSizer( bSizer98 );
	this->Layout();
	
	this->Centre( wxBOTH );
	

	// </wxFormsBuilder> - Section auto-inserted from 'forms.cpp' class 'FormGResEncoder' on 2026-11-13 18:06:10
	// === AUTO GENERATED END ===
	m_thread_active = 0;

	// set icon
	wxIcon appIcon;
	appIcon.LoadFile("IDI_ICON2",wxBITMAP_TYPE_ICO_RESOURCE);
	if(appIcon.IsOk())
		SetIcon(appIcon);

	AssignSVGresourceToMenu(mmOpen, "IDR_OPEN3");
	AssignSVGresourceToMenu(mmOpenBatch,"IDR_OPEN3");
	AssignSVGresourceToMenu(mmSave,"IDR_SAVE");
	AssignSVGresourceToMenu(mmSavePal,"IDR_SAVE");
	AssignSVGresourceToMenu(mmExportAll,"IDR_SAVE_ALL");
	AssignSVGresourceToMenu(mmExit,"IDR_CLOSE");
	
		
	Bind(wxEVT_CLOSE_WINDOW, &FormGResEncoder::OnClose, this, this->m_windowId);
	Bind(wxEVT_MENU,&FormGResEncoder::OnCloseClick,this,wxID_MM_EXIT);
	Bind(wxEVT_MENU,&FormGResEncoder::OnOpenClick,this,wxID_MM_OPEN);
	Bind(wxEVT_MENU,&FormGResEncoder::OnOpenBatchClick,this,wxID_MM_OPEN_BATCH);
	Bind(wxEVT_MENU,&FormGResEncoder::OnSaveClick,this,wxID_MM_SAVE);
	Bind(wxEVT_MENU,&FormGResEncoder::OnSaveAllClick,this,wxID_MM_SAVE_ALL);
	Bind(wxEVT_MENU,&FormGResEncoder::OnSavePalClick,this,wxID_MM_SAVE_PAL);

	Bind(wxEVT_MENU,&FormGResEncoder::OnViewClick,this,wxID_MM_VIEW_FRAME);
	Bind(wxEVT_MENU,&FormGResEncoder::OnViewClick,this,wxID_MM_VIEW_REF);
	
	
	Bind(wxEVT_COMMAND_BUTTON_CLICKED,&FormGResEncoder::OnRegenClick,this,wxID_BTN_REGEN);
	Bind(wxEVT_COMMAND_BUTTON_CLICKED,&FormGResEncoder::OnRegenPaletteClick,this,wxID_BTN_REGEN_PAL);
	Bind(wxEVT_COMMAND_SLIDER_UPDATED,&FormGResEncoder::OnRegenClick,this,wxID_SLIDE_MIN_DITHER);
	Bind(wxEVT_COMMAND_LISTBOX_SELECTED,&FormGResEncoder::OnSelectClick,this,wxID_LB_LIST);
	Bind(wxEVT_PG_CHANGED,&FormGResEncoder::OnPropChange,this,wxID_PG_PROPS1);
	Bind(wxEVT_PG_CHANGED,&FormGResEncoder::OnPropChange,this,wxID_PG_PROPS2);

	Bind(wxEVT_THREAD,&FormGResEncoder::OnThreadEvent,this,wxID_PROC_THREAD);

	pgProperties1->Bind(wxEVT_PG_RIGHT_CLICK,&FormGResEncoder::OnPropPopupClick,this);
	pgProperties2->Bind(wxEVT_PG_RIGHT_CLICK,&FormGResEncoder::OnPropPopupClick,this);

	
	// canvas stuff:	
	canvasSrc->SetDoubleBuffered(true);
	canvasSrc->Bind(wxEVT_PAINT,&FormGResEncoder::OnPaintSource,this,wxID_CANVAS_SRC);
	canvasRes->SetDoubleBuffered(true);
	canvasRes->Bind(wxEVT_PAINT,&FormGResEncoder::OnPaintResult,this,wxID_CANVAS_RES);
	palette->SetDoubleBuffered(true);
	palette->Bind(wxEVT_PAINT,&FormGResEncoder::OnPaintPalette,this,wxID_PALETTE);
		

	const int ss_w[] = {150,150,150,100,150,-1};
	sbar->SetFieldsCount(6,ss_w);
	
}

FormGResEncoder::~FormGResEncoder()
{
}

void FormGResEncoder::OnClose(wxCloseEvent& ev)
{
	wxPostEvent(GetParent(), ev);
	ev.Skip();
	Destroy();
}

// close form
void FormGResEncoder::OnCloseClick(wxCommandEvent& event)
{
	Close();
}




// mod builder event
void FormGResEncoder::OnThreadEvent(wxThreadEvent& event)
{
	auto what = event.GetInt();
	if(what == ProcTh::Event::DONE)
	{
		// processing done		
		m_thread_active--;
		if(!m_thread_active)
		{
			std::string msg = "Encoding done!";
			if(!m_task_failed_list.empty())
			{
				msg += " Encoding of following resources failed:\n";
				for(auto &item: m_task_failed_list)
					msg += string_format(" %s\n",item.c_str());
			}
			wxMessageBox(msg, "Encoding graphics resources");

			// refresh selection
			wxCommandEvent evt;
			OnSelectClick(evt);
		}
	}
	else if(what == ProcTh::Event::STATUS)
	{
		// status bar		
		auto *data = event.GetPayload<ProcTh::Status*>();
		if(!data)
			return;
		for(auto k = 0; k < data->status.size(); k++)
			sbar->SetStatusText(data->status.at(k), k);

		if(data->src.IsOk())
		{
			m_source_mutex.lock();
			m_source = data->src;
			m_source_mutex.unlock();
		}
		canvasSrc->Refresh();

		delete data;
	}

}



// load new resource
int FormGResEncoder::LoadResource(std::filesystem::path path,int frame_id)
{
	m_last_error.clear();
	m_source = wxBitmap();
	pgProperties1->Clear();
	pgProperties2->Clear();
	m_pal.Clear();
	m_gres.Clear();
	m_info.Clear();
	
	
	// try read meta file
	if(m_info.LoadInfo(path))
	{
		m_last_error = m_info.m_last_error;
		return(1);
	}

	// try load palette
	auto pal_path = std::filesystem::path(path).parent_path().append(m_info.pal_name);
	if(!m_info.pal_name.empty() && m_pal.LoadInfo(pal_path))
	{
		m_last_error = string_format("Failed loading palette \"%s\"!",pal_path);
		m_info.Clear();
		return(1);
	}
	
	// mark used palette colors
	m_pal.ClearUserRange();
	m_pal.AddUserRangeStr(m_info.colors_str);

	// pick frame of animation?
	bool is_pnm = m_info.isPNM();
	if(is_pnm && (frame_id < 0 || frame_id >= m_info.img_names.size()))
	{
		m_last_error = string_format("Requested frame index %d outside valid range 0 to %d!",frame_id,m_info.img_names.size()-1);
		m_info.Clear();
		return(1);
	}
	auto img_name = m_info.img_name;
	if(is_pnm && frame_id >= 0)
		img_name = m_info.img_names[frame_id];

	// try read image file
	auto image_path = std::filesystem::path(path).parent_path().append(img_name).wstring();
	if(!m_source.LoadFile(image_path,wxBITMAP_TYPE_PNG))
	{
		m_last_error = string_format("Loading image \"%s\" failed!",image_path);
		m_info.Clear();
		return(1);
	}
	SetStatusText(m_info.info_name,0);
	SetStatusText(m_info.name,1);
	SetStatusText(string_format("size = %d x %d",m_source.GetWidth(),m_source.GetHeight()),2);
	SetStatusText((m_info.is_transparent)?"transparent":"solid",3);
	SetStatusText(m_info.pal_name,4);
	SetStatusText(m_info.colors_str,5);

	pgProperties1->Freeze();
	pgProperties1->Clear();
	pgProperties2->Freeze();
	pgProperties2->Clear();
	
	pgProperties1->Append(new wxStringPropertyExt(wxT("Resource name"),wxT("name"),&m_info.raw_name));
	pgProperties1->Append(new wxStringPropertyExt(wxT("Image name"),wxT("image"),&m_info.raw_img_name));
	pgProperties1->Append(new wxStringPropertyExt(wxT("Palette name"),wxT(""),&m_info.pal_name));
	pgProperties1->Append(new wxEnumPropertyExt(wxT("Format"),wxT(""),MapToPGenumChoices(SpellGresInfo::c_format_menu),(int*)&m_info.format));
	pgProperties1->Append(new wxBoolPropertyExt(wxT("Transparent"),wxT(""),&m_info.is_transparent));
	pgProperties1->Append(new wxIntPropertyExt(wxT("x-size"),wxT(""),&m_info.x_size,-1));
	pgProperties1->Append(new wxIntPropertyExt(wxT("y-size"),wxT(""),&m_info.y_size,-1));
	pgProperties1->Append(new wxIntPropertyExt(wxT("x-offset"),wxT(""),&m_info.x_offset));
	pgProperties1->Append(new wxIntPropertyExt(wxT("y-offset"),wxT(""),&m_info.y_offset));
	pgProperties1->Append(new wxEnumPropertyExt(wxT("Resampling mode"),wxT(""),MapToPGenumChoices(SpellGresInfo::c_resampling),&m_info.resampling));
	pgProperties1->Append(new wxIntPropertyExt(wxT("Centering width"),wxT(""),&m_info.center_width,-1));
	pgProperties1->Append(new wxBoolPropertyExt(wxT("Auto y-offset for tree"),wxT(""),&m_info.is_tree_auto_y_offset));
	pgProperties1->Append(new wxBoolPropertyExt(wxT("Crop left x-axis pixels (FSU only)"),wxT(""),&m_info.crop_x));

	pgProperties2->Append(new wxRealPropertyExt(wxT("Gamma correction"),wxT("gamma"),&m_info.gamma,2,0.1,3.0));
	pgProperties2->Append(new wxRealPropertyExt(wxT("Color chroma"),wxT("chroma"),&m_info.chroma,2,-1.0,1.0));
	pgProperties2->Append(new wxRealPropertyExt(wxT("Color hue"),wxT("hue"),&m_info.hue,2,-1.0,1.0));
	pgProperties2->Append(new wxIntPropertyExt(wxT("Alpha threshold"),wxT("alpha"),&m_info.alpha_threshold,0,255));	
	pgProperties2->Append(new wxIntPropertyExt(wxT("Land type"),wxT(""),&m_info.land_type,0,13));
	pgProperties2->Append(new wxBoolPropertyExt(wxT("Regenerate palette"),wxT(""),&m_info.regen_pal));
	pgProperties2->Append(new wxEnumPropertyExt(wxT("Regenerate palette preset"),wxT(""),MapToPGenumChoices(SpellGresInfo::c_regen_palette_presets),(int*)&m_info.regen_pal_preset));
	pgProperties2->Append(new wxBoolPropertyExt(wxT("Export palettes"),wxT(""),&m_info.save_pal));
	pgProperties2->Append(new wxStringPropertyExt(wxT("Colors range"),wxT("colors"),&m_info.colors_str));	
	pgProperties2->Append(new wxIntPropertyExt(wxT("Overlay name color (0: off)"),wxT(""),&m_info.name_overlay_color,0,255));
	pgProperties2->Append(new wxBoolPropertyExt(wxT("Enable fake HUD pixel"),wxT(""),&m_info.add_fake_hud_pixel));
	pgProperties2->Append(new wxIntPropertyExt(wxT("Fake HUD pixel color index"),wxT(""),&m_info.fake_hud_pixel_color,0,255));
	pgProperties2->Append(new wxIntPropertyExt(wxT("Fake HUD pixel color y-offset"),wxT(""),&m_info.fake_hud_pixel_y,0));

	pgProperties1->Thaw();
	pgProperties1->FitColumns();
	setPGsize(pgProperties1,13);
	pgProperties1->GetParent()->Layout();
	pgProperties2->Thaw();
	pgProperties2->FitColumns();
	setPGsize(pgProperties2,13);
	pgProperties2->GetParent()->Layout();
	

	return(0);
}

// edit resource properties
void FormGResEncoder::OnPropChange(wxPropertyGridEvent& event)
{
	auto pgrid = (wxPropertyGrid*)event.GetEventObject();
	if(!pgrid)
		return;

	auto prop = event.GetProperty();
	auto obj = (wxPGobj*)prop->GetClientObject();
	if(obj)
	{
		// update
		obj->Update();

		// try save changes
		m_info.SaveInfo();

		wxCommandEvent evt;
		OnRegenClick(evt);
	}
}

// property popup menu
void FormGResEncoder::OnPropPopupClick(wxPropertyGridEvent& event)
{
	auto prop = event.GetProperty();
	if(!prop)
		return;
	
	wxMenu menu;
	menu.Append((int)POPUP_ACTIONS::COPY_PROP,string_format("Copy property \"%s\" to all resources",prop->GetLabel().ToStdString()));
	menu.Append((int)POPUP_ACTIONS::COPY_ALL,"Copy all properties to all resources");
	menu.AppendSeparator();
	menu.Append((int)POPUP_ACTIONS::COPY_COLOR_CORR,string_format("Copy color correction properties to all resources",prop->GetLabel().ToStdString()));
	menu.Append((int)POPUP_ACTIONS::DEFAULT_COLOR_CORR,string_format("Reset color corrections",prop->GetLabel().ToStdString()));
	
	wxMenu *menu_x_ofs = new wxMenu();
	menu_x_ofs->Append((int)POPUP_ACTIONS::RAND_OFS_X3,string_format("3 pixels"));
	menu_x_ofs->Append((int)POPUP_ACTIONS::RAND_OFS_X5,string_format("5 pixels"));
	menu_x_ofs->Append((int)POPUP_ACTIONS::RAND_OFS_X7,string_format("7 pixels"));
	menu_x_ofs->SetClientData(prop);
	menu.AppendSubMenu(menu_x_ofs,"Randomize all resource x-offset");
	wxMenu* menu_y_ofs = new wxMenu();
	menu_y_ofs->Append((int)POPUP_ACTIONS::RAND_OFS_Y3,string_format("3 pixels"));
	menu_y_ofs->Append((int)POPUP_ACTIONS::RAND_OFS_Y5,string_format("5 pixels"));
	menu_y_ofs->Append((int)POPUP_ACTIONS::RAND_OFS_Y7,string_format("7 pixels"));
	menu_y_ofs->SetClientData(prop);
	menu.AppendSubMenu(menu_y_ofs,"Randomize all resource y-offset");

	if(prop->GetName().CmpNoCase("colors") == 0)
	{
		menu.AppendSeparator();
		menu.Append((int)POPUP_ACTIONS::COLOR_INFO,"Set for INFO.FS graphics");
		menu.Append((int)POPUP_ACTIONS::COLOR_UNITS,"Set for UNITS.FSU graphics");
		menu.Append((int)POPUP_ACTIONS::COLOR_TERR,"Set for terrain sprites");
		menu.Append((int)POPUP_ACTIONS::COLOR_TERR_CYCLE,"Set for terrain sprites witch CYCLE.PAL");
	}


	menu.SetClientData(prop);
	
	//this->Bind(wxEVT_MENU,&FormGResEncoder::OnRulesPopup,this,(int)POPUP_ACTIONS::COPY_PROP,(int)POPUP_ACTIONS::RAND_OFS_Y7);
	//menu_x_ofs->Connect(wxEVT_COMMAND_MENU_SELECTED,wxCommandEventHandler(FormGResEncoder::OnRulesPopup),NULL,this);
	menu.Connect(wxEVT_COMMAND_MENU_SELECTED,wxCommandEventHandler(FormGResEncoder::OnRulesPopup),NULL,this);
	PopupMenu(&menu);
}
void FormGResEncoder::OnRulesPopup(wxCommandEvent& event)
{
	auto menu = (wxMenu*)event.GetEventObject();
	if(!menu)
		return;
	auto prop = (wxPGProperty*)menu->GetClientData();
	if(!prop)
		return;
	auto obj = (wxPGobj*)prop->GetClientObject();
	if(!obj)
		return;
	
	auto menu_id = (POPUP_ACTIONS)event.GetId();
	if(menu_id == POPUP_ACTIONS::COLOR_INFO)
	{
		prop->SetValue("0-191");
		obj->Update();
		m_info.SaveInfo();
	}
	else if(menu_id == POPUP_ACTIONS::COLOR_UNITS)
	{
		prop->SetValue("128-223");
		obj->Update();
		m_info.SaveInfo();
	}
	else if(menu_id == POPUP_ACTIONS::COLOR_TERR)
	{
		prop->SetValue("0-223");
		obj->Update();
		m_info.SaveInfo();
	}
	else if(menu_id == POPUP_ACTIONS::COLOR_TERR_CYCLE)
	{
		prop->SetValue("0-223, 240-249");
		obj->Update();
		m_info.SaveInfo();
	}
	else if(menu_id == POPUP_ACTIONS::COPY_PROP)
	{
		// for each listed resource:
		auto sel_id = lboxList->GetSelection();
		for(int k = 0; k < lboxList->GetCount(); k++)
		{
			auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(k));
			if(!data)
				continue;
			auto info_path = std::filesystem::path(data->GetData().ToStdWstring());

			// try load resource info
			if(m_info.LoadInfo(info_path))
				continue;
			
			// update property
			obj->Update();

			// try save changes
			m_info.SaveInfo();
		}
		// reload original resource:
		if(sel_id >= 0)
		{
			auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(sel_id));
			if(!data)
				return;
			auto info_path = std::filesystem::path(data->GetData().ToStdWstring());
			if(m_info.LoadInfo(info_path))
				return;
		}
	}
	else if(menu_id == POPUP_ACTIONS::COPY_ALL || menu_id == POPUP_ACTIONS::COPY_COLOR_CORR)
	{		
		bool is_color_corr = menu_id == POPUP_ACTIONS::COPY_COLOR_CORR;

		// for each listed resource:
		auto sel_id = lboxList->GetSelection();
		for(int k = 0; k < lboxList->GetCount(); k++)
		{
			auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(k));
			if(!data)
				continue;
			auto info_path = std::filesystem::path(data->GetData().ToStdWstring());

			// try load resource info
			if(m_info.LoadInfo(info_path))
				continue;

			// update all properties
			for(wxPropertyGridIterator it = pgProperties1->GetIterator(); !it.AtEnd(); ++it)
			{
				wxPGProperty *prop = *it;
				if(!prop)
					continue;
				auto obj = (wxPGobj*)prop->GetClientObject();
				if(!obj)
					continue;
				if(prop->GetName().CmpNoCase("name") == 0 || prop->GetName().CmpNoCase("image") == 0)
					continue;
				if(is_color_corr && !(!prop->GetName().CmpNoCase("gamma") || !prop->GetName().CmpNoCase("chroma") || !prop->GetName().CmpNoCase("hue") || !prop->GetName().CmpNoCase("alpha")))
					continue;
				obj->Update();
			}
			for(wxPropertyGridIterator it = pgProperties2->GetIterator(); !it.AtEnd(); ++it)
			{
				wxPGProperty *prop = *it;
				if(!prop)
					continue;
				auto obj = (wxPGobj*)prop->GetClientObject();
				if(!obj)
					continue;
				if(prop->GetName().CmpNoCase("name") == 0 || prop->GetName().CmpNoCase("image") == 0)
					continue;
				if(is_color_corr && !(!prop->GetName().CmpNoCase("gamma") || !prop->GetName().CmpNoCase("chroma") || !prop->GetName().CmpNoCase("hue") || !prop->GetName().CmpNoCase("alpha")))
					continue;
				obj->Update();
			}
			
			// try save changes
			m_info.SaveInfo();
		}
		// reload original resource:
		if(sel_id >= 0)
		{
			auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(sel_id));
			if(!data)
				return;
			auto info_path = std::filesystem::path(data->GetData().ToStdWstring());
			if(m_info.LoadInfo(info_path))
				return;
		}
	}
	else if(menu_id == POPUP_ACTIONS::DEFAULT_COLOR_CORR)
	{
		m_info.gamma = 1.0;
		m_info.chroma = 0.0;
		m_info.hue = 0.0;
		m_info.alpha_threshold = 128;
		m_info.SaveInfo();
		LoadResource(m_info.path);
	}
	else if(menu_id == POPUP_ACTIONS::RAND_OFS_X3 || menu_id == POPUP_ACTIONS::RAND_OFS_X5 || menu_id == POPUP_ACTIONS::RAND_OFS_X7 ||
		menu_id == POPUP_ACTIONS::RAND_OFS_Y3 || menu_id == POPUP_ACTIONS::RAND_OFS_Y5 || menu_id == POPUP_ACTIONS::RAND_OFS_Y7)
	{
		bool is_y_ofs = menu_id == POPUP_ACTIONS::RAND_OFS_Y3 || menu_id == POPUP_ACTIONS::RAND_OFS_Y5 || menu_id == POPUP_ACTIONS::RAND_OFS_Y7;
		int ofs_mag = 0;
		if(menu_id == POPUP_ACTIONS::RAND_OFS_Y3 || menu_id == POPUP_ACTIONS::RAND_OFS_X3)
			ofs_mag = 3;
		else if(menu_id == POPUP_ACTIONS::RAND_OFS_Y5 || menu_id == POPUP_ACTIONS::RAND_OFS_X5)
			ofs_mag = 5;
		else if(menu_id == POPUP_ACTIONS::RAND_OFS_Y7 || menu_id == POPUP_ACTIONS::RAND_OFS_X7)
			ofs_mag = 7;

		srand_init();

		// for each listed resource:
		auto sel_id = lboxList->GetSelection();
		for(int k = 0; k < lboxList->GetCount(); k++)
		{
			auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(k));
			if(!data)
				continue;
			auto info_path = std::filesystem::path(data->GetData().ToStdWstring());

			// try load resource info
			if(m_info.LoadInfo(info_path))
				continue;

			// randomize offset
			int ofs = std::rand() % (2*ofs_mag + 1) - ofs_mag;
			if(is_y_ofs)
				m_info.y_offset = ofs;
			else
				m_info.x_offset = ofs;

			// try save changes
			m_info.SaveInfo();
		}
		// reload original resource:
		if(sel_id >= 0)
		{
			auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(sel_id));
			if(!data)
				return;
			auto info_path = std::filesystem::path(data->GetData().ToStdWstring());
			if(m_info.LoadInfo(info_path))
				return;
		}
	}
}

// open glyph resource
void FormGResEncoder::OnOpenClick(wxCommandEvent& event)
{
	if(m_thread_active)
	{
		wxMessageBox("Encoding resources seems to be still in progress!","Encode resources");
		return;
	}

	// cleanup
	m_source = wxBitmap();
	m_pal.Clear();
	m_gres.Clear();
	m_info.Clear();
	lboxList->Clear();
	pgProperties1->Clear();
	pgProperties2->Clear();

	// force redraw when done
	canvasSrc->Refresh();
	canvasRes->Refresh();
	palette->Refresh();

	// show open dialog
	wxFileDialog openFileDialog(this,"Open glyph resource",m_spell_data->export_path,L"","Graphic resource file (*.png)|*.png|Graphic resource meta file (*.info)|*.info",
		wxFD_OPEN|wxFD_FILE_MUST_EXIST);
	if(openFileDialog.ShowModal() == wxID_CANCEL)
		return;
	wstring dir = openFileDialog.GetDirectory().ToStdWstring();
	m_spell_data->export_path = dir;
	wstring path = wstring(openFileDialog.GetPath().ToStdWstring());	
	std::string ext = std::filesystem::path(path).extension().string();	
	if(iequals(ext,".info"))
	{
		// is info meta file
	}
	else if(iequals(ext,".png"))
	{
		// is image file, look for info meta file
		auto png_name = std::filesystem::path(path).filename().string();
		auto info_name = std::filesystem::path(path).stem().concat(".info").wstring();
		path = std::filesystem::path(dir).append(info_name).wstring();
		if(!std::filesystem::exists(path))
		{
			wxMessageDialog msg(NULL,string_format("Cannot find matching graphic resource meta file:\n%s",path),"Open glyph resource",wxOK| wxICON_EXCLAMATION);
			msg.ShowModal();
			return;
		}
		SpellGresInfo info;
		if(info.LoadInfo(path))
		{
			wxMessageDialog msg(NULL,string_format("Failed loading graphic resource metadata:\n%s",info.m_last_error),"Open glyph resource",wxOK| wxICON_EXCLAMATION);
			msg.ShowModal();
			return;
		}
		if(info.img_name.compare(png_name) != 0)			
		{
			wxMessageDialog msg(NULL,string_format("Cannot find matching graphic resource meta file:\n%s",path),"Open glyph resource",wxOK| wxICON_EXCLAMATION);
			msg.ShowModal();
			return;
		}
	}
	else
	{
		wxMessageDialog msg(NULL,string_format("Unknown file type:\n%s!",path),"Open glyph resource",wxOK| wxICON_EXCLAMATION);
		msg.ShowModal();
		return;
	}	
	
	OpenInfoResource(std::filesystem::path(path));

}

// Shared import path for file-open and new-unit workflow.
bool FormGResEncoder::OpenInfoResource(const std::filesystem::path& info_path)
{
	if(m_thread_active)
	{
		wxMessageBox("Encoding resources is still in progress.","Encode resources",wxICON_EXCLAMATION);
		return false;
	}
	// load resource
	if(LoadResource(info_path,0))
	{
		wxMessageBox(string_format("Failed loading graphic resource:\n%s",m_last_error),"Open glyph resource",wxICON_EXCLAMATION);
		return false;
	}
	
	// load all other resources with shared palette
	lboxList->Clear();
	lboxList->Freeze();
	int select_id = -1;
	for(const auto& entry : std::filesystem::directory_iterator(info_path.parent_path()))
	{
		auto name = entry.path().filename().string();
		if(!wildcmp("*.info",name.c_str()))
			continue;
		SpellGresInfo info;
		auto info_path = entry.path();
		if(info.LoadInfo(info_path))
		{
			wxMessageBox(string_format("Failed loading graphic resource metadata:\n%s",info.m_last_error),"Open glyph resource",wxICON_EXCLAMATION);
			break;
		}
		if(m_info.pal_name.compare(info.pal_name) != 0)
			continue;
		lboxList->Append(name, new wxStringClientData(info_path.wstring()));
		if(name.compare(m_info.info_name) == 0)
			select_id = lboxList->GetCount() - 1;
	}
	lboxList->Thaw();
	lboxList->Select(select_id);

	// force encoding
	wxCommandEvent loadEvent;
	OnSelectClick(loadEvent);
	wxCommandEvent evt;
	OnRegenClick(evt);
	return true;

}


// open glyph resource
void FormGResEncoder::OnOpenBatchClick(wxCommandEvent& event)
{
	if(m_thread_active)
	{
		wxMessageBox("Encoding resources seems to be still in progress!","Encode resources");
		return;
	}

	// cleanup
	m_source = wxBitmap();
	m_pal.Clear();
	m_gres.Clear();
	m_info.Clear();
	lboxList->Clear();
	pgProperties1->Clear();
	pgProperties2->Clear();

	// force redraw when done
	canvasSrc->Refresh();
	canvasRes->Refresh();
	palette->Refresh();

	// show open dialog
	wxFileDialog openFileDialog(this,"Open glyph resource(s)",m_spell_data->export_path,L"","Graphic resource meta file (*.info)|*.info|Graphic resource image file (*.png)|*.png",
		wxFD_OPEN|wxFD_FILE_MUST_EXIST|wxFD_MULTIPLE);
	if(openFileDialog.ShowModal() == wxID_CANCEL)
		return;
	m_spell_data->export_path = openFileDialog.GetDirectory();
	wxArrayString list;
	std::vector<std::filesystem::path> paths;
	openFileDialog.GetFilenames(list);
	std::transform(list.begin(), list.end(), std::back_inserter(paths),[](wxArrayString::value_type& item) {return(std::filesystem::path(item.ToStdWstring()));});	
	if(paths.empty())
		return;

	// check selection content
	bool has_non_info = std::ranges::any_of(paths, [](auto &item){return(!iequals(item.extension().string(),".info"));});
	bool has_info = std::ranges::any_of(paths,[](auto& item) {return(iequals(item.extension().string(),".info"));});
	if(has_info && has_non_info)
	{
		wxMessageBox(string_format("Select either metadata *.info or images *.png, but not both!"),"Open graphics resources",wxICON_EXCLAMATION);
		return;
	}

	// common directory
	auto dir = paths[0].parent_path();

	// default metadata
	SpellGresInfo info_def;

	// load all resources
	bool was_info_created = false;
	lboxList->Clear();
	lboxList->Freeze();
	for(auto &item: paths)
	{		
		auto is_info = iequals(item.extension().string(),".info");
		auto is_png = iequals(item.extension().string(),".png");
		if(!is_info && !is_png)
		{
			wxMessageBox(string_format("Select either metadata *.info or images *.png! \"%s\" not supported.",item.filename()),"Open graphics resources",wxICON_EXCLAMATION);
			return;
		}

		auto info_path = dir / item.stem().concat(".info");
		if(is_png && !std::filesystem::exists(info_path))
		{
			// is image, info metada not there
			if(!was_info_created)
			{
				// info not created
				wxMessageDialog dlg(this,string_format("Resource \"%s\" has not metadata *.info file! Create default?",item.filename()),"Open graphics resource",wxICON_QUESTION|wxYES_NO|wxYES_DEFAULT);
				if(dlg.ShowModal() != wxID_YES)
					return;

				// select palette file
				std::filesystem::path pal_path;
				while(true)
				{
					wxFileDialog openFileDialog(this,"Select palette matedata file",dir.wstring(),L"","Spellcross palette metadata file (*.palinfo)|*.palinfo",
						wxFD_OPEN|wxFD_FILE_MUST_EXIST);
					if(openFileDialog.ShowModal() == wxID_CANCEL)
						return;
					pal_path = openFileDialog.GetPath().ToStdWstring();
					auto pal_dir = std::filesystem::path(openFileDialog.GetDirectory().ToStdWstring());
					if(dir == pal_dir)
						break;					
					wxMessageDialog dlg(this,string_format("Palette \"%s\" must be in the same folder as selected resources \"%s\"! Try again?",pal_path,dir),"Open graphics resource",wxICON_QUESTION|wxYES_NO|wxYES_DEFAULT);
					if(dlg.ShowModal() != wxID_YES)
						return;
				}
				
				// make some default metadata				
				info_def.raw_name = "*.DTA";
				info_def.raw_img_name = "*.png";
				info_def.pal_name = pal_path.filename().string();
				info_def.format = SpellGresInfo::Format::DTA;
			}
			
			// save path
			if(info_def.SaveInfo(info_path))
			{
				wxMessageBox(string_format("Saving metadata \"%s\" failed!",info_path),"Open graphics resources",wxICON_EXCLAMATION);
				return;
			}
			was_info_created = true;
		}
		
		SpellGresInfo info;
		if(info.LoadInfo(info_path))
		{
			wxMessageBox(string_format("Failed loading graphic resource metadata:\n%s",info.m_last_error),"Open graphics resource",wxICON_EXCLAMATION);
			break;
		}
		lboxList->Append(info_path.filename().wstring(),new wxStringClientData(info_path.wstring()));
	}
	lboxList->Thaw();
	if(!lboxList->IsEmpty())
		lboxList->Select(0);

	// force encoding
	OnSelectClick(event);
	wxCommandEvent evt;
	OnRegenClick(evt);
}


// select resource from list
void FormGResEncoder::OnSelectClick(wxCommandEvent& event)
{
	/*if(!m_info.isLoaded())
		return;*/
	if(m_thread_active)
	{
		wxMessageBox("Encoding resources seems to be still in progress!","Encode resources");
		return;
	}

	pgProperties1->Clear();
	pgProperties2->Clear();

	// pick resource
	auto sel_id = lboxList->GetSelection();
	if(sel_id < 0)
		return;
	auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(sel_id));
	if(!data)
		return;
	auto info_path = std::filesystem::path(data->GetData().ToStdWstring());

	// try load
	if(LoadResource(info_path))
	{
		wxMessageBox(string_format("Resource has faulty meta data *.info file:\n%s",m_last_error),"Loading resource");
		return;
	}

	// force encoding
	wxCommandEvent evt;
	OnRegenClick(evt);
}

// regenerate result
void FormGResEncoder::OnRegenClick(wxCommandEvent& event)
{
	if(!m_info.isLoaded())
		return;
	if(m_thread_active)
	{
		wxMessageBox("Encoding resources seems to be still in progress!","Encode resources");
		return;
	}

	int *shadow_color = NULL; 
	if(m_info.isUnitsFSU())
		shadow_color = m_info.shadow_color;

	// define usable range of palette
	m_pal.ClearUserRange();
	m_pal.AddUserRangeStr(m_info.colors_str);

	// re-encode
	std::vector<ImgQuantize::Pixel> buffer;
	m_gres.Encode(m_source,buffer,false,
		m_info.name,&m_pal,m_info.gamma,m_info.chroma,m_info.hue,
		m_info.x_size,m_info.y_size,(wxImageResizeQuality)m_info.resampling,
		slideMinDither->GetValue(),m_info.alpha_threshold,shadow_color,0xFD,
		m_info.add_fake_hud_pixel, -1, m_info.fake_hud_pixel_y, m_info.fake_hud_pixel_color);

	// render overlay name string
	if(m_info.name_overlay_color > 0)
	{
		auto font = m_spell_data->font7;
		std::string name = std::filesystem::path(m_info.name).stem().string();
		auto &pixels = m_gres.pixels;
		font->Render(pixels.data(), pixels.data() + pixels.size(), m_gres.x_size, 0, 0, m_gres.x_size, m_gres.y_size, 
			name, m_info.name_overlay_color, m_info.name_overlay_bg_color, SpellFont::FontShadow::BGCOLOR);
	}

	// auto y-offset for trees?
	m_gres.aux.y_offset = m_info.y_offset;
	if(m_info.is_tree_auto_y_offset)
		m_gres.aux.y_offset -= (m_gres.y_size - 26);

	// auto centering to given width?
	m_gres.aux.x_offset = m_info.x_offset;
	if(m_info.center_width)
		m_gres.aux.x_offset += (m_info.center_width - m_gres.x_size)/2;



	canvasSrc->Refresh();
	canvasRes->Refresh();
	palette->Refresh();
}


// export glyph
void FormGResEncoder::OnSaveClick(wxCommandEvent& event)
{
	if(!m_info.isLoaded())
		return;
	if(m_thread_active)
	{
		wxMessageBox("Encoding resources seems to be still in progress!","Encode resources");
		return;
	}

	// show save dialog
	wxDirDialog saveDirDialog(this,"Export resource data to directory",m_spell_data->export_path,wxDD_DIR_MUST_EXIST);
	if(saveDirDialog.ShowModal() == wxID_CANCEL)
		return;
	wstring dir = wstring(saveDirDialog.GetPath().ToStdWstring());
	m_spell_data->export_path = dir;

	// rather ask for permission
	wxMessageDialog msg(NULL,"Files in the selected folder might be overwritten! Continue?","Export glyphs",wxYES_NO | wxYES_DEFAULT | wxICON_QUESTION);
	if(msg.ShowModal() != wxID_YES)
		return;

	// for each listed resource
	m_task_failed_list.clear();
	
	// pick resource
	auto sel_id = lboxList->GetSelection();
	if(sel_id < 0)
	{
		wxMessageBox("No resource selected?","Exporting resource",wxICON_EXCLAMATION);
		return;
	}
	auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(sel_id));
	if(!data)
		return;
	auto info_path = std::filesystem::path(data->GetData().ToStdWstring());
	m_task_list.push_back(info_path);

	// build tasks
	ProcTh::Params params;
	params.spell_data = m_spell_data;
	params.x_offset = spinExtraXoffset->GetValue();
	params.y_offset = spinExtraYoffset->GetValue();
	params.dither_randomize = slideMinDither->GetValue();
	params.target_dir = std::filesystem::path(dir);
	params.mutex = &m_mutex;
	params.list = &m_task_list;
	params.failed_list = &m_task_failed_list;

	// start processign threads	
	auto cores = std::min(wxThread::GetCPUCount(),8);
	//auto cores = 1;
	m_threads.clear();
	m_thread_active = 0;
	for(int k = 0; k < cores; k++)
	{
		auto th_proc = new ProcTh(GetEventHandler(), wxID_PROC_THREAD, params);
		m_threads.push_back(th_proc);
		if(th_proc->Create() != wxTHREAD_NO_ERROR)
		{
			wxMessageBox(_("Couldn't create processing thread!"));
			for(auto& th: m_threads)
				delete th;
			return;
		}
		m_thread_active++;
	}
	for(auto& th: m_threads)
	{
		if(th->Run() != wxTHREAD_NO_ERROR)
		{
			wxMessageBox(_("Couldn't run processing thread!"));
			// ###todo: somehow get rid of other threads?
			return;
		}
	}
}

// export all glyphs
void FormGResEncoder::OnSaveAllClick(wxCommandEvent& event)
{
	if(!m_info.isLoaded())
		return;

	if(m_thread_active)
	{
		wxMessageBox("Encoding resources seems to be still in progress!", "Encode resources");
		return;
	}

	// show save dialog
	wxDirDialog saveDirDialog(this,"Export multiple resources",m_spell_data->export_path,wxDD_DIR_MUST_EXIST);
	if(saveDirDialog.ShowModal() == wxID_CANCEL)
		return;
	wstring dir = wstring(saveDirDialog.GetPath().ToStdWstring());
	m_spell_data->export_path = dir;

	// rather ask for permission
	wxMessageDialog msg(NULL,"Files in the selected folder might be overwritten! Continue?","Export glyphs",wxYES_NO | wxYES_DEFAULT | wxICON_QUESTION);
	if(msg.ShowModal() != wxID_YES)
		return;

	// for each listed resource
	m_task_failed_list.clear();
	m_task_list.clear();	
	for(int k = 0; k < lboxList->GetCount(); k++)
	{
		// item path
		auto data = static_cast<wxStringClientData*>(lboxList->GetClientObject(k));
		if(!data)
			continue;
		auto info_path = std::filesystem::path(data->GetData().ToStdWstring());
		m_task_list.push_back(info_path);
	}

	// build tasks
	ProcTh::Params params;
	params.spell_data = m_spell_data;
	params.x_offset = spinExtraXoffset->GetValue();
	params.y_offset = spinExtraYoffset->GetValue();
	params.dither_randomize = slideMinDither->GetValue();
	params.target_dir = std::filesystem::path(dir);
	params.mutex = &m_mutex;
	params.list = &m_task_list;
	params.failed_list = &m_task_failed_list;

	// start processign threads	
	auto cores = std::min(wxThread::GetCPUCount(),8);
	//auto cores = 1;
	m_threads.clear();
	m_thread_active = 0;
	for(int k = 0; k < cores; k++)
	{
		auto th_proc = new ProcTh(GetEventHandler(), wxID_PROC_THREAD, params);
		m_threads.push_back(th_proc);
		if(th_proc->Create() != wxTHREAD_NO_ERROR)
		{
			wxMessageBox(_("Couldn't create processing thread!"));
			for(auto& th: m_threads)
				delete th;
			return;
		}
		m_thread_active++;
	}
	for(auto& th: m_threads)
	{		
		if(th->Run() != wxTHREAD_NO_ERROR)
		{
			wxMessageBox(_("Couldn't run processing thread!"));
			// ###todo: somehow get rid of other threads?
			return;
		}
	}

}

// export glyph
void FormGResEncoder::OnSavePalClick(wxCommandEvent& event)
{
	if(!m_info.isLoaded())
		return;

	// directory dialog
	wxDirDialog saveDirDialog(this,"Export palette file(s)",m_spell_data->export_path,wxDD_DIR_MUST_EXIST);
	if(saveDirDialog.ShowModal() == wxID_CANCEL)
		return;
	wstring dir = wstring(saveDirDialog.GetPath().ToStdWstring());
	m_spell_data->export_path = dir;

	// rather ask for permission
	wxMessageDialog msg(NULL,"Files in the selected folder might be overwritten! Continue?","Export palette(s)",wxYES_NO | wxNO_DEFAULT | wxICON_QUESTION);
	if(msg.ShowModal() != wxID_YES)
		return;
		
	if(m_pal.SaveChunks(dir))
	{
		wxMessageDialog msg(NULL,string_format("Exporting palette(s) failed!"),"Export glyph palette(s)",wxOK| wxICON_EXCLAMATION);
		msg.ShowModal();
		return;
	}

}


// regenerate palette
void FormGResEncoder::OnRegenPaletteClick(wxCommandEvent& event)
{
	if(!m_info.isLoaded())
		return;

	auto dir = std::filesystem::path(m_info.path).parent_path().wstring();

	// all resources pixels
	std::vector<ImgQuantize::Pixel> pixels;

	// for each listed resource
	std::filesystem::path prev_path;
	for(auto& item: lboxList->GetStrings())
	{
		// item path
		auto info_path = std::filesystem::path(dir).append(item.ToStdString()).wstring();
		if(item == lboxList->GetStringSelection())
			prev_path = info_path;

		// try load
		if(LoadResource(info_path))
			continue;

		// load image pixels with preprocessing
		std::vector<ImgQuantize::Pixel> buffer;
		m_gres.Encode(m_source,buffer,true,"",
			NULL,m_info.gamma,m_info.chroma,m_info.hue,
			m_info.x_size,m_info.y_size,(wxImageResizeQuality)m_info.resampling);
		
		// add pixels to collection
		pixels.insert(pixels.end(), buffer.begin(), buffer.end());
	}

	// reload original resource
	if(!prev_path.empty() && lboxList->GetCount() > 1)
		LoadResource(prev_path);

	// target colors count
	m_pal.ClearUserRange();
	m_pal.AddUserRangeStr(m_info.colors_str);
	m_pal.m_used_user[0] = 0;
	auto max_count = std::ranges::count(m_pal.m_used_user,1);
		
	// generate palette
	auto pal = ImgQuantize::GenMedianCutPalette(pixels, max_count);

	// place black/transparent
	m_pal.m_pal.assign(3*256,0);

	// assign new colors
	auto used = m_pal.m_used_user;
	m_pal.m_used.assign(256,0);
	for(int k = 0; k < max_count; k++)
	{
		if(k >= pal.size())
			break;
		auto item = std::ranges::find(used, 1);
		if(item == used.end())
			break;
		int cid = item - used.begin() + 1;
		m_pal.m_pal[cid*3 + 0] = pal[k].r;
		m_pal.m_pal[cid*3 + 1] = pal[k].g;
		m_pal.m_pal[cid*3 + 2] = pal[k].b;
		m_pal.m_used[cid] = 1;
		*item = 0;
	}

	
		
	// refresh
	OnRegenClick(event);
}



// render source
void FormGResEncoder::OnPaintSource(wxPaintEvent& event)
{
	wxPaintDC pdc(canvasSrc);
	std::lock_guard<std::mutex> lock(m_source_mutex);
	const int surf_x = canvasSrc->GetClientSize().GetWidth();
	const int surf_y = canvasSrc->GetClientSize().GetHeight();
	if(surf_x <= 0 || surf_y <= 0)
		return;

	// Always paint the checkerboard, including when the original artwork is
	// larger than the preview. The old renderer silently showed a blank panel.
	const int checker_step = 24;
	for(int y = 0; y < surf_y; y += checker_step)
		for(int x = 0; x < surf_x; x += checker_step)
		{
			const bool tile = ((x/checker_step)^(y/checker_step)) & 1;
			pdc.SetPen(*wxTRANSPARENT_PEN);
			pdc.SetBrush(wxBrush(tile ? wxColour(136,136,136) : wxColour(170,170,170)));
			pdc.DrawRectangle(x,y,std::min(checker_step,surf_x-x),std::min(checker_step,surf_y-y));
		}

	if(!m_source.IsOk() || m_source.GetWidth() <= 0 || m_source.GetHeight() <= 0)
		return;

	const double fit = std::min({1.0,static_cast<double>(surf_x)/m_source.GetWidth(),
		static_cast<double>(surf_y)/m_source.GetHeight()});
	const int draw_x = std::max(1,static_cast<int>(m_source.GetWidth()*fit));
	const int draw_y = std::max(1,static_cast<int>(m_source.GetHeight()*fit));
	if(draw_x == m_source.GetWidth() && draw_y == m_source.GetHeight())
		pdc.DrawBitmap(m_source,(surf_x-draw_x)/2,(surf_y-draw_y)/2,true);
	else
	{
		auto preview = m_source.ConvertToImage();
		preview.Rescale(draw_x,draw_y,wxIMAGE_QUALITY_BILINEAR);
		pdc.DrawBitmap(wxBitmap(preview),(surf_x-draw_x)/2,(surf_y-draw_y)/2,true);
	}
}


// change view setup
void FormGResEncoder::OnViewClick(wxCommandEvent& event)
{
	canvasRes->Refresh();
}

// render result
void FormGResEncoder::OnPaintResult(wxPaintEvent& event)
{	
	if(!m_gres.pixels.empty())
	{
		int surf_x = canvasRes->GetClientSize().GetWidth();
		int surf_y = canvasRes->GetClientSize().GetHeight();
		auto bmp = m_gres.Render(surf_x,surf_y);

		// blit to screen
		wxPaintDC pdc(canvasRes);
		pdc.DrawBitmap(*bmp,wxPoint(0,0));
		
				
		int x_ofs = (surf_x - m_gres.x_size)/2;
		int y_ofs = (surf_y - m_gres.y_size)/2;
		if(mmViewFrame->IsChecked())
		{			
			pdc.SetPen(wxPen(wxColor(0xFF0000),2,wxPENSTYLE_SHORT_DASH));
			pdc.SetBrush(*wxTRANSPARENT_BRUSH);
			pdc.DrawRectangle(wxPoint(x_ofs,y_ofs),wxSize(m_gres.x_size,m_gres.y_size));
		}
		if(mmViewRef->IsChecked())
		{			
			x_ofs -= m_gres.aux.x_offset;
			if(m_info.format == SpellGresInfo::Format::FSU)
			{
				/*int x_pix_ofs, y_pix_ofs;
				m_gres.GetFirstPixel(x_pix_ofs, y_pix_ofs);
				y_ofs += (-y_pix_ofs + m_gres.aux.y_offset);*/
				y_ofs += (m_gres.y_size - m_gres.aux.y_offset + 28);
			}
			else
				y_ofs -= m_gres.aux.y_offset;
			int x_size = max(m_gres.x_size + m_gres.aux.x_offset, m_info.center_width);		
			pdc.SetPen(wxPen(wxColor(0x0000FF),2,wxPENSTYLE_SHORT_DASH));
			pdc.DrawLine(x_ofs,0,x_ofs,surf_y-1);
			pdc.DrawLine(x_ofs+x_size,0,x_ofs+x_size,surf_y-1);		
			pdc.DrawLine(0,y_ofs,surf_x-1,y_ofs);

			// render tile frame
			if(m_info.format == SpellGresInfo::Format::DTA || m_info.format == SpellGresInfo::Format::FSU)
			{
				auto land_type = std::max(std::min(m_info.land_type,13) - 1,0);
				auto& tile = m_spell_data->special.frame[land_type];
				std::vector<uint8_t> pal(256*3,0);
				pal[3 + 0] = 0x11;
				pal[3 + 1] = 0xFF;
				pal[3 + 2] = 0x11;
				auto frame = tile.Render(pal.data());
				pdc.DrawBitmap(*frame,wxPoint(x_ofs,y_ofs));
				delete frame;
			}
		}
			
		

		delete bmp;
	}	
}

// render palette preview
void FormGResEncoder::OnPaintPalette(wxPaintEvent& event)
{
	if (palette->GetClientSize().x <= 0|| palette->GetClientSize().y <= 0)
		return;

	// render palette
	wxBitmap bmp(palette->GetClientSize(),24);
	m_pal.Render(bmp);
	
	// blit to screen
	wxPaintDC pdc(palette);
	pdc.DrawBitmap(bmp,wxPoint(0,0));
}


