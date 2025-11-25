///////////////////////////////////////////////////////////////////////////////////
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
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 99-09-15  JHJ       LTXun04604: Fixed EV_Comm tool names.
//

#include <tool_globals.hxx>
#include "include/evm_messagebox.hxx"
#include "include/common_code.hxx"
#include <evxa/ProgramControl.hxx>
#include <X11/cursorfont.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#include <evm_fast_help.hxx>
#include <UTL_UDSTaskDescription.h>
#include "include/dev/ToolManager.h"  // 154512
#include <iostream>


extern void find_breakpoint_object ( Widget, XtPointer , XtPointer);

//extern void find_breakpoint( Widget, XtPointer, XtPointer);
extern void enter_breakpoint_name (Widget wid, XtPointer, XtPointer call);
extern void got_breakpoint_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
extern void edit_cut(Widget, XtPointer, XtPointer );       // in callbacks.cxx
extern void edit_paste(Widget, XtPointer, XtPointer );     // in callbacks.cxx
extern void edit_copy(Widget, XtPointer, XtPointer );      // in callbacks.cxx
extern void edit_cleanup(Widget, XtPointer, XtPointer);    // in callbacks.cxx
extern void spawn_editCellBreakFinder(Widget widget, XtPointer data, XtPointer call ) ;
EVX_SESSION_TYPE envisionSessionType = EVX_NO_SESSION_TYPE; // enVision, cadence or Unison
static int already_been_here = 0;
static bool one_time_only = false;

static  const char* specBitmap = "SpecTool.xpm";
static  const char* levelsBitmap = "LevelsTool.xpm";
static  const char* flowBitmap = "FlowTool.xpm";
static  const char* etestBitmap = "TestTool.xpm";
static  const char* timingBitmap = "WaveFormTool.xpm";
static  const char* patternBitmap = "PatternTool.xpm";
static  const char* configBitmap = "ConfigTool.xpm";
static  const char* logtBitmap = "LogTool.xpm";
static  const char* triggerBitmap = "TriggerTool.xpm";
static  const char* pstBitmap = "PatternSequenceTool.xpm";
static  const char* pvBitmap = "PlotViewTool.xpm";
static  const char* pdBitmap = "PlotDataTool.xpm";
static  const char* axisBitmap = "AxisTool.xpm";
static  const char* exprBitmap = "ExprTool.xpm";
static  const char* methodBitmap = "MethodTool.xpm";
static  const char* wfcBitmap = "WaveFormCapture.xpm";  // 3-9-93 VG, R2.0 support for WFC
static  const char* mfBitmap = "UFlow.xpm";  // use for now until Jose create one. shelley.
static  const char* objmanBitmap = "objmanTool.xpm";  // 9-29-93 VG
static  const char* binBitmap = "BinTool.xpm";
static  const char* ltxBitmap = "ltx.bm";
static  const char* wctBitmap = "WaveformCell.xpm";  // 5-12-94 VG
static  const char* wmtBitmap = "WaferMapTool.xpm"; // 5-12-94 VG
static  const char* marginBitmap = "MarginTool.xpm"; // 9-12-95 VG
static  const char* pstateBitmap = "PinStateTool.xpm"; // 9-12-95 VG
static  const char* econtextBitmap = "exprContextTool.xpm"; // 9-27-95 VG
static  const char* memBitmap = "MemoryTool.xpm"; // 4-23-96  VG
static  const char* pd_bitmap = "PatternDebug.xpm"; // 5-28-03  VG
static  const char* gdtBitmap = "graphicalDebugTool.xpm"; // 117836 01-14-2008 AE 
static  const char* breakBitmap = "BreakTool.xpm";  // 154512 
static  const char* charBitmap = "CharTool.xpm"; // 155864

EV_Comm *st_comm = NULL;       // SPECTOOL
EV_Comm *lt_comm = NULL;       // LEVELSTOOL
EV_Comm *dt_comm = NULL;       // DEVICETOOL
EV_Comm *ft_comm = NULL;       // FLOWTOOL
EV_Comm *tt_comm = NULL;       // TESTTOOL
EV_Comm *ttd_comm = NULL;       // TESTTOOL in breakpoint dialog 10-29-92 VG
EV_Comm *ett_comm = NULL;      // ETESTTOOL
EV_Comm *ettd_comm = NULL;     // ETESTTOOL
EV_Comm *lw_comm = NULL;        // LOGICWAVEFORMTOOL
EV_Comm *pt_comm = NULL;       // PATTERNTOOL
EV_Comm *et_comm = NULL;       // ERRORTOOL
EV_Comm *tm_comm = NULL;        // TMTOOL
EV_Comm *tg_comm = NULL;       // TRIGGERTOOL
EV_Comm *pst_comm = NULL;      // PATTERNSEQUENCETOOL
EV_Comm *pv_comm = NULL;    // PLOTVIEWTOOL
EV_Comm *pd_comm = NULL;    // PLOTDATATOOL
EV_Comm *photot_comm = NULL;   // XPMTOOL
EV_Comm *axis_comm = NULL;   // AXISTOOL
EV_Comm *wfc_comm = NULL;   // WAVEFORMCAPTURE 2-5-92 VG
EV_Comm *expr_comm = NULL;     // EXPRESSIONTOOL
EV_Comm *method_comm = NULL;   // METHODTOOL
EV_Comm *wcap_comm = NULL;   // WAVEFORMCAPTURE 3-9-93 VG
EV_Comm *logt_comm = NULL;   // logtool 3-9-93 VG
EV_Comm *gdt_comm = NULL;    // GraphicalDebugTool -- 117836 01-14-2008 AE 
EV_Comm *objman_comm = NULL;   // objmantool palette 9-29-93 VG
EV_Comm *bin_comm = NULL;      // bintool palette 9-29-93 VG
EV_Comm *main_bin_comm = NULL;  // operatortool bintool 9-29-93 VG
EV_Comm *config_motif_comm = NULL;
EV_Comm *dataViewer_comm = NULL;  // dataViewer process
EV_Comm *wct_comm = NULL;       // wfcellTool 5-14-94 VG
EV_Comm *wmt_comm = NULL;       // wafermapTool 5-14-94 VG
EV_Comm *margin_comm = NULL;    // palette addidtion 9-15-95 VG
EV_Comm *margind_comm  = NULL;  // debug dialog addition 9-15-95 VG
EV_Comm *pinstate_comm = NULL;  // palette addidtion 9-15-95 VG
EV_Comm *econtext_comm = NULL;  // 9-27-95 VG
EV_Comm *memory_comm = NULL;  // 4-23-96 VG
EV_Comm *pdg_comm = NULL;  // 5-28-03 VG
EV_Comm *parent_comm = NULL;   // for communication with parent tool
//enVisionPcp *pcp = NULL;
EV_Comm_Container *commholder=NULL; // 88214 9/17/04 VG
Widget ActiveBrkpt = NULL;
extern Gcm *gcm;
UndoList SharedUndoList;


evm_toolbar *Toolbarx = NULL; // digital tool's toolbar
pm_cache *Tb_icons    = NULL; // tool bar icons...

// int ev_i_am_operator_tool = 1;  // I am, I said. ( Thanks, Neil ... )
int verbose_mode = 0;
void init_testhead_service(); // 8-13-98 VG
void kill_testhead_service(); // 8-13-98 VG
void tool_sig_handler (int sig, int code, sigcontext *scp, char *addr);
void exit_tool_really(int sig = 0);
void update_diag_loop_list();
void update_diag_loop_status(int loop_status);

DiagLoopSheet * diagLoopSheet = NULL;

// DN SPR126396
EditorSheet   *brkptEditorSheet = NULL;
ViewSheet     *brkptViewSheet = NULL;
fast_help     *fhelp = NULL;
LTXC::GUI::ToolManager *toolman = NULL; //154512

evm_noname *brkpt_holder  = NULL;
extern Widget brkpt_objects;

ProgramControl* get_program_control();
// Add tool bar types. 
enum {
    TB_STANDARD = 0,
    TB_DIGITAL_TOOL,
    TB_DATALOG,
    TB_SETUP
};

// Local tool bar status .
enum {
    TB_STANDARD_SHOW = 0, TB_STANDARD_HIDE
};

// Arbitrarily set the max number of toolbars.
#define MAX_TOOLBARS    2
#define SEPARATOR_WIDTH 15
#define TOGGLE_WIDTH    20
#define TEXT_0


// 126205 add unison breakpoints to breaktool
#define WIDGET_HEIGHT 30
#define UBREAK_WIDTH  200
#define opbreakpoint_width 13   // height / width of the pixmap icon for the break button
#define opbreakpoint_height 16
static unsigned char opbreakpoint_bits[] = { // pixmap icon for the break button
   0xf8, 0x03, 0xfc, 0x07, 0x06, 0x0e, 0x07, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c,
   0x07, 0x1e, 0x07, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c, 0x07, 0x1c,
   0x07, 0x1e, 0xfe, 0x0f, 0xfc, 0x07, 0xf8, 0x03};		  
Widget brkField = NULL;
static Widget brkbuttonForm = NULL, brkButton = NULL; // unison breakpoint assembly  
static Widget brkFinder = NULL; // unison breakpoint finder 

Pixmap brk_pixmap = None;  // must free this at end of program.
 // this function is called when the session state
// changes and gui elements must change. 
void update_session_state( EVX_SESSION_TYPE sessiontype );
void executeButton_callback(Widget, XtPointer, XtPointer call);

std::vector<LTXC::GUI::ToolManager::LaunchPoint> mylaunchpoints;
void ToolmanagerActions(); // 154512 if there are launchpoints, install them.



void exit_tool_really_func()
{
    exit_tool_really(0);
}

void delete_anon_object()
{
  SharedMemory::lock shmLock;
  TR_DEBUG0 ( OPERATOR_TOOL, BIT_3, 0, "delete_anon_object()");
  BaseSymbol *current_obj = brkpt_holder->get_object();
  if ( current_obj && current_obj->GetName() == NULL )
  {
      brkpt_holder->object_change_tool_own ( NULL );
      if ( current_obj->AmIRegistered() ) {
          current_obj->UnRegister (); // unregister object
      }
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(DisplayP);            // now flush that message out quickly

      current_obj->Destruct();
      current_obj = NULL;
      brkpt_holder->clear_object_reference();

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
      XFlush(DisplayP);            // now flush that message out quickly
   }
}


void establish_breakpoint_context ( char *new_name )
{
   
   SharedMemory::lock shmLock;
   TR_DEBUG1 ( OPERATOR_TOOL, BIT_8, 0, "establish_breakpoint_context(%s)", new_name );
   UTL_Breakpoint *brkpt = NULL;

   if ( brkpt = (UTL_Breakpoint *) TR_FindSymbol( new_name, EV_BREAKPOINT))
       brkpt_holder->object_change_tool_own ( (BaseSymbol *)brkpt );
   else // name dont exist
   {

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(DisplayP);            // now flush that message out quickly
      
      brkpt = new(BASE_SHMINFO) UTL_Breakpoint(new_name);      
      brkpt_holder->object_change_tool_own ( (BaseSymbol *)brkpt );
      
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                       // Note that we're sort of hacking this but, we want the flow tool
                                                       // to reread the subflow when this message is recieved
      XFlush(DisplayP);            // now flush that message out quickly
   }
}


void
load_breakpoint( BaseSymbol *basesymbol_ptr )
{
   SharedMemory::lock shmLock;
   TR_DEBUG1 ( OPERATOR_TOOL, BIT_2, 0, "breakTool ( 0x%X )", basesymbol_ptr );
   BaseSymbol *current_obj = brkpt_holder->get_object();
   if ( current_obj ) {
      if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
   }
   SharedUndoList.Clear();
   if ( basesymbol_ptr == NULL ) { // no context, clear everything
      current_obj = NULL;
      brkptEditorSheet->ExamineObject(NULL);
      XmTextFieldSetString( ActiveBrkpt, (char *)"" );
   }
   else { // new context
      char name[256];
      UTL_Breakpoint *brkpt = ( UTL_Breakpoint * )basesymbol_ptr;
      XmTextFieldSetString( ActiveBrkpt, (char *)(brkpt->GetName()));
      brkpt->Register();  // register object

      if (XtIsManaged(editorForm)) {
          XmTextFieldSetString( ActiveBrkpt,  (char*) (brkpt->GetName()? brkpt->GetName(): "") );

      }
      brkptEditorSheet->ExamineObject(brkpt);
  }

}


void output_message ( const char *file, int line, const char *message_string ) //5-30-97 VG
{
    TR_DEBUG3( OPERATOR_TOOL,BIT_1,0,"output_message( %s,%d, %s ",
               file?file:"NULL", line,  message_string? message_string:"NULL"  );
    if ( verbose_mode > 0 )
      fprintf ( stderr, "BreakTool [%s:%d]: %s\n", file, line,  message_string ? message_string: " " );
}

/*void pcp_visible ( int setting )
{
  if ( setting ) // make it so
    {
      XtManageChild ( pcpForm );
    }
  else // pcp hide
    {
      XtUnmanageChild ( pcpForm );
    }  
}
*/

void show_editor_sheet ( Widget, XtPointer, XtPointer )
{
  XtUnmanageChild(brkForm);
  XtUnmanageChild(viewForm);
  XtManageChild(editorForm);
  XtSetSensitive(breakpointsaveButton, false);
  XtSetSensitive(breakpointprintButton, false);
  XtSetSensitive(hideToolsButton, false);
  // Get Current Breakpoint is active, because we do allow insert breapoint to empty name object
  XtSetSensitive(currentButton1, true);
  XtSetSensitive(getCurrentButton, true);

  Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 5); 
  Toolbarx->enable_bar_entry ( TB_DIGITAL_TOOL, 6); 

  XtSetSensitive(applyButton, false);

  XtSetSensitive(newButton, true);
  XtSetSensitive(findButton, true);
  XtSetSensitive(renameButton, true);
  XtSetSensitive(cloneButton, false);
  XtSetSensitive(deleteButton, false);

  XtSetSensitive(undoButton, false);
  XtSetSensitive(redoButton, false);
  XtSetSensitive(cutButton, true);
  XtSetSensitive(copyButton, true);
  XtSetSensitive(pasteButton, true);
  if (brkptEditorSheet->NumRows() == 0)
      load_breakpoint(NULL);
  else 
      XtSetSensitive(applyButton, true);

}

void show_view_sheet ( Widget, XtPointer, XtPointer )
{
  XtUnmanageChild(brkForm);
  XtUnmanageChild(editorForm);
  XtManageChild(viewForm);
  XtSetSensitive(newButton, false);
  XtSetSensitive(findButton, false);
  XtSetSensitive(renameButton, false);
  XtSetSensitive(cloneButton, false);
  XtSetSensitive(deleteButton, false);
  XtSetSensitive(breakpointsaveButton, false);
  XtSetSensitive(breakpointprintButton, false);
  XtSetSensitive(undoButton, false);
  XtSetSensitive(redoButton, false);
  XtSetSensitive(cutButton, false);
  XtSetSensitive(copyButton, true);
  XtSetSensitive(pasteButton, false);
  XtSetSensitive(hideToolsButton, false);
  XtSetSensitive(getCurrentButton, false);
  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 5); 
  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 6); 
 
  UTL_BreakpointList bplist;
  UTL_BreakpointCore* bpcore = EV_CURTP->GetBreakpointCore(); 
  if (bpcore != NULL) {
      SharedMemory::lock shmLock;
      bplist = bpcore->GetList(UTL_BPL_All);
      brkptViewSheet->ExamineObject(bplist);
  }


}

void show_operations_sheet(Widget, XtPointer, XtPointer)
{
    XtUnmanageChild(editorForm);
    XtUnmanageChild(viewForm);
    XtManageChild(brkForm);
    XtSetSensitive(newButton, false);
    XtSetSensitive(findButton, false);
    XtSetSensitive(renameButton, false);
    XtSetSensitive(cloneButton, false);
    XtSetSensitive(deleteButton, false);
    XtSetSensitive(breakpointsaveButton, true);
    XtSetSensitive(breakpointprintButton, true);
    XtSetSensitive(undoButton, false);
    XtSetSensitive(redoButton, false);
    XtSetSensitive(cutButton, false);
    XtSetSensitive(copyButton, false);
    XtSetSensitive(pasteButton, false);
    XtSetSensitive(getCurrentButton, false);
    XtSetSensitive(hideToolsButton, true);
    Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 5); 
    Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 6); 
    if (EV_CURTP->getSessionType() != EVX_UNISON_SESSION_TYPE) {
        // Disable breakpoint editorsheet and viewsheet
        Toolbarx->disable_bar_entry (TB_DIGITAL_TOOL, 2);
        Toolbarx->disable_bar_entry (TB_DIGITAL_TOOL, 3);
        XtSetSensitive(editorButton, false);
        XtSetSensitive(currentButton, false);
    }
  
    if ( one_time_only == false )
    {
        if ( Toolbarx->state_toolbar(TB_DIGITAL_TOOL) < EvmTOOLBAR_MAX )
            Toolbarx->max_toolbar(TB_DIGITAL_TOOL);
        one_time_only = true;
    }
}






void iconify_tool()
{
   XIconifyWindow(DisplayP, WindowID, DefaultScreen(DisplayP ));
}

/****************************************************************************
 *    deiconify_tool() : This routine will map the tool to an icon.
 ***************************************************************************/

void deiconify_tool()
{
   XMapWindow ( DisplayP, WindowID );
}


void
setup_break_togglebutton()
{
 
   ProgramControl *pc = get_program_control();
   if(pc)
   {
 
      EVX_Filter type = pc->getBreak();
      switch (type) {
      case EVX_FilterOn :
          if (EV_CURTP->DiagBreakpointValid()) {
              XmToggleButtonSetState(diagBreakEnableToggleButton, True, False);
              XmToggleButtonSetState(diagBreakOnFailToggleButton, False, False);
          }
          else
              XtVaSetValues(breakMenu, XmNmenuHistory, breakonButton, NULL);
          break;
      case EVX_FilterFail :
          if (EV_CURTP->DiagBreakpointValid()) {
              XmToggleButtonSetState(diagBreakEnableToggleButton, True, False);
              XmToggleButtonSetState(diagBreakOnFailToggleButton, True, False);
          }
          else
              XtVaSetValues(breakMenu, XmNmenuHistory, breakfailButton, NULL);
          break;
      case EVX_FilterTrigger :
          XtVaSetValues(breakMenu, XmNmenuHistory, breaktriggerButton, NULL);
          break;
      case EVX_FilterOff :
          if (EV_CURTP->DiagBreakpointValid()) {
               XmToggleButtonSetState(diagBreakEnableToggleButton, False, False);
               XmToggleButtonSetState(diagBreakOnFailToggleButton, False, False);
          }
          else
              XtVaSetValues(breakMenu, XmNmenuHistory, breakoffButton, NULL);
          break;
      }
   } 
}

extern void  enable_diag_loop_form(Boolean enableIt);

void enVisionInitialization ( const char *, Widget shell )
{
  char *option = NULL;
  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"ot: Enter enVisionInitialization()");
 // DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
  //WindowID = XtWindow (shell);
  
  LTXC::GUI::ToolManager *toolman = LTXC::GUI::ToolManager::GetInstance(); // 154512 code from testtool
  if (toolman)
    {
      // we must tell the tool manager to read the config.xml files 
      // this can only occur AFTER the tester/simulator has started
      // since it expects to find its ui.log file in the tester 
      // directory
      toolman->LoadConfigFiles();
      
      /// Obtain all launch points for a parent tool:
	try
	  {
	    // the name passed in is case sensitive. 
	    mylaunchpoints = toolman->GetLaunchPoints("breaktool");
	  }
	catch (std::exception& ex)
	  {
	    // this is only worth knowing about if the user was expecting a launch point.
	    // most users won't be.
	    if (ex.what())
	      {
		// lets NOT tell them, why is this an exception? this is NOT an error condition. VG
		//	fprintf(stderr, "breakTool: %s\n", ex.what());
	      }
	  }
    }
  
  
  {
    SharedMemory::lock shmLock;
    EV_CURTP->Register();
  }
  
   // set a global flag to indicate what kind of session is running
   envisionSessionType = EV_CURTP->getSessionType();
  if ( tr_sp != NULL )
    {
      SharedMemory::lock shmLock;
      tr_sp->OperatorToolWinID = WindowID; // added 10-25-90 VG for EVO_Icon support
    }

  // set up the icon BreakTool icon
  EV_SetToolXpmIcon( shell, "BreakTool.xpm");

  reparent_evo_icons();
  do_bitmaps();
  ToolmanagerActions(); // 154512 if there are launchpoints, install them.
  setup_break_togglebutton();

  XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
		      (XtEventHandler)client_message_handler,  NULL  );   // event handling function   
  
  create_children(WindowID);

  //pcp_visible ( XmToggleButtonGetState(pcpShowButton) );

  init_testhead_service(); // 8-13-98 VG
  
  brkptEditorSheet = new EditorSheet();
  XtVaSetValues (editorSheet,
                   spreadsheetNinterface, brkptEditorSheet,
                   spreadsheetNvScrollBar, evScrollBar1,
                   spreadsheetNhScrollBar, ehScrollBar1,
                   NULL);

  brkptViewSheet = new ViewSheet();
  XtVaSetValues (viewSheet,
                 spreadsheetNinterface, brkptViewSheet,
                 spreadsheetNvScrollBar, vvScrollBar2,
                 spreadsheetNhScrollBar, vhScrollBar2,
                 NULL);

  SharedUndoList.RegisterUndoMenuItem(undoButton);
  SharedUndoList.RegisterRedoMenuItem(redoButton);

  diagLoopSheet = new DiagLoopSheet();

  XtVaSetValues ( diagLoopSS,
        		  spreadsheetNinterface, diagLoopSheet,
        		  spreadsheetNvScrollBar, diagLoopScrollBar, 
        		  NULL );
  Dimension width = 0;
  // determine the size of the sheet. That will be our initial column size
  // if this is too big or we have more than one column, then we'll update it
  // later when we know more. Of course, this measurement is in pixels.
  XtVaGetValues( diagLoopSS, XmNwidth, &width, NULL );
  diagLoopSheet->AdjustColumns((int)width - ON_OFF_WIDTH - SCROLL_WIDTH);        
  diagLoopSheet->UpdateListSize();


  // add a handler to keep the width of the spreadsheet in sync. with the
  // width of the controlling window
  XtAddEventHandler ( diagLoopSS, StructureNotifyMask, False, 
		      (XtEventHandler)structure_handler, (XtPointer)diagLoopSheet ); 
  
  // we don't allow the user to resize the columns for the browser
  diagLoopSheet->DisableResizeDragging( True, True );

  int diagControlHeight = 0;
  int breakpointScrolledWindowOffset = 0;

  XtVaGetValues(breakpointScrolledWindow, XmNbottomOffset, &breakpointScrolledWindowOffset, NULL);
  XtVaGetValues(diagControlFrame, XmNheight, &diagControlHeight, NULL);

  // 01/19/2006 105757
  // check if the tool is in diagnostic loop mode and if so,  
  // SharedMemory::lock shmLock; per Mark it's safe to make this
  // call w/o a semaphore
  if (EV_CURTP->DiagBreakpointValid())
  {
      // turn off the unavailable menus and the brkButtonColumn 
      XtUnmanageChild (brkButtonColumn);
       // Disable breakpoint editorsheet and viewsheet per Mylene's request
      Toolbarx->disable_bar_entry (TB_DIGITAL_TOOL, 2);
      Toolbarx->disable_bar_entry (TB_DIGITAL_TOOL, 3);
      XtSetSensitive(editorButton, false);
      XtSetSensitive(currentButton, false);

      XmToggleButtonSetState(hideToolsButton, True, False);
      XtSetSensitive(hideToolsButton, False);
      XtUnmanageChild(breakMenu);
      XtManageChild(diagControlFrame);
      XtManageChild(diagResetButton); 
      XtSetSensitive(brkGraphicaldebugButton, False);
      XtSetSensitive(brkMarginButton, False);
      XtSetSensitive(brkPlotdataButton, False);
      XtSetSensitive(brkTestButton, False);
      XtSetSensitive(brkWaveformButton, False);

      // Update toggle button
      UDS::UTL_UDSGlobalOptions *pGlobal = EV_CURTP->GetUDSGlobalOptions();
      if (pGlobal) {
          if (pGlobal->GetBreakEnable() == true) {
              XmToggleButtonSetState(diagBreakEnableToggleButton, True, False);
              bool breakOnFail = pGlobal->GetBreakOnFail();
              XmToggleButtonSetState(diagBreakOnFailToggleButton, breakOnFail, False);
              const char *testID = pGlobal->GetBreakOnTestID();
              if (testID && *testID != '\0') {
                  XmToggleButtonSetState(diagBreakOnTestIDToggleButton, True, False);
                  XmTextSetString( diagBreakOnTestIDText, (char *)testID );
              }
              double percent = pGlobal->GetBreakOnPercentLimits();
              if (percent > 0.0)
              {
                  char temp[20];
                  sprintf(temp, "%4.2f", percent);
                  XmToggleButtonSetState(diagBreakOnPercentLimitToggleButton, True, False);
                  XmTextSetString( diagBreakOnPercentLimitText, temp );
              }
          } else {
              XtSetSensitive( diagBreakOnFailToggleButton, False );
              XtSetSensitive( diagBreakOnTestIDToggleButton, False );
              XtSetSensitive( diagBreakOnPercentLimitToggleButton, False );
              XtSetSensitive( diagBreakOnTestIDText, False );
              XtSetSensitive( diagBreakOnPercentLimitText, False );
          }
      }
      // turn on the diagnostic loop form
      if ( EV_CURTP->GetState() == EV_TP_BREAK )
      {
          update_diag_loop_list();
          update_diag_loop_status(tr_sp->diag_loop_status);
      }
      else
      {
          enable_diag_loop_form(False);
      }
      XtManageChild (diagLoopForm);
  } else {
      XtUnmanageChild(diagControlFrame);
      XtUnmanageChild(diagResetButton);
      XtVaSetValues(breakpointScrolledWindow, XmNbottomOffset, breakpointScrolledWindowOffset - diagControlHeight, NULL);
  }

  XtSetSensitive(newButton, false);
  XtSetSensitive(findButton, false);
  XtSetSensitive(renameButton, false);
  XtSetSensitive(cloneButton, false);
  XtSetSensitive(deleteButton, false);
  XtSetSensitive(breakpointsaveButton, true);
  XtSetSensitive(breakpointprintButton, true);
  XtSetSensitive(undoButton, false);
  XtSetSensitive(redoButton, false);
  XtSetSensitive(cutButton, false);
  XtSetSensitive(copyButton, false);
  XtSetSensitive(pasteButton, false);
  XtSetSensitive(hideToolsButton, true);
  XtSetSensitive(getCurrentButton, false);
  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 5); 
  Toolbarx->disable_bar_entry ( TB_DIGITAL_TOOL, 6); 
  if (EV_CURTP->getSessionType() != EVX_UNISON_SESSION_TYPE) {
       // Disable breakpoint editorsheet and viewsheet
       Toolbarx->disable_bar_entry (TB_DIGITAL_TOOL, 2);
       Toolbarx->disable_bar_entry (TB_DIGITAL_TOOL, 3);
       XtSetSensitive(editorButton, false);
       XtSetSensitive(currentButton, false);
   }

  brkpt_holder = new evm_noname(breakWindow);
  brkpt_holder->set_tool_exit_function( exit_tool_really_func );
  brkpt_holder->set_tool_load_function( load_breakpoint ); 
  brkpt_holder->set_tool_delo_function( delete_anon_object ); 
 
  Toolbarx->max_toolbar (TB_DIGITAL_TOOL);

 

  update_session_state( envisionSessionType ); // reconfigure tool for current session type 126205

  XtUnmanageChild (breakpointScrolledWindow); // for linux 102899
  XtManageChild(breakpointScrolledWindow);   

  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"ot: End enVisionInitialization()");
  output_message (__FILE__,__LINE__, "Ready." );
}

int cmdInit(int argc, char **argv)
{
  int ii = 0;
  int tpa_num = 0;
  int tpa_bit = 0;
  boolean tpa_server_err = ev_False;
  int arg_count = 0;
  
  if (argc > 1)
    { 
      for (arg_count = 1; arg_count < argc; arg_count++) 
	{
	  if (strcmp (argv[arg_count], "-verbose") == 0) 
	    {
	      verbose_mode = 1;
	      output_message (__FILE__,__LINE__, "Verbose mode on." );
	    }
	  if  (strcmp (argv[arg_count], "-shmptr" ) == 0 ) // add parent comm collection 10-29-04 VG
	    {
	      arg_count++;
	      TR_DEBUG1 ( OPERATOR_TOOL, BIT_0, 0, "breakTool option -shmptr : EV_Comm = %s", argv[arg_count]);
	      EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
	      parent_comm = ss.dref();
	      TR_DEBUG1 ( OPERATOR_TOOL, BIT_0, 0, "breakTool -shmptr, parent_comm = 0x%X", parent_comm );
	    }
	}
      
    }
  
  // Register the cleanup routine to tr_error_handler, so that in the FATAL
  // condition, tr_error_handler will call this cleanup routine.
  ev_set_cleanup((void *)tool_sig_handler );
  
  /***********************************************************************
   *                Prepare variables for display                       //
   ***********************************************************************/
  
  /// EV_ASSERT0 ( EV_CURTP != NULL,"The test program holder is not present. This is bad.");
  /// if it aint here, you won't get here ... 86643 
  /***********************************************************************
   *                        End                                          *
   ***********************************************************************/
  output_message ( __FILE__ ,__LINE__, "init done" ); //5-30-97 VG
  return(1);
  
}

//-h-  void launch_point_callback(Widget wid, XtPointer client, XtPointer call)
//154512 Gets called when the user selects a 3rd party menu, button
void launch_point_callback(Widget wid, XtPointer client, XtPointer )
{
  TR_DEBUG2( OPERATOR_TOOL,BIT_12,0,"launch_point_callback(%X, %d)", wid, (int) client );
  std::intptr_t which_lp = reinterpret_cast<std::intptr_t>(client); // get the lp index to use
  if (which_lp >= 0 && which_lp < mylaunchpoints.size())
    {
      LTXC::GUI::ToolManager::LaunchPoint lp = mylaunchpoints[which_lp];
      TR_DEBUG3( OPERATOR_TOOL,BIT_12,0,"launch_point_callback() [%d] menuItem = %s and command = %s", which_lp, lp.GetMenuItem().c_str(), lp.GetCommand().c_str());
      std::string result = lp.LaunchTool();
      if (!result.empty())
	{
	  // nice API, where should we send it? the breaktool does not have a statusbar
	  printf( "breaktool: launch_point_callback() %s", result.c_str());
	  TR_DEBUG1( OPERATOR_TOOL,BIT_12,0,"breaktool: launch_point_callback() %s", result.c_str() );
	}
    }
}


// if a launch point is found, the tool will be installed into the menubar tools
// menu, and be allocated a big icon in the main panel. There is only room for 
// 3 launchpoints, after that, the breaktool will start spewing messages to that 
// effect, and not comply with the launchpoint request.
//    <menu_item>MenuName</menu_item>  name that will appear in the Tools menu
//    <tool_name></tool_name>          is unused for breaktool
//    <object_type></object_type>      is unused for breaktool
//    <command> ... </command>         is what the config.xml defines what it is.
#define MAX_LP 4
void ToolmanagerActions() // 154512 if there are launchpoints, install them.
{

 for (int ii = 0; ii < mylaunchpoints.size(); ii++ )
   {
     LTXC::GUI::ToolManager::LaunchPoint lp = mylaunchpoints[ii];  
     std::string menu_item = lp.GetMenuItem();
     switch ( ii )
       {
       case 0:  {
	 change_motif_label(brkCustomButton1, menu_item.c_str() ); // rename tools menu custom item 1 
	 XtManageChild (brkCustomButton1); // manage tools menu custom item 1 
	 XtManageChild (breakpointCustomButton1 ); // manage panel custom item 1 
       } break;
       case 1:  {
	 change_motif_label(brkCustomButton2, menu_item.c_str() ); // rename tools menu custom item 2
	 XtManageChild (brkCustomButton2); // manage tools menu custom item 2
	 XtManageChild (breakpointCustomButton2 ); // manage panel custom item 2 
       } break;
       case 2:  {
	 change_motif_label(brkCustomButton3, menu_item.c_str() ); // rename tools menu custom item 3
	 XtManageChild (brkCustomButton3); // manage tools menu custom item 3
	 XtManageChild (breakpointCustomButton3 ); // manage panel custom item 3 
       } break;
       default: 
	 printf( "BreakTool: launchpoint %s can not be set, there are only 3 places available\n", menu_item.c_str());
	 break;
       }
   }
}


void do_bitmaps()
{
  set_pixmap_button(breakpointwaveformcaptureButton, wfcBitmap, "WaveFormCapture");
  set_pixmap_button(breakpointwaveformtoolButton, pd_bitmap, "patternDebugTool"); // 5-28-03 VG
  set_pixmap_button(breakpointplotdatatoolButton, pdBitmap, "PlotDataTool");
  set_pixmap_button(breakpointmargintoolButton, marginBitmap, "marginTool");
  set_pixmap_button(breakpointtesttoolButton, etestBitmap, "TestTool");
  set_pixmap_button(breakpointmicroflowtoolButton, mfBitmap, "MicroFlowTool");
  set_pixmap_button(breakpointgraphicaldebugtoolButton, gdtBitmap, "GraphicalDebugTool");

  set_pixmap_button(breakpointCustomButton1, charBitmap, "CustomTool1"); // 154512
  set_pixmap_button(breakpointCustomButton2, charBitmap, "CustomTool2"); // these should be hidden until needed from toolmanager
  set_pixmap_button(breakpointCustomButton3, charBitmap, "CustomTool3");
}

void
create_children(Window wid)
{
  SharedMemory::lock shmLock;
  commholder = EV_CURTP->GetCommContainer(); // 88214 9/17/04 VG
  if (commholder)
    {
      econtext_comm = commholder->alloc_comm (parent_comm, wid, EVC_expr_context );
      margin_comm = commholder->alloc_comm (parent_comm, wid, EVC_margin );
      margind_comm = commholder->alloc_comm (parent_comm, wid, EVC_margin );
      pinstate_comm = commholder->alloc_comm (parent_comm, wid, EVC_pinstate );
      st_comm = commholder->alloc_comm (parent_comm, wid,EVC_spec); // changed to enum instead of name, 10-19-94 VG
      lt_comm = commholder->alloc_comm (parent_comm, wid,EVC_levels);
      pt_comm = commholder->alloc_comm (parent_comm, wid,EVC_pattern);
      dt_comm = commholder->alloc_comm (parent_comm, wid,EVC_device);
      lw_comm = commholder->alloc_comm (parent_comm, wid,EVC_waveform);
      tt_comm =  commholder->alloc_comm(parent_comm, wid, EVC_ide );
      ttd_comm = commholder->alloc_comm (parent_comm, wid, EVC_ide );
      ett_comm = commholder->alloc_comm (parent_comm, wid,EVC_etest);
      ettd_comm = commholder->alloc_comm (parent_comm, wid,EVC_etest);
      ft_comm = commholder->alloc_comm (parent_comm, wid,EVC_flow);
      //   et_comm = commholder->alloc_comm (parent_comm, wid,EVC_error);
      tm_comm = commholder->alloc_comm (parent_comm, wid,EVC_method);
      tg_comm = commholder->alloc_comm (parent_comm, wid,EVC_trigger);
      pst_comm = commholder->alloc_comm (parent_comm, wid,EVC_pseq);
      pv_comm = commholder->alloc_comm (parent_comm, wid,EVC_plot_view2d);
      pd_comm = commholder->alloc_comm (parent_comm, wid,EVC_plot_data);
      axis_comm = commholder->alloc_comm (parent_comm, wid,EVC_axis);
      wfc_comm = commholder->alloc_comm(parent_comm, wid,EVC_wf_capture);  // as per MED request 4-16-94, 4-30-94 VG
      expr_comm = commholder->alloc_comm (parent_comm, wid,EVC_expr);
      method_comm = commholder->alloc_comm (parent_comm, wid,EVC_method);
      wcap_comm = commholder->alloc_comm (parent_comm, wid,EVC_wf_capture);  // as per MED request 4-16-94, 4-30-94 VG
      logt_comm = commholder->alloc_comm(parent_comm, wid,EVC_log);
      gdt_comm = commholder->alloc_comm(parent_comm,  wid,EVC_gdt); // 117836 01-14-2008 AE 
      config_motif_comm = commholder->alloc_comm (parent_comm, wid,EVC_config);
      // objman_comm = commholder->alloc_comm (wid,EVC_objectmanager);
      bin_comm = commholder->alloc_comm (parent_comm, wid,EVC_bin);
      main_bin_comm = commholder->alloc_comm (parent_comm, wid,EVC_bin);
      wct_comm = commholder->alloc_comm (parent_comm, wid,EVC_wfcell);
      wmt_comm = commholder->alloc_comm (parent_comm, wid,EVC_wafer);
      pdg_comm = commholder->alloc_comm (parent_comm, wid,EVC_pattern_debug); 
    }
}


void destroy_tool(Widget, XtPointer, XtPointer  )
{
   tool_cleanup();
}

void exit_tool( Widget, int FOR_DEBUG( tool_request ) )
{
  output_message (__FILE__,__LINE__, "Exit." );
  TR_DEBUG1( TOOL_CLASS, BIT_1, 0, "exit_tool( %d )", tool_request );
  tool_cleanup(); 
 
}

/****************************************************************************
 *    setup_ltx_logo_bitmap() : Convert the LTX logo in bx with white
 *                              background and black foreground to the
 *                              interface foreground and background.
 ***************************************************************************/

void
set_pixmap_button( Widget w, const char *bitmapfile, const char *button_label )
{
  
  Pixel bg = 0, fg = 0, parent_bg = 0, yellow_bg = 0;
  char ltx_bm_file[132];   memset( ltx_bm_file, 0, sizeof( ltx_bm_file ));
  Arg wargs[20];           memset( wargs, 0, sizeof( wargs ));
  int argcnt=0;
  Pixmap ltx_bm_pixmap = 0;
  XmString xmstr = NULL;
  
  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"ot: Enter set_pixmap_button()");
  if ( bitmapfile == NULL ) // special conditions ? 4-23-96 VG
    {                         // make a whole bunch of nothing.
      xmstr = XmStringCreateLtoR( (char*)"", XmSTRING_DEFAULT_CHARSET);
      XtVaSetValues(w, XmNlabelString, xmstr, XmNlabelType, XmSTRING, NULL );
      XmStringFree( xmstr );
      return;   
    }
  
  if (tr_find_file ( getenv("BITMAP_PATH"), bitmapfile ) == NULL) {
    XtVaSetValues ( w, XmNbackgroundPixmap, XmUNSPECIFIED_PIXMAP, NULL );
    XtVaSetValues( w, XmNlabelType, XmSTRING, NULL );
    xmstr = XmStringCreateLtoR((char*)button_label, XmSTRING_DEFAULT_CHARSET);
    XtVaSetValues(w, XmNlabelString, xmstr, NULL);
    XmStringFree( xmstr );
  }
  else {
    sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), bitmapfile )));
    XtVaGetValues ( w, XmNbackground, &bg, XmNforeground, &fg, NULL );
    ltx_bm_pixmap = XmGetPixmap ( XtScreen(w), ltx_bm_file, fg, bg );
    XtSetArg(wargs[argcnt], XmNlabelPixmap, ltx_bm_pixmap); argcnt++;
    XtSetValues ( w, wargs, argcnt );
  }
  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"ot: End set_pixmap_button()");
}

void set_message_text ( Widget, const char* string ) // 8-4-93 VG
{
  output_message ( __FILE__, __LINE__, string ); //5-30-97 VG
}

void reset_tool_cursor()
{
}

void set_watch_cursor()
{
  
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

 // fprintf(stderr, "exit_tool_really breakTool %d and %d\n", 
 //               (int)DisplayP, (int)WindowID);

  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"ot: Enter exit_tool_really()");

  LTXC::GUI::ToolManager *toolman = LTXC::GUI::ToolManager::GetInstance();
  if (toolman)
  {
	toolman->TerminateToolInstances();
  }

  kill_testhead_service(); // 8-13-98 VG
  static int exit_tool_sema = 0;
  
  if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
    exit_tool_sema = 1;
    if (swtest != NULL) // 104427 10-26-2005 MEM
    {
        delete swtest;
        swtest = NULL;
    }

    if (breakWindow) {// 08-26-2004 91722 MEM
        // stop listening client message event handling function
        // we cannot accept incoming messages when we are shutting down.
        XtRemoveEventHandler ( XtParent(breakWindow), NoEventMask, TRUE,  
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
          EV_CURTP->UnRegister(); // 8-13-98 VG
         
          if ( parent_comm ) 
	    parent_comm->set_child_pid(0); // stopping this instance of the tool
 	  
	  commholder = EV_CURTP->GetCommContainer(); // 88214 9/17/04 VG
	  if ( commholder )
	    {
	      commholder->dealloc_comm (st_comm );
	      commholder->dealloc_comm (lt_comm);
	      commholder->dealloc_comm (dt_comm );
	      commholder->dealloc_comm (ft_comm );
	      commholder->dealloc_comm (tt_comm );
	      commholder->dealloc_comm (ttd_comm );
	      commholder->dealloc_comm (ett_comm );
	      commholder->dealloc_comm (ettd_comm );
	      commholder->dealloc_comm (lw_comm );
	      commholder->dealloc_comm (pt_comm );
	      commholder->dealloc_comm (et_comm );
	      commholder->dealloc_comm (tm_comm );
	      commholder->dealloc_comm (tg_comm );
	      commholder->dealloc_comm (pst_comm );
	      commholder->dealloc_comm (pv_comm );
	      commholder->dealloc_comm (pd_comm );
	      commholder->dealloc_comm (axis_comm );
	      commholder->dealloc_comm (wfc_comm );
	      commholder->dealloc_comm (expr_comm );
	      commholder->dealloc_comm (method_comm );
	      commholder->dealloc_comm (wcap_comm );
	      commholder->dealloc_comm (logt_comm );
	      commholder->dealloc_comm (gdt_comm ); // 117836 01-14-2008 AE 
	      commholder->dealloc_comm (objman_comm );
	      commholder->dealloc_comm (bin_comm );
	      commholder->dealloc_comm (main_bin_comm );
	      commholder->dealloc_comm (config_motif_comm );
	      commholder->dealloc_comm (wct_comm );
	      commholder->dealloc_comm (wmt_comm );
	      commholder->dealloc_comm (margin_comm );
	      commholder->dealloc_comm (margind_comm );
	      commholder->dealloc_comm (pinstate_comm );
	      commholder->dealloc_comm (econtext_comm );
	      commholder->dealloc_comm (pdg_comm );
	      commholder->dealloc_comm (parent_comm );
	      st_comm = NULL;
	      lt_comm= NULL;
	      dt_comm = NULL;
	      ft_comm = NULL;
	      tt_comm = NULL;
	      ttd_comm = NULL;
	      ett_comm = NULL;
	      ettd_comm = NULL;
	      lw_comm = NULL;
	      pt_comm = NULL;
	      et_comm = NULL;
	      tm_comm = NULL;
	      tg_comm = NULL;
	      pst_comm = NULL;
	      pv_comm = NULL;
	      pd_comm = NULL;
	      axis_comm = NULL;
	      wfc_comm = NULL;
	      expr_comm = NULL;
	      method_comm = NULL;
	      wcap_comm = NULL;
	      logt_comm = NULL;
	      gdt_comm = NULL; // 117836 01-14-2008 AE 
	      objman_comm = NULL;
	      bin_comm = NULL;
	      main_bin_comm = NULL;
	      config_motif_comm = NULL;
	      wct_comm = NULL;
	      wmt_comm = NULL;
	      margin_comm = NULL;
	      margind_comm = NULL;
	      pinstate_comm = NULL;
	      econtext_comm = NULL;
	      pdg_comm = NULL;
	      parent_comm = NULL; 
	    }
        if (diagLoopSheet)
        {
          delete diagLoopSheet;
          diagLoopSheet = NULL;
        }
        if (Toolbarx) {
          delete Toolbarx;
          Toolbarx = NULL;
        }
        SharedUndoList.UnRegisterAll();
      }
      if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
      tmp_display = NULL;// 08-26-2004 91722 MEM
      if (DisplayP) XCloseDisplay(DisplayP);  // close the display in case we reenter it.
      DisplayP = NULL;
      tr_cleanup();
  }
  exit(0);  
}

void tool_cleanup()  // put things here that need to be de-alloced when the
{                    // program is terminated by any means.
  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"Enter tool_cleanup()");
  exit_tool_really(); 
  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"End tool_cleanup()");
}


const char * DIAG_LOOP_HEADINGS[] =
{
    "Name", "Execute", NULL
};


const char *EDITOR_SHEET_HEADINGS[] =
{
    "", "Breakpoint Object", NULL
};

const char *VIEW_SHEET_HEADINGS[] =
{
    "", "Breakpoint Name", NULL
};

#define TOGGLE_WIDTH 20     
#define TEXT_WIDTH   600

int editorSheetWidths[] = {
//    TOGGLE_WIDTH, // ENABLE 
    TEXT_WIDTH    // BREAKPOINT
};

int viewSheetWidths[] = {
//    TOGGLE_WIDTH, 
    TEXT_WIDTH
};


// 105757 MEM 01/22/2006    
// DiagLoopSheet is derived from SpreadSheetInterface and
// implements the spreadsheet containing the list of diag
// loops available in the current breakpoint.
DiagLoopSheet::DiagLoopSheet()
{
    SetUndoList(&SharedUndoList);
    // one row and two columns
    SetDimensions(1,2);
    SetRowHeading( SH_NO_HEADING );
    
    //SetColMinWidth( (int)width, False );
    ScrollHorizontally(0);
    SetColHeadings(DIAG_LOOP_HEADINGS);
}

void DiagLoopSheet::UpdateListSize()
{
    // SharedMemory::lock shmLock; per mark, don't get the semaphore
    // for these calls
    int num_list = EV_CURTP->GetNumDiagLoops();
    if (NRows() < num_list)
    {
        InsertRows(num_list - NRows(), 0, FALSE,0, NULL);
    }
    else if (NRows() > num_list)
    {
        // be sure to leave at least 1 row
        int nDelete = NRows() - num_list;
        nDelete = NRows() - nDelete >= 0 ? nDelete: 0;//NRows()-1;
        DeleteRows(nDelete, 0, FALSE,0, NULL);
    }
}

Boolean DiagLoopSheet::StoreCellText(int row, int col, const char * text,
                                      Boolean , SHUndoEvent*)
{
    if (col == 1 && text && *text)
    {
        // tr_sp->diag_loop_status = 0 if nothing is running. Otherwise,
        // it is +1 the number of the loop index so, we normalize it
        int current_loop_index = tr_sp->diag_loop_status-1;//GetSelectedLoop();
        if (strcmp(text, "on") == 0)
        {
            // in this case, we want to run the loop index row
            // StartDiagLoop will first stop any currently running 
            // loop
            EV_CURTP->StartDiagLoop(row);
            // update our spreadsheet to correspond
            RedrawAll();
        }
        else if (strcmp(text, "off") == 0 && current_loop_index == row)
        {
            // in this case, we want to turn off the loop index row if
            // it is the currently running loop index
            EV_CURTP->StopDiagLoop();
            // update our spreadsheet to correspond
            RedrawAll();
        }
        // update the status text
        update_diag_loop_status(tr_sp->diag_loop_status);
    }
    return True;
}

// gets the string for the target cell. Caller must delete [] returned
// string.
char *DiagLoopSheet::FetchCellText( int row, int col, Boolean, Boolean)
{
    const char * text = NULL;
    if (col == 0)
    {
     //   SharedMemory::lock shmLock; // ok not to have semaphore
        int num_list = EV_CURTP->GetNumDiagLoops();

        if (row < num_list)
        {
            text = EV_CURTP->GetDiagLoopName(row);
        } // else it's blank
    }
    else
    {
        //   SharedMemory::lock shmLock; // ok not to have semaphore
        if (tr_sp->diag_loop_status - 1 == row)
        {
            text = "on";
        }
        else 
        {
            text = "off";
        }
    }
    return SHStrDup(text);
}

// make all of column 0 the adjustable size of whatever is left
// in the widget
// make all of column 1 the pre-defined size
void DiagLoopSheet::AdjustColumns(int LoopWidth)
{
    int minWidths[2];

    minWidths[0] = LoopWidth;    
    minWidths[1] = ON_OFF_WIDTH;

    if (LoopWidth <= 0)
    {
        return;
    }
    // resize the columns, but don't override the user
    SetColMinWidths(minWidths, True, 0, INT_MAX, False, False);
}

// cells in column 0 are plain uneditable text. 
// cells in column 1 are toggles
void DiagLoopSheet::FetchCellStyle( int row, int col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style
    if (row >= 0 && col == 1)
    {
        style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
    }
    else
    {
        style->setFlags (SH_NO_TEXT_EDIT);  
    }
}

/* View Page */

ViewSheet::ViewSheet() : m_brkptList(), m_menu_control(NULL)
{
    SetUndoList(&SharedUndoList);
    // one row and one columns
    SetDimensions(1,1);
    SetRowHeading( SH_NO_HEADING );
    
    ScrollHorizontally(0);
    SetColMinWidths(viewSheetWidths, True, 0, INT_MAX, False, False);


}


ViewSheet::~ViewSheet()
{
    if (m_menu_control) {
        delete m_menu_control;
        m_menu_control = NULL;
    }
}



bool compareLessthan( const UTL_BreakpointListEntry &a, const  UTL_BreakpointListEntry &b)
{
    return (a.GetFullName() < b.GetFullName());
}



void ViewSheet::ExamineObject(const UTL_BreakpointList &object)
{
  if(m_menu_control == NULL) // create our mouse pop-up menu
  {
      m_menu_control = createSheetMenu();
  }


  m_brkptList = object; 
  m_brkptList.sort(compareLessthan);
  resync_size();  
  RedrawAll();

}


void ViewSheet::resync_size()
{ 
  // take flatten into account, please.
  int obj_rows = NumRows() + 1; // extra blank row 
  
  int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
  
  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so             
  // add more rows to the spreadsheet
  if (obj_rows > ss_rows) {
      InsertRows(obj_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so             
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > obj_rows) {
      int nDelete = ss_rows - obj_rows;
      nDelete = (nDelete >= 0) ? nDelete : 0;
      DeleteRows(nDelete, 0, False ); // remove them from the beginning
  }
}

int ViewSheet::NumRows()
{
  int row = m_brkptList.size();
  return row;
}

void ViewSheet::FetchCellStyle( int row, int col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style
    style->setFlags (SH_NO_TEXT_EDIT|SH_READ_ONLY);  
}



// gets the string for the target cell. Caller must delete [] returned
// string.
char *ViewSheet::FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp)
{   
     if ( m_brkptList.size() == 0 ) return SHStrDup( "" );
     SharedMemory::lock shmLock;                                 

     if ( row >= 0 && row < NumRows() )
     {
         int count = 0;
         for( UTL_BreakpointList::const_iterator iter = m_brkptList.begin(); iter != m_brkptList.end(); iter++ ) 
         {
             if (count == row) {
                 return (SHStrDup(iter->GetFullName().c_str()));
             }
             count++;
         }
	 }
     return SHStrDup( "" );
}


evm_multimenu *ViewSheet::createSheetMenu()
{
  evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 2 );
  menu_control->set_info_pointer ( (XtPointer)this );
  menu_control->add_menu( 0, "Breakpoints", (XtCallbackProc) ViewSheet::do_menu1 );
  
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Copy");  //  Copy
 
  return menu_control;
}



void ViewSheet::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{

    EditorSheet *page = (EditorSheet *) evm_get_info_pointer(wid);
    if ( page == NULL ) return;
    std::intptr_t item_no  = reinterpret_cast<std::intptr_t>(client_data);
    switch ( item_no )
    {
        case 0 : // copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void ViewSheet::PostBGMenu(int row, int col, XEvent *event )
{
  if( m_menu_control )
	  m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event );
  else 
      XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}



/* Editor Sheet */
EditorSheet::EditorSheet() : m_BrkptObject(NULL), m_menu_control(NULL), m_totalRowCut(0), m_rowUndo(0)
{
    SetUndoList(&SharedUndoList);
    EnableMultiRowPaste(1);
    // one row and one columns
    SetDimensions(1,1);
    SetRowHeading( SH_NO_HEADING );
    
    ScrollHorizontally(0);
    SetColMinWidths(editorSheetWidths, True, 0, INT_MAX, False, False);


}


EditorSheet::~EditorSheet()
{
    if (m_menu_control) {
        delete m_menu_control;
        m_menu_control = NULL;
    }
    if (m_BrkptObject) {
        m_BrkptObject = NULL;
    }
}


void EditorSheet::ExamineObject(UTL_Breakpoint *object)
{
  if(m_menu_control == NULL) // create our mouse pop-up menu
  {
      m_menu_control = createSheetMenu();
  }
  m_BrkptObject = object;
  EnableMultiRowPaste(1);
  resync_size();  
  RedrawAll();

}
// gets the string for the target cell. Caller must delete [] returned
// string.
char *EditorSheet::FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp)
{
    const UTL_Breakpoint *brkptObj = getConstBreakpointObject();
    const char *str = NULL;
    if ( brkptObj == NULL ) return SHStrDup( "" );
    SharedMemory::lock shmLock;

    if ( row >= 0 && row < NumRows() )
    {
        str = brkptObj->GetBPName(row);
        return (SHStrDup(str) );
    }
    return SHStrDup( "" );
}



void EditorSheet::resync_size(Boolean suppressRedraw)
{
  // take flatten into account, please.
  int obj_rows = NumRows() + 1; // include 1 extra blanks row
  
  int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
  
  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so             
  // add more rows to the spreadsheet
  if (obj_rows > ss_rows) {
      InsertRows(obj_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so             
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > obj_rows) {
      int nDelete = ss_rows - obj_rows;
      nDelete = (nDelete >= 0) ? nDelete : 0;
      DeleteRows(nDelete, 0, False ); // remove them from the beginning
  }
  if (!suppressRedraw)
   {
       RedrawAll();
   }


}

int EditorSheet::NumRows()
{
  int row = 0;

  SharedMemory::lock shmLock;
  if (m_BrkptObject) {     
      row = m_BrkptObject->NumBPNames();
  }
  return row;
}


Boolean EditorSheet::setCellText(int row, int , const char *text)
{ 
    Boolean status = False;
    SharedMemory::lock shmLock;
    if (m_BrkptObject == NULL)
    {
        establish_breakpoint_context(NULL);
        XtSetSensitive(applyButton, true);
        XtSetSensitive(newButton, true);
        XtSetSensitive(findButton, true);
        XtSetSensitive(renameButton, true);
        XtSetSensitive(cloneButton, true);
        XtSetSensitive(deleteButton, true);

        XtSetSensitive(undoButton, true);
        XtSetSensitive(redoButton, true);
        XtSetSensitive(cutButton, true);
        XtSetSensitive(copyButton, true);
        XtSetSensitive(pasteButton, true);
    }
    if (m_BrkptObject) {
        if (text && *text != '\0')
        {
            if (row >= NumRows())   // new data
                m_BrkptObject->InsertBreakpoint(text, row);
            else if ( row >= 0 && row < NumRows()) 
                m_BrkptObject->SetBPName(text, row);
            status = True;
        } else if (text && *text == '\0') {
            m_BrkptObject->DeleteBreakpoint(row);
            status = True;
        }
    } else {
        EV_MessageBox( breakWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error", 
               "Breakpoint Object is NULL.", NULL, NULL);

    }
    return status;
}



Boolean EditorSheet::StoreCellText(int row, int col, const char *text, Boolean isCellOp, 
                                   SHUndoEvent* shEvent)
{
    Boolean rval = False;
    
    const char *got = FetchCellText(row, col, false, isCellOp ); 
    if ( (got == NULL || *got == '\0')  && (text == NULL || *text == '\0') ) // current row string is NULL, 
      return True; // and the entered string == "", just return, dont tell the object
    
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
      if ( strcmp ( got, text ) == 0 ) //have contents, current and new equal contents
          return True; // just return, there is no change, do not do anything to the object.
    
    rval = setCellText(row, col, text);

    if (rval)
        resync_size();
    return (rval);
}

bool EditorSheet::isUndoCut()
{
    bool isUndo = (m_rowUndo > 0) ? true : false;
    m_rowUndo--;
    if (abs(m_rowUndo) == m_totalRowCut) {
        m_rowUndo = m_totalRowCut;    // Reverse process
    }
    return isUndo;
    
}

void EditorSheet::CutRows(int nDeleted, int atRow)
{
    int numRow = (nDeleted > 0) ? nDeleted : 0;
    int undoGroupID = UndoList::GetUndoGroupID();
    SharedMemory::lock shmLock;

    // Cut from the end of the block
    for (int row = atRow + numRow-1; row >= atRow; row--) {
        const char * oldText = m_BrkptObject->GetBPName(row); 
        if (oldText && *oldText)
        {                   
            // make a copy of the oldText b/c its going away
            char * safe_got = SHStrDup(oldText);
        
            // set cell text will delete the object and the 
            // corresponding sheet row
            SetCellText(row, 0, "", -1);

            undoList->AddOp(new deleteRowUndoOp(this, row, 0, "",
                                              safe_got, undoGroupID,
                                              "Cut"));
            delete [] safe_got;
            safe_got = NULL;                                           
        }
        else
        {
            DeleteRows(1, row); // process delete does the job
        }
    }
    resync_size();
    m_rowUndo = nDeleted;
    m_totalRowCut = nDeleted;
}


void EditorSheet::PostBGMenu(int row, int col, XEvent *event )
{
  if( m_menu_control )
	  m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event );
  else 
      XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}


evm_multimenu *EditorSheet::createSheetMenu()
{
  evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 2 );
  menu_control->set_info_pointer ( (XtPointer)this );
  menu_control->add_menu( 0, "Breakpoints", (XtCallbackProc) EditorSheet::do_menu1 );
  
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Find..." );  //  Find...
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Cut" );  //  Cut
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Copy");  //  Copy
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Paste" );  //  Paste

  return menu_control;
}
void EditorSheet::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    EditorSheet *page = (EditorSheet *) evm_get_info_pointer(wid);
    if ( page == NULL ) return;

    switch ( item_no )

    {
        case 0 : // find...
            spawn_editCellBreakFinder(wid, client_data, 0);
            break;
        case 1 : // cut
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 2 : // copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 3 : // paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}



//******************************************************************************
//
//        DELETE ROW   U N D O   O P E R A T I O N
//
//******************************************************************************
#define MAX_UNDO_LABEL_LEN 25

deleteRowUndoOp::deleteRowUndoOp(EditorSheet * sheet, int ss_row, int ss_col, const char * newText,
                         const char *oldText, int undoGroupID, const char *undoLabel)
:  UndoOperation(sizeof(UndoOperation), undoGroupID, undoLabel),
  m_sheet(sheet), m_old(NULL), m_new(NULL),  m_row(ss_row), m_col(ss_col)
{
    if (oldText)
    {
        m_old = SHStrDup(oldText);
    }

    if (newText)
    {
        m_new = SHStrDup(newText);
    }
}

deleteRowUndoOp::~deleteRowUndoOp()
{
    if(m_old)
    {
        delete [] m_old;
        m_old = NULL;
    }
    if (m_new) {
        delete [] m_new;
        m_new = NULL;
    }
}

 
undoApplyResult deleteRowUndoOp::Apply(UndoList* uox)
{
    if ( uox && m_sheet )
    {
         if (m_sheet->isUndoCut()) 
         {
             if (m_old && *m_old)
             {
              
          
              // this is the whole reason for this class,
              // we have to add the row FIRST, otherwise,
              // we overwrite the existing cell.. this is 
              // coming back from the delete row, so that's
              // not the right thing to do
                  m_sheet->InsertRows(1, m_row, True, -1);
                  m_sheet->getBreakpointObject()->InsertBreakpoint("", m_row);
                  m_sheet->SetCellText(m_row, m_col, m_old, -1);
              }
          } else {
              m_sheet->SetCellText(m_row, m_col, m_new, -1);
          }

          m_sheet->resync_size(); // essentially a resize + redrawAll

          // set up the opposite function make sure to switch
          // new to the deleted place so the next time, the deleted
          // text will be inserted.
          uox->AddOp(new deleteRowUndoOp( m_sheet, m_row, m_col, 
                                            m_new, m_old,
                                            GetGroupID(), GetLabel() ), 
                                          False );
          return(UNDO_SUCCESS);
      }
      return(UNDO_ABORT);
 }



/*
 * FUNCTION:    browser_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to 
 */
void structure_handler ( Widget, XtPointer data, XEvent *event)
{
    DiagLoopSheet *browser = NULL;
    switch ( event->type ) {
    case ConfigureNotify :
        browser = (DiagLoopSheet*)data;
        if (browser) {
            int width = event->xconfigure.width - ON_OFF_WIDTH - SCROLL_WIDTH;
            browser->AdjustColumns(width);        
        }
        break;
    default:
        break;
    }
}


//======================================================================
//
// unison breakpoints (lots of code copied from optool)
// fyi the header file is /vobs/bifs/include/Breakpoint.h
//
//======================================================================

extern void breakMenu_callback(Widget, XtPointer, XtPointer);

// 126205 add unison breakpoints to flow
// function to guss up the Break option menu
void change_break_menu (  EVX_SESSION_TYPE sessiontype,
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

// breakpoint dialog box OK callback  126205 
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

// fill the breakpoint dialog box 126205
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

// spawn the breakpoint finder dialog box 126025
void spawn_brkfinder(Widget widget, XtPointer data, XtPointer call ) 
{
  if ( brkFinder == NULL && breakWindow ) 
    {
      brkFinder = XmCreateSelectionDialog( breakWindow, (String)"brkFinder", NULL, 0 );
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


// creates the breakpoint combobox
void create_unision_breakcombo() // 126205
{
    if (EV_CURTP->DiagBreakpointValid())
    {
        if (brkbuttonForm)
            XtUnmanageChild(brkbuttonForm);
        return;
    }
    if ( brkbuttonForm != NULL ) return; // weve SO done this.

    Arg args[20];
    int ac = 0;
    Pixel bg = 0, fg = 1;
    int planes = 0;

    XtVaGetValues( brkForm,
		   XmNbackground, &bg, // for pixmap creation
		   XmNforeground, &fg, // for pixmap creation
		   NULL);
    planes = XDisplayPlanes( XtDisplay(brkForm),
			     DefaultScreen(XtDisplay(brkForm)) ); // for pixmap creation
  
    XtSetArg(args[ac], XmNwidth, UBREAK_WIDTH ); ac++;
//    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++; 
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++; 
    XtSetArg(args[ac], XmNheight, WIDGET_HEIGHT ); ac++;
    XtSetArg(args[ac], XmNleftOffset, 25); ac++;
    XtSetArg(args[ac], XmNtopOffset, 2); ac++;
    XtSetArg(args[ac], XmNbottomOffset, 0); ac++;
    XtSetArg(args[ac], XmNleftWidget, breakMenu); ac++;
//    XtSetArg(args[ac], XmNtopWidget, breakpointScrolledWindow); ac++;
    Widget brkbuttonForm = XmCreateForm( brkForm, (String) "xForm", args, ac);

    // embed icon for button...
    brk_pixmap = XCreatePixmapFromBitmapData( XtDisplay(brkForm), 
					      XtWindow(brkForm),
					      (char*)opbreakpoint_bits, 
					      opbreakpoint_width, 
					      opbreakpoint_height,
					      fg, bg, planes );
    ac = 0;
    XtSetArg(args[ac], XmNlabelType, XmPIXMAP); ac++;
    XtSetArg(args[ac], XmNlabelPixmap, brk_pixmap ); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++; 
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE ); ac++; 
//    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
//    XtSetArg(args[ac], XmNtopWidget, breakpointScrolledWindow ); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE ); ac++; 
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++; 
//    XtSetArg(args[ac], XmNtopOffset, 3 ); ac++;	  // to make it match the existing controls
    XtSetArg(args[ac], XmNbottomOffset, 0 ); ac++;	
    XtSetArg(args[ac], XmNheight, WIDGET_HEIGHT ); ac++;
    XtSetArg(args[ac], XmNwidth, WIDGET_HEIGHT ); ac++;
    brkButton = XmCreatePushButton( brkbuttonForm, (String) "brkButton", args, ac);
    XtManageChild(brkButton);

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
//    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
//    XtSetArg(args[ac], XmNtopWidget, breakpointScrolledWindow ); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET ); ac++; 
    XtSetArg(args[ac], XmNleftWidget, brkButton ); ac++; 
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++; 
    XtSetArg(args[ac], XmNrightOffset, 40 ); ac++; // to make it match the existing controls	
//    XtSetArg(args[ac], XmNtopOffset, 2 ); ac++;	
    XtSetArg(args[ac], XmNbottomOffset, 0 ); ac++;	
    XtSetArg(args[ac], XmNeditable, False ); ac++;
    XtSetArg(args[ac], XmNcursorPositionVisible, False ); ac++;
    XtSetArg(args[ac], XmNheight, WIDGET_HEIGHT ); ac++;
    XtSetArg(args[ac], XmNwidth, WIDGET_HEIGHT ); ac++;
    brkField = XmCreateTextField( brkbuttonForm, (String) "brkField", args, ac);
    XtManageChild(brkField );
    XtManageChild(brkbuttonForm);
  
    XtAddCallback( brkButton, XmNactivateCallback,
		   (XtCallbackProc)spawn_brkfinder, (XtPointer)0);
}


// 126205 add unison breakpoints to flow
// this function is called when the session state
// changes and gui elements must change. 
void update_session_state( EVX_SESSION_TYPE sessiontype )
{
    switch ( sessiontype )
    {
    case EVX_NO_SESSION_TYPE: // we'll assume this will set the tool back 
                              // to the default settings, which is legacy right now.

	break;
      
    case EVX_UNISON_SESSION_TYPE : // switch to unison mode  
	{
	    // switch in the unison Break menu items
	    change_break_menu ( sessiontype, "Break", "Off", "On", "Fail", "Clear" ); 
	
	    // switch in breakpoint button/text assembly
	    create_unision_breakcombo();  // create once
	
	    if (brkField && XtIsManaged(brkField) )
	    {
		if (brkbuttonForm && !XtIsManaged (brkbuttonForm))
		    XtManageChild (brkbuttonForm);

		UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();
		if ( utl_bset )
		    XmTextFieldSetString( brkField, (char*)utl_bset->GetToolString() ); 
	    }

	    // 126725 fix debug tool icon set for unison
 	    XtUnmanageChild(breakpointmicroflowtoolButton);
 	}
	break;
      
    default :
	break;
    }  
}



const char *headings[] = {
    "Enable",
    "Breakpoint"
};

static const char * icooper_xpm[] = {

"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"                ",
"                ",
"  XXXXX  XXXXXX ",
" XX   XX XX   XX",
" XX   XX XX   XX",
" XX   XX XX   XX",
" XX   XX XXXXXX ",
" XX   XX XX     ",
" XX   XX XX     ",
" XX   XX XX     ",
" XX   XX XX     ",
" XX   XX XX     ",
" XX   XX XX     ",
"  XXXXX  XX     ",
"                "};


static const char * icoedit_xpm[] = {

"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"                ",
"                ",
"  XXXXXXXXXXXXX ",
" XXXXXXXXXXXXXX ",
" XX             ",
" XX             ",
" XXXXXXXXXXXXXX ",
" XXXXXXXXXXXXXX ",
" XX             ",
" XX             ",
" XX             ",
" XX             ",
" XXXXXXXXXXXXXX ",
"  XXXXXXXXXXXXX ",
"                "};


static const char * icoview_xpm[] = {

"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"                ",
"                ",
" XX          XX ",
" XX          XX ",
"  XX        XX  ",
"  XX        XX  ",
"   XX      XX   ",
"   XX      XX   ",
"    XX    XX    ",
"    XX    XX    ",
"     XX  XX     ",
"     XX  XX     ",
"      XXXX      ",
"      XXXX      ",
"                "};



ToolBarConfig Tool_tb_config[] = 
{
/*0 Title     */     {"Editor", NULL, "ObjectEditor",  XmTITLE, -1, NULL }, 
/*1 operation */     {"Operation",(const char**)icooper_xpm, "OperationSheet", XmPUSHBUTTON, -1, show_operations_sheet }, 
/*2 editor    */     {"Edit Selected",(const char**)icoedit_xpm, "EditSheet", XmPUSHBUTTON, -1, show_editor_sheet }, 
/*3 view      */     {"View All", (const char **)icoview_xpm, "ViewSheet", XmPUSHBUTTON, -1, show_view_sheet },
/*4 separator*/     { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*5 Title    */     {"Breakpoint:", NULL, "Breakpoint Finder", XmPUSHBUTTON, -1, find_breakpoint_object }, 
/*6 Field    */     {"Active Breakpoint Name", NULL, "Breakpoint Name", XmValTEXTFIELD, -1, enter_breakpoint_name },
};



/*
 * FUNCTION:    SetUpToolbars
 * PURPOSE:     Set up the pixmaps, widgets, and tips for out toolbars. Currently only the
 *              Standard toolbar is defined.
 */

void SetUpToolbars() 
{

    evm_shadow_bar *currentTB  = NULL;
    Widget          widget     = NULL;    
 
    int             max_tool_toolbar_buttons  = 0; 
    int             current_cache_id         = 0;
    int             ii;

    // programatically determine the number of items in our array
    max_tool_toolbar_buttons = sizeof(Tool_tb_config)/sizeof(ToolBarConfig);
     // create the holder of xpm icons for our toolbar icons
    Tb_icons = new pm_cache (breakWindow);

    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) { // MORE MORE MORE!
        if(Tool_tb_config[ii].pixmap_data != NULL) {
            Tb_icons->load_xpm_data ((char**) Tool_tb_config[ii].pixmap_data, current_cache_id );
            Tool_tb_config[ii].id = current_cache_id++;
        }
    }
    

    // create the toolbar construct
    Toolbarx = new evm_toolbar ( toolbar, MAX_TOOLBARS ); 

    // this points at the thing/object that gets passed as the client data
    // pointer in the callback. ( none in this demo ).
    Toolbarx->set_info_pointer ( (XtPointer)NULL );

     // create our digital tool toolbar.
    Toolbarx->create_toolbar ( TB_DIGITAL_TOOL, "DigitalToolbar", (XtCallbackProc)NULL );

    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Tool_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
            case XmCHECKBUTTON:
    	    case XmRADIOBUTTON:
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
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type ); 
                break;
            case XmValTEXTFIELD:
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, -1, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;

        }
    }

 
    // do necessary items for the correct operation of the toolbars
    Toolbarx->finalize(); 

    currentTB = Toolbarx->get_toolbar(TB_DIGITAL_TOOL);

    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) {
        widget = currentTB->get_widget(ii);
        if (widget) {
            if (Tool_tb_config[ii].tip !=  NULL) {
              // AddToolTip ( widget, (char*)Tool_tb_config[ii].tip );
            }
            if (Tool_tb_config[ii].button_type == XmSEPARATOR) {
               XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
            }
            else if (Tool_tb_config[ii].button_type == XmValTEXTFIELD) {
                if(strcmp(Tool_tb_config[ii].name, "Active Breakpoint Name") == 0) {
                    ActiveBrkpt = widget;
                    XmProcessTraversal( ActiveBrkpt, XmTRAVERSE_CURRENT);
                } 
            }

            if (Tool_tb_config[ii].activateCallback != NULL) {
                XtAddCallback ( widget, XmNactivateCallback,  
                                Tool_tb_config[ii].activateCallback, 
                                reinterpret_cast<XtPointer>(ii));
            }

  
        }
    }

    // these calls can be done at any time, but if they are done here,
    // the tool wont be a-flashin.
    Toolbarx->max_toolbar (TB_DIGITAL_TOOL);
    Toolbarx->hide_toolbar (TB_DIGITAL_TOOL);

   // Toolbarx->DebugDump();
}


                     

