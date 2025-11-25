/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module:  enVisionInit.cxx

        Created: Mon Aug  9 13:22:26 PDT 1993  Bob Quinn

        Hacked Up: Thu Oct 21 14:19:11 PDT 1993 Val Greene

        Purpose: This file contains the routines to initialize the
                 interface for use with enVision.

        Coding and Maintenance Information:
            See tr_error.doc

        History:
            bq 8/9/93 initial version under motif.


        (Undocumented?) Xdefaults : ( by popular request .... 2-7-95 VG )

           binTool*autosizeSites:FALSE to set old behavior
           binTool*autosizeSites:TRUE  to set new behavior ( default )
           binTool*numberSites:4  default number to stop at

           binTool*htmlFile:/tmp/test_results.html (default is NULL, i.e. no file created)

           binTool*FilterValue:0 (default setting)

           binTool*enableHtmlButton.set:False  (default setting)
           binTool*decendButton.set:False  (default setting)
           binTool*sort0Button.set:True   (default setting, note, if more than one is set, it takes the 1st.)
           binTool*sort1Button.set:False  (default setting)
           binTool*sort2Button.set:False  (default setting)
           binTool*sort3Button.set:False  (default setting)
           binTool*sort4Button.set:False  (default setting)

***************************************************************************/

#define MAX_BO 4096  // maximum number of bin objects expected...
#define FIRST_HARDBIN 1
#define LAST_HARDBIN 256 // 32  // LTXsj20426 32->256 4-9-98 VG

#include <time.h>     /* added 3-29-93, 12-9-93, 2-25-94 VG */
#include <Xm/MainW.h>
#include <stdlib.h>
#include <string.h>
#include <tool_globals.hxx>
#include "include/common_code.hxx"
#include "include/fm_tool_help.h"
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <wnid.hxx>

const char *program_name = "BinTool";
Gcm *gcm = NULL; // a graphics context manager
EV_Comm *parent_comm = NULL;
EV_Comm *dt_comm= NULL;  // device tool comm obj
EV_Comm *expr_comm= NULL;   // device tool comm obj
Widget xdef_dialog = NULL;  // 10-27-94 VG
BaseSymbol *ActiveFlow = NULL;  // 10-4-93 VG
BaseSymbol *NewActiveFlow = NULL;  // 2-6-95 VG
int graph_mode = GRAPH_SOFTBIN;
int graph_show = GRAPH_SHOW_COUNT; // enhancement, 2-8-96 VG
int plot_type = GRAPH_VIEW_BAR;  // 0=bar, 1=line, 2=marker
int map_mode = False;
int pop_mode = False;
int blowout_sites = True; // 2-7-95 VG
int blowout_number = 4; // 2-7-95 VG
evm_dashboard *idashboard = NULL; // 86643
EV_Comm_Container *commholder=NULL; // 88214 9/21/04 VG
bin_array *bin_cache = NULL;
graph_display *bin_grapher = NULL;
bin_sheet *binz = NULL;
site_sheet *sitez = NULL;
graph_sheet *graphz = NULL;
int16 m_senderid = 0;// 138829 2013-03-21 MEM global to save our sender id

extern Widget mainWindow;         //LTXun18597 -phu

void update_bin_site ( int override_match = False ); // 9-24-93 VG, in ClientMessage.cxx
void fill_hardbins();  // 10-12-93 VG
void fill_softbins();
Pixmap install_label_pixmap ( const char *file_name, Widget label );
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,  // 1-13-94 VG
      const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void update_site_count(); // 10-28-94 VG
void fill_sitebins(); // 3-30-95 VG
void reset_tool_display(); // production lockout 4-28-95 VG
void update_graph();  // in enVisionInit.cxx 10-12-93 VG
void set_html_filename ( char *str );

extern "C"
{
int sbin_sort (const void *n1, const void *n2)
{
   SharedMemory::lock shmLock;
   EVO_Bin *b1 = *( EVO_Bin**) n1;
   EVO_Bin  *b2 = *( EVO_Bin**) n2;
   return ( b1->GetSoftBinNumber() - b2->GetSoftBinNumber() );
}
}


void destroy_tool(Widget, XtPointer, XtPointer)
{
  exit_tool_really();
}


/****************************************************************************
 *    enVisionInit() : initialize interface for use with enVision.
 ***************************************************************************/

void show_dialog ( Widget dialog ) // incorporates bquinn fix for disappeared boxes due to motif bug.
{
    XtUnmanageChild ( dialog ); // bquinn fix
    XtManageChild ( dialog );
}

void update_display ( Widget, XtPointer, XtPointer )
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_23, 0, "update_display ()" );
   sitez->RedrawAll();
   binz->RedrawAll();
   graphz->RedrawAll();
}

void enVisionInit(Widget, Widget shell, XtAppContext )
{
  // DisplayP = XtDisplay(shell); //08-26-2004 91722 MEM
   //WindowID = XtWindow (shell);//08-26-2004 91722 MEM
   TR_DEBUG2 ( OPERATOR_TOOL, BIT_23, 0, "enVisionInit( 0x%X, 0x%X)", DisplayP, WindowID  );

   InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);
   EV_SetIconTitle( shell, program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());

   // set up the icon BinTool icon
   EV_SetToolXpmIcon( shell, "BinTool.xpm");

   EV_SetToolTitle( WindowID, DisplayP,
      program_name, tr_sp->tshost,
      tr_sp->tcid, EV_CURTP->GetProgNumber(),
      EV_CURTP->GetDisplayableSite() );
   install_label_pixmap ( "ltx.bm", logoBitmap );

   XtUnmanageChild( mainWindow );
   idashboard = new evm_dashboard ( mainWindow, "ltx.bm" ); // 86643
   XtVaSetValues( mainWindow,
		 XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		 NULL);

   SharedMemory::lock shmLock;
   EV_CURTP->Register();
   m_senderid = ev_create_new_wnid(getenv("DISPLAY"), WindowID, EV_X_TOOL ); // 138829 2013-03-21 MEM So we get EV_RESET messages

   initalize_gcm ( DisplayP, WindowID, program_name );
   dump_selection_box_items (  colorSelectionBox, // selection dialog to process
    XmDIALOG_HELP_BUTTON,     // parts of the selection derived dialog box
    XmDIALOG_TEXT,            // to unmanage, like XmDIALOG_HELP_BUTTON
    XmDIALOG_SELECTION_LABEL  // see page 744 in the blue book ( X, volume 6 )
     ); // 7-30-93 VG, for use with builderXcessory.

   dump_selection_box_items (  exportBinMapSelectionBox, // selection dialog to process
    XmDIALOG_HELP_BUTTON,     // parts of the selection derived dialog box
    XmDIALOG_TEXT,            // to unmanage, like XmDIALOG_HELP_BUTTON
    XmDIALOG_SELECTION_LABEL  // see page 744 in the blue book ( X, volume 6 )
     ); // 7-30-93 VG, for use with builderXcessory.


   map_mode = XmToggleButtonGetState ( uniconButton );
   pop_mode = XmToggleButtonGetState ( popButton );

   xdef_dialog = evm_create_xdefault_dialog ( shell, gcm, program_name, (XtCallbackProc)update_display );
   evm_initialize_xdefault_list ();  // 10-27-94 VG

   // our data model container
   bin_cache = new bin_array();
   bin_grapher = new graph_display();

   if ( bin_grapher )
     {
       if ( XmToggleButtonGetState(sort0Button) ) bin_grapher->set_show_type(0);
       else if ( XmToggleButtonGetState(sort1Button) ) bin_grapher->set_show_type(1);
       else if ( XmToggleButtonGetState(sort2Button) ) bin_grapher->set_show_type(2);
       else if ( XmToggleButtonGetState(sort3Button) ) bin_grapher->set_show_type(3);
       else if ( XmToggleButtonGetState(sort4Button) ) bin_grapher->set_show_type(4);
       bin_grapher->set_show_sort( XmToggleButtonGetState ( decendButton ) ); // init values
     }

   if ( bin_cache )
     {
       bin_cache->set_program_name(EV_NS(EV_CURTP->GetProgName()));
       bin_cache->set_tester_name( EV_NS(tr_sp->tester_name));
     }

   // make our sheets
   binz = new bin_sheet ();
   sitez = new site_sheet ();
   graphz = new graph_sheet ();

   bin_grapher->set_bin_cache (bin_cache);
   sitez->set_bin_array (bin_cache);
   binz->set_bin_array (bin_cache);
   graphz->set_graph (bin_grapher );

   // hookup
   XtVaSetValues ( siteArea,
		   spreadsheetNinterface, sitez,
		   spreadsheetNhScrollBar, acrossScrollbar,
		   spreadsheetNvScrollBar, upScrollbar,
		   spreadsheetNtextEntryWidget, NULL,
		   NULL );

   XtVaSetValues ( sheetDrawingArea,
		   spreadsheetNinterface, binz,
		   spreadsheetNhScrollBar, horizontalScrollBar,
		   spreadsheetNvScrollBar, verticalScrollBar,
		   spreadsheetNtextEntryWidget, commandText,
		   NULL );

   XtVaSetValues ( graph,
		   spreadsheetNinterface, graphz,
		   spreadsheetNhScrollBar, graphHsb,
		   spreadsheetNvScrollBar, graphVsb,
		   spreadsheetNtextEntryWidget, NULL,
		   NULL );


   //install normal font, bob sez so
   XtVaSetValues( siteArea,
		  spreadsheetNplainFont, gcm->get_font (GCM_FONT_1),
		  spreadsheetNheadingFont, gcm->get_font (GCM_FONT_1),
		  spreadsheetNboldHeadingFont, gcm->get_font (GCM_FONT_1),
		  NULL);

   reset_tool_display(); // production lockout 4-28-95 VG
   binz->init_sheet();

   BaseSymbol *real_bm = EV_CURTP->GetActiveBinMap(); // 3-30-95 VG
   if ( real_bm == NULL ) // were gonna need one, boys! 3-30-95 VG
     {
       EVO_BinMap *loco_bm = NULL; // these are startup conditions ONLY...
       int how_many = TR_GetNumOfNames(EV_BIN_MAP); // check to see if ANY exist ?
       if ( how_many == 0 ) // nope, create #1, ananymously
	 {
         EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
         EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
         XFlush(gcm->get_display());            // now flush that message out quickly

	   loco_bm = new(BASE_SHMINFO) EVO_BinMap();
     EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
     EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we want the flow tool
                                                         // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

	   EV_CURTP->SetActiveBinMap ((BaseSymbol *)loco_bm);  // tell the world.
	   loco_bm->InstallBinMap();
	   real_bm = EV_CURTP->GetActiveBinMap(); // lock & load.
	 }
     }

   binz->set_bin_map ( (EVO_BinMap*)real_bm ); // 3-30-95 VG
   if ((real_bm != NULL) && (real_bm->GetName()))
     set_motif_text( binmapText, real_bm->GetName() );
   if (EV_CURTP->GetActiveBinMap()->GetName() )
     set_motif_text( activeBinmapText, EV_CURTP->GetActiveBinMap()->GetName() );

   XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
      (XtEventHandler)client_message_handler,  NULL  );   // event handling function

   TR_DEBUG2 ( OPERATOR_TOOL, BIT_23, 0, "enVisionInit( 0x%X, 0x%X) set_nubin_mode ", DisplayP, WindowID );

   NewActiveFlow = EV_CURTP->GetActiveNewFlow ();  // 2-6-95 VG
   if ( NewActiveFlow )
     {
      NewActiveFlow->Register();
     }

   if ( parent_comm )  // is parent comm alive ?  6-19-92 VG
   {
	parent_comm->set_child_top_wid (WindowID);  // tell parent my windowid
	parent_comm->register_child(WindowID); // comm object needs to register child for window notifies
	parent_comm->notify_parent(EV_CURSOR_CHANGE); // change cursor in parent back to original

        if ( parent_comm->get_uif1() == 1 )  // added 10-4-93 VG
        {
            XtManageChild(mainWindow);                 //LTXun18597 -phu
            XtPopup(XtParent(mainWindow), XtGrabNone); //LTXun18597 -phu
            binz->SetHasPopped(true);
	}
	if ( parent_comm->get_uif2() > -1 )  // added 10-4-93 VG
	{
	    binz->scroll_to_row ( parent_comm->get_uif2() );  // just do it!
            parent_comm->set_uif1 ( 0 );
        }
    }


   char *option = NULL;
   if ( option = XGetDefault( gcm->get_display(), program_name, "autosizeSites" ) ) // blowout sites
   {
     if ( option[0] == '0' || option[0] == 'F' || option[0] == 'f' || option[0] == 'n' || option[0] == 'N' )
        blowout_sites = False; // 2-7-95 VG
   }

   if ( option = XGetDefault( gcm->get_display(), program_name, "numberSites" ) ) // blowout sites
   {
        blowout_number = atoi( option ); // 2-7-95 VG
        if ( blowout_number <= 1 ) blowout_number = 4;
   }

   if ( option = XGetDefault( gcm->get_display(), program_name, "htmlFile" ) ) // blowout sites
   {
       set_html_filename ( option );
   }

   if ( option = XGetDefault( gcm->get_display(), program_name, "FilterValue" ) )
   {
     if ( bin_grapher )
       bin_grapher->set_show_limit ( atoi( option ) );
   }

   update_site_count();  // 10-28-94 VG
   update_bin_site();    // 9-24-93 VG in ClientMessage.cxx

   if ( bin_cache ) // brought up at a breakpoint102059
     {
       if ( EV_CURTP->GetState() == EV_TP_BREAK )
	 {
	   binz->set_in_progress( BIN_TEST_STATE_BRK );
	   sitez->RedrawAll();
	   set_message_text ( "Testing in progress..." );
	 }
     }
}

/****************************************************************************
 *    setup_ltx_logo_bitmap() : Convert the LTX logo in bx with white
 *                              background and black foreground to the
 *                              interface foreground and background.
 ***************************************************************************/

void setup_ltx_logo_bitmap()
{
   Pixel bg = 0, fg = 0;
   char ltx_bm_file[132];
   Arg wargs[2];
   int argcnt = 0;
   Pixmap ltx_bm_pixmap = 0;
   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "ltx.bm" ) ));
   XtVaGetValues ( logoBitmap, XmNbackground, &bg, XmNforeground, &fg, NULL );
   ltx_bm_pixmap = XmGetPixmap ( XtScreen(logoBitmap), ltx_bm_file, fg, bg );
   argcnt=0;
   XtSetArg(wargs[argcnt], XmNlabelPixmap, ltx_bm_pixmap ); argcnt++;
   XtSetValues ( logoBitmap, wargs, argcnt );
}

void argInit(int argc, char **argv)
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_23, 0, "argInit()" );
   int arg_count = 0;
   if ( argc > 1 )  // Check for command line arguments for object name, etc.
   {
      for (arg_count = 1; arg_count < argc; arg_count++)
      {
         if  ( strcmp ( argv[arg_count], EV_OPT_COMM ) == 0)
         {
            arg_count++;             // obtain the parent wid
            if (arg_count == argc) { // no parent wid
               ev_usage();
               return;
            }
            else
            {
	       parent_comm = EV_CommPtr( argv[arg_count] ).dref();
            }
         }
      }
   }
}

/* ******************************************************************** */
/*                             ev_usage                                 */
/* ******************************************************************** */
void ev_usage()
{
   fprintf (stderr,"usage: binTool [-options]\n");
}

void dump_enVision()
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_23, 0, "dump_enVision(o)(o)" );
   {
       if ( colorSelectionBox ) // keep our dialogs viable ... 3-29-94 VG
           XtUnmanageChild( colorSelectionBox );

      SharedMemory::lock shmLock;
     if ( ActiveFlow )
       if ( ActiveFlow->AmIRegistered() )
	 ActiveFlow->UnRegister();
     if ( NewActiveFlow )
       if ( NewActiveFlow->AmIRegistered() )
	 NewActiveFlow->UnRegister();

       ev_remove_wnid_rec( m_senderid );   // 138829 2013-03-21 MEM make sure we deregister our interest in EV_RESET type messages
                                           // since we're closing.

     EV_CURTP->UnRegister();

     if ( parent_comm )
       parent_comm->set_child_pid(0); // stopping this instance of the tool

     commholder = EV_CURTP->GetCommContainer(); // 88214 9/21/04 VG
     if (commholder)
       {
		 if ( parent_comm && expr_comm ) {
			 expr_comm->set_parent_comm(0);
			 expr_comm->set_parent_wid(parent_comm->get_parent_wid());
		 }
		 if ( parent_comm && dt_comm ) {
			 dt_comm->set_parent_comm(0);
			 dt_comm->set_parent_wid(parent_comm->get_parent_wid());
		 }
	 commholder->dealloc_comm (parent_comm);
	 parent_comm = NULL;
	 expr_comm = NULL;
	 dt_comm = NULL;
       }
   }
   evm_destroy_xdefault_dialog ();  // 10-27-94 VG
   if (idashboard ) { delete idashboard; idashboard = NULL; }
   if (sitez) { delete sitez; sitez = NULL; } // 10-27-94 VG
   if ( binz ) { delete binz; binz = NULL; }
   if ( graphz ) { delete graphz; graphz = NULL; }
   if (bin_grapher) { delete bin_grapher; bin_grapher = NULL; }
   if (bin_cache) { delete bin_cache; bin_cache = NULL; }

}

//don't handle any X11 error when the session is cleaned up and evtc does XCloseDisplay
//the reason is that the session is cleaned up and we shouldn't care for that anymore
//if we leave the handler open it may try to generate tr_error_handler error messages.
extern "C"
{
static int ev_X11_error_null_handler(Display */*dp*/, XErrorEvent *)
    {
    //null operation
    return 0;
    }
static int ev_X11_io_error_null_handler(Display */*dp*/)
    {
    //null operation
    return 0;
    }
}

static void ev_ignore_X11_errors()
    {
    XSetErrorHandler(ev_X11_error_null_handler);
    XSetIOErrorHandler(ev_X11_io_error_null_handler);
    }

void exit_tool_really( int sig )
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
  // fprintf(stderr, "exit_tool_really bintool %d\n", (int)DisplayP);

   TR_DEBUG0 ( OPERATOR_TOOL, BIT_23, 0, "exit_tool_really(.)(.)" );
   static int exit_tool_sema = 0;
   
   if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
     exit_tool_sema = 1;

     if (binTool){// 08-26-2004 91722 MEM
         // stop listening client message event handling function
         // we cannot accept incoming messages when we are shutting down.
         XtRemoveEventHandler ( binTool, NoEventMask, TRUE,
                                (XtEventHandler)client_message_handler,  NULL  );
     }

	// 104427 10-26-2005 MEM
	if (swtest != NULL)
	{
		delete swtest;
		swtest = NULL;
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

         dump_enVision();
     }
     // 08-26-2004 91722 MEM
     if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
     tmp_display = NULL;
     if (DisplayP) XCloseDisplay(DisplayP);
     DisplayP = NULL;
     tr_cleanup();
   }
   //temporaty fix for a X problem from binTool, somehow when XCloseDisplay is called
   //it generates the following error:
   //    BadAccess (attempt to access private resource denied)
   //    Display 1CF0F8, Resource 0
   //    Serial number 2376, code 88:0
   //also moved the XCloseDisplay after the tr_cleanup call
   ev_ignore_X11_errors();
   if (DisplayP) XCloseDisplay(DisplayP);
   DisplayP = NULL;
   exit(0);
}


// callback for object finder dialog box defined in ev_motif_common.hxx
void got_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;     // get semaphore
   char *string = NULL;
   char buffer[1024];
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   sprintf ( buffer, "Loaded object %s", EV_NS(string) );  // 86643
   set_message_text ( buffer );  // 8-4-93 VG
   XtFree ( string );
}

void set_message_text ( const char* string ) // 8-4-93 VG
{
  if (idashboard)
    idashboard->SetMessage ( string );
}

void set_alert_text ( const char* string ) // 05-12-2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );
}

void deiconify_tool()
{
   XMapWindow (DisplayP, WindowID);
}

void update_graph()  // in enVisionInit.cxx 10-12-93 VG
{
  if (  graphz == NULL ) return;
  if ( !XtIsRealized(graphz->GetWidget()) ) return;
  if ( !XtIsManaged(graphz->GetWidget()) ) return;

  graphz->set_graph (bin_grapher ); // reinstall graph to make it recache

}
