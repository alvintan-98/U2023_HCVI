////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
//    History
//    R7.0 RHJ 98/05/29 LTXsj21262 modified overrideToUi() to set the right value //
//                                 to the override toggle button                  //

////////////////////////////////////////////////////////////////////////////////////
// This file initializes enVision specific UI objects after BX gets done.
#define SEMICON_1998 1
#define SENTINAL_ICON_NAME   "enVision.pm"

#include <mtplib/mtp_client.hxx>
#include <FlowSheet.hxx>
#include <CalibrationSheet.hxx>
#include <SpecSheet.hxx>
#include "bfWindow.hxx"
#include "bfConnector.hxx"
#include "palWindow.hxx"
#include <DoubleClick.hxx>
#include "tool_frames.hxx"
#include "findTestGroupSubFlow.h"

#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

#include <tool_swto.hxx>
extern SwFlowObject* swtest;

// MEM 146032 01-15-2013 changed to a more generic stop listening flag. In this mode, we don't queue any messages
bool b_stop_listening = false;

// precacl good contrasting fg colors for bin(all) colors in a
// static array, with black and white as the render colors. 130662
#define MAX_CCOLOR GCM_MAX_COLORS // the real max number is...
static int good_fg[MAX_CCOLOR];

// SPR 136036
extern UpdateMode _updateMode;

// SPR 137595
int _pasteItemsCount = 0;

// SPR152146, tasatrya, 2/27/2014
extern bool g_selectNodeAfterPaste;
extern std::vector<EVO_FlowNode*> copiedFlowNodesVector;
extern std::vector<bfLabel*> copiedLabels;

#ifdef SEMICON_1998
char_list *test_semicon = NULL;  // list of test names
char_list *icon_semicon = NULL;  // list of icon (ph) names
#endif
EVX_SESSION_TYPE envisionSessionType = EVX_NO_SESSION_TYPE;
EV_Comm_Container *commholder =NULL; // 88214 9/21/04 VG
Time delta_click = 200;
extern bfWindow *graphicsObj;
extern void saveSubFlowPos( EVO_SubFlow *);
pm_cache *pmcache = NULL; // 7-9-98 evo_icon replacement VG
Gcm *gcm                         = NULL;
palWindow *paletteWindow	 = NULL;
EV_Comm *parent_comm             = NULL;
evm_flowname *flow_holder          = NULL; // AOH, 8-6-93 VG
evm_flowname *subflow_holder       = NULL; // 1-27-95  VG
int_resource *ArcPixels          = NULL; // LTXun02509 4-15-99 VG
char * g_selected_flowname       = NULL; // 144665 2012-10-03 MEM so we can find out if selected flownode exists
int_resource *NumOfPorts         = NULL;
int_resource *ViewState          = NULL;
double_resource *ScaleSize       = NULL;
EV_Comm *ide_comm                = NULL;
EV_Comm *expr_comm               = NULL;
EV_Comm *bin_comm                = NULL;
EV_Comm *spec_comm               = NULL;
EV_Comm *levels_comm             = NULL;  // 4-6-96 VG
EV_Comm *pinstate_comm           = NULL; // 4-6-96 VG
EV_Comm *funccall_comm			 = NULL; // 7-18-11 MKS
Pixmap ltx_bm_pixmap             = None;
ev_SiteNumber siteNumber         = 1; //12-23-94mft ev_NoSite; // global
evm_multimenu *menu_control = NULL;  // 1-24-95 VG
static int tbs_in                = 0;  // 0 = "test", 1 = "Next Breakpoint"   1-27-94 VG
int blink_rate = 650;  // semicon95
boolean reset_program = False;
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
static char * overlay_flow_name = NULL;  // 107440 2006-05-03 MEM
CalObjectDlog * calSelectionDialog = NULL;
MajorIdDlog * majorIdDlog = NULL;
ModeSettingsDlog *modeSettingDialog = NULL;
int_resource *TooltipDuration = NULL; // 131274
Widget m_cutwarn = NULL; // 138994 ask cut dialog
Widget m_cutask = NULL; // 138994 ask cut dialog support
int_resource *askCutQuestion = NULL; //  138994 ask cut support
extern UTL_MomentoGroup * m_momentoGroupStore; // 145836 new class to handle the cut/copy/paste
extern FindTestGroupSubFlow gFindTGSF;	//SPR143462, tasatrya, 11/19/2013
//SPR150513 Lidia 20.01.2014
Widget startpointwarn = NULL;
Widget startpointask = NULL;
int_resource *askStartPointQuestion = NULL;

int g_last_mouse_pop_x = 0;
int g_last_mouse_pop_y = 0;

extern SpreadSheet * spreadsheet;
extern ResultsSheet * resultsheet;
extern CalibrationSheet * calsheet;
extern SpecSheet * specsheet;
extern evm_multimenu *menu_control_sheet;
extern int inserting_object;  // 3-25-95 VG
extern XtAppContext context;
extern XtWorkProcId procID;  // from wft_motif 3-25-95 VG

extern void build_icon_list(); // in enVisionInit.cxx, 3-25-95 VG
void load_subflow_into_tool ();
extern void apply_scale_changes(Widget, XtPointer, XtPointer );
extern void manage_findTestGroupSubFlowDialog();	//SPR143462, tasatrya, 11/19/2013

int TypeAutoLink; // Type of automatic Link 3-31-95 VG
Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void initalize_gcm ( Display *, Window, const char * );
void exit_tool_really(int sig = 0);
void initialize_sheet();
void init_sheet_menu();
void delete_anon_flow(); // val_SUSTAINING_79759
void delete_anon_subflow(); // val_SUSTAINING_79759
void clear_canvas_view(); // 8-14-98 VG
void load_subflow_into_tool(); // 10-12-98 VG
void set_selected_subflow ( EVO_SubFlow *subf ); // 1-11-95 VG
void map_subflow_list ( EVO_Flow *flow );

// palette stuff
//Widget LoadPalette( Widget father, char *name );
//void do_it_all();
void subflow_menu_action ( Widget, XtPointer, XtPointer );  // in flow_support.cxx
void tool_cleanup();
void load_new_flow ( BaseSymbol *basesymbol_ptr ); // 1-4-94 VG in flow_support.cxx
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void client_message_handler( Widget widget, XtPointer client_data, XEvent *event ); // 1-17-95 VG
void ChangeSiteID( ev_SiteNumber );
void debug_dump_all(); // Happy Birthday Roger, 1-23-95 VG
void cancel_lib_selection ( Widget, XtPointer data, XEvent *event );
void load_new_subflow ( BaseSymbol *basesymbol_ptr ); // 1-27-95 VG
void trace_selected_subflow();  // 1-10-95 VG
extern void simp_multitrace_subflow(bool updateIcon = false);  // 1-28-95 VG
void do_flownode_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * ); // 1-29-95 VG
void find_exec_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * ); // 1-29-95 VG
void apply_flownode_text_changes();  // 1-23-95 VG
void backup_subflow();  // 2-7-95 VG
void initialize_cats(); // 2-11-95 VG
void collect_text_selection_state();  // 2-21-95 VG
void zap_subflow_stack();   // 2-21-95 VG
void do_background_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * );  // 2-22-95 VG
EVO_SubFlow *get_selected_subflow();
void manage_textTextBox();  // 2-22-95 VG
void manage_textColorBox();  // 2-22-95 VG
float compute_best_autoscale (); // 3-6-95 VG
void suspend_menu_action ( Widget, XtPointer, XtPointer );
void rescan_bins (); // 4-18-95 VG
void do_suspend_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * ); // 4-20-95 VG
void do_arc_menu ( Widget, XtPointer, XtPointer ); // 6-16-95 VG
void manage_textSizeBox();  // 6-16-95 VG
void beautify_subflow(Widget, XtPointer, XtPointer);
extern int text_toggles[ITXT_LAST];  // 2-21-95 VG
bfNode *get_known_flownode (); // caching mechanism 6-9-95 VG
void post_overlay_cleanup (); // 88214

char_list *IconList = NULL; // 3-25-95 VG
int IconNum = 0, atIconNum = -1;
int HadToLoad = False;  // 7-6-95 VG
EVO_FlowNode *lastNode = 0;
static int SentinalIconMode = False;
ProgramValidate *validate_dialog = NULL;
FlavorFinder *flavorFormDialog = NULL;
FlavorFinder *paletteFlavorForm = NULL;
evm_dashboard *idashboard = NULL; // 86643

// 125977 add unison breakpoints to flow
#define WIDGET_HEIGHT 27
#define UBREAK_WIDTH  200
#define opbreakpoint_width 13
#define opbreakpoint_height 16
static unsigned char opbreakpoint_bits[] = {
   0xf8, 0x03, 0xfc, 0x07, 0x06, 0x0e, 0x07, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c,
   0x07, 0x1e, 0x07, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c, 0x07, 0x1c,
   0x07, 0x1e, 0xfe, 0x0f, 0xfc, 0x07, 0xf8, 0x03};
Widget brkField = NULL;
static Widget brkForm = NULL, brkButton = NULL; // unison breakpoint assembly
static Widget brkFinder = NULL; // unison breakpoint finder
Pixmap brk_pixmap = None;  // must free this at end of program.
 // this function is called when the session state
// changes and gui elements must change.
void update_session_state( EVX_SESSION_TYPE sessiontype );

// vsargsya 2014_03_13 SPR 152142
extern std::map< EVO_FlowNode*, TransCounter64> testGroupsEnableExprTransCnt;
void UnRegisterSubFlowTestGroups(EVO_SubFlow* subflow);

/// Update the little VerifyBinStatus label. 03-23-2011 MEM 134275
void UpdateVerifyBinDisplay()
{
  if(verifyBinStatus == NULL || XtParent(verifyBinStatus) == NULL)
  {
    return; // this would be some programming error, but none-the-less you can't update what you don't have
  }

  Widget my_parent = XtParent(verifyBinStatus);
  Pixel bg = 0, fg = 0;
  XtVaGetValues ( my_parent, XmNbackground, &bg, XmNforeground, &fg, NULL );

  if(subflow_holder)
  {
    EVO_SubFlow *current_obj = ( EVO_SubFlow*) subflow_holder->get_object();
    if(current_obj)
    {
      // if mode is disabled, then use the standard background color, text = "Off"
      if (!EV_CURTP->GetModeControlValue(EVG_VerifyBin))
      {
        XmString xmstr[1];
        xmstr[0]=XmStringCreateLtoR( (char *)"Off", XmSTRING_DEFAULT_CHARSET);
        XtVaSetValues(verifyBinStatus, XmNbackground, bg, XmNforeground, fg, XmNlabelString, xmstr[0], NULL );
        XmStringFree( xmstr[0] );
      }
      else //EV_CURTP->GetModeControlValue(EVG_VerifyBin) is true
      {
        // mode is enabled
        if(current_obj->GetVerifyBin())// subflow is not overriding it
        {
          // if mode is enabled and subflow is enabled, then standard background color, text = "Enabled"
          XmString xmstr[1];
          xmstr[0]=XmStringCreateLtoR( (char *)"Enabled", XmSTRING_DEFAULT_CHARSET);
          XtVaSetValues(verifyBinStatus, XmNbackground, bg, XmNforeground, fg, XmNlabelString, xmstr[0], NULL );
          XmStringFree( xmstr[0] );

        }
        else // subflow is overriding it
        {
          // if mode is enabled and subflow is DISABLED, then use dark red color, text = "Disabled"
          XmString xmstr[1];
          xmstr[0]=XmStringCreateLtoR( (char *)"Disabled", XmSTRING_DEFAULT_CHARSET);
          XtVaSetValues(verifyBinStatus, XmNbackground, gcm->get_color(VERIFY_BIN_COLOR), XmNforeground, gcm->get_color(GCM_WHITE), XmNlabelString, xmstr[0], NULL );
          XmStringFree( xmstr[0] );
        }
      }
      return; // don't fall through to the other case
    }
  }
  // if we do not have a subflow loaded, then fall to this
  // if mode is enabled and subflow is enabled, then standard background color, text = "Enabled"
  XmString xmstr[1];
  xmstr[0]=XmStringCreateLtoR( EV_CURTP->GetModeControlValue(EVG_VerifyBin) ? (char *)"Enabled" : (char*)"Off", XmSTRING_DEFAULT_CHARSET);
  XtVaSetValues(verifyBinStatus, XmNbackground, bg, XmNforeground, fg, XmNlabelString, xmstr[0], NULL );
  XmStringFree( xmstr[0] );
}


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

// need this to get the signatures right
void exit_tool_really_func()
{
    exit_tool_really();
}


void ChangeCutDontAsk (Widget, XtPointer, XtPointer call )
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;
  char buffx[10];
  sprintf ( buffx, "%s", (bool)acs->set?"1":"0" );
  //spr:161388 - Klocwork (RNPD.DEREF)
  TR_DEBUG2( FLOW_TOOL,BIT_19,0,"ChangeCutDontAsk(%d) set to %s", acs->set, buffx );
  //TR_DEBUG2( FLOW_TOOL,BIT_19,0,"ChangeCutDontAsk(%d) set to %s", acs?acs->set:-1, buffx );
  askCutQuestion->SetCurrentValue( buffx );
  askCutQuestion->UpdateData();
}

//138994 global service to create the dialog when required
void create_cut_warning()
{
  TR_DEBUG0( FLOW_TOOL,BIT_19,0, "create_cut_warning" );
  Cardinal ac = 0;
  Arg wargs [8];
  if ( m_cutwarn == NULL )
    {
    // 143919 MEM 2012-07-24 ok, you caught me
      m_cutwarn = XmCreateMessageDialog( main_window, (String)"Cut_Exposition", NULL, 0 );
      XmString messS = XmStringCreateLtoR  ((String) "You are about to cut some nodes.\n"
					    "You will lose information if you do\n"
					    "not paste this buffer.\n"
					    "Do you want to continue?" ,
					    XmSTRING_DEFAULT_CHARSET);
      // fix message
      ac = 0;
      XtSetArg ( wargs[ac], XmNmessageString, messS ); ac++;
      XtSetValues ( m_cutwarn, wargs, ac );
      XmStringFree ( messS );

      // create check button
      ac = 0;
      //SPR150513 Lidia 20.01.2014
      messS = XmStringCreateSimple( (char*)"Don't Ask Again For this Session");
      XtSetArg(wargs[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
      XtSetArg(wargs[ac], XmNindicatorType, XmN_OF_MANY); ac++;
      XtSetArg(wargs[ac], XmNlabelString, messS ); ac++;
      m_cutask = XmCreateToggleButton( m_cutwarn,
				       (String) "cutAskToggleButton" /* Fix for -Wwrite-strings */,
				       wargs,
				       ac);
      XtManageChild( m_cutask );
      XtAddCallback ( m_cutask, XmNvalueChangedCallback, (XtCallbackProc)ChangeCutDontAsk, (XtPointer)NULL );
      XtUnmanageChild(XmMessageBoxGetChild( m_cutwarn, XmDIALOG_HELP_BUTTON));
    }
  if (m_cutask)
    XmToggleButtonSetState ( m_cutask, (bool)askCutQuestion->GetValue(), false );
}

//138994 global service to cut a group of nodes
void cut_group_warning( bfWindow *me, XtCallbackProc action_taken ) // 138994
{
  bool hide_dialog = (bool)askCutQuestion->GetValue();
  TR_DEBUG2( FLOW_TOOL,BIT_19,0, "cut_group_warning(0x%X) hide = %d", me, hide_dialog );
  create_cut_warning();
  if ( !hide_dialog ) // let the dialog take the action, if wanted
    {
      XtRemoveAllCallbacks ( m_cutwarn, XmNokCallback );
      XtAddCallback( m_cutwarn, XmNokCallback, (XtCallbackProc)action_taken, (XtPointer)me );
      XtManageChild ( m_cutwarn );
    }
  else // just do the action without show the dialog
    {
      action_taken( NULL, (XtPointer)me, NULL );
    }
}

//SPR150513 Lidia 20.01.2014
void ChangeStartPointDontAsk (Widget, XtPointer, XtPointer call )
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;
  char buffx[10];
  sprintf ( buffx, "%s", (bool)acs->set?"1":"0" );
  //spr:161388 - Klocwork (RNPD.DEREF)
  TR_DEBUG2( FLOW_TOOL,BIT_19,0,"ChangeCutDontAsk(%d) set to %s", acs->set, buffx );
  //TR_DEBUG2( FLOW_TOOL,BIT_19,0,"ChangeCutDontAsk(%d) set to %s", acs?acs->set:-1, buffx );
  askStartPointQuestion->SetCurrentValue( buffx );
  askStartPointQuestion->UpdateData();
}

//138994 global service to cut a node
void cut_node_warning( bfNode *me, XtCallbackProc action_taken ) // 138994
{
    {
        SharedMemory::lock shmLock;
        PrivacyWrapper<EVO_SubFlow> sub = get_selected_subflow();
        if (sub && !sub->IsDisplayAccessAllowed())
        {
            UpdateStatus("Current SubFlow is Set to Private and cannot be Modified");
            return;
        }
    }
  bool hide_dialog = (bool)askCutQuestion->GetValue();
  TR_DEBUG2( FLOW_TOOL,BIT_19,0, "cut_node_warning(0x%X) hide = %d", me, hide_dialog );
  create_cut_warning();
  if ( !hide_dialog ) // let the dialog take the action, if wanted
    {
      XtRemoveAllCallbacks ( m_cutwarn, XmNokCallback );
      XtAddCallback( m_cutwarn, XmNokCallback, (XtCallbackProc)action_taken, (XtPointer)me );
      XtManageChild ( m_cutwarn );
    }
  else // just do the action without showing the dialog
    {
      action_taken( NULL, (XtPointer)me, NULL );
    }
}


// this version just builds the icons now, not using the icon_work_proc.
// contention for the semaphore caused a lot of wasted time.
void build_icon_list() // 3/96 BB
{
  int mid = 0;
  char buff[132];
  EVO_TMMid *midptr = NULL;
  char_list *MidList = NULL; // 3-25-95 VG

  if ( SentinalIconMode ) // LTXun02509 flowTool take awhile to come up...
    {
      pmcache->load_file ( SENTINAL_ICON_NAME, 0 );
      pmcache->set_sentinal_mode( True );
      pmcache->set_sentinal_index(0);
    }

  {
    SharedMemory::lock shmLock;
    IconNum = TR_GetNumOfNames ( EV_MID_TEST_METHOD );    // find all the photos in sm
  }

  HadToLoad = False;  // 7-6-95 VG
  if ( IconNum > 0 )
    {
      MidList = new char_list ( IconNum , OBJECT_NAME_LENGTH );
      {
	SharedMemory::lock shmLock; // scarf the mids...
	TR_GetNameList ( MidList->get_list(), IconNum, OBJECT_NAME_LENGTH, EV_MID_TEST_METHOD );
      }
      sprintf ( buff, "loading %d icons... ", IconNum );
      if (idashboard)
	idashboard->SetMessage ( buff, False );
      for ( mid=0; mid<IconNum; mid++)
	{
	  {
	    SharedMemory::lock shmLock;
	    midptr = (EVO_TMMid *) TR_FindSymbol ( MidList->get_entry(mid), EV_MID_TEST_METHOD );
	  }
	  if ( midptr )
	    {
	      // if ( midptr->GetIconName() )
	      // {
               char path[ 1024 ] = "";
               strcpy( path, midptr->get_dll_path() );
               char* evso = strrchr( path, '/' );
               if( evso && evso[0] ) evso[0] = 0;

	      SharedMemory::lock shmLock;
	      pmcache->load_file ( midptr->GetIconName(), -1, path );
	      //   SharedMemory::lock shmLock;
	      //   if ( ! TR_SymbolExists ( (char*)midptr->GetIconName()))
	      //   {
	      //      (void) new EVO_Icon( (char*)midptr->GetIconName());
	      //      HadToLoad = True;
	      //   }
	      // }
	      if ( mid % 10 == 0 )
		{
		  sprintf ( buff, "loaded %d icons... ", mid );
		  if (idashboard)
		    idashboard->SetMessage ( buff, False );
		}
	    }
	}
      delete MidList;
    }
  if(HadToLoad)
    {
      sprintf ( buff, "done loading %d icons", IconNum  );
      UpdateStatus ( buff );
      //simp_multitrace_subflow();
      HadToLoad = False;
    }
}


void reset_tool_cursor ()
{
   if(XtIsRealized(main_window))
       XUndefineCursor( XtDisplay(main_window), XtWindow (main_window) );
   if(XtIsRealized(iconpaletteSelectionBox))
       XUndefineCursor( XtDisplay(iconpaletteSelectionBox), XtWindow (iconpaletteSelectionBox) );
   if(XtIsRealized(workspacesizeSelectionBox))
       XUndefineCursor( XtDisplay(workspacesizeSelectionBox), XtWindow (workspacesizeSelectionBox) );
   if(XtIsRealized(scaleSelectionBox))
       XUndefineCursor( XtDisplay(scaleSelectionBox), XtWindow (scaleSelectionBox) );
   if(XtIsRealized(alignmentgridSelectionBox))
       XUndefineCursor( XtDisplay(alignmentgridSelectionBox), XtWindow (alignmentgridSelectionBox) );
   if(XtIsRealized(flowstatsSelectionBox))
       XUndefineCursor( XtDisplay(flowstatsSelectionBox), XtWindow (flowstatsSelectionBox) );
   if(XtIsRealized(textdisplaySelectionBox))
       XUndefineCursor( XtDisplay(textdisplaySelectionBox), XtWindow (textdisplaySelectionBox) );
   if(XtIsRealized(calibrationSelectionBox))
       XUndefineCursor( XtDisplay(calibrationSelectionBox), XtWindow (calibrationSelectionBox) );
   //   if(XtIsRealized(setuploopSelectionBox))
   //       XUndefineCursor( XtDisplay(setuploopSelectionBox), XtWindow (setuploopSelectionBox) );
   if(XtIsRealized(versionMessageBox))
       XUndefineCursor( XtDisplay(versionMessageBox), XtWindow (versionMessageBox) );
   if ( XtIsRealized( mainWindow) )
       XUndefineCursor ( XtDisplay( mainWindow), XtWindow (mainWindow ) );  // semicon95

   //SPR143462, tasatrya, 11/19/2013
   if(XtIsRealized(findTestGroupSubFlowSelectionBox))
       XUndefineCursor( XtDisplay(findTestGroupSubFlowSelectionBox), XtWindow (findTestGroupSubFlowSelectionBox) );
   XFlush( XtDisplay(main_window) );
}

void watch_cursor() // 1-27-95 VG
{
   gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_0 );  // 8-6-93 VG
   if(XtIsRealized(iconpaletteSelectionBox))
       gcm->change_window_cursor( XtWindow (iconpaletteSelectionBox), GCM_CURSOR_0 );
   if(XtIsRealized(workspacesizeSelectionBox))
       gcm->change_window_cursor( XtWindow (workspacesizeSelectionBox), GCM_CURSOR_0 );
   if(XtIsRealized(scaleSelectionBox))
       gcm->change_window_cursor( XtWindow (scaleSelectionBox), GCM_CURSOR_0 );
   if(XtIsRealized(alignmentgridSelectionBox))
       gcm->change_window_cursor( XtWindow (alignmentgridSelectionBox), GCM_CURSOR_0 );
   if(XtIsRealized(flowstatsSelectionBox))
       gcm->change_window_cursor( XtWindow (flowstatsSelectionBox), GCM_CURSOR_0 );
   if(XtIsRealized(textdisplaySelectionBox))
       gcm->change_window_cursor( XtWindow (textdisplaySelectionBox), GCM_CURSOR_0 );
   if(XtIsRealized(calibrationSelectionBox))
       gcm->change_window_cursor( XtWindow (calibrationSelectionBox), GCM_CURSOR_0 );
   //   if(XtIsRealized(setuploopSelectionBox))
   //       gcm->change_window_cursor( XtWindow (setuploopSelectionBox), GCM_CURSOR_0 );
   if(XtIsRealized(versionMessageBox))
       gcm->change_window_cursor( XtWindow (versionMessageBox), GCM_CURSOR_0 );

   //SPR143462, tasatrya, 11/19/2013
   if(XtIsRealized(findTestGroupSubFlowSelectionBox))
       gcm->change_window_cursor( XtWindow (findTestGroupSubFlowSelectionBox), GCM_CURSOR_0 );
}

void watch_suspend() // semicon95
{
     watch_cursor();
     gcm->change_window_cursor( XtWindow (mainWindow), GCM_CURSOR_0 );  // 8-6-93 VG
}

void put_object_cursor() // 1-27-95 VG
{
   gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_5 );
   gcm->change_window_cursor( XtWindow (iconpaletteSelectionBox), GCM_CURSOR_5 );
}

void check_test_button_string ( EV_TESTPROGSTATE state )  // 1-27-95 VG
{
  //
  // The first part of this decides what the text should be. We change
  // it to say Next Breakpoint if and only if we're at an envision
  // breakpoint AND we are not already at an enVision breakpoint.
  //
    if ( tbs_in == 0 && state == EV_TP_BREAK )
    {
      // change_motif_label ( testButton, "Next\nBreakpoint" ); // 4-15-93 VG
      XmString xmstr[3];
      xmstr[0]=XmStringCreateLtoR( (char *)"Next\nBreakpoint", XmSTRING_DEFAULT_CHARSET);
      XtVaSetValues( testButton, XmNlabelString, xmstr[0], NULL );
      tbs_in = 1;
      XmStringFree( xmstr[0] );
    }
    else if ( tbs_in == 1 && state != EV_TP_BREAK )//we're not at an envision break point, then
      {

	change_motif_label ( testButton, "Test" ); // 4-15-93 VG
	tbs_in = 0;
      }

    //
    // This second part is added  117647 2008-01-10 MEM
    // The button is enabled if and only if the state != a EV_TP_CADENCE_BREAK
    // Otherwise, if we are at a cadence breakpoint, then the button is greyed out.
    //
    XtSetSensitive(testButton, state != EV_TP_CADENCE_BREAK);

    // in leu of no client messages, update the unison breakpoint state
    // (if necessary). This can be remove once a system is installed. 125977
    if( envisionSessionType == UNISON_SESSION_TYPE )
      {
	UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();
	if (brkField && utl_bset )
	  XmTextFieldSetString(brkField, (char*)utl_bset->GetToolString() );
      }
}

void generic_popup ( Widget, XtPointer data, XEvent *event )
{
  Widget menu_widget = (Widget)data;
  switch ( event->type )
  {
     case ButtonPress:
       if ( event->xbutton.button == 3 )
       {
          XmMenuPosition( menu_widget, ( XButtonPressedEvent *)event); // popup menu pointed to by client data ?
          XtManageChild( menu_widget );
       }
  }
}

void
backgroundMenuCallback ( Widget, XtPointer client_data, XmAnyCallbackStruct *acs ) // 1-24-95 VG
{
extern	bfNode *attempt_object_paste( char *, int, int );
	Window root = Window(), child = Window();
	int root_x = 0, root_y = 0, win_x = 0, win_y = 0;
	unsigned int keys_buttons = 0;
	auto c = graphicsObj->canvas();
    std::intptr_t dataCast = reinterpret_cast<std::intptr_t>(client_data);

  bool subFlowPrivate = false;
  std::string statusUpdate = "";
  {
      SharedMemory::lock shmLock;
      PrivacyWrapper<EVO_SubFlow> subFlow = get_selected_subflow();
      if (subFlow && !subFlow->IsDisplayAccessAllowed())
      {
          statusUpdate = "Current Selected SubFlow is Set to Private and cannot be Modified";
          subFlowPrivate = true;
      }
  }


   switch (dataCast)
   {
      case  2: // zoom in
        if (subFlowPrivate)
        {
            UpdateStatus (statusUpdate.c_str());
            return;
        }
	 graphicsObj->zoomIn();
         break;
      case  3: // zoom out
        if (subFlowPrivate)
        {
            UpdateStatus (statusUpdate.c_str());
            return;
        }
         graphicsObj->zoomOut();
         break;
      case 4: // autofit
      {
        if (subFlowPrivate)
        {
            UpdateStatus (statusUpdate.c_str());
            return;
        }
         graphicsObj->autoFit();
        break;
      }
      case  5: // backup subflows 2-7-95 VG
         backup_subflow(); // 2-7-95 VG
         break;
      case  6: // paste
        if (subFlowPrivate)
        {
            UpdateStatus (statusUpdate.c_str());
            return;
        }
	if(graphicsObj->bufferCanvas())
	{

    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush( XtDisplay(main_window) );// now flush that message out quickly

           graphicsObj->canvas()->pasteFrom(*graphicsObj->bufferCanvas());

        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we do want the flow tool
                                                           // to do any further processing when this message is recieved
        XFlush( XtDisplay(main_window) );// now flush that message out quickly
        }
	else
	  UpdateStatus ("Cut Buffer Empty");
         break;
      case 9: // new label
      {
        if (subFlowPrivate)
        {
            UpdateStatus (statusUpdate.c_str());
            return;
        }
        const char *t = get_fn_dictionary(EMPTY_BACKGROUND);
        char *nt = new char[strlen(t) +1];
        strcpy(nt,t);

        // The problem with using the XQueryPointer, is that the mouse is no longer where the user originally started the
        // create new node task. Instead, the user has manipulated the mouse over the menu button indicating what type of
        // new node they want to create. So, instead of using the results of XQueryPointer, I'm going to use the cached
        // mouse x,y when the user initially did the mouse down for the back ground menu. MEM 2009-02-17 124564
        win_x = g_last_mouse_pop_x;
        win_y = g_last_mouse_pop_y;
        //
        if(win_x < 0 || win_x > 32600 ) win_x = 32600;
        if(win_y < 0 || win_y > 32600) win_y = 32600;
        attempt_object_paste( nt, win_x, win_y );
        if( nt ) delete[] nt;
      }
      break;
      case 10:
      {
          if (subFlowPrivate)
          {
              UpdateStatus (statusUpdate.c_str());
              return;
          }
          extern void manage_iconpaletteDialog();
          manage_iconpaletteDialog();
      }
      break;
   case 11:
        if (subFlowPrivate)
        {
            UpdateStatus (statusUpdate.c_str());
            return;
        }
	   gFindTGSF.GetFindString();
	   gFindTGSF.RefreshFindTestGroupSubFlow(get_known_flownode());
	   manage_findTestGroupSubFlowDialog();
	   break;

      default :
        break;
   }
}
void init_m3_unison_menus()
{
   menu_control->add_menu( FT_MENU_EXEC3, "UnisonNewNodeMenu", (XtCallbackProc)bfWindow::flownodeUnisonNewNodeMenuCallback); // 4-20-95 VG
                                                                 //
   menu_control->add_menu_entry( FT_MENU_EXEC3, XmPUSHBUTTON );  // TestFroup...
   menu_control->add_menu_entry( FT_MENU_EXEC3, XmPUSHBUTTON );  // ConcurrentTestGroup...
   menu_control->add_menu_entry( FT_MENU_EXEC3, XmPUSHBUTTON );  // SubFlow...
   menu_control->add_menu_entry( FT_MENU_EXEC3, XmPUSHBUTTON );  // Bin...
   menu_control->add_menu_entry( FT_MENU_EXEC3, XmPUSHBUTTON );  // Flownode
}

void init_m3_menus(  Widget area )  // 1-24-95 VG
{
   menu_control = new evm_multimenu ( area, FT_MENU_LAST );

   // build the common menus first (everything except exec1 and exec3 menus)
   menu_control->add_menu( FT_MENU_BACKGROUND, "BackgroundMenu", (XtCallbackProc)backgroundMenuCallback );
   menu_control->add_menu( FT_MENU_FLOWNODE, "FlownodeMenu", (XtCallbackProc)bfNode::flownodeMenuCallback );
   menu_control->add_menu( FT_MENU_BIN, "BinMenu", (XtCallbackProc)bfNode::binMenuCallback );
   menu_control->add_menu( FT_MENU_ARC, "ArcMenu", (XtCallbackProc)bfConnector::connectorMenuCallback ); // 6-16-95 VG
   menu_control->add_menu( FT_MENU_TEXT, "TextMenu", (XtCallbackProc)bfLabel::labelMenuCallback );
   menu_control->add_menu( FT_MENU_EMPTY, "EmptyMenu", (XtCallbackProc)bfNode::emptyMenuCallback );
   menu_control->add_menu( FT_MENU_LEGEND, "LegendMenu", (XtCallbackProc)backgroundMenuCallback );
   menu_control->add_menu( FT_MENU_SUBFLOW, "SubflowMenu", (XtCallbackProc)bfNode::subflowMenuCallback);
   menu_control->add_menu( FT_MENU_GROUP, "GroupMenu", (XtCallbackProc)bfWindow::groupSelectMenuCallback); // 4-20-95 VG
   menu_control->add_menu( FT_MENU_EXEC2, "SuspendMenu", (XtCallbackProc)bfNode::flownodeSuspendMenuCallback);

   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmTITLE  );      //      general
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmSEPARATOR );   // -----------------
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON );  // zoom in
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON );  // zoom out
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON );  // autofit
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON );  // backup subflow
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON );  // paste
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmSEPARATOR );   // -----------------
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmCASCADEBUTTON, True, False, FT_MENU_EXEC3 );  // new node
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON); // new label
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON); // palette <--- greyed/hidden in unison
   menu_control->add_menu_entry( FT_MENU_BACKGROUND, XmPUSHBUTTON );  // findTestGroupSubFlow  //SPR143462, tasatrya, 11/19/2013

   menu_control->add_menu_entry( FT_MENU_EXEC2, XmPUSHBUTTON );  // Find...   Suspend Menu 4-20-95 VG
   menu_control->add_menu_entry( FT_MENU_EXEC2, XmPUSHBUTTON );  // Examine...
   menu_control->add_menu_entry( FT_MENU_EXEC2, XmPUSHBUTTON );  // Clear

   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmTITLE  );      //         flownode
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmSEPARATOR );   // ---------------------------
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // examine
   // 146739 vsargsya 2013-06-26
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // execute

   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // cut
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // copy
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // add port
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // make startpoint
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // make syncpoint
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // make alignment point
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // Category Selection...
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // testID...
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // cal...
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // exitexpr...
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // Align Objects... // now resync ports 4-20-95 VG
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // portnumber 3-16-95 VG
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmCASCADEBUTTON, True, False, FT_MENU_EXEC2 );  // suspendstate 4-20-95 VG
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // Reset Stored state   in LTXun01277
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // Validate, in LTXun03776
   menu_control->add_menu_entry( FT_MENU_FLOWNODE, XmPUSHBUTTON );  // exec obj comment, LTXun04914

   menu_control->add_menu_entry( FT_MENU_BIN, XmTITLE  );      //       Bin
   menu_control->add_menu_entry( FT_MENU_BIN, XmSEPARATOR );   // --------------
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // examine...
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // Find...    inserted 7-21-95 VG
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // cut
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // copy
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // add port
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // make startpoint
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // make syncpoint
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // make alignment point
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // testID...
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // exitexpr...
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // portnumber 3-16-95 VG
   menu_control->add_menu_entry( FT_MENU_BIN, XmPUSHBUTTON );  // resync ports 4-21-95 VG
   menu_control->add_menu_entry( FT_MENU_BIN, XmCASCADEBUTTON, True, False, FT_MENU_EXEC2 );  // suspendstate 3-16-95 VG

   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmTITLE  );      //   subflow
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmSEPARATOR );   //--------------
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // 2enter
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // cut
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // copy
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // add port
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // make startpoint
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // make syncpoint
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // make alignment point
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // testID...
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // exitexpr...
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // portnumber
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // resync ports, added 4-20-95 VG
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmCASCADEBUTTON, False, False, FT_MENU_EXEC2 );  // 11suspendstate 4-20-95 VG
   menu_control->add_menu_entry( FT_MENU_SUBFLOW, XmPUSHBUTTON );  // Validate, in LTXun03776

   menu_control->add_menu_entry( FT_MENU_ARC, XmTITLE  );      //    arc text       6-16-95 VG
   menu_control->add_menu_entry( FT_MENU_ARC, XmSEPARATOR );   //  -------------
   menu_control->add_menu_entry( FT_MENU_ARC, XmPUSHBUTTON );  //   Change...

   menu_control->add_menu_entry( FT_MENU_TEXT, XmTITLE  );      //       text
   menu_control->add_menu_entry( FT_MENU_TEXT, XmSEPARATOR );   // ----------------
   menu_control->add_menu_entry( FT_MENU_TEXT, XmPUSHBUTTON );  //  change text...
   menu_control->add_menu_entry( FT_MENU_TEXT, XmPUSHBUTTON );  //  change color...
   menu_control->add_menu_entry( FT_MENU_TEXT, XmPUSHBUTTON );  //  change size.. 6-16-95 VG
   menu_control->add_menu_entry( FT_MENU_TEXT, XmPUSHBUTTON );  //  cut
   menu_control->add_menu_entry( FT_MENU_TEXT, XmPUSHBUTTON );  //  copy

   menu_control->add_menu_entry( FT_MENU_EMPTY, XmTITLE  );
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmSEPARATOR );

   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // cut
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // copy
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // add port
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // Remove port 6-20-95 VG
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // make startpoint
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // make syncpoint
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // make alignment point
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // testID...
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // exitexpr...
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmPUSHBUTTON );  // portnumber 3-16-95 VG
   menu_control->add_menu_entry( FT_MENU_EMPTY, XmCASCADEBUTTON, False, False, FT_MENU_EXEC2 );  // suspendstate 4-20-95 VG

   menu_control->add_menu_entry( FT_MENU_LEGEND, XmTITLE);
   menu_control->add_menu_entry( FT_MENU_LEGEND, XmSEPARATOR);
   menu_control->add_menu_entry( FT_MENU_LEGEND, XmPUSHBUTTON);  //

   menu_control->add_menu_entry( FT_MENU_GROUP, XmTITLE);
   menu_control->add_menu_entry( FT_MENU_GROUP, XmSEPARATOR);
   menu_control->add_menu_entry( FT_MENU_GROUP, XmPUSHBUTTON);  // cut
   menu_control->add_menu_entry( FT_MENU_GROUP, XmPUSHBUTTON);  // copy
   //menu_control->add_menu_entry( FT_MENU_GROUP, XmPUSHBUTTON);  // paste
   menu_control->add_menu_entry( FT_MENU_GROUP, XmPUSHBUTTON); // move to  129353 10.10.2013 Lidia

#if 0 // moved to update_session_state
   if(envisionSessionType == UNISON_SESSION_TYPE)
   {
     // palette == 10
     menu_control->hide_menu_entry( FT_MENU_BACKGROUND, 10); // palette <--- greyed/hidden in unison
   }
#endif

}


void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( FLOW_TOOL, BIT_0, 0, "flowTool process_input_arg()" );
   if ( argc > 1 )  // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            SharedMemory::lock shmLock;
            arg_count++;
            TR_DEBUG1 ( FLOW_TOOL, BIT_0, 0, "flowTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( FLOW_TOOL, BIT_0, 0, "flowTool -shmptr, parent_comm = 0x%X", parent_comm );
            // EV_ASSERT0 ( parent_comm != NULL, "flowTool Cannot derefence parent comm" );
         }
      }
   }
}

int breakToUi( EVX_Filter xtype )  // 3-5-95 VG
{
    if ( xtype == EVX_FilterOff)  return 0;
     else if ( xtype == EVX_FilterOn) return 1;
      else if ( xtype == EVX_FilterFail) return 2;
       else if ( xtype == EVX_FilterTrigger) return 3;
        else return 0;
}

int datalogToUi( EVX_Filter xtype ) // 3-5-95 VG
{
    if ( xtype == EVX_FilterOff) return 2;
     else if ( xtype == EVX_FilterOn) return 0;
      else if ( xtype == EVX_FilterFail) return 1;
        else return 0; // default to EVX_FilterOn if others are received.
}

int flowPolicyToUi( EVX_FlowPolicy xtype ) // 3-5-95 VG
{
    if ( xtype == EVX_FlowPolicyFastBin) return 0;
     else if ( xtype == EVX_FlowPolicyRunToEnd) return 1;
      else if ( xtype == EVX_FlowPolicyOverrideFails) return 2;
       else if ( xtype == EVX_FlowPolicyOverrideTrigger) return 3;
         else return 0;
}

int traceToUi( EVX_Filter xtype ) // 3-5-95 VG
{
    if ( xtype == EVX_FilterOff) return 0;
     else if ( xtype == EVX_FilterOn) return 1;
      else if ( xtype == EVX_FilterFail) return 2;
       else if ( xtype == EVX_FilterTrigger) return 3;
        else return 0;
}

// MEM 146032 01-15-2013 - Added the whole predicate function to prune duplicate or unnecessary messages

#define CLIENT_DATA(x) ((window_notify_data_field *)&((x)->xclient.data))
#define TIME_OUT 1.0  // num seconds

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
            int16 message1 = CLIENT_DATA(event)->param1;
            int16 message2 = CLIENT_DATA(event)->param2;
            int16 message3 = CLIENT_DATA(event)->param3;
            int16 message4 = CLIENT_DATA(event)->param4;

            BaseSharedObjectPtr obj_ptr = CLIENT_DATA(event)->object_ptr;
            BaseSymbol *objPtr = (BaseSymbol *)obj_ptr.dref();  //

            int16 message_to_match1 = CLIENT_DATA(event_to_match)->param1;
            int16 message_to_match2 = CLIENT_DATA(event_to_match)->param2;
            int16 message_to_match3 = CLIENT_DATA(event_to_match)->param3;
            int16 message_to_match4 = CLIENT_DATA(event_to_match)->param4;

            BaseSharedObjectPtr match_obj_ptr = CLIENT_DATA(event_to_match)->object_ptr;
            BaseSymbol *matchPtr = (BaseSymbol *)match_obj_ptr.dref(); //

            if(objPtr == matchPtr ||
               (message1 == EV_TEST_PROG && message2 == message_to_match2 &&
                (message_to_match2 == EV_OBJECT_NEW ||  message_to_match2 == EV_OBJECT_DEL)))
            {
              matches = ((message_to_match1 == message1) && (message_to_match2 == message2) &&
                          (message_to_match3 == message3) && (message_to_match4 == message4) );
            }
            // we only want 1 queue event or global event -- 1 will do the same as many
            else if((message1 == EV_QUEUED_EVENTS && message_to_match1 == EV_QUEUED_EVENTS)
                    || (message1 == EV_GLOBAL_REFRESH && message_to_match1 == EV_GLOBAL_REFRESH))
            {
              matches = True;
            }

        }
    }

    return matches;
}

// vsargsya 2014_03_13 SPR 152142
bool IsAnyTestGroupEnableExpChanged(EVO_SubFlow *subflow, std::map< EVO_FlowNode*, TransCounter64>& testGroupsEnableExprTransCnt)
{
	bool anyChange = false;

	if ( subflow )
	{
		SharedMemory::lock shmLock;

		const EVO_FlowNodeArray* fred = subflow->GetFlowNodeArray();
		if ( fred )
		{
			int node_count = fred->GetSize();

			for ( int fn = 0; fn < node_count;  fn++ )
			{
				EVO_FlowNode *holder_fn = subflow->GetFlowNode(fn);
				if ( holder_fn )
				{
					EVO_SharedFlowNode* shflonode = holder_fn->GetSharedFlowNode();
					if ( shflonode )
					{
						BaseSymbol *object = shflonode->GetExecuteObj();
						if ( object )
						{
							ev_type xtype = object->GetType();
							if ( EVT_IS_TEST(xtype) )
							{
								const Expr& exp = holder_fn->GetEnableExpr();
								TransCounter64 transCounter = exp.GetTransactionCount();

								TR_DEBUG3 (FLOW_TOOL, BIT_7, 0, "IsAnyTestGroupEnableExpChanged()  Parent=%s, Expr=%s, Count=%lld",
										   exp.GetBaseSymbol()->GetFullName (), exp.Id (), transCounter.GetInt64() );

								if(testGroupsEnableExprTransCnt[holder_fn] != transCounter)
								{
									testGroupsEnableExprTransCnt[holder_fn] = transCounter;
									anyChange = true;
								}
							}
						}
					}
				}
			}
		}
	}
	return anyChange;
}

extern bool isPrivate(BaseSymbol*);

void client_message_handler( Widget, XtPointer, XEvent *event ) // 1-17-95 VG
{
   char buffer [132];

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
     sprintf ( buffer, "ClientMessage %s (0x%X, %d), %d, %d, %d, serial 0x%lX",
                EV_NS(EV_Name_ev_action(message1)), message1, message1, message2, message3, message4, event->xany.serial );	// 32_to_64_porting
     TR_DEBUG1( FLOW_TOOL, BIT_25, 0, "flowTool %s", buffer );


 // MEM 146032 01-15-2013 - code that iterates through the xevent queue and checks the event for
     // likeness (predicate result). This is done for 1 second. Really prunes out the message flood

     // remove the rest of extactly same messages
     // set a timer for how long we're going to look
     time_t start_time, current_time;
     start_time = current_time = time(NULL);

     // get the starting queue length
     int queue_len = QLength( gcm->get_display() );
     int starting_queue_length = queue_len;

     // while there is something in the queue, and we haven't gone past the original queue
     // length, and we haven't expired the time out, and we're still pulling things out
     // then keep looking for matches
     while ( queue_len > 0 && starting_queue_length > 0
             && difftime(current_time, start_time) < TIME_OUT)
     {
         XEvent next_event;

         // XCheckIfEvent return true if we had a match in the queue -- false otherwise
         if (XCheckIfEvent( gcm->get_display(), &next_event,
                             (*::predicate), (XPointer)event))
         {
             starting_queue_length--; // remove one for the one we just pulled out
         }
         else
         {
             break; // there are no more matches so get on with it.
         }
         queue_len = QLength( gcm->get_display() );
         current_time = time(NULL);

      }

      // 144566 MEM 09-17-2012 If the shut up compiling flag is set, then ignore the
      // events. Of course, we'll listen to a couple of the TEST_PROG messages
     if(b_stop_listening
        && !(message1 == EV_TEST_PROG && message2 == EV_TP_NT_ENDLIBCOMPILE)
        && !(message1 == EV_TEST_PROG && message2 == EV_TP_NT_SHOW_STATE)
        && !(message1 == EV_TEST_PROG && message2 == EV_TP_NT_ENDBATCH))
     {
       return; // this is not one we want to look at
     }

     switch ( message1 )
     {
         case EV_FLOW:  // TRUE if from Ghost process
         {
	   //86643 spam // set_message_text( helpMessages, "EV_FLOW client message" );
            TR_DEBUG0 (FLOW_TOOL,BIT_3,0,"view_graphics_loop() EV_FLOW ClientMessage");
         }
         break;
     case EV_UTEST:  // this happens if the IDE is spawned and presses TEST ??? don't know
            {
               //86643 spam //set_message_text( helpMessages, "EV_UTEST client message" );
           TR_DEBUG0 (FLOW_TOOL,BIT_3,0,"fy view_graphics_loop() EV_UTEST ClientMessage");
            }
        break;
     case EV_CTEST:  // this happens if a TestTool is spawned and presses TEST
              {
                 // spam //set_message_text( helpMessages, "EV_TEST client message" );
             TR_DEBUG0 (FLOW_TOOL,BIT_3,0,"fy view_graphics_loop() EV_CTEST ClientMessage");
              }
          break;
	case EV_ETEST: // immitating above
              {
                 //86643 spam //set_message_text( helpMessages, "EV_ETEST client message" );
        	 TR_DEBUG0 (FLOW_TOOL,BIT_3,0,"fy view_graphics_loop() EV_ETEST ClientMessage");
              }
	      break;
	case EV_RENAME:  // this happens if a Test Object is renamed
            {
        	TR_DEBUG0 (FLOW_TOOL,BIT_3,0,"ft client_message_handler() EV_RENAME ClientMessage");

            // SPR 137595
            if(_pasteItemsCount > 0)
            {
               _pasteItemsCount--;
               break;
            }


                SharedMemory::lock shmLock;
                WNQueue ralph(__FILE__,__LINE__); // 7-13-92 VG
// 		// if known fn exists, put in real name now..... 10-24-97 VG
// 		bfNode *knode = get_known_flownode();
// 		if ( knode != NULL )
// 		  {
// 		    knode ->updateText ( &text_toggles[0] );
// 		  }
		apply_flownode_text_changes(); // 1-23-95 VG
		simp_multitrace_subflow();  // 10-24-97 VG
		//	beautify_subflow(NULL, NULL, NULL);
		if (XtIsManaged(iconpaletteSelectionBox))
                    paletteFlavorForm->Update();
             }
	     break;
        case EV_BIN :  // talk to a flowtool, 4-18-95 VG
            //86643 spam //set_message_text ( helpMessages, "EV_BIN client message" );  // 8-4-93 VG
            if ( message2 == EV_INTERTOOL && message3 == EV_CHANGE ) // a bincolor changed 4-18-95 VG
            {
               rescan_bins (); // 4-18-95 VG
            }
            break;
	 case EV_QUEUED_EVENTS: // 7-13-92 VG
              {
                //86643 spam // set_message_text( helpMessages, "EV_QUEUED_EVENTS client message" );
        	TR_DEBUG0 (FLOW_TOOL,BIT_3,0,"view_graphics_loop() EV_QUEUED_EVENTS ClientMessage");

				// vsargsya 2014_03_13 SPR 152142
				int viewing = ViewState->GetValue();
				if ( viewing == GRAPHICS_FRAME || viewing == PORT_FRAME )
				{
					SharedMemory::lock shmLock;

					EVO_SubFlow *subflow = get_selected_subflow();

					if ( subflow && IsAnyTestGroupEnableExpChanged(subflow, testGroupsEnableExprTransCnt) )
					{
						switch (viewing)
						{
						case GRAPHICS_FRAME:
							simp_multitrace_subflow();
							graphicsObj->canvas()->refreshCanvas();
							break;
						case PORT_FRAME:
							spreadsheet->RefreshAll(subflow);
							break;
						}
					}
				}
              }
	      break;
         case EV_TEST_PROG:  // update break/trace buttons
        {
          TR_DEBUG4 (FLOW_TOOL,BIT_3,0,"client_message_handler(%d,%d,%d) um=%d EV_TEST_PROG ClientMessage",
		     message2,message3, message4, _updateMode );

          // 144566 MEM 09-17-2012 - Compile has started so set the shut up flag and return.
          // MEM 146032 01-15-2013 - if the batch processing has started, set up the flag then return
          if(message2 == EV_TP_NT_STARTLIBCOMPILE || message2 == EV_TP_NT_STARTBATCH)
          {
            b_stop_listening = true;

            if(message2 == EV_TP_NT_STARTLIBCOMPILE)
            {
              EV_TESTPROGSTATE state = EV_CURTP->GetState();
              if( state == EV_TP_LIBCOMPILING) // 129380 MEM added EV_TP_LIBCOMPILING
              {
                UpdateStatus( "please wait, compiling in progress..." );  // 2010-06-21 MEM
                XtVaSetValues(testButton, XmNsensitive, False, NULL);
              }
            }
            else if(message2 == EV_TP_NT_STARTBATCH)
            {
              UpdateStatus( "please wait, batch processing in progress..." );  // 2013-06-21 MEM
            }
            return;
          }

          // 144566 MEM 09-17-2012 - Now that the compile is done, refresh (really shouldn't need this)
          // MEM 146032 01-15-2013 - Or, if the batch processing has ended - refresh -- we really DO need this
          else if(message2 == EV_TP_NT_ENDLIBCOMPILE|| message2 == EV_TP_NT_ENDBATCH)
          {
            b_stop_listening = false;
            UpdateStatus("");

            if(message3 != FN_REDRAW_ON_LAST) // MEM 146032 01-15-2013 don't do anyting unless told to redraw on last
            {
              return;
            }
            EV_TESTPROGSTATE state = EV_TESTPROGSTATE();
            SharedMemory::lock shmLock;

            EVO_SubFlow* subflow = get_selected_subflow();

            // 04-10-2012 MEM SPR 142076  If we are looking at the subflow that just
            // got deleted, do everything possible to clear out the the various
            // caches so the tool doesn't crash.

            const char * subflowFullName = subflow_holder->nosemFullname();
            BaseSymbol *temp_subflow = NULL;

            // 04-10-2012 MEM SPR 142076 from the cached name, see if the object
            // still exists.
            if(subflowFullName != NULL) temp_subflow = TR_FindSymbol(subflowFullName);

            // 04-10-2012 MEM SPR 142076 the object may still exist in a partially destroyed
            // state. If it is partially destroyed, the evType will be EV_NULL_SYMBOL
            if(temp_subflow == NULL || temp_subflow->GetType() == EV_NOTHING || temp_subflow->GetType() == EV_NULL_SYMBOL)
            {
              // 04-10-2012 MEM SPR 142076 We're looking at the sub flow we just deleted.
              // clear out every cache you can find.
              flow_holder->clear_object_reference();
              subflow_holder->clear_object_reference(); // flow = NULL;
              subflow_holder->object_change_tool_own ( NULL );
              set_selected_subflow ( NULL );

              // 04-10-2012 MEM SPR 142076 with out this, the display comes back and then crashes.
              clear_canvas_view();

              graphicsObj->canvas()->eraseCanvas();
              load_subflow_into_tool(); // 10-12-98 VG
              XClearWindow ( XtDisplay(graphicsDrawingArea), XtWindow(graphicsDrawingArea) );

              set_motif_text ( objNameText, "" );  // 12-14-95 Tony Yee spr2327
              set_motif_text ( subflowNameText, "" );  // 12-14-95 Tony Yee spr2327
              XmTextSetString( commandText, (char *)"" );

              post_overlay_cleanup();
              subflow = NULL;
            }
            else
            {
              // 04-10-2012 MEM SPR 142076 these lines are what the tool used to do.
              saveSubFlowPos(subflow);
              subflow_holder->object_change_tool_own ( (BaseSymbol *)subflow);

              // SPR152146, tasatrya, 2/27/2014
              if (g_selectNodeAfterPaste)
              {
                  // restore FlowNodes selection
                  for (std::vector <EVO_FlowNode*>::iterator it = copiedFlowNodesVector.begin(); it != copiedFlowNodesVector.end(); it++)
                  {
                      bfNode* node;
                      for (int i = 0; i < get_selected_subflow()->GetFlowNodeArray()->GetSize(); i++)
                      {
                          node = graphicsObj->getNodeFromIndex(i);
                          if (!node)
                          {
                              continue;
                          }
                          if ((*it) == node->flownode())
                          {
                              graphicsObj->canvas()->selectObj(node->group(), true);
                              break;
                          }
                      }
                  }
                  // restore Labels selection
                  for (std::vector <bfLabel*>::iterator it = copiedLabels.begin(); it != copiedLabels.end(); it++)
                  {
                      graphicsObj->canvas()->selectObj((*it)->group(), true);
                  }
                  g_selectNodeAfterPaste = false;
              }
            }

            XFlush( gcm->get_display() );
          }

          if(message2 == EV_GLOBAL_REFRESH && message3 == EV_END_ACTIONS+1 )
          {
            validate_dialog->AllowExecute();
          }
          if( message2 == EV_TP_NT_TRIG )
          {
            //86643 spam //set_message_text( helpMessages, "Update Filter buttons." );
            ProgramControl *pcp = get_program_control();
            // change the state of the break,trace, datalog and override buttons here...
            if( pcp != NULL )
            {
              EVM_set_option ( breakMenu, breakToUi( pcp->getBreak()) );
              EVM_set_option ( traceMenu, traceToUi( pcp->getTrace()) );
              EVM_set_option ( flowPolicyMenu, flowPolicyToUi(pcp->getFlowPolicy()) );
              EVM_set_option ( datalogMenu, datalogToUi(pcp->getDatalog()) );
            }
            else fprintf(stderr,"ERROR connecting to program control\n");

          }
          if( message2 == EV_TP_NT_SHOW_STATE )
          {
            EV_TESTPROGSTATE state = EV_TESTPROGSTATE();
            if( message3 == 0) state = EV_CURTP->GetState();
            else state = (EV_TESTPROGSTATE )message3;
            sprintf ( buffer, "Test Program %s", EV_NS(EV_Name_TP_State((EV_TESTPROGSTATE)state)  ));
            //86643 spam //set_message_text( helpMessages, buffer );
            if( state ==  EV_TP_RUNNING || state == EV_TP_LIBCOMPILING) // 129380 MEM added EV_TP_LIBCOMPILING
            {
              // 120225 06-06-2008 AE -- disable test button (was halt button)
              XtVaSetValues(testButton, XmNsensitive, False, NULL);
              watch_cursor(); // 1-27-95 VG
            }
            if( state ==  EV_TP_READY )
            {
              XtVaSetValues(haltButton, XmNsensitive, True, NULL);
              reset_program = False;
              reset_tool_cursor();
              check_test_button_string ( state );  // 1-27-94 VG
              lastNode = 0;
            }
            if( state == EV_TP_BREAK )
            {
              XtVaSetValues(haltButton, XmNsensitive, True, NULL);
              check_test_button_string ( state );  // 1-27-94 VG
              EVO_FlowNode *curNode = EV_CURTP->GetActiveEVOFlowNode();
              if(curNode != lastNode)
              {
                simp_multitrace_subflow();
                graphicsObj->canvas()->refreshCanvas();
                lastNode = curNode;
              }
            }
            if( state == EV_TP_CADENCE_BREAK ) // 2008-01-10 MEM 117647
            {
              XtVaSetValues(haltButton, XmNsensitive, True, NULL); // 120225 06-06-2008 AE - was [wrongly] False
              check_test_button_string ( state );
            }
            if( state == EV_TP_RESET ) // 3-24-94 VG
            {
              XtVaSetValues(haltButton, XmNsensitive, False, NULL);
              reset_program = True;
              reset_tool_cursor();
              validate_dialog->AllowExecute();
              EV_MsgReset();

            }
          }

#if 0
          if(message2 == EV_OBJECT_DEL && _updateMode != Update_Off && !b_stop_listening) // Test has been deleted time to update screen. --peh 02-20-02
          {
	    TR_DEBUG4 (FLOW_TOOL,BIT_3,0,"client_message_handler EV_TEST_PROG(%d,%d,%d) EV_OBJECT_DEL um=%d",
		       message2,message3, message4, _updateMode );
            EV_TESTPROGSTATE state = EV_TESTPROGSTATE();


	    //139715 or its of a kind of an object we can display...
	    // hmmm maybe not, the CLIENT_DATA(event)->object_ptr may already
	    // be gone when the message is recieved...

            if(!reset_program)
	      { // getting deletes during a reset. peh 01/21/04
              SharedMemory::lock shmLock;

              EVO_SubFlow* subflow = get_selected_subflow();

              // 04-10-2012 MEM SPR 142076  If we are looking at the subflow that just
              // got deleted, do everything possible to clear out the the various
              // caches so the tool doesn't crash.

              const char * subflowFullName = subflow_holder->nosemFullname();
              BaseSymbol *temp_subflow = NULL;

              // 04-10-2012 MEM SPR 142076 from the cached name, see if the object
              // still exists.
              if (subflowFullName != NULL) temp_subflow = TR_FindSymbol(subflowFullName);

              // 04-10-2012 MEM SPR 142076 the object may still exist in a partially destroyed
              // state. If it is partially destroyed, the evType will be EV_NULL_SYMBOL
              if(temp_subflow == NULL || temp_subflow->GetType() == EV_NOTHING || temp_subflow->GetType() == EV_NULL_SYMBOL)
              {
                // 04-10-2012 MEM SPR 142076 We're looking at the sub flow we just deleted.
                // clear out every cache you can find.
                flow_holder->clear_object_reference();
                subflow_holder->clear_object_reference(); // flow = NULL;
                subflow_holder->object_change_tool_own ( NULL );
                set_selected_subflow ( NULL );

                // 04-10-2012 MEM SPR 142076 with out this, the display comes back and then crashes.
                clear_canvas_view();

                graphicsObj->canvas()->eraseCanvas();
                load_subflow_into_tool(); // 10-12-98 VG
                XClearWindow ( XtDisplay(graphicsDrawingArea), XtWindow(graphicsDrawingArea) );

                set_motif_text ( objNameText, "" );  // 12-14-95 Tony Yee spr2327
                set_motif_text ( subflowNameText, "" );  // 12-14-95 Tony Yee spr2327
                XmTextSetString( commandText, (char *)"" );

                post_overlay_cleanup();
                subflow = NULL;
              }
              else
              {
                // 04-10-2012 MEM SPR 142076 these lines are what the tool used to do.
                saveSubFlowPos(subflow);

                // 10-03-2012 144665 MEM We don't want to reload the holder as
                // that will reset the selected flownode... it is possible that
                // a user has deleted a Calobject and we really don't want to
                // reset the selected flownode for that.
                //
                // BUT, we need to make sure that they haven't deleted the flownode or else
                // we WILL want to reset the selected flownode.
                if(g_selected_flowname && TR_FindSymbol(g_selected_flowname) != NULL)
                {
                  load_subflow_into_tool();
                }
                else
                {
                  // 04-10-2012 MEM SPR 142076 these lines are what the tool used to do.
                  subflow_holder->object_change_tool_own ( (BaseSymbol *)subflow);
                }
              }
              XFlush( gcm->get_display() );

              // SPR 136036
              if(_updateMode == Update_Once)
                _updateMode = Update_Off;
            }
          }
          // SPR 136036
          if(_updateMode != Update_On && message2 != EV_OBJECT_DEL)
             _updateMode = Update_On;


	  if(message2 == EV_OBJECT_NEW && !b_stop_listening ) //139715 handle new objects
	    {
	      // if new object is of a kind we can display ....
	      SharedMemory::lock shmLock;
	      BaseSharedObjectPtr obj_ptr = CLIENT_DATA(event)->object_ptr;
	      BaseSymbol *objPtr = (BaseSymbol *)obj_ptr.dref();
	      ev_type mytype = EV_NOTHING;
	      if (objPtr) mytype = objPtr->GetType();
 	      if ( mytype == EV_FLOWNODE
 		  || mytype == EV_FLOW
 		  || mytype == EV_SUBFLOW
 		  || mytype == EV_SHARED_SUBFLOW
 		  || mytype == EV_BIN
 		  || mytype == EV_UTEST
 		  || mytype == EV_CTEST
 		  )
		{
		  TR_DEBUG4 (FLOW_TOOL,BIT_3,0,"client_message_handler EV_TEST_PROG(%d,%d,%d) EV_OBJECT_NEW %d",
			     message2,message3, message4, mytype );
		  SharedMemory::lock shmLock;
		  EVO_SubFlow* subflow = get_selected_subflow();
		  saveSubFlowPos(subflow);
		  subflow_holder->object_change_tool_own ( (BaseSymbol *)subflow);
		  XFlush( gcm->get_display() );
		}
	    }

#endif

          if(message2 == EV_END_OF_TEST) // test has completed
          {
            UpdateStatus("");
          }
          else if(message2 == EV_START_OF_TEST)
          {
            UpdateStatus( "please wait, testing in progress..." );  // 8-4-93 VG
          }
        }
      break;

	   case EV_DISPLAY_SITE_CHANGE : // multisite work
		 ChangeSiteID( EV_CURTP->GetDisplayableSite() );
		 break;
           case EV_CURSOR_CHANGE:
                 reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
                 UpdateStatus(""); // clear it out 2010-03-12 MEM 128177
                 break;
           case EV_GLOBAL_REFRESH :
           {
                  BaseSymbol *current_obj = flow_holder->force_get_object();
                  // re-map subflow to update lists in case of new privately set SubFlows
                  map_subflow_list ( ( EVO_Flow *)current_obj );
                 if ( ViewState->GetValue() == PORT_FRAME )   // Refresh SpreadSheet SPR143463 LM 27.08.2013
                 {
		 	EVO_SubFlow * cur_obj = get_selected_subflow();
			spreadsheet->RefreshAll(cur_obj);
                 }
                 else if ( ViewState->GetValue() == RESULTS_FRAME )
                 {
			EVO_SubFlow * cur_obj = get_selected_subflow();
			resultsheet->RefreshAll(cur_obj);
                 }
		 else if (ViewState->GetValue() == CALIBRATION_FRAME) {
			EVO_SubFlow * cur_obj = get_selected_subflow();
			calsheet->RefreshAll(cur_obj);
		 }
		 else if (ViewState->GetValue() == SPEC_FRAME) {
			EVO_SubFlow * cur_obj = get_selected_subflow();
			specsheet->RefreshAll(cur_obj);
		 }
     else
		 {
        auto subFlow = get_selected_subflow();
        bool accessible = true;
        {
	          SharedMemory::lock shmLock;
            if (subFlow && !stgcore::PrivacyWrappers::IsDisplayAccessAllowed(subFlow))
                accessible = false;
        }

        saveSubFlowPos(subFlow); // save current subflow position before making global updates
        subflow_holder->object_change_comm_own((BaseSymbol *) subFlow);

        if (accessible)
        {
            graphicsObj->canvas()->setPaintEnabled(true);
        }
        else
        {
            graphicsObj->canvas()->eraseCanvas();
            graphicsObj->canvas()->setPaintEnabled(false);
        }
        graphicsObj->canvas()->refreshCanvas();
		 }
                 MotifCommon::SetPrivacyLabel(privacyLabel, isPrivate(get_selected_subflow()));
		 // set_message_text( helpMessages, "EV_GLOBAL_REFRESH client message" );
                 reset_tool_cursor();
                 if ( XtIsManaged(flowstatsSelectionBox) )
                     XtCallCallbacks(flowstatsSelectionBox, XmNmapCallback, (XtPointer)0);  // update flow stats 2-6-95 VG

	         if ( message2 == EV_END_ACTIONS+1 )
		 {
		    validate_dialog->AllowExecute();
		 }
           }
                 break;

	  case EV_DISCONNECT: // object about 2 be overlayed, pull the ejection handle  9/9/04 VG
	    {
	      if ( message2 == EV_BEGIN_ACTIONS ) // capture the context, clear the tool
		{
		  UpdateStatus( "Overlaying object, it will be rel oaded upon completion." );

		  // 107876 2006-05-22 MEM hide the selection dialog if it's up
		  if (calSelectionDialog) {calSelectionDialog->Hide();}

		  // 108363 2006-09-12 MEM hide the majorId dialog if it's up
		  if(majorIdDlog){ majorIdDlog->Hide();}

		  const char *sname = subflow_holder->nosemFullname(); // get names without sems
		  const char *fname = flow_holder->nosemFullname();

		  if (sname) overlay_object_name = strdup(sname); // save subflow name for reload
		  if (fname) overlay_flow_name = strdup(fname); // save flow name for reload

		  TR_DEBUG2 (FLOW_TOOL,BIT_3,0,
			     "ClientMessage EV_DISCONNECT EV_BEGIN_ACTIONS for flow %s, subflow %s ",
			     overlay_object_name?overlay_object_name:"(NULL)",
			     overlay_flow_name?overlay_flow_name:"(NULL)" );

		  // EV_CURTP->UnSetActiveFlow ((BaseSymbol *) flow );
		  // unset the ActivedFlow, if it is the same one pointed to by symbol.

		  flow_holder->clear_object_reference();
		  subflow_holder->clear_object_reference(); // flow = NULL;
		  watch_cursor(); // 1-27-95 VG
		  XFlush( XtDisplay(main_window) ); // push out the changes?

		  set_selected_subflow ( NULL ); // 10-12-98 VG
		  // map_subflow_list ( NULL );

		  graphicsObj->canvas()->eraseCanvas();
 		  load_subflow_into_tool(); // 10-12-98 VG
		  XClearWindow ( XtDisplay(graphicsDrawingArea), XtWindow(graphicsDrawingArea) );

		  set_motif_text ( objNameText, "" );  // 12-14-95 Tony Yee spr2327
		  set_motif_text ( subflowNameText, "" );  // 12-14-95 Tony Yee spr2327
		  XmTextSetString( commandText, (char *)"" );
		}
	      else if ( message2 == EV_END_ACTIONS ) // reload object from name
		{

		  TR_DEBUG2 (FLOW_TOOL,BIT_3,0,
			     "ClientMessage EV_DISCONNECT EV_END_ACTIONS un-overlay begins for %s,%s",
			     overlay_object_name? overlay_object_name:"(NULL)",
			     overlay_flow_name?overlay_flow_name:"(NULL)" );

		  post_overlay_cleanup (); // 88214

 		  if ( overlay_object_name != NULL )
		    {
		      int matched = -1;
		      BaseSymbol *temp_subflow = NULL;
		      SharedMemory::lock shmLock;
		      temp_subflow = TR_FindSymbol ( overlay_object_name );
     TR_DEBUG2 (FLOW_TOOL,BIT_3,0," ClientMessage EV_DISCONNECT EV_END_ACTIONS %s = 0x%X",
			 overlay_object_name?overlay_object_name:"", temp_subflow );
 		      if (overlay_object_name) free (overlay_object_name);
		      overlay_object_name = NULL;
		      if ( temp_subflow && temp_subflow->GetType() == EV_SUBFLOW )
			{
			  EVO_SubFlow *sf_ptr = (EVO_SubFlow *) temp_subflow; // cast away your sins...
			  if (sf_ptr)
			    {
                    // Getting from the subflow to the the EVO_Flow is not for the faint of heart
                    // we cheated by saving the flow name from the XmText widget when we started
                    // the overlay. Now, we'll first see if the sub flow is at the top in which
                    // case, it's parent will be EV_NEW_FLOW. Otherwise, try the saved string.

			      BaseSymbol *parent_flow = NULL; // do we need to init the flow context 1st? yes
			      int ep = 0, nn = 0, num_ancestors = sf_ptr->NumAncestors();  // find a parent flow
			      for ( nn=0; nn<num_ancestors; nn++)       // otherwise the Test button may
				{                                       // not work as expected.
				  parent_flow = (BaseSymbol *)sf_ptr->GetAncestor(nn);  // check the parent(s)

                        // we're at the top?
                        if (parent_flow->GetType() == EV_NEW_FLOW ) break;  // its the flow object

                        // try the saved string here  107440 05-02-2006 MEM -- begin
                        else if (parent_flow->GetType() == EV_FLOWNODE && overlay_flow_name)
                        {
                            // EV_FLOWNODE is not the same as the EV_NEW_FLOW...
                            // using our stored flow name, see if the object still exists
                            parent_flow = TR_FindSymbol ( overlay_flow_name );
                            TR_DEBUG2 (FLOW_TOOL,BIT_3,0," ClientMessage EV_DISCONNECT EV_END_ACTIONS EV_NEW_FLOW %s = 0x%X",
                                overlay_flow_name?overlay_flow_name:"(NULL)", parent_flow );
                           // Now, check what we got.. we only want it if it's an EV_NEW_FLOW (aka EVO_Flow)
                            if (parent_flow != NULL && parent_flow->GetType() == EV_NEW_FLOW) break;
                            parent_flow = NULL; // either it was NULL or it isn't an EVO_Flow so clear it
                        } // 107440 05-02-2006 MEM -- end

				  else parent_flow = NULL;                // else its nutin.
				}
     TR_DEBUG1 (FLOW_TOOL,BIT_3,0," ClientMessage EV_DISCONNECT EV_END_ACTIONS parent flow 0x%X", parent_flow );
			       // 107440 2006-05-03 MEM
                  if ( parent_flow && parent_flow->GetType() == EV_NEW_FLOW) // found a top level flow
				{  // now findout which entry point the subflow is.

				  for ( ep = (int) EVOF_ON_START; ep < (int)EVOF_USR_DEF_9; ep++ )
				    {
				      if ( sf_ptr == ((EVO_Flow *)parent_flow)->GetEntryPoint( (evo_flow_entry_point)ep ) )
					matched = ep;
 				    }
     TR_DEBUG2 (FLOW_TOOL,BIT_3,0," ClientMessage EV_DISCONNECT EV_END_ACTIONS matched %d 0x%X", matched, sf_ptr  );
				  if (matched != -1 ) // found entry point subflow
				    parent_comm->set_uif1 (matched); // tell the comm object to look up a sf
				  flow_holder->object_change_tool_own ( parent_flow );
				  if (matched == -1 ) // was non-entry point subflow
				    subflow_holder->object_change_tool_own ( sf_ptr );
				  parent_comm->notify_parent(EV_CURSOR_CHANGE);
				}
			      else // just feed it an unparented subflow
				subflow_holder->object_change_tool_own ( sf_ptr );
			    }
 			}
		      UpdateStatus( "Done with object overlay operation." );
		      reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
 		    }
            // 107440 2006-05-03 MEM
            // free our saved string here.... we used strdup so use free
            if (overlay_flow_name) free (overlay_flow_name);
            overlay_flow_name = NULL;
 		}

	    }
	  break;

     case EV_CHANGE:
	     if ( parent_comm )  // check for EV_Comm object present
	       {
		 SharedMemory::lock shmLock;
		 BaseSymbol *new_obj = (BaseSymbol *)parent_comm->get_object_ptr();
		 if ( new_obj != NULL )
		   {
		     if ( new_obj->GetType() == EV_NEW_FLOW ) // is it a FLOW ?
		       {
			 EVO_Flow *flow_ptr = (EVO_Flow *)new_obj;
			 if ( flow_ptr )
			   {
			     TR_DEBUG0( FLOW_TOOL,BIT_2,0,"cmh() parent_comm has an object  ");
			     flow_holder->object_change_tool_own ( (BaseSymbol *)flow_ptr );
			   }
		       }
		     if ( new_obj->GetType() == EV_SUBFLOW ) // is it a SUBFLOW ?
		       {  // LTXun10843 tool launch from reference, 4-26-00 VG
			 EVO_SubFlow *sf_ptr = (EVO_SubFlow *)new_obj; // cast away your sins...
			 if (sf_ptr)
			   {
			     EVO_Flow *parent_flow = NULL; // do we need to init the flow context 1st? yes
			     int ep = 0, nn = 0, num_ancestors = sf_ptr->NumAncestors();  // find a parent flow
			     for ( nn=0; nn<num_ancestors; nn++)       // otherwise the Test button may
			       {                                       // not work as expected.
				 parent_flow = ( EVO_Flow *) sf_ptr->GetAncestor(nn);
				 if (parent_flow)  // determine flow context
				   {
				     if ( parent_flow->GetType() == EV_NEW_FLOW ) // found a top level flow
				       {// now findout which entry point the subflow is.
					 for ( ep = (int) EVOF_ON_START; ep < (int)EVOF_USR_DEF_9; ep++ )
					   {
					     if ( sf_ptr == parent_flow->GetEntryPoint( (evo_flow_entry_point)ep ) )
						  {
						    parent_comm->set_uif1 (ep); // tell the comm object to look up a sf
						    flow_holder->object_change_tool_own ( (BaseSymbol *)parent_flow );
						    parent_comm->notify_parent(EV_CURSOR_CHANGE);
						    return;
						  }
					   }
				       }
				   }
			       }
			     //  else just feed it an umparented subflow
			     subflow_holder->object_change_tool_own ( sf_ptr );
			   }
		       }
		     else   // fallback -> do active flow
		       {
			 TR_DEBUG0( FLOW_TOOL,BIT_2,0,"cmh() parent_comm - no object, load active flow  ");
			 flow_holder->object_change_tool_own ( EV_CURTP->GetActiveNewFlow () );
		       }
		   }
		 else  /// parent comm, no contents
		   {
		     TR_DEBUG0( FLOW_TOOL,BIT_2,0,"cmh() parent_comm, object is SHMNULL ");
		     flow_holder->object_change_tool_own ( EV_CURTP->GetActiveNewFlow () );
		   }
		 parent_comm->notify_parent(EV_CURSOR_CHANGE);
	       }
	     break;
           case EV_INTERTOOL:
             switch (message2)
             {
                 case EV_UTEST : // TEST only sends intertool for one reason
                 case EV_CTEST : // TEST only sends intertool for one reason
                 {             // show me the categories for the flow node
                     EVO_FlowNode *cat_fn = NULL;
                     // Added support for EV_UTEST && EV_CTEST for consistancy 116002 MEM 2007-11-02
                     if (ide_comm && ide_comm->get_child_pid() == message3)
                         cat_fn = (EVO_FlowNode *)ide_comm->get_object_ptr();

                     else if (parent_comm)
                         cat_fn = (EVO_FlowNode *)parent_comm->get_object_ptr();

                     if (cat_fn) manage_catsel (cat_fn);
                 }
                 break;
             }
             break;
           case EV_TP_DELETE:  // SHUTDOWN TOOL
           case EV_QUIT:

	      tool_sig_handler(0);
              break;
           default :
              TR_DEBUG2( FLOW_TOOL, BIT_1, 0,
                  "client message %d (%X) not handled", message1,  message1 );
              break;
     }
   }
   UpdateVerifyBinDisplay();
}

void enVisionInitialization ( const char *program_name_local, Widget shell )
{
   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() enter, create resources");


   MTP_Client::SetContext(context);

   ViewState = new int_resource(PRO_INT_CLASS, "viewState","0","0");
   ScaleSize = new double_resource(PRO_DOUBLE_CLASS, "scale","1.000000","1.000000");
   NumOfPorts = new int_resource(PRO_INT_CLASS, "numberOfPorts","1","1");
   ArcPixels = new int_resource(PRO_INT_CLASS, "arcWidth","0","0");
   TooltipDuration = new int_resource(PRO_INT_CLASS, "tooltipDuration","4000","4000");
   askCutQuestion = new int_resource(PRO_INT_CLASS, "askCutQuestion","0","0");
   //SPR150513 Lidia 20.01.2014
   askStartPointQuestion = new int_resource(PRO_INT_CLASS, "askStartPointQuestion","0","0");

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init help, ltx bm ");
   //InitFMHelpServer(EV_FM_TOOL_RPC_FT);
   //setup_bitmap(logoBitmap, "ltx.bm");

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init site number ");
   siteNumber = (ev_SiteNumber)EV_CURTP->GetDisplayableSite();  // 1-14-95 VG
   Expr::SetDisplaySite( siteNumber ); // tell it to the expr!

   // set a global flag to indicate what kind of session is running 2007-11-02 MEM
   envisionSessionType = EV_CURTP->getSessionType();

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init icon gcm ");
   EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

   // set up the icon FlowTool icon
   EV_SetToolXpmIcon( shell, "FlowTool.xpm");

   EV_SetToolTitle(WindowID, XtDisplay(shell),
                   program_name_local, tr_sp->tshost,
                   tr_sp->tcid, EV_CURTP->GetProgNumber(),
                   EV_CURTP->GetDisplayableSite());

   XtUnmanageChild(main_window);
   idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
   {
        SharedMemory::lock shmLock;
        idashboard->SetWatermarkFile(EV_CURTP->GetWatermarkFile());
   }
   MotifCommon::SetPrivacyLabel(privacyLabel, false);
   XtManageChild(main_window);
   XtVaSetValues(main_window,
		 XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		 NULL);

   initalize_gcm ( DisplayP, WindowID, program_name_local );
   gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_1 );  // 2-21-95

   delta_click = LoadDoubleClickDefault(DisplayP, program_name_local);

   pmcache = new pm_cache( WindowID, DisplayP ); // 7-9-98 VG
   validate_dialog = new ProgramValidate(shell);
   flavorFormDialog = new FlavorFinder(EV_FLOWNODE, shell,
                                       (XtCallbackProc)NULL); // unused bfNode::insertObjectCallback);
   paletteFlavorForm = new FlavorFinder(flavorForm1, make_palette);

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init xdefs ");
   evm_create_xdefault_dialog ( shell, gcm, program_name_local , xdef_changed_cb );
   evm_add_xdefault_resource( NumOfPorts );
   evm_add_xdefault_resource( ScaleSize );
   evm_add_xdefault_resource( ViewState );
   evm_add_xdefault_resource( ArcPixels );
   evm_add_xdefault_resource( TooltipDuration );
   evm_add_xdefault_resource( askCutQuestion );
   //SPR150513 Lidia 20.01.2014
   evm_add_xdefault_resource( askStartPointQuestion );
   evm_initialize_xdefault_list ();

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init flow_holder");
   flow_holder = new evm_flowname ( main_window );
   flow_holder->set_tool_exit_function( exit_tool_really_func );
   flow_holder->set_tool_load_function ( load_new_flow );
   flow_holder->set_tool_delo_function ( delete_anon_flow );

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init sub_holder");
   subflow_holder = new evm_flowname ( main_window ); // 1-27-95 VG
   subflow_holder->set_tool_exit_function( exit_tool_really_func );
   subflow_holder->set_tool_load_function ( load_new_subflow );
   subflow_holder->set_tool_delo_function ( delete_anon_subflow );

   XtVaSetValues ( mainWindow, XmNworkWindow, XtParent (suspendWindow), NULL );  // tell it a story... 3-26-95 VG
   morph_bx_selection_dialog ( nodeCalibrationBox, EV_CALIBRATION, NULL );  // 11-2-95 VG

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init palette");

   // create the palette window
   paletteWindow = new palWindow(iconpaletteDrawingArea);

   gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_2 );  // 2-21-95

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init sub popup");
   Widget menu_widget = XmCreatePopupMenu ( subflowList, (String)"subflowPopup", NULL, 0 );
   Widget examine_w   = XtVaCreateManagedWidget ( "examineSubflowButton",   xmPushButtonWidgetClass, menu_widget, NULL );
   XtAddCallback ( examine_w, XmNactivateCallback, (XtCallbackProc)subflow_menu_action, (XtPointer)0 );
   Widget find_w = XtVaCreateManagedWidget (    "findSubflowButton1",      xmPushButtonWidgetClass, menu_widget, NULL );
   XtAddCallback ( find_w, XmNactivateCallback, (XtCallbackProc)subflow_menu_action, (XtPointer)1 );
    // Commenting these choices because they are not implemented. peh 9-30-03
   //Widget clone_w = XtVaCreateManagedWidget (   "cloneSubflowButton",     xmPushButtonWidgetClass, menu_widget, NULL );
   //XtAddCallback ( clone_w, XmNactivateCallback, (XtCallbackProc)subflow_menu_action, (XtPointer)2 );
   Widget clear_w = XtVaCreateManagedWidget (   "clearSubflowButton",     xmPushButtonWidgetClass, menu_widget, NULL );
   XtAddCallback ( clear_w, XmNactivateCallback, (XtCallbackProc)subflow_menu_action, (XtPointer)3 );
   //Widget delete_w = XtVaCreateManagedWidget (   "deleteSubflowButton",     xmPushButtonWidgetClass, menu_widget, NULL );
   //XtAddCallback ( delete_w, XmNactivateCallback, (XtCallbackProc)subflow_menu_action, (XtPointer)4 );

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init  event handlers");
   XtAddEventHandler ( subflowList, ButtonPressMask, False,(XtEventHandler)generic_popup,
			(XtPointer)menu_widget ); // client data pointer

   Widget smenu_widget = XmCreatePopupMenu ( suspendList, (String)"suspendPopup", NULL, 0 ); // 3-16-95 VG
   Widget find1        = XtVaCreateManagedWidget ( "find1Button",   xmPushButtonWidgetClass, smenu_widget, NULL );  // find levels
   XtAddCallback (find1, XmNactivateCallback, (XtCallbackProc)suspend_menu_action, (XtPointer)0 );
   Widget find2 = XtVaCreateManagedWidget (    "find2Button",      xmPushButtonWidgetClass, smenu_widget, NULL ); // find pinstate
   XtAddCallback ( find2, XmNactivateCallback, (XtCallbackProc)suspend_menu_action, (XtPointer)1 );
   Widget find3 = XtVaCreateManagedWidget (   "find3Button",     xmPushButtonWidgetClass, smenu_widget, NULL ); // find microflow
   XtAddCallback ( find3, XmNactivateCallback, (XtCallbackProc)suspend_menu_action, (XtPointer)2 );
   Widget clear1 = XtVaCreateManagedWidget (   "clear1Button",     xmPushButtonWidgetClass, smenu_widget, NULL );
   XtAddCallback ( clear1, XmNactivateCallback, (XtCallbackProc)suspend_menu_action, (XtPointer)3 );

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init  event handlers");
   XtAddEventHandler ( suspendList, ButtonPressMask, False,(XtEventHandler)generic_popup,
                        (XtPointer)smenu_widget ); // client data pointer

   XtAddEventHandler ( iconpaletteTextList, ButtonPressMask, False, (XtEventHandler)cancel_lib_selection,
      (XtPointer)NULL ); // 1-27-95 VG

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init wm_del_win atom");
   Atom WmDeleteWindow = XmInternAtom( DisplayP, (String)"WM_DELETE_WINDOW", False );
    XmAddWMProtocolCallback( shell, WmDeleteWindow, (XtCallbackProc)exit_tool_really, NULL);

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init sheets");
   initialize_sheet();  //SPR143463 LM 27.08.2013
   init_m3_menus( graphicsDrawingArea );  // 1-24-95 VG

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init cats");
   initialize_cats(); // 2-11-95 VG

   calSelectionDialog = new CalObjectDlog(main_window, gcm);
   modeSettingDialog = new ModeSettingsDlog (main_window, gcm); // 117879


   // createthe remaining ui
   majorIdDlog = new MajorIdDlog(main_window, gcm);

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init expr display");

   char *option = NULL;

   option = ArcPixels->ProcessXdefaults( gcm->get_display(), program_name_local );
   if ( option )
     {
       ArcPixels->SetCurrentValue( option );
       ArcPixels->UpdateData();
     }

   option = TooltipDuration->ProcessXdefaults( gcm->get_display(), program_name_local );
   if ( option )
     {
       TooltipDuration->SetCurrentValue( option );
       TooltipDuration->UpdateData();
     }

   option = askCutQuestion->ProcessXdefaults( gcm->get_display(), program_name_local );
   if ( option )
     {
        askCutQuestion->SetCurrentValue( option );
        askCutQuestion->UpdateData();
     }

   //SPR150513 Lidia 20.01.2014
   option = askStartPointQuestion->ProcessXdefaults( gcm->get_display(), program_name_local );
   if ( option )
     {
        askStartPointQuestion->SetCurrentValue( option );
        askStartPointQuestion->UpdateData();
     }

   option = XGetDefault( DisplayP, program_name_local, "sentinalIconMode" ); //Jose' wish = granted.  6-15-95 VG
   if ( option )
     {
       if ( option[0] == 't' || option[0] == 'T' || option[0] == '1' || option[0] == 'y' || option[0] == 'Y' )
	 SentinalIconMode = True;
       else SentinalIconMode = False; // LTXun02509 flowTool take awhile to come up...
     }

   if ( option = XGetDefault( gcm->get_display(), program_name_local, "expressionDisplay" ) ) // 6-7-94 VG
   {
       if ( option[0] == 't' || option[0] == 'T' || option[0] == '1' || option[0] == 'y' || option[0] == 'Y' )  // expression
       {
           if ( ViewState->GetValue() == PORT_FRAME )  //  Expr display SPR143463 LM 27.08.2013
	   {
		spreadsheet->setExprDisplay((int)ev_ShowExpr);
	   }
	   else if ( ViewState->GetValue() == RESULTS_FRAME )
	   {
		resultsheet->setExprDisplay((int)ev_ShowExpr);
	   }
	   else if (ViewState->GetValue() == CALIBRATION_FRAME) {
	        calsheet->setExprDisplay((int)ev_ShowExpr);
	   }
           else if (ViewState->GetValue() == SPEC_FRAME)
           {
	 	specsheet->setExprDisplay((int)ev_ShowExpr);
	   }
           Expr::SetDisplayMode(ev_ShowExpr);
       }
       else  // value display
       {
           if ( ViewState->GetValue() == PORT_FRAME)  //Value display SPR143463 LM 27.08.2013
	   {
		spreadsheet->setExprDisplay((int)ev_ShowValue);
	   }
	   else if ( ViewState->GetValue() == RESULTS_FRAME )
	   {
	   	resultsheet->setExprDisplay((int)ev_ShowValue);
	   }
	   else if (ViewState->GetValue() == CALIBRATION_FRAME) {
		calsheet->setExprDisplay((int)ev_ShowValue);
	   }
	   else if (ViewState->GetValue() == SPEC_FRAME)
	   {
	   	specsheet->setExprDisplay((int)ev_ShowValue);
	   }
           Expr::SetDisplayMode(ev_ShowValue);
       }
   }
   if ( option = XGetDefault( gcm->get_display(), program_name_local, "connectionStyle" ) ) // 6-7-94 VG
   {
       if ( option[0] == 'D' || option[0] == 'd' ) TypeAutoLink = AUTO_DIRECT;
       if ( option[0] == 'V' || option[0] == 'v' ) TypeAutoLink = AUTO_VERT;
       if ( option[0] == 'H' || option[0] == 'h' ) TypeAutoLink = AUTO_HORI;
       if ( option[0] == 'A' || option[0] == 'a' ) TypeAutoLink = AUTO_HORIZ_VERTI;
       if ( option[0] == 'S' || option[0] == 's' ) TypeAutoLink = AUTO_SPLINE;
   }
   if ( ViewState->GetValue() == PORT_FRAME )  //SPR143463 LM 27.08.2013
   {
	if (spreadsheet->getExprDisplay() == (int)ev_ShowExpr ) EVM_set_option ( displayMenu, 1 );
	else if (spreadsheet->getExprDisplay() == (int)ev_ShowValue ) EVM_set_option ( displayMenu, 0);
   }
   else if ( ViewState->GetValue() == RESULTS_FRAME )
   {
	if (resultsheet->getExprDisplay() == (int)ev_ShowExpr ) EVM_set_option ( displayMenu, 1 );
	else if (resultsheet->getExprDisplay() == (int)ev_ShowValue ) EVM_set_option ( displayMenu, 0);
   }
   else if (ViewState->GetValue() == CALIBRATION_FRAME) {
	if (calsheet->getExprDisplay() == (int)ev_ShowExpr ) EVM_set_option ( displayMenu, 1 );
	else if (calsheet->getExprDisplay() == (int)ev_ShowValue ) EVM_set_option ( displayMenu, 0);
   }
   else if (ViewState->GetValue() == SPEC_FRAME) {
	if (specsheet->getExprDisplay() == (int)ev_ShowExpr ) EVM_set_option ( displayMenu, 1 );
	else if (specsheet->getExprDisplay() == (int)ev_ShowValue ) EVM_set_option ( displayMenu, 0);
   }

   EVM_set_option ( viewingMenu, ViewState->GetValue() ); // 3-2-95 VG

//    if ( TypeAutoLink == AUTO_DIRECT )  EVM_set_option ( lineTypeMenu, 0 ); // fix bugs, 6-19-95 VG
//    else if ( TypeAutoLink == AUTO_VERT ) EVM_set_option ( lineTypeMenu, 1 );
//    else if ( TypeAutoLink == AUTO_HORI ) EVM_set_option ( lineTypeMenu, 2 );
//    else if ( TypeAutoLink == AUTO_AUTO ) EVM_set_option ( lineTypeMenu, 3 );
//    else if ( TypeAutoLink == AUTO_SPLINE ) EVM_set_option ( lineTypeMenu, 4 );

    TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init clientmsg handler ");
   XtAddEventHandler ( shell, NoEventMask, TRUE, (XtEventHandler)client_message_handler,  NULL  ); // event handling function
   collect_text_selection_state();  // 2-21-95 VG

#ifdef SEMICON_1998

   FILE *test_icon = NULL;
   int lines = 0;
   char line_buffer[512], tname[128], iname[128];
   const char *filename = NULL;
   filename = tr_find_file ( getenv("PATH"), "test_icons.txt");

   if ( filename )
     {
       test_icon = fopen (filename, "r");
       if (test_icon)
	 {
	   //	   fprintf ( stderr, "Opened test_icons.txt\n");
	   test_semicon = new char_list(1,120);  // list of test names
	   icon_semicon = new char_list(1,120);  // list of icon (ph) names
	   while ( fgets ( line_buffer, 512, test_icon ) )  // walk file
	     {
	       for (int ii=0; ii<240; ii++ ) if ( line_buffer[ii] == '\n' ) line_buffer[ii] = '\0'; // swat linefeeds
	       sscanf ( line_buffer, "%127s %127s", tname, iname );
	       fprintf ( stderr, "%d = %s, %s\n", lines, tname, iname );
	       test_semicon->set_entry ( lines, tname );
	       icon_semicon->set_entry ( lines, iname );
	       lines++;
	     }
	   //	   test_semicon->DebugDump();
	   //	   icon_semicon->DebugDump();
	   fclose (test_icon);
	 }
     }
   //   else fprintf ( stderr, "Couldnt open test_icons.txt\n");

#endif

   {
   SharedMemory::lock shmLock;

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init EV_CURTP->Register()");
   gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_0 );  // 2-21-95
   EV_CURTP->Register();

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init client comms");

   commholder = EV_CURTP->GetCommContainer(); // 88214 9/21/04 VG
   if (commholder)
     {
       ide_comm =commholder->alloc_comm(parent_comm, WindowID,EVC_ide);
       if (ide_comm)
           ide_comm->set_uif1( EVC_flow );
       bin_comm = commholder->reparent_comm(parent_comm,WindowID,EVC_bin);  /// wooohoo a realloc, who's your daddy ///
       levels_comm =commholder->alloc_comm (parent_comm,WindowID,EVC_levels);
       pinstate_comm = commholder->alloc_comm (parent_comm,WindowID,EVC_pinstate);
	   funccall_comm = commholder->alloc_comm(parent_comm,WindowID,EVC_ide);
      }

   build_icon_list();

   //procID = XtAppAddWorkProc ( context, icon_work_proc, NULL ); // 8-3-94 VG
   EV_AttachGhost();


   // if the parent_comm is empty, load the "ActiveFlow" 1-17-95 VG
   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"Enter enVisionInitialization() init parent comm");
   if ( parent_comm )  // check for EV_Comm object present
   {
      // comm object needs to register child for window notifies
      parent_comm->register_child(WindowID);
      BaseSymbol *new_obj = (BaseSymbol *)parent_comm->get_object_ptr();
      if ( new_obj != NULL )
      {
	    if ( new_obj->GetType() == EV_NEW_FLOW ) // is it a FLOW ?
	    {
	      EVO_Flow *flow_ptr = (EVO_Flow *)new_obj;
	      if ( flow_ptr )
	      {
		    TR_DEBUG0( FLOW_TOOL,BIT_2,0,"enVisionInitialization() parent_comm has an object  ");
		    flow_holder->object_change_tool_own ( (BaseSymbol *)flow_ptr );
	      }
	    }
	    if ( new_obj->GetType() == EV_SUBFLOW ) // is it a SUBFLOW ?
	    {  // LTXun10843 tool launch from reference, 4-26-00 VG
	      EVO_SubFlow *sf_ptr = (EVO_SubFlow *)new_obj; // cast away your sins...
	      if (sf_ptr)
	      {
		    EVO_Flow *parent_flow = NULL; // do we need to init the flow context 1st? yes
            bool foundParent = false;
		    int ep = 0, nn = 0, num_ancestors = sf_ptr->NumAncestors(); // find a flow parent
		    for ( nn=0; nn<num_ancestors; nn++)  // otherwise the Test Button may not
		    {                                  // work as expected.
		      parent_flow = ( EVO_Flow *) sf_ptr->GetAncestor(nn);
		      if (parent_flow)  // determine flow context
		      {
			    if ( parent_flow->GetType() == EV_NEW_FLOW ) // found a top level flow
			    { // now findout which entry point the subflow is.
			      for ( ep = (int) EVOF_ON_START; ep < (int)EVOF_USR_DEF_9; ep++ )
			      {
				    if ( sf_ptr == parent_flow->GetEntryPoint( (evo_flow_entry_point)ep ) )
				    {
				      foundParent = true;
				      parent_comm->set_uif1 (ep); // tell the comm object to look up a sf
				      flow_holder->object_change_tool_own ( (BaseSymbol *)parent_flow );
				      parent_comm->notify_parent(EV_CURSOR_CHANGE);
				    }
			      }
			    }
		      }
		    }
            // just feed it an umparented subflow
            if (!foundParent) {
               subflow_holder->object_change_tool_own ( sf_ptr );
            }
	      }
	    }
	    else   // fallback -> do active flow
	    {
	      TR_DEBUG0( FLOW_TOOL,BIT_2,0,"enVisionInitialization() parent_comm - no object, load active flow  ");
	      flow_holder->object_change_tool_own ( EV_CURTP->GetActiveNewFlow () );
	    }
      }
      else  /// parent comm, no contents
	  {
	    TR_DEBUG0( FLOW_TOOL,BIT_2,0,"enVisionInitialization()  parent_comm, object is SHMNULL ");
	    flow_holder->object_change_tool_own ( EV_CURTP->GetActiveNewFlow () );
	  }
      parent_comm->notify_parent(EV_CURSOR_CHANGE);
   }
   else  /// no parent comm, its stand alone
   {
      TR_DEBUG0( FLOW_TOOL,BIT_2,0,"enVisionInitialization()  no parent_comm, load active flow ");
      flow_holder->object_change_tool_own ( EV_CURTP->GetActiveNewFlow () );
   }

   // LTXun03121 the flow tool Test button not in sync 4-22-99 VG
   EV_TESTPROGSTATE state = EV_CURTP->GetState();
   if ( state == EV_TP_BREAK
          || state == EV_TP_CADENCE_BREAK || state == EV_TP_RUNNING ) // 120225 06-10-2008 AE
   {
	 check_test_button_string ( state );  // 1-27-94 VG
	 EVO_FlowNode *curNode = EV_CURTP->GetActiveEVOFlowNode();
	 if(curNode != lastNode)
	   lastNode = curNode;
   }
   } // semaphore dropped

   ProgramControl *pcp = get_program_control();
   if(pcp)
   {
      EVM_set_option ( breakMenu, breakToUi( pcp->getBreak()) );
      EVM_set_option ( traceMenu, traceToUi( pcp->getTrace()) );
      EVM_set_option ( flowPolicyMenu, flowPolicyToUi(pcp->getFlowPolicy()) );
      EVM_set_option ( datalogMenu, datalogToUi(pcp->getDatalog()) );
   }

#if 0 // moved to update_session_state
   // MEM 2009-05-29
   if(envisionSessionType == UNISON_SESSION_TYPE && iconpaletteButton)
   {
     XtUnmanageChild(iconpaletteButton);
   }
#endif

   update_session_state( envisionSessionType ); // reconfigure tool for current session type 125977

   XUndefineCursor( XtDisplay(main_window), XtWindow (main_window) );
   UpdateVerifyBinDisplay();
   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"End enVisionInitialization()");
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
   TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter xdef_changed_cb()");
   subflow_holder->object_change_comm_own ( get_selected_subflow() ); // fall WAY FAR back 3-30-95 VG
   UpdateVerifyBinDisplay();
   TR_DEBUG0( FLOW_TOOL,BIT_2,0," End xdef_changed_cb()");
}

void exit_tool_really(int sig)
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

   static int exit_tool_sema = 0; // 83895 3-10-04 MEM

   TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter exit_tool_really()");

   if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
       exit_tool_sema = 1; // make sure we know we've been here once already
       if (swtest != NULL) // 104427 10-26-2005 MEM
       {
           delete swtest;
           swtest = NULL;
       }

       if (flowTool) {// 08-26-2004 91722 MEM
           // stop listening client message event handling function
           // we cannot accept incoming messages when we are shutting down.
           XtRemoveEventHandler ( flowTool, NoEventMask, TRUE,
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

           // 08-26-2004 91722 MEM
           if (graphicsObj) graphicsObj->clearBufferCanvas();

           // I had a case where a signal came in while in the destructor,
           // but before the pointer was NULLed.  This sent me back here to
           // destruct the same object again ... bad!   2004-01-19 jhj
           if (pmcache) {
              pm_cache *obj_to_delete = pmcache;
              pmcache = NULL;
              delete obj_to_delete;
           }
           if (validate_dialog) {
              ProgramValidate *obj_to_delete = validate_dialog;
              validate_dialog = NULL;
              delete obj_to_delete;
           }
           if (flavorFormDialog) {
              FlavorFinder *obj_to_delete = flavorFormDialog;
              flavorFormDialog = NULL;
              delete obj_to_delete;
           }
           if (paletteFlavorForm) {
              FlavorFinder *obj_to_delete = paletteFlavorForm;
              paletteFlavorForm = NULL;
              delete obj_to_delete;
           }

        #ifdef SEMICON_1998
           if (test_semicon) delete test_semicon;
           if (icon_semicon) delete icon_semicon;
        #endif

	   if (brk_pixmap != None)
	     {
	       if (DisplayP) XFreePixmap( DisplayP, brk_pixmap );
	       else XFreePixmap( tmp_display, brk_pixmap );
	       brk_pixmap = None;
	     }

           SharedMemory::lock shmLock;

           // 145836 MEM delete the UTL_MomentoGroup
           if(m_momentoGroupStore)
           {
             EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
             EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
             XFlush(gcm->get_display());            // now flush that message out quickly

             delete m_momentoGroupStore;
             m_momentoGroupStore = NULL;

             XFlush(gcm->get_display());            // now flush that message out quickly
             EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
             EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                 // Note that we're sort of hacking this but, we don't want the flow tool
                                                                 // to do any further processing when this message is recieved
           }

           if ( subflow_holder )
           {
              BaseSymbol *scurrent_obj = subflow_holder->get_object(); // 1-27-95 VG
              TR_DEBUG1( FLOW_TOOL,BIT_2,0," Enter exit_tool_really() undo subflow_holder obj = 0x%X", scurrent_obj );
              if ( scurrent_obj )
                if ( scurrent_obj->AmIRegistered() )
                {
                    TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter exit_tool_really() undo subflow_holder, is registered, dumping");
                    scurrent_obj->UnRegister (); // unregister object
					UnRegisterSubFlowTestGroups(( EVO_SubFlow*)scurrent_obj); // vsargsya 2014_03_13 SPR 152142
                }
              evm_noname *obj_to_delete = subflow_holder;
              subflow_holder = NULL;
              delete obj_to_delete;
           }

           if ( flow_holder )
           {
              BaseSymbol *current_obj = flow_holder->force_get_object();
              TR_DEBUG1( FLOW_TOOL,BIT_2,0," Enter exit_tool_really() undo flow_holder obj = %X",current_obj );
               if ( current_obj )
                   if ( current_obj->AmIRegistered() )
                   {
                     TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter exit_tool_really() undo flow_holder, is registered, dumping");
                     current_obj->UnRegister (); // unregister object
                   }
               evm_noname *obj_to_delete = flow_holder;
               flow_holder = NULL;
               delete obj_to_delete;
           }

           {
               TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter exit_tool_really() unregister TP");
               EV_CURTP->UnRegister(); // 6-19-92 VG to bad window problems
           }

	   //  SPR155972 8.01.2015 Lidia
           if ( parent_comm && parent_comm->get_child_wid())
               parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool

	   commholder = EV_CURTP->GetCommContainer(); // 88214 9/21/04 VG
	   if (commholder)
	     {
		   if ( parent_comm && ide_comm ) {
			   ide_comm->set_parent_comm(0);
			   ide_comm->set_parent_wid(parent_comm->get_parent_wid());
			   ide_comm->set_uif1(0);
		   }
		   if ( parent_comm && bin_comm ) {
			   bin_comm->set_parent_comm(0);
			   bin_comm->set_parent_wid(parent_comm->get_parent_wid());
		   }
		   if ( parent_comm && expr_comm ) {
			   expr_comm->set_parent_comm(0);
			   expr_comm->set_parent_wid(parent_comm->get_parent_wid());
		   }
		   if ( parent_comm && levels_comm ) {
			   levels_comm->set_parent_comm(0);
			   levels_comm->set_parent_wid(parent_comm->get_parent_wid());
		   }
		   if ( parent_comm && pinstate_comm ) {
			   pinstate_comm->set_parent_comm(0);
			   pinstate_comm->set_parent_wid(parent_comm->get_parent_wid());
		   }
		   if ( parent_comm && funccall_comm ) {
			   funccall_comm->set_parent_comm(0);
			   funccall_comm->set_parent_wid(parent_comm->get_parent_wid());
		   }
	       commholder->dealloc_comm (parent_comm );
           ide_comm = NULL;
	       bin_comm = NULL;
	       expr_comm = NULL;
	       levels_comm = NULL;
	       pinstate_comm = NULL;
		   funccall_comm = NULL;
	       parent_comm = NULL;
           }

           evm_destroy_xdefault_dialog ();
           if (paletteWindow) {
              palWindow *obj_to_delete = paletteWindow;
              paletteWindow = NULL;
              delete obj_to_delete;
           }

           zap_subflow_stack();   // 2-21-95 VG

           // 2/96 these deletes have problems, lots of FMR's, FMW's, and FUM's....
           //delete gcm;
           //delete sheet_frame;
           //delete menu_control_sheet;
       }
       if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
       // 08-26-2004 91722 MEM
       tmp_display = NULL;
       if (DisplayP) XCloseDisplay(DisplayP);
       DisplayP = NULL;
       TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter exit_tool_really() before tr_cleanup");

       tr_cleanup();
   }

   exit(0); 
}

void tool_cleanup()  // put things here that need to be de-alloced when the
{                    // program is terminated by any means.
    SharedMemory::lock shmLock;
    // 145836 MEM
    if(m_momentoGroupStore)
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      delete m_momentoGroupStore;
      m_momentoGroupStore = NULL;

      XFlush(gcm->get_display());            // now flush that message out quickly
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we don't want the flow tool
                                                          // to do any further processing when this message is recieved

    }

    TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter tool_cleanup()");
    ev_reset_X11_error_handlers();   // send x errors to stdout
    if ( parent_comm != NULL )      // speed of the motif program 4-16-92 VG
      parent_comm->unregister_child( parent_comm->get_child_wid() );
    BaseSymbol *current_obj = flow_holder->force_get_object();
    if ( current_obj )
      if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
    current_obj = subflow_holder->get_object();
    if ( current_obj )
      if ( current_obj->AmIRegistered() )
	  {
		 current_obj->UnRegister (); // unregister object
		 UnRegisterSubFlowTestGroups(( EVO_SubFlow*)current_obj);  // vsargsya 2014_03_13 SPR 152142
	  }
    tr_cleanup();
    TR_DEBUG0( FLOW_TOOL,BIT_2,0," End tool_cleanup()");
}


void set_message_text ( Widget w, const char* string ) // 8-4-93 VG
{
   TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter set_message_text()");
   if ( string == NULL )  XmTextSetString( w, (char *)"" );
     else XmTextSetString( w, (char *)string );
   TR_DEBUG0( FLOW_TOOL,BIT_2,0," End set_message_text()");
}


// access for contrasting color with dynamic use
// from bin_motif/bgo.cxx 7-30-2010 VG
int get_contrasting_fg ( int gcm_color_index )
{
  if ( gcm_color_index >= 0 && gcm_color_index < MAX_CCOLOR )
    return ( good_fg[gcm_color_index] );
  else return 0;
}

// recalc when a xdef color changes 9-24-93 VG
// from bin_motif/bgo.cxx 7-30-2010 130662
void recalc_contrasting_fg()
{
  int ii = 0;
  XColor color = XColor();
  for( ii = 0; ii < MAX_CCOLOR; ii++ )
    {
      color.pixel = gcm->get_color( ii );  // gcm access
      color.flags = DoRed|DoGreen|DoBlue;
      XQueryColor ( gcm->get_display(),  gcm->get_cmap(), &color );
      // color to intensity conversion
      if  ( ( ( color.red * 0.3 ) + ( color.green * .6 ) + ( color.blue * .11 ) ) >  32000 )
	good_fg[ii] = gcm->get_color( GCM_BLACK );
      else
	good_fg[ii] = gcm->get_color( GCM_WHITE );
    }
}

void initalize_gcm ( Display *dpy, Window wid, const char * )  // generic gcm initialization
{
   TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter initalize_gcm()");

   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   // WindowID = wid; // 08-26-2004 91722 MEM
   // DisplayP = dpy;
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )
   {
      gcm->set_display(dpy);
      gcm->set_screen ( DefaultScreen( gcm->get_display() ));
      gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
      gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() ));
      if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
      else  gcm->mono_init();

      gcm->init_tool_fonts(program_name);

      gcm->init_font ( FONT_6pt, gcm->get_display(), "variable", "6ptFont", program_name );
      gcm->init_font ( FONT_8pt, gcm->get_display(), "variable", "8ptFont", program_name );
      gcm->init_font ( FONT_10pt, gcm->get_display(), "variable", "10ptFont", program_name );
      gcm->init_font ( FONT_12pt, gcm->get_display(), "variable", "12ptFont", program_name );
      gcm->init_font ( FONT_14pt, gcm->get_display(), "variable", "14ptFont", program_name );
      gcm->init_font ( FONT_18pt, gcm->get_display(), "variable", "18ptFont", program_name );
      gcm->init_font ( FONT_24pt, gcm->get_display(), "variable", "24ptFont", program_name );
      gcm->init_font ( FONT_34pt, gcm->get_display(), "variable", "34ptFont", program_name );

      gcm->init_tool_colors(program_name);

      gcm->init_color( SPEC_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),       "#b5b5FF" /*blue*/, "SpecTitle", program_name, GCM_BLACK );
      gcm->init_color( CATEGORY_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),   "#343434", "CellForeground", program_name, GCM_BLACK );
      gcm->init_color( CATSEL_BORDER_COLOR, gcm->get_display(), gcm->get_cmap(),   "#000000", "CellBorder", program_name, GCM_WHITE );
      gcm->init_color( ICON_BORDER_COLOR, gcm->get_display(), gcm->get_cmap(),     "#C0C0C0" /*gray*/, "IconBorder", program_name, GCM_WHITE );
      gcm->init_color( ICON_SELECT_COLOR, gcm->get_display(), gcm->get_cmap(),     "#EE82EE" /*violet*/, "CellSelect", program_name, GCM_WHITE );
      gcm->init_color( ICON_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),       "#FFFF00" /*yellow*/, "IconText", program_name, GCM_WHITE );
      gcm->init_color( ICON_BACKGROUND_COLOR, gcm->get_display(), gcm->get_cmap(), "#B1ACB1" /*gray*/, "IconBackground", program_name, GCM_BLACK );
      gcm->init_color( PORT_COLOR, gcm->get_display(), gcm->get_cmap(),       "#ffe5c7" /*lighttan*/, "PortBackground", program_name, GCM_WHITE );
      gcm->init_color( PORT_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),            "black", "PortText", program_name, GCM_BLACK );
      gcm->init_color( INPORT_COLOR, gcm->get_display(), gcm->get_cmap(),            "#dddd97", "InportBackground", program_name, GCM_BLACK );
//      gcm->init_color( TRACE_COLOR, gcm->get_display(), gcm->get_cmap(),           "#FFFF00" /*yellow*/, "Trace", program_name, GCM_WHITE );
//      gcm->init_color( LINE_COLOR, gcm->get_display(), gcm->get_cmap(),            "#889898" , "line", program_name, GCM_WHITE );
      gcm->init_color( ALIGNMENT_GRID_COLOR, gcm->get_display(), gcm->get_cmap(),  "#00FFFF" /*cyan*/, "Grid", program_name, GCM_WHITE );
      gcm->init_color( ARC_FG, gcm->get_display(), gcm->get_cmap(),                "#EFE5E5", "ArcCountForeground", program_name, GCM_WHITE );
      gcm->init_color( ARC_BG, gcm->get_display(), gcm->get_cmap(),                "#000000", "ArcCountBackground", program_name, GCM_BLACK );
      gcm->init_color( FT_GRAPHICS_BACKGROUND, gcm->get_display(), gcm->get_cmap(),  "#656565", "GraphicsBackground", program_name, GCM_BLACK );
      gcm->init_color( FT_SUBFLOW_BACKGROUND, gcm->get_display(), gcm->get_cmap(),  "#d2b48c", "SubflowBackground", program_name, GCM_BLACK );
      gcm->init_color( VERIFY_BIN_COLOR, gcm->get_display(), gcm->get_cmap(),"#882020", "verifyBinDisabledColor", program_name, GCM_BLACK );

      gcm->init_color( FT_TXT_COLOR_0, gcm->get_display(), gcm->get_cmap(), "#FF0000",  "textColor0", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_1, gcm->get_display(), gcm->get_cmap(), "#00FF00",  "textColor1", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_2, gcm->get_display(), gcm->get_cmap(), "#0000FF",  "textColor2", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_3, gcm->get_display(), gcm->get_cmap(), "#00FFFF",  "textColor3", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_4, gcm->get_display(), gcm->get_cmap(), "#FFFF00",  "textColor4", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_5, gcm->get_display(), gcm->get_cmap(), "#D180E4",  "textColor5", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_6, gcm->get_display(), gcm->get_cmap(), "#E46800",  "textColor6", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_7, gcm->get_display(), gcm->get_cmap(), "#C5D80F",  "textColor7", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_8, gcm->get_display(), gcm->get_cmap(), "#00B659",  "textColor8", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_9, gcm->get_display(), gcm->get_cmap(), "#FFC5D1",  "textColor9", program_name, GCM_WHITE );
      gcm->init_color( FT_TXT_COLOR_10, gcm->get_display(), gcm->get_cmap(), "#F3AE00", "textColor10", program_name, GCM_BLACK );

      gcm->init_color( HEADING_COLUMN_COLOR, gcm->get_display(), gcm->get_cmap(),"#C0C0C0", "headingColumnColor", program_name, GCM_BLACK );
      gcm->init_color( FT_TV_COLOR_0, gcm->get_display(), gcm->get_cmap(), "#222299",  "traverseColor0", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_1, gcm->get_display(), gcm->get_cmap(), "#35afb5",  "traverseColor1", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_2, gcm->get_display(), gcm->get_cmap(), "#229922",  "traverseColor2", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_3, gcm->get_display(), gcm->get_cmap(), "#6e3596",  "traverseColor3", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_4, gcm->get_display(), gcm->get_cmap(), "#ca865b",  "traverseColor4", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_5, gcm->get_display(), gcm->get_cmap(), "#68a968",  "traverseColor5", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_6, gcm->get_display(), gcm->get_cmap(), "#992222",  "traverseColor6", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_7, gcm->get_display(), gcm->get_cmap(), "#565456",  "traverseColor7", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_8, gcm->get_display(), gcm->get_cmap(), "#2277cc",  "traverseColor8", program_name, GCM_WHITE );
      gcm->init_color( FT_TV_COLOR_9, gcm->get_display(), gcm->get_cmap(), "#785867",  "traverseColor9", program_name, GCM_WHITE );
      gcm->init_color(FT_TV_COLOR_10, gcm->get_display(), gcm->get_cmap(), "#678678", "traverseColor10", program_name, GCM_BLACK );

      gcm->init_bin_colors( FT_BIN_COLOR_0, program_name );

      gcm->init_gc ( -1, wid, GCM_TEXT_FONT, 0 );   // init all GCs

      if ( gcm->get_planes() > 1 )
       gcm->color_init(); // color initialization
      else
       gcm->mono_init();

      gcm->scan_Xdefaults ( program_name );

      gcm->change_font_in_gc ( GCM_TEXT_FONT, GCM_4 );
      gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
      gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
      gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
      gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_5, gcm->get_display(), WindowID, XC_iron_cross );
      gcm->init_standard_cursor ( GCM_CURSOR_6, gcm->get_display(), WindowID, XC_fleur );

      // calc complementary colors 130662
      recalc_contrasting_fg();
  }
  TR_DEBUG0( FLOW_TOOL,BIT_2,0,"End initalize_gcm()");
}

void ChangeSiteID( ev_SiteNumber newID )
{
	EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
	tr_sp->tcid, EV_CURTP->GetProgNumber(),newID);
	siteNumber = newID; // redundent if called from siteChangeCB
        if ( ViewState->GetValue() == PORT_FRAME) {
	     spreadsheet->set_site_num(siteNumber);
	}
	else if ( ViewState->GetValue() == RESULTS_FRAME) {
	     resultsheet->set_site_num(siteNumber);
	}
	else if (ViewState->GetValue() == CALIBRATION_FRAME) {
	     calsheet->set_site_num(siteNumber);
	}
	else if (ViewState->GetValue() == SPEC_FRAME) {
	     specsheet->set_site_num(siteNumber);
	}
        Expr::SetDisplaySite( siteNumber ); // tell it to the expr!
        EVO_SubFlow * cur_obj = get_selected_subflow();
	if ( ViewState->GetValue() == PORT_FRAME ) {
             spreadsheet->RefreshAll(cur_obj);
	}
	else if ( ViewState->GetValue() == RESULTS_FRAME ) {
	     resultsheet->RefreshAll(cur_obj);
	}
	else if ( ViewState->GetValue() == CALIBRATION_FRAME )
        {
	     calsheet->RefreshAll(cur_obj);
        }
        else if ( ViewState->GetValue() == SPEC_FRAME )
        {
	     specsheet->RefreshAll(cur_obj);
        }
        else
        {
             simp_multitrace_subflow();  // if they have single site trace on... 2-22-95 VG
	     graphicsObj->canvas()->refreshCanvas();
        }
}

void siteChangeCB(Widget parent,XtPointer,XtPointer)
{
	siteNumber = (ev_SiteNumber)enVision_get_site(parent);
	ChangeSiteID( siteNumber );
}


//======================================================================
//
// unison breakpoints (lots of code copied from optool)
// fyi the header file is /vobs/bifs/include/Breakpoint.h
//
//======================================================================

extern void breakMenu_callback(Widget, XtPointer, XtPointer);

// 125977 add unison breakpoints to flow
// function to guss up the Break option menu
void change_break_menu ( EVX_SESSION_TYPE sessiontype,
			 const char *omb,
			 const char *entry1,
			 const char *entry2,
			 const char *entry3,
			 const char *entry4 )
{
    Widget somb = breakMenu; // get the option menu
    if (somb)
    {
	if ( XmIsRowColumn(somb) ) // check widget type == XmRowColumn
	{
	    unsigned char sombt = XmWORK_AREA;
	    XtVaGetValues(somb, XmNrowColumnType, &sombt, NULL);
	    if (sombt == XmMENU_OPTION) // check widget type == XmMENU_OPTION.
	    {
		XmString mystr = NULL;
		Widget submenu = NULL;  // widget for popup menu
		XtVaGetValues( somb, XmNsubMenuId, &submenu, NULL ); // get popup menu from optionmenu
		if (submenu)
		{
		    int nn, numc = 0;  // number of children in the popup menu
		    Widget *children = NULL;  // widgets in the popup menu
		    XtVaGetValues ( submenu, XmNchildren, &children, XmNnumChildren, &numc, NULL );
		    if ( children && numc > 0 )   // check to make sure
		    {
			for (nn=0; nn<numc; nn++)
			{
			    if ( nn==0 && entry1 != NULL ) // change entry1 label
			    {
				mystr = XmStringCreateSimple((char *)entry1 ); // create the new label
				XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
				XmStringFree(mystr);
			    }
			    else if ( nn==1 && entry2 != NULL )
			    {
				mystr = XmStringCreateSimple((char *)entry2 ); // create the new label
				XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
				XmStringFree(mystr);
			    }
			    else if ( nn==2 && entry3 != NULL )
			    {
				mystr = XmStringCreateSimple((char *)entry3 ); // create the new label
				XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
				XmStringFree(mystr);
			    }
			    else if ( nn==3 && entry4 != NULL )
			    {
				mystr = XmStringCreateSimple((char *)entry4 ); // create the new label
				XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
				XmStringFree(mystr);
				XtRemoveAllCallbacks (children[nn], XmNactivateCallback);
				if (sessiontype == EVX_UNISON_SESSION_TYPE) // Clear
				    XtAddCallback(children[nn], XmNactivateCallback, breakMenu_callback, (XtPointer)4);
				else                                        // Trigger
				    XtAddCallback(children[nn], XmNactivateCallback, breakMenu_callback, (XtPointer)3);
			    }
			    else
				XtUnmanageChild (children[nn]); // hide this entry
			}
		    }
		}
	    }
	}
    }
}

// breakpoint dialog box OK callback  125977
void brkfinder_ok_callback(Widget widget, XtPointer, XtPointer call )
{
  XmSelectionBoxCallbackStruct *acs = (XmSelectionBoxCallbackStruct*)call;
  char *text = NULL;
  int nn = 0, cc = 0;
  XmStringTable allitems = NULL, selected_items; // Note : do NOT free. This means you.
  int selected_item_count = 0, allcount = 0 ;
  int *selected_item_positions = NULL;
  BOOL selectx = false;
  Widget xlist = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );
  char *new_bname = NULL;
  UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();

  // note to maintainers : since this selection dialog box has had is
  // XmNselectionPolicy changed to XmMULTIPLE_SELECT, some things dont work
  // exactly right for this mode. if you double click selections, it builds
  // a string and jams it into the text field (bad). we only want text that
  // the user enters, and we can find this out by looking at the event->type,
  // for text entry it will be KeyPress(2) for all other actions it will be
  // ButtonRelease(5), and we will ignore this text. you dont wanna know how
  // I found this out...

  switch ( acs->reason )
    {
    case XmCR_OK:
    case XmCR_APPLY:
      {
	// this section of code handles typed in text strings in the selection dialog
	if (XmStringGetLtoR( acs->value, XmSTRING_DEFAULT_CHARSET, &new_bname ))
	  {
	    if (new_bname  // if the name has contents, send it upstream
		&& strlen(new_bname) > 0
		&& acs->event->type == KeyPress ) // magic when the selection box has multiple select turned on
	      {                            // and the user enters text in the text area.
		UTL_BreakpointCore *utl_bcore = EV_CURTP->GetBreakpointCore();
		if (utl_bcore)
		  utl_bcore->RegisterBreakpoint( (const char*)new_bname ); // register the name
		if (utl_bset)
		  utl_bset->Select( new_bname  ); // and select it
		free ( new_bname ); // and clean up
	      }
	  }

	// this section processes changes in the list selection
	if (xlist && XmIsList(xlist) && utl_bset )
	  {
	    XtVaGetValues( xlist, XmNitems, &allitems,
			   XmNitemCount, &allcount,
			   XmNselectedItems, &selected_items,
			   XmNselectedItemCount, &selected_item_count, NULL );


	    for ( nn=0; nn<allcount; nn++ )
	      {
		selectx = false;
		if ( XmStringGetLtoR ( allitems[nn], XmSTRING_DEFAULT_CHARSET, &text ) )
		  {
		    for ( cc=0; cc<selected_item_count; cc++ )
		      if ( XmStringCompare ( allitems[nn], selected_items[cc]) ) selectx = true;

		    TR_DEBUG4( FLOW_TOOL, BIT_6, 0, "brkfinder_ok_callback() allitems[%d] = [%d]`%s` = %s",
			       nn, nn+1, text?text:"NULL", selectx ?"Selected":"Unselected" );

		    if (selectx) utl_bset->Select( text );
		    else utl_bset->Deselect( text );
		  }
	      }
	  }
      }
    case XmCR_CANCEL:
    default:
      break;
    }
  // and update the break text since it doesnt have an event to do this
   if (brkField && utl_bset )
     XmTextFieldSetString(brkField, (char*)utl_bset->GetToolString() );
}

// fill the breakpoint dialog box 125977
void brkfinder_map_callback(Widget widget, XtPointer data, XtPointer call )
{
  UTL_BreakpointCore *utl_bcore = EV_CURTP->GetBreakpointCore();
  Widget xlist = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );
  if (xlist && XmIsList(xlist) && utl_bcore )
    {
      XmListDeleteAllItems(xlist); // clear list
      XmString xmstr = NULL;

      UTL_BreakpointList utl_blist = utl_bcore->GetList( UTL_BPL_RegisterAndUsed );

      // do a 2 pass loop of items, 1st pass add names to the list
      for( UTL_BreakpointList::const_iterator iter = utl_blist.begin(); iter != utl_blist.end(); iter++ )
	{
	  xmstr = XmStringCreateSimple( (char*)iter->name.c_str() );
	  XmListAddItem (xlist, xmstr, 0 );
	  XmStringFree((XmString)xmstr );
	}

      // 2nd pass, select items in the list
      for( UTL_BreakpointList::const_iterator iter = utl_blist.begin(); iter != utl_blist.end(); iter++ )
	{
	  if ( iter->flags.selected ) // its selected
	    {
	      xmstr = XmStringCreateSimple( (char*)iter->name.c_str() );
	      XmListSelectItem (xlist, xmstr, False );
	      XmStringFree((XmString)xmstr );
	    }
 	}
    }
  // because we turned on multiple select in the list, the native behavior
  // for a selectiondialog is to put a selection string in the text, in our
  // case thats bad, clear it.
  Widget xtext = XmSelectionBoxGetChild ( widget, XmDIALOG_TEXT );
  if (xtext)
    XmTextSetString(xtext, NULL );
}

// spawn the breakpoint finder dialog box 125977
void spawn_brkfinder(Widget widget, XtPointer data, XtPointer call )
{
  // note uic_widget is a global variable for the top window of optool
  if ( brkFinder == NULL && main_window )
    {
      brkFinder = XmCreateSelectionDialog( main_window, (String)"brkFinder", NULL, 0 );
      XtAddCallback ( brkFinder, XmNokCallback, (XtCallbackProc)brkfinder_ok_callback, NULL );
      XtAddCallback ( brkFinder, XmNmapCallback, (XtCallbackProc)brkfinder_map_callback, NULL );
      XtUnmanageChild ( XmSelectionBoxGetChild ( brkFinder, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( brkFinder, XmDIALOG_APPLY_BUTTON ));
      Widget xlist = XmSelectionBoxGetChild ( brkFinder, XmDIALOG_LIST );
      XtVaSetValues( xlist, XmNselectionPolicy, XmMULTIPLE_SELECT, NULL );  // fix0R the list...
      XmString title = XmStringCreateSimple((char*)"Breakpoint Finder");
      XmString message = XmStringCreateSimple((char*)"Enter new Breakpoint name");
      XtVaSetValues(brkFinder, XmNdialogTitle, title, XmNselectionLabelString, message, NULL );
      XmStringFree(title);
      XmStringFree(message);
    }

  if (brkFinder)
    {
      if (!XtIsManaged(brkFinder)) // if it is not displayed
	XtManageChild (brkFinder); // bring it up
      else
	XtCallCallbacks ( brkFinder, XmNmapCallback, NULL ); // else manually call map callback
    }

  // and update the break text
   UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();
   if (brkField && utl_bset )
     XmTextFieldSetString(brkField, (char*)utl_bset->GetToolString() );
}


// this is SOOOOO unintuative, but surprisingly STILL
// works with Motif. You return the widget position you'd
// like your (next) widget to be created at, we know its
// 1 otherwise, we'd have to do some sort of dance to
// figure it out.
Cardinal stupid_insert_func (Widget)
{
  return 1;
}

// creates the breakpoint combobox
void create_unision_breakcombo() // 125977
{
  if ( brkForm != NULL ) return; // weve SO done this.

  Arg args[20];
  int ac = 0;
  Pixel bg = 0, fg = 1;
  int planes = 0;

  // make the rowcolumn insert the new widget where WE want it.
  XtVaSetValues( setupTraceRowColumn, XmNinsertPosition, stupid_insert_func, NULL);
  XtVaGetValues( setupTraceRowColumn,
		    XmNbackground, &bg, // for pixmap creation
		    XmNforeground, &fg, // for pixmap creation
		    NULL);
  planes = XDisplayPlanes( XtDisplay(setupTraceRowColumn),
			   DefaultScreen(XtDisplay(setupTraceRowColumn)) ); // for pixmap creation

  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;  // XmRESIZE_GROW ); ac++;   // make form 1st
  XtSetArg(args[ac], XmNresizable, False );  ac++;           // dont resize children
  XtSetArg(args[ac], XmNwidth, UBREAK_WIDTH ); ac++;
  Widget brkForm = XmCreateForm( setupTraceRowColumn, (String) "xForm", args, ac);

  // embed icon for button...
  brk_pixmap = XCreatePixmapFromBitmapData( XtDisplay(setupTraceRowColumn),
					    XtWindow(setupTraceRowColumn),
					    (char*)opbreakpoint_bits,
					    opbreakpoint_width,
					    opbreakpoint_height,
					    fg, bg, planes );
  ac = 0;
  XtSetArg(args[ac], XmNlabelType, XmPIXMAP); ac++;
  XtSetArg(args[ac], XmNlabelPixmap, brk_pixmap ); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(args[ac], XmNtopOffset, 3 ); ac++;	  // to make it match the existing controls
  XtSetArg(args[ac], XmNbottomOffset, 3 ); ac++;
  XtSetArg(args[ac], XmNwidth, WIDGET_HEIGHT ); ac++;
  brkButton = XmCreatePushButton( brkForm, (String) "brkButton", args, ac);
  XtManageChild(brkButton);

  ac = 0;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET ); ac++;
  XtSetArg(args[ac], XmNleftWidget, brkButton ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(args[ac], XmNrightOffset, 40 ); ac++; // to make it match the existing controls
  XtSetArg(args[ac], XmNtopOffset, 2 ); ac++;
  XtSetArg(args[ac], XmNbottomOffset, 2 ); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(args[ac], XmNeditable, False ); ac++;
  XtSetArg(args[ac], XmNcursorPositionVisible, False ); ac++;
  brkField = XmCreateTextField( brkForm, (String) "brkField", args, ac);
  XtManageChild(brkField );
  XtManageChild(brkForm);

  XtAddCallback( brkButton, XmNactivateCallback,
		 (XtCallbackProc)spawn_brkfinder, (XtPointer)0);
}


// 125977 add unison breakpoints to flow
// this function is called when the session state
// changes and gui elements must change.
void update_session_state( EVX_SESSION_TYPE sessiontype )
{
  switch ( sessiontype )
    {
    case EVX_NO_SESSION_TYPE: // we'll assume this will set the tool back
      break;

    case EVX_UNISON_SESSION_TYPE : // switch to unison mode
      {
	// switch in the unison Break menu items
 	change_break_menu ( sessiontype, "Break", "Off", "On", "Fail", "Clear" );

	// switch out legacy trace menu
	if ( traceMenu )
	  if ( XtIsManaged( traceMenu ) )
	    XtUnmanageChild ( traceMenu );

	// switch in breakpoint button/text assembly
	create_unision_breakcombo();  // create once

	if (brkField && XtIsManaged(brkField) ) // initial conditions 125979
	  {
	    UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();
	    if ( utl_bset )
	      XmTextFieldSetString( brkField, (char*)utl_bset->GetToolString() );
	  }

	// fix everything...
	XtManageChild ( XtParent(traceMenu ) );

	init_m3_unison_menus();

	// palette == 10
	menu_control->hide_menu_entry( FT_MENU_BACKGROUND, 10); // palette <--- greyed/hidden in unison

	if( iconpaletteButton) XtUnmanageChild(iconpaletteButton);

      }
      break;


   default :
      break;
    }
}


//////////////////////////////////////////////////


evm_flowname::evm_flowname( Widget toplevel_widget )
  : evm_noname_privacy (toplevel_widget),
    m_nosemfullname(NULL)
{
}

evm_flowname::~evm_flowname()
{
  if ( noname_dialog != NULL)
    {
      XtUnrealizeWidget (noname_dialog);
      noname_dialog = NULL;
    }
  object_ptr = NULL;
  new_object_ptr = NULL;
  old_object_ptr = NULL;  // 2-19-95 VG
  if (m_nosemfullname)
    free(m_nosemfullname);
  m_nosemfullname = NULL;
}

void evm_flowname::set_nosemname ( const char *newname )
{
  if (m_nosemfullname)
    {
      free(m_nosemfullname);
      m_nosemfullname= NULL;
    }

  if (newname )
    m_nosemfullname = strdup (newname);
}

void evm_flowname::process_object_change ( BaseSymbol *basesymbol_ptr, int owner )
{
  evm_noname_privacy::process_object_change ( basesymbol_ptr, owner );

  if ( object_ptr )
  {
    SharedMemory::lock shmLock;
    set_nosemname ( object_ptr->GetFullName() );
  }
  else set_nosemname (NULL);

}


void evm_flowname::clear_object_reference()
{
  object_ptr = NULL;                  // mainly to cleanup this object when
  new_object_ptr = NULL;              // the current_object is deleted.
  object_owner = EVM_NONAME_NO_OWN;
  new_object_owner = EVM_NONAME_NO_OWN;
  tool_exit_confirm = False;
  old_object_ptr = NULL; // 2-19-95 VG
  set_nosemname(NULL);
}

const char *evm_flowname::nosemFullname()
{
  return m_nosemfullname;
}

// 2014_03_28 vsargsya 152554
void CreateStartPointWarning(XtCallbackProc callbackProc, XtPointer client)
{
	bool hide_dialog = (bool)askStartPointQuestion->GetValue();
	Cardinal ac = 0;
	Arg wargs[8];
	if (startpointwarn == NULL)
	{
		startpointwarn = XmCreateMessageDialog(main_window, (String)"StartPoint_Exposition", NULL, 0);
		XmString messS = XmStringCreateLtoR((String)"Continuing will leave this SubFlow.\n"
											"without a StartPoint.\n"
											"Do you want to continue?",
											XmSTRING_DEFAULT_CHARSET);
		// fix message
		ac = 0;
		XtSetArg(wargs[ac], XmNmessageString, messS); ac++;
		XtSetValues(startpointwarn, wargs, ac);
		XmStringFree(messS);

		// create check button
		ac = 0;
		messS = XmStringCreateSimple((char *)"Don't Ask Again For this Session");
		XtSetArg(wargs[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
		XtSetArg(wargs[ac], XmNindicatorType, XmN_OF_MANY); ac++;
		XtSetArg(wargs[ac], XmNlabelString, messS); ac++;
		startpointask = XmCreateToggleButton(startpointwarn,
											 (String)"cutAskToggleButton" /* Fix for -Wwrite-strings */,
											 wargs,
											 ac);
		XtManageChild(startpointask);
		XtAddCallback(startpointask, XmNvalueChangedCallback, (XtCallbackProc)ChangeStartPointDontAsk, (XtPointer)NULL);
		XtUnmanageChild(XmMessageBoxGetChild(startpointwarn, XmDIALOG_HELP_BUTTON));
	}

	if (startpointask)
		XmToggleButtonSetState(startpointask, (bool)askStartPointQuestion->GetValue(), false);

	if (!hide_dialog) // let the dialog take the action, if wanted
	{
		XtRemoveAllCallbacks(startpointwarn, XmNokCallback);
		XtAddCallback(startpointwarn, XmNokCallback, callbackProc, client);
		XtManageChild(startpointwarn);
	}
	else // just do the action without show the dialog
	{
		callbackProc(NULL, client, NULL);
	}
}


