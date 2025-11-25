//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeFrameMenus.cpp
// Created: Mar 2, 2007
// Description:
// menubar initialization for the ide  

#include <wx/wx.h>
#include <wx/ffile.h>
#include <wx/choice.h>

#include "IdeApplication.h"
#include "IdeProcess.h"
#include "IdeFrame.h"

DECLARE_APP(IdeApplication) 

#include <primitives.h>
#include "guibuilder.h"  // add in VG		  

/** @warning wxMenu has no GetId() functionality ! sheesh. */

const int OBJECT_BUTTON_ID = 24152;
const int OBJECT_TEXT_ID =  24153;

const int BROWSER_PANEL = 0;
const int EDITOR_PANEL = 1;
const int TOOLS_PLOTWS = TOOLS_DYNAMIC_ID + 1;  // wuz TOOLS_DEOXYGEN
const int SUBMENU_PLOTWS_ID = LAST_TOOL_PANELS_ID + 1;
const int SUBMENU_PLOTWSA_ID = SUBMENU_PLOTWS_ID + 1;
const int SUBMENU_PLOTWSB_ID = SUBMENU_PLOTWSA_ID + 1;
const int SUBMENU_PLOTWSC_ID = SUBMENU_PLOTWSB_ID + 1;
const int SUBMENU_PLOTWSD_ID = SUBMENU_PLOTWSC_ID + 1;
const int SUBMENU_PLOTWSE_ID = SUBMENU_PLOTWSD_ID + 1;
const int SUBMENU_PLOTWSF_ID = SUBMENU_PLOTWSE_ID + 1;
const int SUBMENU_PLOTWSG_ID = SUBMENU_PLOTWSF_ID + 1;

const int TOOLS_LEDBAR = TOOLS_DYNAMIC_ID + 2;
const int TOOLS_TAGME = TOOLS_DYNAMIC_ID + 3;
const int TOOLS_STATUSINC = TOOLS_DYNAMIC_ID + 4;
const int TOOLS_STATUSCLEAR = TOOLS_DYNAMIC_ID + 5;
const int TOOLS_CONSOLECLEAR = TOOLS_DYNAMIC_ID + 6;
const int TOOLS_PS_EF = TOOLS_DYNAMIC_ID + 7;
const int TOOLS_SCRIPT1 = TOOLS_DYNAMIC_ID + 8;
const int TOOLS_SCRIPT2 = TOOLS_DYNAMIC_ID + 9;
const int TOOLS_SCRIPT3 = TOOLS_DYNAMIC_ID + 10;
const int TOOLS_SCRIPT4 = TOOLS_DYNAMIC_ID + 11;
const int TOOLS_SCRIPT5 = TOOLS_DYNAMIC_ID + 12;
const int TOOLS_SCRIPT6 = TOOLS_DYNAMIC_ID + 13;
const int TOOLS_SCRIPT7 = TOOLS_DYNAMIC_ID + 14;
const int TOOLS_SCRIPT8 = TOOLS_DYNAMIC_ID + 15;

const int HELP_ON_KEYS = WHATS_THIS_MENU_ID +1;
const int STANDARD_TB = EX_TOOL_BAR_DYNAMIC + 1;
const int OBJECT_TB = EX_TOOL_BAR_DYNAMIC + 2;
const int FILES_TB = EX_TOOL_BAR_DYNAMIC + 3;
const int PROJECT_TB = EX_TOOL_BAR_DYNAMIC + 4;
const int BUILD_TB = EX_TOOL_BAR_DYNAMIC + 5;
const int DEBUG_TB = EX_TOOL_BAR_DYNAMIC + 6;
const int TEST_TB = EX_TOOL_BAR_DYNAMIC + 7;
const int TOOLS_TB = EX_TOOL_BAR_DYNAMIC + 8;
const int OPTIONS_TB = EX_TOOL_BAR_DYNAMIC + 9;
const int HELP_TB = EX_TOOL_BAR_DYNAMIC + 10;
const int FIND_TB = EX_TOOL_BAR_DYNAMIC + 11;
const int CODE_TB = EX_TOOL_BAR_DYNAMIC + 12;
const int ALL_TB = EX_TOOL_BAR_DYNAMIC + 13;
const int USER_TB1 = EX_TOOL_BAR_DYNAMIC + 14;
const int USER_TB2 = EX_TOOL_BAR_DYNAMIC + 15;
const int USER_TB3 = EX_TOOL_BAR_DYNAMIC + 16;
const int USER_TB4 = EX_TOOL_BAR_DYNAMIC + 17;
const int USER_TB5 = EX_TOOL_BAR_DYNAMIC + 18;
const int USER_TB6 = EX_TOOL_BAR_DYNAMIC + 19;
const int USER_TB7 = EX_TOOL_BAR_DYNAMIC + 20;
const int USER_TB8 = EX_TOOL_BAR_DYNAMIC + 21;
const int USER_TB9 = EX_TOOL_BAR_DYNAMIC + 22;
const int USER_TBLAST = EX_TOOL_BAR_DYNAMIC + 23;
const int CODE_FUNCTIONS_ID = USER_TBLAST + 1;
const int ALL_CHOICE_ID = USER_TBLAST + 2;
const int ALL1_ID = USER_TBLAST + 3;
const int ALL2_ID = USER_TBLAST + 4;
const int ALL3_ID = USER_TBLAST + 5;
const int ALL4_ID = USER_TBLAST + 6;
const int ALL5_ID = USER_TBLAST + 7;
const int ALL6_ID = USER_TBLAST + 8;
const int ALL7_ID = USER_TBLAST + 9;
const int ALL8_ID = USER_TBLAST + 10;
const int ALL9_ID = USER_TBLAST + 11;
const int SUBMENU_NEW_ID = WINDOWS_DYNAMIC_ID + 1;
const int SUBMENU_OPEN_ID =  SUBMENU_NEW_ID + 1;
const int SUBMENU_OVERLAY_ID = SUBMENU_OPEN_ID + 1;
// 144051  vsargsya 2013-05-17
const int SUBMENU_EXPORT_ID = SUBMENU_OVERLAY_ID + 1;
const int SUBMENU_DISPLAY_ID = SUBMENU_EXPORT_ID  + 1;
const int SUBMENU_LIBRARY_ID = SUBMENU_DISPLAY_ID  + 1;
const int SUBMENU_VALIDATE_ID = SUBMENU_LIBRARY_ID  + 1;
const int SUBMENU_TOOLBARS_ID = SUBMENU_VALIDATE_ID  + 1;
const int SUBMENU_WORKSPACE_ID = SUBMENU_TOOLBARS_ID+1;
const int SUBMENU_REMOTE_DEBUG_ID = SUBMENU_WORKSPACE_ID +1;
const int USER_SUBMENU1_ID =  SUBMENU_REMOTE_DEBUG_ID+1;
const int USER_SUBMENU2_ID = USER_SUBMENU1_ID + 1;
const int USER_SUBMENU3_ID = USER_SUBMENU2_ID + 1;
const int USER_SUBMENU4_ID = USER_SUBMENU3_ID + 1;
const int USER_SUBMENU5_ID = USER_SUBMENU4_ID + 1;
const int USER_SUBMENU6_ID = USER_SUBMENU5_ID + 1;
const int USER_SUBMENU7_ID = USER_SUBMENU6_ID + 1;
const int USER_SUBMENU8_ID = USER_SUBMENU7_ID + 1;
const int USER_SUBMENU9_ID = USER_SUBMENU8_ID + 1;
const int USER_SUBMENULAST_ID = USER_SUBMENU9_ID + 1;
// TOOLBAR_DYNAMIC_ID = 21576, // application adds defined toolbars into submenu after this ID 
const int MENU_STANDARD = TOOLBAR_DYNAMIC_ID + 1;
const int MENU_FILES = TOOLBAR_DYNAMIC_ID + 2;
const int MENU_OBJECT = TOOLBAR_DYNAMIC_ID + 3;
const int MENU_BUILD = TOOLBAR_DYNAMIC_ID + 4;
const int MENU_DEBUG = TOOLBAR_DYNAMIC_ID + 5;
const int MENU_TEST = TOOLBAR_DYNAMIC_ID + 6;
const int MENU_HELP = TOOLBAR_DYNAMIC_ID + 7;
const int MENU_FIND = TOOLBAR_DYNAMIC_ID + 8;
const int MENU_CODE = TOOLBAR_DYNAMIC_ID + 9;
// const int MENU_ALL = TOOLBAR_DYNAMIC_ID + 10;
const int MENU_LAST = MENU_CODE;

// TOOLBAR_DYNAMIC_ID = 21570, // application adds defined toolbars into submenu after this ID 

// EX_TOOL_BAR_DYNAMIC = 24000, // application adds dynamic content after this ID  
wxString start_prog_xpm = tr_find_file ( getenv("BITMAP_PATH"), "start-prog.xpm" );
wxString start_prog_small_xpm = tr_find_file ( getenv("BITMAP_PATH"), "start-prog-menu.xpm" );

wxString start_xpm = tr_find_file ( getenv("BITMAP_PATH"), "test-start.xpm" );
wxString start_icon_xpm = tr_find_file ( getenv("BITMAP_PATH"), "test-start-menu.xpm" );
wxString restart_xpm = tr_find_file ( getenv("BITMAP_PATH"), "test-restart.xpm" );
wxString reset_xpm = tr_find_file ( getenv("BITMAP_PATH"), "test-reset.xpm" );
wxString debugstart_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-start.xpm" );
wxString testpass_xpm = tr_find_file ( getenv("BITMAP_PATH"), "test-pass.xpm" );
wxString object_open_xpm = tr_find_file ( getenv("BITMAP_PATH"), "object-open.xpm" );
wxString object_new_xpm = tr_find_file ( getenv("BITMAP_PATH"), "object-new.xpm" );
wxString save_selected_xpm = tr_find_file ( getenv("BITMAP_PATH"), "save-selected.xpm" );
wxString save_selected_as_xpm = tr_find_file ( getenv("BITMAP_PATH"), "save-selected-as.xpm" );
wxString find_xpm = tr_find_file ( getenv("BITMAP_PATH"), "find.xpm" );
wxString find_again_xpm = tr_find_file ( getenv("BITMAP_PATH"), "find-again.xpm" );
wxString find_in_files_xpm = tr_find_file ( getenv("BITMAP_PATH"), "find-in-files.xpm" );
wxString menu_preferences_xpm = tr_find_file ( getenv("BITMAP_PATH"), "menu-preferences.xpm" );

wxString debugstep_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-step.xpm" );
wxString debugnext_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-next.xpm" );
wxString debugfinish_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-finish.xpm" );
wxString debugstkup_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-stkup.xpm" );
wxString debugstkdn_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-stkdn.xpm" );
wxString debugrtl_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-rtl.xpm" );
wxString debugmep_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-mep.xpm" );
wxString traceOnXPM = tr_find_file ( getenv("BITMAP_PATH"), "TraceOn.xpm" );
wxString traceOffXPM = tr_find_file ( getenv("BITMAP_PATH"), "TraceOff.xpm" );
wxString global_search_paths_xpm = tr_find_file (getenv("BITMAP_PATH"), "global_paths.xpm");
wxString debugaline_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-aline.xpm" ); //134657
wxString debugimmed_xpm = tr_find_file ( getenv("BITMAP_PATH"), "debug-immed.xpm" );

wxString toolbar_names[] =
{
  wxString(wxT("Standard")),
  wxString(wxT("Files")),
  wxString(wxT("Object")),
  wxString(wxT("Build")),
  wxString(wxT("Debug")),
  wxString(wxT("Test")),
  wxString(wxT("Help")),
  wxString(wxT("Find")),
  wxString(wxT("Code"))
  // ,wxString(wxT("All"))
};

// cycles through all of the toolbars and updates it based upon the configuration
void IdeFrame::ConfigToolbars()
{
  wxMenuBar *mymb = GetMenuBar();
  for(int menu = MENU_STANDARD; menu <= MENU_LAST; menu++)
  {
    wxString show_tag, pos_tag, row_tag;
    int offset = menu - MENU_STANDARD;

    /// TODO: First attempt to provide names for the tool bars. Will have to rework
    // the FillPreferences to handle nested categories.
    
    show_tag.Printf(wxT("/Toolbars/%s/Show"), toolbar_names[offset].c_str());
    pos_tag.Printf(wxT("/Toolbars/%s/Position"), toolbar_names[offset].c_str());
    row_tag.Printf(wxT("/Toolbars/%s/Row"), toolbar_names[offset].c_str());
    if (mymb) // fix menu checkboxes per config state
    {
      mymb->Check (menu, m_settings.GetBool (show_tag.c_str() ));
    }

    // and tell the aui managed toolbars if they should be hidden by normal means 
    setToolbar ( menu, m_settings.GetBool (show_tag.c_str() ),
                 m_settings.GetLong(row_tag.c_str()), m_settings.GetLong(pos_tag));
  }
}

//130678 2013-12-06 MEM provide the array of toolbar names.
void IdeFrame::GetToolbarNames(wxArrayString& str_array)
{  
  for(int offset = 0, menu = MENU_STANDARD; menu <= MENU_LAST; offset++, menu++)
  {
	str_array.Add(toolbar_names[offset]);
  }
} 

//130678 2013-12-06 MEM Force the toolbar creation. The initial for this function
//is to make sure that toolbars that are defined in the perspective are open first
//so their placements can be updated.
void IdeFrame::ForceToolbarCreation(int tb_index)
{
  wxMenuBar *mymb = GetMenuBar();
  int menu = tb_index + MENU_STANDARD;

  if (mymb && (menu >=MENU_STANDARD && menu <= MENU_LAST))
  {
    wxString pos_tag, row_tag;

    pos_tag.Printf(wxT("/Toolbars/%s/Position"), toolbar_names[tb_index].c_str());
    row_tag.Printf(wxT("/Toolbars/%s/Row"), toolbar_names[tb_index].c_str());
    mymb->Check (menu, true);

	// and tell the aui managed toolbars if they should be hidden by normal means 
    setToolbar ( menu, true,m_settings.GetLong(row_tag.c_str()), m_settings.GetLong(pos_tag));
  }
}

// toolbar and pulldown menu stuff
// TOOLBAR_DYNAMIC_ID = 21576, // application adds defined toolbars into submenu after this ID 
// EX_TOOL_BAR_DYNAMIC = 25000, // application adds dynamic content after this ID  
void IdeFrame::setToolbar ( int bar_id, int state, int row, int pos )
{
  if(m_docManager)
  {
    ex_toolbar_manager *i_toolbars = m_docManager->GetToolbarManager();
    if( i_toolbars )
    {
      // tb instances are at 25001+, menu references are at 21576+
      int offset = bar_id - TOOLBAR_DYNAMIC_ID;
      int tb_index = EX_TOOL_BAR_DYNAMIC + offset;
      wxAuiToolBar *tbx = i_toolbars->find_toolbar_by_id ( tb_index );
      if(tbx)
      {
       // wxLogMessage( wxT("IdeFrame::setToolbar(%d,%s,%d,%d,%d, %d, %d) OK"), bar_id, tbx->GetName().c_str(), offset, tb_index, state, row, pos );

        if( state )
        {
          tbx->Show(true);
          wxAuiPaneInfo &auitbx = m_mgr.GetPane( tbx->GetName().c_str() );
          if(auitbx.IsOk())
            auitbx.Show();
          else
          { 
            // we havent added this "pane" yet, do so and show it.
            //   wxLogMessage( wxT("Toolbar%d, config = %d,%d %dx%d"), bar_id-STANDARD_MENU_ID, (int)def_x, (int)def_y, (int)def_w, (int)def_h );
            m_mgr.AddPane( tbx, wxAuiPaneInfo().Name( tbx->GetName().c_str() ).Caption( tbx->GetName().c_str()).ToolbarPane().Top()
                           // .BestSize ( wxSize(def_w,def_h) )
                           //.MinSize ( wxSize(def_w,def_h) )
                           .RightDockable(false).LeftDockable(false) //121548 disable side docking 
                           .Position(pos).Row(row).Show() );
          }
        }
        else
        {
          tbx->Show(false);
          wxAuiPaneInfo &auitbx = m_mgr.GetPane( tbx->GetName().c_str() );
          if(auitbx.IsOk())
            auitbx.Hide();
        }
        m_mgr.Update(); // and make the change happen
      }
      else
        wxLogMessage( wxT("IdeFrame::setToolbar(%d,%d,%d) has no wxAuiToolBar found"), bar_id, tb_index, state );
    }
  }
}


int IdeFrame::InitMenusToolbars() 
{
  if ( m_docManager)
    {
      IdeMenuManager *i_menus = NULL;
      ex_toolbar_manager *i_tools = NULL;
      exIdHandles toolbarIds;

      // create the menubar, and hook it up into wx
      wxMenuBar * _wmenubar = new wxMenuBar();  
      _wmenubar->SetId(IDE_IDEMENUBAR);
      SetMenuBar( _wmenubar );

      // ========================== toolbar setup
      int tb_icon_text = GetSettings()->GetLong ( "/Aui/Toolbar/view" ); 

	  wxString tmp = wxART_CUT;
       
      i_tools = new ex_toolbar_manager ( IDE_IDEFRAME ); // parent = frame+aui
      if (i_tools)
	{



	  ex_toolbar *toolx = NULL;
	  int tb_id = EX_TOOL_BAR_DYNAMIC + 1;
	  // create_toolbar ( const wxString &name, int id, int flags=0 );
	  toolx = i_tools->create_toolbar ( "Standard", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
          toolx->create_button ( "Print", wxID_PRINT, "gtk-print", "Print active Document", EX_PATTR_ROLBL );
          toolx->create_button ( "Cut", CUT_MENU_ID, "gtk-cut", "Cut current selection" );
          toolx->create_button ( "Copy", COPY_PRIMARY_MENU_ID, "gtk-copy", "Copy current selection" );
          toolx->create_button ( "Paste", PASTE_MENU_ID, "gtk-paste", "Paste" );
          toolx->create_button ( "Undo", UNDO_MENU_ID, "gtk-undo", "Undo last operation", EX_PATTR_ROLBL );
          toolx->create_button ( "Redo", REDO_MENU_ID, "gtk-redo", "Redo operation", EX_PATTR_ROLBL );
 	    }

	  toolx = i_tools->create_toolbar ( "Files", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
	      toolx->create_button ( "New", NEW_FILE_MENU_ID, "gtk-new", "Create a new file", EX_PATTR_ROLBL );
	      toolx->create_button ( "Open", OPEN_FILE_MENU_ID, "gtk-open", "Open a file", EX_PATTR_ROLBL );
	      toolx->create_button ( "Save", SAVE_MENU_ID, "gtk-save", "Saves current file", EX_PATTR_ROLBL );
	      toolx->create_button ( "Save As", SAVEAS_MENU_ID, "gtk-save-as", "Saves current file with name", EX_PATTR_ROLBL );
	      toolx->create_button ( "Find", FIND_MENU_ID, find_xpm, "Find string in document", EX_PATTR_ROLBL );
	      toolx->create_button ( "Replace", REPLACE_MENU_ID, "gtk-find-and-replace", "Replace string in document",
				     EX_PATTR_ROLBL );

        // add the always on
        toolbarIds.Add(NEW_FILE_MENU_ID);
        toolbarIds.Add(OPEN_FILE_MENU_ID);
	    }
	  
	  toolx = i_tools->create_toolbar ( "Object", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
	      toolx->create_button ( "New", NEW_OBJECT_MENU_ID, object_new_xpm, "Create a new object", EX_PATTR_ROLBL );
	      toolx->create_button ( "Open", OPEN_OBJECT_MENU_ID, object_open_xpm, "Open an object", EX_PATTR_ROLBL );

        // add the always on
        toolbarIds.Add(OPEN_OBJECT_MENU_ID);
 	    }
	  
	  
	  toolx = i_tools->create_toolbar ( "Build", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
	      toolx->create_button ( "Build", BUILD_BUILD_ID, "gtk-convert", "Compile and load all dirty Application Libraries", EX_PATTR_ROLBL );
    	      toolx->create_button ( "Cancel", BUILD_CANCEL_ID, "gtk-cancel", "Cancel", EX_PATTR_ROLBL ); 
 	    }
	  
	  toolx = i_tools->create_toolbar ( "Debug", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
	      toolx->create_button ( "Next Breakpoint ", DEBUG_RUN_ID, debugstart_xpm, "Run Debugger to the next breakpoint", EX_PATTR_ROLBL );
	      toolx->create_button ( "Next Line ", DEBUG_STEPOVER_ID, debugnext_xpm, "Next line", EX_PATTR_ROLBL );
	      toolx->create_button ( "Step Into ", DEBUG_STEPINTO_ID, debugstep_xpm, "Step Into function", EX_PATTR_ROLBL );
	      toolx->create_button ( "Step Out ", DEBUG_STEPOUT_ID, debugfinish_xpm, "Step Out of function", EX_PATTR_ROLBL );
	      toolx->create_button ( "Up Stack ", DEBUG_STACK_UP_ID, debugstkup_xpm, "Move up the stack", EX_PATTR_ROLBL );
	      toolx->create_button ( "Down Stack ", DEBUG_STACK_DOWN_ID, debugstkdn_xpm, "Move down the stack", EX_PATTR_ROLBL );
	      toolx->create_button ( "Move PC", DEBUG_RUN_PC, debugmep_xpm, "Move Execution Pointer", EX_PATTR_ROLBL);
	      toolx->create_button ( "Run To Line", DEBUG_RUN_LINE, debugrtl_xpm, "Run To Line", EX_PATTR_ROLBL );
	      toolx->create_button ( "Active Line", DEBUG_ACTIVELINE_ID, debugaline_xpm, "Go to Active Line", EX_PATTR_ROLBL );
          {
            SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
            wxString debugBitMap = (tryShmLock && EV_CURTP->GetDebugLogEnable() ? traceOnXPM : traceOffXPM);
	        toolx->create_button ( "SureTest Debug Toggle", DEBUG_SURETEST_LOG_ID, debugBitMap, "Toggle SureTest Debug logging", EX_PATTR_ROLBL );
          }
	      toolx->create_button ( "Immediate", DEBUG_IMMEDIATE_ID, debugimmed_xpm, "Start the debugger to enable Immediate Mode", EX_PATTR_ROLBL );
  	    }
	  
	  toolx = i_tools->create_toolbar ( "Test", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
        toolx->create_button ( "Start", TEST_START_ID, start_prog_xpm, "Run the test program", EX_PATTR_ROLBL );
	      toolx->create_button ( "Execute", TEST_EXECUTE_ID, start_xpm, "Execute the test", EX_PATTR_ROLBL );
	      toolx->create_button ( "Reset", TEST_RESET_ID, reset_xpm, "Reset the test program", EX_PATTR_ROLBL );
              toolbarIds.Add(TEST_RESET_ID);
 	    }
	  
	  toolx = i_tools->create_toolbar ( "Help", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
	      toolx->create_button ( "On Tool", ON_TOOL_MENU_ID, "gtk-help", "Help for TestTool", EX_PATTR_ROLBL );
	      toolx->create_button ( "Index",  ON_ENVISION_MENU_ID, "gtk-index", "Help index for enVision", EX_PATTR_ROLBL );
 	    }
	  
	  toolx = i_tools->create_toolbar ( "Find", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
	      toolx->create_button ( "Find", FIND_MENU_ID, find_xpm, "Find a string in the file", EX_PATTR_ROLBL );
	      toolx->create_button ( "Find Agin", FINDAGAIN_MENU_ID, find_again_xpm, "Find the string again", EX_PATTR_ROLBL );
		  toolx->create_button ( "Find Agin Backward", FINDAGAINBACK_MENU_ID, find_again_xpm, "Find the string again backward", EX_PATTR_ROLBL );//AA.
	      toolx->create_button ( "Replace", REPLACE_MENU_ID, "gtk-find-and-replace", "Find and replace strings", EX_PATTR_ROLBL );
	      toolx->create_button ( "Find in Files", FINDINFILES_MENU_ID, find_in_files_xpm, "Find string in library files", EX_PATTR_ROLBL );
 	    }
	  
	  toolx = i_tools->create_toolbar ( "Code", tb_id++ );
	  if (toolx) 
	    {
	      toolx->change_view ( tb_icon_text, false );
	      toolx->create_label ( "Functions:", wxID_ANY, wxEmptyString, wxEmptyString, EX_PATTR_ROLBL );
	      toolx->create_choice ( "functions", CODE_FUNCTIONS_ID,  wxEmptyString, "Function in source code", EX_PATTR_ROLBL );
	    }

	  i_tools->set_manager ( this );
	  i_tools->build_manager(); // make it real

	  wxChoice *choices = ( wxChoice *)wxWindow::FindWindowById( ALL_CHOICE_ID ); // get implementation
	  if (choices)
	    {
 		  wxArrayString foo;
		  foo.Add("One");
		  foo.Add("Twoz");
		  foo.Add("3");
		  foo.Add("fore!");
		  foo.Add("fiver");
		  foo.Add("s1x");
		  foo.Add("se7en");
		  choices->Append( foo );
		  choices->SetSelection(0);
	    }

	  // toolbars event handlers -- multiple control types are here 
 	  exIdHandles tcontrols; // get all actionable control ids 
	  i_tools->get_control_handles ( tcontrols );
	  int nn = 0;
	  wxControl *ctrl = NULL;
	  for ( nn=0; nn<(int) tcontrols.GetCount(); nn++ )
	    {
	      ctrl = ( wxControl*)wxWindow::FindWindowById( tcontrols[nn] ); // get implementation
	      if (ctrl)
		{
#if AWXBUTTON
		  if ( ctrl->IsKindOf(CLASSINFO(awxButton)) )
		    Connect( tcontrols[nn], wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
#endif
      if ( ctrl->IsKindOf(CLASSINFO(wxButton)) )
         Connect( tcontrols[nn], wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
		  if ( ctrl->IsKindOf(CLASSINFO(wxRadioButton)) )
		    Connect( tcontrols[nn], wxEVT_COMMAND_RADIOBUTTON_SELECTED , wxCommandEventHandler(IdeFrame::ToolbarToggle));
		  if ( ctrl->IsKindOf(CLASSINFO(wxCheckBox)) )
		    Connect( tcontrols[nn], wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(IdeFrame::ToolbarToggle));
		  if ( ctrl->IsKindOf(CLASSINFO( wxChoice)) )
		    Connect( tcontrols[nn], wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(IdeFrame::ToolbarChoice ));
		  if ( ctrl->IsKindOf(CLASSINFO( wxTextCtrl)) )
		    Connect( tcontrols[nn], wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(IdeFrame::ToolbarText));
		}
	    }
    i_tools->InitApplicationToolbarIds(toolbarIds);
	}
      
      
      // ========================== menubar setup

      
    i_menus = new IdeMenuManager ( ); // give it the wxmenubars ID 
    if (i_menus) 
	{
	  ex_menu *xmenu = NULL;
	  ex_base_entry * entry = NULL;
	  wxString accel; //126103 
	  // File includes services relating to:
	  // 	 file and object creation.
	  // 	Object delete, clone, and rename
	  // 	Program saving, data import and export
	  // 	of course exit and editor history
	  xmenu = i_menus->create_pulldown ( "File", 'F', EX_FILE_BAR ); 
	  if (xmenu)
	    {
	      entry = xmenu->create_cascade ( "New", NEW_MENU_ID, 'N',
				      "New files and objects",  SUBMENU_NEW_ID, EX_PATTR_ROLBL );
  		  entry->set_enable(true);
  
        entry = xmenu->create_cascade ( "Open", OPEN_MENU_ID, 'O',
  				      "Open files and objects", SUBMENU_OPEN_ID, EX_PATTR_ROLBL );
  		  entry->set_enable(true);

	      accel = m_settings.GetString ("/Menu/File Accelerators/Close" );  
	      entry = xmenu->create_button ( "Close", CLOSE_MENU_ID, 'C', 
				     accel, "", "Close an Editor", EX_PATTR_ROLBL );
  		  entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/File Accelerators/Close All" );  
	      entry = xmenu->create_button ( "Close All", CLOSE_ALL_MENU_ID, 'C', 
				     accel, "", "Close All Editors", EX_PATTR_ROLBL );
  		  entry->set_enable(false);
  
  		  xmenu->create_separator();
        accel = m_settings.GetString ("/Menu/File Accelerators/Revert" );  
        entry = xmenu->create_button ( "Revert", REVERT_MENU_ID, 'R', 
             accel, "gtk-revert-to-saved", "Revert a File",EX_PATTR_ROLBL );
  		  entry->set_enable(false);

        accel = m_settings.GetString ( "/Menu/File Accelerators/Save" );  
        entry = xmenu->create_button ( "Save", SAVE_MENU_ID, 'S',
             accel, "gtk-save", "Save a File", EX_PATTR_ROLBL );
  		  entry->set_enable(false);
  
        accel = m_settings.GetString ( "/Menu/File Accelerators/Save As..." );  
        entry = xmenu->create_button ( "Save As...", SAVEAS_MENU_ID, 'A',
             accel, "gtk-save-as", "Save a File As", EX_PATTR_ROLBL );
  		  entry->set_enable(false);

        xmenu->create_separator();
  
        accel = m_settings.GetString ( "/Menu/File Accelerators/Save Selected..." );  
  	    entry = xmenu->create_button ( "Save Selected...", IDE_BROWSER_SAVE_SELECTED, 'v',
  				     accel, save_selected_xpm, "Save selected objects", EX_PATTR_ROLBL );
  		  entry->set_enable(false);
  
        accel = m_settings.GetString ( "/Menu/File Accelerators/Save Selected As..." );  
        entry = xmenu->create_button ( "Save Selected As...", IDE_BROWSER_SAVE_AS_SELECTED, 't',
               accel, save_selected_as_xpm, "Save selected objects as", EX_PATTR_ROLBL );
        entry->set_enable(false);
  
  	    entry = xmenu->create_cascade ( "Overlay", OVERLAY_MENU_ID, 'y',
  				      "Overlay files and objects",  SUBMENU_OVERLAY_ID, EX_PATTR_ROLBL );
  		  entry->set_enable(true);
  
        xmenu->create_separator();

  	    accel = m_settings.GetString ( "/Menu/File Accelerators/Import Binary..." );  
  		  entry = xmenu->create_button ( "Import Binary...", IMPORT_MENU_ID, 'I',
  					  accel, "", "Import a file", EX_PATTR_ROLBL );
  		  entry->set_enable(false);
// 144051 vsargsya 2013-05-17
		  entry = xmenu->create_cascade ( "Export", EXPORT_MENU_ID, 'E',
					   "Export to awav and others",  SUBMENU_EXPORT_ID, EX_PATTR_ROLBL );
  		  entry->set_enable(false);

	      xmenu->create_separator();

	      accel = m_settings.GetString ( "/Menu/File Accelerators/Clone..."  );  
  		  entry = xmenu->create_button ( "Clone...", CLONE_MENU_ID, 'C',
					  accel, "gtk-save_as", "Clones an Object", EX_PATTR_ROLBL );
  		  entry->set_enable(false);

        // 144853 MEM 2012-09-27
	      accel = m_settings.GetString ( "/Menu/File Accelerators/Make Local..."  );  
  		  entry = xmenu->create_button ( "Make TestGroup Local...", MAKE_LOCAL_MENU_ID, 'M',
					  accel, "gtk-save_as", "Makes the contents of the current TestGroup local", EX_PATTR_ROLBL );
  		  entry->set_enable(false);

	      accel = m_settings.GetString ("/Menu/File Accelerators/Rename..."  );  
	      entry = xmenu->create_button ( "Rename...", RENAME_MENU_ID, 'R',
				    accel, "gtk-save_as", "Renames an Object", EX_PATTR_ROLBL );
  		  entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/File Accelerators/Delete..."  );  
  		  entry = xmenu->create_button ( "Delete...", DELETE_MENU_ID, 'D',
				     accel, "gtk-delete", "Deletes an Object", EX_PATTR_ROLBL );
  		  entry->set_enable(false);
	      xmenu->create_separator();
	      accel = m_settings.GetString ( "/Menu/File Accelerators/ScreenShot" );  
  		  entry = xmenu->create_button ( "ScreenShot", SCREENSHOT_MENU_ID, 'S', 
				   accel, "gtk-fullscreen", "Save tool screen to a jpg file", EX_PATTR_ROLBL );
  		  entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/File Accelerators/Print Setup..." );  
	      entry = xmenu->create_button ( "Print Setup...", wxID_PRINT_SETUP, 'r', 
				    accel, "gtk-properties", "Print setup",EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      accel = m_settings.GetString ("/Menu/File Accelerators/Print Preview..."  );  
	      entry = xmenu->create_button ( "Print Preview...", wxID_PREVIEW, 'i', 
				     accel, "gtk-print-preview", "Print Preview", EX_PATTR_ROLBL);
		  entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/File Accelerators/Print..." );  
	      entry = xmenu->create_button ( "Print...", wxID_PRINT, 'P',
				     accel, "gtk-print", "Print", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      xmenu->create_separator();
	      accel = m_settings.GetString ( "/Menu/File Accelerators/Exit" );  
	      entry = xmenu->create_button ( "Exit", EXIT_MENU_ID, 'x', accel, "gtk-quit", "Exit TestTool", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	    } 

	  // Edit includes services for general editing
      xmenu = i_menus->create_pulldown ( "Edit", 'E', EX_EDIT_BAR );  
	  if (xmenu) 
	    {
	      accel = m_settings.GetString ( "/Menu/Edit Accelerators/Undo" );  
	      entry = xmenu->create_button ( "Undo", UNDO_MENU_ID, 'U',
				     accel, "gtk-undo", "Undo changes", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Edit Accelerators/Redo"  );  
	      entry = xmenu->create_button ( "Redo", REDO_MENU_ID, 'R',
				     accel, "gtk-redo", "Redo changes", EX_PATTR_ROLBL );
		  entry->set_enable(false);
	      xmenu->create_separator();
	      accel = m_settings.GetString ( "/Menu/Edit Accelerators/Cut" );  
	      entry = xmenu->create_button ( "Cut", CUT_MENU_ID, 't',
				     accel, "gtk-cut", "Cuts the selected region", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Edit Accelerators/Cut Line" );  
	      entry = xmenu->create_button ( "Cut Line", CUT_LINE_MENU_ID, 't',
				     accel, "", "Cuts the current line", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Edit Accelerators/Copy" );  
	      entry = xmenu->create_button ( "Copy", COPY_PRIMARY_MENU_ID, 'C',
				     accel, "gtk-copy", "Copies the selected region", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Edit Accelerators/Copy Line" );  
	      entry = xmenu->create_button ( "Copy Line", COPY_LINE_MENU_ID, 'C', 
				     accel, "", "Copies the current line", EX_PATTR_ROLBL );
          entry->set_enable(false);
          accel = m_settings.GetString ( "/Menu/Edit Accelerators/Duplicate Line" );  
          entry = xmenu->create_button ( "Duplicate Line", DUPLICATE_LINE_MENU_ID, 'D', 
                     accel, "", "Duplicates the current line", EX_PATTR_ROLBL );
		  entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Edit Accelerators/Paste" );  
		  entry = xmenu->create_button ( "Paste", PASTE_MENU_ID, 'P',
				     accel, "gtk-paste", "Pastes into region", EX_PATTR_ROLBL );
	      entry->set_enable(false);
          xmenu->create_separator();
          accel = m_settings.GetString ( "/Menu/Edit Accelerators/Cut Rectangle" );  
          entry = xmenu->create_button ( "Cut Rectangle", IDE_STC_RECT_CUT, 'u',
                     accel, "", "Cuts the selected rectangle region", EX_PATTR_ROLBL );
          entry->set_enable(false);
          accel = m_settings.GetString ( "/Menu/Edit Accelerators/Copy Rectangle" );  
          entry = xmenu->create_button ( "Copy Rectangle", IDE_STC_RECT_COPY, 'p',
                     accel, "", "Copies the selected rectangle region", EX_PATTR_ROLBL );
          entry->set_enable(false);
          accel = m_settings.GetString ( "/Menu/Edit Accelerators/Paste Rectangle" );  
          entry = xmenu->create_button ( "Paste Rectangle", IDE_STC_RECT_PASTE, 's',
                     accel, "", "Pastes into rectangle region", EX_PATTR_ROLBL );
          entry->set_enable(false);
          xmenu->create_separator();
          accel = m_settings.GetString ( "/Menu/Edit Accelerators/Comments" );  
          entry = xmenu->create_button ( "Comments...", COMMENTS_MENU_ID, 'o', 
              accel, "", "Edit object comments", EX_PATTR_ROLBL );
          entry->set_enable(false);
	      xmenu->create_separator();
	      accel = m_settings.GetString ( "/Menu/Edit Accelerators/Select All" );  
	      entry = xmenu->create_button ( "Select All", SELECTALL_MENU_ID, 'S', 
				     accel, "gtk-select-all", "Select all contents", EX_PATTR_ROLBL );
		  entry->set_enable(false);


		}
	    xmenu = i_menus->create_pulldown ( "Search", 'S', EX_SEARCH_BAR ); 
		if (xmenu)
		{
	      accel = m_settings.GetString ("/Menu/Search Accelerators/Find in files..." );  
	      entry = xmenu->create_button ( "Find in files...", FINDINFILES_MENU_ID, 'i',
				     accel, find_in_files_xpm, "Find a string in files", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Search Accelerators/Find..." );  
	      entry = xmenu->create_button ( "Find...", FIND_MENU_ID, 'F',
				     accel, find_xpm, "Find a string", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Search Accelerators/Find Again" );  
	      entry = xmenu->create_button ( "Find Again", FINDAGAIN_MENU_ID, 'A',
				     accel, find_again_xpm, "Find string Again", EX_PATTR_ROLBL );
	      entry->set_enable(false);
		  accel = m_settings.GetString ("/Menu/Search Accelerators/Find Again Backward" );  
	      entry = xmenu->create_button ( "Find Again Backward", FINDAGAINBACK_MENU_ID, 'A',
				     accel, find_again_xpm, "Find string backward Again", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Search Accelerators/Find Selection Next" );  
	      entry = xmenu->create_button ( "Find Selection Next", FINDSELECTIONNEXT_MENU_ID, 'H',
				     accel, find_again_xpm, "Find selection next", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Search Accelerators/Find Selection Prev" );  
	      entry = xmenu->create_button ( "Find Selection Prev", FINDSELECTIONPREV_MENU_ID, 'H',
				     accel, find_again_xpm, "Find selection prev", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Search Accelerators/Replace..." );  
	      entry = xmenu->create_button ( "Replace...", REPLACE_MENU_ID, 'R',
				     accel, "gtk-find-and-replace", "Replace text", EX_PATTR_ROLBL );
	      entry->set_enable(false);
 	      xmenu->create_separator();
	      accel = m_settings.GetString ("/Menu/Search Accelerators/Goto Line..." );  
	      entry = xmenu->create_button ( "Goto Line...", GOTO_MENU_ID, 'L',
				     accel, "gtk-spell-check", "Goto line number", EX_PATTR_ROLBL );
	      entry->set_enable(false);
		}
		xmenu = i_menus->create_pulldown ( "Panels", 'P', EX_TOOLS_BAR ); 
		if (xmenu)
		{
			entry = xmenu->create_cascade ( "ConcurrentTest Editor", TOOLS_CONCURRENT_EDITOR_ID, 'C',
						"ConcurrentTest Editors", SUBMENU_CONCURRENT_ID, EX_PATTR_ROLBL );
		  entry->set_enable(true);

			entry = xmenu->create_cascade ( "LimitTable Editor", TOOLS_LIMITTABLE_EDITOR_ID, 'L',
						"LimitTable Editors", SUBMENU_LIMITTABLE_ID, EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      entry = xmenu->create_cascade ( "Application Library", TOOLS_APP_LIB_ID, 'A',
					   "Application Library Editors", SUBMENU_APP_LIB_ID, EX_PATTR_ROLBL );
		  entry->set_enable(true);

	      entry = xmenu->create_cascade ( "Source Editor", TOOLS_SOURCE_FILE_ID, 'S',
					   "Source File Editors", SUBMENU_SOURCE_FILE_ID, EX_PATTR_ROLBL );
		  entry->set_enable(true);

	      entry = xmenu->create_cascade ( "FunctionCall Editor", TOOLS_FUNC_CALL_EDITOR_ID, 'F',
						"FunctionCall Editors", SUBMENU_FUNC_EDITOR_ID, EX_PATTR_ROLBL );
		  entry->set_enable(true);

              entry = xmenu->create_cascade ( "Wafer Descriptor Editor", TOOLS_WAFER_DESCRIPTOR_EDITOR_ID, 'F',
                                                "Wafer Descriptor Editors", SUBMENU_WFDES_EDITOR_ID, EX_PATTR_ROLBL );
                  entry->set_enable(true);

              entry = xmenu->create_cascade ( "Bin Editor", TOOLS_BIN_EDITOR_ID, 'F',
                                                "Bin Editors", SUBMENU_BIN_EDITOR_ID, EX_PATTR_ROLBL );
                  entry->set_enable(true);

         
		    entry = xmenu->create_cascade ( "Test Editor", TOOLS_TEST_EDITOR_ID, 'T',
						"Test Editors", SUBMENU_TEST_EDITOR_ID, EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      entry = xmenu->create_cascade ( "Data Analysis Editor",  TOOLS_PLOTWS, 'D',
						"Data Analysis Editors", SUBMENU_PLOTWS_ID, EX_PATTR_ROLBL );
	       entry->set_enable(true);

			entry = xmenu->create_cascade ( "DeviceSetup Editor",  TOOLS_DEVICE_SETUP_EDITOR_ID, 'P',
						"DeviceSetup Editors", SUBMENU_DEVICE_SETUP_EDITOR_ID, EX_PATTR_ROLBL );
	       entry->set_enable(true);

				 accel = m_settings.GetString ( "/Menu/Service Accelerators/Object Privacy Editor..." );
				 entry = xmenu->create_button ( "Object Privacy Editor...",  TOOLS_PRIVACY_EDITOR_ID, 'O',
						accel, "", "Object Privacy Editor...", EX_PATTR_ROLBL );
	       entry->set_enable(true);
		}
       xmenu = i_menus->create_pulldown ("Services", 'r', EX_SERVICES_BAR );
       if (xmenu)
        {
            accel = m_settings.GetString ( "/Menu/Service Accelerators/Export Release Program..." );
            entry = xmenu->create_button ( "Export Release Program...", SERVICE_EXPORT_ID, 'S',
                                           accel, "", "Export Release Program", EX_PATTR_ROLBL );
            entry->set_enable(true); // overriden later by ewDocManager::UpdateMenu

            accel = m_settings.GetString ( "/Menu/Service Accelerators/Test Method Specification..." );
            entry = xmenu->create_button ( "Test Method Specification...", SERVICE_TEST_METHOD_SPECIFICATION, 'S',
                                           accel, "", "Test Method Specification", EX_PATTR_ROLBL );
            entry->set_enable(true);

            accel = m_settings.GetString ( "/Menu/Service Accelerators/Set Default Objects..." );
            entry = xmenu->create_button ( "Set Default Objects...", SERVICE_SET_DEFAULT_OBJ_ID, 'S',
                                           accel, "", "Set Default Objects", EX_PATTR_ROLBL );
            entry->set_enable(true);

			// 151889 MEM 2014-02-20 
			accel = m_settings.GetString ( "/Menu/Service Accelerators/Set Qualified OS..." );
			entry = xmenu->create_button ("Set Qualified OS...", SERVICE_SET_QUALIFIED_ID, 'Q',
					  accel,"", "Set the OS this test program is qualified to run", EX_PATTR_ROLBL );
			entry->set_enable(true);

            accel = m_settings.GetString ( "/Menu/Service Accelerators/Record RF Frequency..." );
            entry = xmenu->create_button ( "Record RF Frequencies...", SERVICE_RECORD_FFF_ID, 'R',
                    accel, "", "Record RF Frequency Data", EX_PATTR_ROLBL );
            entry->set_enable(true);

            // DSP Frequency recorder
            accel = m_settings.GetString ( "/Menu/Service Accelerators/Record DSP Frequency..." );
            entry = xmenu->create_button ( "Record RF DSP Frequencies...", SERVICE_RECORD_DSP_ID, 'F',
                    accel, "", "Record DSP Frequency Data", EX_PATTR_ROLBL );
            entry->set_enable(true);

			// 151889 MEM 2014-02-20 Time to add a separator since we're getting quite a few services
			entry = xmenu->create_separator();

            // 146118  MEM 12-10-2012 - returned the BIFGroup menus accidentally removed by a bad rebase
            entry = xmenu->create_check ("BIFGroup Serial Mode", SERVICE_BIF_SERIAL_ID, 'I',
                                  "Force serial execution of sites in BIFGroups", false, EX_PATTR_ROLBL );
            entry->set_enable(true);
            entry = xmenu->create_check ("BIFGroup Debug Mode", SERVICE_BIF_DEBUG_ID, 'D',
                                   "Enable additional debug/characterization output in BIFGroups", false, EX_PATTR_ROLBL );
            entry->set_enable(true);

            entry = xmenu->create_check ("Performance Tuning",  SERVICE_PERF_TUNE_ID, 'P',  // 151024 add performance tuning
                                   "Enable for multithreaded operation of BIFs", false, EX_PATTR_ROLBL );
            entry->set_enable(true);

            entry = xmenu->create_check ( "Extended Validation", SERVICE_EXTVALIDATION_ID, 'E',
					  "Runs the Extended Validation service", false, EX_PATTR_ROLBL ); // 152370 stinger extended validation
            entry->set_enable(true);
            entry = xmenu->create_check ( "Disable All Compression", SERVICE_DISCOMPRESSION_ID, 'C',
                  "Disable All Compression service", false, EX_PATTR_ROLBL );  //161328 Add Disable All Compression check box
            entry->set_enable(true);
	    
        }
	   xmenu = i_menus->create_pulldown ( "View", 'V', EX_VIEW_BAR ); 
	   if (xmenu)
	    {
	      entry = xmenu->create_cascade ( "Display", DISPLAY_MENU_ID, 'D',
				      "Expression Display", SUBMENU_DISPLAY_ID, EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      entry = xmenu->create_check ("Tool Tips", ENABLE_TIPS_MENU_ID, 'S',
				   "Show Tool Tips", true, EX_PATTR_ROLBL );
	      entry->set_enable(true);
          entry = xmenu->create_check("Tag Name", ENABLE_TAGNAME_MENU_ID, 'T',
                   "Show Tag Name", false, EX_PATTR_ROLBL );
          entry->set_enable(false);
	      entry = xmenu->create_check ("Editor Line Numbers", LINENUMBERS_MENU_ID, 'L',
				   "Show Line Numbers", false, EX_PATTR_ROLBL );
 	      entry->set_enable(false);

	      entry = xmenu->create_separator();

	      accel = m_settings.GetString ("/Menu/View Accelerators/Forward" );  
	      entry = xmenu->create_button ( "Forward", FORWARD_MENU_ID, 'F',
				     accel, "gtk-go-forward", "Go forward in history", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/View Accelerators/Back" );  
	      entry = xmenu->create_button ( "Back", BACK_MENU_ID, 'B',
				     accel, "gtk-go-back", "Go back in history", EX_PATTR_ROLBL );
	      entry->set_enable(false);
 	      xmenu->create_separator();
              accel = m_settings.GetString ( "/Menu/View Accelerators/Zoom In");  
	      entry = xmenu->create_button ( "Zoom In", ZOOMIN_ID, 'I', 
				     accel, "gtk-zoom-in", "Zoom in", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/View Accelerators/Zoom Out" );  
	      entry = xmenu->create_button ( "Zoom Out", ZOOMOUT_ID, 'O', 
				     accel, "gtk-zoom-out", "Zoom out", EX_PATTR_ROLBL );
	      entry->set_enable(false);
 	      xmenu->create_separator();

	      accel = m_settings.GetString ("/Menu/View Accelerators/Expand All" );  
	      entry = xmenu->create_button ( "Expand All", EXPAND_ALL_ID, 'E', 
				     accel, "", "Exapnd active outline", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/View Accelerators/Collapse All" );  
	      entry = xmenu->create_button ( "Collapse All", COLLAPSE_ALL_ID, 'C', 
				     accel, "", "Collapse active outline", EX_PATTR_ROLBL );
	      entry->set_enable(false);

 	      xmenu->create_separator();
          accel = m_settings.GetString ("/Menu/View Accelerators/Next Editor" );  
	      entry = xmenu->create_button ( "Next Editor", NEXT_TAB, 'N', 
				     accel, "gtk-go-forward", "Goes to the next editor", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/View Accelerators/Previous Editor" );  
	      entry = xmenu->create_button ( "Previous Editor", PREV_TAB, 'P', 
				     accel, "gtk-go-back", "Goes to the previous editor", EX_PATTR_ROLBL );
		  entry->set_enable(false);
	 }
	  
	  xmenu = i_menus->create_pulldown ( "Build", 'B', EX_BUILD_BAR ); 
	  if (xmenu)
	    {
	      accel = m_settings.GetString ("/Menu/Build Accelerators/Build" );  
	      entry = xmenu->create_button ( "Build", BUILD_BUILD_ID, 'B', 
				   accel, "gtk-convert", "Build all dirty Application Libraries", EX_PATTR_ROLBL );
		  entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Build Accelerators/Force" );  
	      entry = xmenu->create_button ( "Force", BUILD_FORCE_ID, 'F', 
				   accel, "", "Force a rebuild on all Application Libraries", EX_PATTR_ROLBL );
		  entry->set_enable(false);
		  accel = m_settings.GetString ( "/Menu/Build Accelerators/Cancel" );  
	      entry = xmenu->create_button ( "Cancel", BUILD_CANCEL_ID, 'C', 
				   accel, "", "Cancel a rebuild on all Application Libraries", EX_PATTR_ROLBL );
		  entry->set_enable(false);
          accel = m_settings.GetString ("/Menu/Build Accelerators/Reload" );  
          entry = xmenu->create_button ( "Reload", BUILD_RELOAD_ID, 'R',
                   accel, "", "Force a reload on all Application Libraries", EX_PATTR_ROLBL );
          entry->set_enable(false);
          entry = xmenu->create_cascade ( "Set Library Type", LIBRARY_MENU_ID, 'L',
                  "Library Build Type", SUBMENU_LIBRARY_ID, EX_PATTR_ROLBL );
          entry->set_enable(true);
          entry = xmenu->create_cascade ( "Validate Application Libraries", VALIDATE_MENU_ID, 'V',
                  "Library Validations", SUBMENU_VALIDATE_ID, EX_PATTR_ROLBL );
          entry->set_enable(true);
 
          // 135693 
          xmenu->create_separator();      
          accel = m_settings.GetString ( "/Menu/Build Accelerators/GlobalPaths" );  
          entry = xmenu->create_button ( "Set Global Paths", GLOBAL_PATH_MENU_ID, 'G',
                   accel, global_search_paths_xpm, "Edit the Global Search Paths", EX_PATTR_ROLBL );
          entry->set_enable(true);
	  }

	xmenu = i_menus->create_pulldown ( "Debug", 'D', EX_DEBUG_BAR );
    if (xmenu) 
    {
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Start" );  
	      entry = xmenu->create_button ( "Start", DEBUG_START_ID, 'S', 
				     accel, "gtk-execute", "Start Source Debugger", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Quit" );  
	      entry = xmenu->create_button ( "Quit", DEBUG_QUIT_ID, 'Q', 
				     accel, "gtk-close", "Quit Debugging", EX_PATTR_ROLBL );
	      entry->set_enable(false);
 	      xmenu->create_separator();
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Run or Continue" );  
	      entry = xmenu->create_button ( "Next Breakpoint", DEBUG_RUN_ID, 'R', 
				     accel, debugstart_xpm, "Run Debugger to next breakpoint", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Next Line" );  
	      entry = xmenu->create_button ( "Next Line", DEBUG_STEPOVER_ID, 'N', 
				     accel, debugnext_xpm, "Step Over the next line", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Debug Accelerators/Step Into");  
	      entry = xmenu->create_button ( "Step Into", DEBUG_STEPINTO_ID, 'I', 
				     accel,  debugstep_xpm, "Step Into code" , EX_PATTR_ROLBL);
	      entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Debug Accelerators/Step Out");  
	      entry = xmenu->create_button ( "Step Out", DEBUG_STEPOUT_ID, 'S', 
				     accel, debugfinish_xpm, "Step Out", EX_PATTR_ROLBL );
 	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Stack Up" );  
	      entry = xmenu->create_button ( "Stack Up", DEBUG_STACK_UP_ID, 'U', 
				     accel,  debugstkup_xpm, "Move up the stack", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Stack Down" );  
	      entry = xmenu->create_button ( "Stack Down", DEBUG_STACK_DOWN_ID, 'D', 
				     accel, debugstkdn_xpm, "Move down the stack", EX_PATTR_ROLBL );
 	      entry->set_enable(false);
	      xmenu->create_separator();
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Print Value..." );  
	      entry = xmenu->create_button ( "Print Value...", DEBUG_PRINT_ID, 'P', 
				     accel, "gtk-print", "Debugger print a variable", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Move Execution Pointer" );  
	      entry = xmenu->create_button ( "Move Execution Pointer", DEBUG_RUN_PC, 'M', 
				     accel, debugmep_xpm, "Debugger move Execution Pointer", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Run to Line" );  
	      entry = xmenu->create_button ( "Run to Line", DEBUG_RUN_LINE, 'R', 
				     accel, debugrtl_xpm, "Debugger run to current line", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Active Line" );  //134657
	      entry = xmenu->create_button ( "Active Line", DEBUG_ACTIVELINE_ID, 'A', 
				     accel, debugaline_xpm, "Go to current line", EX_PATTR_ROLBL );
	      entry->set_enable(false);

	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Debug Log" );  
	      entry = xmenu->create_button ( "SureTest Debug Toggle", DEBUG_SURETEST_LOG_ID, ' ', 
				     accel, traceOnXPM, "Toggle SureTest Debug logging", EX_PATTR_ROLBL );
	      entry->set_enable(false);

	      accel = m_settings.GetString ("/Menu/Debug Accelerators/Immediate" );
	      entry = xmenu->create_button ( "Immediate", DEBUG_IMMEDIATE_ID, ' ', 
				     accel, debugimmed_xpm, "Start the debugger to enable Immediate Mode", EX_PATTR_ROLBL );
		  entry->set_enable(false);

		  xmenu->create_separator();
	      entry = xmenu->create_cascade ( "Remote Debug Session", REMOTE_DEBUG_MENU_ID, ' ',
				      "Enable or end remote debug", SUBMENU_REMOTE_DEBUG_ID, EX_PATTR_ROLBL );
	      entry->set_enable(true);
    }

	  xmenu = i_menus->create_pulldown ( "Test", 'T', EX_TEST_BAR );
	  if (xmenu)
	    {
	      accel = m_settings.GetString ( "/Menu/Test Accelerators/Parameter Check");  
	      entry = xmenu->create_button ( "Parameter Check", TEST_PARAMCHECK_ID, 'P', 
				     accel, "", "Parameter Check the current Test", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ( "/Menu/Test Accelerators/Initialize");  
	      entry = xmenu->create_button ( "Initialize", TEST_INITIALIZE_ID, 'I', 
				     accel, "", "Initialize the current Test", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Test Accelerators/Reset" );  
	      entry = xmenu->create_button ( "Reset", TEST_RESET_ID, 'R', 
				     accel, "", "Reset Unison", EX_PATTR_ROLBL );
	      entry->set_enable(false);
	      accel = m_settings.GetString ("/Menu/Test Accelerators/Execute" );  
	      entry = xmenu->create_button ( "Execute", TEST_EXECUTE_ID, 'E', 
				     accel, start_icon_xpm, "Execute the current Test or FunctionCall", EX_PATTR_ROLBL );
		  entry->set_enable(false);
		  xmenu->create_separator();

      accel = m_settings.GetString ("/Menu/Test Accelerators/StartTestProgram" );  
      entry = xmenu->create_button ( "Start Test Program", TEST_START_ID, 'S', 
           accel, start_prog_small_xpm, "Run the test program", EX_PATTR_ROLBL );
      entry->set_enable(false);
	    }
	 
	  xmenu = i_menus->create_pulldown ( "Window", 'W', EX_WINDOWS_BAR ); 
	  if (xmenu)
	    {
	      entry = xmenu->create_cascade ( "Toolbars", TOOLBAR_MENU_ID, 'T',
				      "Show Toolbars", SUBMENU_TOOLBARS_ID, EX_PATTR_ROLBL );
	      entry->set_enable(true);

	      entry = xmenu->create_check ( "Show Browsers", WINDOW_SHOW_BROWSERS, 'B', 
					 "Shows the Browsers window", true , EX_PATTR_ROLBL );
  		  entry->set_enable(true);
        entry->set_checked(true);

	      entry = xmenu->create_check ( "Show Immediate Mode", WINDOW_SHOW_IMMEDIATE, ' ', 
					 "Start the debugger to enable Immediate Mode", true , EX_PATTR_ROLBL );
  		  entry->set_enable(true);
        entry->set_checked(false);

		 xmenu->create_separator();// 130678 MEM 2013-11-08

	      entry = xmenu->create_button ( "Default Layout", WINDOW_RESTORE_WINDOWS, 'L', // 130678 MEM 2013-11-08
				     "", "", "Restores the default window layout", EX_PATTR_ROLBL );
	      entry->set_enable(true);

		  
	      entry = xmenu->create_button ( "Save Layout", WINDOW_SAVE_LAYOUT, 'S', // 130678 MEM 2013-11-08
				    "", "", "Saves the inital window layout", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	    }

	  xmenu = i_menus->create_pulldown ( "Options", 'O', EX_OPTIONS_BAR ); 
	  if (xmenu)
	    {
          accel = m_settings.GetString ( "/Menu/Options Accelerators/Save Geometry" );
          entry = xmenu->create_button ( "Save Geometry", SAVE_GEO_MENU_ID, 'G',
                     accel, "", "Save Geometry", EX_PATTR_ROLBL );
          entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/Options Accelerators/Preferences..." );  
	      entry = xmenu->create_button ( "Preferences...", OPTIONS_IDE_ID, 'C', 
				     accel, "gtk-preferences", "Preferences", EX_PATTR_ROLBL );	      
	      entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/Options Accelerators/Configure Menus..." );  
	      entry = xmenu->create_button ( "Configure Menus...", OPTIONS_MENU_ID, 'M', 
				     accel, menu_preferences_xpm, "Configure Menu key definitions", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	    }

	  xmenu = i_menus->create_pulldown ( "Help", 'H', EX_HELP_BAR );
	  if (xmenu)
	    {
	      accel = m_settings.GetString ( "/Menu/Help Accelerators/Test Tool Help..." );  
	      entry = xmenu->create_button ( "Test Tool Help...", ON_TOOL_MENU_ID, 'I', 
				     accel, "gtk-help", "Test Tool Help", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      accel = m_settings.GetString ("/Menu/Help Accelerators/Unison Help..."  );  
	      entry = xmenu->create_button ( "Unison Help...", ON_ENVISION_MENU_ID, 'L', 
				     accel, "gtk-index", "Unison Help", EX_PATTR_ROLBL );
	      entry->set_enable(true);
        accel = m_settings.GetString ("/Menu/Help Accelerators/Syntax Help..."  );  
        entry = xmenu->create_button ( "Syntax Help...", ON_SYNTAX_MENU_ID, 'S', 
              accel, "", "Syntax Help", EX_PATTR_ROLBL );
        entry->set_enable(true);
 	      xmenu->create_separator();
        accel = m_settings.GetString ( "/Menu/Help Accelerators/What's This?" );  
	      entry = xmenu->create_button ( "What's This?", WHATS_THIS_MENU_ID, 'W', 
				     accel, "", "", EX_PATTR_ROLBL );
	      entry->set_enable(false);
 	      xmenu->create_separator();
	      accel = m_settings.GetString ("/Menu/Help Accelerators/About Test Tool..."  );  
	      entry = xmenu->create_button ( "About Test Tool...", VERSION_MENU_ID, 'A', 
				     accel, "", "About Test Tool", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	    }

	  xmenu = i_menus->create_submenu ( "New", SUBMENU_NEW_ID );
	  if (xmenu)
	    {
	      accel = m_settings.GetString ( "/Menu/New Accelerators/File..." );  
	      entry = xmenu->create_button ( "File...", NEW_FILE_MENU_ID, 'F', 
				     accel, "gtk-new", "Create a new file", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/New Accelerators/Object..." );  
	      entry = xmenu->create_button ( "Object...", NEW_OBJECT_MENU_ID, 'O', 
				     accel, object_new_xpm, "Create a new object", EX_PATTR_ROLBL );
	      entry->set_enable(true);
		   
	    }
	  
	  xmenu = i_menus->create_submenu ( "Open", SUBMENU_OPEN_ID );
	  if (xmenu)
	    {
	      accel = m_settings.GetString ( "/Menu/Open Accelerators/File..." );  
	      entry = xmenu->create_button ( "File...", OPEN_FILE_MENU_ID, 'F', 
				     accel, "gtk-open", "Open an existing file", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/Open Accelerators/Object..." );  
	      entry = xmenu->create_button ( "Object...", OPEN_OBJECT_MENU_ID, 'O', 
				     accel, object_open_xpm, "Open an existing object", EX_PATTR_ROLBL );
	      entry->set_enable(true);
		 
	    }

	  xmenu = i_menus->create_submenu ( "Overlay", SUBMENU_OVERLAY_ID );
	  if (xmenu)
	    {
	      accel = m_settings.GetString ( "/Menu/Overlay Accelerators/File..." );  
	      entry = xmenu->create_button ( "File...", OVERLAY_FILE, 'F', 
				     accel, "gtk-open", "Overlay a file", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/Overlay Accelerators/Selected..." );  
	      entry = xmenu->create_button ( "Selected Objects...", OVERLAY_SELECTED, 'O', 
				     accel, object_open_xpm, "Overlay the selected objects", EX_PATTR_ROLBL );
	      entry->set_enable(true);
	    }
// 144051 vsargsya 2013-07-03
	  xmenu = i_menus->create_submenu ( "Export", SUBMENU_EXPORT_ID );
	 if (xmenu)
	   {
		 accel = m_settings.GetString ( "/Menu/Export Accelerators/Binary..." );  
		 entry = xmenu->create_button ( "Binary...", EXPORT_BINARY_MENU_ID, 'B', 
					accel, "", "Export to Binary file", EX_PATTR_ROLBL );
		 entry->set_enable(false);

		 accel = m_settings.GetString ( "/Menu/Export Accelerators/Csv..." );  
		 entry = xmenu->create_button ( "CSV...", EXPORT_CSV_MENU_ID, 'C', 
					accel, "", "Export to CSV file", EX_PATTR_ROLBL );
		 entry->set_enable(false);

		 accel = m_settings.GetString ( "/Menu/Export Accelerators/Awav..." );  
		 entry = xmenu->create_button ( "AWAV...", EXPORT_AWAV_MENU_ID, 'A', 
					accel, "", "Export to AWAV file", EX_PATTR_ROLBL );
		 entry->set_enable(false);
	   }

	  xmenu = i_menus->create_submenu ( "Display", SUBMENU_DISPLAY_ID );
	  if (xmenu)
	    {
	      entry = xmenu->create_radio ( "Value", VALUE_MENU_ID, 'V', 
				    "Value", true, EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      entry = xmenu->create_radio ( "Expression", EXPR_MENU_ID, 'E', 
				    "Expression", false, EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      entry = xmenu->create_radio ( "MultiValue", MVALUE_MENU_ID, 'M', 
				    "MultiValue", false, EX_PATTR_ROLBL );
	      entry->set_enable(true);
	      entry = xmenu->create_radio ( "MultiRange", MRANGE_MENU_ID, 'R', 
				    "MultiRange", false, EX_PATTR_ROLBL );
	      entry->set_enable(true);
 	    }

    xmenu = i_menus->create_submenu ( "Set All Library Build Type", SUBMENU_LIBRARY_ID );
      if (xmenu)
        {
          accel = m_settings.GetString ( "/Menu/Build Accelerators/Optimize" );  
          entry = xmenu->create_button ( "Optimized", BUILD_OPTIMIZE_ID, 'O', 
                                         accel, "", "Set all Application Libraries to be optimized build type", 
                                         EX_PATTR_ROLBL );
          entry->set_enable(false);

          accel = m_settings.GetString ("/Menu/Build Accelerators/Debug" );  
          entry = xmenu->create_button ( "Debug", BUILD_DEBUG_ID, 'D', 
                                         accel, "", "Set all Application Libraries to be debug build type", 
                                         EX_PATTR_ROLBL );
          entry->set_enable(false);
        }

    xmenu = i_menus->create_submenu ( "Validate Application Libraries", SUBMENU_VALIDATE_ID );
      if (xmenu)
        {
          accel = m_settings.GetString ( "/Menu/Build Accelerators/Optimize" );  
          entry = xmenu->create_button ( "Duplicate Symbols", VALIDATE_DUPLICATES_ID, 'O', 
                                         accel, "", "Check Application Libraries for duplicated symbols", 
                                         EX_PATTR_ROLBL );
          entry->set_enable(false);
        }

    xmenu = i_menus->create_submenu ( "Source Editors", SUBMENU_SOURCE_FILE_ID, 'S' );
	  if (xmenu)
	  {
	      accel = m_settings.GetString ( "/Menu/Source Editors Accelerators/New..." );  
	      entry = xmenu->create_button ( "New...", TOOLS_NEW_SOURCE_ID, 'N', 
					  accel, "gtk-new", "Create a new source file", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/Source Editors Accelerators/Open..." );  
	      entry = xmenu->create_button ( "Open...", TOOLS_OPEN_SOURCE_ID, 'O', 
					   accel, "gtk-open", "Open an existing source file", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	  }

	  xmenu = i_menus->create_submenu ( "FunctionCall Editors", SUBMENU_FUNC_EDITOR_ID, 'F' );
	  if (xmenu)
	  {
	      accel = m_settings.GetString ( "/Menu/FunctionCall Editors Accelerators/New..." );  
	      entry = xmenu->create_button ( "New...", TOOLS_NEW_FUNC_ID, 'N', 
					  accel, object_new_xpm, "Create a new FunctionCall object", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/FunctionCall Editors Accelerators/Open..." );  
	      entry = xmenu->create_button ( "Open...", TOOLS_OPEN_FUNC_ID, 'O', 
					   accel, object_open_xpm, "Open an existing FunctionCall object", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	  }

          xmenu = i_menus->create_submenu ( "Test Editors", SUBMENU_TEST_EDITOR_ID, 'T' );
	  if (xmenu)
	  {
	      accel = m_settings.GetString ( "/Menu/Test Editors Accelerators/New..." );  
	      entry = xmenu->create_button ( "New...", TOOLS_NEW_TEST_ID, 'N', 
					accel, object_new_xpm, "Create a new Test object", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/Test Editors Accelerators/Open..." );  
	      entry = xmenu->create_button ( "Open...", TOOLS_OPEN_TEST_ID, 'O', 
					 accel, object_open_xpm, "Open an existing Test object", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	  }

	  xmenu = i_menus->create_submenu ( "Application Library", SUBMENU_APP_LIB_ID, 'A' );
	   if (xmenu)
	   {
	      accel = m_settings.GetString ("/Menu/Application Library Accelerators/New..."  );  
	      entry = xmenu->create_button ( "New...", TOOLS_NEW_APP_LIB_ID, 'N', 
					 accel, object_new_xpm, "Create a new Application Library object", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	      accel = m_settings.GetString ( "/Menu/Application Library Accelerators/Open..." );  
	      entry = xmenu->create_button ( "Open...", TOOLS_OPEN_APP_LIB_ID, 'O', 
					  accel, object_open_xpm, "Open an existing Application Library object", EX_PATTR_ROLBL );
		  entry->set_enable(true);
	   }

	  xmenu = i_menus->create_submenu ( "Data Analysis Editor", SUBMENU_PLOTWS_ID, 'D' );
	   if (xmenu)
	   {
	      accel = "";  
	      entry = xmenu->create_button ( "Data Analysis",  SUBMENU_PLOTWSA_ID, 'D', 
					 accel, object_new_xpm, "Open Data Analysis panel", EX_PATTR_ROLBL );
 	   }



	   xmenu = i_menus->create_submenu ( "LimitTable Editors", SUBMENU_LIMITTABLE_ID, 'A' );
		if (xmenu)
		{
		   accel = m_settings.GetString ("/Menu/Application Library Accelerators/New..."  );  
		   entry = xmenu->create_button ( "New...", TOOLS_NEW_LIMITTABLE_ID, 'N', 
					  accel, object_new_xpm, "Create a new LimitTable object", EX_PATTR_ROLBL );
		   entry->set_enable(true);
		   accel = m_settings.GetString ( "/Menu/Application Library Accelerators/Open..." );  
		   entry = xmenu->create_button ( "Open...", TOOLS_OPEN_LIMITTABLE_ID, 'O', 
					   accel, object_open_xpm, "Open an existing LimitTable object", EX_PATTR_ROLBL );
		   entry->set_enable(true);
		}

    xmenu = i_menus->create_submenu ( "ConcurrentTest Editors", SUBMENU_CONCURRENT_ID, 'C' );
    if (xmenu)
    {
       accel = m_settings.GetString ("/Menu/ConcurrentTest/New..."  );  
       entry = xmenu->create_button ( "New...", TOOLS_NEW_CONCURRENT_ID, 'N', 
            accel, object_new_xpm, "Create a new ConcurrentTest object", EX_PATTR_ROLBL );
       entry->set_enable(true);
       accel = m_settings.GetString ( "/Menu/ConcurrentTest/Open..." );  
       entry = xmenu->create_button ( "Open...", TOOLS_OPEN_CONCURRENT_ID, 'O', 
             accel, object_open_xpm, "Open an existing ConcurrentTest object", EX_PATTR_ROLBL );
       entry->set_enable(true);
    }

	xmenu = i_menus->create_submenu ( "DeviceSetup Editors", SUBMENU_DEVICE_SETUP_EDITOR_ID, 'P' );
	if (xmenu)
	{
		accel = m_settings.GetString ( "/Menu/DeviceSetup Accelerators/New..." );  
		entry = xmenu->create_button ( "New...", TOOLS_NEW_DEVICE_SETUP_ID, 'N', 
				accel, object_new_xpm, "Create a new DeviceSetup object", EX_PATTR_ROLBL );
		entry->set_enable(true);
		accel = m_settings.GetString ( "/Menu/DeviceSetup Accelerators/Open..." );  
		entry = xmenu->create_button ( "Open...", TOOLS_OPEN_DEVICE_SETUP_ID, 'O', 
					accel, object_open_xpm, "Open an existing DeviceSetup object", EX_PATTR_ROLBL );
		entry->set_enable(true);
	}

    xmenu = i_menus->create_submenu ( "Remote Debug Session", SUBMENU_REMOTE_DEBUG_ID );
    if (xmenu)
    {
		accel = "";
       	entry = xmenu->create_button ( "Enable", REMOTE_DEBUG_ENABLE_ID, 'N', 
            accel, "", "Enable Remote Debug", EX_PATTR_ROLBL );
       	entry->set_enable(true);
        entry = xmenu->create_button ( "End", REMOTE_DEBUG_DISABLE_ID, 'D', 
             accel, "", "End Remote Debug", EX_PATTR_ROLBL );
        entry->set_enable(true);
    }

	   xmenu = i_menus->create_submenu ( "Toolbars", SUBMENU_TOOLBARS_ID );  
	  if (xmenu)
	    {
	      if (i_tools) // search the toolbar manager for created toolbars, shown states
		{          // the submenu entries are not uniquely named anymore.
		  int ii=0; 
		  ex_base_menu *tbx = NULL;
		  for ( ii=0; ii < i_tools->num(); ii++ )
		    {
		      tbx = i_tools->get_base_menu(ii);
		      if (tbx)
			{
			  entry = xmenu->create_check ( tbx->get_label(), TOOLBAR_DYNAMIC_ID+1+ii, 0, tbx->get_label(), tbx->get_shown(), EX_PATTR_ROLBL );
			  entry->set_enable(true);
			}
		    }
		} 
 	    }

	  i_menus->set_manager ( GetMenuBar() );
	  i_menus->build_manager(); // make it real

	  exIdHandles mcontrols;
	  i_menus->get_control_handles ( mcontrols );
	  int nn = 0;
	  for ( nn=0;  nn<(int)mcontrols.GetCount(); nn++ )
      Connect( mcontrols[nn], wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));

	  for ( nn=TOOLS_APP_LIB_DYNAMIC; nn<TOOLS_APP_LIB_END; nn++ ) // and do recent files/objects ids too
	      Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
    for ( nn=TOOLS_SOURCE_DYNAMIC; nn<TOOLS_SOURCE_END; nn++ ) // and do recent files/objects ids too
         Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
    for ( nn=TOOLS_TEST_DYNAMIC; nn<TOOLS_TEST_END; nn++ ) // and do recent files/objects ids too
         Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
    for ( nn=TOOLS_FUNC_DYNAMIC; nn<TOOLS_FUNC_END; nn++ ) // and do recent files/objects ids too
         Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
    for ( nn=TOOLS_WFDES_DYNAMIC; nn<TOOLS_WFDES_END; nn++ ) // and do recent files/objects ids too
          Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
    for ( nn=TOOLS_BIN_DYNAMIC; nn<TOOLS_BIN_END; nn++ ) // and do recent files/objects ids too
           Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
	for ( nn=TOOLS_LIMITTABLE_DYNAMIC; nn<TOOLS_LIMITTABLE_END; nn++ ) // and do recent files/objects ids too
		Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));

    // 04-02-2012 142001 MEM added so we can actually use the concurrent test panels menus.
     for ( nn=TOOLS_CONCURRENT_DYNAMIC; nn<TOOLS_CONCURRENT_END; nn++ ) // and do recent files/objects ids too
       Connect( nn, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));

	  //  i_menus->save_xml ( stdout );
	}
      m_docManager->SetMenuManagers ( i_menus, i_tools, NULL ); 
#ifdef DEBUGSPAM
#endif
    }

  // let config take care of these...
  ConfigToolbars();

  wxMenuBar *mymb = GetMenuBar();
  if (mymb) // fix menu checkboxes per config state
  {
    mymb->Check (ENABLE_TIPS_MENU_ID, m_settings.GetBool (wxT("/Appearance/ToolTips/Enable")));
    SetShowToolTips(mymb->IsChecked(ENABLE_TIPS_MENU_ID));    
  }


  return 0;  
}




IdeMenuManager::IdeMenuManager() 
: ex_menubar_manager(IDE_IDEMENUBAR)
{
  initApplicationMenus();
}

/** Called during construction to define the most basic
 *  always on menus
*/
void IdeMenuManager::initApplicationMenus()
{
  /// TODO: turn this into a table!
  m_applicationMenuIds.Add(NEW_MENU_ID);
  m_applicationMenuIds.Add(OPEN_MENU_ID);
  m_applicationMenuIds.Add(SCREENSHOT_MENU_ID);
  m_applicationMenuIds.Add(NEW_FILE_MENU_ID);
  m_applicationMenuIds.Add(OPEN_FILE_MENU_ID);
  m_applicationMenuIds.Add(OPEN_OBJECT_MENU_ID);

  m_applicationMenuIds.Add(OVERLAY_MENU_ID);
  m_applicationMenuIds.Add(OVERLAY_FILE);  

  m_applicationMenuIds.Add(VERSION_MENU_ID);
  m_applicationMenuIds.Add(EXIT_MENU_ID);
  m_applicationMenuIds.Add(FINDINFILES_MENU_ID);
  m_applicationMenuIds.Add(SAVE_GEO_MENU_ID);
  m_applicationMenuIds.Add(OPTIONS_IDE_ID);
  m_applicationMenuIds.Add(OPTIONS_MENU_ID);
  m_applicationMenuIds.Add(TOOLS_SOURCE_FILE_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_SOURCE_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_SOURCE_ID);
  m_applicationMenuIds.Add( TOOLS_SOURCE_DYNAMIC);  

  m_applicationMenuIds.Add( TOOLS_TEST_EDITOR_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_TEST_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_TEST_ID);  
  m_applicationMenuIds.Add( TOOLS_TEST_DYNAMIC);  

  m_applicationMenuIds.Add( TOOLS_FUNC_CALL_EDITOR_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_FUNC_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_FUNC_ID);
  m_applicationMenuIds.Add( TOOLS_FUNC_DYNAMIC);  

  m_applicationMenuIds.Add( TOOLS_WAFER_DESCRIPTOR_EDITOR_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_WFDES_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_WFDES_ID);
  m_applicationMenuIds.Add( TOOLS_WFDES_DYNAMIC);  

  m_applicationMenuIds.Add( TOOLS_BIN_EDITOR_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_BIN_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_BIN_ID);
  m_applicationMenuIds.Add( TOOLS_BIN_DYNAMIC);  

  m_applicationMenuIds.Add( TOOLS_APP_LIB_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_APP_LIB_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_APP_LIB_ID);  
  m_applicationMenuIds.Add( TOOLS_APP_LIB_DYNAMIC);

  m_applicationMenuIds.Add( TOOLS_LIMITTABLE_EDITOR_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_LIMITTABLE_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_LIMITTABLE_ID);  
  m_applicationMenuIds.Add( TOOLS_LIMITTABLE_DYNAMIC);

  m_applicationMenuIds.Add( TOOLS_CONCURRENT_EDITOR_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_CONCURRENT_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_CONCURRENT_ID);  
  m_applicationMenuIds.Add( TOOLS_CONCURRENT_DYNAMIC);

  m_applicationMenuIds.Add( TOOLS_DEVICE_SETUP_EDITOR_ID);  
  m_applicationMenuIds.Add( TOOLS_NEW_DEVICE_SETUP_ID);  
  m_applicationMenuIds.Add( TOOLS_OPEN_DEVICE_SETUP_ID);  
  m_applicationMenuIds.Add( TOOLS_DEVICE_SETUP_DYNAMIC);

  m_applicationMenuIds.Add( TOOLS_PLOTWS );
  m_applicationMenuIds.Add( SUBMENU_PLOTWS_ID);
  m_applicationMenuIds.Add( SUBMENU_PLOTWSA_ID);
  m_applicationMenuIds.Add( SUBMENU_PLOTWSB_ID);
  m_applicationMenuIds.Add( SUBMENU_PLOTWSC_ID );
  m_applicationMenuIds.Add( SUBMENU_PLOTWSD_ID );
  m_applicationMenuIds.Add( SUBMENU_PLOTWSE_ID);
  m_applicationMenuIds.Add( SUBMENU_PLOTWSF_ID );
  m_applicationMenuIds.Add( SUBMENU_PLOTWSG_ID );

	m_applicationMenuIds.Add( TOOLS_PRIVACY_EDITOR_ID );

  m_applicationMenuIds.Add(DISPLAY_MENU_ID);
  m_applicationMenuIds.Add(VALUE_MENU_ID);  
  m_applicationMenuIds.Add(EXPR_MENU_ID);  
  m_applicationMenuIds.Add(MVALUE_MENU_ID);  
  m_applicationMenuIds.Add(MRANGE_MENU_ID);


  m_applicationMenuIds.Add(ENABLE_TIPS_MENU_ID);
  m_applicationMenuIds.Add(ENABLE_TAGNAME_MENU_ID);
  m_applicationMenuIds.Add( TOOLBAR_MENU_ID );
  m_applicationMenuIds.Add( WINDOW_SHOW_BROWSERS);  
  m_applicationMenuIds.Add( WINDOW_RESTORE_WINDOWS); // 130678 MEM 2013-11-08
  m_applicationMenuIds.Add( WINDOW_SAVE_LAYOUT);// 130678 MEM 2013-11-08

  m_applicationMenuIds.Add(TEST_RESET_ID);
  m_applicationMenuIds.Add(DEBUG_SURETEST_LOG_ID);

  m_applicationMenuIds.Add(DEBUG_BRKPT_VIEW_ID);
  m_applicationMenuIds.Add(ON_TOOL_MENU_ID); // 130006
  m_applicationMenuIds.Add(ON_ENVISION_MENU_ID);
  m_applicationMenuIds.Add(ON_SYNTAX_MENU_ID);
  m_applicationMenuIds.Add(WHATS_THIS_MENU_ID); // 126465

  m_applicationMenuIds.Add(SERVICE_RECORD_FFF_ID);
  m_applicationMenuIds.Add(SERVICE_RECORD_DSP_ID);
  m_applicationMenuIds.Add(SERVICE_SET_DEFAULT_OBJ_ID);
  m_applicationMenuIds.Add(SERVICE_BIF_SERIAL_ID);
  m_applicationMenuIds.Add(SERVICE_BIF_DEBUG_ID);
  m_applicationMenuIds.Add(SERVICE_SET_QUALIFIED_ID);
  m_applicationMenuIds.Add(SERVICE_PERF_TUNE_ID);       // 151024 add performance tuning 
  m_applicationMenuIds.Add(SERVICE_EXTVALIDATION_ID ); // 152370 stinger extended validation 
  m_applicationMenuIds.Add(SERVICE_DISCOMPRESSION_ID ); //161328 Add Disable All Compression check box

  m_applicationMenuIds.Add(GLOBAL_PATH_MENU_ID); // 135693 MEM 2011-06-30

// 144051 vsargsya 2013-05-17
  m_applicationMenuIds.Add(EXPORT_AWAV_MENU_ID);
// 144051 vsargsya 2013-07-03
  m_applicationMenuIds.Add(EXPORT_CSV_MENU_ID);  
  m_applicationMenuIds.Add(EXPORT_BINARY_MENU_ID);  
}

exIdHandles IdeMenuManager::GetApplicationMenuIds() 
{
  return m_applicationMenuIds;
} ///< reaches into the acutal application to get the always on menus







// =============================================================================
// menu editor 126103
// =============================================================================
#define NUM_MENU_MENUS 128
#define NUM_MENU_COLS 4

#include <wx/settings.h>
// FIXME these checkbox size calculations are really ugly...
// between checkmark and box (from grid.cpp)
static const wxCoord wxGRID_CHECKMARK_MARGIN = 2;

class menuCellAttrProvider;
class menuGridTable;

// make a better looking bool display, like the ltx spreadsheet
class anotherBoolRenderer : public wxGridCellBoolRenderer
{
public:
  virtual void Draw(wxGrid& grid,
		    wxGridCellAttr& attr,
		    wxDC& dc,
		    const wxRect& rect,
		    int row, int col,
		    bool isSelected);
  virtual wxGridCellRenderer *Clone() const { return new anotherBoolRenderer; }
};
                                                                                       
 
/// make a better looking checkmark... 
void anotherBoolRenderer::Draw(wxGrid& grid,
			       wxGridCellAttr& attr,
			       wxDC& dc,
			       const wxRect& rect,
			       int row, int col,
			       bool isSelected)
{
  wxGridCellRenderer::Draw(grid, attr, dc, rect, row, col, isSelected);
  
  // draw a check mark in the centre (ignoring alignment - TODO)
  wxSize size = GetBestSize(grid, attr, dc, row, col);
  
  // don't draw outside the cell
  wxCoord minSize = wxMin(rect.width, rect.height);
  if ( size.x >= minSize || size.y >= minSize )
    {
      // and even leave (at least) 1 pixel margin
      size.x = size.y = minSize - 2;
    }
  
  // draw a border around checkmark
  int vAlign=0, hAlign=0;
  attr.GetAlignment(&hAlign, &vAlign);
  
  wxRect rectBorder;
  if (hAlign == wxALIGN_CENTRE)
    {
      rectBorder.x = rect.x + rect.width / 2 - size.x / 2;
      rectBorder.y = rect.y + rect.height / 2 - size.y / 2;
      rectBorder.width = size.x;
      rectBorder.height = size.y;
    }
  else if (hAlign == wxALIGN_LEFT)
    {
      rectBorder.x = rect.x + 2;
      rectBorder.y = rect.y + rect.height / 2 - size.y / 2;
      rectBorder.width = size.x;
      rectBorder.height = size.y;
    }
  else if (hAlign == wxALIGN_RIGHT)
    {
      rectBorder.x = rect.x + rect.width - size.x - 2;
      rectBorder.y = rect.y + rect.height / 2 - size.y / 2;
      rectBorder.width = size.x;
      rectBorder.height = size.y;
    }
  
  bool value = false;
  if ( grid.GetTable()->CanGetValueAs(row, col, wxGRID_VALUE_BOOL) )
    {
      value = grid.GetTable()->GetValueAsBool(row, col);
    }
  else
    {
      wxString cellval( grid.GetTable()->GetValue(row, col) );
      value = wxGridCellBoolEditor::IsTrueValue(cellval);
    }

  /// fill in with the top shadow color ...  wxSYS_COLOUR_3DLIGHT
    dc.SetBrush(wxBrush(wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE ), wxSOLID));
    dc.DrawRectangle(rectBorder);  

    if ( value )
      {
	wxRect rectMark = rectBorder;
	rectMark.Inflate(-wxGRID_CHECKMARK_MARGIN);
      
	dc.SetTextForeground(attr.GetTextColour());
	//this is aweful...    dc.DrawCheckMark(rectMark);

	dc.SetPen(wxPen(attr.GetTextColour(), 2, wxSOLID));

	dc.DrawLine( rectMark.GetX() + 2,  
		     rectMark.GetY() + (rectMark.GetHeight()/2)+1,  
		     rectMark.GetX() + (rectMark.GetWidth()/2)-1,   
		     rectMark.GetY() + rectMark.GetHeight()-1 );

	dc.DrawLine( rectMark.GetX() + (rectMark.GetWidth()/2)-1,   
		     rectMark.GetY() + rectMark.GetHeight()-2,  
		     rectMark.GetX() + rectMark.GetWidth()-2,   
		     rectMark.GetY() + rectMark.GetHeight()/4 );
 
	dc.SetPen(wxPen(attr.GetTextColour(), 1, wxSOLID));

	dc.DrawLine( rectMark.GetX() + 2,  
		     rectMark.GetY() + (rectMark.GetHeight()/2)+3,  
		     rectMark.GetX() + (rectMark.GetWidth()/2),   
		     rectMark.GetY() + rectMark.GetHeight()-1 );

	dc.DrawLine( rectMark.GetX() + (rectMark.GetWidth()/2),   
		     rectMark.GetY() + rectMark.GetHeight()-2,  
		     rectMark.GetX() + rectMark.GetWidth()-1,   
		     rectMark.GetY() + (rectMark.GetHeight()/5) );
      }
  
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.SetPen(wxPen(attr.GetTextColour(), 1, wxSOLID));
    dc.DrawRectangle(rectBorder);
}

class menuGridTable : public wxGridTableBase
{
private:
  ex_base_menu *m_content; 
public:
  menuGridTable( ex_base_menu *ebm );
  virtual ~ menuGridTable();
  virtual ex_base_menu *GetContents() const;
  virtual int GetNumberRows();
  virtual int GetNumberCols();
  virtual wxString GetRowLabelValue(int );
  virtual wxString GetColLabelValue(int col );
  virtual wxString GetValue( int row, int col );
  virtual void SetValue( int, int, const wxString& );
  virtual bool IsEmptyCell( int, int );
};

class menuCellAttrProvider : public wxGridCellAttrProvider
{
private:
  menuGridTable *m_gridtable; 
  wxGridCellAttr *roattr, *intattr, *doubleattr, *boolattr, *normattr;
public:
  menuCellAttrProvider( menuGridTable *gtptr);
  ~menuCellAttrProvider();
  wxGridCellAttr *GetAttr(int row, int col, wxGridCellAttr::wxAttrKind ) const;  
};

menuGridTable::menuGridTable( ex_base_menu *ebm ) : wxGridTableBase(), m_content(ebm)
{
  SetAttrProvider( new menuCellAttrProvider (this) );
}

menuGridTable::~menuGridTable() 
{ 
  m_content = NULL; 
}
 
ex_base_menu *menuGridTable::GetContents() const 
{
  return m_content; 
}

int menuGridTable::GetNumberRows() 
{ 
  if (m_content)
    return m_content->num();
  return 0; 
}

int menuGridTable::GetNumberCols()
{ 
  return NUM_MENU_COLS;
}

wxString menuGridTable::GetRowLabelValue(int ) 
{ 
  return wxEmptyString; 
}

wxString menuGridTable::GetColLabelValue(int col )
{
  if (m_content)
    {
      if ( m_content->get_entrytype() == ewmTOOLBAR )
	{
	  if (col==0) return "Identifier";
	  else if (col==1) return "Bitmap";
	  else if (col==2) return "Type";
	  else if (col==3) return "Help";
	  return "";
	}
      else // menu
	{
	  if (col==0) return "Identifier";
	  else if (col==1) return "Accelerator";
	  else if (col==2) return "Mnemonic";
	  else if (col==3) return "Help";
	  return "";
	}
    }
  return "";
}

wxString menuGridTable::GetValue( int row, int col )
{
  if (m_content)
    {
      if ( m_content->get_entrytype() == ewmTOOLBAR )
	{
	  ex_base_entry *entry = m_content->get_entry(row);
	  if (col==0) { if (entry) return entry->get_label(); }
	  else if (col==1) { if (entry) return entry->get_bitmap(); }
	  else if (col==2) { if (entry) return entry->get_entrytype_name(); }
	  else if (col==3) { if (entry) return entry->get_help(); }
	}
      else
	{
	  if (col==0) return m_content->get_entry_label (row);
	  else if (col==1) return m_content->get_entry_accelerator (row);
	  else if (col==2) return m_content->get_entry_mnemonic(row);
	  else if (col==3) return m_content->get_entry_help(row);  
	}
    }
  return "";
}
 
void menuGridTable::SetValue( int row, int col, const wxString &str )
{ 
  if (m_content)
    {
      ex_base_menu_manager *parent = m_content->get_parent();
      ex_base_entry *entry = m_content->get_entry(row);
      if (col==0)  
	{
	  parent->change_id_label( entry->get_id(), str);
	}
      else if (col==1)
	{
	  if ( m_content->get_entrytype() != ewmTOOLBAR ) 
	    {
	      // find if this accel is used 
	      int aplace = parent->find_accelerator ( str );
	      if ( aplace > 0 ) // if > 0 its the id that has the accel currently
		{ // so we'll clear it from this menu entry(s)
		  parent->change_id_accelerator(aplace, "" );
		} 
	      // and then set it here...
	      parent->change_id_accelerator( entry->get_id(), str );
	    }
	  else
	    {
	      ((ex_toolbar_manager*)parent)->change_id_bitmap( entry->get_id(), str );
	    }
	}
      else if (col==2)
	{
	  parent->change_id_mnemonic (entry->get_id(), (char)str[0] );
	}
      else if (col==3)
	{
	  parent->change_id_help( entry->get_id(), str );  
	}
    }
}

bool menuGridTable::IsEmptyCell( int, int ) 
{ 
  return false; 
}

menuCellAttrProvider::menuCellAttrProvider( menuGridTable *gtptr) 
  : wxGridCellAttrProvider(),
    m_gridtable(gtptr),
    roattr(NULL), 
    intattr(NULL),
    doubleattr(NULL),
    boolattr(NULL),
    normattr(NULL)
{
  normattr = new wxGridCellAttr;  // make the cell attrs we need
  roattr = new wxGridCellAttr;
  roattr->SetReadOnly(true);
  roattr->SetBackgroundColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT) );  //  *wxLIGHT_GREY );
  intattr = new wxGridCellAttr;
  intattr->SetEditor ( new wxGridCellNumberEditor );
  intattr->SetRenderer (new wxGridCellNumberRenderer );
  doubleattr = new wxGridCellAttr;
  doubleattr->SetEditor ( new wxGridCellFloatEditor );
  doubleattr->SetRenderer (new wxGridCellFloatRenderer );
  boolattr = new wxGridCellAttr;
  boolattr->SetEditor ( new wxGridCellBoolEditor );
  boolattr->SetRenderer (new anotherBoolRenderer );
  boolattr->SetAlignment ( wxALIGN_CENTRE, wxALIGN_CENTRE ); // center it like the spredsheet
}

menuCellAttrProvider::~menuCellAttrProvider()
{
  m_gridtable = NULL;
} 

wxGridCellAttr *menuCellAttrProvider::GetAttr(int row, int col, wxGridCellAttr::wxAttrKind ) const 
{
  if ( m_gridtable ) // install render and editor for long,double,bool
    {
      ex_base_menu *mnu = m_gridtable->GetContents();
      if (mnu) 
	{
	  char privc = mnu->get_entry_privattr(row); 
	  if ( privc & EX_PATTR_LOCK )  // entire row is uneditab;e
	    {
	      return roattr->Clone();
	    }
	  else if ( (privc & EX_PATTR_ROLBL) && row >= 0 && col == 0 )  // label locked
	    {
	      return roattr->Clone();
	    }
	  else if ( (privc & EX_PATTR_ROLBL) && row >= 0 && col == 2 && mnu->get_entrytype() != ewmTOOLBAR ) // menu mnemonic locked
	    {
	      return roattr->Clone();
	    }
	  else if ( mnu->get_entrytype() == ewmTOOLBAR && row >= 0 && col == 2 ) // toolbar type always locks
	    {
	      return roattr->Clone();
	    }
	  else if ( mnu->get_entrytype() != ewmTOOLBAR && row >= 0 && col == 3 ) // alway lock help
	    {
	      return roattr->Clone();
	    }
	  else if ( mnu->get_entrytype() != ewmTOOLBAR && row >= 0 && col == 1 )
	    {
	      // gray out accellerators for everything except buttons (i.e. cascades,check,radio,custom)
	      ex_base_entry *e1 = mnu->get_entry( row);
	      if (e1 && e1->get_entrytype() != eweBUTTON )
		return roattr->Clone();
 	    }
	}
    }
  //   else if ( row >= 0 && col == 2 )
  //     {
  //       return boolattr->Clone();
  //     }
  
  wxGridCellAttr *normattr = new wxGridCellAttr;
  return normattr->Clone();
}



// make the box
// et al. Needs :
//   Add menu, toolbar functions. Do we need the ability to delete them too? prolly.
//   Add entry for menus, toolbars. M3 and select from existing entries, and make
//     custom entries too. (how do we program the bitmaps in pulldown menu entries?)
//   Must be cancelable!
//   Write to config (visitor pattern) on OK, since the menu/tb/context containers 
//     cant talk to the app config resource. 
//   need to finish the toolbar entry update

void make_menu_editor_dialog(IdeFrame *parent )
{	   
  int returncode = wxID_ANY;  // the results of the dialog box interaction

  wxString begin_str = 
    "    V{ %w<                                                                    \n"
    "       L{                                                                     \n";
  
  int nn = 0, dollar_count = 0;

  // figure out how many menus and dialogs there are

  ex_menubar_manager *mbm = parent->GetDocManager()->GetMenuManager();

#if 0
  // we dont support these yet. 126103
  ex_toolbar_manager *tbm = parent->GetDocManager()->GetToolbarManager();
  ex_contextmenu_manager *cmm = parent->GetDocManager()->GetContextMenuManager();
#endif

  wxGrid **m_editor = NULL; 
  menuGridTable **m_etable = NULL; 

  m_etable = new menuGridTable *[NUM_MENU_MENUS];

  if (mbm) 
    {
      for ( nn = 0; nn<mbm->num(); nn++ )
	{ // make string for menu entry
	  begin_str = begin_str.Append ( wxString::Format ( "  #\'%s Menu\'=V{ $%d+,1 } \n",
							    mbm->get_menu_label(nn).c_str(), 1+dollar_count) );
	  if (dollar_count < NUM_MENU_MENUS) // dont overflow the hack
	    {
	      m_etable[dollar_count] = new menuGridTable ( mbm->get_base_menu(nn) );
	      dollar_count++;
	    }
	}
    }
  
#if 0
  // we dont support these yet. 126103
  if (tbm) 
    {
      for ( nn = 0; nn<tbm->num(); nn++ )
	{ // make string for menu entry
	  begin_str = begin_str.Append ( wxString::Format ( "  #\'%s Toolbar\'=V{ $%d+,1 } \n",
							    tbm->get_menu_label(nn).c_str(), 1+dollar_count ) );
	  m_etable[dollar_count] = new menuGridTable ( tbm->get_base_menu(nn) );
	  dollar_count++;
	}
    }

  if (cmm) 
    {
      for ( nn = 0; nn<cmm->num(); nn++ )
	{ // make string for menu entry
	  begin_str = begin_str.Append ( wxString::Format ( "  #\'%s Menu\'=V{ $%d+,1 } \n",
							    cmm->get_menu_label(nn).c_str(), 1+ dollar_count ) );
	  m_etable[dollar_count] = new menuGridTable ( cmm->get_base_menu(nn) );
	  dollar_count++;
	}
    }
#endif

  wxString end_str = 
    "         }+,1                                                                  \n"
    "         <hdiv>+                                                               \n"
    "		  H{ [_CANCEL_] [_OK_] }                                            \n"
    "     }                                                                         \n";
    
  begin_str = begin_str.Append ( end_str );  
   
  wxGuiBuilder gbf( begin_str ); 

  // wxLogMessage( wxT("menueditor string = %s"), begin_str.c_str() );

  m_editor = new wxGrid *[dollar_count];
  
  for ( nn = 0; nn<dollar_count; nn++ )
    {
      m_editor[nn] = new wxGrid( parent, wxID_ANY, wxDefaultPosition, wxSize(600,300), 0 );
      m_editor[nn]->SetTable( m_etable[nn], false);  
      m_editor[nn]->SetColLabelValue ( 0, "Identifier" ); 
      m_editor[nn]->SetColLabelValue ( 1, "Accelerator" ); 
      m_editor[nn]->SetColLabelValue ( 2, "Mnemonic" ); 
      m_editor[nn]->SetColLabelValue ( 3, "Help" ); 
      m_editor[nn]->SetColSize(0, 160);
      m_editor[nn]->SetColSize(1, 100);
      m_editor[nn]->SetColSize(2, 80);
      m_editor[nn]->SetColSize(3, 300);
      m_editor[nn]->SetRowLabelSize(0); // turn off titles
      gbf << wxGbWindowStub(nn+1, m_editor[nn] );
    }

 
  signed int def_x = -1, def_y = -1, def_w = 400, def_h = 400;
  if ( parent->GetSettings()->IsOk ("/ProjectDialog/x") == wxConfigBase::Type_Integer )
    def_x = parent->GetSettings()->GetLong ( "/ProjectDialog/x" );
  if ( parent->GetSettings()->IsOk ("/ProjectDialog/y") == wxConfigBase::Type_Integer )
    def_y = parent->GetSettings()->GetLong ( "/ProjectDialog/y" );
  if ( parent->GetSettings()->IsOk ("/ProjectDialog/w") == wxConfigBase::Type_Integer )
    def_w = parent->GetSettings()->GetLong ( "/ProjectDialog/w" );
  if ( parent->GetSettings()->IsOk ("/ProjectDialog/h") == wxConfigBase::Type_Integer )
    def_h = parent->GetSettings()->GetLong ( "/ProjectDialog/h" );
  
  wxDialog *dlg = new wxDialog( parent, -1, 
				wxT("Configure Menus"),
				wxPoint(def_x,def_y),
				wxSize(def_w,def_h),
				wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  if( gbf.Build(dlg, wxID_ANY))
    {
      dlg->SetSizerAndFit(gbf.GetSizer());
      // dlg->SetSizer(gbf.GetSizer());
      // dlg->SetMinSize ( wxSize(640,400) ); // dlg->GetClientSize() );
      if (def_x == -1 && def_y == -1 ) // center if not moved 
	dlg->Centre(); 
      //
      // end "map" function ...
      //
      {
        SharedMemory::reverse_lock reverseShmLock;
        returncode = dlg->ShowModal();  // show dialog and capture results 
      }

      wxSize xsize = dlg->GetSize();
      wxPoint xpos = dlg->GetPosition();
      // wxLogMessage( wxT("project out, config = %d,%d %dx%d"),xpos.x,xpos.y,xsize.GetWidth(), xsize.GetHeight()  );
      parent->GetSettings()->ObtainLong ("/ProjectDialog/x", 0, xpos.x );
      parent->GetSettings()->ObtainLong ("/ProjectDialog/y", 0, xpos.y );
      parent->GetSettings()->ObtainLong ("/ProjectDialog/w", 0, xsize.GetWidth() );
      parent->GetSettings()->ObtainLong ("/ProjectDialog/h", 0, xsize.GetHeight() );
      
      delete []  m_editor;

      if ( returncode == wxID_CANCEL || returncode == wxID_ANY ) // cancel or escape
	return; // do nothing
      else if ( returncode == wxID_OK )  // write results into config
	{
	  if ( mbm ) // Menu Manager 
	    {
	      wxString configstr; // ie.  "/Menu/File Accelerators/Close"
	      ex_base_menu *ebm = NULL;
	      for ( nn = 0; nn<mbm->num(); nn++ )  // walk all the menus ...
		{ 
		  ebm = mbm->get_base_menu(nn); // get specific menu
		  if (ebm)
		    {
		      int ee=0; 
		      for ( ee=0; ee<ebm->num(); ee++) // entries in menu
			{
			  ex_base_entry *e1 = ebm->get_entry(ee); // get an entry
			  if (e1)
			    {
			      if ( e1->get_entrytype() == eweBUTTON ) // a button - the only one with an accel
				{
				  configstr = wxString::Format ( "/Menu/%s Accelerators/%s", 
								 mbm->get_menu_label(nn).c_str(),
								 e1->get_label().c_str() );  // gen string 
				  parent->GetSettings()->ObtainString ( configstr, 0, e1->get_accelerator() ); //update
				}
			    }
			}
		    }
		}
	    }
	}
    }
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
