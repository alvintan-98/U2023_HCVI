////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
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

#include <unistd.h>
#include <time.h>
#include <Xm/Scale.h> // 120889 06-12-2008 AE 
#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif         
#include "tool_swto.hxx"
#include "include/common_code.hxx"
#include "include/fm_tool_help.h"
#include "PrivacyEnum.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

EV_Comm_Container *commholder = NULL; 
PSetupToolApp * psetToolApp = NULL;
extern utlObjectFinderDialog *openFinder;
extern GuiTestObject *swto;
void initialize_pattern_comm();  // 5-13-93 VG
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
static boolean overlay_in_progress = False;

// macros
#define CLIENT_DATA(x) ((window_notify_data_field *)&((x)->xclient.data))
#define TIME_OUT 1.0  // num seconds// timeout for client message queue spying

Gcm *gcm = NULL;
int_resource * psetToolMode = NULL;
int_resource * graphicsRowHeight = NULL;
int_resource * numExtendedCycles = NULL; // 120889 06-12-2008 AE 

const int TSET_DEFAULT_NUM_EXTENDED_CYCLES = 1; // 120889 06-12-2008 AE 

EV_Comm *parent_comm = NULL;
EV_Comm *expr_comm = NULL;
EV_Comm *pt_comm = NULL;
EV_Comm *package_comm = NULL;

ev_SiteNumber siteNumber = 1;

enum PAT_COMPILE_STATUS
{
    PAT_COMPILE_START = 0,
    PAT_COMPILE_CONT,
    PAT_COMPILE_END
};

PAT_COMPILE_STATUS pat_compile_status = PAT_COMPILE_END;

enum CLIENT_ACTION
{
    CLIENT_ACTION_NONE = 0,
    CLIENT_ACTION_FORMAT_CHANGED, // zaps the cache of pin modes and timeset only
    CLIENT_ACTION_ZAP_CACHE, // zaps the cache and redraw of everything
    CLIENT_ACTION_ZAP_ALL,  // restructure everything
    CLIENT_ACTION_ALIAS_MAP // zaps the cache of pin modes and updates alias map editor if open
};

extern void evm_add_xdefault_resource( base_program_resource_object *app_resource );
extern void evm_initialize_xdefault_list();
extern void xdef_changed_cb( Widget, XtPointer, XtPointer);
extern Widget evm_create_xdefault_dialog( Widget parent, Gcm *local_gcm_pointer,
                                          const char* local_program_name, 
                                          XtCallbackProc update_callback );

extern void evm_destroy_xdefault_dialog();
extern void evm_initialize_xdefault_list();
extern void evm_show_xdefault_dialog();
extern Boolean enVision_site_locked();
extern void change_pfilter(Widget, XtPointer, XtPointer call);  // in callbacks.cxx
void client_message_handler( Widget, XtPointer, XEvent *event );
extern Boolean load_editor(const char * selectedText, Boolean dialog_warning_ok);
extern void tool_sig_handler(int sig, int code=0, sigcontext* scp=0, char* addr=0);

////////////////////// pattern burst actions bitmaps //////////////////////////
// c++0x and higher do not allow narrowing conversion (from int to char) in {}
// cast to char explicitly instead
static char action_enter_bits[] = {
   char(0x00), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00),
   char(0x0c), char(0x00), char(0xfc), char(0x3f), char(0xfc), char(0x3f), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30),
   char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x00)};

static char action_exit_bits[] = {
   char(0x00), char(0x00), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30),
   char(0x00), char(0x30), char(0xfc), char(0x3f), char(0xfc), char(0x3f), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00),
   char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x00), char(0x00)};

static char action_inout_bits[] = {
   char(0x00), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0xfc), char(0x3f),
   char(0xfc), char(0x3f), char(0x00), char(0x30), char(0x00), char(0x30), char(0xfc), char(0x3f), char(0xfc), char(0x3f), char(0x0c), char(0x00),
   char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x0c), char(0x00), char(0x00), char(0x00)};

static char action_cont_bits[] = {
   char(0x00), char(0x00), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30),
   char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30),
   char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x30), char(0x00), char(0x00)};

static char action_noexec_bits[] = {
   char(0x00), char(0x00), char(0x80), char(0x01), char(0x80), char(0x01), char(0x80), char(0x01), char(0x00), char(0x00), char(0x80), char(0x01),
   char(0x80), char(0x01), char(0x80), char(0x01), char(0x00), char(0x00), char(0x80), char(0x01), char(0x80), char(0x01), char(0x80), char(0x01),
   char(0x00), char(0x00), char(0x80), char(0x01), char(0x80), char(0x01), char(0x00), char(0x00)};

static char action_ref_bits[] = {
   char(0x00), char(0x00), char(0x00), char(0x00), char(0xfc), char(0x07), char(0x30), char(0x0c), char(0x30), char(0x0c), char(0x30), char(0x0c),
   char(0x30), char(0x0c), char(0xf0), char(0x07), char(0x30), char(0x03), char(0x30), char(0x06), char(0x30), char(0x06), char(0x30), char(0x0c),
   char(0xfc), char(0x3c), char(0x00), char(0x00), char(0x00), char(0x00), char(0x00), char(0x00)};

Pixmap burst_start_bitmap = None, burst_end_bitmap = None, burst_execute_bitmap = None,
    burst_continue_bitmap = None, burst_bypass_bitmap = None, burst_reference_bitmap = None;

void InitBurstActionsBitmaps() 
{
    int action_width = 16;
    int action_height = 16;
    Pixel    bg=0, fg=1;
    XtVaGetValues( main_window, XmNbackground, &bg, XmNforeground, &fg, NULL );
    int planes = XDisplayPlanes ( XtDisplay(main_window), DefaultScreen( XtDisplay(main_window)) );

    burst_start_bitmap =
        XCreatePixmapFromBitmapData (XtDisplay(main_window), XtWindow(main_window),
                                     (char*) action_enter_bits, action_width,
                                     action_height,  fg, bg, planes );

    burst_end_bitmap =
        XCreatePixmapFromBitmapData (XtDisplay(main_window), XtWindow(main_window),
                                     (char*) action_exit_bits, action_width,
                                     action_height,  fg, bg, planes );

    burst_execute_bitmap =
        XCreatePixmapFromBitmapData (XtDisplay(main_window), XtWindow(main_window),
                                     (char*) action_inout_bits, action_width,
                                     action_height,  fg, bg, planes );

    burst_continue_bitmap =
        XCreatePixmapFromBitmapData (XtDisplay(main_window), XtWindow(main_window),
                                     (char*) action_cont_bits, action_width,
                                     action_height,  fg, bg, planes );

    burst_bypass_bitmap =
        XCreatePixmapFromBitmapData (XtDisplay(main_window), XtWindow(main_window),
                                     (char*) action_noexec_bits, action_width,
                                     action_height,  fg, bg, planes );

    burst_reference_bitmap =
        XCreatePixmapFromBitmapData (XtDisplay(main_window), XtWindow(main_window),
                                     (char*) action_ref_bits, action_width,
                                     action_height,  fg, bg, planes );
}

void DestroyBurstActionsBitmaps()
{
    if ( main_window )
    {
        if ( burst_start_bitmap != None ) XmDestroyPixmap ( XtScreen(main_window), burst_start_bitmap );
        if ( burst_end_bitmap != None ) XmDestroyPixmap ( XtScreen(main_window), burst_end_bitmap );
        if ( burst_execute_bitmap != None ) XmDestroyPixmap ( XtScreen(main_window), burst_execute_bitmap );
        if ( burst_continue_bitmap != None ) XmDestroyPixmap ( XtScreen(main_window), burst_continue_bitmap );
        if ( burst_bypass_bitmap != None ) XmDestroyPixmap ( XtScreen(main_window), burst_bypass_bitmap );
        if ( burst_reference_bitmap != None ) XmDestroyPixmap ( XtScreen(main_window), burst_reference_bitmap );
    }
}
////////////////////////////////////////////////

// 120889 06-12-2008 AE
int GetNumExtendedCycles()
{
   if (numExtendedCycles) {
      return numExtendedCycles->GetValue();
   }
   return TSET_DEFAULT_NUM_EXTENDED_CYCLES;
}

// 120890 06-13-2008 AE 
void SetNumExtendedCycles(int num)
{
   if (numExtendedCycles) {
       numExtendedCycles->SetValue(num);
   }
}

/// Helper function to contain the looking into the context just to cast
EVO_PatSetup * GetPSetupObject(const EW_Context *cxt)
{
    if(cxt == NULL ||  cxt->m_name == NULL || cxt->m_envision_type != EV_PAT_SETUP){
        return(NULL);
    }
    SharedMemory::lock shmLock;
    return(EVO_PatSetup *)TR_FindSymbol( cxt->m_name, EV_PAT_SETUP);
}
/// Helper function to contain the looking into the context just to cast
UNO_WaveformTable * GetWaveformTableObject(const EW_Context *cxt)
{
    if(cxt == NULL ||  cxt->m_name == NULL || cxt->m_envision_type != EV_UWAVEFORM_TABLE){
        return(NULL);
    }
    SharedMemory::lock shmLock;
    auto obj = (UNO_WaveformTable *)TR_FindSymbol( cxt->m_name, EV_UWAVEFORM_TABLE);
    return (obj && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(obj) ? obj : nullptr);
}

/// Helper function to contain the looking into the context just to cast
EVO_SyncReference * GetSyncRefObject(const EW_Context *cxt)
{
    if(cxt == NULL ||  cxt->m_name == NULL || cxt->m_envision_type != EV_SYNC_REFERENCE){
        return(NULL);
    }
    SharedMemory::lock shmLock;
    return(EVO_SyncReference *)TR_FindSymbol( cxt->m_name, EV_SYNC_REFERENCE);
}

/// Helper function to contain the looking into the context just to cast
UNO_AliasMap * GetAliasMapObject(const EW_Context *cxt)
{
    if(cxt == NULL ||  cxt->m_name == NULL || cxt->m_envision_type != EV_ALIAS_MAP){
        return(NULL);
    }
    SharedMemory::lock shmLock;
    return(UNO_AliasMap *)TR_FindSymbol( cxt->m_name, EV_ALIAS_MAP);
}
/// Helper function to contain the looking into the context just to cast
UNO_FormatSet * GetFormatSetObject(const EW_Context *cxt)
{
    if(cxt == NULL ||  cxt->m_name == NULL || cxt->m_envision_type != EV_FORMAT_SET){
        return(NULL);
    }
    SharedMemory::lock shmLock;
    return(UNO_FormatSet *)TR_FindSymbol( cxt->m_name, EV_FORMAT_SET);
}

/*
 * FUNCTION:    ChangeSiteID
 * PURPOSE:     Determines the proper site to view. Updates the
 *              container objects and UI
 */
void ChangeSiteID( ev_SiteNumber newID )
{
    EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );
    siteNumber = newID; // redundent if called from siteChangeCB
    TR_DEBUG1(PSET_TOOL,BIT_2,0,"PatternSetupTool ChangeSiteID(%d) ", (int)siteNumber );

    Expr::SetDisplaySite( siteNumber ); // LTXtr12282 The active site is not 

    // Update editor
    PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
    if(activeEd)
    {
        activeEd->FlushContents();
    }
}



/*
 * FUNCTION:    exit_tool_really
 * PURPOSE:     Release any memory that we might be holding. Do any 
 *              necessary unregistering. 
 */
void exit_tool_really (int sig ) 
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

    TR_DEBUG0 ( PSET_TOOL, BIT_10, 0, "exit_tool_really () enter " );

    static int exit_tool_sema = 0;
    
    if( !exit_tool_sema && DisplayP )
    {
        exit_tool_sema = 1;

        if( main_window )
        {
            // stop listening client message event handling function
            // we cannot accept incoming messages when we are shutting down.
            XtRemoveEventHandler( XtParent(main_window), NoEventMask, TRUE,  
                                  (XtEventHandler)client_message_handler,  
                                  NULL );
        }

        // do this now so as not to risk ErrorTool w/ non-fatal x errors
        ev_reset_X11_error_handlers();   // send x errors back to stdout

        // if we're in the fatal x error situation, check to see if we still can
        // talk with the display
        Display *tmp_display = NULL;
        if( sig == EV_X_FATAL_ERROR_SIGNAL ) tmp_display = XOpenDisplay(NULL);

        // We really want to clean up if we can. If we don't clean up, it leads to BadWindows.
        // If we're not in a fatal x error condition, then we can ask for the semaphore 
        // and wait until we can get it. If we ARE in a fatal x error condition, then 
        // first we must have a display and the semaphore must be available otherwise 
        // we'll hang around fer ever. 79760 3-15-04 MEM
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if( sig != EV_X_FATAL_ERROR_SIGNAL 
            || (tmp_display && tryShmLock) )
        {
            SharedMemory::lock shmLock;
	    //  SPR155972 8.01.2015 Lidia
            if( parent_comm != NULL && parent_comm->get_child_wid())
            {
		parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool
            }
            if(psetToolApp)
            {
                delete psetToolApp;
                psetToolApp = NULL;
            }


            commholder = EV_CURTP->GetCommContainer();
            if( commholder )
            {
				if ( parent_comm && expr_comm ) {
					expr_comm->set_parent_comm(0);
					expr_comm->set_parent_wid(parent_comm->get_parent_wid());
				}
				if ( parent_comm && pt_comm ) {
					pt_comm->set_parent_comm(0);
					pt_comm->set_parent_wid(parent_comm->get_parent_wid());
				}
				if ( parent_comm && package_comm ) {
					package_comm->set_parent_comm(0);
					package_comm->set_parent_wid(parent_comm->get_parent_wid());
				}
                pt_comm = NULL;
                expr_comm = NULL;
                package_comm = NULL;
            }
            if(swto)
            {
                delete swto;
                swto = NULL;
            }
            if(openFinder)
            {
                delete openFinder;
                openFinder = NULL;
            }
            EV_CURTP->UnRegister (); // unregister object

            if(gcm)
            {
                delete gcm;
                gcm = NULL;
            }

        }

        DestroyBurstActionsBitmaps();

        if( tmp_display ) XCloseDisplay(tmp_display);  // close the tmp display.
        tmp_display = NULL;// 08-26-2004 91722 MEM
        if( DisplayP )XCloseDisplay(DisplayP);  // close the display in case we reenter it.
        DisplayP = NULL;

        tr_cleanup();
    }
    exit(0);
}

void destroy_tool(Widget, XtPointer, XtPointer )
{
    exit_tool_really(0);
}

/*
 * FUNCTION:    exit_tool
 * PURPOSE:     calls the exit routine with a 0 indicating we're not in error
 *              condition, just want to leave.
 */
void exit_tool()
{
    exit_tool_really(0);
}





/*
 * FUNCTION:    initalize_gcm
 * PURPOSE:     init the cursors, colors, and fonts
 */
void initalize_gcm ( Window wid, const char * program_name_local )  // generic gcm initialization
{
    TR_DEBUG0( PSET_TOOL,BIT_2,0,"ot: Enter initalize_gcm()");

    if( wid == 0 || gcm != NULL || DisplayP == NULL ) return;
    gcm = new Gcm;   // make a Graphics Context Manager

    if( gcm )
    {
        gcm->set_display( DisplayP );
        gcm->set_screen( DefaultScreen( gcm->get_display() ));
        gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
        gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() )); 

////////////////////////////  F O N T S  /////////////////////////////////////////////////////////

        // 101047 06-12-2005 MEM
        //     gcm->init_font ( GCM_XDEF_FONT, gcm->get_display(), 
        //                        "variable", "xdefFont", program_name_local );
        //     gcm->init_font ( GCM_CELL_FONT, gcm->get_display(), "-adobe-courier-medium-r-normal-*-14-*-*-*-*-*-*-*",
        //     gcm->init_font ( CELL_FONT, gcm->get_display(), 
        //                       "variable", "textFont", program_name_local );

        gcm->init_tool_fonts(program_name_local);


////////////////////////////////  C O L O R S   //////////////////////////////////////////////////

        if( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
        else  gcm->mono_init();

        gcm->init_tool_colors( program_name_local );

        gcm->init_color( MIXED_FG_COLOR, gcm->get_display(), gcm->get_cmap(), 
                         "#002288", "mixedForeground", program_name_local, GCM_BLACK );

        gcm->init_color( USER_DEF_FG_COLOR, gcm->get_display(), gcm->get_cmap(), 
                         "000000", "userDefinedForeground", program_name_local, GCM_BLACK );

        gcm->init_color( INHERIT_FG_COLOR, gcm->get_display(), gcm->get_cmap(), 
                         "#008822", "inheritForeground", program_name_local, GCM_BLACK );

        // GCM_CELL_ERROR maps to the cell error back ground
        gcm->init_color( CELL_ERROR_FG_COLOR, gcm->get_display(), gcm->get_cmap(), 
                         "#000000", "cellErrorForeground", program_name_local, GCM_BLACK );

        gcm->init_color( EDITABLE_FG_COLOR, gcm->get_display(), gcm->get_cmap(), 
                         "#000000", "editabledForeground", program_name_local, GCM_BLACK );

        gcm->init_color( EDITABLE_BG_COLOR, gcm->get_display(), gcm->get_cmap(), 
                         "#B6AEA6", "editableBackground", program_name_local, GCM_BLACK );

        gcm->init_color(  COMPARE_FG_COLOR, gcm->get_display(), gcm->get_cmap(),
                          "#FFFF00", "compare", program_name_local, GCM_WHITE );

        gcm->init_color( WAVE_BG_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "black", "graphicsBackground", program_name_local, GCM_BLACK );

        gcm->init_color( DRIVE_FG_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#00FF00", "drive", program_name_local, GCM_WHITE );

        gcm->init_color( HEADING_COLUMN_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#C0C0C0", "headingColumnColor", program_name_local, GCM_BLACK );

        gcm->init_color( T0_FG_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#0078A0", "T0Color", program_name_local, GCM_WHITE );

        gcm->init_color( C0_FG_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#D11F00", "CnColor", program_name_local, GCM_WHITE );

        gcm->init_color( TIME_FG_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#0DC105", "localTimeColor", program_name_local, GCM_WHITE );

        gcm->init_color( PAT_FG_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#006400"/*darkgreen*/, "pathCompareColor", program_name_local, GCM_WHITE );

        gcm->init_color( BURST_BG_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#7f7f7f", "burstBackground", program_name_local, GCM_WHITE );

        gcm->init_gc ( -1, wid, GCM_TEXT_FONT, 0 );   // init all GCs
        gcm->scan_Xdefaults ( program_name_local );

        gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
        gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
        gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
        gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
        gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
    }

    TR_DEBUG0( PSET_TOOL,BIT_2,0,"ot: End initalize_gcm()");
}


/*
 * FUNCTION:    ev_usage
 * PURPOSE:     Display the usage information for the Digital Tool 
 */
void ev_usage() 
{
    TR_DEBUG0 ( PSEQ_TOOL, BIT_10, 0, " " );
    fprintf (stderr,"usage: patternSeupTool +C<tcid>");
}

/**
 * processes the command line argumens to set up the computer player
 * Pass the argumens exactely as given by main()
 */
void processArgs(int argc, char *argv[])
{
    TR_DEBUG0 ( PSET_TOOL, BIT_10, 0, "processArgs() " );
    int arg_count = 0;

    if(argc > 1) {   // Check for command line arguments for object name, etc.
        for(arg_count = 1; arg_count < argc; arg_count++) {
            if(strcmp (argv[arg_count], EV_OPT_COMM) == 0) {
                arg_count++;             // obtain the parent wid
                if(arg_count == argc) { // no parent wid
                    ev_usage();
                    return;
                }
                else {
                    EV_CommPtr tt (argv[arg_count]);
                    parent_comm = tt.dref();
                }
            }
        }
    }
}

/*
 * FUNCTION:    enVisionInitialization
 * PURPOSE:     perform the tool's remaining initialization
 */
void enVisionInitialization ( const char *program_name_local, Widget shell )
{
    SharedMemory::lock shmLock;
    TR_DEBUG0( PSET_TOOL,BIT_2,0,"ot: Enter enVisionInitialization()");

    psetToolMode = new int_resource ( 0, "psetToolMode", "0", "0" );
    numExtendedCycles = new int_resource ( 0, "numExtendedCycles", "1", "1" ); // 120889 06-12-2008 AE 
    graphicsRowHeight = new int_resource ( 0, "graphicsRowHeight", "18", "18" );

    // register this tool with the test program
    EV_CURTP->Register();

    // initialize the framemaker stuff for help
    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

    // setup our title for our icon
    EV_SetIconTitle(shell, program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon PatternSetupTool icon
    EV_SetToolXpmIcon( shell, "PatternSetupTool.xpm");

    XtUnmanageChild(workAreaForm);

    psetToolApp = new PSetupToolApp(mainForm, workAreaForm, main_window);

    // setup the status area of the tool
    XtUnmanageChild( main_window );

    InitBurstActionsBitmaps();


    TR_DEBUG0( PSET_TOOL,BIT_2,0,"Enter enVisionInitialization() init site number ");
    siteNumber = (ev_SiteNumber)EV_CURTP->GetDisplayableSite();  
    Expr::SetDisplaySite( siteNumber ); 
    ChangeSiteID(siteNumber); // will set the tool title and every 

    // setup our gcm
    initalize_gcm ( WindowID, program_name_local );
    psetToolApp->MakeIcons(gcm);
    evm_create_xdefault_dialog ( shell, gcm, program_name_local , xdef_changed_cb );
    evm_add_xdefault_resource( psetToolMode ); 
    evm_add_xdefault_resource( numExtendedCycles ); // 120889 06-12-2008 AE 
    evm_add_xdefault_resource( graphicsRowHeight );

    evm_initialize_xdefault_list ();

    // add the defaults for the toolbars
    XtManageChild(workAreaForm);
    XtManageChild( main_window );

    // add the envision message handler
    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
                        (XtEventHandler)client_message_handler, 
                        NULL  );   // event handling function


    commholder = EV_CURTP->GetCommContainer();
    if( commholder )
    {
        expr_comm = commholder->alloc_comm (parent_comm,WindowID, EVC_expr);
        package_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_device);
        pt_comm = commholder->alloc_comm (parent_comm,  WindowID, EVC_pattern ); // 8-26-94 VG
        if(pt_comm)  pt_comm->set_custom_dtype ( (ev_comm_dtype)EV_PATTERN_LV );
    }

    if( psetToolMode->GetValue() == 1 )  // Waveform table mode
    {
        EVM_set_option(newObjectOptionMenu, TOOL_WFT_MODE);
        EVM_set_option(openObjectOptionMenu, TOOL_WFT_MODE); 
    }
    else if(psetToolMode->GetValue() == 2)// Sync Ref mode
     { 
         EVM_set_option(newObjectOptionMenu,TOOL_SREF_MODE);
         EVM_set_option(openObjectOptionMenu, TOOL_SREF_MODE);  
     }
    else if(psetToolMode->GetValue() == 3)// AliasMap mode
     { 
         EVM_set_option(newObjectOptionMenu,TOOL_AMAP_MODE);
         EVM_set_option(openObjectOptionMenu, TOOL_AMAP_MODE);  
     }
    else if(psetToolMode->GetValue() == 4)// FormatSet mode
     { 
         EVM_set_option(newObjectOptionMenu,TOOL_FSET_MODE);
         EVM_set_option(openObjectOptionMenu, TOOL_FSET_MODE);  
     }
    else
    { // if ( psetToolMode->GetValue() == 0 )  // Pattern Setup mode
        EVM_set_option(newObjectOptionMenu,TOOL_PSET_MODE);
        EVM_set_option(openObjectOptionMenu, TOOL_PSET_MODE);          
    }

    XmScaleSetValue(extendedPeriodScale, GetNumExtendedCycles());   // 120889 06-12-2008 AE 

    // sbadalya 151082 12-11-2013
    psetToolApp->ToggleToolTip(); //will follow the user's xdefaults


    ////////////////////////////////////////////////////////////////////////////////////////////
    // if the browser is enabled, then give them a browser
    // we can't do this in the constructor of the psetToolApp b/c we have to wait for the gcm
    // to be completely initialized.
    ////////////////////////////////////////////////////////////////////////////////////////////
    BrowserViewData * browserView = psetToolApp->GetBrowserView();

    // if the enable browser button is on, then load the browser... even though it may be empty
    if(browserView)
    {
        if(psetToolApp->BrowserEnabled())
        {
            psetToolApp->LoadBrowser(browserView);
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////
    //  parent_comm is filled in from the processArgs function
    ////////////////////////////////////////////////////////////////////////////////////////////
    if( parent_comm != NULL )
    {
      // FIXME: were we spawned from another tool? -- test tool 
      TR_DEBUG0( PSET_TOOL, BIT_0, 0, "enter tr_main() EV_Comm object present,do init " );
      SharedMemory::lock shmLock;
      parent_comm->set_child_top_wid (WindowID);
      parent_comm->register_child (WindowID);
      parent_comm->notify_parent ( EV_CURSOR_CHANGE );

      BaseSymbol * temp = (BaseSymbol *)parent_comm->get_object_ptr();
      if( temp != NULL )
      {
          load_editor(temp->GetName(), True);
      }
    }

    // time to set the cursor back to an arrow b/c we're done initing.
     psetToolApp->SetWatchCursor(False);

    TR_DEBUG0( PSET_TOOL,BIT_2,0,"ot: End enVisionInitialization()");
}


// predicate returns true if the xevent in arg matches the xevent in event
extern "C" Bool predicate( Display * , XEvent *event, XPointer arg)
{
    Bool matches = False;
    if(arg && event)
    {
        XEvent *event_to_match = (XEvent*)arg;
        if(event->type == ClientMessage)
        {
            int16 message1 = CLIENT_DATA(event)->param1;
            int16 message2 = CLIENT_DATA(event)->param2;
            int16 message3 = CLIENT_DATA(event)->param3;
            int16 message4 = CLIENT_DATA(event)->param4;

            int16 message_to_match1 = CLIENT_DATA(event_to_match)->param1;
            int16 message_to_match2 = CLIENT_DATA(event_to_match)->param2;
            int16 message_to_match3 = CLIENT_DATA(event_to_match)->param3;
            int16 message_to_match4 = CLIENT_DATA(event_to_match)->param4;

            matches = ( (event_to_match->xclient.window == WindowID)  &&
                        (message_to_match1 == message1) && (message_to_match2 == message2) &&
                        (message_to_match3 == message3) && (message_to_match4 == message4) );

            // for informational purposes to see all messages    
            TR_DEBUG2 (PSET_TOOL,(BIT_13) ,0, "patternSetupTool %s ClientMessage %s",
                       matches?"gobbling":"", 
                       EV_Name_ev_action(message1) );   

            // to only see gobbles                          
            if(matches)
            {
                TR_DEBUG1(PSET_TOOL,(BIT_15), 0, 
                          "patternSetupTool gobbling ClientMessage %s",
                          EV_Name_ev_action(message1) );     
            }
            else
            {
                TR_DEBUG2(PSET_TOOL,(BIT_17), 0, 
                           "patternSetupTool failed to match ClientMessage %s because of message %d",
                           EV_Name_ev_action(message1),
                           message_to_match1 != message1 ? 1 
                           : message_to_match2 != message2 ? 2
                           : message_to_match3 != message3 ? 3
                           : message_to_match4 != message4 ? 4 : -1);     

            }
        }
    }
    return(matches);
}

void RefreshBrowser()
{
    PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();

    if(activeEd)
    {
        EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
        activeEd->sendEvent(event);
        delete event;
    }
}



/// convenience function to flush the editors' contents
void FlushAllEditors(Boolean isthisProcess)
{
    // if you don't have an active editor, then you don't have an object.
    SharedMemory::lock shmLock;
    PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
    WaveformTableEditor* wed = (WaveformTableEditor*)psetToolApp->GetCachedEditor(EW_WAVEFORM_TABLE_EDITOR);
    PinModesEditor *ped = (PinModesEditor*)psetToolApp->GetCachedEditor(EW_PIN_MODES_EDITOR);
    ClockEditor* ced = (ClockEditor*)psetToolApp->GetCachedEditor(EW_CLOCK_EDITOR);
    PatListEditor *pled = (PatListEditor*)psetToolApp->GetCachedEditor(EW_PATTERN_LIST_EDITOR);
    SyncRefEditor *sed = (SyncRefEditor*) psetToolApp->GetCachedEditor(EW_SYNC_REF_EDITOR);
    AliasMapEditor *amed = (AliasMapEditor*) psetToolApp->GetCachedEditor(EW_ALIAS_MAP_EDITOR);
    FormatSetEditor *fsed = (FormatSetEditor*) psetToolApp->GetCachedEditor(EW_FORMAT_SET_EDITOR);
    PatBurstListEditor* pbl_ed = (PatBurstListEditor*)psetToolApp->GetCachedEditor(EW_PBURST_LIST_EDITOR);
    BurstEditor* burst_ed = (BurstEditor*)psetToolApp->GetCachedEditor(EW_PATTERN_BURST_EDITOR);
    WaveformFormatSetEditor* wfs_ed = (WaveformFormatSetEditor*)psetToolApp->GetCachedEditor(EW_WAVEFORM_FORMAT_SET_EDITOR);
    WaveformAliasMapEditor* wam_ed = (WaveformAliasMapEditor*)psetToolApp->GetCachedEditor(EW_WAVEFORM_ALIAS_MAP_EDITOR);

    // update the waveform table editor
    if((!isthisProcess || activeEd != wed) && wed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        wed->FlushContents(wed != activeEd);
    }
    if((!isthisProcess || activeEd != ped) && ped)
    {
        // suppress the redraw only if this editor isn't the active ed.
        ped->FlushContents(ped != activeEd);
    }
    if((!isthisProcess || activeEd != pled) && pled)
    {
        // suppress the redraw only if this editor isn't the active ed.
        pled->FlushContents(pled != activeEd);
    }
    if((!isthisProcess || activeEd != ced) && ced)
    {
        // suppress the redraw only if this editor isn't the active ed.
        ced->FlushContents(ced != activeEd);
    }
    if((!isthisProcess || activeEd != sed) && sed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        sed->FlushContents(sed != activeEd);
    }
    if((!isthisProcess || activeEd != amed) && amed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        amed->FlushContents(amed != activeEd);
    }
    if((!isthisProcess || activeEd != fsed) && fsed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        fsed->FlushContents(sed != activeEd);
    }
    // update the pattern burst list editor
    if((!isthisProcess || activeEd != pbl_ed) && pbl_ed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        pbl_ed->FlushContents(pbl_ed != activeEd);
    }
    if((!isthisProcess || activeEd != burst_ed) && burst_ed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        burst_ed->FlushContents(burst_ed != activeEd);
    }
    if((!isthisProcess || activeEd != wfs_ed) && wfs_ed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        wfs_ed->FlushContents(wfs_ed != activeEd);
    }
    if((!isthisProcess || activeEd != wam_ed) && wam_ed)
    {
        // suppress the redraw only if this editor isn't the active ed.
        wam_ed->FlushContents(wam_ed != activeEd);
    }

  // spam  psetToolApp->UpdateStatus("Tool contents have been refreshed.");
}

/*
 * FUNCTION:    client_message_handler
 * PURPOSE:     Standard client message handler
 */
void client_message_handler( Widget, XtPointer, XEvent *event )
{
    
    if( event == NULL || event->type != ClientMessage || gcm == NULL )
    {
        TR_DEBUG0( PSET_TOOL, BIT_1, 0, 
                   "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = CLIENT_DATA(event)->param1;
        int16 message2 = CLIENT_DATA(event)->param2;
        int16 message3 = CLIENT_DATA(event)->param3;
        int16 message4 = CLIENT_DATA(event)->param4;
        int message5 = CLIENT_DATA(event)->param5;
        BaseSharedObjectPtr client_obj_ptr = CLIENT_DATA(event)->object_ptr;

        // 102785 08-12-2005 MEM changed from BIT_22 b/c peek uses the same
        // bit and that's just TOO much information!
        TR_DEBUG11( PSET_TOOL, BIT_1 | BIT_23, 0, 
                    "client message received ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) %d(0x%X) )",
                    EV_Name_ev_action(message1), message1, message1, message2, 
                    message2, message3, message3, message4, message4, message5, message5 );

        //   fprintf(stderr, "client message received ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) %d(0x%X))",
        //              EV_Name_ev_action(message1), message1, message1, message2, 
        //              message2, message3, message3, message4, message4, message5, message5);

        // set a timer for how long we're going to look
        time_t start_time, current_time;
        start_time = current_time = time(NULL);

        // get the starting queue length

        int queue_len = QLength( gcm->get_display() );
        int starting_queue_length = queue_len;
        int num_pruned = 0;

   //     char * starting_time_string = ctime((const time_t*)&start_time);
        // while there is something in the queue, and we haven't gone past the original queue
        // length, and we haven't expired the time out, and we're still pulling things out
        // then keep looking for matches
        while( queue_len > 0 && starting_queue_length > 0 
               && difftime(current_time, start_time) < TIME_OUT)
        {
            XEvent next_event;

     //       TR_DEBUG4( PSET_TOOL, BIT_15, 0, 
     //                   "client message pruning for ( %s ) from %d messages start(%s) now(%s)",
     //                   EV_Name_ev_action(message1), starting_queue_length, starting_time_string,
    //                   ctime((const time_t*)&current_time));


            // XCheckIfEvent return true if we had a match in the queue -- false otherwise      
            if(XCheckIfEvent( gcm->get_display(), &next_event, 
                              (*::predicate), (XPointer)event))
            {
                starting_queue_length--; // remove one for the one we just pulled out
                num_pruned++;
            }
            else
            {
                break; // there are no more matches so get on with it.
            }
            queue_len = QLength( gcm->get_display() );
            current_time = time(NULL);
        } 

        TR_DEBUG2( PSET_TOOL, BIT_15, 0, 
                           "patternSetupTool client message pruned %d events for ( %s )",
                            num_pruned, EV_Name_ev_action(message1));

        int16 my_pid = (int16)getpid();

        switch( message1 )
        {
            case EV_DISPLAY_SITE_CHANGE: // multisite work
                {
                    if(overlay_in_progress == True ) return;
                    TR_DEBUG1 ( PSET_TOOL, BIT_18, 0, "patternSetupTool client message EV_DISPLAY_SITE_CHANGE (%d)",
                                EV_CURTP->GetDisplayableSite() );
                    if(enVision_site_locked()) break; // LTXtr14708
                    ChangeSiteID( EV_CURTP->GetDisplayableSite() );

                    FlushAllEditors(message5 == my_pid);
                    
                    TR_DEBUG2 ( PSET_TOOL, BIT_18, 0, "patternSetupTool clientmsg-site changein  %s, line: %d",
                                __FILE__, __LINE__ );
                }
                break;
            case EV_CURSOR_CHANGE:
                if(overlay_in_progress == True ) return;
                psetToolApp->SetWatchCursor(False); 
                break;
            case  EV_GLOBAL_REFRESH:
                { 
                    if(overlay_in_progress == True ) return;

                    if (IsDisplayAccessAllowed(psetToolApp))
                    {
                        // I have no idea how much has changed. start over from scratch and reload the object.
                        psetToolApp->UpdateStatus( "" );
                        psetToolApp->SetWatchCursor(True);

                        PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
                        WaveformTableEditor* wed = (WaveformTableEditor*)psetToolApp->GetCachedEditor(EW_WAVEFORM_TABLE_EDITOR);
                        if((activeEd && wed) && activeEd == wed)
                        {
                            EW_Context * cxt = activeEd->GetContext();
                            psetToolApp->UpdateEditorView(cxt);
                        }

                        FlushAllEditors(message5 == my_pid);
                        psetToolApp->SetWatchCursor(False); 
                        UpdatePrivacyLabel(psetToolApp);
                    }
                    else
                        psetToolApp->CloseObject();
                }
                break;

            case EV_INTERTOOL: // message1
                {
                    if(overlay_in_progress == True ) return;

                    ev_type messanger_type = EV_NOTHING;
                    CLIENT_ACTION  action = CLIENT_ACTION_NONE;

                    // The messages will come from PatSetup, WaveformTable, or SyncRef objects.
                    // We first need to know what object so that we can decipher the other messages.
                    BaseSymbol *client_obj = (BaseSymbol *)client_obj_ptr.dref();
                    SharedMemory::lock shmLock;
                    if (client_obj) messanger_type = client_obj->GetType();

                    // just decode the scope of the action
                    switch (messanger_type)
                    {
                        case EV_PAT_SETUP:
                        {
                            if((message2 ==  EVP_PS_PinM_Row_Added) || (message2 ==  EVP_PS_PinM_Row_Deleted) ||
                               (message2 == EVP_PS_PatL_Row_Added) || (message2 == EVP_PS_PatL_Row_Deleted) ||
                               (message2 == EVP_PS_Clocking_Added) || (message2 == EVP_PS_Clocking_Deleted) ||
                               (message2 == EVP_PS_PinM_Changed)  || (message2 == EVP_PS_PatL_Changed) || 
                               (message2 == EVP_PS_Clocking_Changed)) // b/c of potential auto append
                            {
                                 // this is a structural change
                                action = CLIENT_ACTION_ZAP_ALL;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_PAT_SETUP says CLIENT_ACTION_ZAP_ALL" );
                            }
                            else if((message2 == EVP_PS_SyncTime_Changed) || (message2 == EVP_PS_Display_Changed) ||
                                    (message2 == EVP_PS_AutoBase_Changed))
                            {
                                 // this is a value change other than the formats have changed
                                action = CLIENT_ACTION_ZAP_CACHE;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_PAT_SETUP says CLIENT_ACTION_ZAP_CACHE" );

                            }
                            else if(message2 == EVP_PS_AliasMap_Changed)
                            {
                                action = CLIENT_ACTION_ALIAS_MAP;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_PAT_SETUP says CLIENT_ACTION_ALIAS_MAP" );
                            }

                            // Pattern build progress msg3 = current, msg4 = total # of patterns to recompile
                            if( pat_compile_status != PAT_COMPILE_END && message4 > 0 && message3 <= message4)
                            {
                                EV_String msg;
                                msg.sprintf("Compiling pattern(s): In progress (%d%%)", int(message3 * 100 / message4));
                                psetToolApp->UpdateStatus(msg.getSafeString());
                            }
                        }
                        break;

                        case EV_UWAVEFORM_TABLE:
                        {            
                            // most of these messages boil down to structure changed or zap cache.
                            // however, we do want to track the format changes separately.

                            if (message2 & EVP_TS_Format_Changed)
                            {
                                action = CLIENT_ACTION_FORMAT_CHANGED;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_UWAVEFORM_TABLE says CLIENT_ACTION_FORMAT_CHANGED"  );
                            }
                            else if(message3 == 0)
                            {
                                 // this is a value change other than the formats have changed
                                action = CLIENT_ACTION_ZAP_CACHE;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_UWAVEFORM_TABLE says CLIENT_ACTION_ZAP_CACHE" );
                            }
                            else if(message3 == 1)
                            {
                                 // this is a structural change
                                action = CLIENT_ACTION_ZAP_ALL;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_UWAVEFORM_TABLE says CLIENT_ACTION_ZAP_ALL" );
                           }
                        }
                        break;

                        case EV_SYNC_REFERENCE:
                        {
                            // sync ref's send their details in message 3
                            if(message3 == EV_SR_COL_LAST_DATA_FIELD)
                            {
                                // this is a structural change
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_SYNC_REFERENCE says CLIENT_ACTION_ZAP_ALL" );
                                action = CLIENT_ACTION_ZAP_ALL;
                            }
                            else
                            {
                                // this is a value change
                                action = CLIENT_ACTION_ZAP_CACHE;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_SYNC_REFERENCE says CLIENT_ACTION_ZAP_CACHE" );
                            }
                        }
                        break;

                        case EV_ALIAS_MAP:
                        {
                            // AliasMap send their details in message 3
                            if(message3 == 0)
                            {
                                 // this is a value change other than the formats have changed
                                action = CLIENT_ACTION_ZAP_CACHE;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_ALIAS_MAP says CLIENT_ACTION_ZAP_CACHE" );
                            }
                            else if(message3 == 1)
                            {
                                 // this is a structural change
                                action = CLIENT_ACTION_ZAP_ALL;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_ALIAS_MAP says CLIENT_ACTION_ZAP_ALL" );
                           }
                        }
                        break;

                        case EV_FORMAT_SET:
                        {
                            // FormatSet send their details in message 3
                            if(message3 == 0)
                            {
                                 // this is a value change other than the formats have changed
                                action = CLIENT_ACTION_ZAP_CACHE;
                                TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_FORMAT_SET says CLIENT_ACTION_ZAP_CACHE" );
                            }
                            else if(message3 == 1)
                            {
                                 // this is a structural change
                                 action = CLIENT_ACTION_ZAP_ALL;
                                 TR_DEBUG0 ( PSET_TOOL, BIT_18, 0, "patternSetupTool EV_FORMAT_SET says CLIENT_ACTION_ZAP_ALL" );
                            }
                        }
                        break;
                    }

                    // operate on the decoded message
                    switch(action)
                    {
                        case  CLIENT_ACTION_FORMAT_CHANGED:
                            {
                                // we're not flushing all of the Editors, only the ones involved int he format strings
                                PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
                                WaveformTableEditor* wed = (WaveformTableEditor*)psetToolApp->GetCachedEditor(EW_WAVEFORM_TABLE_EDITOR);
                                PinModesEditor *ped = (PinModesEditor*)psetToolApp->GetCachedEditor(EW_PIN_MODES_EDITOR);

                                // update the waveform table editor
                                if((message5 != my_pid || activeEd != wed) && wed)
                                {
                                    // suppress the redraw only if this editor isn't the active ed.
                                    wed->FlushContents(wed != activeEd);
                                }
                                if((message5 != my_pid || activeEd != ped) && ped)
                                {
                                    // suppress the redraw only if this editor isn't the active ed.
                                    ped->FlushContents(ped != activeEd);
                                }
                            }
                        break;

                        case CLIENT_ACTION_ZAP_CACHE:
                            {
                                FlushAllEditors(message5 == my_pid);
                            }
                            break;
                        case CLIENT_ACTION_ZAP_ALL:
                            {
                                if (message5 != my_pid) psetToolApp->ReloadObject();
                                FlushAllEditors(message5 == my_pid);
                                RefreshBrowser();
                            }
                            break;

                        case CLIENT_ACTION_ALIAS_MAP:
                            {
                                // something in the alias map has changed. 
                                PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
                                PinModesEditor *ped = (PinModesEditor*)psetToolApp->GetCachedEditor(EW_PIN_MODES_EDITOR);

                                // Refresh the alias map strings since there was a change in the map.
                                // note that it doesn't matter if this process did the change or not.
                                // I need the alias strings to be refreshed for the combo lists.
                                if(ped)
                                {
                                    ped->FlushContents(ped != activeEd);
                                }

                                // BSB No needed
                                // refresh our alias dialog ONLY if this process didn't do it.
                                //if(aliasMapDialog && message5 != my_pid && aliasMapDialog->IsVisible())
                                //{
                                    //show aliasMap editor
                                //}
                            }
                            break;
                        }
                    }
                break;
            case EV_DISCONNECT: 
                {
                    // object about 2be overlayed, pull the ejection handle  9/9/04 VG
                    if(message2 == EV_BEGIN_ACTIONS )
                    {
                        if(overlay_in_progress == False)
                        {
                            overlay_in_progress = True;
                            if(overlay_object_name != NULL)
                            {
                                delete [] overlay_object_name;
                                overlay_object_name = NULL;
                            }
                            // if you don't have an active editor, then you don't have an object.
                            PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
                            if(activeEd == NULL){
                                return;
                            }

                            EW_Context * cxt = activeEd->GetContext();
                            if(cxt == NULL){ 
                                return;
                            }

                            // get name free of semaphores
                            overlay_object_name = SHStrDup(cxt->m_name);

                            psetToolApp->UpdateStatus( "Overlaying object, it will be reloaded upon completion." );
                             psetToolApp->SetWatchCursor(True);

                            psetToolApp->CloseObject();
                        }
                    }

                    if(message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
                    {
                        if( overlay_object_name != NULL )
                        {
                            load_editor(overlay_object_name, True);                 
                            delete [] overlay_object_name;
                            overlay_object_name = NULL;
                        }
                        psetToolApp->UpdateStatus("Done with object overlay operation. ");
                        psetToolApp->SetWatchCursor(False); 
                        overlay_in_progress = False;
                    }
                }

                break;

            case EV_CHANGE:
                TR_DEBUG0( PSET_TOOL, BIT_3, 0, "EV_CHANGE client message" );
                {
                    if(overlay_in_progress == True ) return;
                    if( parent_comm != NULL )   // check for EV_Comm object present
                    {
                        SharedMemory::lock shmLock;
                        BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
                        if(new_obj) load_editor(new_obj->GetName(), True);
                        parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
                    }
                }
                break;
            case EV_TP_DELETE:  // SHUTDOWN TOOL
            case EV_QUIT:
                tool_sig_handler(0);
                break;
            case EV_TEST_PROG :
                TR_DEBUG0 ( PSET_TOOL,BIT_4,0,"EV_TEST_PROG ClientMessage start");
                {
                    switch(message2)
                    {
                        case EV_TP_NT_BREAK :
                            FlushAllEditors(message5 == my_pid);
                            break;
                        case EV_TP_NT_RESET : // unlock tool 

                            // if an overlay was in progress and now you get the reset, then you have to act as if the 
                            // overlay completed. This means reload the whole thing
                            if( overlay_in_progress == True )
                            {
                                if( overlay_object_name != NULL )
                                {
                                    load_editor(overlay_object_name, True);                 
                                    delete [] overlay_object_name;
                                    overlay_object_name = NULL;
                                }
                                psetToolApp->UpdateStatus("Done with object overlay operation. ");
                                psetToolApp->SetWatchCursor(False); 
                                overlay_in_progress = False;
                            }
                            else 
                            {
                                FlushAllEditors(message5 == my_pid);
                            }
                            break;

                    // Pattern Compile Events
                    case EV_TP_NT_STARTPATCOMPILE:
                            pat_compile_status = PAT_COMPILE_START;
                            psetToolApp->UpdateStatus("Compiling pattern(s): Started");
                            break;
                    case EV_TP_PATCOMPILING:
                            pat_compile_status = PAT_COMPILE_CONT;
                            psetToolApp->UpdateStatus("Compiling pattern(s): In progress");
                            break;
                    case EV_TP_NT_ENDPATCOMPILE:
                            pat_compile_status = PAT_COMPILE_END;
                            psetToolApp->UpdateStatus("Compiling pattern(s): Finished");
                            FlushAllEditors(message5 == my_pid); // sbadalya 154119 07-08-2014
                            break;
                    }
                }
                TR_DEBUG0 ( PSET_TOOL,BIT_4,0,"EV_TEST_PROG ClientMessage end");
                break;


            case EV_QUEUED_EVENTS:
                {
                    if(overlay_in_progress == True ) return;

                    FlushAllEditors(message5 == my_pid);
                    
                    TR_DEBUG2 ( PSET_TOOL, BIT_18, 0, "psetupTool clientmsg-queued events in  %s, line: %d",
                                __FILE__, __LINE__ );
                }
                break;
            case EV_EXPR_ATTR_CHANGE:
                if(overlay_in_progress == True ) return;
                TR_DEBUG2 ( PSET_TOOL, BIT_18, 0, "psetupTool clientmsg-sttrchnge in  %s, line: %d",
                            __FILE__, __LINE__ );
                psetToolApp->ZapAllCaches(); // zap all caches and redraw
                break;
            default : 
                char buffer[1024];
                sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)", 
                          EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2, 
                          message2,  message3,  message3,  message4,  message4 ) ;
                TR_DEBUG1( PSET_TOOL, BIT_1, 0, 
                           "client message %s, unhandled", buffer );
                break;
        }
    }
}

EV_Comm * get_ev_comm(ev_type objtype)
{
    EV_Comm * comm = NULL;

    // only read the object if sem is available.
    switch(objtype)
    {
        case EV_TI_PATTERN:
            comm = pt_comm;
            break;

        case EV_LOADBOARD:
            comm = package_comm;
            break;
    }
    return(comm);
}

EV_Comm * get_ev_comm(BaseSymbol * setobj)
{
    EV_Comm * comm = NULL;

    // only read the object if sem is available.
    if(setobj)
    {
        SharedMemory::lock shmLock;
        ev_type objtype = setobj->GetType();
        comm = get_ev_comm(objtype); 
    }
    return(comm);
}

/*
 * FUNCTION:    GetToggle
 * PURPOSE:     Gets value of the XmNSet resource of the provided widget.
 */
Boolean GetToggle( Widget w)
{
    Boolean bSet = FALSE;

    XtVaGetValues(w, XmNset, &bSet, NULL);
    return(bSet);
}


//
// ManageDialogCenteredOnPointer is used in place of XtManageChild for
// popping up a dialog to enable the dialog to be centered under the
// mouse pointer.  For users with their window managers set to pointer-focus,
// pointer-centered dialogs are almost essential, because without them, they
// can't simply begin typing or activating keyboard shortcuts, without first
// moving the pointer into the dialog.
//
void ManageDialogCenteredOnPointer(Widget dialogChild)
{

    // Temporarily set value of XmNmappedWhenManaged
    // to stop the dialog from popping up right away
    Widget shell = XtParent(dialogChild);
    XtVaSetValues(shell, XmNmappedWhenManaged, False, NULL);//32_to_64_porting

    // Manage the dialog
    XtManageChild(dialogChild);

    // Get the pointer position (x, y)
    Window root, child;
    int x, y, winX, winY;
    unsigned int mask;
    XQueryPointer(XtDisplay(shell), XtWindow(shell), &root, &child,
                  &x, &y, &winX, &winY, &mask);

    // Translate the pointer position (x, y) into a position for the new
    // window that will place the pointer at its center
    unsigned int width, height, borderWidth, depth;
    XGetGeometry(XtDisplay(shell), XtWindow(shell), &root, &winX, &winY,
                 &width, &height, &borderWidth, &depth);
    width += 2 * borderWidth;
    height += 2 * borderWidth;
    x -= width/2;
    y -= height/2;

    // Ensure that the dialog remains on screen
    int maxX = XtScreen(shell)->width - width;
    int maxY = XtScreen(shell)->height - height;
    if(x < 0) x = 0;
    if(x > maxX) x = maxX;
    if(y < 0) y = 0;
    if(y > maxY) y = maxY;

    // Set desired window position in the DialogShell
    XtVaSetValues(shell, XmNx, x, XmNy, y, NULL);

    // Map the widget
    XtMapWidget(shell);

    // Restore the value of XmNmappedWhenManaged
    XtVaSetValues(shell, XmNmappedWhenManaged, True, NULL);//32_to_64_porting
}


// sbadalya 151085 02-19-2014
void NonExistingObjMsg(const char *objType, const char *objName)
{
    EV_String msg;
    msg.sprintf("The %s object named \"%s\" does not exist.", EV_NS(objType), EV_NS(objName));
    EV_MessageBox(main_window, EV_MB_ERROR, EV_MB_OK_STYLE,
                  "Error", msg.getSafeString(), NULL, NULL);
}

void UpdatePrivacyLabel(PSetupToolApp *psetApp)
{
    EW_MotifToolbarManager *toolbarManager = (EW_MotifToolbarManager*)psetApp->GetToolbarManager();
    if (!toolbarManager)
        return;

    // find current object
    BaseSymbol*      obj         = nullptr;
    BrowserViewData* browserView = psetApp->GetBrowserView();
    SharedMemory::lock shmLock;
    if (browserView)
    {
        const EW_Context* cxt = browserView->GetRootContext();
        if (cxt && cxt->m_name)
            obj = TR_FindSymbol(cxt->m_name);
    }

    UpdatePrivacyLabel(toolbarManager, obj);
}

void UpdatePrivacyLabel(EW_MotifToolbarManager* toolbarManager, BaseSymbol* obj)
{
    Widget privacyLabel = toolbarManager->GetEntryWidget(EW_OBJECT_BAR, OBJECT_PRIVACY_ID);
    MotifCommon::SetPrivacyLabel(privacyLabel, (obj ? obj->GetDerivedPrivacy() == stgcore::Privacy::Private : false));
}

bool IsDisplayAccessAllowed(PSetupToolApp *psetApp)
{
    bool accessible = false;
    EW_MotifToolbarManager *toolbarManager = (EW_MotifToolbarManager*)psetApp->GetToolbarManager();
    if (!toolbarManager)
        return accessible;

    // find current object
    BaseSymbol*      obj         = nullptr;
    BrowserViewData* browserView = psetApp->GetBrowserView();
    SharedMemory::lock shmLock;
    if (browserView)
    {
        const EW_Context* cxt = browserView->GetRootContext();
        if (cxt && cxt->m_name)
            obj = TR_FindSymbol(cxt->m_name);

        if (obj)
        {
            if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(obj))
            {
                // psetApp->CloseObject();
                accessible = false;
            }
            else
                accessible = true;
        }
    }

    return accessible;
}