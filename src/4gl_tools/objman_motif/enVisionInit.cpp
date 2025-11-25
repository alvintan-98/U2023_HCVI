////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// This file initializes enVision specific UI objects after BX gets done.
#define GCM_COLOR_0 2
#define GCM_COLOR_1 3
#define GCM_COLOR_2 4
#define GCM_COLOR_3 5
#define GCM_COLOR_4 6
#define GCM_COLOR_5 7
#define GCM_COLOR_6 8
#define GCM_COLOR_7 9
#define GCM_COLOR_8 10

#define closef_width 16
#define closef_height 16
// c++0x and higher do not allow narrowing conversion (from int to char) in {}
// cast to char explicitly instead
static char closef_bits[] = {
   char(0x00), char(0x00), char(0xfc), char(0x00), char(0xfc), char(0x00), char(0x00), char(0x00), char(0xfe), char(0x7f), char(0xfe), char(0x7f),
   char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0xfe), char(0x7f),
   char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0x00), char(0x00), char(0x00), char(0x00)};

#define openf_width 16
#define openf_height 16
static char openf_bits[] = {
   char(0x00), char(0x00), char(0xa8), char(0x00), char(0x54), char(0x00), char(0x00), char(0x00), char(0xaa), char(0x2a), char(0x54), char(0x15),
   char(0x2a), char(0x00), char(0x14), char(0x7f), char(0x8a), char(0xff), char(0xc4), char(0x7f), char(0xe2), char(0x3f), char(0xf0), char(0x1f),
   char(0xf8), char(0x0f), char(0xf8), char(0x03), char(0x00), char(0x00), char(0x00), char(0x00)};

#define file_width 16
#define file_height 16
static char file_bits[] = {
   char(0x00), char(0x00), char(0x00), char(0x00), char(0xf0), char(0x01), char(0x10), char(0x02), char(0xf0), char(0x07), char(0x10), char(0x08),
   char(0xf0), char(0x0f), char(0x10), char(0x08), char(0xf0), char(0x0f), char(0x10), char(0x08), char(0xf0), char(0x0f), char(0x10), char(0x08),
   char(0xf0), char(0x0f), char(0x00), char(0x00), char(0x00), char(0x00), char(0x00), char(0x00)};


#include <tool_globals.hxx>
#include "include/common_code.hxx"
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif
#include <Xm/ToggleB.h>
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <tool_swto.hxx>
extern SwObjmanObject *swtest;

const char time_line[2] = { 1, 2 }; // forward referenced lines

Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void check_double_click(XEvent *, int, int);
void client_message_handler( Widget, XtPointer, XEvent * );
void disable_menu_bar();
void enable_menu_bar();
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_destroy_xdefault_dialog ();
void evm_initialize_xdefault_list ();
void fill_filter_list( int );
void load_list();  // 9-2-93 VG in ApplicationArea.cxx
void reset_tool_cursor();
void set_load_flag();
void set_message_text ( Widget, char* );
void setup_ltx_logo_bitmap();
void exit_tool_really(int sig = 0);
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void xdef_changed_cb( Widget, XtPointer, XtPointer);

extern int16 my_sender_id;
extern int16 sender_id;
extern int16 command_id;
extern XtAppContext app;  // 6-24-93 VG

static int already_been_here = 0;  // Ivy magic, dont touch !
static int col_to_sort = -1;
static Widget fileSelector = NULL; // 7-8-93 VG
Pixmap folderopen_pixmap = None, folderclose_pixmap = None, file_pixmap = None;

evm_dashboard *idashboard = NULL; // 86643
EV_Comm *parent_comm = NULL;
Gcm *gcm = NULL;
obj_frame *lowerArea = NULL;
int_resource *save_backups = NULL;

#define NUM_LCL_COMM 256

EV_Comm_Container *commholder = NULL; // 88214 9/22/04 VG
EV_Comm *local_comm [NUM_LCL_COMM];


void UpdateStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetMessage ( string );
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );
}


// define a 1 tool per object type policy 9-22-04 VG

EV_Comm_tool_ref evtype_to_tool ( ev_type etyp )
{
  if ( etyp == EV_BEGIN_TYPES) return EVC_null;
  if ( etyp == EV_LOADBOARD) return EVC_device;		/* Loadboard object */
  if ( etyp == EV_PIN_GROUP) return EVC_device;		/* PinGroup object */
  if ( etyp == EV_LEVELS) return EVC_levels;		/* Levels object */
  if ( etyp == EV_PATTERN_GROUP) return EVC_pattern;		/* PatternGroup */
  if ( etyp == EV_SPEC) return EVC_spec;		/* Spec object */
  if ( etyp == EV_FLOW) return EVC_flow;		/* Flow object */
  if ( etyp == EV_PARAM) return EVC_spec;		/* Param object */
  if ( etyp == EV_PIN_TYPE) return EVC_device;		/* PinType object */
  if ( etyp == EV_TEST_OPTIONS) return EVC_null;		/* operator variables */
  if ( etyp == EV_PLOT) return EVC_plot_data;		/* EVO_Plot object */
  if ( etyp == EV_RESERVED_WORD) return EVC_null;		/* EVO_SymbolTable reserved word */
  if ( etyp == EV_MID_TEST_METHOD) return EVC_method;		/* mid test method */
  if ( etyp == EV_MASK) return EVC_spec;		/* EVO_Mask object */
  if ( etyp == EV_TRIGGER) return EVC_trigger;		/* Trigger object */
  if ( etyp == EV_PIN) return EVC_device;		/* EVO_Pin object */
  if ( etyp == EV_ICON) return EVC_photo_edit;		/* EVO_Icon */
  if ( etyp == EV_LOG) return EVC_log;		/* LOG */
  if ( etyp == EV_PAT_SEQ) return EVC_pseq;		/* EVO_PSeq object */
  if ( etyp == EV_TEST_PROG) return EVC_expr;  /*TestProg object */ /* 117048 07-11-2008 AE */
  if ( etyp == EV_AXIS) return EVC_axis;		/* EVO_Axis object */
  if ( etyp == EV_WFCAPTURE) return EVC_wf_capture;		/* EVO_WFCapture object */
  if ( etyp == EV_THREAD) return EVC_pseq;		/* EVO_Thread object */
  if ( etyp == EV_ZIPPER) return EVC_null;		/* evz_ZipperTable object */
  if ( etyp == EV_HARDWARE) return EVC_hardware;		/* EVO_Hardware object */
  if ( etyp == EV_SEARCH) return EVC_null;		/* EVO_Search object */
  if ( etyp == EV_MID_USER_FUNC) return EVC_method;		/* mid user func */
  if ( etyp == EV_MID_DLOG_FORMAT) return EVC_method;		/* mid dlog format */
  if ( etyp == EV_MID_EXT_INTF) return EVC_method;		/* mid ext intf */
  if ( etyp == EV_NULL_SYMBOL) return EVC_null; /* ev_type is only a place holder in the symbol table */
  if ( etyp == EV_TI_PATTERN) return EVC_pattern;	/* ev_type for the pattern object (D1/Q1).  */
  if ( etyp == EV_PATTERN_LV) return EVC_pattern;		/* pattern load variation */
  if ( etyp == EV_WAVEFORM_TABLE) return EVC_waveform;		/* EVO_WFTable object */
  if ( etyp == EV_SIGNAL_HEADER) return EVC_null;		/* EVO_SignalHeader class */
  if ( etyp == EV_WFC_TABLE) return EVC_wfcell;		/* EVO_WFTable for WFCapture */
  if ( etyp == EV_EXTINTF) return EVC_null;		/* EVO_ExtIntf object */
  if ( etyp == EV_WAFER_DESCRIPTOR) return EVC_wafer;		/* EVO_WaferDescriptor */
  if ( etyp == EV_NEW_FLOW) return EVC_flow;         	/* ev_type for the redesign flow object */
  if ( etyp == EV_SUBFLOW) return EVC_flow;          	/* ev_type for the subflow object */
  if ( etyp == EV_SHARED_SUBFLOW) return EVC_flow;   		/* ev_type for the shared subflow object */
  if ( etyp == EV_FLOWNODE) return EVC_flow;         	/* ev_type for the flownode object */
  if ( etyp == EV_SHARED_FLOWNODE) return EVC_flow;  		/* ev_type for the shared flownode object */
  if ( etyp == EV_BIN) return EVC_bin;              	/* ev_type for the bin object */
  if ( etyp == EV_PIN_STATE) return EVC_pinstate;		/* EVO_PinState object */
  if ( etyp == EV_BIN_MAP) return EVC_bin;		/* EVO_BinMap object */
  if ( etyp == EV_SUSPEND) return EVC_break;		/* EVO_Suspend object */
  if ( etyp == EV_MARGIN) return EVC_margin; 		/* EVO_Margin object */
  if ( etyp == EV_EXPR_CONTEXT) return EVC_expr_context; 	/* EVO_ExprContext object */
  if ( etyp == EV_CALIBRATION) return EVC_null;		/* calibration */
  if ( etyp == EV_MEMORY_DESCRIPTOR) return EVC_memory;		/* memory descriptor */
  if ( etyp == EV_MEMORY_BITMAP) return EVC_bitmap;		/* memory bitmap */
  if ( etyp == EV_CONNECTION_SETUP) return EVC_device;		/* connection setup */
  if ( etyp == EV_EXPR_OBJECT) return EVC_expr;               /* EVO_ExprObject object JT 12-03-98 */
  if ( etyp == EV_EXTERNAL_REF) return EVC_objectmanager;      /* EVO_ExternalRef object RT 05-03-00 */
  if ( etyp == EV_PATTERN_MAP) return EVC_pattern;  	    	/* EVO_PatternMap object */
  if ( etyp == EV_ETEST) return EVC_etest;              /* EVO_ETest (enhanced test) object; jhj 2-9-01 */
  if ( etyp == EV_CTEST) return EVC_test;               /* EVO_CTest */
  if ( etyp == EV_PATTERN_DEBUG) return EVC_pattern_debug;      /* EVO_PatternDebug object 5-28-03 VG */
  if ( etyp == EV_PAT_SETUP) return EVC_psetup;         /* 117829 07-23-2008 AE -- EVO_PatSetup object      */
  if ( etyp == EV_SYNC_REFERENCE) return EVC_psetup;    /* 117829 07-23-2008 AE -- EVO_SyncReference object */
  if ( etyp == EV_END_TYPES) return EVC_null;		/* end types */
  if ( etyp == EV_WAVEFORM_CELL) return EVC_wfcell;		/* waveform cell */
  return EVC_null;
}

void add_ev_comm_slot ( EV_Comm_tool_ref intevtype, EV_Comm *my_evcomm )
{
  local_comm[intevtype] = my_evcomm;
}

EV_Comm *get_comm_slot ( EV_Comm_tool_ref intevtype  )
{
  return local_comm[intevtype];
}


void get_args ( int argc, char **argv )
{
   if (argc > 1) {   // Check for command line arguments for object name, etc.
      for ( int count = 1; count < argc; count++ )
      {
         if  (strcmp (argv[count],  "-shmptr" ) == 0 )
         {
            count++;
            if ( count == argc )
            {
//                tr_error_handler( EVERROR,TOOL_CLASS,TR,"ERROR_1_STR",0,__FILE__,__LINE__,
//                 "Internal error, can not fully initialize the ObjectManagerTool, incorrect arguments were passed in." );
               return;
            }
            else
            {
               EV_CommPtr parent (argv[count]);
               parent_comm = parent.dref();
            }
         }
      }
   }
}

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
  int is_dark_series = False;
  XColor color;
  char fgstr[40], bgstr[40];
  Pixel bg = 0, fg = 1;  // 4-30-93 VG
  TR_DEBUG3 ( PSEQ_TOOL, BIT_7, 0, "initalize_gcm( 0x%X, 0x%X, %s", dpy, wid, program_string );
  if ( wid == 0 ) return;
  if ( gcm != NULL ) return;
  XtVaGetValues ( main_window, XmNbackground, &bg, XmNforeground, &fg, NULL ); // get bg color for pixmaps

  color.pixel = fg;   // grab the widgets default FG color
  color.flags = DoRed|DoGreen|DoBlue;
  XQueryColor ( dpy, DefaultColormap( dpy, DefaultScreen( dpy) ), &color );
  sprintf (fgstr, "#%04X%04X%04X",color.red, color.green, color.blue );
  color.pixel = bg;   // grab the widgets default BG color
  XQueryColor ( dpy, DefaultColormap( dpy, DefaultScreen( dpy) ), &color );
  sprintf (bgstr, "#%04X%04X%04X", color.red, color.green, color.blue );
  if  ( ( ( color.red * 0.3 ) + ( color.green * .6 ) + ( color.blue * .11 ) ) >  32000 ) // intensity conversion
    is_dark_series = True;

  //WindowID = wid; // 08-26-2004 91722 MEM
  //DisplayP = dpy;

  if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
  if ( gcm )  // set up the basics first ...
    {
      gcm->set_display (dpy);
      gcm->set_screen ( DefaultScreen( gcm->get_display()) );
      gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
      gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
      if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
      else gcm->mono_init();
      gcm->init_color( GCM_COLOR_0, gcm->get_display(), gcm->get_cmap(), fgstr, "textColor", program_string,GCM_WHITE );
      gcm->init_color( GCM_COLOR_1, gcm->get_display(), gcm->get_cmap(), fgstr, "borderColor", program_string,GCM_WHITE );
      gcm->init_color( GCM_COLOR_2, gcm->get_display(), gcm->get_cmap(), "#B6AEA6", "readOnlyColor", program_string, GCM_WHITE );
      gcm->init_color( GCM_COLOR_3, gcm->get_display(), gcm->get_cmap(), "#F3E4C5", "selectColor", program_string, GCM_BLACK );
      gcm->init_color( GCM_COLOR_4, gcm->get_display(), gcm->get_cmap(), "#FFFF22", "errorColor", program_string, GCM_WHITE );
      if (is_dark_series) // tool has a light background use dark text colors
	{
	  gcm->init_color( GCM_COLOR_5, gcm->get_display(), gcm->get_cmap(), "#6C7B8B", "cadenceColor", program_string, GCM_WHITE );
	  gcm->init_color( GCM_COLOR_6, gcm->get_display(), gcm->get_cmap(), "#228B22", "patternColor", program_string, GCM_WHITE );
	  gcm->init_color( GCM_COLOR_7, gcm->get_display(), gcm->get_cmap(), "#000088", "extrefColor", program_string, GCM_WHITE );
	}
      else // there is a dark tool background
	{
	  gcm->init_color( GCM_COLOR_5, gcm->get_display(), gcm->get_cmap(), "#FFE4E1", "cadenceColor", program_string, GCM_WHITE );
	  gcm->init_color( GCM_COLOR_6, gcm->get_display(), gcm->get_cmap(), "#7CFC00", "patternColor", program_string, GCM_WHITE );
	  gcm->init_color( GCM_COLOR_7, gcm->get_display(), gcm->get_cmap(), "#FFFF00", "extrefColor", program_string, GCM_WHITE );
	}
      gcm->init_color( GCM_COLOR_8, gcm->get_display(), gcm->get_cmap(), bgstr, "bgColor", program_string, GCM_BLACK);
      gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_string ) ;
      gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "TextFont", program_string );
      gcm->init_gc ( -1, wid, GCM_FONT_0, 0 ); // init all GCs
      gcm->scan_Xdefaults ( program_string );
      gcm->change_font_in_gc ( GCM_FONT_1, GCM_2 );
      gcm->change_font_in_gc ( GCM_FONT_1, GCM_3 );
      gcm->change_font_in_gc ( GCM_FONT_1, GCM_4 );
      XSetDashes( gcm->get_display(), (GC)gcm->get_GC(6), 0, time_line, 2 );  // time grad lines
      XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(6), 0, LineOnOffDash, CapProjecting, JoinMiter );  // 4-20-93 VG
      XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( GCM_COLOR_7 ) );
      XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( GCM_COLOR_2 ) );  // 8-5-93 VG
      gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
      gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
      gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
      gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
    }
  save_backups = new int_resource(PRO_INT_CLASS,"saveBackup","1","1");

  Pixmap f1 = 0,f2 = 0,f3 = 0; // temp pixmaps to hold bitmaps

  f1 = XCreateBitmapFromData ( gcm->get_display(), WindowID,
			       closef_bits, closef_width, closef_height );

  f2 = XCreateBitmapFromData ( gcm->get_display(),WindowID,
			       openf_bits, openf_width, openf_height );

  f3 = XCreateBitmapFromData ( gcm->get_display(), WindowID,
			       file_bits, file_width, file_height );

  folderopen_pixmap = XCreatePixmap ( gcm->get_display(), WindowID,
				      openf_width, openf_height, gcm->get_planes() );

  folderclose_pixmap = XCreatePixmap ( gcm->get_display(), WindowID,
				       closef_width, closef_height, gcm->get_planes() );

  file_pixmap = XCreatePixmap ( gcm->get_display(), WindowID,
				file_width, file_height, gcm->get_planes() );

  XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(GCM_4), gcm->get_color( GCM_COLOR_4 ) );
  XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(GCM_4), bg );

  XCopyPlane ( gcm->get_display(), f1, folderclose_pixmap, (GC)gcm->get_GC(GCM_4), 0,0,
	       closef_width, closef_height, 0,0, 1 );
  XCopyPlane ( gcm->get_display(), f2, folderopen_pixmap, (GC)gcm->get_GC(GCM_4),
	       0,0, openf_width, openf_height, 0,0, 1 );
  XCopyPlane ( gcm->get_display(), f3, file_pixmap, (GC)gcm->get_GC(GCM_4),
	       0,0, file_width, file_height, 0,0, 1);

  XFreePixmap ( gcm->get_display(), f1 );
  XFreePixmap ( gcm->get_display(), f2 );
  XFreePixmap ( gcm->get_display(), f3 );


  save_backups->UpdateData();
}

void enable_menu_bar()
{
  XtSetSensitive(menuBar, True);
}

void disable_menu_bar()
{
  XtSetSensitive(menuBar, False);
}


void set_watch_cursor()
{
  gcm->change_window_cursor( WindowID, GCM_CURSOR_0 );  // 8-6-93 VG
  XFlush( DisplayP );
}

void reset_tool_cursor ()
{
  XUndefineCursor( DisplayP, WindowID );
  XFlush( DisplayP );
}

void xdef_changed_cb(Widget, XtPointer, XtPointer)
{
   lowerArea->draw_list();
}

void enVisionInitialization ( const char *program_name_local, Widget shell )
{
  SharedMemory::lock shmLock;

 // DisplayP = XtDisplay(shell);  08-26-2004 91722 MEM
 // WindowID = XtWindow (shell);
  InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

  EV_SetToolTitle( WindowID, DisplayP,
		   program_name_local, tr_sp->tshost,
		   tr_sp->tcid, EV_CURTP->GetProgNumber(),
		   EV_CURTP->GetDisplayableSite());
  EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

  XtUnmanageChild(main_window);
  idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
  XtManageChild(main_window);
  XtVaSetValues(main_window,
		XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		NULL);

  int nn = 0; // init ev_comm cache
  for ( nn=0; nn<NUM_LCL_COMM; nn++) local_comm[nn] = NULL;

  initalize_gcm ( DisplayP, WindowID, program_name_local );

  if ( lowerArea == NULL ) lowerArea = new obj_frame( gcm ,treeArea,vscrollBar,hscrollBar,commandText );
  if (lowerArea )
    {
      lowerArea->set_col_flag ( 1,XmToggleButtonGetState(typeColButton ) );
      lowerArea->set_col_flag ( 2,XmToggleButtonGetState(usageColButton ) );
      lowerArea->set_col_flag ( 3,XmToggleButtonGetState(loadColButton ) );
      lowerArea->set_col_flag ( 4,XmToggleButtonGetState(dirColButton ) );
      lowerArea->set_col_flag ( 5,XmToggleButtonGetState(fileColButton ) );
      lowerArea->set_col_flag ( 6,XmToggleButtonGetState(commentColButton ) );
    }
  // set up the icon objmanTool icon
  EV_SetToolXpmIcon( shell, "objmanTool.xpm");

  evm_create_xdefault_dialog ( shell, gcm, program_name_local, xdef_changed_cb );
  evm_initialize_xdefault_list ();

  if ( parent_comm != NULL )  // 9-3-93 VG
    {
      parent_comm->set_child_top_wid (WindowID);
      parent_comm->register_child (WindowID);
      parent_comm->notify_parent ( EV_CURSOR_CHANGE );
    }

  EV_CURTP->Register(); // get messages for TEST PROG 10/17/00 VG

  XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
		      (XtEventHandler)client_message_handler,  NULL );   // event handling function

  fill_filter_list( True ); // 10-5-00 VG
  load_list();  // 9-2-93 VG in ApplicationArea.cxx

  XmToggleButtonSetState(fileoverlayToggleButton, GetAIOFileOverlay(), False);
  XmToggleButtonSetState(objectoverlayToggleButton, EV_CURTP->GetSymbolTable().GetSymbolOverlay(), False);
}

void
exit_tool( Widget, int FOR_DEBUG( tool_request ) )
{
  TR_DEBUG1( TOOL_CLASS, BIT_1, 0, "exit_tool( %d )", tool_request );

  //   int obj_num = upperArea->get_num_objects ();
  //   for (int num=0;num<obj_num;num++) {
  //     BaseSymbol *symbol = upperArea->get_basesymbol (num);
  //     if ( symbol->AmIRegistered() )
  //       symbol->UnRegister ();
  //   }
  // 08-26-2004 91722 MEM
  if (lowerArea) {delete lowerArea; lowerArea= NULL;}
  if (main_window) {
      if ( folderopen_pixmap != None ) {
          XmDestroyPixmap ( XtScreen(main_window), folderopen_pixmap ); // 4-15-93 VG
          folderopen_pixmap = None;
      }
      if ( folderclose_pixmap != None ) {
           XmDestroyPixmap ( XtScreen(main_window), folderclose_pixmap );
          folderclose_pixmap = None;
      }
      if ( file_pixmap != None ) {
           XmDestroyPixmap ( XtScreen(main_window), file_pixmap );
          file_pixmap = None;
      }
  }

  tool_sig_handler(0);
  exit(0);
}

void
exit_tool_really(int sig)  // put things here that need to be de-alloced when the
{                    // program is terminated by any means.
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

 // fprintf(stderr, "exit_tool_really objectManagerTool %d and %d\n",
 //               (int)DisplayP, (int)WindowID);
  static int exit_tool_sema= 0;
    if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
      exit_tool_sema = 1;
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
          delete swtest;
          swtest = NULL;
      }

        TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "exit_tool_really" );

        if (main_window) { // 08-26-2004 91722 MEM
            // stop listening client message event handling function
            // we cannot accept incoming messages when we are shutting down.
            XtRemoveEventHandler ( XtParent(main_window), NoEventMask, TRUE,
                                   (XtEventHandler)client_message_handler,  NULL  );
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
            if (EV_CURTP)EV_CURTP->UnRegister(); // get messages for TEST PROG 10/17/00 VG

	    if ( parent_comm != NULL )      // speed of the motif program 4-16-92 VG
	      parent_comm->set_child_pid(0); // stopping this instance of the tool

	    int nn = 0;
	    commholder = EV_CURTP->GetCommContainer();
	    if (commholder)
	      {
		if (parent_comm)
		{
			for (nn=0; nn< NUM_LCL_COMM; nn++)
			  {
				if ( local_comm[nn] ) {
					local_comm[nn]->set_parent_comm(0);
					local_comm[nn]->set_parent_wid(parent_comm->get_parent_wid());
				}
			    local_comm [nn] = NULL;
			  }
		}
		commholder->dealloc_comm(parent_comm );
		parent_comm = NULL;
	      }
        }
        if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
        // 08-26-2004 91722 MEM
        tmp_display = NULL;
        if (DisplayP) XCloseDisplay(DisplayP);
        DisplayP = NULL;

        tr_cleanup();
    }
    exit(0);
}

