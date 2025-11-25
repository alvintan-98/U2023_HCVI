////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX,                //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
  
#define GCM_TEXT_COLOR    2
#define GCM_BORDER_COLOR  3
#define GCM_RO_COLOR      4
#define GCM_CELLSEL_COLOR 5
 
#ifndef  _DigitalToolbars_hxx_  
#include <DigitalToolbars.hxx>
#endif
#ifndef _evm_noname_hxx_
#endif
#ifndef PD_VIEW_HXX
#include  <pd_view.hxx>  
#endif

#include <Xm/TextF.h>
#include <Xm/DrawingA.h>
#include <Xm/ScrolledW.h>
#include <X11/cursorfont.h>
#include <Xm/PanedW.h>
#include <Xm/SashP.h>
#include <Xm/PanedWP.h>
#include <X11/keysym.h>
#include <time.h>
#include <ctype.h>
#include <Xm/Text.h>
#include <evm_fast_help.hxx> // 100195 05-22-2005 MEM

// CONSTANT DECLARATION *******************************************************

// MODULE DATA STRUCTURES DECLARATIONS ****************************************
#include "globalWid.hxx"

// GLOBAL DECLARATIONS ********************************************************
extern UndoList SharedUndoList;
extern char *UnknownNewObjectString;
extern evm_toolbar *Toolbarx; // digital tool's toolbar
extern pm_cache *Tb_icons; // tool bar icons...
extern Widget BackButton;
extern Widget ForwardButton;
extern Widget ActiveObject;
extern Widget ValueMenu;
extern Widget UndoButton;
extern Widget RedoButton;
extern Widget TimeReportText;
// 100195 05-22-2005 MEM
extern fast_help *fhelp;

extern Widget suStartText;   //setup vars 10-21-02 VG
extern Widget suStopText;
extern Widget suResolutionText;
extern Widget suStepsText;

extern Pixmap tt_find_icon( char * );  // To be removed
extern void set_watch_cursor();
extern enum ev_ExprDisplayMode ExprMode;
extern char pin_paste[4095];  // 4-16-94 VG
extern pm_cache *pmcache;
extern EV_Comm *spec_comm; 
extern EV_Comm *expr_comm;  
extern EV_Comm *dt_comm;  
extern Widget pin_finder, uflow_finder, dlog_finder, mainWindow;
void label_builder_ok ( Widget, XtPointer, XmAnyCallbackStruct * );
void create_label_builder_ui( Widget parent, char *string, int column ); // in LabelBuilder.cxx 
void manage_findparam_resolution( Expr * expr );
void manage_findparam_levels ( Expr * expr );
void got_pins (Widget, XtPointer, XtPointer call );
extern Pixel ro_pixel; // for spreadsheet 9-18-02 VG
extern pd_controller *eptb;

// MODULE DECLARATIONS ********************************************************              

// variables for the tool bars

// PROTOTYPES *****************************************************************    
void toolBarOpen_cb( Widget, XtPointer, XtPointer  );

void AddToolTip ( Widget widget, const char* tip );
extern void Comment_cb(Widget, XtPointer, XtPointer);
extern Boolean OpenObject(char * string, ev_type type, XtCallbackProc openCallback);
extern void Print_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void UnknownOpen_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void SetSensitive(Widget w, Boolean bSet);
extern void UnknownNew_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void ViewExpressions( Widget w, XtPointer client_data, XtPointer call_data);
extern void ZoomIn( Widget w, XtPointer client_data, XtPointer call_data);
extern void ZoomOut( Widget w, XtPointer client_data, XtPointer call_data);
void DisplayMode_cb( Widget , XtPointer client_data, XtPointer call_data);
extern void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer );

void enter_timeperscreen (Widget, XtPointer, XtPointer);
void one_cycle_callback (Widget, XtPointer, XtPointer);
void zoom_in_callback (Widget, XtPointer, XtPointer);
void zoom_out_callback (Widget, XtPointer, XtPointer);
void all_cycles_callback (Widget, XtPointer, XtPointer);
void execute_button_callback (Widget, XtPointer, XtPointer);
void halt_button_callback (Widget, XtPointer, XtPointer);
void show_patdebug_editor ( Widget, XtPointer, XtPointer );
void show_hw_editor ( Widget, XtPointer, XtPointer );
void do_print(Widget, XtPointer client, XtPointer);
void find_like_objects ( Widget, XtPointer client, XtPointer);
void find_like_comments ( Widget, XtPointer client, XtPointer);
void time_per_screen_callback(Widget, XtPointer, XtPointer);
void spawn_goto_cycle ( Widget, XtPointer, XtPointer );
void spawn_header_info( Widget, XtPointer, XtPointer );

void setup_set_start( Widget, XtPointer, XtPointer ); // 10-21-02 VG
void setup_set_stop( Widget, XtPointer, XtPointer );
void setup_set_resolution( Widget, XtPointer, XtPointer );
void setup_set_steps( Widget, XtPointer, XtPointer );
void enter_objname (Widget, XtPointer, XtPointer); // LTXun25296

void update_hw_callback( Widget, XtPointer, XtPointer);
void update_verify( Widget, XtPointer, XtPointer);
void update_verify_fail( Widget, XtPointer, XtPointer);

void m_show_pe( Widget, XtPointer, XtPointer  );
void m_show_setup( Widget, XtPointer, XtPointer );
void m_show_goto (Widget,  XtPointer, XtPointer ); //6-18-03 VG

void m_next_fail_pin( Widget, XtPointer, XtPointer );
void m_prev_fail_pin( Widget, XtPointer, XtPointer );
void m_next_fail_cycle( Widget, XtPointer, XtPointer );
void m_prev_fail_cycle( Widget, XtPointer, XtPointer );
void m_scrollup( Widget, XtPointer, XtPointer );
void m_scrolldown( Widget, XtPointer, XtPointer );
void m_flip_display( Widget, XtPointer, XtPointer );
void m_close_window ( Widget, XtPointer, XtPointer );
void m_split_window ( Widget, XtPointer, XtPointer );
void m_new_window( Widget, XtPointer, XtPointer );
// this is the data needed for the standard toolbar. we should be able to move 
// the elements around and the program should be ok. Once we're cooking, we'll 
// have to change this to pre-loaded images
// WARNING: Maximum number of items is 30! as defined by the evm_multi_menu
ToolBarConfig Standard_tb_config[] =
{   
/*0 B_NEW     */  {"New", blankdoc_xpm, "New", XmPUSHBUTTON, -1, /*UnknownNew_cb*/ },
/*1 B_OPEN    */  {"Open", open_xpm, "Open", XmPUSHBUTTON, -1, find_like_objects },
/*2 B_PRINT   */  {"Print", printer_xpm, "Print", XmPUSHBUTTON, -1, do_print },        
/*3 separator */  { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*4 B_CUT     */  {"Cut", cut_xpm, "Cut", XmPUSHBUTTON, -1, NULL},        
/*5 B_COPY    */  {"Copy", copy_xpm, "Copy", XmPUSHBUTTON, -1, NULL},     
/*6 B_PASTE   */  {"Paste", paste_xpm, "Paste", XmPUSHBUTTON, -1, NULL},       
/*7 separator */ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*8 B_UNDO    */ {"Undo", undo_xpm, "Undo", XmPUSHBUTTON, -1, NULL},          
/*9 B_REDO    */ {"Redo", redo_xpm, "Redo", XmPUSHBUTTON, -1, NULL},          
/*10 separator */ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*-- B_FIND    {"Find", find_xpm,"Find", XmPUSHBUTTON, -1, NULL},    */ 
/*-- B_EXPR    {"Expression Wizard", func_xpm,"Expression Wizard", XmPUSHBUTTON, -1, ViewExpressions}, */   
/*11 B_COMMENTS */{"Comments", comment_xpm,"Comment Editor", XmPUSHBUTTON, -1, find_like_comments },       
/*12 B_SAVE_GEO */{"Save Geometry", ev_savegeo_xpm, "Save Geometry", XmPUSHBUTTON, -1, NULL},         
/*13 separator  */{ NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*-- B_BACKWARD {"Back", back_xpm,"Back Page",  XmPUSHBUTTON, -1, NULL},  */ 
/*-- B_FORWARD  {"Forward", forward_xpm,"Forward Page",  XmPUSHBUTTON, -1, NULL},  */ 
/*14 B_ZOOM_OUT */{"Zoom Out", zoomout_xpm, "Zoom Out", XmPUSHBUTTON, -1, ZoomOut },        
/*15 B_ZOOM_IN  */{"Zoom In", zoomin_xpm, "Zoom In", XmPUSHBUTTON, -1, ZoomIn },         
};

ToolBarConfig Tool_tb_config[] = 
{
/*0 Title    */     {"Editor", NULL, "ObjectEditor",  XmTITLE, -1, NULL }, 
/*3 patdebug */     {"PatDebug",(const char**)icopat_xpm, "PatDebugEditor", XmPUSHBUTTON, -1, show_patdebug_editor }, 
		    /*5 Mem map  */ // {"Memware",(const char**)icomem_xpm, "MemEditor", XmPUSHBUTTON, -1, NULL }, 
/*6 separator*/     { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*7 Title    */     {"Active Object:", NULL, "Object Finder", XmPUSHBUTTON, -1, find_like_objects }, 
/*8 Field    */     {"Active Object Name", NULL, "Object Name", XmValTEXTFIELD, -1, enter_objname },
/*9 separator*/     { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*10 Display mode */ {"Display", NULL, "Display Mode", XmValOPTIONMENU, 0, NULL}, 
/*11 separator*/     { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*12 Execute  */    {"Execute", NULL, "ExecuteButton", XmPUSHBUTTON, -1, execute_button_callback }, 
/*13 Halt  */       {"Halt", NULL, "HaltButton", XmPUSHBUTTON, -1, halt_button_callback },
/*14 pb        */   {"Update Hardware*", NULL ,"uPatternButton", XmPUSHBUTTON, -1, update_hw_callback  }
};

ToolBarConfig Execute_tb_config[] = 
{
  /*0 label    {"Viewing", NULL, "timePerScreenLabel", XmPUSHBUTTON, -1, time_per_screen_callback },  */
  /*1 text     {"TimePerScreen", NULL, "timePerScreenText", XmValTEXTFIELD, -1, enter_timeperscreen }, */ 
  /*2 separator{ NULL, NULL, NULL,XmSEPARATOR, -1, NULL},*/
  /*3 pb 1     {"1 Cycle", NULL ,"oneCycleButton", XmPUSHBUTTON, -1, one_cycle_callback  },   */        
/*0 pb zin   */ {"Zoom In", NULL ,"zoomInButton", XmPUSHBUTTON, -1, zoom_in_callback  },         
/*1 pb zout  */ {"Zoom Out", NULL ,"zoomOutButton", XmPUSHBUTTON, -1, zoom_out_callback  },         
/*2 pb all   */ {"Best", NULL ,"allButton", XmPUSHBUTTON, -1, all_cycles_callback },       
  /*7 pb goto  {"Goto", NULL , "gotoButton", XmPUSHBUTTON, -1, spawn_goto_cycle },      */  
  /*8 pb info  {"Header", NULL , "headerInfoButton", XmPUSHBUTTON, -1, spawn_header_info },   */      
/*3 separator*/ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*4 pb      */ {"Column Setup...", NULL ,"columnSetup", XmPUSHBUTTON, -1, m_show_setup }, 
/*5 pb      */ {"Pattern Exec...", NULL ,"patternExec", XmPUSHBUTTON, -1, m_show_pe },
/*6 pb      */ {"Goto Count...", NULL ,"gotoCount", XmPUSHBUTTON, -1, m_show_goto }, 
/*7 pb      */ {"Flip", NULL ,"flip", XmPUSHBUTTON, -1, m_flip_display },
/*8 pb      */ {"Split", NULL ,"split", XmPUSHBUTTON, -1, m_split_window },
/*9 pb      */ {"Unsplit", NULL ,"unsplit", XmPUSHBUTTON, -1, m_close_window } 
 
};

ToolBarConfig Pattern_tb_config[] = 
{
/*0 label    */ {"Fails", NULL, "numFails", XmTITLE , -1, NULL }, 
/*1 separator*/ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*2  pb      */ {"Next Pin", NULL ,"nextPin", XmPUSHBUTTON, -1, m_next_fail_pin }, 
/*3  pb      */ {"Previous Pin", NULL ,"prevPin", XmPUSHBUTTON, -1, m_prev_fail_pin }, 
/*4  pb      */ {"Next Cycle", NULL ,"nextCount", XmPUSHBUTTON, -1, m_next_fail_cycle }, 
/*5  pb      */ {"Previous Cycle", NULL ,"prevCount", XmPUSHBUTTON, -1, m_prev_fail_cycle },
/*6 separator*/ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*7  pb      */ {"PageUp", NULL ,"pageUp", XmPUSHBUTTON, -1, m_scrollup }, 
/*8  pb      */ {"PageDown", NULL ,"pageDown", XmPUSHBUTTON, -1, m_scrolldown }
};


/*
 * FUNCTION:    DestroyToolbars
 * PURPOSE:     Release any memory allocated during the setup of the tool bars.
 */
void DestroyToolbars()
{
   if (Tb_icons) {
       delete Tb_icons;
       Tb_icons = NULL;
   }
   if (Toolbarx) {
       delete Toolbarx;
       Toolbarx = NULL;
   }
}
/*
 * FUNCTION:    SetUpToolbars
 * PURPOSE:     Set up the pixmaps, widgets, and tips for out toolbars. Currently only the
 *              Standard toolbar is defined.
 */
void SetUpToolbars() 
{

    evm_shadow_bar *currentTB  = NULL;
    Widget          widget     = NULL;    
    int             max_std_toolbar_buttons  = 0; 
    int             max_tool_toolbar_buttons  = 0; 
    int             max_execute_toolbar_buttons  = 0; 
    int             max_pattern_toolbar_buttons  = 0; 
    int             current_cache_id         = 0;
    int             ii;

    // programatically determine the number of items in our array
    max_std_toolbar_buttons = sizeof(Standard_tb_config)/sizeof(ToolBarConfig);
    max_tool_toolbar_buttons = sizeof(Tool_tb_config)/sizeof(ToolBarConfig);
    max_execute_toolbar_buttons = sizeof(Execute_tb_config)/sizeof(ToolBarConfig);
    max_pattern_toolbar_buttons = sizeof(Pattern_tb_config)/sizeof(ToolBarConfig);

    // create the holder of xpm icons for our toolbar icons
    Tb_icons = new pm_cache (mainWindow);

    // note that we don't have all the pixmaps installed here. we miss the separator and
    // spaces around the separators.
    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        if(Standard_tb_config[ii].pixmap_data != NULL) {
	  // fprintf(stderr, "loading %s in cache location %d.\n", (char*)Standard_tb_config[ii].armed_pixmap, ii);
	  /// Tb_icons->get_pm ((char*)Standard_tb_config[ii].pixmap_data ); // embed XPMs... 8-30-02 VG
	  Tb_icons->load_xpm_data ((char**) Standard_tb_config[ii].pixmap_data, current_cache_id );
	  Standard_tb_config[ii].id = current_cache_id++;
        }
    }

    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) { // MORE MORE MORE!
      if(Tool_tb_config[ii].pixmap_data != NULL) {
	// fprintf(stderr, "loading %s in cache location %d.\n", (char*)Standard_tb_config[ii].armed_pixmap, ii);
	/// Tb_icons->get_pm ((char*)Standard_tb_config[ii].pixmap_data ); // embed XPMs... 8-30-02 VG
	Tb_icons->load_xpm_data ((char**) Tool_tb_config[ii].pixmap_data, current_cache_id );
	Tool_tb_config[ii].id = current_cache_id++;
      }
    }
    

    // create the toolbar construct
    Toolbarx = new evm_toolbar ( toolbar, MAX_TOOLBARS ); 

    // this points at the thing/object that gets passed as the client data
    // pointer in the callback. ( none in this demo ).
    Toolbarx->set_info_pointer ( (XtPointer)NULL );

    // create our standard toolbar.
    Toolbarx->create_toolbar ( TB_STANDARD, "StandardToolbar", (XtCallbackProc)NULL );

    // create our digital tool toolbar.
    Toolbarx->create_toolbar ( TB_DIGITAL_TOOL, "DigitalToolbar", (XtCallbackProc)NULL );

    // create our wfdatalog specific toolbar.
    Toolbarx->create_toolbar ( TB_EXECUTE, "ExecuteToolbar", (XtCallbackProc)NULL );

    // create our patdebug specific toolbar.
    Toolbarx->create_toolbar ( TB_PATTERN, "PatternToolbar", (XtCallbackProc)NULL );

    // create our option menu for the display setting
    Toolbarx->add_menu ( 0, "Display", (XtCallbackProc) DisplayMode_cb ); 
    Toolbarx->add_menu ( 1, "nSegment", (XtCallbackProc) NULL ); 

    // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Standard_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
            case XmCHECKBUTTON:
	    case XmRADIOBUTTON:
                //  fprintf(stderr, "creating button %s in cache location %d.\n", (char*)Standard_tb_config[ii].armed_pixmap, ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, -1, 
                                                Tb_icons->get_pm_at(Standard_tb_config[ii].id), 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmTITLE:
                // fprintf(stderr, "creating title %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmValTEXTFIELD:
                // fprintf(stderr, "creating TEXTFIELD %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, -1, -1, 0, 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
                // fprintf(stderr, "creating separator %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type ); 
                break;
        }
    }

        // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Tool_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
            case XmCHECKBUTTON:
	    case XmRADIOBUTTON:
	      //       fprintf(stderr, "creating button %s at location %d.\n", (char*)Tool_tb_config[ii].name, ii);
                 if(Tool_tb_config[ii].id >= 0) {
                     Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                     True, True, -1, 
                                                     Tb_icons->get_pm_at(Tool_tb_config[ii].id), 
                                                     Tool_tb_config[ii].name ); 
                 }
                 else {
                     Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                     True, True, -1, 0, 
                                                     Tool_tb_config[ii].name ); 
                 }
                break;
            case XmTITLE:
	      //   fprintf(stderr, "creating title %s at location %d.\n", Tool_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
              //   fprintf(stderr, "creating separator at location %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type ); 
                break;
            case XmValTEXTFIELD:
                // fprintf(stderr, "creating TEXTFIELD  %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, -1, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;

            case XmValOPTIONMENU:
	      //   fprintf(stderr, "creating option menu %s at location %d.\n", Tool_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, 0, 0,
                                                Tool_tb_config[ii].name); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "Value" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "Expression" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "MultiValue" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "MultiRange" ); 

                break;
        }
    }

        // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_execute_toolbar_buttons; ii++) {   // wfdatalog
        // check what type of button we are
        switch(Execute_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
            case XmCHECKBUTTON:
	    case XmRADIOBUTTON:
	      //       fprintf(stderr, "creating button %s at location %d.\n", (char*)Execute_tb_config[ii].name, ii);
                 if(Execute_tb_config[ii].id >= 0) {
                     Toolbarx->create_toolbar_entry( TB_EXECUTE, Execute_tb_config[ii].button_type, 
                                                     True, True, -1, 
                                                     Tb_icons->get_pm_at(Execute_tb_config[ii].id), 
                                                     Execute_tb_config[ii].name ); 
                 }
                 else {
                     Toolbarx->create_toolbar_entry( TB_EXECUTE, Execute_tb_config[ii].button_type, 
                                                     True, True, -1, 0, 
                                                     Execute_tb_config[ii].name ); 
                 }
                break;
            case XmTITLE:
	      //   fprintf(stderr, "creating title %s at location %d.\n", Execute_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_EXECUTE, Execute_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Execute_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
              //   fprintf(stderr, "creating separator at location %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_EXECUTE, Execute_tb_config[ii].button_type ); 
                break;
            case XmValTEXTFIELD:
                // fprintf(stderr, "creating title %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_EXECUTE, Execute_tb_config[ii].button_type, 
                                                True, ii>1 ? 7:-1, -1, 0, 
                                                Execute_tb_config[ii].name ); 
                break;
        }
    }

    
    for(ii = 0; ii < max_pattern_toolbar_buttons; ii++) {  // fix pdebug
      switch(Pattern_tb_config[ii].button_type) {
      case XmPUSHBUTTON:
      case XmCHECKBUTTON:
      case XmRADIOBUTTON:
	if(Pattern_tb_config[ii].id >= 0) {
	  Toolbarx->create_toolbar_entry( TB_PATTERN, Pattern_tb_config[ii].button_type, 
					  True, True, -1, 
					  Tb_icons->get_pm_at(Pattern_tb_config[ii].id), 
					  Pattern_tb_config[ii].name ); 
	}
	else {
	  Toolbarx->create_toolbar_entry( TB_PATTERN, Pattern_tb_config[ii].button_type, 
					  True, True, -1, 0, 
					  Pattern_tb_config[ii].name ); 
	}
	break;
      case XmTITLE:
                Toolbarx->create_toolbar_entry( TB_PATTERN, Pattern_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Pattern_tb_config[ii].name ); 
                break;
      case XmSEPARATOR:
	Toolbarx->create_toolbar_entry( TB_PATTERN, Pattern_tb_config[ii].button_type ); 
	break;
      case XmValTEXTFIELD:
	Toolbarx->create_toolbar_entry( TB_PATTERN, Pattern_tb_config[ii].button_type, 
					True, ii>0 ? 7:-1, -1, 0, 
					Pattern_tb_config[ii].name ); 
	break;
      case XmValOPTIONMENU:
	Toolbarx->create_toolbar_entry( TB_PATTERN, Pattern_tb_config[ii].button_type, 
					True, True, 1, 0,
					 Pattern_tb_config[ii].name); 
	Toolbarx->add_menu_entry ( 1, XmPUSHBUTTON, True, True, -1, 0, "0" ); 
	Toolbarx->add_menu_entry ( 1, XmPUSHBUTTON, True, True, -1, 0, "1" ); 
	Toolbarx->add_menu_entry ( 1, XmPUSHBUTTON, True, True, -1, 0, "2" ); 
	Toolbarx->add_menu_entry ( 1, XmPUSHBUTTON, True, True, -1, 0, "3" ); 
	
	break;
      }
    }
    
    
    // do necessary items for the correct operation of the toolbars
    Toolbarx->finalize(); 
    // 100195 05-21-2005 MEM
    fhelp = new fast_help(mainWindow);
    fhelp->set_output_callback(fast_help_cb);
    fhelp->set_enabled(XmToggleButtonGetState(viewMenuEnableToolTips));
    
    // Now add the tool tips. cannot do this until after the finalize
    currentTB = Toolbarx->get_toolbar(TB_STANDARD);
        // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_STANDARD),"Standard Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Standard Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        widget = currentTB->get_widget(ii);
        if(widget) {
            if(Standard_tb_config[ii].tip !=  NULL) {
                AddToolTip ( widget, Standard_tb_config[ii].tip );
            }
            if(Standard_tb_config[ii].activateCallback != NULL) {
                XtAddCallback ( widget, XmNactivateCallback,  
                                Standard_tb_config[ii].activateCallback, 
                                reinterpret_cast<XtPointer>(ii));
            }
            if(Standard_tb_config[ii].button_type == XmSEPARATOR) {
               XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
            }

            // ok, this is pretty lazy, but for now, save these buttons for
            // later use by the editor Manager.
            if(Standard_tb_config[ii].name != NULL) {
                if(strcmp(Standard_tb_config[ii].name, "Back") == 0) {
                    BackButton = widget;   
                }
                if(strcmp(Standard_tb_config[ii].name, "Forward") == 0) {
                    ForwardButton = widget;   
                }

                if(strcmp(Standard_tb_config[ii].name, "Undo") == 0) {
                    UndoButton = widget;   
                }
                if(strcmp(Standard_tb_config[ii].name, "Redo") == 0) {
                    RedoButton = widget;   
                }
            }
        }
    }


    // Now add the tool tips. cannot do this until after the finalize
    currentTB = Toolbarx->get_toolbar(TB_DIGITAL_TOOL);
        // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_DIGITAL_TOOL),"Object Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Object Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) {
        widget = currentTB->get_widget(ii);
        if(widget) {
#if NOT_FIXED_YET_DUH
            if(Tool_tb_config[ii].tip !=  NULL) {
                AddToolTip ( widget, (char*)Tool_tb_config[ii].tip );
            }
#endif
            if(Tool_tb_config[ii].button_type == XmSEPARATOR) {
               XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
            }
            else if(Tool_tb_config[ii].button_type == XmValTEXTFIELD) {
               if(strcmp(Tool_tb_config[ii].name, "Active Object Name") == 0) {
                    ActiveObject = widget;
                    XmProcessTraversal( ActiveObject, XmTRAVERSE_CURRENT);
                } 
            }

            else if(Tool_tb_config[ii].button_type == XmValOPTIONMENU) {
               if(strcmp(Tool_tb_config[ii].name, "Display") == 0) {
                    ValueMenu = widget;
                } 
            }
            if(Tool_tb_config[ii].activateCallback != NULL) {
                XtAddCallback ( widget, XmNactivateCallback,  
                                Tool_tb_config[ii].activateCallback, 
                                reinterpret_cast<XtPointer>(ii));
            }
        }
    }

    currentTB = Toolbarx->get_toolbar(TB_EXECUTE);  // execute toolbar
        // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_EXECUTE),"Execute Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Execute Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_execute_toolbar_buttons; ii++) 
      {
        widget = currentTB->get_widget(ii);
        if(widget)
	  {
#if NOT_FIXED_YET_DUH
	    if(Execute_tb_config[ii].tip !=  NULL)
	      {
		AddToolTip ( widget, (char*) Execute_tb_config[ii].tip );
	      }
#endif
	    if( Execute_tb_config[ii].activateCallback != NULL)
	      {
		XtAddCallback ( widget, XmNactivateCallback,  
				Execute_tb_config[ii].activateCallback, 
				reinterpret_cast<XtPointer>(ii));
	      }
	    if(Execute_tb_config[ii].button_type == XmSEPARATOR)
	      {
		XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
	      }
	    if( Execute_tb_config[ii].name != NULL) 
	      {
		//      if(strcmp( Execute_tb_config[ii].name, "TimePerScreen") == 0) 
		//	  TimeReportText = widget;   
                if(strcmp( Execute_tb_config[ii].name, "SuStart") == 0) 
		   suStartText = widget;   
                if(strcmp( Execute_tb_config[ii].name, "SuStop") == 0) 
		   suStopText = widget;   
	      }
	    
	  }
      }

    currentTB = Toolbarx->get_toolbar(TB_PATTERN);  // pat debug toolbar
        // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_PATTERN),"Pattern Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Pattern Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_pattern_toolbar_buttons; ii++) 
      {
        widget = currentTB->get_widget(ii);
        if(widget)
	  {
#if NOT_FIXED_YET_DUH
	    if( Pattern_tb_config[ii].tip !=  NULL)
	      {
		AddToolTip ( widget, (char*)  Pattern_tb_config[ii].tip );
	      }
#endif
	    if( Pattern_tb_config[ii].activateCallback != NULL)
	      {
		XtAddCallback ( widget, XmNactivateCallback,  
				 Pattern_tb_config[ii].activateCallback, 
				reinterpret_cast<XtPointer>(ii));
	      }
	    if( Pattern_tb_config[ii].button_type == XmSEPARATOR)
	      {
		XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
	      }
	    if( Pattern_tb_config[ii].name != NULL) 
	      {
//                 if(strcmp(  Pattern_tb_config[ii].name, "TimePerScreen") == 0) 
// 		  TimeReportText = widget;   
	      }
	  }
      }

//     if (UndoButton) SharedUndoList.RegisterUndoButton(UndoButton);
//     if (RedoButton) SharedUndoList.RegisterRedoButton(RedoButton);

    // these calls can be done at any time, but if they are done here,
    // the tool wont be a-flashin.

    Toolbarx->min_toolbar (TB_STANDARD);
    Toolbarx->max_toolbar (TB_DIGITAL_TOOL);
    Toolbarx->min_toolbar (TB_EXECUTE);
    Toolbarx->min_toolbar (TB_PATTERN);


   // Toolbarx->DebugDump();
}

/*
 * FUNCTION:    toolBarOpen_cb
 * PURPOSE:     This is the toolbal open/create call back when using the
 *              text field on the toolbar.
 *
 */
void toolBarOpen_cb( Widget, XtPointer, XtPointer  )
{
    ev_type         which_evtype    = EV_NOTHING;
    BaseSymbol      *obj = NULL;

    // get the text string from out active object toolbar text widget
    char * string = XmTextGetString( ActiveObject );
#if NOT_FIXED_YET_DUH
    
    if((string) && (string[0])) {
        // if object exists, then get the type and then send that to the open command.
        SharedMemory::lock shmLock;
        // if it doesn't exist, then report it as an error
        if ((obj = TR_FindSymbol ( string )) ) {
            which_evtype = obj->GetType();
            OpenObject(string, which_evtype, NULL);
        }
        else {
            if(UnknownNewObjectString != NULL) {
                delete UnknownNewObjectString;
            }
            UnknownNewObjectString = SHStrDup(string);
            char * adornment = " does not exist. Do you want to create it? ";
            char * message = new char[ strlen(string) + strlen(adornment) + 20 ];
            if( message ) {
                sprintf( message, "\"%s\"%s", string, adornment );
            }
            // it doesn't exist, so ask if the user wants to create it?
            EV_MessageBox( mainWindow, EV_MB_WARNING, 
                           EV_MB_YES_NO_STYLE, "Warning", 
                           message, NULL/* UnknownNew_cb */,    // send to the ok and yes buttons
                           NULL); // send to the cancel and yes button
            if(string) {
                XtFree( string );
                string = NULL;
            }
            if( message ) {
                delete message;
            }
        }
    }
#endif
    if(string) {
        XtFree(string);
    }
}


/*
 * FUNCTION:    AddToolTip
 * PURPOSE:     Simple helper function to add a tool tip to the widget that has 
 *              been provided.
 */
void AddToolTip ( Widget widget, const char* tip ) 
{
    if(widget == NULL) {
      ///     fprintf(stderr, "MEM - TODO: Val needs to fix. Cannot attach tip %s\n", tip);
        return;
    }
    fhelp->add_help(widget, tip,FH_POPUP|FH_STATUS); // 100195 05-21-2005 MEM
}


