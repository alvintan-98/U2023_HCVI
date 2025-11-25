////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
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
// *****************************************************************************
//
//  Module: enVisionInit.cxx
//
//  Created:
//
//  Purpose:  Initializes enVision specific UI objects after BX gets done.
//
//  History:  Rev   Date     Intls  Comments
//            ---   ------   -----  --------------------------------------------
//            R5.6  06/25/96 DHJ    LTXtr06412:  Display RevisionData and
//                                  remove TARGET_NAME in help revision.
//            R10.4 2/10/2000 EH     Ando adds scope frame
//
// *****************************************************************************
#include <mtplib/mtp_client.hxx>
#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#include "include/evm_messagebox.hxx"
#include "include/common_code.hxx"
#include "4gl_tools/wf_capture_motif/wfdlog_matrix.hxx"
#endif
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_fast_help.hxx> // 100195 05-23-2005 MEM

#include "encryption/EncryptionInterface.h"

#ifdef PURIFY_PURECOV
#include "purecov.h"
#endif /* PURIFY_PURECOV */

#define LOAD_TAG "-load"

const char for_line[2] = { 2, 3 }; // forward referenced lines
const char time_line[2] = { 1, 2 }; // forward referenced lines
char *load_file = NULL; // for auto-load of profiler data 6-17-02 VG
// 100195 05-20-2005 MEM
fast_help * fhelp = NULL;

Gcm *gcm = NULL;
time_share_base *global_tsb = NULL; // thing that enables split panes 10-22-02 VG
// capture_frame *waveFrame = NULL;
SetupLocalPage *capLocalEditor = NULL;
SetupGlobalPage *capGlobalEditor = NULL;
Pixmap ltx_map = None;
Widget version_dialog = NULL;
Widget xdef_dialog = NULL;
evm_noname *capture_holder = NULL;
evm_noname *datalog_holder = NULL;
evm_noname *current_holder = NULL; /// this will be our focus point for the active object.
evm_dashboard *idashboard = NULL; // 86643
EV_DialogContext *idialogcontext = NULL; // 86643
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG

EV_Comm *parent_comm = NULL;
EV_Comm *wft_comm = NULL;
EV_Comm *wfc_comm = NULL;
EV_Comm *expr_comm = NULL;
EV_Comm *dt_comm = NULL;
EV_Comm *spec_comm = NULL;
EV_Comm *pat_comm = NULL;  // 4-12-94 VG
EV_Comm *dl1_comm = NULL;  // 9-29-94 VG
EV_Comm *dl2_comm = NULL;  // 9-29-94 VG
EV_Comm *testtool_comm = NULL;
EV_Comm *pst_comm = NULL;  // 115542 03-21-2008 AE
pm_cache *pmcache = NULL;
UndoList SharedUndoList;
evm_toolbar *Toolbarx = NULL; // digital tool's toolbar
pm_cache *Tb_icons    = NULL; // tool bar icons...
Widget BackButton     = NULL;
Widget ForwardButton  = NULL;
Widget ActiveObject   = NULL;
Widget ValueMenu      = NULL;
Widget UndoButton     = NULL;
Widget RedoButton     = NULL;
Widget TimeReportText = NULL;
Widget suStartText= NULL;   //setup vars 10-21-02 VG
Widget suStopText= NULL;
Widget closeDialog = NULL; // 138994 ask cut dialog

Pixel ro_pixel = 0; // for spreadsheet 9-18-02 VG
static int one_time_only = False;
Cursor paneHc = None;

char_list_xt *dlcomp_errors = NULL; // 9-29-94 VG
EV_Comm *comm_array[100]; // 11-3-93 VG for better handling of comm cleanups
int reh_mode = False; // 4-16-94 VG
int slope_value = 3;  // 4-20-94 VG
int slope_mode = False;  // 4-20-94 VG
int registered_tp = 0; //LTXtr07042, 8-22-96 VG
int evnt_name = False, evnt_desc = False, evnt_file = False, evnt_line = False; // 1-13-97 VG
int evnt_period = True, evnt_frame = True; // 10-17-02 VG
extern int completion_value; // 9-14-94 VG

void ev_reset_X11_error_handlers(); // in $ms/4gl/primitives/ev_x_errors.cxx
Pixmap install_label_pixmap ( char *file_name, Widget label );  // ev_motif_common.cxx
void client_message_handler( Widget widget, XtPointer client_data, XEvent *event );
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,  // 1-13-94 VG
     const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void load_capture ( BaseSymbol *basesymbol_ptr ); // 2-28-94 VG in capture_support.cxx
void load_datalog ( BaseSymbol *basesymbol_ptr ); // 2-28-94 VG in datalog_support.cxx
void set_transition_slope ( int value );  // 4-14-94 VG
const char* ev_GetLibraryRevision(); // not in any header files  4-23-94 VG
void do_wfdatalog_filtering ( EVW_WFDataLog *wfdatalog, evW_sort_preferences sort_mode ); // in datalog_support.cxx
void ok_pinattrib(Widget, XtPointer client, XtPointer call ); // in callbacks.cxx 6-9-94 VG
extern void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void seek_position ( int, int, EVW_WFCStreamType );  // 9-29-94 VG
extern Boolean enVision_site_locked();
void cache_in ( char *filename );  // load a wfdatalog cache
void SetSensitive(Widget w, Boolean bSet);


void UpdateStatus(const char *msg);
void SetUpToolbars();
void DestroyToolbars();// 08-26-2004 91722 MEM
void fix_menu_toolbars ( int which_editor );
void delete_anon_capture(); // val_SUSTAINING_79759
void delete_anon_datalog(); // val_SUSTAINING_79759
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
void exit_tool_really_func();


void show_setup_editor ( Widget, XtPointer, XtPointer )
{
  XtUnmanageChild (datalogForm);
  XtManageChild(setupForm);
  current_holder = capture_holder; /// this will be our focus point for the active object.
  BaseSymbol *current_obj = capture_holder->get_object();
  if ( current_obj )
    {
      SharedMemory::lock shmLock;
      XmTextFieldSetString( ActiveObject,  (char*) (current_obj->GetName()?current_obj->GetName(): "") );
    }
  else XmTextFieldSetString( ActiveObject, (char*)"" );
  fix_menu_toolbars (0 );
}

void show_wfdatalog_editor ( Widget, XtPointer, XtPointer )
{
  XtUnmanageChild (setupForm);
  XtManageChild(datalogForm);
  current_holder = datalog_holder; /// this will be our focus point for the active object.
  BaseSymbol *current_obj = datalog_holder->get_object();
  if ( current_obj )
    {
      SharedMemory::lock shmLock;
      XmTextFieldSetString( ActiveObject, (char*) (current_obj->GetName()?current_obj->GetName(): "") );
    }
  else XmTextFieldSetString( ActiveObject, (char*)"" );
  fix_menu_toolbars (1);
  if ( one_time_only == False )
    {
      if ( Toolbarx->state_toolbar(TB_DATALOG) < EvmTOOLBAR_MAX )
    Toolbarx->max_toolbar(TB_DATALOG);
      one_time_only = True;
    }
}

void display_close_dialog()
{
    TR_DEBUG1 ( LWF_TOOL, BIT_3, 0, "display_close_dialog() closeDialog = 0x%X", closeDialog  );
    if (closeDialog == NULL)
    {
        Arg wargs[8];
        int ac = 0;

        char title[] = "Close Dialog";
        char message[] = "CaptureTool is only accessible in Remote Debug. Click \"OK\" to close.";

        // create simple strings for pop up dialog
        XmString titled = XmStringCreateSimple (title);
        XmString mess = XmStringCreateSimple (message);

        // set arguements for dialog
        XtSetArg(wargs[ac], XmNdialogTitle, titled);
        ac++;

        XtSetArg(wargs[ac], XmNmessageString, mess);
        ac++;

        // forces the tool to not be clickable
        XtSetArg(wargs[ac], XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL);
        ac++;

        // creates message dialog and returns Widet id
        closeDialog = XmCreateMessageDialog(mainWindow, (String)"close_dialog", wargs, ac);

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

void fix_menu_toolbars ( int which_editor ) // 9-24-02 VG
{
  int hasobj = False;

  if ( which_editor == 1 ) // wfdatalog editor
    {
      if ( global_tsb->get_object() != NULL ) hasobj = True; // changes some states

      SetSensitive ( newSubMenu, hasobj?False:True );
      SetSensitive ( newSetupButton, False );
      SetSensitive ( openwSubMenu, True );
      SetSensitive ( openSetupButton, True );
      SetSensitive ( openDatalogButton, True );
      SetSensitive ( renameButton, hasobj?True:False );
      SetSensitive ( cloneButton, False );
      SetSensitive ( deleteButton, hasobj?True:False );
      SetSensitive ( loadButton, True );
      SetSensitive ( saveButton, True );
      SetSensitive ( exportSubMenu, True ); //  86384 05-11-2004 MEM
      SetSensitive ( exportButton, True );  //  86384 05-11-2004 MEM
      SetSensitive ( printButton, True );
      SetSensitive ( editCutButton, False);
      SetSensitive ( editCopyButton, False);
      SetSensitive ( editPasteButton, False);
      SetSensitive ( displaySubMenu, False);
      SetSensitive ( toolbarSubMenu, True);
      SetSensitive ( pinAttrButton, True);
      SetSensitive ( headerAttrButton, True);
      SetSensitive ( eventAttrButton, True);
      SetSensitive ( viewsiteButton, True);
      SetSensitive ( formulaBarButton, False );
      SetSensitive ( statusBarButton, True );
      SetSensitive ( slopeButton, False);//AA. //True );
      SetSensitive ( logicWaveformButton, True );
      SetSensitive ( realTimeLoadButton, True );
      SetSensitive ( timePerScreenButton, True );
      SetSensitive ( zoomSinButton, hasobj?True:False );
      SetSensitive ( zoomSoutButton, hasobj?True:False );
      SetSensitive ( scrollSleftButton,hasobj? True:False );
      SetSensitive ( scrollSrightButton, hasobj?True:False );
      SetSensitive ( scrollSupButton, hasobj?True:False );
      SetSensitive ( scrollSdownButton, hasobj?True:False );
      SetSensitive ( all00Button, hasobj?True:False );
      SetSensitive ( nextFPinButton,hasobj? True:False );
      SetSensitive ( prevFPinButton, hasobj?True:False );
      SetSensitive ( nextFCycleButton, hasobj?True:False );
      SetSensitive ( prevFCycleButton, hasobj?True:False );
      SetSensitive ( splitButton, hasobj?True:False );
      SetSensitive ( unsplitButton, hasobj?True:False );

      Toolbarx->disable_bar_entry ( TB_STANDARD, 0); // new
      Toolbarx->enable_bar_entry ( TB_STANDARD, 1);  // open
      Toolbarx->enable_bar_entry ( TB_STANDARD, 2);  // print
      Toolbarx->disable_bar_entry ( TB_STANDARD, 4); // cut
      Toolbarx->disable_bar_entry ( TB_STANDARD, 5); // copy
      Toolbarx->disable_bar_entry ( TB_STANDARD, 6); // paste
      Toolbarx->enable_bar_entry ( TB_STANDARD, 11); // comments
      Toolbarx->enable_bar_entry ( TB_STANDARD, 12); // save geo
      Toolbarx->disable_bar_entry ( TB_STANDARD, 14); // zoomin
      Toolbarx->disable_bar_entry ( TB_STANDARD, 15); // zoomout

      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 1); // setup ed
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 2); // wave ed
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 4); // act obj butt
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 5); // act obj text
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 7); // display omb
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 9); // execute
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 10); // halt

      Toolbarx->enable_bar_entry ( TB_DATALOG, 0); // viewing
      Toolbarx->enable_bar_entry ( TB_DATALOG, 1); // tps text
      Toolbarx->enable_bar_entry ( TB_DATALOG, 3); // 1cyc
      Toolbarx->enable_bar_entry ( TB_DATALOG, 4); // zoom in
      Toolbarx->enable_bar_entry ( TB_DATALOG, 5); // zoom out
      Toolbarx->enable_bar_entry ( TB_DATALOG, 6); // all
      Toolbarx->enable_bar_entry ( TB_DATALOG, 7); // goto cyc
      Toolbarx->enable_bar_entry ( TB_DATALOG, 8); // info
    }
  else // setup editor
    {
      if (capGlobalEditor->get_object() != NULL ) hasobj = True; // changes some states
      SetSensitive ( newSubMenu, True );
      SetSensitive ( newSetupButton, True );
      SetSensitive ( openwSubMenu, True );
      SetSensitive ( openSetupButton, True );
      SetSensitive ( openDatalogButton, True );
      SetSensitive ( renameButton, hasobj?True:False );
      SetSensitive ( cloneButton, hasobj?True:False );
      SetSensitive ( deleteButton, hasobj?True:False );
      SetSensitive ( loadButton,True );
      SetSensitive ( saveButton, False );
      SetSensitive ( exportSubMenu, False );    //  86384 05-11-2004 MEM
      SetSensitive ( exportButton, False );     //  86384 05-11-2004 MEM
      SetSensitive ( printButton, True );
      SetSensitive ( editCutButton, hasobj?True:False );
      SetSensitive ( editCopyButton, hasobj?True:False );
      SetSensitive ( editPasteButton, hasobj?True:False );
      SetSensitive ( displaySubMenu,True );
      SetSensitive ( toolbarSubMenu,True );
      SetSensitive ( pinAttrButton,False );
      SetSensitive ( timePerScreenButton, False );
      SetSensitive ( headerAttrButton,False );
      SetSensitive ( eventAttrButton,False );
      SetSensitive ( viewsiteButton, True);
      SetSensitive ( formulaBarButton,True  );
      SetSensitive ( statusBarButton, True );
      SetSensitive ( slopeButton, False );
      SetSensitive ( logicWaveformButton, False );
      SetSensitive ( realTimeLoadButton, True );
      SetSensitive ( zoomSinButton, False );
      SetSensitive ( zoomSoutButton, False );
      SetSensitive ( scrollSleftButton, False );
      SetSensitive ( scrollSrightButton, False );
      SetSensitive ( scrollSupButton, False );
      SetSensitive ( scrollSdownButton, False );
      SetSensitive ( all00Button, False );
      SetSensitive ( nextFPinButton, False );
      SetSensitive ( prevFPinButton, False );
      SetSensitive ( nextFCycleButton, False );
      SetSensitive ( prevFCycleButton, False );
      SetSensitive ( splitButton, False );
      SetSensitive ( unsplitButton, False );

      Toolbarx->enable_bar_entry ( TB_STANDARD, 0); // new
      Toolbarx->enable_bar_entry ( TB_STANDARD, 1); // open
      Toolbarx->enable_bar_entry ( TB_STANDARD, 2); // print

      if (hasobj)
    {
      Toolbarx->enable_bar_entry ( TB_STANDARD, 4); // cut
      Toolbarx->enable_bar_entry ( TB_STANDARD, 5); // copy
      Toolbarx->enable_bar_entry ( TB_STANDARD, 6); // paste
      Toolbarx->enable_bar_entry ( TB_STANDARD, 11); // comments
    }
      else
    {
      Toolbarx->disable_bar_entry ( TB_STANDARD, 4); // cut
      Toolbarx->disable_bar_entry ( TB_STANDARD, 5); // copy
      Toolbarx->disable_bar_entry ( TB_STANDARD, 6); // paste
      Toolbarx->disable_bar_entry ( TB_STANDARD, 11); // comments
    }
      Toolbarx->enable_bar_entry ( TB_STANDARD, 12); // save geo
      Toolbarx->enable_bar_entry ( TB_STANDARD, 14); // zoomin
      Toolbarx->enable_bar_entry ( TB_STANDARD, 15); // zoomout

      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 1); // setup ed
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 2); // wave ed
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 4); // act obj butt
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 5); // act obj text
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 7); // display omb
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 9); // execute
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 10); // halt

      Toolbarx->disable_bar_entry ( TB_DATALOG, 0); // viewing
      Toolbarx->disable_bar_entry ( TB_DATALOG, 1); // tps text
      Toolbarx->disable_bar_entry ( TB_DATALOG, 3); // 1cyc
      Toolbarx->disable_bar_entry ( TB_DATALOG, 4); // zoom in
      Toolbarx->disable_bar_entry ( TB_DATALOG, 5); // zoom out
      Toolbarx->disable_bar_entry ( TB_DATALOG, 6); // all
      Toolbarx->disable_bar_entry ( TB_DATALOG, 7); // goto cyc
      Toolbarx->disable_bar_entry ( TB_DATALOG, 8); // info
    }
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

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );
}

void gen_time_per_screen( double span ) //5-27-94 VG
{
  char buffer[20];
  sprintf ( buffer, "%sS", EV_NS(feng ( span, 5 ) ));
  if (TimeReportText)
    {
    XmTextFieldSetString ( TimeReportText, buffer );
    //   XtVaSetValues ( TimeReportText, XmNwidth, 100, NULL ); // 10-21-02
    }
  else
    UpdateStatus ( "TimeReportText is NULL" );
}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( LWF_TOOL, BIT_0, 0, "captureTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( LWF_TOOL, BIT_0, 0, "capturetool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( LWF_TOOL, BIT_0, 0, "capturetool -shmptr, parent_comm = 0x%X", parent_comm );
         }
         if (strcmp (argv[arg_count], LOAD_TAG ) == 0 ) // capture name 6-17-02 VG
       {
         arg_count++;
         TR_DEBUG2 ( LWF_TOOL, BIT_0, 0, "capturetool option %s %s",
             LOAD_TAG,argv[arg_count] ? argv[arg_count] : "None" );
         if (argv[arg_count])
           {
         load_file = new char [strlen(argv[arg_count])+1];
         strcpy( load_file, argv[arg_count] );
           }
       }
      }
   }
}

void show_dialog ( Widget dialog )
{
    XtUnmanageChild ( dialog ); // bquinn fix
    XtManageChild ( dialog );
}

void set_watch_cursor()
{
   gcm->change_window_cursor( XtWindow(waveformCapture), GCM_CURSOR_0 );  // 8-6-93 VG
   XFlush( gcm->get_display() );
}

void reset_tool_cursor ()
{
   XUndefineCursor( XtDisplay(waveformCapture), XtWindow (waveformCapture) );
   XFlush( XtDisplay(waveformCapture) );
}

void dump_enVision() // 7-29-93 VG deletes enVision related objects
{
   TR_DEBUG0( LWF_TOOL, BIT_2, 0, "dump_enVision()" );
   BaseSymbol *current_obj = NULL;
   if ( datalog_holder )
   {
      SharedMemory::lock shmLock;
      current_obj = datalog_holder->get_object();
      TR_DEBUG1( LWF_TOOL, BIT_2, 0, "dump_enVision() wfdatalog = 0x%X", current_obj );
      if ( current_obj )
        if ( current_obj->AmIRegistered() )
          current_obj->UnRegister ();
   }
   if ( capture_holder )
   {
      SharedMemory::lock shmLock;
      current_obj = capture_holder->get_object();
      TR_DEBUG1( LWF_TOOL, BIT_2, 0, "dump_enVision() wfcapture = 0x%X", current_obj );
      if ( current_obj )
        if ( current_obj->AmIRegistered() )
          current_obj->UnRegister ();
   }

   //  SPR155972 8.01.2015 Lidia
   if ( parent_comm && parent_comm->get_child_wid())
       parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool

   commholder = EV_CURTP->GetCommContainer();
   if (commholder)
     {
       if ( parent_comm && wfc_comm ) {
           wfc_comm->set_parent_comm(0);
           wfc_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && wft_comm ) {
           wft_comm->set_parent_comm(0);
           wft_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && expr_comm ) {
           expr_comm->set_parent_comm(0);
           expr_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && dt_comm ) {
           dt_comm->set_parent_comm(0);
           dt_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && spec_comm ) {
           spec_comm->set_parent_comm(0);
           spec_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && pat_comm ) {
           pat_comm->set_parent_comm(0);
           pat_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && dl1_comm ) {
           dl1_comm->set_parent_comm(0);
           dl1_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && dl2_comm ) {
           dl2_comm->set_parent_comm(0);
           dl2_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       if ( parent_comm && testtool_comm ) {
           testtool_comm->set_parent_comm(0);
           testtool_comm->set_parent_wid(parent_comm->get_parent_wid());
       }
       for ( int i=0; i<100; i++ ) // 11-3-93 VG for better handling of comm cleanups
     {
       if ( comm_array[i] ) // found live comm object
         {
           comm_array[i]->set_parent_comm(0);
           comm_array[i]->set_parent_wid(parent_comm->get_parent_wid());
           comm_array[i] = NULL;          // dref it
         }
     }
       commholder->dealloc_comm(parent_comm);
       wfc_comm = NULL;
       wft_comm = NULL;
       expr_comm = NULL;
       dt_comm = NULL;
       spec_comm = NULL;
       pat_comm = NULL;
       dl1_comm = NULL;
       dl2_comm = NULL;
       testtool_comm = NULL;
       parent_comm = NULL;
     }

   if ( pmcache != NULL){delete pmcache;pmcache = NULL;}// 08-26-2004 91722 MEM
   if ( paneHc != None ) {
       XFreeCursor ( XtDisplay(mainWindow), paneHc );
       paneHc = None;
   }
   if (fhelp){delete fhelp;fhelp = NULL;} // 100195 5-21-2005 MEM

   if (idashboard) delete idashboard; idashboard = NULL; // 86643
   if (idialogcontext ) delete idialogcontext; idialogcontext = NULL; // 86643

   TR_DEBUG0( LWF_TOOL, BIT_2, 0, "dump_enVision() dumped SA comms" );

   if( global_tsb ){ delete global_tsb; global_tsb=NULL; }
   TR_DEBUG0( LWF_TOOL, BIT_2, 0, "dump_enVision() dumped array comms" );
   if (dlcomp_errors ) { delete dlcomp_errors; dlcomp_errors = NULL; }  // 9-29-94 VG

   if (gcm){ delete gcm; gcm = NULL; }
   if (capture_holder){ delete capture_holder; capture_holder = NULL; }
   if (datalog_holder){ delete datalog_holder; datalog_holder = NULL; }
   if (load_file) {delete [] load_file; load_file = NULL; }
   DestroyToolbars();// 08-26-2004 91722 MEM
   TR_DEBUG0( LWF_TOOL, BIT_2, 0, "dump_enVision() done." );
}

void exit_tool_really(int sig = 0) // 8-6-93 VG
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

   // fprintf(stderr, "exit_tool_really captureTool %d and %d\n",
   //             (int)DisplayP, (int)WindowID);

#ifdef BOB_STANDS_ALONE
    extern void remove_shmem( int );
#endif /* STANDALONE */

    TR_DEBUG0( LWF_TOOL, BIT_1, 0, "exit_tool_really()" );
    static int exit_tool_sema = 0;
    
    if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
      exit_tool_sema = 1;
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
          delete swtest;
          swtest = NULL;
      }

      if (waveformCapture) {// 08-26-2004 91722 MEM
          // stop listening client message event handling function
          // we cannot accept incoming messages when we are shutting down.
          XtRemoveEventHandler ( waveformCapture, NoEventMask, TRUE,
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
        SharedUndoList.UnRegisterAll();// 08-26-2004 91722 MEM
        dump_enVision();
      }

      if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
      tmp_display = NULL;// 08-26-2004 91722 MEM
      if (DisplayP)XCloseDisplay(DisplayP);  // close the display in case we reenter it.
      DisplayP = NULL;
#ifdef BOB_STANDS_ALONE
    remove_shmem( tr_sp->tcid );
#endif /* STANDALONE */
    tr_cleanup ();
    }
    exit(0);
}
void exit_tool_really_func()
{
    exit_tool_really();
}
void make_version_dialog()
{

#ifdef PURIFY_PURECOV
   if ( purecov_is_running() ) {
      purecov_save_data();
      char buf[1024];
      sprintf(buf, "%s/pure/purecov/pcv/%%v.%%p.%%n.pcv", getenv("dt"));
      purecov_set_filename( buf );
   }
#endif /* PURIFY_PURECOV */

  TR_DEBUG1 ( LWF_TOOL, BIT_3, 0, "make_version_dialog() version_dialog = 0x%X", version_dialog  );
  if ( version_dialog == NULL )
  {
     Arg wargs[2];

     version_dialog = XmCreateMessageDialog( mainWindow, (String)"versionDialog", NULL, 0 );

     char* szAboutText = GetVersionString("capturetool");

     if(szAboutText == NULL)
         return;

     XmString mess = XmStringCreateSimple ( szAboutText );
     XtSetArg ( wargs[0], XmNmessageString, mess );
     XtSetValues ( version_dialog, wargs, 1 );
     XmStringFree ( mess );
     XtUnmanageChild(XmMessageBoxGetChild( version_dialog, XmDIALOG_HELP_BUTTON));

     delete[] szAboutText;
  }
  XtManageChild ( version_dialog );
}

void client_message_handler( Widget, XtPointer, XEvent *event )
{
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( LWF_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        TR_DEBUG9( LWF_TOOL, BIT_1, 0, "captureTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
                   EV_Name_ev_action(message1), message1, message1, message2, message2, message3, message3, message4, message4 );
        switch (message1)
        {
            case EV_DISPLAY_SITE_CHANGE: // multisite work
                {
                TR_DEBUG1 ( LWF_TOOL, BIT_18, 0, "captureTool client message EV_DISPLAY_SITE_CHANGE (%d)",  EV_CURTP->GetDisplayableSite() );
                if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
                    display_close_dialog();
                else
                {
                    if(enVision_site_locked()) break;   // ignore if we're locked
                            extern void ChangeSiteID( ev_SiteNumber );
                            ChangeSiteID( EV_CURTP->GetDisplayableSite() );
                    if (capLocalEditor)
                      capLocalEditor->RedrawAll();
                }
                }
                break;
            case EV_CURSOR_CHANGE:
                reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
                break;

            case EV_WFCAPTURE: // which also happens on renames, genius.
                if ( XtIsManaged (completionBox) ) XtUnmanageChild ( completionBox );   // is this where it goes ??? 8-15-94 VG
                TR_DEBUG0 ( LWF_TOOL, BIT_18, 0, "captureTool client message EV_WFCAPTURE");
                if ( XmToggleButtonGetState( realTimeLoadButton ) )
                {
                    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
                        display_close_dialog();
                    else if ( capture_holder->get_object() )  // go get the capture object to get at the datalog
                    {
                        EVW_WFCapture* wfc = (EVW_WFCapture*)capture_holder->get_object();
                        // GEO
                        EVW_WFDataLog* wfd = wfc->GetResultDatalog();
                        if ( wfc && wfd ) // check to see if its got a datalog.
                        //if ( wfc && wfc->GetResultDatalog() ) // check to see if its got a datalog.
                        {
                            show_wfdatalog_editor (NULL, NULL, NULL ); // 10-02-02 VG
                            UpdateStatus ( "Aquiring WFDataLog object..." );
                            // do_wfdatalog_filtering ( wfc->GetDataLog(), wfc->GetSortPref() ); // 5-26-94 VG
                            datalog_holder->object_change_comm_own ( (BaseSymbol *)wfc->GetResultDatalog () ); // load it in...
                            // changed from _tool_ to _comm_ mode 5-25-94 VG
                        }

                    }
                }
                else
                {
                    UpdateStatus ( "Done capturing object, to see the data, turn on View menu - Display after Capture." );
                }

                #ifdef BAD_WINDOWZ
                if (tr_sp -> execute_mode != EVx_USING_HW)
                {
                    if  (registered_tp > 0 )
                    {
                        SharedMemory::lock shmLock; // LTXtr07042 added 8-19-96 VG, thanks Tony
                        EV_CURTP->UnRegister();
                        registered_tp--; //LTXtr07042, 8-22-96 VG
                    }
                }
                #endif
                break;
          case EV_GLOBAL_REFRESH :
            reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
            if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
                display_close_dialog();
            break;

           case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
         if (message2 == EV_BEGIN_ACTIONS)
           {
         if ( capture_holder->get_object() )
           {
             char *oname = XmTextFieldGetString ( ActiveObject  ); // get name out of tool, the object
             capture_holder->clear_object_reference();
             XmTextFieldSetString( ActiveObject, (char*)"" );
             UpdateStatus ( "Overlaying object, it will be reloaded upon completion." );
             if ( oname ) overlay_object_name = strdup(oname); // save name for reload
             set_watch_cursor();
             capLocalEditor->ExamineObject ( NULL);
             capGlobalEditor->ExamineObject ( NULL);
             if (oname) XtFree((char*)oname );
           }
         }
         else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay
           {
         if ( overlay_object_name != NULL )
           {
             BaseSymbol *temp_ps = NULL;
             SharedMemory::lock shmLock;
             temp_ps = TR_FindSymbol ( overlay_object_name );
             if ( temp_ps )
               capture_holder->object_change_comm_own ( temp_ps );
             if (overlay_object_name) free (overlay_object_name);
             overlay_object_name = NULL;
             UpdateStatus ( "Done with object overlay operation." );
             reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
           }
           }
         break;

          case EV_CHANGE:
            TR_DEBUG0( LWF_TOOL, BIT_3, 0, "EV_CHANGE client message" );
            {
                if ( parent_comm != NULL )   // check for EV_Comm object present
                {
                    SharedMemory::lock shmLock;
            BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
            if ( new_obj )
              {
                TR_DEBUG1 ( LWF_TOOL, BIT_1, 0,"client_message_handler() parent_comm entry object = 0x%X", new_obj );
                            if ( new_obj->GetType() == EV_WFC_TABLE )
                            {
                                UpdateStatus ( "Changing WFDatalog object..." );
                                datalog_holder->object_change_comm_own ( new_obj );
                            }
                            if ( new_obj->GetType() == EV_WFCAPTURE )
                            {
                                UpdateStatus ( "Changing WFCapture object ..." );
                                capture_holder->object_change_comm_own ( new_obj );
                            }
              }
            else  TR_DEBUG0 ( LWF_TOOL, BIT_1, 0,"client_message_handler() no object in parent_comm" );
                }
            }
            break;
          case EV_TP_DELETE:  // SHUTDOWN TOOL
          case EV_QUIT:
            tool_sig_handler(0);
            break;
          case EV_INTERTOOL : // 8-15-94 VG
            if ( message2 == EV_CHANGE )
            {
                completion_value += 5; // 9-14-94 VG
                if ( completion_value > 100 )
                {
                    completion_value = 100;
                    XtUnmanageChild (completionBox);
                }
                else
                {
                    char buf1[60];
                    XtVaSetValues(completionScrollBar, XmNsliderSize, completion_value, NULL);
                    sprintf ( buf1, "Capture %d complete", completion_value );
                    UpdateStatus ( buf1 );
                }
            }
            break;
          case EV_CHANGE_USER_MODE : // for WFDataLog compare, 9-29-94 VG
            {
                // message 2 = cycle
                // message 3 = pgid
                // message 4 = stream type
                seek_position ( message2, message3, (EVW_WFCStreamType)message4 );
            }
            break;

          case EV_TEST_PROG:
          {
            switch(message2)
            {
              case EV_TP_NT_STARTLIBCOMPILE: // compile has completed
              {
                if (Toolbarx)
                {
                  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 9); // execute
                  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 10); // halt
                }
              }
              break;
              case EV_TP_NT_ENDLIBCOMPILE: // compile has completed
              {
                if (Toolbarx)
                {
                  Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 9); // execute
                  Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 10); // halt
                }
              }
              break;
              case EV_TP_NT_BREAK : // hnalband: SPR154817 - Added this case to catch breakpoint change message from test program object.
              {
                  // message4 = 1 when the message to remove the breakpoint is sent.
                  // Only want to create the breakpoint when message4 == 0.
                  if (message4 == 0)
                  {
                      capGlobalEditor->resync_size();
                      capGlobalEditor->RedrawAll();
                  }
              }
              break;
            }
          }
          break;

          case EV_QUEUED_EVENTS :  // 5-26-94 VG
          default :
            {
                char buffer[234];
                sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)",
                          EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,
                          message2,  message3,  message3,  message4,  message4 ) ;
                //       UpdateStatus ( buffer );
                TR_DEBUG1( LWF_TOOL, BIT_1, 0,
                           "client message %s, unhandled", buffer );
            }
            break;
        }
    }
}

#define DARK_LOOK  0
#define LIGHT_LOOK 1

//                         (orig) dark colors,   light colors
static const char *ptextColor[] =       { "#000000", "#FFFFFFFFFFFF" }; //GCM_COLOR_0 orig = black
static const char *pborderColor[] =     { "#111111", "#eeeedfdfcccc" }; //GCM_COLOR_1 orig = black
static const char *preadOnlyColor[] =   { "#B6AEA6", "#B6B6AEAEA6A6" }; //GCM_COLOR_2 orig = lt gray
static const char *pcellSelectColor[] = { "#F3AE00", "#F3F3CECE7777" }; //GCM_COLOR_3 orig = orangish
static const char *pfailColor[] =       { "#FF2222", "#FFFF69690f0f" }; //GCM_COLOR_4 orig = redish
static const char *pdrive[] =           { "#00FF00", "#222280801e1e" }; //GCM_COLOR_5 orig = lt green
static const char *pcompare[] =         { "#FFFF00", "#f8f8ffffffff" }; //GCM_COLOR_6 orig = yellow
static const char *pexpect[] =          { "#00BFFF", "#969647478f8f" }; //GCM_COLOR_7 orig = lt blue
static const char *presponse[] =        { "#CDC1C5", "#717171717171" }; //GCM_COLOR_8 orig = lt brown
static const char *ppinLines[] =        { "#444444", "#787847478f8f" }; //GCM_COLOR_9 orig = black
static const char *ppinText[] =         { "#0DC105", "#787847478f8f" }; //GCM_COLOR_10 orig = dk green
static const char *pperiodLines[] =     { "#CD0105", "#787847478f8f" }; //GCM_COLOR_11 orig = dk red
static const char *ptimeLines[] =       { "#7C7C83", "#787847478f8f" }; //GCM_COLOR_12 orig = dk blue
static const char *pheaderText[] =      { "#8C8C83", "#787847478f8f" }; //15 orig = pinkish
static const char *waveBack[] =         { "#000000", "#e5e5e5e5e5e5" }; //16
static const char *Seg_0[] =            { "#ee8888", "#B0B083830000" }; //17
static const char *Seg_1[] =            { "#88ee88", "#313192923131" }; //18
static const char *Seg_2[] =            { "#8888ee", "#787847478f8f" }; //19
static const char *Seg_3[] =            { "#eeeeee", "#eeeeeeeeeeee" }; //20
static const char *Seg_4[] =            { "#eeeeaa", "#DADA0000E5E5" }; //21
static const char *Seg_5[] =            { "#aa88aa", "#0F0F8B8B8080" }; //22
static const char *pframelines[] =      { "#8888ee", "#CBCB88880000" }; //23

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
   TR_DEBUG3 ( LWF_TOOL, BIT_7, 0, "initalize_gcm( 0x%X, 0x%X, %s", dpy, wid, program_string );
   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
  // WindowID = wid;// 08-26-2004 91722 MEM
   //DisplayP = dpy;
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )  // set up the basics first ...
   {
     int look = DARK_LOOK; // LIGHT_LOOK; add black OR white wfdatalog display

//      if ( look == LIGHT_LOOK ) // make wave area whiteish
//        {
//   Pixel bg = XWhitePixel( dpy,0); // "#e5e5e5e5e5e5"
//   XtVaSetValues ( waveArea, XmNbackground, bg, NULL );
//        }

     gcm->set_display (dpy);
     gcm->set_screen ( DefaultScreen( gcm->get_display()) );
     gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
     gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
     if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
     else gcm->mono_init();

     gcm->init_color( GCM_COLOR_0, gcm->get_display(), gcm->get_cmap(),
              ptextColor[look], "textColor", program_string,GCM_WHITE );
     gcm->init_color( GCM_COLOR_1, gcm->get_display(), gcm->get_cmap(),
               pborderColor[look], "borderColor", program_string,GCM_WHITE );
     gcm->init_color( GCM_COLOR_2, gcm->get_display(), gcm->get_cmap(),
              preadOnlyColor[look], "readOnlyColor", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_3, gcm->get_display(), gcm->get_cmap(),
              pcellSelectColor[look], "cellSelectColor", program_string, GCM_BLACK );
     gcm->init_color( GCM_COLOR_4, gcm->get_display(), gcm->get_cmap(),
              pfailColor[look], "failColor", program_string, GCM_WHITE );
     gcm->init_color( DRIVE_COLOR, gcm->get_display(), gcm->get_cmap(),
              pdrive[look], "drive", program_string, GCM_WHITE );
     gcm->init_color( COMPARE_COLOR, gcm->get_display(), gcm->get_cmap(),
              pcompare[look], "compare", program_string, GCM_WHITE );
     gcm->init_color( EXPECT_COLOR, gcm->get_display(), gcm->get_cmap(),
              pexpect[look], "expect", program_string, GCM_WHITE );
     gcm->init_color( RESPONSE_COLOR, gcm->get_display(), gcm->get_cmap(),
              presponse[look], "response", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_9, gcm->get_display(), gcm->get_cmap(),
              ppinLines[look], "pinLines", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_10, gcm->get_display(), gcm->get_cmap(),
              ppinText[look], "pinText", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_11, gcm->get_display(), gcm->get_cmap(),
              pperiodLines[look], "periodLines", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_12, gcm->get_display(), gcm->get_cmap(),
              ptimeLines[look], "timeLines", program_string, GCM_WHITE );
     gcm->init_color( HEADER_TEXT, gcm->get_display(), gcm->get_cmap(),
              pheaderText[look], "headerText", program_string, GCM_WHITE ); // 4-16-94 VG
     gcm->init_color( WAVEBG, gcm->get_display(), gcm->get_cmap(),
              waveBack[look], "waveBack", program_string, GCM_WHITE ); // 10-10-02 VG
     gcm->init_color( WSEG_0, gcm->get_display(), gcm->get_cmap(),
              Seg_0[look], "Segment 0", program_string, GCM_WHITE );
     gcm->init_color( WSEG_1, gcm->get_display(), gcm->get_cmap(),
              Seg_1[look], "Segment 1", program_string, GCM_WHITE );
     gcm->init_color( WSEG_2, gcm->get_display(), gcm->get_cmap(),
              Seg_2[look], "Segment 2", program_string, GCM_WHITE );
     gcm->init_color( WSEG_3, gcm->get_display(), gcm->get_cmap(),
              Seg_3[look], "Segment 3", program_string, GCM_WHITE );
     gcm->init_color( WSEG_4, gcm->get_display(), gcm->get_cmap(),
              Seg_4[look], "Segment 4", program_string, GCM_WHITE );
     gcm->init_color( WSEG_5, gcm->get_display(), gcm->get_cmap(),
              Seg_5[look], "Segment 5", program_string, GCM_WHITE );
     gcm->init_color( FRAMELN, gcm->get_display(), gcm->get_cmap(),
              pframelines[look], "frameLines", program_string, GCM_WHITE );

     //     XtVaSetValues ( waveArea, XmNbackground, gcm->get_color(16), NULL );

     gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_string );
     gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "textFont", program_string );
     gcm->init_font ( GCM_FONT_2, gcm->get_display(), "variable", "headerFont", program_string );
     gcm->init_gc ( -1, wid, GCM_FONT_0, 0 ); // init all GCs
     gcm->scan_Xdefaults ( program_string );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_2 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_3 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_4 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_6 );
     XSetDashes( gcm->get_display(), (GC)gcm->get_GC(4), 0, for_line, 2 );  // time grad lines
     XSetDashes( gcm->get_display(), (GC)gcm->get_GC(6), 0, time_line, 2 );  // time grad lines
     XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(4), 0, LineSolid, CapProjecting, JoinMiter );  // 3-22-94 VG
     XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(5), 0, LineSolid, CapProjecting, JoinMiter );
     XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(6), 0, LineOnOffDash, CapProjecting, JoinMiter );
     XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( GCM_COLOR_12 ) );  // used to be 8  4-20-94 VG
     XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( RESPONSE_COLOR ) );  // 8-5-93 VG

     gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
     gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
     gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );

     ro_pixel = gcm->get_color( GCM_COLOR_2 );
   }
}

void update_capture_display( Widget, XtPointer, XtPointer )
{
  // XtVaSetValues ( waveArea, XmNbackground, gcm->get_color(16), NULL );
//   if ( waveFrame )
//     {
//       waveFrame->update();
//       waveFrame->draw_list();
//     }
  global_tsb->app_update_draw_list();
}

void precreate_toolbars () // create toolbars before manage to eliminate flashing.
{
   SetUpToolbars();
}


void enVisionInitialization ( const char *local_program_name )
{
  TR_DEBUG1( LWF_TOOL, BIT_0, 0, "enVisionInitialization( %s ) ", EV_NS(local_program_name) );
 //   DisplayP = XtDisplay(waveformCapture);// 08-26-2004 91722 MEM
 //   WindowID = XtWindow(waveformCapture);  // form comms, client msgs
    XmMainWindowSetAreas( mainWindow, menuBar, NULL, NULL, NULL, mainForm );  // make bx uifs work properly ....

    initalize_gcm ( DisplayP, WindowID, local_program_name );  // generic gcm initialization

    // hnalband: SPR154817 - To rececive messages from the test prog object, in particular breakpoint changes.
    {
        SharedMemory::lock shmLock;
        EV_CURTP->Register();
    }//

    if ( paneHc == None ) // create new cursor for sashes
      paneHc = XCreateFontCursor (XtDisplay(panedWindow), XC_sb_v_double_arrow );

    if (global_tsb == NULL )
      {
    global_tsb = new time_share_base();
    global_tsb->set_widgets ( panedWindow, waveHSb );
    global_tsb->app_add_sheet(); // always have one sheet
      }

    pmcache = new pm_cache ( WindowID, DisplayP );

    // set up the icon WaveFormCapture icon
    EV_SetToolXpmIcon( waveformCapture, "WaveFormCapture.xpm");

    EV_SetIconTitle( waveformCapture, local_program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());
    EV_SetToolTitle(XtWindow( waveformCapture), XtDisplay( waveformCapture),
            local_program_name, tr_sp->tshost,
                   tr_sp->tcid, EV_CURTP->GetProgNumber(),
                   EV_CURTP->GetDisplayableSite());

    XtUnmanageChild(mainWindow );
    idashboard = new evm_dashboard ( mainWindow, "ltx.bm" ); // 86643
    XtManageChild(mainWindow);
    XtVaSetValues(mainWindow,
          XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
          NULL);

    // ltx_map = install_label_pixmap ( "ltx.bm", ltxLabel );

    gcm->change_window_cursor ( XtWindow(waveformCapture), GCM_CURSOR_0 );  // 8-6-93 VG

/*
    dump_selection_box_items ( , XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_HELP_BUTTON,0 );
    dump_selection_box_items ( , XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON,0,0 );
    dump_selection_box_items ( , XmDIALOG_HELP_BUTTON, 0,0,0 );
    dump_selection_box_items ( , XmDIALOG_HELP_BUTTON, XmDIALOG_CANCEL_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL);
    XtManageChild ( XmSelectionBoxGetChild ( , XmDIALOG_APPLY_BUTTON ));
*/

    dump_selection_box_items ( pinAttribBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
    XtManageChild ( XmSelectionBoxGetChild ( pinAttribBox, XmDIALOG_APPLY_BUTTON ) ); // 6-9-94 VG
    XtAddCallback(pinAttribBox, XmNokCallback, ok_pinattrib, NULL);
    XtAddCallback(pinAttribBox, XmNapplyCallback, ok_pinattrib, NULL);


    dump_selection_box_items ( resolutionSpecBox, XmDIALOG_HELP_BUTTON, 0, 0, 0 );
    dump_selection_box_items ( levelsSpecBox, XmDIALOG_HELP_BUTTON, 0, 0, 0 );
    dump_selection_box_items ( levelsSpecBox2, XmDIALOG_HELP_BUTTON, 0, 0, 0 ); // 2-10-2000 EH add for scopeFrame
    dump_selection_box_items ( unmergeBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( gotoCycleBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( streamBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( gotoRowBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( timePerScreenBox, XmDIALOG_HELP_BUTTON, 0,0,0 );
    // 70826 01-27-2004 MEM
    // dump_selection_box_items ( rowHeightBox, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_HELP_BUTTON, 0 );
    dump_selection_box_items ( rowInfoBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( headerAttribBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
    dump_selection_box_items ( completionBox, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0, 0 );
    dump_selection_box_items ( completionBox, XmDIALOG_HELP_BUTTON, XmDIALOG_OK_BUTTON, 0, 0);
    dump_selection_box_items ( compareBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0); // 9-22-94 VG
    XtManageChild ( XmSelectionBoxGetChild ( compareBox, XmDIALOG_APPLY_BUTTON ));
    dump_selection_box_items ( eventAttribBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0); // 9-22-94 VG
    dump_selection_box_items ( markerBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0);    dump_selection_box_items ( markerBox, XmDIALOG_OK_BUTTON, XmDIALOG_APPLY_BUTTON, 0, 0);  //LTXun25642

    Widget mlist = XmSelectionBoxGetChild ( streamBox, XmDIALOG_LIST );
    XtVaSetValues( mlist, XmNselectionPolicy, XmEXTENDED_SELECT, NULL);//XmMULTIPLE_SELECT, NULL);
    Widget ulist = XmSelectionBoxGetChild ( unmergeBox, XmDIALOG_LIST );
    XtVaSetValues( ulist, XmNselectionPolicy, XmEXTENDED_SELECT, NULL);// XmMULTIPLE_SELECT, NULL);

    Cardinal ac = 0;
    Arg      args[256];
    Pixel    bg=0, fg=1;

    XtVaGetValues( mainWindow, XmNbackground, &bg, XmNforeground, &fg, NULL );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, localHScrollBar ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, localVScrollBar ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, setupCommandText ); ac++;
    capLocalEditor = new  SetupLocalPage ( args, ac, localSheet, NULL );
    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, globalHScrollBar ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, globalVScrollBar ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, setupCommandText ); ac++;
    capGlobalEditor = new SetupGlobalPage  ( args, ac, globalSheet, NULL );

    SharedUndoList.RegisterUndoMenuItem(undoButton);
    SharedUndoList.RegisterRedoMenuItem(redoButton);

//     capLocalEditor->SetUndoList(&SharedUndoList); // done in obj constructor
//     capGlobalEditor->SetUndoList(&SharedUndoList);

    capture_holder = new evm_noname ( mainWindow ); // 4-8-93
    capture_holder->set_tool_exit_function( exit_tool_really_func );
    capture_holder->set_tool_load_function ( load_capture );
    capture_holder->set_tool_delo_function ( delete_anon_capture );

    datalog_holder = new evm_noname ( mainWindow ); // 4-8-93
    datalog_holder->set_tool_exit_function( exit_tool_really_func );
    datalog_holder->set_tool_load_function ( load_datalog );
    datalog_holder->set_tool_delo_function ( delete_anon_datalog );

    current_holder = capture_holder;

    char *option = NULL; // 2-5-94 VG
//     if ( option = XGetDefault( gcm->get_display(), local_program_name, "rowHeight" ) )
//     {
//        int num = atoi ( option ); // convert to int
//        if ( num >= 1 && num < 600 ) // qualified to change ?
//        {
//           waveFrame->setDefaultHeight ( num );
//           for ( int i= 0; i<waveFrame->getLocalRows(); i++)
//              waveFrame->setHeight ( i, num );
//        }
//     }

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "logicWaveformDisplay" ) )  // 4-16-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          reh_mode = True;
    }
    XmToggleButtonSetState ( logicWaveformButton, reh_mode, False );  // 4-19-94 VG

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "slopeValue" ) ) // scale
    {
       int num = atoi ( option ); // convert to int
       if ( num >= 0 && num < 40 ) // qualified to change
       {
          slope_value = num;
       }
    }

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "slopeDisplay" ) )  // 4-16-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
       {
          slope_mode = True;
          set_transition_slope ( slope_value );
       }
    }
    XmToggleButtonSetState ( slopeButton, slope_mode, False );  // 4-19-94 VG
    /* //AA. SPR148536
    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerName" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag( HDR_BIT_NAME );
        else global_tsb->unset_header_flag( HDR_BIT_NAME );
    }*/
    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerCumulativeTime" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag( HDR_BIT_CTIME );
        else global_tsb->unset_header_flag( HDR_BIT_CTIME );
    }

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerCycle" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_CYCLE );
        else global_tsb->unset_header_flag(HDR_BIT_CYCLE );
    }

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerPatSetup" ) )  // 115542 01-24-2008 AE
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_PAT );
        else global_tsb->unset_header_flag(HDR_BIT_PAT );
    }

    // GEO
    /*
    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerCpm" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_CPM );
        else global_tsb->unset_header_flag(HDR_BIT_CPM );
    }

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerDpm" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_DPM );
        else global_tsb->unset_header_flag(HDR_BIT_DPM );
    }
    */

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerPeriod" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_PERIOD );
        else global_tsb->unset_header_flag( HDR_BIT_PERIOD);
    }

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerWFReference" ) )  // 9-15-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_WFTREF );
        else global_tsb->unset_header_flag( HDR_BIT_WFTREF );
    }

    // GEO
    /*
    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerTimeSet" ) ) // 115542 01-24-2008 AE
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_TIMSET );
        else global_tsb->unset_header_flag( HDR_BIT_TIMSET );
    }
    */

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerResult" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_RESULT );
        else global_tsb->unset_header_flag(HDR_BIT_RESULT );
    }

    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerScan" ) )  // 4-20-94 VG
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag(HDR_BIT_SCAN );
        else global_tsb->unset_header_flag(HDR_BIT_SCAN );
    }

    /* //AA. SPR148536
    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerActionInit" ) )  // LTXun18410
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag( HDR_BIT_ACTIONENA );
        else global_tsb->unset_header_flag( HDR_BIT_ACTIONENA );
     }
    if ( option = XGetDefault( gcm->get_display(), local_program_name, "headerActionBus" ) )  // LTXun18410
    {
       if ( option[0] == '1' || option[0] == 't' || option[0] == 'T' || option[0] == 'y' || option[0] == 'Y' )
          global_tsb->set_header_flag( HDR_BIT_ACTIONBUS );
        else global_tsb->unset_header_flag( HDR_BIT_ACTIONBUS );
     }
  */
    // hnalband: SPR152601
    // Removed XmToggleButtonGetState function calls for pgidButton, ppidButton and modeButton
    char value = 0;
    if ( XmToggleButtonGetState( tschButton) ) value |= ROW_TEXT_TSCH;  // ric wish 3-31-95 VG
    if ( XmToggleButtonGetState( nameButton ) ) value |= ROW_TEXT_NAME;
    if ( XmToggleButtonGetState( muxButton ) ) value |= ROW_TEXT_MUX;
    if ( global_tsb )
        global_tsb->app_row_info ( value );

    XmToggleButtonSetState ( eventPeriodButton, evnt_period, False );  // 4-19-94 VG
    XmToggleButtonSetState ( eventFrameButton, evnt_frame, False );  // 4-19-94 VG


    evnt_name = XmToggleButtonGetState( eventNameButton ); // 1-13-96 VG
    evnt_desc = XmToggleButtonGetState( eventDescriptionButton ); // 1-13-96 VG
    evnt_file = XmToggleButtonGetState( eventFileButton ); // 1-13-96 VG
    evnt_line = XmToggleButtonGetState( eventLineButton ); // 1-13-96 VG
    evnt_period = XmToggleButtonGetState( eventPeriodButton ); // 1-13-96 VG
    evnt_frame = XmToggleButtonGetState( eventFrameButton ); // 1-13-96 VG

    XtAddEventHandler ( waveformCapture, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    SharedMemory::lock shmLock;

    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
    pat_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_pattern);
    //if(pat_comm)  pat_comm->set_custom_dtype ( (ev_comm_dtype)EV_PATTERN_LV );//AA. 03.06.2013

    dt_comm = commholder->alloc_comm (parent_comm,  WindowID, EVC_device);
    if (dt_comm) // sets custom data type for custom_data !!!! VG 4-9-91
      dt_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );

    expr_comm = commholder->alloc_comm(parent_comm,  WindowID, EVC_expr);
    if (expr_comm)
      expr_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );

    wfc_comm = commholder->alloc_comm(parent_comm,  WindowID, EVC_wfcell);
    if (wfc_comm)
      wfc_comm->set_object_type ( EV_WAVEFORM_TABLE );  // not!

        wft_comm = commholder->alloc_comm (parent_comm,  WindowID, EVC_waveform);
    if (wft_comm)
      wft_comm->set_object_type ( EV_WAVEFORM_TABLE );

         testtool_comm = commholder->alloc_comm (parent_comm, WindowID,EVC_ide);
          if( testtool_comm )
            testtool_comm->set_object_type ( EV_FUNCTION_CALL );

    pst_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_psetup);
    if( pst_comm )
      pst_comm->set_object_type ( EV_PAT_SETUP ); // 115542 03-24-2008 AE

      }

    xdef_dialog = evm_create_xdefault_dialog ( waveformCapture, gcm, local_program_name, (XtCallbackProc)update_capture_display );
    // void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
    evm_initialize_xdefault_list ();

    if ( parent_comm != NULL )   // check for EV_Comm object present
    {
       TR_DEBUG0( LWF_TOOL, BIT_0, 0, "enVisionInitialization() EV_Comm object present, do init " );
       parent_comm->set_child_top_wid (WindowID);     // pop magic 6-19-92 VG
       parent_comm->register_child (WindowID);        // register child for window notifies
       BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
       TR_DEBUG1 ( LWF_TOOL, BIT_1, 0,"enVisionInitialization() parent_comm check to load entry object 0x%X", new_obj );
       if ( new_obj )
     {
       if ( new_obj->GetType() == EV_WFC_TABLE )
         datalog_holder->object_change_comm_own ( new_obj );
       if ( new_obj->GetType() == EV_WFCAPTURE )
         capture_holder->object_change_comm_own ( new_obj );
     }
       else TR_DEBUG0 ( LWF_TOOL, BIT_1, 0,"client_message_handler() no object in parent_comm" );
       parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
    }

    idialogcontext = new EV_DialogContext(mainWindow); // create the dialog object

    fix_menu_toolbars (0);

    if ( load_file ) // 6-17-02 VG
      {
    // override possible settings from appdefs, user interaction
    // and update ui to reflect new settings

    // hnalband: SPR152601
    // Removed XmToggleButtonSetState function calls for pgidButton, ppidButton and modeButton
    // Removed this call - global_tsb->app_row_info ( ROW_TEXT_PGID );

    XmToggleButtonSetState( tschButton, False, False );
    XmToggleButtonSetState( nameButton, False, False );
    XmToggleButtonSetState( muxButton, False, False );

    evnt_name = True;
    evnt_desc = True;
    evnt_file = True;
    evnt_line = True;
    XmToggleButtonSetState( eventNameButton, True, False );
    XmToggleButtonSetState( eventDescriptionButton, True, False );
    XmToggleButtonSetState( eventFileButton, True, False );
    XmToggleButtonSetState( eventLineButton, True, False );

    cache_in ( load_file );
    show_wfdatalog_editor( NULL,NULL,NULL);
      }

    reset_tool_cursor();
    // If we are in a protected program and in non-remote debug, pop up dialog and exit tool
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
        display_close_dialog();
}

void map_spec_dialog( Widget selBox, const char *wanted_units ) // (8-7-93) 3-2-94, generalized
{
  TR_DEBUG2 ( LWF_TOOL, BIT_22, 0, "map_spec_dialog( %s, %s)",
     (selBox)? XtName(selBox) : "", wanted_units );
  int num                 = 0, count = 0;
  char_list_xt *Items     = NULL, *Params = NULL;
  Widget object_names     = None;
  char buffer[132], *name = NULL;
  extern enum ev_ExprDisplayMode ExprMode;

  if ( selBox != NULL )
  {
    SharedMemory::lock shmLock;
    object_names = XmSelectionBoxGetChild ( selBox, XmDIALOG_LIST );
    XmListDeleteAllItems ( object_names );

    EVO_Parameter *param = NULL;
    ExprType *dam_type = NULL;
    count = TR_GetNumOfNames ( EV_PARAM );
    if ( count > 0 )
    {
       Params = new char_list_xt ( count, OBJECT_NAME_LENGTH );
       TR_GetNameList ( Params->get_list(), count,
             OBJECT_NAME_LENGTH, EV_PARAM );  // scarf the params...
    }
    ////////// post filter list to only time values, expr are scum 10-15-91 VG
    Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
    ExprType kill_don;  // added 11-02-92 VG, I dont seem that bitter 8-7-93 VG
    for ( int plist=0; plist<count; plist++ ) // scan WHOLE DAM LIST for time params!
    {
        if ( TR_SymbolExists ( Params->get_entry(plist) ) )
        {
           param = (EVO_Parameter*) TR_FindSymbol ( Params->get_entry(plist), EV_PARAM  );  // get ptr to 4gl object
           if ( param )
           {
               Expr *expr = param->GetExpr( EVO_Parameter::SELECTED ); // get the current value too, while we're here ?
               if ( expr )
               {
                   kill_don         = expr->GetExprType();           // added 11-02-92 VG
                   const char *unit = kill_don.PrintUnit();   // added 11-02-92 VG
                   if ( unit == NULL ) unit = "";             // added 11-02-92 VG
                   if ( strcmp( unit, wanted_units ) == 0 )  // is it time ? or what ?
                   {
                       if ( expr ) sprintf ( buffer, "%s  (%s)", EV_NS(Params->get_entry(plist)), EV_NS(expr->DisplayCell(ExprMode) ));
                       else sprintf ( buffer, "%s (value unknown)", EV_NS(Params->get_entry(plist) ));
                       Items->set_entry ( num, buffer );
                       num++;
                   }
               }
            }
         }
     }
     Items->sort_list();
     XmListAddItems ( object_names, Items->create_string_table(), num, 0 );
     delete Items;
     delete Params;
  }
}


