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
#include <sys/types.h>
#include <unistd.h>

#define FROZEN_LOADING "The GDT is read only until the adapterboard is resolved (press Start)" // 123169
#define READY_LOADING "The GDT object is ready for use."

#include <X11/cursorfont.h>

#ifndef _XmScrolledWindow_h
#include <Xm/ScrolledW.h>
#endif
#ifndef EVM_DASHBOARD
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#endif
#ifndef PM_CACHE_HXX
#endif
#ifndef EVX_COMMANDS_HXX
#endif
#ifndef DOUBLE_CLICK_HXX
#endif
#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#ifndef _TOOLBARS_HXX_
#endif
#ifndef FM_TOOL_HELP_H
#include  "fm_tool_help.h"   // Frame Tech. help system
#endif
#ifndef _common_code_hxx_
#include  "common_code.hxx"
#endif
#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif
#ifndef EVO_GDT_HXX
#endif
#ifndef EVM_FAST_HELP_HXX
#endif
#ifndef DEVICE_HXX
#endif
#ifndef EVX_TYPES_HXX
#endif

#include <Xm/MessageB.h>

#include "encryption/EncryptionInterface.h"

extern SiteBarMotif * SiteBarx;

Gcm *gcm                   = NULL;
EV_Comm *parent_comm       = NULL;
evm_noname *context_holder = NULL;
EV_Comm *spec_comm         = NULL;
Pixmap ltx_bm_pixmap       = None;
evm_dashboard *idashboard = NULL; // 86643
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
gdt_help * fhelp = NULL;
ev_SiteNumber siteNumber = 1;
generic_instrument *gdt_instrument = NULL;
Widget instrbox = NULL;
EVX_SESSION_TYPE SessionType = EVX_NO_SESSION_TYPE; // 125609
// 148063 2014-01-29 MEM Removed the Num_Visible handling since we're using the Site Control now.
extern const char *program_name;
extern Pixel evm_color_bg, evm_color_fg, evm_color1, evm_color2, evm_color3, evm_color4, evm_color5;
extern Pixel evm_color_ro, evm_color_uni, evm_color_app, evm_color_err, evm_color_sts;
extern Pixel evm_color_select, evm_color_dsel, evm_color_unlod, evm_color_alien, evm_color_active;
extern int global_tsch_site; // 104359
extern Widget formulaText;
Widget closeDialog;

Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void initalize_gcm ( Display *, Window, const char * );
void ev_usage();
void reset_tool_cursor();
void load_object( BaseSymbol * );
void establish_context ( char * );
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);  // 3-31-95 VG
void set_message_text ( Widget, const char* );
void tool_cleanup();
void initialize_cats( Pixmap mask_pix );
void client_message_handler( Widget widget, XtPointer client_data, XEvent *event ); // 1-17-95 VG
void exit_tool_really(int sig = 0);
void exit_tool_really_func();
void evm_gdt_events ( Widget widget, XtPointer clientdata, XEvent *event );
void intialize_cx_environment();
void ChangeSiteID( ev_SiteNumber );
void iComboBoxSetString ( Widget combobox, const char *string );
void delete_anon_object(); // val_SUSTAINING_79759
const char *evTpNotifyStr( EV_TP_NOTIFY_TY xxx ); // in TestProg.cxx
void do_decoupled_load_instrument(); // 8-30-06 VG
void ok_export_file( Widget widget, XtPointer client_data, XtPointer call_data);
extern void update_site_toolbar();
void change_formulabar ( int set ); // utility function
// this function is called when the session state
// changes and gui elements must change. 126603
void update_session_state( EVX_SESSION_TYPE sessiontype );
std::string cachedDashboardMessage;

void UpdateStatus ( const char* string ) //86643 5/12/2004 VG
{
  int enqueue = (strlen(string) > 0) ? 1 : 0; // don't add empty strings to the list
  if (idashboard)
    idashboard->SetMessage ( string, enqueue );
  cachedDashboardMessage = string;
}

void display_close_dialog()
{
    TR_DEBUG1 ( LWF_TOOL, BIT_3, 0, "display_close_dialog() closeDialog = 0x%X", closeDialog  );
    if (closeDialog == NULL)
    {
        Arg wargs[8];
        int ac = 0;

        char title[] = "Close Dialog";
        char message[] = "GraphicalDebugTool is only accessible in Remote Debug. Click \"OK\" to close.";

        // create simple strings for pop up dialog
        XmString titled = XmStringCreateSimple (title);
        XmString mess = XmStringCreateSimple (message);

        // set arguements for dialog
        XtSetArg(wargs[ac], XmNdialogTitle, titled);
        ac++;

        XtSetArg(wargs[ac], XmNmessageString, mess);
        ac++;

        XtSetArg(wargs[ac], XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL);
        ac++;

        // creates message dialog and returns Widet id
        closeDialog = XmCreateMessageDialog(main_window, (String)"close_dialog", wargs, ac);

        XmStringFree(mess);
        XmStringFree(titled);

        XtUnmanageChild(XmMessageBoxGetChild(closeDialog, XmDIALOG_HELP_BUTTON)); // remove help button
        XtUnmanageChild(XmMessageBoxGetChild(closeDialog, XmDIALOG_CANCEL_BUTTON)); // remote cancel button
    }
    // ensure no other callbacks already exist
    XtRemoveAllCallbacks (closeDialog, XmNokCallback);
    // force updates on "ok" click to exit tool
    XtAddCallback(closeDialog, XmNokCallback, (XtCallbackProc)exit_tool_really_func, nullptr);

    // opens dialog
    if (!XtIsManaged(closeDialog))
        XtManageChild (closeDialog);
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    {
      char *fixed= NULL;
      if (string)
	{
	  int nn=0, len=0;
	  fixed = SHStrDup (string); // copy the string its prolly const anyway...
	  len = strlen(fixed);
	  for ( nn=0; nn<len; nn++)
	    if ( fixed[nn] == '\n' ) fixed[nn] = ' '; // swat the new lines
	  idashboard->SetAlertMessage ( fixed );
          cachedDashboardMessage = fixed;
	  delete [] fixed; // valgrinding
	  fixed = NULL;
	}
    }
}

// restore the last message set to the dashboard
void ResetStatus ()
{
    if (idashboard)
        idashboard->SetMessage ( cachedDashboardMessage.c_str(), 0 );
}

void reset_tool_cursor()
{
  XUndefineCursor( XtDisplay(main_window), XtWindow (main_window) );
  XFlush( XtDisplay(main_window) );
}

void watch_cursor() // 9-25-95 VG
{
   gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_0 );  // 8-6-93 VG
   XFlush( DisplayP );
}

void SetSensitive(Widget w, int bSet)
{
  XtVaSetValues ( w, XmNsensitive, bSet, NULL );
}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( AXIS_TOOL, BIT_0, 0, "econtext process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "graphicalDebugTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "graphicalDebugTool -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

void ChangeSiteID( ev_SiteNumber newID )
{
  char buffer[1024];
  sprintf(buffer, "%s", EV_NS(generate_title_string(program_name,newID)));
  XtVaSetValues( graphicalDebugTool, XmNtitle, buffer, NULL);
  siteNumber = newID; // redundent if called from siteChangeCB

  evm_shadow_bar *currentTB = Toolbarx->get_toolbar(TB_SETUP);
  if ( currentTB )
    {
      sprintf ( buffer, "%d", siteNumber );
      Widget widget = currentTB->get_widget(SETUP_SITECOMBO);
      if(widget)
	iComboBoxSetString ( widget, buffer );
    }
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    TR_DEBUG1( AXIS_TOOL, BIT_7, 0, "siteChangeCB() site = %d ", (int)siteNumber );

    if ( siteNumber == ev_AllSites  ) // is gdt up ???
      {
	if ( gdt_instrument )
	  {
	    char buff [1024];
	    SharedMemory::lock shmLock; // get semaphore
	    int loaded = gdt_instrument->load_instrument();
	    if (loaded)
	      {
// 		sprintf ( buff, "Viewing pingroup %s, site %d, %s",
// 			  gdt_instrument->get_pingroup()?gdt_instrument->get_pingroup(): "",
// 			  gdt_instrument->get_site_view(),
// 			   gdt_instrument->get_instruments() ? gdt_instrument->get_instruments ():"" );
	      }
	    else
	      {
		sprintf ( buff, "Could not load site %d ", gdt_instrument->get_site_view() );
		UpdateStatus (buff);
	      }
 	  }
      }

    ChangeSiteID( siteNumber );
}


void tb_showinstr( Widget, XtPointer, XtPointer ) // 111559
{
    XtManageChild (instrbox);
}

#define INST_BUFF_LEN 8192

void instr_ok ( Widget wid, XtPointer, XtPointer )
{
  int nn=0, count = 0, nselect = 0;
  static char istring [INST_BUFF_LEN], kstring[INST_BUFF_LEN], buffer[INST_BUFF_LEN];
  int *selected = NULL;
  char *text = NULL;
  XmString *strlist = NULL;

  memset( istring, 0, sizeof(istring));
  memset( kstring, 0, sizeof(kstring));
  memset( buffer, 0, sizeof(buffer));

  Widget ilist = XmSelectionBoxGetChild( wid, XmDIALOG_LIST ); // get list widget from dialog
  XtVaGetValues( ilist, XmNitemCount, &count, XmNitems, &strlist, NULL ); // retrieve widget data
  if ( XmListGetSelectedPos ( ilist, &selected, &nselect ) )
    {
      for ( nn=0; nn<nselect; nn++) // walk selected items
	{ // convert into text
	  XmStringGetLtoR( strlist[ selected[nn]-1 ], XmSTRING_DEFAULT_CHARSET, &text);
	  strcat ( istring, text ); // cat it onto the buffer
	  if ( nn < nselect - 1 ) strcat ( istring, " " ); // insert space between items
	}
      XtFree ( (char*)selected ); // were done with the widget data
      selected = NULL;            // so done...
    }

  // and enact the solution if we are setup.
  if (!gdt_instrument)
	  return;

  // already have some context...
  EVO_GDT *theGdt(gdt_instrument->get_gdt());
  if (theGdt == NULL ) {
	  AlertStatus ( "Select a GDT object to continue." );
	  return;
  }

  // gdt_instrument->set_instruments(kstring); // sets the pingroup
  gdt_instrument->set_instruments(istring); // sets the pingroup
  do_decoupled_load_instrument(); // 8-30-06 VG
}

void createInstrBox ( Widget paren, EVO_GDT *theGdt )
{
  if (!theGdt) {
	  AlertStatus ( "Select a GDT object to continue." );
	  return;
  }


  // create a selection dialog
  if ( instrbox == NULL )
    {
      int nn = 0;
      XmString labelstr = XmStringCreateLtoR ( (char *)"Select Instruments", XmSTRING_DEFAULT_CHARSET );
      instrbox = XmCreateSelectionDialog (paren, (String)"instrumentDialog", NULL, 0 );
      XtUnmanageChild ( XmSelectionBoxGetChild ( instrbox, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( instrbox, XmDIALOG_APPLY_BUTTON ));
      // XtUnmanageChild ( XmSelectionBoxGetChild ( instrbox, XmDIALOG_CANCEL_BUTTON ));
      Widget ilist =  XmSelectionBoxGetChild( instrbox, XmDIALOG_LIST );
      // get list, set
      XtVaSetValues(ilist, XmNselectionPolicy, XmMULTIPLE_SELECT,NULL);

      std::vector<std::string> nameTbl;

      if ( SessionType != EVX_UNISON_SESSION_TYPE )  // legacy methodology 127029
	{
	  // wtf. The old calls to get this info were removed.
	  // now we have to hardcode the legacy strings.  127029
	  nameTbl.push_back( "Tester" );
	  nameTbl.push_back( "Cage" );
	}
      else  // unison methodology 127029
	{
	  int 	nn 		= 0;
	  int	num_types = evX_NumHardwareTypes();
	  TR_DEBUG1( AXIS_TOOL, BIT_12, 0, "UTL_RESOURCE_MANAGER %d hwtypes", num_types );
	  for ( nn = 0; nn < num_types; nn++) // iterate thru hwtypes
      {
		  if ( evX_HardwareTypePinless( nn ) )
		  {
			  nameTbl.push_back( evX_GetHardwareTypeName( nn ) );
		  }
	  }
	}


      char_list_xt *Instruments = NULL;
      if (!nameTbl.empty()) {
		Instruments = new char_list_xt ( nameTbl.size(), 80 );
		for( nn=0; nn<nameTbl.size(); nn++ )
		  Instruments->set_entry( nn, nameTbl[nn].c_str() );
		XmListAddItems ( ilist, Instruments->create_string_table(), nameTbl.size(), 0 );
		delete Instruments;
      }

      Widget ilabel = XmSelectionBoxGetChild( instrbox, XmDIALOG_SELECTION_LABEL );
      XtVaSetValues( ilabel, XmNlabelString, labelstr, NULL );
      if ( labelstr ) XmStringFree(labelstr);
      XtVaSetValues ( XtParent(instrbox), XmNtitle, "Instruments", NULL );

      // assign an ok callback
      //   okcb should manage the un/merging of tokens into the text widget
      XtAddCallback ( instrbox, XmNokCallback, (XtCallbackProc)instr_ok, (XtPointer)0 );
    }
  // do we need a map callback ?
  //   mapcb would look at the text and hilight tokens that are present
  //    -- yeah, GREAT idea. how we gonna figure THAT out, since you
  //       wacked the legacy tokens? 127029
  // fini
}



void enVisionInitialization ( const char *program_name_local, Widget shell )
{
    TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"graphicalDebugTool -> Enter enVisionInitialization()");

    DisplayP = XtDisplay(shell);
    WindowID = XtWindow (shell);

    // fix tool min max sizes
    XSizeHints *xsh = XAllocSizeHints();
    if (xsh)
      {
	/// @warn you MUST get a copy of the XSizeHints before
	/// you attempt to program them, because it appears to
	/// look at values you dont program and screws over the
	/// geometry setting from the app-defs files. 113017
	long ret = 0;
	XGetWMNormalHints(DisplayP, WindowID, xsh, &ret );
	xsh->flags = PMinSize;
	xsh->min_width = 612;
	xsh->min_height = 290;
	// removed for 112605 (done in 112919)
	//	xsh->max_width = 850;
	//	xsh->max_height = 1024; // 900;
	XSetWMNormalHints( DisplayP, WindowID, xsh );
	XFree (xsh);
	xsh = NULL;
      }

	// 148063 2014-01-29 MEM Removed the Num_Visible handling since
	// we're using the Site Control now.

    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

    EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon graphicalDebugTool icon
    EV_SetToolXpmIcon( shell, "graphicalDebugTool.xpm");

    XtUnmanageChild(main_window);
    idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
    XtManageChild(main_window);
    XtVaSetValues(main_window,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);

    EV_SetToolTitle(XtWindow(shell), XtDisplay(shell),
                    program_name_local, tr_sp->tshost,
                    tr_sp->tcid, EV_CURTP->GetProgNumber(),
                    EV_CURTP->GetDisplayableSite());

    initalize_gcm ( DisplayP, WindowID, program_name_local );

    evm_create_xdefault_dialog ( shell, gcm, program_name_local, xdef_changed_cb );
    evm_initialize_xdefault_list ();

    SharedMemory::lock shmLock; // moved here 126603

    // set a global flag to indicate what kind of session is running 126603
    SessionType = EV_CURTP->getSessionType();

    update_session_state( SessionType ); // reconfigure tool for current session type

    if ( gdt_instrument == NULL )
      {
	if (SessionType == EVX_UNISON_SESSION_TYPE )
	  gdt_instrument = (generic_instrument*) new utl_instrument();
	else
	  gdt_instrument = new generic_instrument();

	gdt_instrument->create_notebook( gdtForm );
      }

    SetUpToolbars(); // moved here for sequencing. 116394

    if ( formulaText )
      XtVaGetValues( formulaText, XmNforeground, &evm_color_fg,
		    XmNbackground, &evm_color_bg, NULL );

    context_holder = new evm_noname ( main_window );
    context_holder->set_tool_exit_function( exit_tool_really_func );
    context_holder->set_tool_load_function ( load_object );
    context_holder->set_tool_delo_function ( delete_anon_object );

    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
			(XtEventHandler)client_message_handler,  NULL  );   // event handling function


    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	spec_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_spec);
      }

    if ( parent_comm != NULL )
      {
	TR_DEBUG0( LWF_TOOL, BIT_0, 0, "enter tr_main() EV_Comm object present, do init " );
	SharedMemory::lock shmLock;
	parent_comm->set_child_top_wid (WindowID);
	parent_comm->register_child (WindowID);
	parent_comm->notify_parent ( EV_CURSOR_CHANGE );

      }
    if ( parent_comm != NULL )
      {
	//         BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
	// 	if ( object_ptr != NULL )
	//         {
	// 	  context_holder->object_change_comm_own ( object_ptr );
	// 	}
      }

    // linux (at least) needs this to make the toolbars com up right
    XtUnmanageChild (gdtForm);
    Toolbarx->min_toolbar (TB_STANDARD);
    Toolbarx->min_toolbar (TB_GDT_TOOL);
    Toolbarx->min_toolbar (TB_SETUP );
    Toolbarx->min_toolbar (TB_SITEBAR );

    Toolbarx->max_toolbar (TB_STANDARD);
    Toolbarx->max_toolbar (TB_GDT_TOOL);
    Toolbarx->max_toolbar (TB_SETUP );
    Toolbarx->max_toolbar (TB_SITEBAR );
    XtManageChild (toolbar);
    XtManageChild (gdtForm);  // linux needs this...
    morph_bx_file_selection ( exportBox, ok_export_file );

    evm_shadow_bar *currentTB = Toolbarx->get_toolbar(TB_SETUP);
    if ( currentTB ) // initialize displayablesite 111933
      {
	Widget widget = currentTB->get_widget(SETUP_SITECOMBO);
	if(widget)
	  {
	    char junk[128];
	    int site_number = EV_CURTP->GetDisplayableSite();
	    sprintf ( junk, "%d", site_number );
	    iComboBoxSetString ( widget, junk );
	  }
      }
    UpdateToolbars();

    EV_CURTP->Register(); // to catch breakpoint changes... 2-22-06 VG

    // 114828 2007-09-06 MEM so we can track the state of the menu button
    autoGoToDiagram = XmToggleButtonGetState(goToDiagramButton);

    change_formulabar ( XmToggleButtonGetState(formulaButton)  );

    reset_tool_cursor();

    // If we are in a protected program and in non-remote debug, pop up dialog and exit tool
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
        display_close_dialog();

    TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: End enVisionInitialization()");
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
  if ( gdtForm )
    XtVaGetValues(gdtForm, XmNforeground, &evm_color_fg,
		  XmNbackground, &evm_color_bg, NULL );
  evm_color1 = gcm->get_color (2);
  evm_color2 = gcm->get_color (3);
  evm_color3 = gcm->get_color (4);
  evm_color4 = gcm->get_color (5);
  evm_color5 = gcm->get_color (6);
  evm_color_ro = gcm->get_color (7);   // read only gray
  evm_color_uni = gcm->get_color (8);  // un-uniform color
  evm_color_app = gcm->get_color (9);  // un-applied color
  evm_color_err = gcm->get_color (10);  // err color
  evm_color_sts = gcm->get_color (11);  // "forestgreen" ); // store state color
  evm_color_select = gcm->get_color (12);

  evm_color_dsel = gcm->get_color (13); // deselected site color
  evm_color_unlod = gcm->get_color (14); // unloaded site color
  evm_color_alien = gcm->get_color (15); // alien instrument color
  evm_color_active = gcm->get_color(16); // active site color


	// 148063 MEM 2013-12-19 removed SetNumVisible since the new site control can be set dynamically
}

void tool_cleanup()  // put things here that need to be de-alloced when the
{                    // program is terminated by any means.

    TR_DEBUG0( OPERATOR_TOOL,BIT_2,0," Enter tool_cleanup()");
    ev_reset_X11_error_handlers();   // send x errors to stdout

    if (gcm)
      {
	delete gcm;
	gcm = NULL;
      }

    SharedMemory::lock shmLock;

    if (gdt_instrument) delete gdt_instrument; gdt_instrument = NULL;
    //    if (theSheet) delete theSheet; theSheet = NULL;
    // if (theDiagram) delete theDiagram; theDiagram = NULL;
    if (fhelp) { delete fhelp; fhelp = NULL;}
    //    if (nbook) { delete nbook; nbook= NULL; }
    if (idashboard) delete idashboard; idashboard = NULL; // 86643
    DestroyToolbars();

    BaseSymbol *current_obj = context_holder->get_object();
    if ( current_obj ) {
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
    }

    //  SPR155972 8.01.2015 Lidia
    if ( parent_comm != NULL && parent_comm->get_child_wid())      // speed of the motif program 4-16-92 VG
	parent_comm->unregister_child( parent_comm->get_child_wid() );  // stopping this instance of the tool

    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
		if ( parent_comm && spec_comm ) {
			spec_comm->set_parent_comm(0);
			spec_comm->set_parent_wid(parent_comm->get_parent_wid());
		}
	if (parent_comm) commholder->dealloc_comm(parent_comm);
	spec_comm = NULL;
	parent_comm = NULL;
      }

//     if ( ltx_bm_pixmap != None )
//         XmDestroyPixmap ( XtScreen(logoBitmap), ltx_bm_pixmap );


   delete context_holder;
   EV_CURTP->UnRegister(); // to catch breakpoint changes... 2-22-06 VG

   tr_cleanup();
   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0," End tool_cleanup()");
}

void exit_tool_really_func()
{
    exit_tool_really();
}

void
exit_tool_really(int sig)
{

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"gdtTool: Enter exit_tool_really()");
   static int exit_tool_sema = 0;
   
   if (!exit_tool_sema) { // 83895 3-10-04 MEM
     exit_tool_sema = 1;
     // stop listening client message event handling function
     // we cannot accept incoming messages when we are shutting down.
     XtRemoveEventHandler ( XtParent(main_window), NoEventMask, TRUE,
                            (XtEventHandler)client_message_handler,  NULL  );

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

       if (gcm)
	 {
	   delete gcm;
	   gcm = NULL;
	 }
       if (gdt_instrument) delete gdt_instrument; gdt_instrument = NULL;
       //  if (theSheet) delete theSheet; theSheet = NULL;
       //  if (theDiagram) delete theDiagram; theDiagram = NULL;
       if (fhelp) { delete fhelp; fhelp = NULL;}
       //       if (nbook) { delete nbook; nbook= NULL; }
       if (idashboard) delete idashboard; idashboard = NULL; // 86643
       DestroyToolbars();

       SharedMemory::lock shmLock;

       BaseSymbol *current_obj = context_holder->get_object();
       if ( current_obj ) {
	 if ( current_obj->AmIRegistered() )
	   current_obj->UnRegister (); // unregister object
       }

       //  SPR155972 8.01.2015 Lidia
       if ( parent_comm != NULL && parent_comm->get_child_wid())      // speed of the motif program 4-16-92 VG
	 parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool

       commholder = EV_CURTP->GetCommContainer();
       if (commholder)
	 {
		   if ( spec_comm ) {
			   spec_comm->set_parent_comm(0);
			   spec_comm->set_parent_wid(parent_comm->get_parent_wid());
		   }
	   if (parent_comm) commholder->dealloc_comm(parent_comm);
	   spec_comm = NULL;
	   parent_comm = NULL;
	 }

       if ( spec_comm ) { // 9-25-95 VG
	 spec_comm->kill_child();
	 spec_comm = NULL;
       }
       delete context_holder;
       EV_CURTP->UnRegister(); // to catch breakpoint changes... 2-22-06 VG
     }
     if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
     XCloseDisplay(DisplayP);
     tr_cleanup();
    }
   exit(0);
}


void set_message_text ( Widget, const char*  ) // 8-4-93 VG
{
}

/*
 * FUNCTION:    AddToolTip
 * PURPOSE:     Simple helper function to add a tool tip to the widget that has
 *              been provided.
 */
void AddToolTip ( Widget widget, const char* tip )
{
    if(widget == NULL || fhelp == NULL) {
        return;
    }
    //    fhelp->add_help(widget, tip, FH_POPUP|FH_STATUS  ); // 100195 05-21-2005 MEM
    fhelp->add_help( widget, tip, FH_POPUP  ); // 100195 05-21-2005 MEM
}

void AddGdtTip ( Widget widget, const char* tip ) // 112722
{
    if(widget == NULL || fhelp == NULL) {
        return;
    }
    fhelp->add_diagram_help ( widget, tip, FH_POPUP );
}

void initalize_gcm ( Display *dpy, Window wid, const char *  )  // generic gcm initialization
{
    TR_DEBUG0( OPERATOR_TOOL,BIT_2,0, "Enter initalize_gcm()");
    if ( wid == 0 ) return;
    if ( gcm != NULL ) return;
    WindowID = wid;
    DisplayP = dpy;

    TR_DEBUG2( OPERATOR_TOOL,BIT_2,0,"gdt initalize_gcm() DisplayP =0x%X, WindowID = 0x%X ",WindowID, DisplayP );

    if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
    if ( gcm )
    {
        gcm->set_display(dpy);
        gcm->set_screen ( DefaultScreen( gcm->get_display() ));
        gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
        gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() ));
        if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
        else  gcm->mono_init();
        gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "mainFont", program_name );
        gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_name);

        gcm->init_color( 2, gcm->get_display(), gcm->get_cmap(),
                         "tan", "GraphicsColor1", program_name, GCM_WHITE);
        gcm->init_color( 3, gcm->get_display(), gcm->get_cmap(),
                         "yellow", "GraphicsColor2", program_name, GCM_WHITE);
        gcm->init_color( 4, gcm->get_display(), gcm->get_cmap(),
                         "red", "GraphicsColor3", program_name, GCM_BLACK );
        gcm->init_color( 5, gcm->get_display(), gcm->get_cmap(),
                         "green", "GraphicsColor4", program_name, GCM_BLACK );
        gcm->init_color( 6, gcm->get_display(), gcm->get_cmap(),
                         "#1E90FF", "GraphicsColor5", program_name, GCM_BLACK );

	gcm->init_color(7, gcm->get_display(), gcm->get_cmap(), // read only gray
			"#B6AEA6", "readOnlyColor", program_name, GCM_WHITE );
	gcm->init_color( 8, gcm->get_display(), gcm->get_cmap(), // un-uniform color
			 "firebrick", "NonUniformColor", program_name, GCM_WHITE );
	gcm->init_color( 9, gcm->get_display(), gcm->get_cmap(),// un-applied color
			 "palegoldenrod", "UnappliedColor", program_name, GCM_WHITE );
	gcm->init_color( 10, gcm->get_display(), gcm->get_cmap(), // input error color
			 "magenta", "InputErrorColor", program_name, GCM_WHITE );
	gcm->init_color( 11, gcm->get_display(), gcm->get_cmap(),// is in stored state
			 "navyblue", "ReferenceColor", program_name, GCM_BLACK );
	gcm->init_color( 12, gcm->get_display(), gcm->get_cmap(), // is in stored state
			 "dodgerblue", "SelectColor", program_name, GCM_WHITE);

	// 148063 2014-01-29 MEM Fixed colors for the Site Control.
	gcm->init_color( 13, gcm->get_display(), gcm->get_cmap(),
			 "#C8C8C8", "DeslectedSiteColor", program_name, GCM_WHITE );
	gcm->init_color( 14, gcm->get_display(), gcm->get_cmap(),
			 "white", "NotActiveSiteColor", program_name, GCM_WHITE );
	gcm->init_color( 15, gcm->get_display(), gcm->get_cmap(),
			 "#67A99C", "ViewableSiteColor", program_name, GCM_WHITE);
	gcm->init_color( 16, gcm->get_display(), gcm->get_cmap(),
			"dodgerblue", "SiteBorderColor", program_name, GCM_WHITE);
	// yellow homogeneous color from TestTool
	gcm->init_color( 17, gcm->get_display(), gcm->get_cmap(),
			"#F1EB7B", "SomeViewableColor", program_name, GCM_WHITE);

	// this isn' exactly the spreadsheet grid since we needed just a bit darker to
	// see the grid better against the teal color of the Viewable color
	gcm->init_color( 18, gcm->get_display(), gcm->get_cmap(),
			"gray50", "GridColor", program_name, GCM_WHITE);


	gcm->init_gc ( -1, wid, GCM_FONT_0, 0 );   // init all GCs
        gcm->scan_Xdefaults ( program_name );
        gcm->change_font_in_gc ( GCM_FONT_0, GCM_0 );
        gcm->change_font_in_gc ( GCM_FONT_0, GCM_1 );
        gcm->change_font_in_gc ( GCM_FONT_0, GCM_2 );
        gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
        gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
        gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
        gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
        gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );

	evm_color1 = gcm->get_color (2);
	evm_color2 = gcm->get_color (3);
	evm_color3 = gcm->get_color (4);
	evm_color4 = gcm->get_color (5);
	evm_color5 = gcm->get_color (6);
	evm_color_ro = gcm->get_color (7);   // read only gray
	evm_color_uni = gcm->get_color (8);  // un-uniform color
	evm_color_app = gcm->get_color (9);  // un-applied color
	evm_color_err = gcm->get_color (10);  // err color
	evm_color_sts = gcm->get_color (11); // "forestgreen" ); // store state color
	evm_color_select = gcm->get_color (12);

	evm_color_dsel = gcm->get_color (13); // deselected site color
	evm_color_unlod = gcm->get_color (14); // unloaded site color
	evm_color_alien = gcm->get_color (15); // alien instrument color
        evm_color_active = gcm->get_color (16); // active site color
    }
    TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: End initalize_gcm()");
}

/* ******************************************************************** */
/*                             ev_usage                                 */
/* ******************************************************************** */
void ev_usage()
{
    fprintf (stderr,"usage:graphicalDebugTool [-options]\n");
}

void load_object( BaseSymbol *basesymbol_ptr )
{
  SharedMemory::lock shmLock;
  TR_DEBUG1( OPERATOR_TOOL,BIT_2,0,"gdt: Enter load_object(0x%X)", basesymbol_ptr );

  BaseSymbol *current_obj = context_holder->get_old_object(); // 3-31-95 VG
  TR_DEBUG3( OPERATOR_TOOL,BIT_2,0,
	     "load_object  context_holder = %x, old_obj =%x, basesymbol_ptr =%x",
	     context_holder, current_obj,basesymbol_ptr  );
  if ( current_obj )
    {
      if ( current_obj->AmIRegistered() )
	current_obj->UnRegister (); // unregister object
    }

  if (basesymbol_ptr == NULL)
    { // no context, clear everything
      current_obj = NULL;
      if (gdt_instrument) gdt_instrument->set_gdt( (EVO_GDT*)NULL );

      Widget widget = NULL;
      evm_shadow_bar *currentTB = Toolbarx->get_toolbar(TB_GDT_TOOL);
      if ( currentTB )
 	{
 	  widget = currentTB->get_widget(TOOL_GDTTXT); // gdt name widget
 	  if(widget)
 	    XmTextSetString ( widget, ( char*)"" );
 	}
//       currentTB = Toolbarx->get_toolbar(TB_SETUP);
//       if ( currentTB )
// 	{
// 	  widget = currentTB->get_widget(SETUP_PINTXT); // pingroup name widget
// 	  if(widget)
// 	    XmTextSetString ( widget, "" );
// 	}
      currentTB = Toolbarx->get_toolbar(TB_STANDARD ); // 111933
      if ( currentTB )
	{
	  widget = currentTB->get_widget(STD_ASITE ); // pin name widget
	  if(widget)
	    XmToggleButtonSetState ( widget, False, False );
	}
      UpdateToolbars();
    }
  else
    { // new context
      Widget widget = NULL;
      evm_shadow_bar *currentTB = NULL;
      EVO_GDT *c3 = ( EVO_GDT *) basesymbol_ptr;
      gdt_instrument->set_gdt( c3 );
      if ( c3 )
	{
	  if ( c3->GetFreeze() == 1 )
	    {
	      gdt_instrument->set_frozen(true); // do this
	      if ( !gdt_instrument->unfreeze_attampt() )  // and try to thaw it too.
		UpdateStatus ( FROZEN_LOADING );
	    }

 	  currentTB = Toolbarx->get_toolbar(TB_GDT_TOOL);
 	  if ( currentTB )
 	    {
	      widget = currentTB->get_widget(TOOL_GDTTXT); // gdt name widget
	      if(widget)
            XmTextSetString ( widget, (char*)(c3->GetName()? c3->GetName():"") );
 	    }
// 	  currentTB = Toolbarx->get_toolbar(TB_SETUP);
// 	  if ( currentTB )
// 	    {
// 	      widget = currentTB->get_widget(SETUP_PINTXT); // pingroup name widget
// 	      if(widget)
// 		XmTextSetString ( widget, (char*)( gdt_instrument->get_pingroup()
// 						   ? gdt_instrument->get_pingroup():"") );
// 	      widget = currentTB->get_widget(SETUP_GDTTXT); // instrument name widget
// 	      if(widget)
// 		XmTextSetString ( widget, (char*)( gdt_instrument->get_instruments()
// 						   ? gdt_instrument->get_instruments ():"") );
// 	    }
	  currentTB = Toolbarx->get_toolbar(TB_STANDARD ); // 111933
	  if ( currentTB )
	    {
	      widget = currentTB->get_widget(STD_ASITE); // pin name widget
	      if(widget)
		XmToggleButtonSetState ( widget, c3->GetSiteOverlay(), False );
	    }
	  UpdateToolbars();

	  // need Gdt to get system Gdt names, so rebuild now.
	  createInstrBox (main_window, c3); // 111559

	  c3->Register(); // let the tool get object updates...
	}
    }
}

void got_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
    char *string = NULL;
    XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
    establish_context ( string );
    //    set_message_text ( objNameText, string );
    if (idashboard)
      idashboard->SetMessage ( "Loaded object" );  // 8-4-93 VG
    XtFree ( string );
}

void establish_context ( char *new_name )
{
  TR_DEBUG1( OPERATOR_TOOL,BIT_2,0,"gdt establish_context (%s)", EV_NS(new_name)  );
  SharedMemory::lock shmLock;
  EVO_GDT *xcon = NULL;

  if ( xcon = (EVO_GDT*) TR_FindSymbol ( new_name, EV_GDT ) )
      context_holder->object_change_tool_own ( (BaseSymbol *)xcon );
  else
  {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      xcon = new(BASE_SHMINFO) EVO_GDT ( new_name );
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we want the flow tool
                                                          // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly
      context_holder->object_change_tool_own ( (BaseSymbol *)xcon );
  }
}

#define TIME_OUT 1.0  // num seconds
#define XEVENT_CLIENT_DATA(x) ((window_notify_data_field *)&((x)->xclient.data))

// predicate returns true if the xevent in arg matches the xevent in event
extern "C" Bool predicate( Display * , XEvent *event, XPointer arg)
{
    Bool matches = False;
    if (arg && event)
    {
        XEvent *event_to_match = (XEvent*)arg;
        if (event->type == ClientMessage)
        {
           // Although  window_notify_data_field was originally defined to overlay onto the XEvent data area,
           // it turns out that GdkEventClient's have the same data area. So this works as is

            int16 message1 = XEVENT_CLIENT_DATA(event)->param1;
            int16 message2 = XEVENT_CLIENT_DATA(event)->param2;
            int16 message3 = XEVENT_CLIENT_DATA(event)->param3;
            int16 message4 = XEVENT_CLIENT_DATA(event)->param4;

            BaseSharedObjectPtr obj_ptr = XEVENT_CLIENT_DATA(event)->object_ptr;
            BaseSymbol *objPtr = (BaseSymbol *)obj_ptr.dref();  // 131474

            int16 message_to_match1 = XEVENT_CLIENT_DATA(event_to_match)->param1;
            int16 message_to_match2 = XEVENT_CLIENT_DATA(event_to_match)->param2;
            int16 message_to_match3 = XEVENT_CLIENT_DATA(event_to_match)->param3;
            int16 message_to_match4 = XEVENT_CLIENT_DATA(event_to_match)->param4;

            BaseSharedObjectPtr match_obj_ptr = XEVENT_CLIENT_DATA(event_to_match)->object_ptr;
            BaseSymbol *matchPtr = (BaseSymbol *)match_obj_ptr.dref(); // 131474

             // 131474 so if this is the same object getting the message -- exclude new and deletes from this
            if(objPtr == matchPtr &&
               !(message1 == EV_TEST_PROG && (message2 == EV_OBJECT_NEW  ||  message2 == EV_OBJECT_DEL)))
            {
              matches = ((message_to_match1 == message1) && (message_to_match2 == message2) &&
                          (message_to_match3 == message3) && (message_to_match4 == message4) );
#if 0
              if (matches)
              {
                wxString spam = wxString::Format(wxT("Predicate ptr1(%d) %s ptr2(%d)"),
                                               (int)objPtr, matches?"matches" : "doesn't match", (int)matchPtr);
                wxLogMessage(spam);
              }
#endif
            }
            // we only want 1 queue event or global event -- 1 will do the same as many
            else if((message1 == EV_QUEUED_EVENTS && message_to_match1 == EV_QUEUED_EVENTS)
                    || (message1 == EV_GLOBAL_REFRESH && message_to_match1 == EV_GLOBAL_REFRESH))
            {
              matches = True;
#if 0
              wxString spam = wxString::Format(wxT("Predicate message(%d)"), message1);
              wxLogMessage(spam);
#endif
            }

        }
    }
    return matches;
}


void client_message_handler( Widget, XtPointer, XEvent *event ) // 1-17-95 VG
{
    char buffer [132];
    char buff [1024];

    if ( event->type != ClientMessage )
   {
      TR_DEBUG0( FLOW_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
   }
    else
   {
       int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
       int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
       int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
       int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
       int16 message5 = ((window_notify_data_field *)&event->xclient.data)->param5;

       // 144015 MEM added this to reduce the number of duplicate messages

       // set a timer for how long we're going to look
       time_t start_time, current_time;
       start_time = current_time = time(NULL);

       // get the starting queue length
       int queue_len = QLength( DisplayP );
       int starting_queue_length = queue_len;

       // while there is something in the queue, and we haven't gone past the original queue
       // length, and we haven't expired the time out, and we're still pulling things out
       // then keep looking for matches
       while ( queue_len > 0 && starting_queue_length > 0
               && difftime(current_time, start_time) < TIME_OUT)
       {
           XEvent next_event;

           // XCheckIfEvent return true if we had a match in the queue -- false otherwise
           if (XCheckIfEvent( DisplayP, &next_event, (*::predicate), (XPointer)event))
           {
               starting_queue_length--; // remove one for the one we just pulled out
           }
           else
           {
               break; // there are no more matches so get on with it.
           }
           queue_len = QLength( DisplayP );
           current_time = time(NULL);
       }

#if 0


       int queue_len = QLength(DisplayP);
       for ( int ii=0; ii < queue_len; ii++)
	 {
	   XEvent next_match_event;
	   XPeekEvent ( DisplayP, &next_match_event );
	   int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
	   int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
	   int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
	   int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
	   if ((next_msg1 == message1) && (next_msg2 == message2) &&
	       (next_msg3 == message3) && (next_msg4 == message4) )
	     {
	       // if event is exactly the same as previous one, remove it
	       XNextEvent (gcm->get_display(), &next_match_event);
	     }
	 }
#endif


       sprintf ( buffer, "ClientMessage %s (0x%X, %d), (%d `%s`), %d, %d, serial 0x%lX pid %d iam %d",
                 EV_NS(EV_Name_ev_action(message1)), message1, message1,
		 message2, EV_NS(EV_Name_TP_State ((EV_TESTPROGSTATE) message2)),
		 message3,
		 message4,
		 event->xany.serial,
		 message5 ,
		 getpid() );	// 32_to_64_porting

       TR_DEBUG2( FLOW_TOOL, BIT_25, 0, "graphicalDebugTool %s, toolfrozen=%d", buffer, gdt_instrument->get_frozen()  );

      switch ( message1 )
       {

		// 148063 2014-01-29 MEM  added EV_SELECTED_SITE_CHANGE for the site control
	  case EV_SELECTED_SITE_CHANGE : // 148063
	  case EV_DISPLAY_SITE_CHANGE : // multisite work
	    // this message is sent from the adapterboard when there
	    // is an adapterboard change or there are changes to the
	    // active or loaded sites.
           {
			 // 148063 MEM 2014-02-13 can't do this in the code that sends the change of sites because we don't detect
			 // there is no change of sites. If there is no change of sites, then the client
			 // message is not sent and we don't reset the cursors.
			 watch_cursor(); // putting this here to speed up its change - if we have a lot of
							 // sites, it can take a bit before we get the client message
			 SiteBarx->ShowWatchCursor();
	     if ( gdt_instrument )
	       {
		   cSheet * sheet = gdt_instrument->get_sheet_view();
		   if (sheet)
		   {
			 sheet->SheetBusy(true);
		   }

		 SharedMemory::lock shmLock;        // get semaphore

		 if (gdt_instrument->get_gdt())  // watch for site changes
		   gdt_instrument->get_gdt()->CheckSiteCapabilities();
	       }

	     ///viewable if(enVision_site_locked()) break;	// ignore if we're locked
	     update_site_toolbar();

	     if ( gdt_instrument )
	       {


	  SharedMemory::lock shmLock;        // get semaphore

	  int loaded = gdt_instrument->load_instrument();
		 if (loaded)
		   {
		     // sprintf ( buff, "Viewing pingroup %s, site %d, %s",
		     //   gdt_instrument->get_pingroup()?gdt_instrument->get_pingroup(): "",
		     //   gdt_instrument->get_site_view(),
		     //   gdt_instrument->get_instruments() ? gdt_instrument->get_instruments ():"" );
		   }
		 else
		   {
		     sprintf ( buff, "Could not load site %d",
			       gdt_instrument->get_site_view() );
		     UpdateStatus (buff);
		   }

		   // 148063 MEM 2014-02-13 return the cursors to normal
		   cSheet * sheet = gdt_instrument->get_sheet_view();
		   if (sheet)
		   {
			 sheet->SheetBusy(false);
		   }

 	       }
	     ///viewable ChangeSiteID( EV_CURTP->GetDisplayableSite() );

		    // 148063 MEM 2014-02-13 return the cursors to normal
		    reset_tool_cursor();
		    SiteBarx->ResetCursor();
           }
           break;
	 case EV_QUEUED_EVENTS: // 7-13-92 VG
	   // this is sent from expressions that change
           break;

         case EV_GDT :
	   // the message2 should be EV_INTERTOOL (86?)... and message3 is the
	   //  actual command, which is defined in EVO_GDT.cxx as :
	   // TOOL_DIAGRAM_CHANGE     66
	   // TOOL_PINGROUP_CHANGE    67
	   // TOOL_INSTRUMENTS_CHANGE 68
	   // TOOL_EXECUTE_CHANGE     69
	   // TOOL_FREEZE_CHANGE      70

	   TR_DEBUG1( FLOW_TOOL, BIT_25, 0, "graphicalDebugTool EV_GDT message3 = %d", message3 );
	   if (gdt_instrument)
	     {
	       if ( message3 == 66 )    // TOOL_DIAGRAM_CHANGE
		 {
		   // check current diagram setting _vs_ the one in the gdt
		   if ( message5 != getpid() ) // i didnt sent this, continue
		     {
		       gdt_instrument->load_instrument();
		     }
		 }
	       else if ( message3 == 67      // TOOL_PINGROUP_CHANGE
			|| message3 == 68 )  // TOOL_INSTRUMENTS_CHANGE
		 {
		   if ( message5 != getpid() ) // i didnt sent this, continue
		     {
			 // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
			 gdt_instrument->load_instrument();

		       Widget widget = NULL;
		       //evm_shadow_bar *currentTB = NULL;

		       /*currentTB =*/ Toolbarx->get_toolbar(TB_SETUP);
// 		       if ( currentTB )
// 			 {
// 			   widget = currentTB->get_widget(SETUP_PINTXT); // pingroup name widget
// 			   if(widget)
// 			     XmTextSetString ( widget, (char*)( gdt_instrument->get_pingroup()
// 								? gdt_instrument->get_pingroup():"") );
// 			   widget = currentTB->get_widget(SETUP_GDTTXT); // instrument name widget
// 			   if(widget)
// 			     XmTextSetString ( widget, (char*)( gdt_instrument->get_instruments()
// 								? gdt_instrument->get_instruments ():"") );
// 			 }
		     }
		 }
	       else if (message3 == 69 ) // TOOL_EXECUTE_CHANGE (apply?)
		 {
		   if ( message5 != getpid() ) // i didnt sent this, do something
		     {
		       gdt_instrument->update_gdt_display(False);  // 10-16-06 VG
		     }
		 }
	       else if (message3 == 70 ) // TOOL_FREEZE_CHANGE  123169
		 {
		   if ( gdt_instrument->unfreeze_attampt() )
		     {
		       {
			 SharedMemory::lock shmLock;        // get semaphore
			 if (gdt_instrument->get_gdt())  // watch for site changes
			   gdt_instrument->get_gdt()->CheckSiteCapabilities();
			 update_site_toolbar();          // fix site display if need be
		       }
 		       do_decoupled_load_instrument();  // reload EVERYTHING
		       UpdateStatus ( READY_LOADING );  // give them the good news.
 		     }
		 }
	     }
	   break;

       case EV_CHANGE_USER_MODE:
	   // EV_CHANGE_USER_MODE messages are sent from the GDT execution
	   // processing. It happens in EVO_GDT::Execute__vtl () the end of
	   // a GDT_EXEC_DO_OPERATION, at the end of a general execution
	   // after GDT_EXEC_POST (execlib). And in EVO_GDT::Execute() at
	   // the same situations (evlib).
	   // The standard args sent are :
	   //  1. EV_CHANGE_USER_MODE,   2. get_execute_command(),
	   //  3. get_execute_arg(),     4. get_execute_gdt()

	   TR_DEBUG3( FLOW_TOOL, BIT_25, 0, "graphicalDebugTool EV_CHANGE_USER_MODE message %d,%d toolfrozen=%d",
		      message5, getpid(), gdt_instrument->get_frozen() );

	   if (gdt_instrument && ( message5 != getpid()) )
	    gdt_instrument->update_gdt_display(False);  // 10-16-06 VG

	   {
  	     if ( gdt_instrument->get_frozen() ) // tool is frozen
	       {
		 if ( !gdt_instrument->unfreeze_attampt() ) // thaw it
		   {
		     do_decoupled_load_instrument();  // reload EVERYTHING
		     UpdateStatus ( READY_LOADING );  // give them the good news.
 		   }
	       }
	   }
	   break;

       case EV_TEST_PROG:  // update break/trace buttons
	 // these are messages from the test program
	 {
	   TR_DEBUG10( FLOW_TOOL, BIT_25, 0,
	   "graphicalDebugTool EV_TEST_PROG message2=%d (0x%X %s|%s), message3=%d (0x%X %s), message4=%d (0x%X), toolfrozen = %d",
		       message2,message2,
		       EV_NS(EV_Name_TP_State((EV_TESTPROGSTATE)message2)), evTpNotifyStr ((EV_TP_NOTIFY_TY)message2),
		       message3,message3, EV_NS(EV_Name_TP_State((EV_TESTPROGSTATE)message3)),
		       message4,message4,
		       gdt_instrument->get_frozen());
 	     switch(message2)
	       {
	       case EV_TP_NT_RESET :
		 sprintf ( buff, "The test program was reset." );
		 UpdateStatus (buff);
		 if (gdt_instrument)
		   {
          if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
              display_close_dialog();
          else
          {
              SharedMemory::lock shmLock; // get semaphore
              if (gdt_instrument->get_gdt()) // watch for site changes
                  gdt_instrument->get_gdt()->CheckSiteCapabilities();
              // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
              gdt_instrument->sync_active_sites(); // and cache current active sites
              gdt_instrument->do_refresh();
          }

		   }
		 break;
	       case EV_END_OF_TEST :
		 sprintf ( buff, "The test program has completed." );
		 UpdateStatus (buff);
		 if (gdt_instrument)
		   {
          if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
              display_close_dialog();
          else
          {
              SharedMemory::lock shmLock; // get semaphore
              if (gdt_instrument->get_gdt()) // watch for site changes
                  gdt_instrument->get_gdt()->CheckSiteCapabilities();
              // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
              gdt_instrument->sync_active_sites(); // and cache current active sites
              gdt_instrument->do_refresh(); // get information from gdts
          }

		   }
		 break;
     case EV_TP_NT_STARTLIBCOMPILE: // compile has completed
      {
        EV_TESTPROGSTATE state = EV_CURTP->GetState();
        if( state == EV_TP_LIBCOMPILING) // 129380 MEM added EV_TP_LIBCOMPILING
        {
          UpdateStatus( "please wait, compiling in progress..." );  // 2010-06-21 MEM
          if (ApplyButton) XtVaSetValues(ApplyButton, XmNsensitive, False, NULL);
        }
      }
       break;
     case EV_TP_NT_ENDLIBCOMPILE: // compile has completed
       {
          UpdateStatus ("");
          if (ApplyButton) XtVaSetValues(ApplyButton, XmNsensitive, True, NULL);
          if (gdt_instrument)
            {
              SharedMemory::lock shmLock; // get semaphore
              if (gdt_instrument->get_gdt()) // watch for site changes
                gdt_instrument->get_gdt()->CheckSiteCapabilities();
			  // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
			  gdt_instrument->sync_active_sites(); // and cache current active sites
              gdt_instrument->do_refresh(); // get information from gdts
            }
       }
        break;

	       case EV_TP_NT_BREAK :
		 {
		   SharedMemory::lock shmLock; // get semaphore
		   sprintf ( buff, "At breakpoint %d", EV_CURTP->GetBreakId() );
		   UpdateStatus (buff);
		   if (gdt_instrument)
		     {
 		       if (gdt_instrument->get_gdt()) // watch for site changes
			 gdt_instrument->get_gdt()->CheckSiteCapabilities();
			   // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
			   gdt_instrument->sync_active_sites(); // and cache current active sites
		       gdt_instrument->do_refresh(); // get information from gdts
		     }
		 }
		 break;
	       case EV_TP_NT_LOADBOARD : // 123169 check for freeze
	       {
		 SharedMemory::lock shmLock; // get semaphore
		 if (gdt_instrument->get_gdt()) // watch for site changes
		   {
		     TR_DEBUG2( FLOW_TOOL, BIT_25, 0, "CMH EV_TEST_PROG+EV_TP_NT_LOADBOARD, toolfrozen=%d, objfrozen=%s",
			       gdt_instrument->get_frozen(),
			       gdt_instrument->get_gdt()->GetFreeze() == 1 ? "true":"false" );

		     if ( gdt_instrument->get_gdt()->GetFreeze() == 1 )
		       {
			 gdt_instrument->set_frozen(true);
		         gdt_instrument->update_gdt_display(False); // kick it to see graying
		       }
		     else // object is not frozen
		       {
			 if ( gdt_instrument->get_frozen() ) //but the tool is frozen
			   if ( !gdt_instrument->unfreeze_attampt() ) // thaw
			     {
			       int loaded = gdt_instrument->load_instrument();
			       if (!loaded)
				 {
				   sprintf ( buff, "Could not load site %d ", gdt_instrument->get_site_view() );
				   UpdateStatus (buff);
				 }
			     }
		       }
		   }
	       }
	       break;
	       case 16 :// aka Translating Patterns // 111928 GDT is not refreshing
		 if (message3 == EV_TP_CADENCE_BREAK)
		   {
		     SharedMemory::lock shmLock; // get semaphore
		     sprintf ( buff, "Program Step" );
		     UpdateStatus (buff);
		     if (gdt_instrument)
		       {
			 if (gdt_instrument->get_gdt()) // watch for site changes
			   gdt_instrument->get_gdt()->CheckSiteCapabilities();
			 // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
			 gdt_instrument->sync_active_sites(); // and cache current active sites
			 gdt_instrument->do_refresh(); // get information from gdts
		       }
		   }
		 break;
	       default :
		 {
		   TR_DEBUG2( FLOW_TOOL, BIT_25, 0,
			      "graphicalDebugTool EV_TEST_PROG message2 (%d 0x%X) unhandled",
			      message2,message2 );
		 }
		 break;
	       }
	   }
	   break;
         case EV_CURSOR_CHANGE:
           reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
           break;
         case EV_GLOBAL_REFRESH:
	   // this message is usally sent from the test program object
	   // to indicate some significant event occured, and tools should
	   // do what they must to refresh their contents.

          if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
              display_close_dialog();
          else
          {
              TR_DEBUG1( FLOW_TOOL, BIT_25, 0, "CMH EV_GLOBAL_REFRESH toolfrozen=%d",
                    gdt_instrument->get_frozen() );
              if ( gdt_instrument->get_frozen() ) // tool is frozen
              {
                  if ( !gdt_instrument->unfreeze_attampt() ) // thaw it
                  {
                      SharedMemory::lock shmLock; // get semaphore
                      int loaded = gdt_instrument->load_instrument();
                      if (!loaded)
                      {
                          sprintf ( buff, "Could not load site %d ", gdt_instrument->get_site_view() );
                          UpdateStatus (buff);
                      }
                      else
                          UpdateStatus ( READY_LOADING );  // give them the good news.
                  }
              }
          }

           reset_tool_cursor();
           break;
         case EV_CHANGE:
           break;
         case EV_TP_DELETE:  // SHUTDOWN TOOL
         case EV_QUIT:
	   TR_DEBUG0( FLOW_TOOL, BIT_25, 0, "graphicalDebugTool EV_TP_DELETE or EV_QUIT message" );
	   if (gdt_instrument)
	     gdt_instrument->set_gdt ((EVO_GDT*)NULL); // stop talking!

           tool_sig_handler(0);
           break;
         case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	   break;
         default:
           TR_DEBUG2( FLOW_TOOL, BIT_1, 0,
                      "client message %d (%X) not handled", message1, message1 );
           break;
       }
   }
}


static XtIntervalId HackTimerdb = 0;
static int hack_counter = 0;

void HackUpdate(XtPointer, XtIntervalId *)
{
  char buff[80];
  if ( gdt_instrument == NULL)
    {
      return;
    }

  evm_shadow_bar *currentTB = Toolbarx->get_toolbar(TB_GDT_TOOL);
  if ( currentTB )
    {
      Widget widget = currentTB->get_widget(3);
      if(widget)
	{
	  if ( XmToggleButtonGetState(widget) )
	    {
 	      HackTimerdb = XtAppAddTimeOut( XtWidgetToApplicationContext(main_window),
					     1000,
					     (XtTimerCallbackProc)HackUpdate,
					     NULL);
	      if (gdt_instrument)
		{
		  gdt_instrument->do_refresh();

		  if ( hack_counter % 2 ) sprintf ( buff, "Hack update.." );
 		  else if ( hack_counter % 3 ) sprintf ( buff, "Hack update..." );
		  else sprintf ( buff, "Hack update." );
		  UpdateStatus (buff);
		}
	      hack_counter ++;
	    }
	  else
	    {
	      if ( HackTimerdb>0 )
		XtRemoveTimeOut(HackTimerdb);
	      sprintf ( buff, "Hack update is off" );
	      UpdateStatus (buff);
	    }
 	}
    }
}

// 126603 unsion vs envision mode switching

void update_session_state( EVX_SESSION_TYPE sessiontype )
{
  switch ( sessiontype )
    {
    case EVX_NO_SESSION_TYPE: // we'll assume this will set the tool back
                              // to the default settings, which is legacy right now.
      break;
    case EVX_UNISON_SESSION_TYPE : // switch to unison mode
      {
	XtSetSensitive( referenceButton, true);
	XtSetSensitive( syntaxButton, true);
	XtSetSensitive( currentPanelButton, true);
	XtSetSensitive( currentChannelButton, true);
	XtSetSensitive( wholeButton, true);
	XtSetSensitive( scurrentPanelButton, true);
	XtSetSensitive( scurrentChannelButton, true);
	XtSetSensitive( swholeButton, true);
//	XtManageChild (referenceButton);
//	XtManageChild (syntaxButton);
//	XtManageChild (saveSyntaxButton);
	XtManageChild (showROColumnsButton);
      }
      break;
    default :
      break;
    }
}
