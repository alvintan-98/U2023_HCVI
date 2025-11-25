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
//
//  Module: enVisionInit.cxx
//
//  Created:
//
//  Purpose:  Initializes enVision specific UI objects after BX gets done.
//
//

#include <mtplib/mtp_client.hxx>
#include <tool_globals.hxx>
#include "include/ev_motif_common.hxx"
#include "include/evm_messagebox.hxx"
#include "4gl_tools/pattern_debug_motif/pd_view.hxx"
#include "include/common_code.hxx"
#include "4gl_tools/pattern_debug_motif/globalWid.hxx"
#include "4gl_tools/pattern_debug_motif/hardware_sheet.hxx"
#include "include/evm_tab_manager.hxx"
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_fast_help.hxx> // 100195 05-22-2005 MEM
#include <Xm/SashP.h>

#include "encryption/EncryptionInterface.h"

/// uncomment this out when merged w/ CCTEST
#ifndef EVM_TAB_MANAGER_HXX
#endif
#define LOAD_TAG "-load"
#define EDITOR_PDEBUG 2
#define EDITOR_HW     3


const char for_line[2] = { 2, 3 }; // forward referenced lines
const char time_line[2] = { 1, 2 }; // forward referenced lines
char *load_file = NULL; // for auto-load of profiler data 6-17-02 VG

int contrast_err = 0;  // compute contrasting colors 131029
int contrast_ro = 0;
int contrast_sdark = 0;
int contrast_slight = 0;


// 100195 05-22-2005 MEM
fast_help *fhelp = NULL;

Gcm *gcm = NULL;
HardwarePage *hardwareEditor = NULL; // 4-30-03 VG
Pixmap ltx_map = None;
Widget check_dialog = NULL;
Widget version_dialog = NULL;
Widget xdef_dialog = NULL;
evm_noname *hw_holder = NULL; 
evm_pdname *patdebug_holder = NULL; 
evm_noname *current_holder = NULL; /// this will be our focus point for the active object.
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG
evm_dashboard *idashboard = NULL; // 86643
EV_DialogContext *idialogcontext = NULL; // 86643

Widget pdForm = NULL, pdhScrollBar = NULL, pdWindow = NULL;
pd_controller *eptb = NULL;
pd_model *pdmodel = NULL;
header_frame *hfx = NULL;
pin_bus_frame *pb_sheet = NULL;
scope_frame *scope_sheet = NULL;
sug_frame *global_sheet = NULL;
pe_frame *pef = NULL;
me_frame *mef = NULL;
HwmsSheet *hwmsSheet = NULL;

static int wuz_break = -1, wuz_dirty = -1;

EV_Comm *parent_comm = NULL;
EV_Comm *wft_comm = NULL;
EV_Comm *wfc_comm = NULL;
EV_Comm *expr_comm = NULL; 
EV_Comm *dt_comm = NULL; 
EV_Comm *spec_comm = NULL; 
EV_Comm *pat_comm = NULL;  // 4-12-94 VG
EV_Comm *dl1_comm = NULL;  // 9-29-94 VG
EV_Comm *dl2_comm = NULL;  // 9-29-94 VG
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
Widget objUpdateTB = NULL; // toolbar version of object update 
Widget closeDialog;

Pixel ro_pixel = 0; // for spreadsheet 9-18-02 VG
static int one_time_only = False;
Cursor paneHc = None;
Cursor paneVc = None;
evm_tab_manager * tab_manager = NULL; // 10924 MEM 07-27-2006
Widget supaHsb = NULL;
Widget supaVsb = NULL;
Widget supaWindow = NULL;
Widget supaSheet = NULL;
Widget msdHsb = NULL;
Widget msdVsb = NULL;
Widget msdWindow = NULL;
Widget msdSheet = NULL;

EV_Comm *comm_array[100]; // 11-3-93 VG for better handling of comm cleanups
int reh_mode = True; // False; // 4-16-94 VG
int slope_value = 3;  // 4-20-94 VG
int slope_mode = False;  // 4-20-94 VG
int registered_tp = 0; //LTXtr07042, 8-22-96 VG
int evnt_name = False, evnt_desc = False, evnt_file = False, evnt_line = False; // 1-13-97 VG
int evnt_period = True, evnt_frame = True; // 10-17-02 VG
extern int completion_value; // 9-14-94 VG

int_resource *AutoBestSize = NULL;  // 121194
int_resource *AutoVectorMode = NULL;  // 121194

void ev_reset_X11_error_handlers(); // in $ms/4gl/primitives/ev_x_errors.cxx
Pixmap install_label_pixmap ( char *file_name, Widget label );  // ev_motif_common.cxx
void client_message_handler( Widget widget, XtPointer client_data, XEvent *event ); 
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,  // 1-13-94 VG
     const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void set_transition_slope ( int value );  // 4-14-94 VG
const char* ev_GetLibraryRevision(); // not in any header files  4-23-94 VG
void do_wfdatalog_filtering ( EVW_WFDataLog *wfdatalog, evW_sort_preferences sort_mode ); // in datalog_support.cxx
void ok_pinattrib(Widget, XtPointer client, XtPointer call ); // in callbacks.cxx 6-9-94 VG
extern void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void seek_position ( int, int, EVW_WFCStreamType );  // 9-29-94 VG
extern Boolean enVision_site_locked();
void cache_in ( char *filename );  // load a wfdatalog cache
void SetSensitive(Widget w, Boolean bSet);
void SetUpToolbars();
void fix_menu_toolbars ( int which_editor );
void cache_sh_to_superheader();
double find_smallest_period ();
void execute_button_callback(Widget, XtPointer, XtPointer);
void exit_tool_really_func();
void exit_tool( Widget, XtPointer, XtPointer );
void reset_tool_cursor ();
void set_watch_cursor();
void fix_execute_buttons ( int16 at_state ); // 6-24-03 VG
void fix_execute_buttons_looping( bool looping);
void warn_fpin_not_visualized( int );
void delete_anon_object(); // val_SUSTAINING_79759
void SetPatternExecView(EVO_PatternDebug * pdd);  // mylene_PMOS_10924 07-31-2006
void RedrawPattenExecView();
void sendReadFlags( EVO_PatternDebug * pdd );
void reloadHwmsDialog();
void update_single_row_execution();

void display_close_dialog()
{
    TR_DEBUG1 ( LWF_TOOL, BIT_3, 0, "display_close_dialog() closeDialog = 0x%X", closeDialog  );
    if (closeDialog == NULL)
    {
        Arg wargs[8];
        int ac = 0;

        char title[] = "Close Dialog";
        char message[] = "PatternDebugTool is only accessible in Remote Debug. Click \"OK\" to close.";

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

// 117844 service to provide strings
const char *color_to_dspreg ( int number )
{
  if ( number == G_DSPSEND || number == G_SELDSP ) return "DSPSend"; 
  if ( number == G_REGSEND || number == G_SELREG ) return "RegSend"; 
  return "";
}

void recalc_contrasting_fg() // taken from binTool, this one is more focused 131029
{
   XColor color = XColor(); 
  
   color.pixel = gcm->get_color( G_FAIL );
   color.flags = DoRed|DoGreen|DoBlue;
   XQueryColor ( gcm->get_display(),  gcm->get_cmap(), &color );
   if  ( ( ( color.red * 0.3 ) + ( color.green * .6 ) + ( color.blue * .11 ) ) >  32000 ) // intensity conversion
     contrast_err = GCM_BLACK; 
   else contrast_err = GCM_WHITE;

   color.pixel = gcm->get_color( G_COLRO );
   color.flags = DoRed|DoGreen|DoBlue;
   XQueryColor ( gcm->get_display(),  gcm->get_cmap(), &color );
   if  ( ( ( color.red * 0.3 ) + ( color.green * .6 ) + ( color.blue * .11 ) ) >  32000 ) // intensity conversion
     contrast_ro = G_PSEG0; 
   else contrast_ro = G_WSEG0;
   
   color.pixel = gcm->get_color( G_WBG );
   color.flags = DoRed|DoGreen|DoBlue;
   XQueryColor ( gcm->get_display(),  gcm->get_cmap(), &color );
   if  ( ( ( color.red * 0.3 ) + ( color.green * .6 ) + ( color.blue * .11 ) ) >  32000 ) // intensity conversion
     contrast_sdark = G_PSEG0; 
   else contrast_sdark = G_WSEG0; 
   
   color.pixel = gcm->get_color( G_PBG );
   color.flags = DoRed|DoGreen|DoBlue;
   XQueryColor ( gcm->get_display(),  gcm->get_cmap(), &color );
   if  ( ( ( color.red * 0.3 ) + ( color.green * .6 ) + ( color.blue * .11 ) ) >  32000 ) // intensity conversion
     contrast_slight = G_PSEG0; 
   else contrast_slight = G_WSEG0;

}

int get_contrasting_fg ( int gcm_color_index ) // compute contrasting colors 131029
{
  if ( gcm_color_index == G_FAIL ) return contrast_err;   
  else if ( gcm_color_index == G_COLRO ) return contrast_ro;
  else if ( gcm_color_index == G_CSELECT ) return contrast_sdark;  
  else if ( gcm_color_index == G_SELFAIL ) return contrast_sdark;  
  else if ( gcm_color_index == G_WBG ) return contrast_sdark;
  else if ( gcm_color_index == G_PBG ) return contrast_slight;
  else if ( gcm_color_index == 0 ) return contrast_sdark; 
  return 0;
}




void auto_brake(Boolean skipAtBreakpointCheck) // 118311 03-12-2008 AE 
{
  SharedMemory::lock shmLock;
  int break_now = EV_CURTP->GetBreakId();

  // 118311 03-11-2008 AE
  // Sometimes GetState() isn't always correct when a breakpoint is reached,
  // but in those cases, auto_brake() is called from the message handler, so
  // we already know we're at a breakpoint, so we can skip the check.

  TR_DEBUG2(LWF_TOOL, BIT_10, 0, "auto_brake(skipAtBreakpointCheck=%s):  EV_CURTP->GetState()=%s",
            skipAtBreakpointCheck?"True ":"False", EV_Name_TP_State(EV_CURTP->GetState()));

  if ( skipAtBreakpointCheck || EV_CURTP->AtBreakPoint() ) // 118311 03-12-2008 AE 
    {
      if (break_now != wuz_break)
	{
	  if (eptb)
	    {
	      pd_model *pmod = eptb->get_model();
	      if (pmod)
		{
		  EVO_PatternDebug *pdd = pmod->get_patterndebug();
		  if (pdd == NULL) {
		    pdd = (EVO_PatternDebug *)patdebug_holder->get_object();
		    if (pdd == NULL) {

          fprintf(stderr, "auto_brake EV_TP_NT_STARTBATCH \n");
          EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
          EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
          XFlush(gcm->get_display());            // now flush that message out quickly

		      EVO_PatternDebug *hw2 = new(BASE_SHMINFO) EVO_PatternDebug;

          EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
          EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                             // Note that we're sort of hacking this but, we want the flow tool
                                                             // to reread the subflow when this message is recieved
          XFlush(gcm->get_display());            // now flush that message out quickly

		      patdebug_holder->object_change_tool_own ( (BaseSymbol *)hw2 );
		      pdd = (EVO_PatternDebug *)patdebug_holder->get_object();
		    }
		  }
		  if (pdd)
		    {
		      pdd->ExecuteCommand ( EVD_CollectFails );
		    }
		}
	    }

	  wuz_break = break_now;
	}
    }
  else // were not doin nutin.
    {
      wuz_break = break_now;
    }
}

void update_single_row_execution()
{
    SharedMemory::lock shmLock;
    TR_DEBUG0(LWF_TOOL, BIT_10, 0, "update_single_row_execution()");

    if (eptb) {
        pd_model *pmod = eptb->get_model();
        if (pmod) {
            EVO_PatternDebug *pdd = pmod->get_patterndebug();
            if (pdd == NULL)
                pdd = (EVO_PatternDebug *)patdebug_holder->get_object();
            if (pdd) {
                EVD_ExecStatus *ees = pdd->GetExecStatus();               
                if ( ees ) {
                    Expr *rd_me = ees->GetExpr(EVD_EX_PatternRow, True);
                    if (rd_me) {
                        int intVal = rd_me -> GetIntValue();

                        if (pef) {  // hnalband: SPR149779 - determine and set state of enableSingleRowExec member                           
                            if(intVal != TR_NO_INT) {
                                pef->EnableSingleRowExec();
                            }
                            else {
                                pef->EnableSingleRowExec(False);
                            }
                            pef->RedrawCell(PE_ROW_NUMBER, 3);
                        }
                    }
                }
            }
        }
    }
}

void app_update_response()
{
  if ( eptb )
    {
      pd_model *pmod = eptb->get_model();
      if ( pmod )
	eptb->update_response(); 
    }
}

// added override 7/31/06 VG 108932
void app_kickit( int override ) 
{
  //fprintf ( stderr, "app_kickit()\n" );
  if ( eptb )
    {
      pd_model *pmod = eptb->get_model();
      if ( pmod )
	{
      Boolean isSignatureSame = pmod->is_signature_same();
	  if ( isSignatureSame == False || override ) // big change
	    {
	      // fprintf ( stderr, "app_kickit(), signature changed\n" );
	      XmTextFieldSetString ( setupNameText, (char *)"" );	  
	      pmod->force_setup_change(isSignatureSame); // 118096 02-15-2008 AE 

	      if ( hfx ) // yo - update the setup dialog box 6-29-04 VG
		{
		  hfx->set_object( eptb->get_us() );
		  if (XtIsManaged(usetupBox)) // remap the box if up...
		    XtCallCallbacks ( usetupBox, XmNmapCallback, 0 );
		}
   	    }
 	}
      eptb->update(0); 
      eptb->time_scrolled (NULL); //89294 7/23/04  eptb->get_segframe(0) );
    }
}

void show_patdebug_editor ( Widget, XtPointer, XtPointer )
{
  XtUnmanageChild( hwForm );
  XtManageChild( pdForm );
  fix_menu_toolbars (EDITOR_PDEBUG);
  current_holder = patdebug_holder; /// this will be our focus point for the active object.
  if (current_holder)
    {
      BaseSymbol *current_obj = current_holder->get_object();
      if ( current_obj )
	{
	  SharedMemory::lock shmLock;
	  XmTextFieldSetString( ActiveObject, 
                           (char *)(current_obj->GetName()?current_obj->GetName(): "") );
	}
      else XmTextFieldSetString( ActiveObject, (char *)"" );
    }
  else XmTextFieldSetString( ActiveObject, (char *)"" );
  if ( one_time_only == False )
    {
      char *option = NULL; // 2-5-94 VG
      if ( option = XGetDefault( gcm->get_display(), "patternDebugTool", "Toolbar1" ) )   
	{
	  if ( option[0] == '1' // opened
	       || option[0] == 'o' || option[0] == 'O' )  //Open
	    Toolbarx->max_toolbar(TB_STANDARD );
	  else if ( option[0] == '0'    // close
		    || option[0] == 'c' || option[0] == 'C')   //lose
	    Toolbarx->min_toolbar(TB_STANDARD );
	}
      
      if ( option = XGetDefault( gcm->get_display(), "patternDebugTool", "Toolbar2" ) )  
	{
	  if ( option[0] == '1' // opened
	       || option[0] == 'o' || option[0] == 'O' )  //Open
	    Toolbarx->max_toolbar(TB_DIGITAL_TOOL );
	  else if ( option[0] == '0'    // close
		    || option[0] == 'c' || option[0] == 'C' ) //lose
	    Toolbarx->min_toolbar(TB_DIGITAL_TOOL );
	}
      
      if ( option = XGetDefault( gcm->get_display(), "patternDebugTool", "Toolbar3" ) )  
	{
	  if ( option[0] == '1' // opened
	       || option[0] == 'o' || option[0] == 'O') //Open
	    Toolbarx->max_toolbar(TB_EXECUTE );
	  else if ( option[0] == '0'    // close
		    || option[0] == 'c' || option[0] == 'C' ) //lose
	    Toolbarx->min_toolbar(TB_EXECUTE );
	}
      else if ( Toolbarx->state_toolbar(TB_EXECUTE) < EvmTOOLBAR_MAX )
	Toolbarx->max_toolbar(TB_EXECUTE);
      
      if ( option = XGetDefault( gcm->get_display(), "patternDebugTool", "Toolbar4" ) )  
	{
	  if ( option[0] == '1' // opened
	       || option[0] == 'o' || option[0] == 'O' ) //Open
	    Toolbarx->max_toolbar(TB_PATTERN );
	  else if ( option[0] == '0'    // close
		    || option[0] == 'c' || option[0] == 'C' ) //lose
	    Toolbarx->min_toolbar(TB_PATTERN );
	}
      one_time_only = True;
    }
}


void fix_obj_update_buttons()
{ 
  if ( eptb )
    { 
      pd_model *pmod = eptb->get_model();
      if ( pmod)
	{
	  EVO_PatternDebug *pdo = pmod->get_patterndebug();
	  if ( pdo )
	    {
	      if ( pdo->ObjectUpdateNeeded() ) // needs '*' in the objupdate button string
		{
		  if ( wuz_dirty < 1 ) // the button strings dont have '*'
		    {                  // put it in.
		      change_motif_label ( peUpdateButton, "Update Hardware*"); 
		      change_motif_label ( objUpdateTB, "Update Hardware*"); 
		      wuz_dirty = 1;
		    }
		}
	      else // button strings dont need '*'
		{
		  if ( wuz_dirty > 0 ) // the button strings have '*'
		    {                  // remove it
		      change_motif_label ( peUpdateButton, "Update Hardware"); 
		      change_motif_label ( objUpdateTB, "Update Hardware"); 
		      wuz_dirty = 0;
		    }
		}
	    }
	}
    }
}


void make_pattern_exec()
{
    Cardinal ac = 0;
    Arg      args[20];
    Cardinal cdc = 0;
    
    // hnalband: SPR149390 - removed the UDIG tab
    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNshadowThickness, 2); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;   
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;  
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++; 
    supaWindow = XmCreateScrolledWindow(supaForm, (String)"supaWindow", args, ac);
    XtManageChild(supaWindow);
    
    ac = 0;
    supaSheet = XtCreateManagedWidget("supaSheet", spreadsheetWidgetClass,
                                       supaWindow, args, ac);
    
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    XtSetArg(args[ac], XmNheight, 167); ac++;
    supaVsb = XmCreateScrollBar(supaWindow, (String)"supaVsb", args, ac);
    XtManageChild(supaVsb);
    
    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 583); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    supaHsb = XmCreateScrollBar(supaWindow, (String)"supaHsb", args, ac);
    XtManageChild(supaHsb);
    //tab_manager->insert_tab( 0, "VLSI", supaWindow ); // insert a new tab name, child       
     
/*  //AA. commented, bring dialog to one tab
    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNshadowThickness, 2); ac++;
    msdWindow = XmCreateScrolledWindow(manager, (String)"msdWindow", args, ac);
    XtManageChild(msdWindow);
    
    ac = 0;
    msdSheet = XtCreateManagedWidget("msdSheet", spreadsheetWidgetClass,
                                       msdWindow, args, ac);
    
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    XtSetArg(args[ac], XmNheight, 167); ac++;
    msdVsb = XmCreateScrollBar(msdWindow, (String)"msdVsb", args, ac);
    XtManageChild(msdVsb);
    
    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 583); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    msdHsb = XmCreateScrollBar(msdWindow, (String)"msdHsb", args, ac);
    XtManageChild(msdHsb);
    //AA. tab_manager->insert_tab( 1, "MSDI", msdWindow ); // insert a new tab name, child       
 */
}

void fix_execute_buttons_looping( bool looping)
{
  if (looping) {
    // disable execut buttons while looping
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 8); // execute
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 10); //update
      SetSensitive ( peUpdateButton, False); 
      SetSensitive ( peExecuteButton, False); 
 }
  else {
    // re-enable the execut buttons
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 8); // execute
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 10); //update
      SetSensitive ( peUpdateButton, True); 
      SetSensitive ( peExecuteButton, True); 
  }
}

void fix_execute_buttons ( int16 at_state ) // 6-24-03 VG
{
  fix_obj_update_buttons();
  if ( at_state == EV_TP_NT_BREAK || at_state == EV_TP_CADENCE_BREAK )
    {
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 8); // execute
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 9); // halt
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 10); //update
      //   if (XtIsRealized(peBox))
	{
	  SetSensitive ( peUpdateButton, True); 
	  SetSensitive ( peHaltButton, True); 
	  SetSensitive ( peExecuteButton, True); 
	}
    }
  else if (at_state == EV_TP_NT_RESET || at_state == EV_TP_NT_STARTLIBCOMPILE) // not at at breakpoint, disable them
    {
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 8); // execute
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 9); // halt
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 10); //update
      //  if (XtIsRealized(peBox))
	{
	  SetSensitive ( peUpdateButton, False); 
	  SetSensitive ( peHaltButton, False); 
	  SetSensitive ( peExecuteButton, False); 
	}
    }
  else if ( at_state == EV_END_OF_TEST || at_state == EV_TP_NT_ENDLIBCOMPILE) // this happens at a breakpoint AND EOT
    {
      SharedMemory::lock shmLock;
      if ( !EV_CURTP->AtBreakPoint() )
	{
	  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 8); // execute
	  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 9); // halt
	  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 10); //update
	  //  if (XtIsRealized(peBox))
	    {
	      SetSensitive ( peUpdateButton, False); 
	      SetSensitive ( peHaltButton, False); 
	      SetSensitive ( peExecuteButton, False); 
	    }
	}
    }
}

void fix_menu_toolbars ( int which_editor ) // 9-24-02 VG
{
  int hasobj = False;
  
  if ( which_editor == EDITOR_PDEBUG ) // pattern debug editor
    {
      if ( patdebug_holder->get_object() != NULL ) hasobj = True; // changes some states 
      SetSensitive ( newButton, True );
      SetSensitive ( openPatternDebugButton, True );
      SetSensitive ( renameButton, hasobj?True:False );
      SetSensitive ( cloneButton,  hasobj?True:False );
      SetSensitive ( deleteButton, hasobj?True:False );
      SetSensitive ( loadButton, False );
      SetSensitive ( saveButton, False );
      SetSensitive ( printButton, True );
      SetSensitive ( undoButton, False);
      SetSensitive ( redoButton, False);
      SetSensitive ( editCutButton, False);
      SetSensitive ( editCopyButton, False);
      SetSensitive ( editPasteButton, False);
      SetSensitive ( commentButton, hasobj?True:False );
      SetSensitive ( findButton, hasobj?True:False ); //99744 
      SetSensitive ( displaySubMenu, False);
      SetSensitive ( toolbarSubMenu, True);
      SetSensitive ( viewsiteButton, True);
      SetSensitive ( formulaBarButton, False );
      SetSensitive ( statusBarButton, True );
      // SetSensitive ( timePerScreenButton, False ); 
      SetSensitive ( zoomSinButton, True );
      SetSensitive ( zoomSoutButton, True );
      SetSensitive ( scrollSleftButton,  True );
      SetSensitive ( scrollSrightButton, True );
      SetSensitive ( scrollSupButton, True );
      SetSensitive ( scrollSdownButton, True );
      SetSensitive ( all00Button, True );
      SetSensitive ( nextFPinButton, hasobj?True:False );
      SetSensitive ( prevFPinButton, hasobj?True:False );
      SetSensitive ( nextFCycleButton, hasobj?True:False );
      SetSensitive ( prevFCycleButton, hasobj?True:False );

      SetSensitive ( gotoCountButton, hasobj?True:False );
      SetSensitive ( gotoPinButton, hasobj?True:False );
      SetSensitive ( viewMenuAutoBest, True ); //121194 
      SetSensitive ( viewMenuSingleHeightPattern, True );

      Toolbarx->disable_bar_entry ( TB_STANDARD, 0); // new
      Toolbarx->disable_bar_entry ( TB_STANDARD, 1);  // open
      Toolbarx->enable_bar_entry ( TB_STANDARD, 2);  // print 
      Toolbarx->disable_bar_entry ( TB_STANDARD, 4); // cut
      Toolbarx->disable_bar_entry ( TB_STANDARD, 5); // copy
      Toolbarx->disable_bar_entry ( TB_STANDARD, 6); // paste
      Toolbarx->disable_bar_entry ( TB_STANDARD, 11); // comments
      Toolbarx->enable_bar_entry ( TB_STANDARD, 12); // save geo
      Toolbarx->disable_bar_entry ( TB_STANDARD, 14); // zoomin
      Toolbarx->disable_bar_entry ( TB_STANDARD, 15); // zoomout
      
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 0); // editot
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 1); // pd ed 
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 3); // act obj butt
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 4); // act obj text
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 6); // display omb
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 8); // execute
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 9); // halt
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 10); //update
      
      //Toolbarx->disable_bar_entry ( TB_EXECUTE, 0); // viewing 
      //Toolbarx->enable_bar_entry ( TB_EXECUTE, 1); // tps text
      Toolbarx->enable_bar_entry ( TB_EXECUTE, 0); // zoom in
      Toolbarx->enable_bar_entry ( TB_EXECUTE, 1); // zoom out
      Toolbarx->enable_bar_entry ( TB_EXECUTE, 2); // best
      
      if ( hasobj )
	{
	  Toolbarx->enable_bar_entry ( TB_PATTERN, 2);  // nextpin 
	  Toolbarx->enable_bar_entry ( TB_PATTERN, 3);  // prevpin
	  Toolbarx->enable_bar_entry ( TB_PATTERN, 4);  // nextcount
	  Toolbarx->enable_bar_entry ( TB_PATTERN, 5);  // prev count 
	  Toolbarx->enable_bar_entry ( TB_EXECUTE, 7); // colsetup
	  Toolbarx->enable_bar_entry ( TB_EXECUTE, 8); // patexec 
	  Toolbarx->enable_bar_entry ( TB_EXECUTE, 9); // goto count
	}
      else
	{
	  Toolbarx->disable_bar_entry ( TB_PATTERN, 2); //  nextpin  
	  Toolbarx->disable_bar_entry ( TB_PATTERN, 3); //  prevpin 
	  Toolbarx->disable_bar_entry ( TB_PATTERN, 4); //  nextcount 
	  Toolbarx->disable_bar_entry ( TB_PATTERN, 5); //   prev count 
	  Toolbarx->disable_bar_entry ( TB_EXECUTE, 7); // colsetup
	  Toolbarx->disable_bar_entry ( TB_EXECUTE, 8); // patexec 
	  Toolbarx->disable_bar_entry ( TB_EXECUTE, 9); // goto count
	}
    }
  else if ( which_editor == EDITOR_HW ) // setup editor
    {
      // if ( ->get_object() != NULL ) hasobj = True; // changes some states
      SetSensitive ( newButton, True );
      SetSensitive ( openPatternDebugButton, True );
      SetSensitive ( renameButton, hasobj?True:False );
      SetSensitive ( cloneButton, hasobj?True:False );
      SetSensitive ( deleteButton, hasobj?True:False );
      SetSensitive ( loadButton,True );
      SetSensitive ( saveButton, False );
      SetSensitive ( printButton, True );
      SetSensitive ( editCutButton, hasobj?True:False );
      SetSensitive ( editCopyButton, hasobj?True:False );
      SetSensitive ( editPasteButton, hasobj?True:False );
      SetSensitive ( findButton, hasobj?True:False ); //99744 
      SetSensitive ( displaySubMenu,True );
      SetSensitive ( toolbarSubMenu,True );
      SetSensitive ( timePerScreenButton, False );
      SetSensitive ( viewsiteButton, True);
      SetSensitive ( formulaBarButton,True  );
      SetSensitive ( statusBarButton, True );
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
      SetSensitive ( viewMenuAutoBest, False ); //121194 
      SetSensitive ( viewMenuSingleHeightPattern, False );
     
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
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 4); // act obj butt
      Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 5); // act obj text
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 7); // display omb
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 9); // execute
      Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 10); // halt
      
      //Toolbarx->disable_bar_entry ( TB_EXECUTE, 0); // viewing 
      //Toolbarx->disable_bar_entry ( TB_EXECUTE, 1); // tps text
      //Toolbarx->disable_bar_entry ( TB_EXECUTE, 3); // 1cyc
      Toolbarx->disable_bar_entry ( TB_EXECUTE, 0); // zoom in
      Toolbarx->disable_bar_entry ( TB_EXECUTE, 1); // zoom out
      Toolbarx->disable_bar_entry ( TB_EXECUTE, 2); // all
      //Toolbarx->disable_bar_entry ( TB_EXECUTE, 6); // goto cyc
      //Toolbarx->disable_bar_entry ( TB_EXECUTE, 7); // info
    }
}

/*
 * FUNCTION:    UpdateStatus
 * PURPOSE:     Display the message in the status area of the tool
 */
void UpdateStatus(const char * msg) 
{
  if (idashboard)
    idashboard->SetMessage ( msg  );   
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );   
}

void establish_patdebug_context ( char *new_name )
{
  SharedMemory::lock shmLock;
  TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "establish_context(%s)", new_name );
  EVO_PatternDebug *pdo = NULL;
  
  if ( pdo  = ( EVO_PatternDebug*) TR_FindSymbol ( new_name, EV_PATTERN_DEBUG ) )
    patdebug_holder->object_change_tool_own ( (BaseSymbol *)pdo );
  else // name dont exist
    {

    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

      pdo = new (BASE_SHMINFO) EVO_PatternDebug ( new_name );

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we want the flow tool
                                                         // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

      patdebug_holder->object_change_tool_own ( (BaseSymbol *)pdo );
    }
}

void got_pdebug_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;     // get semaphore
   char *string = NULL;
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   set_watch_cursor();
   establish_patdebug_context ( string );
   if ( XtIsManaged(pdForm) )
	XmTextFieldSetString( ActiveObject, string );
   XtFree ( string );
   UpdateStatus ( "Loaded PatternDebug object" );  // 8-4-93 VG
   reset_tool_cursor ();
}

void ClearPatDebug()
{
  if (eptb)
  {
      pd_model *pmod = eptb->get_model();
      if ( pmod )
      {
          pmod->set_patterndebug ( NULL );
          if ( hfx )
              hfx->set_object( NULL );
          SetPatternExecView(NULL);
      }
      if(hwmsSheet)
          hwmsSheet->set_object(NULL);
  }
  XmTextFieldSetString( ActiveObject, (char *)"" );
  fix_menu_toolbars ( EDITOR_PDEBUG );
  app_kickit(False);
  UpdateStatus ( "Cleared Pattern Debug object" );  // 8-4-93 VG
}

void load_patdebug ( BaseSymbol *basesymbol_ptr ) // 8-6-93 VG, from pseq_motif
{
  SharedMemory::lock shmLock;
  BaseSymbol *current_obj = patdebug_holder->get_old_object();
  //  fprintf ( stderr, "load_patdebug(%X) enter, current = %X \n", basesymbol_ptr, current_obj );  

  // If these result to true, then we want to clear the information since we are no longer
  // in remote debug
  if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
  {
    current_obj = NULL;
    ClearPatDebug();
    // if (eptb)
    // {
    //     pd_model *pmod = eptb->get_model();
    //     if ( pmod )
    //     {
    //         pmod->set_patterndebug ( NULL );
    //         if ( hfx )
    //             hfx->set_object( NULL );
    //         SetPatternExecView(NULL);
    //     }
    //     if(hwmsSheet)
    //         hwmsSheet->set_object(NULL);
    // }
    // XmTextFieldSetString( ActiveObject, (char *)"" );
    // fix_menu_toolbars ( EDITOR_PDEBUG );
    // app_kickit(False);
    // UpdateStatus ( "Cleared Pattern Debug object" );  // 8-4-93 VG
    return;
  }

  if ( current_obj == basesymbol_ptr && basesymbol_ptr != NULL) // same object, just freshen up a bit
    {
      app_kickit(False);
      return;
    }
  
  if ( current_obj )
    {
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_patdebug ( 0x%X ) current_wft = 0x%X",
		  basesymbol_ptr, current_obj );
      if ( current_obj->AmIRegistered() )
	current_obj->UnRegister (); // unregister object
    }
  
  if ( basesymbol_ptr == NULL )  // no context, clear everything
    {      
      current_obj = NULL;
      ClearPatDebug();
    }
  else // new context
    {
      EVO_PatternDebug *pdo = (EVO_PatternDebug * )basesymbol_ptr;
      pdo->Register();  // register object
      XmTextFieldSetString( ActiveObject, (char *)(pdo->GetName()?pdo->GetName(): "") );
      if (eptb)
	{
	  pd_model *pmod = eptb->get_model();
	  if ( pmod)
	    {
	      pmod->set_patterndebug ( pdo );
 	      if ( hfx )
		hfx->set_object( pmod->get_user_setup() );
        if(hwmsSheet)
        {
          hwmsSheet->set_object(pdo);
        }
        SetPatternExecView(pdo);
#if 0 // TBD -- remove if SetPatternExecView is working ok        
	      if ( pef)
		pef->set_object( pdo );
          if (mef)
          mef->set_object( pdo );
#endif          
	    }// else fprintf ( stderr, "load_patdebug(%X) pmod is NULL\n", basesymbol_ptr );
	}// else fprintf ( stderr, "load_patdebug(%X) eptb is NULL\n", basesymbol_ptr );
      fix_menu_toolbars ( 2 );
      app_kickit(False);
    }
  TR_DEBUG0 ( LWF_TOOL, BIT_8, 0, "exit load_patdebug()" );
}

void load_hw ( BaseSymbol *basesymbol_ptr ) // 8-6-93 VG, from pseq_motif
{
   SharedMemory::lock shmLock;
   TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "load_hw( 0x%X )", basesymbol_ptr );
   BaseSymbol *current_obj = patdebug_holder->get_object();
   if ( current_obj )
     {
       TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_patdebug ( 0x%X ) current_wft = 0x%X",
		   basesymbol_ptr, current_obj );
       if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
     }
   
   if ( basesymbol_ptr == NULL )  // no context, clear everything
     {
       // TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, 
       // "load_patdebug ( 0x%X ) current_obj = 0x%X, clearing context",
       // basesymbol_ptr, current_obj );
       
       current_obj = NULL;
       if ( XtIsManaged(hwForm) )  XmTextFieldSetString( ActiveObject, (char *)"" );
       fix_menu_toolbars ( EDITOR_HW );
       UpdateStatus ( "Cleared Hardware object" );  // 8-4-93 VG
     }
   else // new context
     {
       // EVW_WFCapture *wfc = ( EVW_WFCapture* )basesymbol_ptr;
       fix_menu_toolbars ( EDITOR_HW );
     }
   TR_DEBUG0 ( LWF_TOOL, BIT_8, 0, "exit load_hw()" );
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
   TR_DEBUG0( LWF_TOOL, BIT_0, 0, "patternDebugTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( LWF_TOOL, BIT_0, 0, "patternDebugTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( LWF_TOOL, BIT_0, 0, "patternDebugTool -shmptr, parent_comm = 0x%X", parent_comm );
         }
         if (strcmp (argv[arg_count], LOAD_TAG ) == 0 ) // capture name 6-17-02 VG
	   {
	     arg_count++;
	     TR_DEBUG2 ( LWF_TOOL, BIT_0, 0, "patternDebugTool option %s %s",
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
   gcm->change_window_cursor( XtWindow(patternDebugW), GCM_CURSOR_0 );  // 8-6-93 VG
   XFlush( gcm->get_display() );
}

void reset_tool_cursor ()
{
   XUndefineCursor( XtDisplay(patternDebugW), XtWindow (patternDebugW) );
   XFlush( XtDisplay(patternDebugW) );
}

void dump_enVision() // 7-29-93 VG deletes enVision related objects
{
   TR_DEBUG0( LWF_TOOL, BIT_2, 0, "dump_enVision()" );
   BaseSymbol *current_obj = NULL;
   if ( patdebug_holder )
   {
      SharedMemory::lock shmLock;
      current_obj = patdebug_holder->get_object();
      TR_DEBUG1( LWF_TOOL, BIT_2, 0, "dump_enVision() patdebug = 0x%X", current_obj );
      if ( current_obj )
        if ( current_obj->AmIRegistered() )
          current_obj->UnRegister (); 
   }
   if ( hw_holder )
   {
      SharedMemory::lock shmLock;
      current_obj = hw_holder->get_object();
      TR_DEBUG1( LWF_TOOL, BIT_2, 0, "dump_enVision() hw = 0x%X", current_obj );
      if ( current_obj )
        if ( current_obj->AmIRegistered() )
          current_obj->UnRegister (); 
   }
   {
     SharedMemory::lock shmLock;
     if(EV_CURTP)EV_CURTP->UnRegister(); // to catch breakpoint changes... 5-7-03 VG
  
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
       parent_comm = NULL;
     }    
   }
   if(pmcache)delete pmcache;  // 08-26-2004 91722 MEM
   pmcache = NULL;
   if ( paneHc != None && mainWindow) XFreeCursor ( XtDisplay(mainWindow), paneHc );  // 08-26-2004 91722 MEM
   paneHc = None;
   if ( paneVc != None ) XFreeCursor ( XtDisplay(panedWindow), paneVc ); 
   paneVc = None;

   TR_DEBUG0( LWF_TOOL, BIT_2, 0, "dump_enVision() dumped SA comms" );
   TR_DEBUG0( LWF_TOOL, BIT_2, 0, "dump_enVision() dumped array comms" );
   //if ( ltx_map != None) XmDestroyPixmap ( XtScreen(ltxLabel), ltx_map );

   if (gcm){ delete gcm; gcm = NULL; }
   if (patdebug_holder){ delete patdebug_holder; patdebug_holder = NULL; }
   if (hw_holder){ delete hw_holder; hw_holder = NULL; }
   if (load_file) delete [] load_file; load_file = NULL; 
   if (global_sheet) { delete global_sheet; global_sheet = NULL; }
   if (scope_sheet) { delete scope_sheet; scope_sheet = NULL; }
   if (pb_sheet) { delete pb_sheet; pb_sheet = NULL; }
   if (hfx) { delete hfx; hfx = NULL; }
   if (pef) { delete pef; pef = NULL; }
   if (fhelp){delete fhelp;fhelp = NULL;} // 100195 5-21-2005 MEM

   if (idashboard) delete idashboard; idashboard = NULL; // 86643
   if (idialogcontext ) delete idialogcontext; idialogcontext = NULL; // 86643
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

   // fprintf(stderr, "exit_tool_really patternDebugTool %d and %d\n", 
   //             (int)DisplayP, (int)WindowID);

#ifdef BOB_STANDS_ALONE
    extern void remove_shmem( int );
#endif /* STANDALONE */

    TR_DEBUG0( LWF_TOOL, BIT_1, 0, "exit_tool_really()" );
    static int exit_tool_sema = 0;
    
    if (!exit_tool_sema && DisplayP) {// 08-26-2004 91722 MEM
      exit_tool_sema = 1;
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
          delete swtest;
          swtest = NULL;
      }

      if (patternDebugW) {// 08-26-2004 91722 MEM
          // stop listening client message event handling function
          // we cannot accept incoming messages when we are shutting down.
          XtRemoveEventHandler ( patternDebugW, NoEventMask, TRUE,  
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
        dump_enVision();
#ifdef BOB_STANDS_ALONE 
        remove_shmem( tr_sp->tcid );
#endif /* STANDALONE */
      }
      if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
      // 08-26-2004 91722 MEM
      tmp_display = NULL;
      if (DisplayP) XCloseDisplay(DisplayP); 
      DisplayP = NULL;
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
  TR_DEBUG1 ( LWF_TOOL, BIT_3, 0, "make_version_dialog() version_dialog = 0x%X", version_dialog  );
  if ( version_dialog == NULL )
  {
     char* szAboutText = GetVersionString("patternDebugTool");

     if(szAboutText == NULL)
         return;

     Arg wargs[2];

     version_dialog = XmCreateMessageDialog( mainWindow, (String)"versionDialog", NULL, 0 );

     XmString mess = XmStringCreateSimple ( szAboutText );
     XtSetArg ( wargs[0], XmNmessageString, mess );
     XtSetValues ( version_dialog, wargs, 1 );
     XmStringFree ( mess );
     XtUnmanageChild(XmMessageBoxGetChild( version_dialog, XmDIALOG_HELP_BUTTON));

     delete[] szAboutText;
  }
  XtManageChild ( version_dialog );
}


void custom_fail_response( int16 , int16 )
{
  //fprintf ( stderr, "custom_fail_response()\n" );
  if ( eptb )
    { 
      //// eptb->load_object( NULL ); moved 10-14-03 VG
      pd_model *pmod = eptb->get_model();
      if ( pmod)
	{
      Boolean isSignatureSame = pmod->is_signature_same();
 	  if ( isSignatureSame == False ) // big change
	    {
	      //fprintf ( stderr, "custom_fail_response(), signature changed\n" );
	      XmTextFieldSetString ( setupNameText, (char *)"" );	  
	      pmod->force_setup_change(isSignatureSame); // 118096 02-15-2008 AE 
	      if ( hfx )
		{
		  hfx->set_object( eptb->get_us() ); // update setup dialog box 6-29-04 VG
		  if (XtIsManaged(usetupBox)) // remap the box if up...
		    XtCallCallbacks ( usetupBox, XmNmapCallback, 0 );
		}
  	    }

          eptb->load_object( NULL );
 	  
	  EVO_PatternDebug *pdo = pmod->get_patterndebug();
	  if ( pdo )
	    {
	      EVD_FailData *fd1 = pdo->GetFailData();  // should be const, mark screwed up...
 	      if ( fd1 )
		  fd1->FirstFail(); // rewind it?

	      int results = eptb->seek_view_fails ( -1,-1 );  // find first failing pin
	      if ( results >= 0 ) warn_fpin_not_visualized( results ); // couldnt find pin
	      else if ( results == -1 ) 
		app_kickit(False); // or just redraw
	    }
	}
      if ( XtIsManaged (peBox) )
      {
        RedrawPattenExecView();
      }
    }     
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
      TR_DEBUG9( LWF_TOOL, BIT_1, 0,
		 "patternDebugTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
		 EV_Name_ev_action(message1), message1, message1, message2, message2,
		 message3, message3, message4, message4 );
      pd_model *pmod = NULL;
      if (eptb) {
	 pmod = eptb->get_model();
      }

      switch (message1)
        {
	case EV_DISPLAY_SITE_CHANGE : // multisite work
	  {
	    TR_DEBUG1 ( LWF_TOOL, BIT_18, 0, "patternDebugTool client message EV_DISPLAY_SITE_CHANGE (%d)", 
			EV_CURTP->GetDisplayableSite() );
	    if(enVision_site_locked()) break;	// ignore if we're locked
	    extern void ChangeSiteID( ev_SiteNumber );
	    ChangeSiteID( EV_CURTP->GetDisplayableSite() );
	  }
	break;
	case EV_CURSOR_CHANGE :
	  reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
	  break;
	case EV_WFCAPTURE : // which also happens on renames, genius.
	  if ( XtIsManaged (completionBox) )
	    XtUnmanageChild ( completionBox ); // is this where it goes? 8-15-94 VG  
	  break;
	case EV_GLOBAL_REFRESH :
	  reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
    {
        // we want to force a reload of the current object displayed
        patdebug_holder->object_change_tool_own(patdebug_holder->get_object());
        display_close_dialog();
    }
	  break;

	case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
        display_close_dialog();
    else
    {
        if (message2 == EV_BEGIN_ACTIONS)
          {
            if (patdebug_holder->get_object())
        {
          char *oname = XmTextGetString ( ActiveObject ); // get name out of tool, the object  
          if ( oname ) overlay_object_name = strdup(oname); // save name for reload
          patdebug_holder->clear_object_reference(); // 8-5-94 VG
                      if (!pmod->get_lookup_status()) {
            UpdateStatus ( "Overlaying object, it will be reloaded upon completion." );
                      }
          XmTextFieldSetString( ActiveObject, (char *)"" );
          set_watch_cursor();
          if (eptb)
            {
              pd_model *pmod = eptb->get_model();
              if ( pmod )
          {
            pmod->set_patterndebug ( NULL );
            if ( hfx )
              hfx->set_object( NULL );
                  if(hwmsSheet)
                  {
                    hwmsSheet->set_object(NULL);
                  }
                  SetPatternExecView(NULL);
    #if 0 // TBD -- remove if SetPatternExecView is working ok
                if ( pef)
              pef->set_object(  NULL );
                  if (mef)
                    mef->set_object( NULL );
    #endif               
          }
            }
          if (oname) XtFree((char*)oname );
        }
          }
        else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
          {
            if ( overlay_object_name != NULL )
        {
          BaseSymbol *temp_pd = NULL;
          SharedMemory::lock shmLock;
          temp_pd = TR_FindSymbol ( overlay_object_name );
          if ( temp_pd )
            patdebug_holder->object_change_comm_own ( temp_pd );
          if (overlay_object_name) free (overlay_object_name);
          overlay_object_name = NULL;
          reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
                      if (!pmod->get_lookup_status()) {
            UpdateStatus ( "Done with object overlay operation." );  
          }
        }
          }
    }
	  break;
	case EV_CHANGE :
	  TR_DEBUG0( LWF_TOOL, BIT_3, 0, "EV_CHANGE client message" );
	  {
        if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
            display_close_dialog();
        else
        {
            if ( parent_comm != NULL )   // check for EV_Comm object present
            {
                SharedMemory::lock shmLock;
                BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
                if ( new_obj )
                {
                    TR_DEBUG1 ( LWF_TOOL, BIT_1, 0,"client_message_handler() parent_comm entry object = 0x%X", new_obj );
                    if ( new_obj->GetType() == EV_PATTERN_DEBUG )
                    {
                        if (!pmod->get_lookup_status())
                            UpdateStatus ( "Changing object ..." );
                        patdebug_holder->object_change_comm_own ( new_obj );
                    }
                }
            }
        }
	  }
	  break;
	case EV_TP_DELETE :  // SHUTDOWN TOOL
	case EV_QUIT :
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
                  if (!pmod->get_lookup_status()) {
		     UpdateStatus ( buf1 ); 
                  }
                }
            }
	  break;
	case EV_CHANGE_USER_MODE : // for WFDataLog compare, 9-29-94 VG
	  {  
	    // message 2 = cycle
	    // message 3 = pgid
	    // message 4 = stream type
#ifdef HACKHACKHACK
	    seek_position ( message2, message3, (EVW_WFCStreamType)message4 );
#endif
	  }
	break;
	
	case EV_PATTERN_DEBUG:
	  { 
	    // 	    fprintf ( stderr, "EV_PATTERN_DEBUG %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)\n", 
	    // 		      EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2, 
	    // 		      message2,  message3,  message3,  message4,  message4 ) ;
	    
	    //wtf is going on here ...
	  }
	break;
	
	case -1 : // a message from mark....
	  {
	    TR_DEBUG4( LWF_TOOL, BIT_3, 0, "client message from mark %x,%x,%x,%x",
		       message1, message2, message3, message4 );
      if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
          display_close_dialog();
      else
      {
          if (eptb)
          {
              pd_model *pmod = eptb->get_model();
              if ( pmod)
              {
                  EVO_PatternDebug *pdd = pmod->get_patterndebug();
                  if ( pdd )
                  {
                      if (message2 == (int16)EVD_FlagApplyStatus)
                      {
                          reset_tool_cursor();

                          // it was decided that we should automatically request a read when
                          // we are finished with the apply.
                          sendReadFlags( pdd );
                          if (!pmod->get_lookup_status())
                              UpdateStatus ( pdd->GetMessageStr(message4) );
                      }

                      if(message2 ==(int16)EVD_FlagReadStatus)
                      {
                          reloadHwmsDialog( );
                          if (!pmod->get_lookup_status())
                              UpdateStatus ( pdd->GetMessageStr(message4) );
                          reset_tool_cursor();
                      }

                      if (( message2 == (int16)EVD_StatusMessage ) &&  !pmod->get_lookup_status())
                          UpdateStatus ( pdd->GetMessageStr(message4) );
                      if (message2 == (int16)EVD_ExecPatStatus )
                      { // NFails in 3rd param 
                          fix_execute_buttons_looping(false);
                          if ( XtIsManaged (peBox) )
                          RedrawPattenExecView();

                          if (message3 == 0)
                              app_kickit(True);
                          if (!pmod->get_lookup_status())
                              UpdateStatus ( pdd->GetMessageStr(message4) );
                      }

                      if (message2 == (int16) EVD_ColFailsStatus )
                      { // NFails in 3rd param 
                          custom_fail_response( message3, message4 );
                          update_single_row_execution();
                          if (!pmod->get_lookup_status())
                              UpdateStatus ( pdd->GetMessageStr(message4) );
                      }
                      if (message2 == (int16) EVD_ObjUpdateStatus )
                      { // boolean in 3rd param - for what?
                          if ( XtIsManaged (peBox) )
                          RedrawPattenExecView();

                          app_kickit(False);
                          if (!pmod->get_lookup_status())
                              UpdateStatus ( pdd->GetMessageStr(message4) );
                      }
                      if((message2 == (int16) EVD_ErrorMessage ) && !pmod->get_lookup_status()) 
                          UpdateStatus ( pdd->GetMessageStr(message4) );

                      if ((message2 == (int16) EVD_WaveformReadComplete) && !pmod->get_lookup_status()) 
                          app_update_response();
                  }
              }
          }
      }
	  }  
	break;
	case EV_TEST_PROG :
	  {
      if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
          display_close_dialog();
      else
      {
          switch(message2)
          {
              case EV_TP_NT_RESET :
              case EV_END_OF_TEST :
                  fix_execute_buttons( message2 );
                  wuz_break = -1; // clear this so if they return to the same
                  // breakpoint, the auto_brake doesnt get fooled
                return;
              case EV_TP_NT_BREAK :
              case EV_TP_CADENCE_BREAK :
                  fix_execute_buttons( message2 );
                  // message4 = 1 when the message to remove the breakpoint is sent.
                  // Only want to create the breakpoint when message4 == 0.
                  if (message4 == 0)
                  auto_brake(True); // 118311 03-12-2008 AE - arg added
              break;
              case EV_TP_NT_SHOW_STATE:  
                  if ( message3 == EV_TP_CADENCE_BREAK ) // complete cadence breakpoint notification 
                  {                                    // 8/16/06 VG
                      fix_execute_buttons( message3 );
                      auto_brake(True); // 118311 03-12-2008 AE - arg added
                  }
              break;
              case EV_TP_NT_STARTLIBCOMPILE: // compile has started 
              case EV_TP_NT_ENDLIBCOMPILE: // compile has completed 
              {
                  fix_execute_buttons( message2 );
              }
          break;
          }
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
static const char *ptextColor[] =       { "#000000", "#FFFFFF" }; //GCM_COLOR_0 orig = black
static const char *pborderColor[] =     { "#BBBBBB", "#eedfcc" }; //GCM_COLOR_1 orig = black
static const char *preadOnlyColor[] =   { "#B6AEA6", "#B6AEA6" }; //GCM_COLOR_2 orig = lt gray
static const char *pcellSelectColor[] = { "#F3AE00", "#F3CE77" }; //GCM_COLOR_3 orig = orangish
static const char *pfailColor[] =       { "#FF2222", "#FF690F" }; //GCM_COLOR_4 orig = redish
static const char *pdrive[] =           { "#00FF00", "#22801E" }; //GCM_COLOR_5 orig = lt green
static const char *pcompare[] =         { "#FFFF00", "#f8fffF" }; //GCM_COLOR_6 orig = yellow
static const char *pexpect[] =          { "#00BFFF", "#96478f" }; //GCM_COLOR_7 orig = lt blue
static const char *presponse[] =        { "#CDC1C5", "#717171" }; //GCM_COLOR_8 orig = lt brown 
static const char *ppinLines[] =        { "#444444", "#78478f" }; //GCM_COLOR_9 orig = black
static const char *ppinText[] =         { "#0DC105", "#78478f" }; //GCM_COLOR_10 orig = dk green
static const char *pperiodLines[] =     { "#CD0105", "#78478f" }; //GCM_COLOR_11 orig = dk red
static const char *ptimeLines[] =       { "#7C7C83", "#78478f" }; //GCM_COLOR_12 orig = dk blue
static const char *pheaderText[] =      { "#8C8C83", "#78478f" }; //15 orig = pinkish
static const char *waveBack[] =         { "#000000", "#EFEFEF" };  // "#e5e5e5e5e5e5" }; //16 
static const char *Seg_0[] =            { "#9C5D80", "#54424C" }; //17 
static const char *Seg_1[] =            { "#559E55", "#4D6E4D" }; //18 
static const char *Seg_2[] =            { "#5A5AB8", "#474773" }; //19 
static const char *Seg_3[] =            { "#59ABA8", "#4A7C7A" }; //20 
static const char *Seg_4[] =            { "#969627", "#757527" }; //21 
static const char *Seg_5[] =            { "#A35E14", "#7D4C18" }; //22 
static const char *pframelines[] =      { "#8888ee", "#CB8800" }; //23 
static const char *ssHeadings[] =       { "#C0C0C0", "#C0C0C0" }; //26
static const char *dspsend[] =          { "#5D2700", "#C0C0C0" }; //27
static const char *seldspsend[] =       { "#FF5117", "#CCCCCC" }; //28
static const char *regsend[] =          { "#136187", "#D0D0D0" }; //29
static const char *selregsend[] =       { "#EC3680", "#DDDDDD" }; //30

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
   TR_DEBUG3 ( LWF_TOOL, BIT_7, 0, "initalize_gcm( 0x%X, 0x%X, %s", dpy, wid, program_string );
   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   WindowID = wid;
   DisplayP = dpy;
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )  // set up the basics first ...
   {
     int look = DARK_LOOK; // LIGHT_LOOK; add black OR white wfdatalog display
     
//      if ( look == LIGHT_LOOK ) // make wave area whiteish
//        {
// 	 Pixel bg = XWhitePixel( dpy,0); // "#e5e5e5e5e5e5"
// 	 XtVaSetValues ( waveArea, XmNbackground, bg, NULL );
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
		       pborderColor[look], "cellBorderColor", program_string,GCM_WHITE );
     gcm->init_color( GCM_COLOR_2, gcm->get_display(), gcm->get_cmap(),
		      preadOnlyColor[look], "readOnlyColor", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_3, gcm->get_display(), gcm->get_cmap(),
		      pcellSelectColor[look], "cellSelect", program_string, GCM_BLACK ); //cellSelectColor
     gcm->init_color( GCM_COLOR_4, gcm->get_display(), gcm->get_cmap(),
		      pfailColor[look], "failColor", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_5, gcm->get_display(), gcm->get_cmap(),
		      pdrive[look], "drive", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_6, gcm->get_display(), gcm->get_cmap(),
		      pcompare[look], "compare", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_7, gcm->get_display(), gcm->get_cmap(),
		      pexpect[look], "scope", program_string, GCM_WHITE );
     //		      pexpect[look], "expect", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_8, gcm->get_display(), gcm->get_cmap(),
		      presponse[look], "response", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_9, gcm->get_display(), gcm->get_cmap(),
		      ppinLines[look], "pinLines", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_10, gcm->get_display(), gcm->get_cmap(),
		      ppinText[look], "pinText", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_11, gcm->get_display(), gcm->get_cmap(),
		      pperiodLines[look], "periodLines", program_string, GCM_WHITE );
     gcm->init_color( GCM_COLOR_12, gcm->get_display(), gcm->get_cmap(),
		      ptimeLines[look], "timeLines", program_string, GCM_WHITE );
     gcm->init_color( G_HTEXT, gcm->get_display(), gcm->get_cmap(),
		      pheaderText[look], "headerText", program_string, GCM_WHITE ); // 4-16-94 VG
     gcm->init_color( G_PSEG0, gcm->get_display(), gcm->get_cmap(),
		      Seg_0[LIGHT_LOOK], "Segment 0", program_string, GCM_WHITE );
     gcm->init_color( G_PSEG1, gcm->get_display(), gcm->get_cmap(),
		      Seg_1[LIGHT_LOOK], "Segment 1", program_string, GCM_WHITE );
     gcm->init_color( G_PSEG2, gcm->get_display(), gcm->get_cmap(),
		      Seg_2[LIGHT_LOOK], "Segment 2", program_string, GCM_WHITE );
     gcm->init_color( G_PSEG3, gcm->get_display(), gcm->get_cmap(),
		      Seg_3[LIGHT_LOOK], "Segment 3", program_string, GCM_WHITE );
     gcm->init_color( G_PSEG4, gcm->get_display(), gcm->get_cmap(),
		      Seg_4[LIGHT_LOOK], "Segment 4", program_string, GCM_WHITE );
     gcm->init_color( G_PSEG5, gcm->get_display(), gcm->get_cmap(),
		      Seg_5[LIGHT_LOOK], "Segment 5", program_string, GCM_WHITE );
     gcm->init_color( G_WSEG0, gcm->get_display(), gcm->get_cmap(),
		      Seg_0[DARK_LOOK], "Segment0w", program_string, GCM_WHITE );
     gcm->init_color( G_WSEG1, gcm->get_display(), gcm->get_cmap(),
		      Seg_1[DARK_LOOK], "Segment1w", program_string, GCM_WHITE );
     gcm->init_color( G_WSEG2, gcm->get_display(), gcm->get_cmap(),
		      Seg_2[DARK_LOOK], "Segment2w", program_string, GCM_WHITE );
     gcm->init_color( G_WSEG3, gcm->get_display(), gcm->get_cmap(),
		      Seg_3[DARK_LOOK], "Segment3w", program_string, GCM_WHITE );
     gcm->init_color( G_WSEG4, gcm->get_display(), gcm->get_cmap(),
		      Seg_4[DARK_LOOK], "Segment4w", program_string, GCM_WHITE );
     gcm->init_color( G_WSEG5, gcm->get_display(), gcm->get_cmap(),
		      Seg_5[DARK_LOOK], "Segment5w", program_string, GCM_WHITE );
     gcm->init_color( G_FRAME, gcm->get_display(), gcm->get_cmap(),
		      pframelines[look], "frameLines", program_string, GCM_WHITE );
     gcm->init_color( G_COLRO, gcm->get_display(), gcm->get_cmap(),
		      "#666666", "colReadOnly", program_string, GCM_WHITE );
     gcm->init_color( G_SELFAIL, gcm->get_display(), gcm->get_cmap(),
		      "#f1cc66", "SelectFail", program_string, GCM_WHITE );
     gcm->init_color( G_SSHEAD, gcm->get_display(), gcm->get_cmap(),
		      ssHeadings[look], "headingBackground", program_string, GCM_WHITE );//ssHeadings
     gcm->init_color( G_DSPSEND, gcm->get_display(), gcm->get_cmap(),
		      dspsend[look], "DSPSend", program_string, GCM_WHITE );
     gcm->init_color( G_SELDSP, gcm->get_display(), gcm->get_cmap(),
		      seldspsend[look], "SelectDSPSend", program_string, GCM_WHITE );
     gcm->init_color( G_REGSEND, gcm->get_display(), gcm->get_cmap(),
		      regsend[look], "RegSend", program_string, GCM_WHITE );
     gcm->init_color( G_SELREG, gcm->get_display(), gcm->get_cmap(),
		      selregsend[look], "SelectRegSend", program_string, GCM_WHITE );
     gcm->init_color( G_HEADING, gcm->get_display(), gcm->get_cmap(),
		      "#DBECFC", "headingBackground", program_string, GCM_WHITE );
     gcm->init_color( G_RPT, gcm->get_display(), gcm->get_cmap(),
		      "#777788", "RepeatColor", program_string, GCM_WHITE );
     gcm->init_color( G_WBG, gcm->get_display(), gcm->get_cmap(),
		      "#000000", "waveBack", program_string, GCM_BLACK ); 
     gcm->init_color( G_PBG, gcm->get_display(), gcm->get_cmap(),
		      "#FFFFFF", "patBack", program_string, GCM_WHITE ); 
      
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
     XSetDashes( gcm->get_display(), (GC)gcm->get_GC(4), 0, time_line, 2 );  // time grad lines
     XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(4), 0, LineSolid, CapProjecting, JoinMiter );  // 3-22-94 VG
     XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(5), 0, LineSolid, CapProjecting, JoinMiter );
     XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(6), 0, LineOnOffDash, CapProjecting, JoinMiter );
     XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( GCM_COLOR_12 ) );  // used to be 8 4-20-94 VG
     XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( GCM_COLOR_8 ) );  // 8-5-93 VG

     gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon ); 
     gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow ); 
     gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow ); 

     ro_pixel = gcm->get_color( GCM_COLOR_2 );

     recalc_contrasting_fg(); // taken from binTool, this one is more focused 131029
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
  // global_tsb->app_update_draw_list();

  //121194 and fix up the widgets ...
  XmToggleButtonSetState ( viewMenuAutoBest, AutoBestSize->GetValue(), false );
  XmToggleButtonSetState ( viewMenuSingleHeightPattern, AutoVectorMode->GetValue(), false );
}

void precreate_toolbars () // create toolbars before manage to eliminate flashing.
{
   SetUpToolbars();
}


void enVisionInitialization ( const char *local_program_name )
{
//prof_startup.add_profile ( "enVisionInitialization entered" );

    TR_DEBUG1( LWF_TOOL, BIT_0, 0, "enVisionInitialization( %s ) ", local_program_name );
    DisplayP = XtDisplay(patternDebugW);
    WindowID = XtWindow(patternDebugW);  // form comms, client msgs
    XmMainWindowSetAreas( mainWindow, menuBar, NULL, NULL, NULL, mainForm );  // make bx uifs work properly ....

    AutoBestSize = new int_resource(PRO_INT_CLASS, "autoBestSize","1","1");  // 121194
    AutoVectorMode = new int_resource(PRO_INT_CLASS, "autoVectorView","0","0");  // 121194    

    initalize_gcm ( DisplayP, WindowID, local_program_name );  // generic gcm initialization
//prof_startup.add_profile ( "ei gcm inited" );
    
    {
      SharedMemory::lock shmLock;
      EV_CURTP->Register(); // to catch breakpoint changes... 5-7-03 VG
    }

    if ( paneHc == None ) // create new cursor for sashes
      paneHc = XCreateFontCursor (XtDisplay(swapWindow), XC_sb_v_double_arrow );
    
    pmcache = new pm_cache ( WindowID, DisplayP );
    
    // set up the icon PatternDebug icon
    EV_SetToolXpmIcon( patternDebugW, "PatternDebug.xpm");

    EV_SetIconTitle( patternDebugW, local_program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());
    EV_SetToolTitle(XtWindow( patternDebugW), XtDisplay( patternDebugW),
		    local_program_name, tr_sp->tshost,
                   tr_sp->tcid, EV_CURTP->GetProgNumber(),
                   EV_CURTP->GetDisplayableSite());

    XtUnmanageChild(mainWindow);
    idashboard = new evm_dashboard ( mainWindow, "ltx.bm" ); // 86643
    XtManageChild(mainWindow);
    XtVaSetValues(mainWindow,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);

    gcm->change_window_cursor ( XtWindow(patternDebugW), GCM_CURSOR_0 );  // 8-6-93 VG

/*
    dump_selection_box_items ( , XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_HELP_BUTTON,0 );
    dump_selection_box_items ( , XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON,0,0 );
    dump_selection_box_items ( , XmDIALOG_HELP_BUTTON, 0,0,0 );
    dump_selection_box_items ( , XmDIALOG_HELP_BUTTON, XmDIALOG_CANCEL_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL);
    XtManageChild ( XmSelectionBoxGetChild ( , XmDIALOG_APPLY_BUTTON ));
*/

    dump_selection_box_items ( pinAttribBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
    XtManageChild ( XmSelectionBoxGetChild ( pinAttribBox, XmDIALOG_APPLY_BUTTON ) ); // 6-9-94 VG
#ifdef HACKHACKHACK
    XtAddCallback(pinAttribBox, XmNokCallback, ok_pinattrib, NULL);
    XtAddCallback(pinAttribBox, XmNapplyCallback, ok_pinattrib, NULL);
#endif

    dump_selection_box_items ( resolutionSpecBox, XmDIALOG_HELP_BUTTON, 0, 0, 0 );
    dump_selection_box_items ( levelsSpecBox, XmDIALOG_HELP_BUTTON, 0, 0, 0 );
    dump_selection_box_items ( levelsSpecBox2, XmDIALOG_HELP_BUTTON, 0, 0, 0 );	// 2-10-2000 EH add for scopeFrame
    dump_selection_box_items ( unmergeBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( gotoCycleBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( streamBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( gotoRowBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( timePerScreenBox, XmDIALOG_HELP_BUTTON, 0,0,0 );
    dump_selection_box_items ( rowHeightBox, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_HELP_BUTTON, 0 );
    dump_selection_box_items ( rowInfoBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON );
    dump_selection_box_items ( headerAttribBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
    dump_selection_box_items ( eventAttribBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0); // 9-22-94 VG
    dump_selection_box_items ( markerBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0);    dump_selection_box_items ( markerBox, XmDIALOG_OK_BUTTON, XmDIALOG_APPLY_BUTTON, 0, 0);  //LTXun25642 

    Widget mlist = XmSelectionBoxGetChild ( streamBox, XmDIALOG_LIST ); 
    XtVaSetValues( mlist, XmNselectionPolicy, XmEXTENDED_SELECT, NULL);//XmMULTIPLE_SELECT, NULL);
    Widget ulist = XmSelectionBoxGetChild ( unmergeBox, XmDIALOG_LIST );
    XtVaSetValues( ulist, XmNselectionPolicy, XmEXTENDED_SELECT, NULL);// XmMULTIPLE_SELECT, NULL);

    make_pattern_exec();

//prof_startup.add_profile ( "ei dialogs inited" );

    Cardinal ac = 0;
    Arg      args[256];

 //    Pixel    bg=0, fg=1;
//     XtVaGetValues( mainWindow, XmNbackground, &bg, XmNforeground, &fg, NULL );
    //   XtVaSetValues( statusText, XmNbackground, bg, NULL );

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, hwhsb ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, hwvsb ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, hwCommandText ); ac++;
    hardwareEditor = new HardwarePage ( args, ac, hwSheet, NULL );

//     SharedUndoList.RegisterUndoMenuItem(undoButton);
//     SharedUndoList.RegisterRedoMenuItem(redoButton);
        

    hw_holder = new evm_noname ( mainWindow ); // 4-8-93 
    hw_holder->set_tool_exit_function( exit_tool_really_func );
    hw_holder->set_tool_load_function ( load_hw ); 

    patdebug_holder = new evm_pdname ( mainWindow ); // 4-8-93 
    patdebug_holder->set_tool_exit_function( exit_tool_really_func );
    patdebug_holder->set_tool_load_function ( load_patdebug ); 
#ifdef WERE_NOT_REALLY_HOSED
    patdebug_holder->set_tool_delo_function ( delete_anon_object ); 
#endif
    current_holder = (evm_noname*)patdebug_holder;

    XtAddEventHandler ( patternDebugW, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    idialogcontext = new EV_DialogContext(mainWindow); // create the dialog object

    SharedMemory::lock shmLock; 

    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	pat_comm = commholder->alloc_comm (parent_comm, WindowID,EVC_pattern); 
        dt_comm = commholder->alloc_comm (parent_comm,  WindowID,EVC_device);
	if (dt_comm) // sets custom data type for custom_data !!!! VG 4-9-91
	  dt_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );
	expr_comm = commholder->alloc_comm (parent_comm,  WindowID,EVC_expr);
	if (expr_comm)
	  expr_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );
        wfc_comm = commholder->alloc_comm (parent_comm,  WindowID,EVC_wfcell);
	if ( wfc_comm )
	  wfc_comm->set_object_type ( EV_WAVEFORM_TABLE );  // not!
	wft_comm = commholder->alloc_comm (parent_comm,  WindowID,EVC_waveform);
	if(wft_comm)
	  wft_comm->set_object_type ( EV_WAVEFORM_TABLE );
      }
    ////prof_startup.add_profile ( "ei comms inited" );

    xdef_dialog = evm_create_xdefault_dialog ( patternDebugW, gcm, local_program_name, (XtCallbackProc)update_capture_display );
    // void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
    evm_add_xdefault_resource( AutoVectorMode ); // 121194
    evm_add_xdefault_resource( AutoBestSize ); // 121194
    evm_initialize_xdefault_list ();

    char *pdoption = NULL; // 121194 read xdefs for current values
    pdoption = AutoBestSize->ProcessXdefaults( gcm->get_display(), local_program_name );
    if ( pdoption ) 
      {
	AutoBestSize->SetCurrentValue( pdoption );
	AutoBestSize->UpdateData();
      }
    pdoption = AutoVectorMode->ProcessXdefaults( gcm->get_display(), local_program_name );
    if ( pdoption ) 
      {
	AutoVectorMode->SetCurrentValue( pdoption );
	AutoVectorMode->UpdateData();
      }
    // and fix up the widgets ...
    XmToggleButtonSetState ( viewMenuAutoBest, AutoBestSize->GetValue(), false );
    XmToggleButtonSetState ( viewMenuSingleHeightPattern, AutoVectorMode->GetValue(), false );

 
    // make pdform for pw, sb
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    //  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
    pdForm = XmCreateForm(swapWindow,
			  (String)"pdForm",
			  args, 
			  ac);
    XtManageChild(pdForm);
   
//    ac = 0;
//     XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
//     XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
//     XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
//     XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
//     XtSetArg(args[ac], XmNbottomOffset, 2); ac++;
//     XtSetArg(args[ac], XmNheight, 16); ac++;
//     XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
//     pdhScrollBar = XmCreateScrollBar( pdForm,
// 					    "horizontalScrollBar",
// 					    args, 
// 					    ac);
//     XtManageChild(pdhScrollBar);
    
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomOffset, 5); ac++;
    pdWindow = XmCreatePanedWindow(pdForm,
				      (String)"pdWindow",
				      args, 
				      ac);
    XtManageChild(pdWindow);

    // 103094 08-26-2005 MEM - begin
    Dimension height = 0;
    XtVaGetValues(panedWindow, XmNheight, &height, NULL);
    XtVaSetValues( panedWindow, 
                   XmNsashHeight, height,
                   XmNsashWidth, 10, 
                   XmNsashIndent, 0, NULL ); 

    // val's special paned window sash resizer
    XtAddEventHandler ( panedWindow, StructureNotifyMask, False, 
                        (XtEventHandler)ev_sash_handler, (XtPointer)NULL );  

    if ( paneVc == None ) // create new cursor for sashes
    {
        paneVc = XCreateFontCursor (XtDisplay(panedWindow), XC_sb_h_double_arrow );
    }

#if 0
    // this is commented out b/c you can't install the cursor unless the
    // sash has a window. Since the sashes we're interested in are in the
    // setup window which hasn't been realized, this can't happen.
    // leaving this commented out so that val can deal w/ it along with
    // the duplicate pdWindow issue.

    Widget *children = NULL;  // this section of code changes CREATED sash cursors. It will not
    int ww = 0, num_children; // get the uncreated ones... maybe have to do something on child manages.
    XtVaGetValues ( panedWindow, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
    for( ww=0; ww<num_children; ww++)
    {
        if (( children[ww] ) 
            && ( XmIsSash( children[ww]) )
            && ( XtWindow (children[ww]) ))
        {
            XDefineCursor ( XtDisplay(panedWindow), XtWindow (children[ww]), paneVc );
        }
    }
#endif
    // 103094 08-26-2005 MEM - end

    pdmodel = new pd_model;
   
    eptb = new pd_controller;
    eptb->set_pane_widget ( pdWindow );
    eptb->init_undo (undoButton, redoButton );
    eptb->set_model ( pdmodel);
    

    if (global_sheet == NULL) {
        global_sheet = new sug_frame();
        XtVaSetValues ( globalsSheet,
                spreadsheetNinterface, global_sheet,
                spreadsheetNtextEntryWidget, NULL,
                NULL );
        }

    if (scope_sheet == NULL) {
        scope_sheet = new scope_frame();
        XtVaSetValues ( scopeSheet,
                spreadsheetNinterface, scope_sheet,
                spreadsheetNvScrollBar, scopeVsb, 
                spreadsheetNtextEntryWidget, NULL,
                NULL );
        }

    if (hfx == NULL)
      {
	hfx = new header_frame();
	XtVaSetValues ( usetupSheet,
			spreadsheetNinterface, hfx,
			spreadsheetNhScrollBar, usetupHsh,
			spreadsheetNvScrollBar, usetupVsb, 
			spreadsheetNtextEntryWidget, NULL,
			NULL );
      }
    if (pb_sheet == NULL)
      {
	pb_sheet  = new pin_bus_frame();
	XtVaSetValues ( upinSheet,
			spreadsheetNinterface, pb_sheet,
			spreadsheetNhScrollBar, upinHsb,
			spreadsheetNvScrollBar, upinVsb, 
			spreadsheetNtextEntryWidget, NULL,
			NULL );
	pb_sheet->set_pmod (pdmodel);
      }

    if ( hfx ) // tell it the pin_bus sheet so it
      {         // can control it
       hfx->set_pin_editor(pb_sheet);
       hfx->set_level_editor ( scope_sheet );
       hfx->set_global_editor (global_sheet );
     }

    if ( pef == NULL )
      {
	pef = new pe_frame();
 	XtVaSetValues ( supaSheet,
 			spreadsheetNinterface, pef,
 			spreadsheetNhScrollBar, supaHsb,
 			spreadsheetNvScrollBar, supaVsb, 
            spreadsheetNplainFont, gcm->get_font (GCM_CELL_FONT),
            spreadsheetNheadingFont, gcm->get_font (GCM_CELL_FONT),
            spreadsheetNboldHeadingFont, gcm->get_font (GCM_CELL_FONT),             
 			spreadsheetNtextEntryWidget, NULL,
 			NULL );
      }
    if ( mef == NULL )
    {
    /* mef = new me_frame();
    XtVaSetValues ( msdSheet,
            spreadsheetNinterface, mef,
            spreadsheetNhScrollBar, msdHsb,
            spreadsheetNvScrollBar, msdVsb, 
            spreadsheetNplainFont, gcm->get_font (GCM_CELL_FONT),
            spreadsheetNheadingFont, gcm->get_font (GCM_CELL_FONT),
            spreadsheetNboldHeadingFont, gcm->get_font (GCM_CELL_FONT),            
 			spreadsheetNtextEntryWidget, NULL,
 			NULL );*/ //AA.
      }
    if(hwmsSheet == NULL)
    {
      hwmsSheet = new HwmsSheet();
      XtVaSetValues(hwmsFlagsSheet, 
                    spreadsheetNinterface, hwmsSheet,
                    spreadsheetNplainFont, gcm->get_font (GCM_CELL_FONT),
                    spreadsheetNheadingFont, gcm->get_font (GCM_CELL_FONT),
                    spreadsheetNboldHeadingFont, gcm->get_font (GCM_CELL_FONT),            
                    spreadsheetNtextEntryWidget, NULL,NULL );
    }



    if ( parent_comm != NULL )   // check for EV_Comm object present
    {
      show_patdebug_editor ( NULL,NULL,NULL);  
      parent_comm->set_child_top_wid (WindowID);     // pop magic 6-19-92 VG
      parent_comm->register_child (WindowID);        // register child for window notifies
      parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
      BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
      if ( object_ptr != NULL )
        {
	  TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0, "paren comm object = 0x%X", object_ptr );
	  patdebug_holder->object_change_comm_own ( object_ptr );
	}
      else
        {
	  TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "paren comm has no -shmptr." );
	  if ((EV_CURTP -> GetExecNestLevel () > 1 ) ||       // if at a breakpoint and no object
	      (EV_CURTP -> GetCadenceExecNestLevel () > 1 ))  // is passed in, create one. 6-5-96 VG
	    { 
	      TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "create brkpoint anon object" );
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly

	      EVO_PatternDebug *hw2 = new(BASE_SHMINFO) EVO_PatternDebug;
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

	      patdebug_holder->object_change_tool_own ( (BaseSymbol *)hw2 );
            }
        }

      eptb->add_segframe( 0 ); // make a view

      // 103094 08-26-2005 MEM moved to above
 
      auto_brake(False); // see if were at a breakpoint we havent been to before // 118311 03-12-2008 AE  - arg added
      
      objUpdateTB = Toolbarx->get_toolbar_widget( TB_DIGITAL_TOOL, 10);             //update  

      if ( EV_CURTP->AtBreakPoint() ) // do execute button states
	fix_execute_buttons( EV_TP_NT_BREAK );
      else // gray out, were not at a breakpoint
	fix_execute_buttons( EV_TP_NT_RESET );
    }
    else // tool brought up in debugger/standalone
    {
      show_patdebug_editor ( NULL,NULL,NULL);  
      if ((EV_CURTP -> GetExecNestLevel () > 1 ) ||       // if at a breakpoint and no object
	  (EV_CURTP -> GetCadenceExecNestLevel () > 1 ))  // is passed in, create one. 6-5-96 VG
        {
	  TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "create brkpoint anon object" );
 
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

	  EVO_PatternDebug *hw2 = new(BASE_SHMINFO) EVO_PatternDebug;
    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                       // Note that we're sort of hacking this but, we want the flow tool
                                                       // to reread the subflow when this message is recieved
    XFlush(gcm->get_display());            // now flush that message out quickly

	  patdebug_holder->object_change_tool_own ( (BaseSymbol *)hw2 );
	}
      eptb->add_segframe( 0 ); // make a view

      auto_brake(False); // see if were at a breakpoint we havent been to before // 118311 03-12-2008 AE  - arg added

      objUpdateTB = Toolbarx->get_toolbar_widget( TB_DIGITAL_TOOL, 10); //update  
      if ( EV_CURTP->AtBreakPoint() ) // do execute button states
	fix_execute_buttons( EV_TP_NT_BREAK );
      else // gray out, were not at a breakpoint
	fix_execute_buttons( EV_TP_NT_RESET );
    }

    reset_tool_cursor();

    if (toolbar) {
       // 118880 02-25-2008 AE - tidy up the layout - it's not always correct on Linux
       XtUnmanageChild(toolbar); 
       XtManageChild(toolbar);
    }

    // If we are in a protected program and in non-remote debug, pop up dialog and exit tool
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
        display_close_dialog();
}


void ExecPatternExecView(EVD_Command comm)
{
    EVO_PatternDebug *pdd = NULL;
    SharedMemory::lock shmLock; 
    // what kind is this?

    if ( pef) //AA.
    {
        pdd = pef->get_object();
    }        
   
    if (pdd)
    {
      if ( pdd->ExecuteCommand (comm )) 
        {
          set_watch_cursor();
	  // dis-enable the execute buttons
	  fix_execute_buttons_looping(true);

        }
    }
}    
void HaltPatternExecView()
{
    EVO_PatternDebug *pdd = NULL;

    if ( pef) //AA.
    {
        pdd = pef->get_object();
    }  

    if (pdd)
    {
      pdd->Halt(); 

      // re-enable the execute buttons
      fix_execute_buttons_looping(false);
    }
}


void RedrawPattenExecView()
{
    SharedMemory::lock shmLock; 
    
    if ( pef)
    { 
        pef->RedrawAll();
    }
}

void SetPatternExecView(EVO_PatternDebug * pdd) 
{
    SharedMemory::lock shmLock; 
    // what kind is this?

    if ( pef)
    {
        pef->set_object(  pdd );   
        pef->RedrawAll();
    }
}
