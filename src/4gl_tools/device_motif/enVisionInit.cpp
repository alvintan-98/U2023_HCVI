////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val Greene
// Module:      enVisionInit.cxx
// Created:     6 7, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as Mylene is maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// This file contains the callback handling code for the Digital Tool.
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************

// X Includes
#include <Xm/MainW.h>
#include <Xm/PanedW.h>
#include <X11/cursorfont.h>

// C Includes
#include <mtplib/mtp_client.hxx>

// Envision Includes
#include <evx_commands.hxx>
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_fast_help.hxx> //
#include <Xm/SashP.h>
#include <ev_signal.hxx>

// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes
#include "tool_globals.hxx"
#include "include/DoubleClick.hxx"
#include "dt_list.hxx"
#include "sermap_16.xpm"
#include "sermap_pin_16.xpm"
#include "sermap_site_16.xpm"

// CONSTANT DECLARATION *******************************************************
// MODULE DATA STRUCTURES DECLARATIONS ****************************************

// Note: c++0x and higher do not allow narrowing conversion (from int to char) in {}
// so explicitly cast to char instead
#define graphics_width 16
#define graphics_height 16
static char graphics_bits[] = {
   char(0x3f), char(0xfe), char(0x9f), char(0xbc), char(0xcf), char(0xd9), char(0xe7), char(0xe3), char(0xf3), char(0xe7), char(0x79), char(0xca),
   char(0xbc), char(0x9d), char(0xde), char(0xb2), char(0x5c), char(0x8f), char(0x99), char(0xdf), char(0x33), char(0xd8), char(0xe7), char(0xd3),
   char(0xcf), char(0xc1), char(0x9f), char(0xcc), char(0x3f), char(0xfe), char(0xff), char(0xff)};
#define pin_groups_width 16
#define pin_groups_height 16
static char pin_groups_bits[] = {
   char(0xff), char(0xff), char(0xff), char(0xe1), char(0x7f), char(0xdc), char(0x3f), char(0xd6), char(0x1f), char(0xaa), char(0x01), char(0xb6),
   char(0x21), char(0xaa), char(0x21), char(0xb6), char(0x21), char(0xaa), char(0x01), char(0xb6), char(0x1f), char(0xaa), char(0x3f), char(0xd6),
   char(0xff), char(0xdc), char(0xff), char(0xe3), char(0xff), char(0xff), char(0xff), char(0xff)};
#define adapter_board_width 16
#define adapter_board_height 16
static char adapter_board_bits[] = {
   char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xfd), char(0xbf),
   char(0x01), char(0x80), char(0x01), char(0x80), char(0x13), char(0xc8), char(0x3b), char(0xdc), char(0xd7), char(0xeb), char(0xef), char(0xf7),
   char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff)};
#define pin_width 16
#define pin_height 16
static char pin_bits[] = {
 char(0x00), char(0x00), char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0x06), char(0x60), char(0x06), char(0x60), char(0xc6), char(0x63),
 char(0x66), char(0x66), char(0x26), char(0x64), char(0x26), char(0x64), char(0x66), char(0x66), char(0xc6), char(0x63), char(0x06), char(0x60),
 char(0x06), char(0x60), char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0x00), char(0x00)};
#define calibration_width 16
#define calibration_height 16
static char calibration_bits[] = {
   char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xe7), char(0x07), char(0xe0), char(0xf3), char(0xe7), char(0x83), char(0xe0),
   char(0x9b), char(0xe4), char(0x9f), char(0xfc), char(0x9f), char(0xfc), char(0x9f), char(0xfc), char(0x9f), char(0xfc), char(0x9f), char(0xfc),
   char(0x9f), char(0xfc), char(0x1f), char(0xfc), char(0xff), char(0xff), char(0xff), char(0xff)};
#define instanceMap_width 16
#define instanceMap_height 16
static unsigned char instanceMap_bits[] = {
   0x00, 0x00, // ................
   0x7F, 0xF0, // .*************..
   0x7F, 0xE0, // .************...
   0x60, 0x10, // .**........*....
   0x60, 0x10, // .**........*....
   0x61, 0xF0, // .**.****...*....
   0x61, 0x90, // .**.*..*...*....
   0x61, 0x90, // .**.*..*...*....
   0x60, 0x10, // .**.*..*........
   0x61, 0xF0, // .**.****........
   0x60, 0x00, // .**.............
   0x60, 0x00, // .**.............
   0x7F, 0xE0, // .************...
   0x7F, 0xF0, // .*************..
   0x00, 0x00, // ................
   0x00, 0x00  // ................
};
#define setup_width 16
#define setup_height 16
static char setup_bits[] = {
   char(0x1f), char(0xf8), char(0x0f), char(0xf0), char(0xe7), char(0xe7), char(0xf3), char(0xcf), char(0xf9), char(0x99), char(0xfc), char(0x38),
   char(0x7c), char(0x3c), char(0x3c), char(0x3e), char(0x3c), char(0x3f), char(0xfc), char(0x3f), char(0xfc), char(0x3f), char(0xf9), char(0x9f),
   char(0xf3), char(0xcf), char(0xe7), char(0xe7), char(0x0f), char(0xf0), char(0x1f), char(0xf8)};
#define connections_width 16
#define connections_height 16
static char connections_bits[] = {
   char(0xff), char(0xff), char(0xff), char(0xff), char(0x81), char(0xc1), char(0xbd), char(0xdd), char(0x85), char(0xd5), char(0xe5), char(0xd5),
   char(0x75), char(0xd4), char(0x35), char(0xd7), char(0x75), char(0xd4), char(0xe5), char(0xd5), char(0x85), char(0xd5), char(0xbd), char(0xdd),
   char(0x81), char(0xc1), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff)};

// GLOBAL DECLARATIONS ********************************************************
#include <tool_swto.hxx>
extern SwPackageObject * swtest;


// our global undo list --- should we have one for each editor instead?
extern UndoList SharedUndoList;
Cursor paneVc = None;
Cursor paneHc = None;

// 100195 05-20-2005 MEM
fast_help * fhelp = NULL;

// MODULE DECLARATIONS ********************************************************

// one object holder for each primary object with which package tool deals
evm_noname       *ab_holder         = NULL;
AdaptersPage     *AdaptersFrame     = NULL;
PingroupsPage    *PingroupsFrame    = NULL;
PintypesPage     *PintypesFrame     = NULL;
HighPowerPage    *HighPowerFrame    = NULL;
HighPowerEditorPage *HighPowerEditorFrame = NULL;
PintypeParameters *ParameterFrame   = NULL;
SerDesParameters *SerDesParametersFrame = NULL;
CalibrationsPage *CalibrationsFrame = NULL;
InstanceMapsPage *InstanceMapsFrame = NULL;
SiteSerMapPage    *SiteSerMapFrame = NULL;
PinSerMapPage     *PinSerMapFrame = NULL;
RefSerMapPage     *RefSerMapFrame = NULL;
PinSiteSerMapPage *PinSiteSerMapFrame = NULL;
SiteUserExprPage  *SiteUserExprFrame = NULL;
PinUserExprPage   *PinUserExprFrame = NULL;

Browser          *Explorer          = NULL;
SheetEditor      *CurrentEd         = NULL;
//SheetEditor      *SplashFrame       = NULL;
GraphicsPage     *GraphicsFrame     = NULL;
TocPage          *TocFrame = NULL;
SetupsPage       *SetupsFrame = NULL;
static int already_been_here = 0;  // Ivy magic, dont touch !
evm_dashboard *idashboard = NULL; // 86643
EV_Comm_Container *commholder =NULL; // 88214 9/21/04 VG

EV_Comm *parent_comm = NULL;
const char *comm_context = NULL;
evm_multimenu *menu_control_graphics = NULL;
/////////   digial specific stuff   ////////////////
char         dt_object_name[100];                // cmdline load of digital object
EV_Comm      *ObjMan_Comm = NULL;                 // object manager comm obj
EV_Comm 	 *expr_comm= NULL;
EV_Comm 	 *method_comm = NULL;

Time         delta_click = 200;
graybox      current_obj;
Pixmap       icon_map = None;
pm_cache     *status_icons_cache = NULL;
Cursor watch_cursor = 0;
ev_SiteNumber  siteNumber = 1;
Gcm *gcm = NULL;
Pixmap graphics_pix = None; // cell bitmaps 07-21-03 MEM
Pixmap pin_groups_pix = None; // cell bitmaps 07-21-03 MEM
Pixmap adapter_board_pix = None; // cell bitmaps 07-21-03 MEM
Pixmap pin_pix = None; // cell bitmaps 07-21-03 MEM
Pixmap calibration_pix = None; // cell bitmaps
Pixmap instanceMap_pix = None; 
Pixmap connections_pix = None; // cell bitmaps 07-21-03 MEM
Pixmap setup_pix = None; // cell bitmaps 07-21-03 MEM
Pixmap sermap_pix = None;
Pixmap sermap_site_pix = None;
Pixmap sermap_pin_pix = None;
pm_cache    *sermap_icons = NULL;
FlavorFinder *flavorFormDialog = NULL;
SpreadsheetInterface * LastSheet = NULL; // last sheet that had focus

// PROTOTYPES *****************************************************************
void ToolInit ();

void dt_cleanup (int sig = 0);
void Dt_sig_handler (int sig, int code=0, sigcontext *scp=0, char *addr=0);
void ev_usage ();
void evm_initialize_xdefault_list ();
void LoadObject(BaseSymbol *object_ptr);
void UnregisterAll(Boolean bAll);
void UpdateStatus(const char * msg) ;
void AlertStatus(const char * msg); // 86643 tools handle errors
extern void UpdateToolbars(boolean bCheckExplorer);
void delete_anon_object(); // val_SUSTAINING_79759
extern void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer ); // 100195 05-21-2005 MEM

void LoadAB( BaseSymbol *basesymbol_ptr );
void ClientMessageHandler ( Widget, XtPointer, XEvent *event );
extern void LoadAdapter( BaseSymbol *basesymbol_ptr );
extern void SetUpToolbars();
extern void SwapEditor ( spawn_context *data_capsule, bool examineObject );
void DoubleClickExplorer ( graybox *selected, graybox *sparen, bool examineObject=true );
void initalize_gcm ( Display *dpy, Window wid, const char * );  // generic gcm initialization
Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void ok_flavor_item(Widget, FlavorFinder *ff, XtPointer);
void SetSensitive(Widget w, Boolean bSet);
void update_color_labels(); // 12-10-96 VG
char **gen_a_trl ( const char *abname, const char *leaf, const char *sermapName );
void editButton_callback(Widget w, XtPointer client, XtPointer call);
// LTXtr14251 packageTool doesnt do logging function 4-21-99 VG
// log_actions.cxx 12-18-90 VG
void set_log ( EVO_Log *log_object );
void log_reset_callback(); // from m3_object_popup.ddh
void setup_pin_display ( int value );// dependant on "mode"
void pd_contents_mapper ( Widget sel_box );
void set_user_pin_text (int user_number, int lb_index, const char *usr_string );
void unpack_log ( int pin_col, int meas_col);
void unpack_log_colors ( int pin_col, int color_col );
void map_u1_contents(); // from pin_display.ddh
void map_u2_contents(); // from pin_display.ddh
void map_u3_contents(); // from pin_display.ddh
void set_log1_contents( const char *new_item ); // from pin_display.ddh
void set_log2_contents( const char *new_item ); // from pin_display.ddh
void set_log_colors( const char* new_item ); // from pin_display.ddh

void exit_tool_really_func()
{
    dt_cleanup(0);
}

int tool_fatal_X11_errors ( Display * )
{
    // Game over
    Dt_sig_handler(EV_X_FATAL_ERROR_SIGNAL);

    return 0; // to satisfy the prototype, but should never return!
              // if we do, then X will exit for us.
}
// 86384 06/08/04 MEM
#define MAX_EVOBJECTS 32000
int  tool_non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{
   char msg[256];
   memset(msg, 0, sizeof(msg));

   if (dP && x_error)
   {
      XGetErrorText ( dP, x_error->error_code, msg, sizeof(msg)-1 );
      if ( x_error->error_code == BadWindow)
      {
      	if ( x_error->resourceid > 0 )
	      {
        	  // clean up the bad windows as best as we can... otherwise we might
        	  // have system performance issues.
        	 TR_DEBUG0 ( DEVICE_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() BadWindow detected.");

        	 SharedMemory::lock shmLock;
        	 int matched = False;

        	 matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists

        	 TR_DEBUG2 ( DEVICE_TOOL,BIT_1,0,
        	   "tool_non_fatal_X11_errors() WindowID 0x%X %s in the TestProg",
                        	x_error->resourceid, (matched == TRUE) ? "was":"wasnt" );

        	 if ( matched == FALSE )                 // it wasn't in the testprog
        	 {                                       // we'll have to search the symboltable
        	    BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
        	    int ii=0, num=0;
        	    //for ( ii = 0; ii<MAX_EVOBJECTS; ii++ ) objects[num] = NULL; // zip list 7-29-93 VG
        	    memset(objects, 0, MAX_EVOBJECTS*sizeof(BaseSymbol*));

        	    num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
        	    TR_DEBUG1 ( DEVICE_TOOL,BIT_1,0,
                	 "tool_non_fatal_X11_errors() BadWindow scanning symbol table %d objects", num );
        	    for ( ii = 0; ii<num; ii++ )
        	    {
        	       if ( objects[ii] )
        	       {
                	  if ( objects[ii]->AmIRegistered( x_error->resourceid ) )
                	  {
                	     TR_DEBUG2 ( DEVICE_TOOL,BIT_1,0,
                	       "tool_non_fatal_X11_errors() WindowID 0x%X is in object %s, removing...",
                        	x_error->resourceid, objects[ii]->GetFullName()  );
                	     objects[ii]->UnRegister( x_error->resourceid );
                	     matched = True;
                	  }
        	       }
        	    }
        	 }
         TR_DEBUG1 ( DEVICE_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() done with scan. matched = %d", matched );
	}

         return ( 0 ); // we were may or may not have been successful in cleaning
                       // up the bad window
      }

      // we either didn't get a BadWindow or we weren't able to clean it up
      // all messages go to the tool's status bar.
      int msg_length = strlen(msg);
      const char *msg_format = " Display %X, Resource %X, Serial number %d, code %d:%d";
      int format_length = strlen(msg_format) + 51; // leave plenty of room for the additional

      if (msg_length < sizeof(msg)-format_length)
      {
          msg_length += sprintf( &msg[msg_length], msg_format,dP,
                                 x_error->resourceid, x_error->serial,
                                 x_error->request_code, x_error->minor_code );

          UpdateStatus(msg);
      }
      else
      {
          UpdateStatus("Unknown non-fatal X error occurred.");
      }
   }
   return 0;
}

void StoreTextIsVisible ( Widget thisSheet )
{
  // is this sheet the visible one ?
  if ( CurrentEd->GetSheetWidget() == thisSheet )
    return; // yes, were there.
  else // where are we, Kansas?
    {
      CurrentEd->SetViewable ( False ); // wack old editor
      if ( thisSheet == AdaptersFrame ->GetSheetWidget())
	{
      	  CurrentEd = (SheetEditor *)AdaptersFrame;
	  CurrentEd->SetViewable ( True ); // show new one
	  CurrentEd->Refresh(0);
	}
      else if ( thisSheet == PingroupsFrame->GetSheetWidget())
	{
	  CurrentEd = (SheetEditor *)PingroupsFrame;
	  CurrentEd->SetViewable ( True ); // show new one
	  CurrentEd->Refresh(0);
	}
      else if ( thisSheet == PintypesFrame->GetSheetWidget())
	{
	  CurrentEd = (SheetEditor *)PintypesFrame;
	  CurrentEd->SetViewable ( True ); // show new one
	  CurrentEd->Refresh(0);
	}
      else if ( thisSheet == CalibrationsFrame->GetSheetWidget())
	{
	  CurrentEd = (SheetEditor *)CalibrationsFrame;
	  CurrentEd->SetViewable ( True ); // show new one
	  CurrentEd->Refresh(0);
	}
      else if ( thisSheet == InstanceMapsFrame->GetSheetWidget())
	{
	  CurrentEd = (SheetEditor *)InstanceMapsFrame;
	  CurrentEd->SetViewable ( True ); // show new one
	  CurrentEd->Refresh(0);
	}
      else if ( thisSheet == TocFrame->GetSheetWidget())
	{
	  CurrentEd = (SheetEditor *) TocFrame;
	  CurrentEd->SetViewable ( True ); // show new one
	  CurrentEd->Refresh(0);
	}
      else if ( thisSheet == SetupsFrame->GetSheetWidget())
	{
	  CurrentEd = (SheetEditor *) SetupsFrame;
	  CurrentEd->SetViewable ( True ); // show new one
	  CurrentEd->Refresh(0);
	}
    else if ( thisSheet == PinSiteSerMapFrame->GetSheetWidget())
    {
      CurrentEd = (SheetEditor *)PinSiteSerMapFrame;
      CurrentEd->SetViewable (True );
      CurrentEd->Refresh(0);
    }
      else if ( thisSheet == RefSerMapFrame->GetSheetWidget())
    {
      CurrentEd = (SheetEditor *)RefSerMapFrame;
      CurrentEd->SetViewable (True );
      CurrentEd->Refresh(0);
    }
      else if ( thisSheet == SiteSerMapFrame->GetSheetWidget())
    {
      CurrentEd = (SheetEditor *)SiteSerMapFrame;
      CurrentEd->SetViewable (True );
      CurrentEd->Refresh(0);
    }
      else if ( thisSheet == SiteUserExprFrame->GetSheetWidget())
    {
      CurrentEd = (SheetEditor *)SiteUserExprFrame;
      CurrentEd->SetViewable (True );
      CurrentEd->Refresh(0);
    }
      else if ( thisSheet == PinSerMapFrame->GetSheetWidget())
    {
      CurrentEd = (SheetEditor *)PinSerMapFrame;
      CurrentEd->SetViewable (True );
      CurrentEd->Refresh(0);
    }
      else if ( thisSheet == PinUserExprFrame->GetSheetWidget())
    {
      CurrentEd = (SheetEditor *)PinUserExprFrame;
      CurrentEd->SetViewable (True );
      CurrentEd->Refresh(0);
    }

    }
}

void
set_watch_cursor(Window window_id, const char * str)
{
   static Cursor cursor;
   Display *dpy;

   dpy = XtDisplay(mainWindow);
   if (!cursor) {
      cursor = XCreateFontCursor(dpy, XC_watch);
   }
   XUndefineCursor( dpy, window_id );
   XDefineCursor( dpy , window_id, cursor );

   UpdateStatus (str);

   XFlush ( DisplayP ); // LTXtr25066, 01-21-03 MEM
}

void
reset_tool_cursor(Window window_id, const char *  )
{
   Display *dpy;

   dpy = XtDisplay(mainWindow);
   XUndefineCursor( dpy, window_id );

   //  UpdateStatus ( (char*)str ); // this is spammy, and no longer required 86643

   XFlush ( DisplayP ); // LTXtr25066, 01-21-03 MEM
}

void SetBusyCursor ( Widget widget, int to_set ) // in enVisionInit.cxx
{
  if ( widget )
    {
      if ( to_set )
	{
	  //	  XUndefineCursor( XtDisplay(widget), XtWindow (widget) );
	  if ( watch_cursor )
	    XDefineCursor ( DisplayP, XtWindow (mainWindow), watch_cursor );
	  XFlush( DisplayP );
	}
      else
	{
	  XUndefineCursor( DisplayP, XtWindow(mainWindow) );
	  XFlush( DisplayP );
	}
    }
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
  if  (CurrentEd)
    CurrentEd->Refresh(0);

  XFlush( DisplayP );
}

void set_pane_height (Widget w1,Widget w2, int new_height)
{
    Arg args[20];

    Dimension height1;
    Dimension height2;
    int tmp;

    XtSetArg (args[0], XmNheight, &height1 );
    XtGetValues(w1, args, 1);

    XtSetArg (args[0], XmNheight, &height2 );
    XtGetValues(w2, args, 1);

    tmp = height1 + height2;

    height1 = new_height;
    height2 = tmp - height1;

    XtSetArg (args[0], XmNallowResize, True);
    XtSetValues( XtParent(w1), args, 1);
    XtSetValues( w1, args, 1);
    XtSetValues( w2, args, 1);


    // Set minumum and maximum to the new values

    XtSetArg (args[0], XmNpaneMinimum, height2);
    XtSetValues( w2, args, 1);

    XtSetArg (args[0], XmNpaneMaximum, height2);
    XtSetValues( w2, args, 1);

    XtSetArg (args[0], XmNpaneMinimum, height1);
    XtSetValues( w1, args, 1);

    XtSetArg (args[0], XmNpaneMaximum, height1);
    XtSetValues( w1, args, 1);

    // set the new heights
    XtSetArg (args[0], XmNheight, height2);
    XtSetValues(w2, args, 1);

    XtSetArg (args[0], XmNheight, height1);
    XtSetValues(w1, args, 1);

    // Reset minumum and maximum to default values

    XtSetArg (args[0], XmNpaneMinimum, 1);
    XtSetValues( w2, args, 1);

    XtSetArg (args[0], XmNpaneMaximum, 1000);
    XtSetValues( w2, args, 1);

    XtSetArg (args[0], XmNpaneMinimum, 1);
    XtSetValues( w1, args, 1);

    XtSetArg (args[0], XmNpaneMaximum, 1000);
    XtSetValues( w1, args, 1);
}

/*
 * FUNCTION:    EnVisionInit
 * PURPOSE:     Does the enVision specific initialization for the tool.
 */
void EnVisionInit(Widget, Widget shell, XtAppContext context)
{
    char general_name[512];
    const char *icon_file = NULL;

    MTP_Client::SetContext(context);

    XmMainWindowSetAreas ( mainWindow, menuBar, NULL, NULL, NULL, mainForm  );
    //WindowID = XtWindow( XtParent(mainWindow) );
    //DisplayP = XtDisplay(mainWindow); // 08-26-2004 91722 MEM

    if( WindowID == 0 ) return;

	set_watch_cursor( WindowID, "Loading..." );

    // turn on our x error handlers. Note that we feed in our own fatal as we want to
    // try and clean up 79760 03/17/04 MEM
    evSetupX11ErrorHandlers((void*)tool_non_fatal_X11_errors, // 86384 06/08/04 MEM
                            (void*)tool_fatal_X11_errors);

    TR_DEBUG1 ( DEVICE_TOOL, BIT_10, 0, "enVisionInit() WindowID = 0x%X ", WindowID );
    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);


    // in SaUi this is EVM_LoadDoubleClickDefault
    DClickt = LoadDoubleClickDefault( DisplayP, "PackageTool" );
    watch_cursor = XCreateFontCursor (DisplayP, XC_watch  );

    EV_SetIconTitle(shell, program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon PackageTool icon
    EV_SetToolXpmIcon( shell, "PackageTool.xpm");

    EV_SetToolTitle(WindowID, XtDisplay(shell),
                    program_name, tr_sp->tshost,
                    tr_sp->tcid, EV_CURTP->GetProgNumber(),
                    EV_CURTP->GetDisplayableSite());

    initalize_gcm ( DisplayP, WindowID, program_name );
    evm_create_xdefault_dialog ( shell, gcm, program_name, xdef_changed_cb );
    evm_initialize_xdefault_list ();
    update_color_labels(); // 12-10-96 VG
    flavorFormDialog = new FlavorFinder( EV_CONNECTION_SETUP, shell, (XtCallbackProc)ok_flavor_item);


    // finish initializing the tool
    //Ev_Do_Show = 0;

    ToolInit();
    fhelp->set_enabled(XmToggleButtonGetState(viewMenuEnableToolTips));

    // create our holders for each of the possible primary objects
    ab_holder = new evm_noname ( mainWindow );
    ab_holder->set_tool_exit_function( exit_tool_really_func );
    ab_holder->set_tool_load_function ( LoadAB );
    ab_holder->set_tool_delo_function ( delete_anon_object );

    // now we can start to receive client messages
    //  XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
    XtAddEventHandler ( XtParent(mainWindow), NoEventMask, TRUE,  // install client message
                        (XtEventHandler)ClientMessageHandler,  NULL  );   // event handling function

    SharedMemory::lock shmLock;

    // spawning from some tool --

    EV_CURTP->Register();

    comm_context = NULL;
    if( parent_comm != NULL ) {
        TR_DEBUG0( DEVICE_TOOL, BIT_0, 0, "enter tr_main() EV_Comm object present, do init " );
        SharedMemory::lock shmLock;
        parent_comm->set_child_top_wid (WindowID);
        parent_comm->register_child (WindowID);
        parent_comm->notify_parent ( EV_CURSOR_CHANGE );
    }
//     if( parent_comm != NULL ) {
//         BaseSharedObject* temp = parent_comm->get_object_ptr();
//         if( temp != NULL ) {
//             LoadObject((BaseSymbol *)temp);
//         }
//     }
    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	ObjMan_Comm = commholder->alloc_comm (parent_comm, WindowID, EVC_objectmanager);
	expr_comm = commholder->alloc_comm (parent_comm, WindowID,EVC_expr ); // LTXun05506 execution field work
	method_comm = commholder->alloc_comm (parent_comm, WindowID,EVC_method);
      }

    SharedUndoList.RegisterUndoMenuItem(editUndoButton);
    SharedUndoList.RegisterRedoMenuItem(editRedoButton);

    if (Explorer) // we need to set this up first in this tool.
      Explorer->load_basesymbol ( NULL );

    if ( EV_CURTP->GetActiveLoadboard() != NULL ) { // mode switcher if active AB
       Explorer->ResyncObject( EV_CURTP->GetActiveLoadboard()->GetName() );
    }
    else Explorer->ChangeEntryCell(1, 0);
    // moved here so it can handle "other" objects passed it thru the parent_comm 8-11-03 VG
    if( parent_comm != NULL ) {
      BaseSharedObject* temp = parent_comm->get_object_ptr();
      comm_context = parent_comm->get_opt_uif1();
      if( temp != NULL ) {
          LoadObject((BaseSymbol *)temp);
      }
    }

    reset_tool_cursor( WindowID, "");
}


/*
 * FUNCTION:    ProcessInputArgs
 * PURPOSE:     Chunk through the input arguments to determine how the tool was
 *              spawned.
 */
void ProcessInputArgs(int argc, char ** argv)
{
    TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, "ProcessInputArgs() " );
    int arg_count = 0;

    if(argc > 1) {   // Check for command line arguments for object name, etc.
        for(arg_count = 1; arg_count < argc; arg_count++) {
            if(strcmp (argv[arg_count], EV_OPT_DIGITAL) == 0) {
                arg_count++;
                if(arg_count == argc) {
                    ev_usage();
                    Dt_sig_handler(0);
                }
                else {
                    strcpy (dt_object_name, argv[arg_count]);
                }
            }
            if(strcmp (argv[arg_count], EV_OPT_COMM) == 0) {
                arg_count++;             // obtain the parent wid
                if(arg_count == argc) { // no parent wid
                    ev_usage();
                    return;
                }
                else {
                   EV_CommPtr tt_ptr( argv[arg_count] );
                   parent_comm = tt_ptr.dref();
                }
            }
        }
    }
}

/*
 * FUNCTION:    ev_usage
 * PURPOSE:     Display the usage information for the Digital Tool
 */
void ev_usage()
{
    TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, " " );
    fprintf (stderr,"usage: packageTool [-options]\n");
    fprintf (stderr,"where options include:\n");
    fprintf (stderr,"-digital <digital_object_name>\n");
}

/*
 * FUNCTION:    Dt_sig_handler
 * PURPOSE:     Do any clean-up necessary as part of dealing with the
 *              signal.
 */
void Dt_sig_handler (int sig, int code, sigcontext *scp, char *addr)
{
    TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, "Dt_sig_handler () enter " );

    if ( already_been_here == 0 ) // 83895 3-10-04 MEM
      {
        already_been_here = 1;


        sur_main_rtm.set_exit_stack (sig,code,scp,addr);

        //log crash to file (if this was a crash)
        switch (sig)
          {
          case EV_X_FATAL_ERROR_SIGNAL : // comes from our X error handler.
          case SIGHUP :
          case SIGINT :
          case SIGTERM :
          case SIGPIPE : // these are not crashes
            break;
          default :
          std::string mystack;
          if ( TR_DEBUG ( TRIGGER_TOOL, BIT_31, 0 ) )
          {
            evm_get_stack(sig,mystack); // stack collection 145836 MEM
          }
          ev_mtbfErrorLog(sig, "crash", "PackageTool", mystack.c_str() );
          break;

          }

        if ( sig == SIGSEGV || sig == SIGBUS )
          {
            tr_cleanup();
          }
        dt_cleanup(sig);
    }
    else
      {
        exit( 0 );
      }
    TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, "Dt_sig_handler () exit " );
}


/*
 * FUNCTION:    dt_cleanup
 * PURPOSE:     Release any memory that we might be holding. Do any
 *              necessary unregistering.
 */
void dt_cleanup (int sig )
{
     /*
     *                        IMPORTANT
     *
     * this call can be called at any point in the program's
     * life after the signal handlers have been attached. Do not rely
     * on pointers to always be initialized - CHECK EVERYTHING!
     * If you delete or close something - NULL IT!
     *
     *                      TRUST NO ONE
     */

    // fprintf(stderr, "exit_tool_really packageTool %d and %d\n",
    //            (int)DisplayP, (int)WindowID);

    TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, "dt_cleanup () enter " );

    static int exit_tool_sema = 0;
        
    if (!exit_tool_sema && DisplayP) { // 91722 8-26-2004 MEM
      exit_tool_sema = 1;
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
          delete swtest;
          swtest = NULL;
      }

      if (mainWindow) {
          // stop listening client message event handling function
          // we cannot accept incoming messages when we are shutting down.
          XtRemoveEventHandler ( XtParent(mainWindow), NoEventMask, TRUE,
                                 (XtEventHandler)ClientMessageHandler,  NULL  );
      }

      // do this now so as not to risk ErrorTool w/ non-fatal x errors
      ev_reset_X11_error_handlers();   // send x errors back to stdout

      // if we're in the fatal x error situation, check to see if we still can
      // talk with the display
      Display *tmp_display = NULL;
      if (sig == EV_X_FATAL_ERROR_SIGNAL) tmp_display = XOpenDisplay(NULL);

      // We really want to clean up if we can. If we don't clean up, it leads to BadWindows.
      // If we're not in a fatal x error condition, then we can ask for the semaphore
      // and wait until we can get it. If we ARE in a fatal x error condition, then
      // first we must have a display and the semaphore must be available otherwise
      // we'll hang around fer ever. 79760 3-15-04 MEM
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if ( sig != EV_X_FATAL_ERROR_SIGNAL
           || (tmp_display && tryShmLock)) {
            SharedMemory::lock shmLock;

            // notify the test tool comm object that the child is NULL
            if (EV_CURTP)EV_CURTP->UnRegister(); //LTXun06839 get rid of bad windows 10-1-99 VG

            UnregisterAll(TRUE);

	    //  SPR155972 8.01.2015 Lidia
            if( parent_comm != NULL && parent_comm->get_child_wid()) // 91722 8-26-2004 MEM
		parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool
	      
	    commholder = EV_CURTP->GetCommContainer();
	    if (commholder)
	      {
			if ( parent_comm && ObjMan_Comm ) {
				ObjMan_Comm->set_parent_comm(0);
				ObjMan_Comm->set_parent_wid(parent_comm->get_parent_wid());
			}
			if ( parent_comm && expr_comm ) {
				expr_comm->set_parent_comm(0);
				expr_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
			if ( parent_comm && method_comm ) {
				method_comm->set_parent_comm(0);
				method_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
		commholder->dealloc_comm(parent_comm);
		ObjMan_Comm = NULL;
		expr_comm = NULL;
		method_comm = NULL;
		parent_comm = NULL;
	      }

             // 91722 8-26-2004 MEM
            if (menu_control_graphics) {
                delete menu_control_graphics;
                menu_control_graphics = NULL;
            }
            if (mainWindow) {
                if ( graphics_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), graphics_pix  );
                    graphics_pix = None;
                }
                if ( adapter_board_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), adapter_board_pix  );
                    adapter_board_pix = None;
                }
                if ( pin_groups_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), pin_groups_pix  );
                    pin_groups_pix= None;
                }
                if ( pin_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), pin_pix  );
                    pin_pix = None;
                }
                if ( calibration_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), calibration_pix  );
                    calibration_pix = None;
                }
                if ( instanceMap_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), instanceMap_pix  );
                    instanceMap_pix = None;
                }
                if ( connections_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), connections_pix  );
                    connections_pix = None;
                }
                if ( setup_pix != None ) {
                    XmDestroyPixmap( XtScreen(mainWindow), setup_pix  );
                    setup_pix = None;
                }
                if (sermap_pix != None) {
                    XmDestroyPixmap( XtScreen(mainWindow), sermap_pix );
                    sermap_pix = None;
                }
                if (sermap_pin_pix != None) {
                    XmDestroyPixmap( XtScreen(mainWindow), sermap_pin_pix );
                    sermap_pin_pix = None;
                }
                if (sermap_site_pix != None) {
                    XmDestroyPixmap( XtScreen(mainWindow), sermap_site_pix );
                    sermap_site_pix = None;
                }
                if ( paneVc != None ){
                     XFreeCursor ( XtDisplay(mainWindow), paneVc );
                     paneVc = None;
                }
                if ( paneHc != None ){
                     XFreeCursor ( XtDisplay(pintypetPanedWindow), paneHc );
                     paneHc = None;
                }
                if (watch_cursor != None) {
                    XFreeCursor ( DisplayP,watch_cursor );
                    watch_cursor = None;
                }
            }
            SharedUndoList.UnRegisterAll();

            if (status_icons_cache) {delete status_icons_cache;}
            if (AdaptersFrame) {delete AdaptersFrame; AdaptersFrame = NULL; }
            if (PingroupsFrame) {delete PingroupsFrame;  PingroupsFrame = NULL;}
            if (PintypesFrame) {delete PintypesFrame;  PintypesFrame = NULL;}
            if (ParameterFrame) {delete ParameterFrame; ParameterFrame = NULL; }
            if (SerDesParametersFrame) { delete SerDesParametersFrame; SerDesParametersFrame = NULL; }
            if (CalibrationsFrame) {delete CalibrationsFrame; CalibrationsFrame = NULL;}
            if (InstanceMapsFrame) {delete InstanceMapsFrame; InstanceMapsFrame = NULL;}
            if (SiteUserExprFrame) { delete SiteUserExprFrame; SiteUserExprFrame = NULL; }
            if (SiteSerMapFrame) { delete SiteSerMapFrame; SiteSerMapFrame = NULL; }
            if (PinUserExprFrame) { delete PinUserExprFrame; PinUserExprFrame = NULL; }
            if (PinSerMapFrame) { delete PinSerMapFrame; PinSerMapFrame = NULL; }
            if (RefSerMapFrame) { delete RefSerMapFrame; RefSerMapFrame = NULL; }
            if (PinSiteSerMapFrame) { delete PinSiteSerMapFrame; PinSiteSerMapFrame = NULL; }
            if (sermap_icons) { delete sermap_icons; sermap_icons = NULL; }

            if (Explorer) {delete Explorer; Explorer = NULL;}
            //delete SplashFrame; SplashFrame = NULL;
            if (TocFrame) {delete TocFrame; TocFrame = NULL;}
            if (SetupsFrame) {delete SetupsFrame; SetupsFrame = NULL;}
            if (GraphicsFrame) {delete GraphicsFrame; GraphicsFrame = NULL;}
            if (HighPowerEditorFrame) {delete HighPowerEditorFrame; HighPowerEditorFrame = NULL;}
            if (Toolbarx) {delete Toolbarx; Toolbarx = NULL;}
            if(ab_holder) {delete ab_holder; ab_holder = NULL;}
            if (flavorFormDialog) {delete flavorFormDialog;}
            if (fhelp){delete fhelp;fhelp = NULL;} // 100195 5-21-2005 MEM
            if (idashboard) delete idashboard; idashboard = NULL; // 86643
      }
      if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
      tmp_display = NULL;
      // 08-26-2004 91722 MEM
      if (DisplayP) XCloseDisplay(DisplayP);
      DisplayP = NULL;
      tr_cleanup();
      TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, "dt_cleanup () exit " );
    }
    exit(0);
}


/*
 * FUNCTION:    set_message_text
 * PURPOSE:     Stick the string into the text portion of the widget.
 */
void set_message_text ( Widget w, const char* string )  {
    TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, "set_message_text() " );
    if( string == NULL )
        XmTextSetString( w, (char *)"" );
    else
        XmTextSetString( w, (char *)string );
}

void initalize_gcm ( Display *dpy, Window wid, const char * )  // generic gcm initialization
{

   TR_DEBUG0( DEVICE_TOOL,BIT_2,0,"Enter initalize_gcm()");

   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   // WindowID = wid;
   // DisplayP = dpy; // 08-26-2004 91722 MEM
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )
   {
      gcm->set_display(dpy);
      gcm->set_screen ( DefaultScreen( gcm->get_display() ));
      gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
      gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() ));
      if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
      else  gcm->mono_init();

      gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_name );
      gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "textFont", program_name );
      gcm->init_font ( GCM_FONT_2, gcm->get_display(), "variable", "8ptFont",  program_name );
      gcm->init_font ( GCM_FONT_3, gcm->get_display(), "variable", "10ptFont", program_name );
      gcm->init_font ( GCM_FONT_4, gcm->get_display(), "variable", "12ptFont", program_name );
      gcm->init_font ( GCM_FONT_5, gcm->get_display(), "variable", "14ptFont", program_name );
      gcm->init_font ( GCM_FONT_6, gcm->get_display(), "variable", "18ptFont", program_name );
      gcm->init_font ( GCM_FONT_7, gcm->get_display(), "variable", "24ptFont", program_name );

//-----------------------------------------------------------------------------------------//
//                                  C O L O R S                                            //
//-----------------------------------------------------------------------------------------//
      gcm->init_color( PINNAME_COLOR, gcm->get_display(), gcm->get_cmap(),
                       "black", "pinName", program_name, GCM_BLACK );
      gcm->init_color( PINGROUP_COLOR_FG, gcm->get_display(), gcm->get_cmap(),
                       "#FFFF00"/*yellow*/, "pinGroupForeground", program_name, GCM_BLACK );
      gcm->init_color( PINGROUP_COLOR_BG, gcm->get_display(), gcm->get_cmap(),
                       "#D3D3D3"/*lightgray*/, "pinGroupBackground", program_name, GCM_BLACK );
      gcm->init_color(  DEVICE_PIN_FG, gcm->get_display(), gcm->get_cmap(),
                        "#FFFF00"/*yellow*/, "devicePinForeground", program_name, GCM_BLACK );
      gcm->init_color( DEVICE_PIN_BG, gcm->get_display(), gcm->get_cmap(),
                       "#D2B48C"/*tan*/, "devicePinBackground", program_name, GCM_BLACK );
      gcm->init_color( DEVICE_PIN_SELECT, gcm->get_display(), gcm->get_cmap(),
                       "#FFA500"/*orange*/, "devicePinSelect", program_name, GCM_BLACK );
      gcm->init_color( DEVICE_PIN_TEXT, gcm->get_display(), gcm->get_cmap(),
                       "black", "devicePinText", program_name, GCM_BLACK );
      gcm->init_color( ALIGN_GRID, gcm->get_display(), gcm->get_cmap(),
                       "#00FFFF"/*cyan*/, "grid", program_name, GCM_BLACK );
      gcm->init_color(  LOG_COLOR1, gcm->get_display(), gcm->get_cmap(),
                        "#FF0000"/*red*/, "logColor0", program_name, GCM_BLACK );
      gcm->init_color( LOG_COLOR2, gcm->get_display(), gcm->get_cmap(),
                       "#006400"/*darkgreen*/, "logColor1", program_name, GCM_BLACK );
      gcm->init_color( LOG_COLOR3, gcm->get_display(), gcm->get_cmap(),
                       "#00FFFF"/*cyan*/, "logColor2", program_name, GCM_BLACK );
      gcm->init_color( LOG_COLOR4, gcm->get_display(), gcm->get_cmap(),
                       "#FFC0CB"/*pink*/, "logColor3", program_name, GCM_BLACK );
      gcm->init_color( LOG_COLOR5, gcm->get_display(), gcm->get_cmap(),
                       "#EE82EE"/*violet*/, "logColor4", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_1, gcm->get_display(), gcm->get_cmap(),
                       "#FF0000"/*red*/, "paletteColor0", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_2, gcm->get_display(), gcm->get_cmap(),
                       "#00FF00"/*green*/, "paletteColor1", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_3, gcm->get_display(), gcm->get_cmap(),
                       "#0000FF"/*blue*/, "paletteColor2", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_4, gcm->get_display(), gcm->get_cmap(),
                       "#FFFF00"/*yellow*/, "paletteColor3", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_5, gcm->get_display(), gcm->get_cmap(),
                       "#C0C0C0"/*gray*/, "paletteColor4", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_6, gcm->get_display(), gcm->get_cmap(),
                       "#5F9EA0"/*cadetblue*/, "paletteColor5", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_7, gcm->get_display(), gcm->get_cmap(),
                       "#FFC0CB"/*pink*/, "paletteColor6", program_name, GCM_BLACK );
      gcm->init_color( PAL_COLOR_8, gcm->get_display(), gcm->get_cmap(),
                       "#00FFFF"/*cyan*/, "paletteColor7", program_name, GCM_BLACK );
      gcm->init_color(  PAL_COLOR_9, gcm->get_display(), gcm->get_cmap(),
                        "#B03060"/*maroon*/, "paletteColor8", program_name, GCM_BLACK );
      gcm->init_color( SHADOW_TOP, gcm->get_display(), gcm->get_cmap(),
                       "white", "topShadow", program_name, GCM_WHITE );
      gcm->init_color( SHADOW_BOTTOM, gcm->get_display(), gcm->get_cmap(),
                       "black", "bottomShadow", program_name, GCM_BLACK );
      gcm->init_color ( CELL_BORD_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "black", "cellBorder", program_name, GCM_BLACK );
      gcm->init_color ( CELL_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "black", "cellForeground", program_name, GCM_BLACK );
      gcm->init_color ( TITLE_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "black", "title", program_name, GCM_BLACK );
      gcm->init_color ( TOGGLE_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#00FF7F"/*SpringGreen*/, "toggle", program_name, GCM_BLACK );

      gcm->init_color( RO_COLOR, gcm->get_display(), gcm->get_cmap(),
		       "#B6AEA6", "readOnlyColor", program_name, GCM_WHITE );
      gcm->init_color( CELL_BORDER_COLOR, gcm->get_display(), gcm->get_cmap(),
		       "gray60", "borderColor", program_name, GCM_BLACK );
      //        gcm->init_color( CELL_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),
      //                         "black", "textColor", program_name, GCM_BLACK );
      gcm->init_color( SELECT_COLOR, gcm->get_display(), gcm->get_cmap(),
		       "#CCCCCC", "selectColor", program_name, GCM_BLACK );

      gcm->init_gc ( -1, wid, GCM_FONT_0, 0 );   // init all GCs

      if ( gcm->get_planes() > 8 ) {
         XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color(GCM_WHITE) );
      }

      gcm->scan_Xdefaults ( program_name );

      gcm->change_font_in_gc ( GCM_FONT_1, GCM_4 );
      gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
      gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
      gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
      gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );

  }
  TR_DEBUG0( DEVICE_TOOL,BIT_2,0,"End initalize_gcm()");
}

void update_color_labels()  // 12-10-96 VG
{
  XtVaSetValues ( color0Label, XmNbackground, gcm->get_color( PAL_COLOR_1 ), NULL );
  XtVaSetValues ( color1Label, XmNbackground, gcm->get_color( PAL_COLOR_2 ), NULL );
  XtVaSetValues ( color2Label, XmNbackground, gcm->get_color( PAL_COLOR_3 ), NULL );
  XtVaSetValues ( color3Label, XmNbackground, gcm->get_color( PAL_COLOR_4 ), NULL );
  XtVaSetValues ( color4Label, XmNbackground, gcm->get_color( PAL_COLOR_5 ), NULL );
  XtVaSetValues ( color5Label, XmNbackground, gcm->get_color( PAL_COLOR_6 ), NULL );
  XtVaSetValues ( color6Label, XmNbackground, gcm->get_color( PAL_COLOR_7 ), NULL );
  XtVaSetValues ( color7Label, XmNbackground, gcm->get_color( PAL_COLOR_8 ), NULL );
  XtVaSetValues ( color8Label, XmNbackground, gcm->get_color( PAL_COLOR_9 ), NULL );


  Widget submenu = NULL;

  XtVaGetValues( colorOptionMenu, XmNsubMenuId, &submenu, NULL);
  if (submenu == NULL) return;

  Widget *children = NULL;
  int nn= 0, number = 0;
  XtVaGetValues ( submenu, XmNchildren, &children, XmNnumChildren, &number, NULL );
  if ( number <= 0 ) return;
  if ( children == NULL ) return;
  for ( nn=0; nn<number; nn++)
    if ( children[nn] != NULL )
      XtVaSetValues ( children[nn], XmNbackground, gcm->get_color( PAL_COLOR_1+nn ), NULL );

  XtVaGetValues ( colorOptionMenu, XmNchildren, &children, XmNnumChildren, &number, NULL );
  if ( number <= 0 ) return;
  if ( children == NULL ) return;
  for ( nn=0; nn<number; nn++)
    if ( children[nn] != NULL )
	XtVaSetValues ( children[nn], XmNbackground, gcm->get_color( PAL_COLOR_1 ), NULL );

}

/*
 * FUNCTION:    unregisterIt
 * PURPOSE:     Helper function for UnregisterAll
 */
void unregisterIt(evm_noname *holder, Boolean bAll)
{
    BaseSymbol *tmp_obj = NULL;
    SharedMemory::lock shmLock;

    if(holder) {
        tmp_obj = holder->get_old_object();
        if( tmp_obj ) {
            if( tmp_obj->AmIRegistered() ) {
                tmp_obj->UnRegister (); // unregister object
            }
        }

        // if told to unregister all, then we need to unregister the
        // new object also.
        if(bAll == TRUE) {
            tmp_obj = holder->get_object();
            if (tmp_obj) {
                if( tmp_obj->AmIRegistered() ) {
                    tmp_obj->UnRegister (); // unregister object
                }
            }
        }
    }
}

/*
 * FUNCTION:    UnregisterAll
 * PURPOSE:     unregisters any and all objects that we were registered with.
 *              If bAll is TRUE, then we're going to unregister the new objects
 *              also. Otherwise, we only unregister the old objects.
 */
void UnregisterAll(Boolean bAll)
{

    unregisterIt(ab_holder, bAll);
    current_obj.Zap(); // we are no longer pointed at anything.
}

/*
 * FUNCTION:    CloseAll
 * PURPOSE:     Unregisters from all of the objects and then clears the
 *              references in each of the holders..
 */
void CloseAll()
{
    UnregisterAll(TRUE);
    if(ab_holder) ab_holder->clear_object_reference();
}

/*
 * FUNCTION:    LoadObject
 * PURPOSE:     Determines the type of base symbol and then loads it.
 */
void LoadObject(BaseSymbol *object_ptr)
{
  ev_type type = EV_NOTHING;
  char * message = NULL;
  const char * name = NULL;
  char **mytrl = NULL;

  if(object_ptr != NULL)
    {
      type = object_ptr->GetType();
      name = object_ptr->GetName();

      if(name) {
          message = new char[strlen(name) + 40];
          sprintf(message, "\"%s\" was loaded.", name );
      }
      if ( Explorer && ( EV_CURTP->GetActiveLoadboard() != NULL )) { // mode switcher if active AB
         Explorer->ChangeEntryCell(1, 0);
         Explorer->ResyncObject( EV_CURTP->GetActiveLoadboard()->GetName() );
      }
    switch(type)
	{
    case EV_PIN:
        if ( EV_CURTP->GetActiveLoadboard() != NULL )
          {
            mytrl = gen_a_trl ( EV_CURTP->GetActiveLoadboard()->GetName(),
                    NULL, NULL );
            if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
            delete [] mytrl;
            mytrl = NULL;
          }
        break;
	case EV_PIN_GROUP :
	  if (name)
	    {
	      mytrl = gen_a_trl ( "Pin Groups", NULL, NULL );
	      if ( Explorer ) Explorer->SetBrowserToPath( mytrl );
	      delete [] mytrl;
	      mytrl = NULL;
	    }
	  break;
	case EV_PIN_TYPE :
	  if (name)
	    {
	      mytrl = gen_a_trl ( "Pin Types", NULL, NULL );
	      if ( Explorer ) Explorer->SetBrowserToPath( mytrl );
	      delete [] mytrl;
	      mytrl = NULL;
	    }
	  break;
	case EV_CONNECTION_SETUP :
	  if (name)
	    {
	      mytrl = gen_a_trl ( "Setup", NULL, NULL );
	      if ( Explorer ) Explorer->SetBrowserToPath( mytrl );
	      delete [] mytrl;
	      mytrl = NULL;
	    }
	  break;
	case EV_LOG :
	  {
	    if ( EV_CURTP->GetActiveLoadboard() != NULL )
	      {
		mytrl = gen_a_trl ( EV_CURTP->GetActiveLoadboard()->GetName(),
				    "Graphics", NULL );
		if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
		delete [] mytrl;
		mytrl = NULL;
	      }
	    EVO_Log *our_log = (EVO_Log *)object_ptr;
	    set_log (our_log);
	  }
	break;
	case EV_LOADBOARD : // fall thru ??
	  if (name)
	    {
          if (Explorer) {
              if (comm_context && (comm_context[0] != '\0'))
                  mytrl = gen_a_trl(name, "Serialization Map", comm_context);
              else
                  mytrl = gen_a_trl(name, NULL, NULL);
              Boolean status = Explorer->SetBrowserToPath( mytrl );
              delete [] mytrl;
              mytrl = NULL;
              // Do not override the message status
              if (comm_context && (comm_context[0] != '\0') && (status == False))
              {
                  if (message) 
				  {
					  delete []message;
				  }
                  return;
              }
          }
	    }
	  break;

	default:
	  {
	    delete []message;
	    message = NULL;

	    message = new char[120];

	    if(name)
		sprintf(message, "\"%s\" Can not be loaded by packageTool.", name );
	    else
		sprintf(message, "Object type can not be loaded by packageTool." );

	  }
	  break;
        }

      if (message != NULL)
	{
	  UpdateStatus(message);
	  delete []message;
	}
    }
  else if (Explorer)
    {
      Explorer->load_basesymbol ( NULL );
      if( CurrentEd )
	{
	  CurrentEd->SetViewable ( False ); // wack old editor
	  CurrentEd = (SheetEditor *)TocFrame; // lock
	  LastSheet = NULL; // can't go back
	  CurrentEd->SetViewable ( True );    // and load
	}
    }

}

/*
 * FUNCTION:    ToolInit
 * PURPOSE:     Now that the UI is built, add the control (application) logic
 *              and hook the two together
 */
void ToolInit()
{
    Cardinal ac = 0;
    Arg      args[50];
    Pixel    bg = 0, fg = 1;

    Dimension height = 0;
    XtVaGetValues(mainPanedWindow, XmNheight, &height, NULL);
    XtVaSetValues( mainPanedWindow,
                   XmNsashHeight, height,
                   XmNsashWidth, 10,
                   XmNsashIndent, 0, NULL );

    // val's special paned window sash resizer
    XtAddEventHandler ( mainPanedWindow, StructureNotifyMask, False,
                        (XtEventHandler)ev_sash_handler, (XtPointer)NULL );

    // val's special paned window sash resizer
    XtAddEventHandler ( sermapPanedWindow, StructureNotifyMask, False,
                        (XtEventHandler)ev_sash_handler, (XtPointer)NULL );
    set_pane_height( pinSiteSerMapWindow, refSerMapWindow, 150);

    // val's special paned window sash resizer
    XtAddEventHandler ( pinSerMapPanedWindow, StructureNotifyMask, False,
                        (XtEventHandler)ev_sash_handler, (XtPointer)NULL );
    set_pane_height( pinSerMapWindow, pinUserExprWindow, 150);

    // val's special paned window sash resizer
    XtAddEventHandler ( siteSerMapPanedWindow, StructureNotifyMask, False,
                        (XtEventHandler)ev_sash_handler, (XtPointer)NULL );

    set_pane_height( siteSerMapWindow, siteUserExprWindow, 150) ;

    Dimension width = 0;
    XtVaGetValues(pintypetPanedWindow, XmNwidth, &width, NULL);
    XtVaSetValues( pintypetPanedWindow,
                   XmNsashHeight, 10,
                   XmNsashWidth, width,
                   XmNsashIndent, 0, NULL );

    // val's special paned window sash resizer
    XtAddEventHandler ( pintypetPanedWindow, StructureNotifyMask, False,
                        (XtEventHandler)ev_sash_handler, (XtPointer)NULL );

    if ( paneVc == None ) // create new cursor for sashes
    {
        paneVc = XCreateFontCursor (XtDisplay(mainPanedWindow), XC_sb_h_double_arrow );
    }
    if ( paneHc == None ) // create new cursor for sashes
    {
        paneHc = XCreateFontCursor (XtDisplay(pintypetPanedWindow), XC_sb_v_double_arrow );
    }

    Widget *children = NULL;  // this section of code changes CREATED sash cursors. It will not
    int ww = 0, num_children; // get the uncreated ones... maybe have to do something on child manages.
    XtVaGetValues( mainPanedWindow, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
    //	  XtUnmanageChild (ParentPane);
    for( ww=0; ww<num_children; ww++) {
          if (( children[ww] )
    	  && ( XmIsSash ( children[ww] ))
    	  && ( XtWindow (children[ww]) )) {
    	XDefineCursor ( XtDisplay(mainPanedWindow), XtWindow (children[ww]), paneVc );
      }
    }
    XtVaGetValues( pintypetPanedWindow, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
    for( ww=0; ww<num_children; ww++) {
          if (( children[ww] )
    	  && ( XmIsSash ( children[ww] ))
    	  && ( XtWindow (children[ww]) )) {
    	XDefineCursor ( XtDisplay(pintypetPanedWindow), XtWindow (children[ww]), paneHc );
      }
    }
    XtVaGetValues( sermapPanedWindow, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
    for( ww=0; ww<num_children; ww++) {
          if (( children[ww] )
          && ( XmIsSash ( children[ww] ))
          && ( XtWindow (children[ww]) )) {
        XDefineCursor ( XtDisplay(sermapPanedWindow), XtWindow (children[ww]), paneHc );
      }
    }

    XtVaGetValues( pinSerMapPanedWindow, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
    for( ww=0; ww<num_children; ww++) {
          if (( children[ww] )
          && ( XmIsSash ( children[ww] ))
          && ( XtWindow (children[ww]) )) {
        XDefineCursor ( XtDisplay(pinSerMapPanedWindow), XtWindow (children[ww]), paneHc );
      }
    }

    XtVaGetValues( siteSerMapPanedWindow, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
    for( ww=0; ww<num_children; ww++) {
          if (( children[ww] )
          && ( XmIsSash ( children[ww] ))
          && ( XtWindow (children[ww]) )) {
        XDefineCursor ( XtDisplay(siteSerMapPanedWindow), XtWindow (children[ww]), paneHc );
      }
    }



    // 100195 05-21-2005 MEM
    fhelp = new fast_help(mainWindow);
    fhelp->set_output_callback(fast_help_cb);
    fhelp->set_enabled(True);

    SetUpToolbars();
    XtVaSetValues ( pinssCommandText, XmNeditMode, XmMULTI_LINE_EDIT,
                    XmNresizeHeight, True, NULL );

    // reset our status background to be that of the window. That way,
    // it show up as one might expect.
    // XtVaGetValues( mainWindow, XmNbackground, &bg, XmNforeground, &fg, NULL );
    // XtVaSetValues( statusText, XmNbackground, bg, NULL );

    XtUnmanageChild(mainWindow );
    idashboard = new evm_dashboard ( mainWindow, "ltx.bm" ); // 86643
    XtManageChild(mainWindow);
    XtVaSetValues(mainWindow,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);



	int planes = XDisplayPlanes( XtDisplay(mainWindow),
								 DefaultScreen(XtDisplay(mainWindow)) );

    graphics_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
						XtWindow(mainWindow),
						(char*)graphics_bits,
						graphics_width,
						graphics_height,
						fg, bg, planes );

    if ( gcm )
      bg = gcm->get_color (PAL_COLOR_4);
    pin_groups_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
						  XtWindow(mainWindow),
						  (char*)pin_groups_bits,
						  pin_groups_width,
						  pin_groups_height,
						  fg, bg, planes );

    if ( gcm )
      bg = gcm->get_color (PAL_COLOR_2);
    adapter_board_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
						     XtWindow(mainWindow),
						     (char*)adapter_board_bits,
						     adapter_board_width,
						     adapter_board_height,
						     fg, bg, planes );

    if ( gcm )
      bg = gcm->get_color (PAL_COLOR_8);
    pin_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
					   XtWindow(mainWindow),
					   (char*)pin_bits,
					   pin_width,
					   pin_height,
					   fg, bg, planes );

    if ( gcm )
      bg = gcm->get_color (PAL_COLOR_6);
    calibration_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
						   XtWindow(mainWindow),
						   (char*)calibration_bits,
						   calibration_width,
						   calibration_height,
						   fg, bg, planes );

    if ( gcm )
        bg = gcm->get_color (PAL_COLOR_6);
        instanceMap_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
						   XtWindow(mainWindow),
						   (char*)instanceMap_bits,
						   instanceMap_width,
						   instanceMap_height,
						   fg, bg, planes );

    if ( gcm )
      bg = gcm->get_color (PAL_COLOR_8);
    connections_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
						   XtWindow(mainWindow),
						   (char*)connections_bits,
						   connections_width,
						   connections_height,
						   fg, bg, planes );

    if ( gcm )
      bg = gcm->get_color (PAL_COLOR_7);
    setup_pix = XCreatePixmapFromBitmapData( XtDisplay(mainWindow),
					     XtWindow(mainWindow),
					     (char*)setup_bits,
					     setup_width,
					     setup_height,
					     fg, bg, planes );

    sermap_icons = new pm_cache(sermapPanedWindow);
    sermap_icons->load_xpm_data ((char**) sermap_16, SERMAP_ICON );
    sermap_icons->load_xpm_data ((char**) sermap_pin_16, SERMAP_PIN_ICON);
    sermap_icons->load_xpm_data ((char**) sermap_site_16, SERMAP_SITE_ICON );

    sermap_pix = sermap_icons->get_pm_at(SERMAP_ICON);
    sermap_pin_pix = sermap_icons->get_pm_at(SERMAP_PIN_ICON);
    sermap_site_pix = sermap_icons->get_pm_at(SERMAP_SITE_ICON);

    XtVaSetValues( pinssCommandText, XmNeditMode, XmMULTI_LINE_EDIT,
                   XmNresizeHeight, True, NULL );

    //  LoadStatusIcons();
    int gstate = XmToggleButtonGetState( graphicsEditButton );
    if (gstate) XtManageChild ( geditForm );
    else  XtUnmanageChild ( geditForm );
    SetSensitive ( keepButton, gstate );
    SetSensitive ( colorOptionMenu, gstate );
    SetSensitive ( objectOptionMenu, gstate );

	// create our explorer frame. this frame sits on the left side of the work
    // area and navigates through the current object set.
    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, lefthscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, leftvscrollBar); ac++;

    // reset our status background to be that of the window. That way,
    // it show up as one might expect.
    //XtVaGetValues( mainWindow, XmNbackground, &bg, NULL );
    //XtVaSetValues( statusText, XmNbackground, bg, NULL );

    // create our browser widget
    Explorer = new Browser(args, ac, browserSpreadsheet);

    /////////////////// Begin Editor Creation Here //////////////////////////

    // create the splash editor. This frame is the blank frame set to the right
    // of the browser.

  //  SplashFrame = new SheetEditor(NULL, adapterForm);

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, pinssHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, pinssVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pinssCommandText); ac++;
    AdaptersFrame = new AdaptersPage( args, ac, pinssSpreadsheet, pinssForm,
				      "Adapter Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, pingroupHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, pingroupVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pingroupCommandText); ac++;
    PingroupsFrame = new PingroupsPage( args, ac, pingroupSpreadsheet, pingroupForm,
					"Pin Group Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, pintypeHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, pintypeVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pintypeCommandText); ac++;
    PintypesFrame = new PintypesPage( args, ac, pintypeSpreadsheet, pintypeForm,
				      "Pin Type Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, highPowerHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, highPowerVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pintypeCommandText); ac++;
    HighPowerFrame = new HighPowerPage( args, ac, highPowerSpreadsheet, pintypeForm );

    ac = 0;
    //XtSetArg(args[ac], spreadsheetNhScrollBar, highPowerEditorHscrollBar); ac++;
    //XtSetArg(args[ac], spreadsheetNvScrollBar, highPowerEditorVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pintypeCommandText); ac++;
    HighPowerEditorFrame = new HighPowerEditorPage( args, ac, highPowerEditorSpreadsheet,
						    pintypeForm );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pintypeCommandText); ac++;
    SerDesParametersFrame = new SerDesParameters( args, ac, serDesSpreadsheet, pintypeForm); //pintypeCommandText);


    ac = 0; /// the parameter display is different! 6-14-02 VG
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, parameterHscrollBar ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, parameterVscrollBar ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pintypeCommandText); ac++;
    ParameterFrame = new PintypeParameters ( args, ac, parameterSpreadsheet, pintypeForm); //pintypeCommandText );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, calibrationHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, calibrationVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, calibrationCommandText); ac++;
    CalibrationsFrame = new CalibrationsPage ( args, ac, calibrationSpreadsheet, calibrationForm,
					       "Calibration Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, instanceMapHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, instanceMapVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, instanceMapCommandText); ac++;
    InstanceMapsFrame = new InstanceMapsPage ( args, ac, instanceMapSpreadsheet, instanceMapForm,
					       "Instance Map Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, setupHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, setupVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, setupCommandText); ac++;
    SetupsFrame = new SetupsPage ( args, ac, setupSpreadsheet, setupForm,
				   "Setup Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, pinSiteSerMapHSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, pinSiteSerMapVSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, sermapCommandText); ac++;
    PinSiteSerMapFrame = new PinSiteSerMapPage ( args, ac, pinSiteSerMapSheet, sermapEditForm,
                                                 "Site/Pin Serialization Map Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, refSerMapHSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, refSerMapVSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, sermapCommandText); ac++;
    RefSerMapFrame = new RefSerMapPage ( args, ac, refSerMapSheet, sermapEditForm,
                                                 "Ref SerMap Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, pinSerMapHSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, pinSerMapVSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pinSerMapCommandText); ac++;
    PinSerMapFrame = new PinSerMapPage ( args, ac, pinSerMapSheet, pinSerMapEditForm,
                                             "Pin Serialization Map Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, pinUserExprHSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, pinUserExprVSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, pinSerMapCommandText); ac++;
    PinUserExprFrame = new PinUserExprPage ( args, ac, pinUserExprSheet, pinSerMapEditForm,
                                             "Pin Serialization Map User Expression Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, siteSerMapHSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, siteSerMapVSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, siteSerMapCommandText); ac++;
    SiteSerMapFrame = new SiteSerMapPage ( args, ac, siteSerMapSheet, siteSerMapEditForm,
                                             "Site Serialization Map Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, siteUserExprHSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, siteUserExprVSb); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, siteSerMapCommandText); ac++;
    SiteUserExprFrame = new SiteUserExprPage ( args, ac, siteUserExprSheet, siteSerMapEditForm,
                                             "Site Serialization Map User Expression Editor" );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, adapterHscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, adapterVscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, adapterCommandText); ac++;
    TocFrame = new TocPage ( args, ac, adapterSpreadsheet, adapterForm,
			     "Adapter List" );

    XmProcessTraversal( browserSpreadsheet, XmTRAVERSE_CURRENT); // focus, grasshopper

    ac = 0;
    GraphicsFrame = new GraphicsPage ( args, ac, NULL, graphicsForm, "Graphics Editor" );
    GraphicsFrame->log_widgets ( graphicsArea, graphicsVscrollBar, graphicsHscrollBar,
				 graphicsEditButton,
				 objectOptionMenu, colorOptionMenu, keepButton );

    AddToolTip( idashboard->GetWidget(EMV_D_CONTAINER), "Status Bar");
    AddToolTip( connectionCommandText, "Connection Formula Bar");
    AddToolTip( connectionSpreadsheet,"Connection Editor");
    AddToolTip( adapterCommandText, "Adapter List Formula Bar");
    AddToolTip( adapterSpreadsheet,"Adapter List Editor");
    AddToolTip( graphicsArea, "Graphics Editor");
    AddToolTip( setupSpreadsheet,"Setup Editor");
    AddToolTip( setupCommandText, "Setup Formula Bar");
    AddToolTip( calibrationCommandText, "Calibration Formula Bar");
    AddToolTip( calibrationSpreadsheet, "Calibration Editor");
    AddToolTip( instanceMapCommandText, "Instance Map Formula Bar");
    AddToolTip( instanceMapSpreadsheet, "instance Map Editor");
    AddToolTip( parameterSpreadsheet,"Pin Type Parameter Viewer");
    AddToolTip( pintypeCommandText,"Pin Type Formula Bar");
    AddToolTip( highPowerEditorSpreadsheet,"Advanced High Power Viewer");
    AddToolTip( highPowerSpreadsheet,"High Power Viewer");
    AddToolTip( pintypeSpreadsheet,"Pin Type Editor");
    AddToolTip( pingroupSpreadsheet,"Pin Group Editor");
    AddToolTip( pingroupCommandText,"Pin Group Formula Bar");
    AddToolTip( pinssSpreadsheet,"Adapter Editor");
    AddToolTip( pinssCommandText,"Adapter Formula Bar");
    AddToolTip( serDesSpreadsheet,"Advanced HSIO Parameter Viewer");
    AddToolTip( sermapCommandText, "Serialization Map Formular Bar");
    AddToolTip( pinSiteSerMapSheet, "Site/Pin(s) Serialization Map Editor");
    AddToolTip( refSerMapSheet, "Reference Serialization Map Editor");
    AddToolTip( pinSerMapCommandText, "Pin Serialization Map Formular Bar");
    AddToolTip( pinSerMapSheet, "Pin(s) Serialization Map Editor");
    AddToolTip( pinUserExprSheet, "Pin Serialization Map User Expression Editor");
    AddToolTip( siteSerMapCommandText, "Site Serialization Map Formular Bar");
    AddToolTip( siteSerMapSheet, "Site Serialization Map Editor");
    AddToolTip( siteUserExprSheet, "Site Serialization Map User Expression Editor");




    // add the undo support
    // digitalUndoList.RegisterUndoMenuItem(editUndoButton);
    //  digitalUndoList.RegisterRedoMenuItem(reDoButton);
    // GlobalsFrame->SetUndoList(&digitalUndoList);

    CurrentEd = TocFrame;
    TocFrame->SetViewable(True);
    //TocFrame->ExamineObject(NULL);
    // digitalUndoList.RegisterUndoMenuItem(editUndoButton);
    // digitalUndoList.RegisterRedoMenuItem(reDoButton);
    // digitalUndoList.MonitorActivate(globalsCommandText);
    // GlobalsFrame->SetUndoList(&digitalUndoList);

    // Make the High Power Editor available only to the high power pins/
    XtUnmanageChild(highPowerToggle);
    UpdateStatus("PackageTool is ready.");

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

/*
 * FUNCTION:    UpdateStatus
 * PURPOSE:     Display the message in the status area of the tool
 */
void UpdateStatus(const char * msg)
{
  if (idashboard)
    idashboard->SetMessage ( msg );
}

void AlertStatus (const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );
}

/*
 * FUNCTION:    GetSheetInterface
 * PURPOSE:     Attempts to find the given widget against the applicaitons
 *              list of spreadsheet widgets
 */
SpreadsheetInterface * GetSheetInterface( Widget thisSheet )
{
	SpreadsheetInterface *interface = NULL;
	if ( thisSheet && XtIsSubclass( thisSheet, spreadsheetWidgetClass )) {
		XtVaGetValues( thisSheet, spreadsheetNinterface, &interface, NULL );
		if (( interface )
			&& ( ( AdaptersFrame == interface ) ||
				 ( PingroupsFrame == interface )||
				 ( PintypesFrame == interface ) ||
				 ( CalibrationsFrame == interface )||
                 ( InstanceMapsFrame == interface )||
				 ( GraphicsFrame == interface ) ||
				 ( TocFrame == interface ) ||
				 ( SetupsFrame == interface ) ||
                 ( SerDesParametersFrame == interface) ||
                 ( PinSiteSerMapFrame == interface ) ||
                 ( RefSerMapFrame == interface ) ||
                 ( PinSerMapFrame == interface ) ||
                 ( PinUserExprFrame == interface ) ||
                 ( SiteSerMapFrame == interface ) ||
                 ( SiteUserExprFrame == interface ) ||
		                 ( ParameterFrame == interface )) ) {

				return interface;
		}
	}
    return NULL;
}

void RefreshTool()
{
	const char *editor = NULL;

 //   CurrentEd->ExamineObject( NULL );

	if ( PingroupsFrame == CurrentEd ) {
		editor = "Pin Groups";
	}
	else if ( PintypesFrame == CurrentEd ) {
        editor = "Pin Types";
        ParameterFrame->Refresh();
        if(SerDesParametersFrame)
            SerDesParametersFrame->RedrawAll(); //Refresh();
        if (HighPowerFrame) {
            HighPowerFrame->RedrawAll();
        }
	}
	else if ( SetupsFrame == CurrentEd ) {
		editor = "Setup";
	}
	else if ( TocFrame == CurrentEd ) {
		editor = "Test Program";
	} else if ( CurrentEd == PinSiteSerMapFrame || CurrentEd == RefSerMapFrame) {
        PinSiteSerMapFrame->ExamineObject(NULL);
        RefSerMapFrame->ExamineObject(NULL);
    } else if ( CurrentEd == SiteSerMapFrame || CurrentEd == SiteUserExprFrame ) {
        SiteSerMapFrame->Refresh(0);
        SiteUserExprFrame->Refresh(0);
    } else if ( CurrentEd == PinSerMapFrame || CurrentEd == PinUserExprFrame ) {
        PinSerMapFrame->Refresh(0);
        PinUserExprFrame->Refresh(0);
    }
    else if (CurrentEd == CalibrationsFrame)
      CalibrationsFrame->Refresh(0); // parameter 0 doesn't dictate anything or change behavior.  Same is true for the above "Refresh" calls
    else if (CurrentEd == InstanceMapsFrame)
      InstanceMapsFrame->Refresh(0);


    if (editor)
        Explorer->ChangeEntryCell(1, 0);
	Explorer->ResyncObject( editor );

}


#ifndef LOG_OBJECT_HXX
#include  "Log.hxx"       // 12-18-90 VG
#endif

// LTXtr14251 packageTool doesnt do logging function 4-21-99 VG
//                                 As defined in EVO_Log.hxx
//                                 ==========================
#define DT_HINT_TOOL               EVS_HINT_STATEMENT_ID
#define DT_HINT_GROUP              EVS_DT_HINT_PIN_COL
#define DT_HINT_UTEXT              EVS_DT_HINT_UP_PIN_DISPLAY
#define DT_HINT_LTEXT              EVS_DT_HINT_LO_PIN_DISPLAY
#define DT_HINT_COLOR              EVS_DT_HINT_COLOR_COL
#define DT_HINT_USER1_CONTENTS     EVS_DT_HINT_USER1_COL
#define DT_HINT_USER2_CONTENTS     EVS_DT_HINT_USER2_COL
#define DT_HINT_FONT               7

static EVO_Log *local_log = NULL;
static int user0_column = -1; // column with pin-whatever indexes in them
static int user1_column = -1; // data column 1
static int user2_column = -1; // data column 2
static int color_column = -1; // color column

//////////////////////////////////////////////////////////  utility functions

void set_log ( EVO_Log *log_object )
{
   TR_DEBUG1 ( DEVICE_TOOL, BIT_9, 0, "ENTER set_log(%x)", log_object );
   SharedMemory::lock shmLock;
   int num = 0;
   int log1=-1, log2=-1;
   int set1= 0, set2 = 0;
   int user_font = -1;

   if ( local_log != NULL )
   {
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"reset_log(%X) hint 0 = %d (identifies tool as DT)",
		local_log, local_log->GetDataHint(DT_HINT_TOOL ) );
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"reset_log(%X) hint 1 = %d (decode pinexpr column)",
		local_log, local_log->GetDataHint(DT_HINT_GROUP ) );
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"reset_log(%X) hint 2 = %d (decode upper text)",
		local_log, local_log->GetDataHint(DT_HINT_UTEXT ));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"reset_log(%X) hint 3 = %d (decode lower text)",
		local_log, local_log->GetDataHint(DT_HINT_LTEXT ));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"reset_log(%X) hint 4 = %d (decode color col)",
		local_log, local_log->GetDataHint(DT_HINT_COLOR ));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"reset_log(%X) hint 5 = %d (text source for user 1)",
		local_log, local_log->GetDataHint(DT_HINT_USER1_CONTENTS));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"reset_log(%X) hint 6 = %d (text source for user 2)",
		local_log, local_log->GetDataHint(DT_HINT_USER2_CONTENTS));

     TR_DEBUG1 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 set_log(), resetting local log %s", EV_NS(local_log->GetName()) );
     log_reset_callback(); // from m3_object_popup.ddh
     local_log = NULL;
   }

   local_log = log_object;
   TR_DEBUG4 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 set_log() log %X = %s, local_log %X = %s ",
      log_object, EV_NS(log_object->GetName()), local_log,  EV_NS(local_log->GetName()) );

   if ( local_log )  // gather some stats ...
   {
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"BIT_9 set_log(%X) local_log hint 0 = %d (identifies tool as DT)",
		 local_log, local_log->GetDataHint(DT_HINT_TOOL ) );
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"BIT_9 set_log(%X) local_log hint 1 = %d (decode pinexpr column)",
		 local_log, local_log->GetDataHint(DT_HINT_GROUP ) );
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"BIT_9 set_log(%X) local_log hint 2 = %d (decode upper text)",
		 local_log, local_log->GetDataHint(DT_HINT_UTEXT ));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"BIT_9 set_log(%X) local_log hint 3 = %d (decode lower text)",
		 local_log, local_log->GetDataHint(DT_HINT_LTEXT ));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"BIT_9 set_log(%X) local_log hint 4 = %d (decode color col)",
		 local_log, local_log->GetDataHint(DT_HINT_COLOR ));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"BIT_9 set_log(%X) local_log hint 5 = %d (text source for user 1)",
		local_log, local_log->GetDataHint(DT_HINT_USER1_CONTENTS));
      TR_DEBUG2 ( DEVICE_TOOL, BIT_9, 0,
		"BIT_9 set_log(%X) local_log hint 6 = %d (text source for user 2)",
		local_log, local_log->GetDataHint(DT_HINT_USER2_CONTENTS));


      /*if ( local_log->GetDataHint(DT_HINT_TOOL) == int ( DEVICE_TOOL ) ) // DT hints !!*/
      if ( local_log->GetDataHint(DT_HINT_TOOL) == int ( EVS_TOOLTYPE_DEVICETOOL ) ) // DT hints !!
      {
         if ( local_log->GetDataHint(DT_HINT_GROUP) != -1 )  // decode pin-whatever column
           user0_column = local_log->GetDataHint(DT_HINT_GROUP);

         if ( local_log->GetDataHint(DT_HINT_UTEXT) != -1 )  // decode display for upper text
           set1 = local_log->GetDataHint(DT_HINT_UTEXT);

         if ( local_log->GetDataHint(DT_HINT_LTEXT) != -1 )  // decode display for lower text
           set2 = local_log->GetDataHint(DT_HINT_LTEXT);

         if ( local_log->GetDataHint( DT_HINT_COLOR ) != -1 )  // decode color col
           color_column = local_log->GetDataHint( DT_HINT_COLOR );

         if ( local_log->GetDataHint( DT_HINT_USER1_CONTENTS ) != -1 )  // contents of user 1
           user1_column  = local_log->GetDataHint( DT_HINT_USER1_CONTENTS );

//         if ( local_log->GetDataHint( DT_HINT_USER2_CONTENTS ) != -1 )  // contents of user 2
//           user2_column  = local_log->GetDataHint( DT_HINT_USER2_CONTENTS );

         if ( local_log->GetDataHint( DT_HINT_FONT ) != -1 )  // font for display
           user_font = local_log->GetDataHint( DT_HINT_FONT );

// unpack_log ( user0_column, user1_column, user2_column );
         unpack_log ( user0_column, user1_column ); // works only with composites (does color and text)
// unpack_log_colors ( user0_column,  color_column );
// // change_display_arbiters ( set1, set2 ); // change pin display dialog selections
// // change_pin_contents ( set1, set2, user_font ); // change contents of pins to ppid/tc

	 if ( GraphicsFrame == NULL ) return;
	 node_list *headx =  GraphicsFrame->get_head();
	 if (headx == NULL ) return;

	 headx->set_text_view ( set1, set2 );
	 EVM_set_radio( leftTextRadioBox, set1 );
	 EVM_set_radio( rightTextRadioBox, set2 );
	 headx->set_font_view ( user_font );
	 EVM_set_radio( fontPointRadioBox, user_font );
      }
   }
}


void pd_contents_mapper ( Widget sel_box )
{
  SharedMemory::lock shmLock;
  char_list_xt *Items = NULL;
  int i = 0, num = 0;

  if ( local_log )
    {
      if ( local_log->GetMaxColumnIndex() > -1 )
	{
	  num = local_log->GetMaxColumnIndex() + 1;
	  Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
	  for ( i=0; i<num; i++)
	    {
	      Items->set_entry( i, local_log->ColumnTitle(i)  );
	    }

	  if ( sel_box )
	    {
	      Widget list = XmSelectionBoxGetChild( sel_box, XmDIALOG_LIST);
	      XmListDeleteAllItems ( list );
	      XmListAddItems ( list, Items->create_string_table(), num, 0 );
	    }
	  delete Items;
	  Items = NULL;
	}
    }
}

int pd_string_resolver ( const char *title_name )  // to get name to index mapping
{
  SharedMemory::lock shmLock;
  static int log_index = 0;
  int num = 0;

  if ( local_log )
    {
      if ( local_log->GetMaxColumnIndex() > -1 )
	{
	  num = local_log->GetMaxColumnIndex() + 1;
	  for ( log_index=0; log_index<num; log_index++)
	    if ( strcmp ( local_log->ColumnTitle(log_index), title_name ) == 0 )
	      {
		return ( log_index );
	      }
	}
    }
  return (-1); // error
}

/////////////////////////////////////////////////////////////////////////
void set_user_pin_text (int user_number, int lb_index, const char *usr_string )
{
  dt_pin *temp_pin = NULL;
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;

  temp_pin = (dt_pin*)headx->get_bgo_at_loadboard_index ( lb_index ); // returns dt_pin at lb index N
  if ( temp_pin )
    {
      if ( usr_string )
	temp_pin->set_user_char( user_number, usr_string );
    }
}

//////////////////////////////////////////////////////////////
void unpack_log ( int pin_col, int meas_col)
{
  SharedMemory::lock shmLock;
  int i = 0, num = 0, cl = 4;
  evs_basic_type meas_type = evs_basic_type(), pin_type = evs_basic_type();
  char buffer[132];
  dt_pin *temp_pin = NULL;
  if ( local_log )
    {
      pin_type = local_log->GetBasicType( pin_col );
      if ( pin_type == EVS_TYPE_PIN )
	{
	  meas_type = local_log->GetBasicType( meas_col );
	  //   tr_assert ( meas_type == EVS_TYPE_COMPOSITE ); //removed to fix LTXtr05430, 3-37-96 VG
	  num = local_log->GetMaxRowIndex( pin_col );
	  if ( num > -1 ) // 3-4-93 VG spr.0684, you can thank me later, Jose.
	    {
	      for ( i=0; i<num+1; i++)
		{
		  switch ( meas_type ) // to fix LTXtr05430, 3-37-96 VG
		    {
		    case EVS_TYPE_EXPR:
		      sprintf ( buffer,"%s",EV_NS(local_log->GetValue(meas_col,i)));
		      break;
		    case EVS_TYPE_INT:
		      sprintf ( buffer,"%d",local_log->GetIntValue(meas_col,i));
		      break;
		    case EVS_TYPE_STRING:
		      sprintf ( buffer,"%s",EV_NS(local_log->GetString(meas_col,i)));
		      break;
		    case EVS_TYPE_COMPOSITE:
		      {
			EV_LogComposite *comp = local_log->GetLogComposite(meas_col,i);
			if ( comp != NULL )
			  {
			    cl = comp->GetCompositeColorIndex();
			    sprintf ( buffer,"%s",EV_NS(local_log->GetValue(meas_col,i)));
			  }
		      }
		    break;
		    default:
		      buffer[0] = '\0';
		      break;
		    }
		  set_user_pin_text ( 0, local_log->GetIntValue(pin_col,i), buffer );
		  // return dt_pin at lb index N
		  if ( GraphicsFrame == NULL ) return;
		  node_list *headx =  GraphicsFrame->get_head();
		  if (headx == NULL ) return;

		  temp_pin = (dt_pin*)headx->get_bgo_at_loadboard_index ( local_log->GetIntValue(pin_col,i) );
		  if ( cl > 4 ) cl = 4;                     // otherwise is clipped at 4
		  if ( temp_pin ) temp_pin->setSelect( LOG_COLOR1+cl );
		}
	    }
	}
    }
}

void unpack_log_colors ( int pin_col, int color_col )
{
  int i = 0,num = 0, cl = 0;
  evs_basic_type ncolor = evs_basic_type(), pin = evs_basic_type();
  dt_pin *temp_pin = NULL;
  SharedMemory::lock shmLock;
  if ( local_log )
    {
      pin = local_log->GetBasicType( pin_col );
      ncolor = local_log->GetBasicType( color_col );
      num = local_log->GetMaxRowIndex( pin_col );
      if ( num > 0 )
	{
	 if ( GraphicsFrame == NULL ) return;
	 node_list *headx =  GraphicsFrame->get_head();
	 if (headx == NULL ) return;

	  for ( i=0; i<num+1; i++)
	    {
	      switch ( ncolor )
		{
		case EVS_TYPE_RESULT :
		case EVS_TYPE_COLOR_INDEX :
		  temp_pin = (dt_pin*)headx->get_bgo_at_loadboard_index ( local_log->GetIntValue(pin_col,i) ); // returns dt_pin at lb index N
		  cl = local_log->GetIntValue(color_col,i); // expect 0-4 range in dt_pin object
		  if ( cl > 4 ) cl = 4;                     // otherwise is clipped at 4
		  if ( temp_pin ) temp_pin->setSelect( LOG_COLOR1+cl );
		  break;
		default : break;
		}
	    }
	}
    }
}

//////////////////////////////////////////////////////////  od callbacks

void log_reset_callback() // from m3_object_popup.ddh
{
  dt_pin *temp_pin = NULL;
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;

  for (int i=0; i<1024; i++ )
  {
     temp_pin = (dt_pin*)headx->get_bgo_at_loadboard_index ( i );
     if ( temp_pin )
        temp_pin->reset_user();
  }
}

void map_u1_contents() // from pin_display.ddh
{
   TR_DEBUG0 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 map_u1_contents()" );
   pd_contents_mapper ( pd_upper_box );
}

void map_u2_contents() // from pin_display.ddh
{
   TR_DEBUG0 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 map_u2_contents()" );
   pd_contents_mapper ( pd_lower_box );
}

void map_u3_contents() // from pin_display.ddh
{
   TR_DEBUG0 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 map_u3_contents()" );
   pd_contents_mapper ( pd_color_box );
}

// from callback for pd_upper_box...
void set_log1_contents( const char *new_item ) // from pin_display.ddh
{
   TR_DEBUG1 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 set_log1_contents(%s)", EV_NS(new_item) );
   user1_column = pd_string_resolver (new_item);    // lookup ColumTitle to "index" mapping
   unpack_log ( user0_column, user1_column ); // works only with composites (does color and text)
   if ( GraphicsFrame == NULL ) return;
   node_list *headx =  GraphicsFrame->get_head();
   if (headx == NULL ) return;
   headx->draw_list();
}

// from callback for pd_lower_box...
void set_log2_contents( const char *new_item ) // from pin_display.ddh
{
  TR_DEBUG1 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 set_log2_contents(%s)", EV_NS(new_item) );
  user2_column = pd_string_resolver (new_item);    // lookup ColumTitle to "index" mapping
  unpack_log ( user0_column, user1_column ); // works only with composites (does color and text)
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  headx->draw_list();
}

void set_log_colors( const char *new_item ) // from pin_display.ddh
{
   TR_DEBUG1 ( DEVICE_TOOL, BIT_9, 0, "BIT_9 set_log_colors(%s)", EV_NS(new_item) );
   color_column = pd_string_resolver (new_item);    // lookup ColumTitle to "index" mapping
   unpack_log_colors ( user0_column, color_column );
   if ( GraphicsFrame == NULL ) return;
   node_list *headx =  GraphicsFrame->get_head();
   if (headx == NULL ) return;
   headx->draw_list();
}
