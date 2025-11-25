////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998-2014 by LTXC,           //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTXC reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <unistd.h>
#include <glob.h>
#include <errno.h>

#include <X11/Intrinsic.h>
#include <X11/Shell.h>

#include <X11/cursorfont.h>

#include <Xm/Xm.h>

#include <Xm/Form.h>
#include <Xm/Frame.h>
#include <Xm/LabelG.h>
#include <Xm/RowColumnP.h>
#include <Xm/Text.h>
#include <Xm/PushBG.h>
#include <Xm/MessageB.h>

#include <ev_motif_common.hxx>

#include "pt.hxx"
#include "patTool.hxx"
#include "include/primitives.h"
#include "4gl_tools/pattern_motif/patData.hxx"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/spreadsheet.hxx"
#include "json/cajun_json.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "include/expr.hxx"
#include "EVO_Spec.hxx"
#include "EVO_Parameter.hxx"
#include "EVO_Mask.hxx"
#include "include/gcm_enh.hxx"
#include "include/evm_tab_manager.hxx"
#include "cosmos/cap/area/CapArea.h"
#include "4gl_tools/pattern_motif/support_dlogs.hxx"
#include "4gl_tools/pattern_motif/pt.hxx"
#include "include/pm_cache.hxx"
#include "include/tr_typedefs.h"
#include "menu.hxx"

#include <Device.hxx>

#include "crash_handler/CrashHandler.h"
#include "PrivacyEnum.h"

#ifndef WNID_HXX
#include <wnid.hxx>
#endif

#define CTRLFORMHEIGHT 45
#define MAXPOBJ 20000  // max number of objects to return from sm search

extern EV_Comm *ParentComm;
extern Window WindowID;
extern Display *DisplayP;

static Cursor watchCursor = None;
extern void tool_cleanup(int sig = 0);
extern Boolean KeepChangedPatternDialog(); // 118642 02-01-2008 AE
static void exitCB(Widget w, XtPointer clientData, XtPointer callData);


// theres supposedly one in TestTool that is far superior
const  char *ALIAS_MAP_XPM[]={  // its not that superior.
"16 16 3 1",
". c None",
"# c #000000",
"a c #585858",
"................",
"....##...aaaa...",
"...#..#..a..a...",
"...####..a..a...",
"...#..#.aa..aa..",
"................",
"....##..a.......",
"...#..#.a.......",
"...#..#..a......",
"....##...aaaaa..",
"................",
"....#....aaaaa..",
"....#....a......",
"....#...a.......",
"....#...a.......",
"................"};




/// initTool makes the app context and the menus. Most of this was taken vebatum from
/// PTWindow::PTWindow
void PatToolApp::initTool()
{
    TR_DEBUG0( PATTERN_TOOL, BIT_5, 0, "PatToolApp::initTool()" );

    // Create a new toplevel shell to hold the window
    Arg al[20];
    int ac = 0;
    XtSetArg(al[ac], XmNdeleteResponse, XmDO_NOTHING); ac++;
    m_appShell = XtAppCreateShell(APP_NAME, APP_CLASS, applicationShellWidgetClass, TheDisplay, al, ac);
    m_dialog.SetParent(m_appShell);

    // Create a form to manage the menu bar and content areas
    m_mainForm = XtVaCreateManagedWidget("mainForm", xmFormWidgetClass, m_appShell,
					 XmNdefaultButton, NULL,
					 XmNautoUnmanage, False, NULL);	// 32_to_64_porting
    XtVaSetValues(m_mainForm, XmNshadowThickness, 0, NULL);

    // Create the menu bar
    ac = 0;
    XtSetArg(al[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(al[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
    Widget menuBar = XmCreateMenuBar(m_mainForm, (String)"menuBar", al, ac);

    m_menus = new TopMenus();
    m_menus->CreateMenuBarMenus(menuBar);
    XtManageChild(menuBar);

    // Create a m_mainForm to vertically center permanently displayed controls
    Widget ctrlForm = XtVaCreateManagedWidget("ctrlForm", xmFormWidgetClass, m_mainForm,
					      XmNheight, CTRLFORMHEIGHT,
                                              XmNleftAttachment, XmATTACH_FORM,
                                              XmNrightAttachment, XmATTACH_FORM,
                                              XmNtopAttachment, XmATTACH_WIDGET,
					      XmNtopWidget, menuBar,
					      XmNbottomAttachment, XmATTACH_NONE,
 					      NULL);		// 32_to_64_porting

    std::string watermarkFile;
    {
        SharedMemory::lock shmLock;
        watermarkFile = EV_CURTP->GetWatermarkFile();
    }
    bool showWatermark = false;
    if (!watermarkFile.empty())
    {
        std::ifstream file(watermarkFile);
        showWatermark = file.good();
    }
    idashboard = new evm_dashboard ( m_mainForm, "ltx.bm",  showWatermark);
    idashboard->SetWatermarkFile(watermarkFile);
    XtVaSetValues( idashboard->GetWidget(EMV_D_CONTAINER),
                   XmNtopAttachment, XmATTACH_NONE,    // this is different than all the
                   XmNleftAttachment, XmATTACH_FORM,   // other tools because it doesnt
                   XmNrightAttachment, XmATTACH_FORM,  // use a main window widget.
                   XmNbottomAttachment, XmATTACH_FORM,
                   XmNbottomOffset, 1,
		   NULL );		// 32_to_64_porting

    // Create a frame to chow the "work" area
    Widget editorFrame = XtVaCreateManagedWidget("editorFrame", xmFrameWidgetClass, m_mainForm,
						 XmNleftAttachment, XmATTACH_FORM,
						 XmNrightAttachment, XmATTACH_FORM,
						 XmNbottomAttachment, XmATTACH_WIDGET,
						 XmNbottomWidget, idashboard->GetWidget(EMV_D_CONTAINER),
 						 XmNtopAttachment, XmATTACH_WIDGET,
						 XmNtopWidget, ctrlForm,
						 XmNshadowType, XmSHADOW_IN,
						 NULL);

    m_windowForm = XtVaCreateManagedWidget("windowForm", xmFormWidgetClass, editorFrame,
                                           XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_FORM,
                                           XmNrightAttachment, XmATTACH_FORM,
					   XmNtopAttachment, XmATTACH_FORM, NULL);

    m_patternControl = new PatternControl( ctrlForm, m_windowForm, GetCap() ); //udiggie
    XtVaSetValues(m_mainForm, XmNshadowThickness, 0, NULL);	// 32_to_64_porting

    MotifCommon::SetPrivacyLabel(m_patternControl->getPrivacyLabel(), false);

    m_icons = new pm_cache(m_mainForm);
    m_icons->load_xpm_data ((char**)ALIAS_MAP_XPM, ICON_ALIASMAP );
}


void PatToolApp::ClearConstrainToHeader()
{
    m_menus->ClearConstrainToHeader();
}

void PatToolApp::CheckMenuDimming()
{
    m_menus->CheckMenuDimming();
}

void PatToolApp::ClearUndoList()   // 152653 clears the global undo,redo
{
  TR_DEBUG0( PATTERN_TOOL, BIT_15, 0, "PatToolApp::ClearUndoList()" );
  //  printf ( " PatToolApp::ClearUndoList() called. \n" );
  m_undo.ClearUndoList();
  m_undo.ClearRedoList();
}

/** function to keep asking for data from servants when trigger
    period expires. if the requests still arent satisfied,
    kick it off again.

 **/
void PatToolApp::autofill_callback( XtPointer parenptr, XtIntervalId myid )
{
  PatToolApp *pta = (PatToolApp *)parenptr;
  TR_DEBUG2( PATTERN_TOOL, BIT_10, 0, "PatToolApp::autofill_callback (%X, %d)",
	     pta, myid );

  if ( pta->FillCheck() )
    pta->StartFillTimer();
}

// tasatrya, SPR155654, 02 June 2015, iNowVector
bool PatToolApp::FillCheck(int iNowVector)  // check the servants to see it they need more data
{
  int nn=0;
  bool chk = false;
  bool flag = false;
  for ( nn=0; nn<NumUiblock(); nn++ )
    {
      UIBlock *uib = GetUiblock( nn );
      //   printf ( "PatToolApp::FillCheck()  UIBlock[%d] = %p\n", nn, uib );
      if (uib)
	{
      // tasatrya, SPR155654, 02 June 2015, iNowVector
	  chk = uib->FillService(iNowVector); // need a fillup?
	  TR_DEBUG3 ( PATTERN_TOOL, BIT_10, 0,
		      "PatToolApp::FillCheck processing uiblock[%d] `%s` = %d",
		      nn, uib->get_name().c_str(), chk );
	  if ( chk ) // make sure we look at ALL servants
	    flag = true;
	}
    }
  return  flag;
}

#define FILLERUPTIME 1 // 10 // 500

void PatToolApp::StartFillTimer()   // start the timer to check for more servant data
{
   m_fillid = XtAppAddTimeOut( XtWidgetToApplicationContext(m_appShell),
			       FILLERUPTIME,
			       (XtTimerCallbackProc) PatToolApp::autofill_callback,
			       (XtPointer)this );

   TR_DEBUG1( PATTERN_TOOL, BIT_10, 0, "PatToolApp::StartFillTimer() = %d", m_fillid );
}


PatToolApp::PatToolApp()
:
  m_appShell(),		    	///< Application shell of window
  m_mainForm(),                 ///< main form area
  m_windowForm(),               ///< area that gets the pattern editor
  m_dialog(),
  m_psetupComm(NULL),	    	///< patternSetup invocation context
  m_bLeaveEditDialogs(false),   ///< 121184 07-30-2008 AE -- don't hide certain dialogs if true
  m_undo(),	    	    	///< Storage for undo/redo information
  m_menus(NULL),  	    	///< Menu-bar and pop-up menu widgets
  m_patternControl(NULL),       ///< the Mark Edel widget
  idashboard(NULL),             ///< the bottom dashboard
  m_capr(),                     // udig
  m_cap_objf(),                 ///< object finder subcap
  m_ae(NULL),                   // alias dialog
  m_pe(NULL),                   // pin info dialog
  m_de(NULL),                   // dsp ref dialog
  m_se(NULL),                   // sync ref dialog
  m_fe(NULL),
  m_ce(NULL),
  m_mtd(NULL),                  // 152038 mtd dialog
  m_uiblock(),                  ///< container of uiblocks, for notification
  m_senderid(0),                ///< notification key
  m_objfinder(NULL),            ///< cap object finder
  m_wfTableFinder(nullptr),
  m_aliasMapFinder(nullptr),
  m_fillid(0),                  ///< id returned from started timer
  m_global_headers(NULL),       ///< header datas for loaded pattern, shared by all widgets
  m_smpinfinder(NULL),          ///< acesss to shard memory pinfinder
  m_smobjfinder(NULL),          ///< acesss to shard memory object finder
  m_smpinbfinder(NULL),         ///< acesss to shard memory pinfinder for buttons
  m_icons(NULL),                ///< icons to be used in the entire interface
  m_pattern_name(),             ///< central pattern name
  m_reload_vector_pos(0),       ///< when reloading a pattern what vector should be displayed
  m_domaininfo(),               // 152653 MTD multiple domains
  m_target_domain(0),           // 152038 for MTD single domain implementation
  m_comment_widget(0)           // 151325 widget for cap comment dialog
{
    TR_DEBUG0( PATTERN_TOOL, BIT_5, 0, "PatToolApp::PatToolApp() ctor" );
    ThePatApp = this; // will be reassigned in main, but need to do it now as menus et al are created
                      // using the ThePatApp global pointer.

    m_global_headers = new HeaderDomainArray;  // 149542

    try
      {
	Cosmos::BaseException::defineProductName("UNISON");  // reccommended by BillF
	m_capr = Cosmos::CapArea::rootArea("utlrt.GenericAccess");  // 149369 added UTLRTNAME
	m_cap_objf = m_capr->getArea("");  // object finder subcap
      }
    catch (exception& ee)
      {
	TR_DEBUG2 ( LWF_TOOL, BIT_0, 0, "FAIL cap initialization %s SEM[%d]",
		    EV_NS(ee.what()), SharedMemory::Locked() );
	AlertStatus("Cap has initialization problems.");
	printf(" patternTool Cap has initialization problems\n%s\n", EV_NS(ee.what()));
      }
    catch (...)
      {
	// it didnt work, this isnt going to happen...
	TR_DEBUG1 ( LWF_TOOL, BIT_0, 0, "Cap has initialization problems, SEM[%d]\n",
		    SharedMemory::Locked() );
	AlertStatus("Cap has initialization problems.");
	printf(" patternTool Cap has initialization problems\n" );
      }

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Launching PatternTool");

    // initalize the world, these calls make the basic building blocks
    // for the tool. This is our equivalent of the old PTWindow::PTWindow
    initTool();

    // realize all of the widgets in the new window
    XtRealizeWidget(m_appShell);

    ResetWindowTitle();

    // set up the icon PatternTool icon
    EV_SetToolXpmIcon( m_appShell, "PatternTool.xpm");

    EV_SetIconTitle( m_appShell, "Pattern Tool", tr_sp->tcid, EV_CURTP->GetProgNumber() );

    // Make close command in window menu gracefully prompt for close
    AddMotifCloseCallback(m_appShell, exitCB, this);

    m_smpinfinder = new simp_smfinder;
    if (m_smpinfinder)
      {
	m_smpinfinder->myFinder = NULL;
  	m_smpinfinder->PinFinderExpr = NULL;
	m_smpinfinder->myEvtype = -1;           // object finder type
   	m_smpinfinder->instigator = NULL;
   	m_smpinfinder->cell_row =-1;
  	m_smpinfinder->cell_col = -1;
  	m_smpinfinder->seedstring.clear();
      }

    m_smobjfinder = new simp_smfinder;
    if (m_smobjfinder)
      {
	m_smobjfinder->myFinder = NULL;
	m_smobjfinder->PinFinderExpr = NULL;
	m_smobjfinder->myEvtype = -1;           // object finder type
	m_smobjfinder->instigator = NULL;
	m_smobjfinder->cell_row =-1;
	m_smobjfinder->cell_col = -1;
	m_smobjfinder->seedstring.clear();
      }

    m_smpinbfinder = new simp_smfinder;
    if (m_smpinbfinder)
      {
	m_smpinbfinder->myFinder = NULL;
  	m_smpinbfinder->PinFinderExpr = NULL;
	m_smpinbfinder->myEvtype = -1;           // object finder type
   	m_smpinbfinder->instigator = NULL;
   	m_smpinbfinder->cell_row =-1;
  	m_smpinbfinder->cell_col = -1;
  	m_smpinbfinder->seedstring.clear();
      }


}

// note this may not get called, check PatToolApp::Exit() also.
PatToolApp::~PatToolApp()  ///< novel concept, add a destructor!
{
  TR_DEBUG1(PATTERN_TOOL, BIT_5, 0, "PatToolApp::PatToolApp() dtor m_senderid =%x ", m_senderid );

  if ( m_senderid > 0 ) { ev_remove_wnid_rec(m_senderid); m_senderid = 0; }  // remove control notify

  int nn=0;
  if (m_ae) delete m_ae;
  if (m_pe) delete m_pe;
  if (m_de) delete m_de;
  if (m_se) delete m_se;
  if (m_fe) delete m_fe;
  if (m_ce) delete m_ce;
  if (m_mtd) delete m_mtd;
  for ( nn=0; nn< m_uiblock.size(); nn++) { delete m_uiblock [nn];  m_uiblock[nn] = NULL; }
  m_uiblock.clear();
  if (m_global_headers)
    {
      delete m_global_headers;
      m_global_headers = NULL;
    }
  if (m_smpinfinder)
    {
      delete m_smpinfinder;
      m_smpinfinder = NULL;
    }
  if (m_smpinbfinder)
    {
      delete m_smpinbfinder;
      m_smpinbfinder = NULL;
    }
  if (m_smobjfinder)
    {
      delete m_smobjfinder;
      m_smobjfinder = NULL;
    }
   if( m_icons )
     {
       delete m_icons;
       m_icons = NULL;
     }
  if (m_patternControl)
    {
      delete  m_patternControl;
      m_patternControl=NULL;
    }
  m_pattern_name.clear();
}

pm_cache *PatToolApp::GetIconsCache() const  // return the object filled with icons.
{
  return m_icons;
}

/// shared HeaderDataArray singleton-ish
HeaderDomainArray *PatToolApp::GetHeaderDomainArray() // 149542
{
  return m_global_headers;
}

HeaderDataArray *PatToolApp::GetHeaderDataArray(int domain)  // 149542
{
  if (m_global_headers)
    return m_global_headers->GetHeaderDataArray(domain);
  return NULL;
}


// to hookup control notifies
void PatToolApp::UiRegister ( int16 val )
{
  TR_DEBUG1(PATTERN_TOOL, BIT_5, 0, "PatToolApp:: UiRegister ( %x )", val );
  m_senderid = val;
}


/// returns a pattern editor for a specific domain
/// note: we have to check if the pattern control exists, b/c the menus are created and dimmed
/// first, then the patternControl is created.
PatternEditor *PatToolApp::GetPatternEditor() // 152653 change API for MTD project
{
     if(m_patternControl)
     {
        return m_patternControl->GetPatternEditor();
     }
     return NULL;
}

/// returns a pattern editor for a specific domain
/// note: we have to check if the pattern control exists, b/c the menus are created and dimmed
/// first, then the patternControl is created.
PatternEditor *PatToolApp::GetDomainPatternEditor( int domain_number ) // 152653 change API for MTD project
{
     if(m_patternControl)
     {
        return m_patternControl->GetDomainPatternEditor(domain_number);
     }
     return NULL;
}


void PatToolApp::ClearWindow(int badPattern)
{
  if(m_patternControl)
    {
      m_patternControl->ClearWindow(badPattern);
    }
}

void PatToolApp::ReloadWindow ( bool hrds, bool defs, bool scan, bool ukn )  // clear window for reload
{
  if(m_patternControl)
    {
      m_patternControl->ReloadWindow ( hrds, defs, scan, ukn );
    }
}

/// Print window image
void PatToolApp::PrintWindow()
{
    enVision_print_utility(m_appShell, XtWindow(m_appShell), "PatternTool");
}


EV_Comm *PatToolApp::GetEvComm()
{
    return(m_psetupComm); // WaveformTool invocation context
}

int PatToolApp::AttachExistingPattern(const char *patName )
{
  int rt_value = 0;
  rt_value = m_patternControl->AttachExistingPattern( patName );
  TR_DEBUG5 ( PATTERN_TOOL, BIT_5, 0, "%s:%d PatToolApp::AttachExistingPattern(%s)  ret=%s, SEM[%d]\n",
	      __FILE__, __LINE__,
	      patName, rt_value?"TRUE":"FALSE",
	      SharedMemory::Locked());
  AbortDialogs(True);
  return rt_value;
}

void PatToolApp::SetPatDispResource(const char *resource, XtArgVal value)
{
    PatternEditor * patternEditor = GetPatternEditor();
    if(patternEditor)
    {
        patternEditor->SetPatDispResource(resource, value);
    }
}

void PatToolApp::ShowStatusBar( int toggle ) // 86643
{
    if(toggle)
    {
        m_patternControl->SetEditorBottom(39);
        XtManageChild (idashboard->GetWidget(EMV_D_CONTAINER));
    }
    else
    {
        m_patternControl->SetEditorBottom(1);
        XtUnmanageChild (idashboard->GetWidget(EMV_D_CONTAINER));
    }
}


// examine a aliasmap table.
void PatToolApp::ExamineAliasMap (const char *amt)
{

  if ( amt == NULL || ( amt && strlen(amt) < 1 ) ) return;  // 148535 fix for error spawning NULL aliasmap

  if (amt) // 148535, eliminate EV_Comm::examine_object Error: spawn_child failed message
    {
        SharedMemory::lock shmLock;
        if ( TR_FindSymbol(amt,EV_ALIAS_MAP) == NULL) return;  // there is a string there, but it is not an object, bail.
    }                                                          // 150633 there may have been an object name there but not an aliasmap

    // Put up a watch cursor (cleared by PTWindow::ResetCursor())
    if(watchCursor == None)
        watchCursor = XCreateFontCursor(XtDisplay(m_appShell), XC_watch);
    XDefineCursor(XtDisplay(m_appShell), XtWindow(m_appShell), watchCursor);

    // Start the tool
    if(m_psetupComm == NULL)
    {
        SharedMemory::lock shmLock;
        EV_Comm_Container *commholder = EV_CURTP->GetCommContainer(); // 88214 9/17/04 VG
        if(commholder)
        {
            m_psetupComm = commholder->alloc_comm(ParentComm, XtWindow(m_appShell), EVC_psetup );
            if( m_psetupComm  )
                 m_psetupComm->set_object_type(EV_ALIAS_MAP);
        }
    }
    if(m_psetupComm)
    {
        SharedMemory::lock shmLock;
        m_psetupComm->examine_object( (char*)amt, EV_ALIAS_MAP );
    }
}

void PatToolApp::SetVerticalMotionToggle(int state)
{
    m_menus->SetVerticalMotionToggle(state);
}



void PatToolApp::got_pins(Widget widget, XtPointer client_data, XtPointer calldata )
{
  TR_DEBUG4 ( LWF_TOOL, BIT_5, 0, "PatToolApp::got_pins (%X,%X,%X) SEM[%d]",
	      widget, client_data, calldata, SharedMemory::Locked());

  XmSelectionBoxCallbackStruct *scb = (XmSelectionBoxCallbackStruct*)calldata;
  simp_smfinder *objf = NULL; //static_cast< simp_pinfinder*>(client_data);  // its NOT passed in thru the client data, genius
  XtVaGetValues( widget, XmNuserData, &objf, NULL);  // we attached it to the widgets user data instead. its a static func, its gotta be somewhere.

  if(widget == NULL || scb == NULL || objf == NULL )
    {
      return;  // things are bad, bail.
    }

  if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
      Widget text = XmSelectionBoxGetChild(widget, XmDIALOG_TEXT);
      if ( text == NULL ){ return; } // no widget, bail.

      char *cstring = XmTextGetString(text);
      if( cstring == NULL || *cstring == '\0') { return; } // no text, bail

      // do the work, insert string in sheet API
      if (objf->instigator)  // have sheet
	{
	  // use SetCellText() instead of StoreCellText to get automatic undo
	  objf->instigator->SetCellText ( objf->cell_row,  objf->cell_col, cstring );
	  objf->instigator->RedrawAll(); //update the display
	}
      objf->instigator = NULL;  // cleanup
      objf->cell_row = -1;
      objf->cell_col = -1;
      if (cstring)
	XtFree(cstring);
    }
}

void PatToolApp::got_object(Widget widget, XtPointer client_data, XtPointer calldata )
{
  TR_DEBUG4 ( LWF_TOOL, BIT_5, 0, "PatToolApp::got_object (%X,%X,%X) SEM[%d]",
	      widget, client_data, calldata, SharedMemory::Locked());

  XmSelectionBoxCallbackStruct *scb = (XmSelectionBoxCallbackStruct*)calldata;
  simp_smfinder *objf = NULL; //static_cast< simp_pinfinder*>(client_data);  // its NOT passed in thru the client data, genius
  XtVaGetValues( widget, XmNuserData, &objf, NULL);  // we attached it to the widgets user data instead. its a static func, its gotta be somewhere.

  if(widget == NULL || scb == NULL || objf == NULL )
    {
      return;  // things are bad, bail.
    }

  if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
      Widget text = XmSelectionBoxGetChild(widget, XmDIALOG_TEXT);
      if ( text == NULL ){ return; } // no widget, bail.

      char *cstring = XmTextGetString(text);
      if( cstring == NULL || *cstring == '\0') { return; } // no text, bail

      // do the work, insert string in sheet API
      if (objf->instigator)  // have sheet
	{
	  // use SetCellText() instead of StoreCellText to get automatic undo
	  objf->instigator->SetCellText ( objf->cell_row,  objf->cell_col, cstring );
	  objf->instigator->RedrawAll(); //update the display
	}
      objf->instigator = NULL;  // cleanup
      objf->cell_row = -1;
      objf->cell_col = -1;
      if (cstring)
	XtFree(cstring);
    }
}



/** Post a pattern object finder dialog over the window for opening
    a new pattern.
*/
void PatToolApp::FindPattern()
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Find pattern");

  char patName[DIALOG_MAX_PROMPT_LENGTH+1];
  memset(patName, 0, sizeof(patName));

  const char *current_pat = GetPatName();
  TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "PatToolApp::FindPattern() `%s` SEM[%d]",
	      current_pat? current_pat:"NULL", SharedMemory::Locked());
  if(current_pat) {
    strncpy(patName, current_pat, DIALOG_MAX_PROMPT_LENGTH);
  }

  udig_object_finder *objf = ObtainObjectFinder ( m_mainForm );
  if (objf)
    {
      objf->SetApplicationData( this );
      objf->ShowFinder(EV_TI_PATTERN, PatToolApp::got_pattern);
    }
}

///
/// UDIG method of loading in a pattern instead of the c0mPLex PatternSelectDialog...
///
void PatToolApp::got_pattern(Widget widget, XtPointer client_data, XtPointer calldata )
{
  TR_DEBUG4 ( LWF_TOOL, BIT_5, 0, "PatToolApp::got_pattern (%X,%X,%X) SEM[%d]",
	      widget, client_data, calldata, SharedMemory::Locked());

  XmSelectionBoxCallbackStruct *scb = (XmSelectionBoxCallbackStruct*)calldata;
  udig_object_finder *objf = static_cast<udig_object_finder*>(client_data);

  if(widget == NULL || scb == NULL || objf == NULL )
    {
      return;  // things are bad, bail.
    }

  if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
      PatToolApp *pta = static_cast<PatToolApp*>(objf->GetApplicationData());

      Widget text = XmSelectionBoxGetChild(widget, XmDIALOG_TEXT);
      if ( text == NULL ){ return; } // no widget, bail.

      char *cstring = XmTextGetString(text);
      if( cstring == NULL || *cstring == '\0'){ return; } // no text, bail
       if ( pta )
	{
	  pta->AbortDialogs(False);

	  // moved this to here to be after the opening of the PatternSelectDialog.
	  // this is because that call blocks and you can't get any other tool's
	  // data until we release it. 07-11-03 MEM 76479

	  // moved open code to separate function so the we can call it
	  // as needed from other places now that we have MSDI and VLSI
	  TR_DEBUG3 ( LWF_TOOL, BIT_5, 0, "PatToolApp::got_pattern(pta=%X) %s SEM[%d]\n",
		      pta, cstring,  SharedMemory::Locked() );
	  pta->CapOpenPattern( cstring, DEFAULT_DOMAIN );
    pta->updateAccessDisplay();
 	}
       if (cstring)
	 XtFree(cstring);
    }
}


void PatToolApp::CapOpenPattern(const char * patName, int target_domain, bool force )
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction(std::string("Open pattern: ") + (patName ?: ""));

  int got_temp_udig = FALSE;
  PatternEditor *patternEditor = GetPatternEditor();

  TR_DEBUG4 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern(%s,%d) pe=%x, SEM[%d]",
	      patName, target_domain, patternEditor,
	      SharedMemory::Locked() );

  if (force == false) // sbadalya 151312 03-20-2015
  {
      int modified = 0;
      const char *oldPatName = NULL;
      // Warn user if there's something modified already open, then if
      // ok, open or create the new pattern
      PatternControl *pc = GetPatternControl();
      if  (pc)
        {
          modified =  pc->GetModifiedIndicator(); // check all domains
          if(modified)
        {
          oldPatName = GetPatName();
          if(oldPatName == NULL || oldPatName[0] == '\0')
            {
              oldPatName = "the loaded pattern";
            }
        }
        }
      if(modified && m_dialog.WarningDialog("Discard changes to %s?", 2,
                        "Discard", "Cancel", oldPatName) != 0)
        {
          return; // cancel was chosen
        }
  }

// moved lower ...
//   got_temp_udig = AttachExistingPattern(patName, target_domain );
//   TR_DEBUG4 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern(%s,%d) AttachExistingPattern = %s, SEM[%d]",
// 	      patName, target_domain, got_temp_udig?"TRUE":"FALSE",
// 	      SharedMemory::Locked() );

  // if ( got_temp_udig == TRUE )
  {
    // lets hook up the new interface too
    Cosmos::CapArea::Pointer loadingCap = GetCap();

    if (loadingCap)
      TR_DEBUG2 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern() loadingCap = %s, SEM[%d]",
		  (int)loadingCap.valid()?"valid":"invalid",
		  SharedMemory::Locked() );

    if ( loadingCap && loadingCap.valid() )
      {
	try
	  {
	    // loadingCap->setB("Verbose", true);

	    string myp = patName;
	    loadingCap->setS("pattern.load.item", myp ); // attemp a load of "pat1"
	    TR_DEBUG1 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern() -> pattern.load.item = `%s`", myp.c_str() );
	    loadingCap->getS("pattern.load.item", myp ); // what did we get ?
	    TR_DEBUG1 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern() <- pattern.load.item = `%s`", myp.c_str() );
	    //and register some tings for notification i.e.
	    Cosmos::ArrayOfLongLong aoi(2); // 32_to_64_porting
	    aoi[0] = WindowID;
	    aoi[1] = reinterpret_cast<intptr_t>(DisplayP); // 32_to_64_porting
	    loadingCap->setLLarray ( "notify.register.item", 0, aoi ); // 32_to_64_porting

	    if ( myp.compare(patName) == 0 ) // the pattern names match, we are loaded... tell the editors and servants
	      {
		if ( ParentComm )
		  {
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if (tryShmLock)
        {
		      ParentComm->set_opt_uif1 ( patName );  // relay pattern name to comm object
		      ParentComm->set_uif3 ( 0 );            // set editted state to 0 (not editted)
        }
		  }
		SetTargetDomain(0);  // 152038  reset domain on pattern load, overrides passed in domain.
		ClearWindow(true);  // 151319 Must add true to override it asking to discard twice.
		SetReloadPosition ( -1 ); // 155651 update pattern location after update workspace
		got_temp_udig = AttachExistingPattern(patName);
    BaseSymbol *pat = nullptr;
    bool isAccessible = true;
    {
        SharedMemory::lock shmLock;
        pat = TR_FindSymbol(patName, EV_TI_PATTERN);
        if (pat)
            isAccessible = stgcore::PrivacyWrappers::IsDisplayAccessAllowed(pat);
        setDisplayAccessAllowed(isAccessible);
    }
		TR_DEBUG4 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern(%s,%d) AttachExistingPattern = %s, SEM[%d]",
			    patName, target_domain, got_temp_udig?"TRUE":"FALSE",
			    SharedMemory::Locked() );

		TR_DEBUG2 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern() pattern `%s` ok, tell the %d servants ",
			    myp.c_str(), NumUiblock() );
		int nn=0;

#if 1

		for ( nn=0; nn<NumUiblock(); nn++ )  // load in the edded's first, so all the headers get cached.
		  {
		    UIBlock *uib = GetUiblock( nn );
		    if (uib)
		      {
			CapPatted *cp = dynamic_cast <CapPatted *>(uib);
			if ( cp && !cp->isCappatted() )
			  {
			    TR_DEBUG2 ( LWF_TOOL, BIT_10, 0, "PatToolApp::ReloadPattern(%x) init edded `%s`", cp, cp->get_name().c_str() );
			    cp->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
			    cp->send_cap_request( uiblockActionRead );
			  }

		      }
		  }

		UiblockToDomain ( GetTargetDomain() ); // load the dialog boxes to a specific domain

#else

		for ( nn=0; nn<NumUiblock(); nn++ )
		  {
		    UIBlock *uib = GetUiblock( nn );
		    if (uib)
		      {
			CapItem *ci = dynamic_cast <CapItem *>(uib);
			CapSheet *cs = dynamic_cast <CapSheet*>(uib);
			CapPatted *cp = dynamic_cast <CapPatted *>(uib);
			TR_DEBUG6 ( LWF_TOOL, BIT_0, 0,
				    "PatToolApp::CapOpenPattern(%x) processing `%s` uib[%08X] itm[%08X] sht[%08X] ped[%08X]",
				    uib, uib->get_name().c_str(),uib, ci, cs, cp);
 			if (ci)
			  {
			    TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapOpenPattern() init item `%s`", ci->get_name().c_str() );
			    ci->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
			    ci->send_cap_request( uiblockActionRead );
			  }
 			else if (cs)
			  {
			    TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapOpenPattern() init sheet `%s`",  uib->get_name().c_str() );
			    cs->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
			    cs->send_cap_request( uiblockActionRead );
			  }
 			else if (cp)
			  {
			    TR_DEBUG2 ( LWF_TOOL, BIT_10, 0, "PatToolApp::CapOpenPattern(%x) init patted `%s`", cp, cp->get_name().c_str() );
			    cp->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
			    cp->send_cap_request( uiblockActionRead );
			  }

		      }
		  }
		// if any dialogs are up, have them call their map functions...
		if ( GetAliasmapEditor()) GetAliasmapEditor()->Kick();
		if ( GetPinsEditor()) GetPinsEditor()->Kick();
		if ( GetDspEditor()) GetDspEditor()->Kick();
		if ( GetSyncEditor()) GetSyncEditor()->Kick();
		if ( GetDefaultsEditor()) GetDefaultsEditor()->Kick();
		if ( GetScanEditor()) GetScanEditor()->Kick();
		if ( GetMtdEditor()) GetMtdEditor()->Kick(); // 152038
#endif

		SetPatName(patName);

		pUndoData *undoo = GetUndo();  // clear undo for everyone
		if ( undoo )
		  {
		    undoo->ClearUndoList();
		    undoo->ClearRedoList();
		  }

		//set all the pattern editors to 0,0,0
		if(patternEditor)
		  {
		    patternEditor->RefreshDisplay();
		  }
	      }
	  }
	catch (exception& ee)
	  {
	    TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapOpenPattern() %s SEM[%d]",
			EV_NS(ee.what()), SharedMemory::Locked() );
	  }
	catch (...)
	  {
	    // it didnt work, this isnt going to happen...
	    TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapOpenPattern() cap operations gone wrong SEM[%d]",
			SharedMemory::Locked() );
	  }
      }
  }

  TR_DEBUG0( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapOpenPattern() start fill timer ");
  StartFillTimer();

}

 // reload the currently viewed pattern from the pattern object.
bool PatToolApp::ReloadPattern( bool force, int target_domain )
{
  //int got_temp_udig = FALSE;
  PatternEditor *patternEditor = GetPatternEditor();
  int modified = 0;
  std::string oldPatName;

  TR_DEBUG2 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::ReloadPattern  (%s)  SEM[%d]",
	      force?"force":"false",
	      SharedMemory::Locked() );

 if ( GetUpdateWSDone() > 0 )
    {
      //      printf ( "PatToolApp::ReloadPattern( %d, %d) GetUpdateWSDone() = %d is NOT done, aborting\n", force, target_domain, GetUpdateWSDone() );
      return false;
    }

 // printf ( "PatToolApp::ReloadPattern( %d, %d ) starting GetUpdateWSDone = %d \n", force, target_domain, GetUpdateWSDone() );
//   int bb=0;
//   for ( bb=0; bb<NumDomains(); bb++)
//     printf ( "PatToolApp::ReloadPattern( %d, %d )1 UWresult[%d] = %d\n", force, target_domain, bb, GetUpdateWS(bb) );

  PatternControl *pc = GetPatternControl();
  if  (pc)
    {
      modified = pc->GetModifiedIndicator(); // check all domains
      const char *wtfname = GetPatName();
      if ( wtfname )
	oldPatName = wtfname;
      if(modified)
	{
	  TR_DEBUG4( PATTERN_TOOL, BIT_2, 0, "PatToolApp::ReloadPattern (%s) %s is modified, pe=%x, SEM[%d]",
		     force?"force":"false",
		     oldPatName.c_str(),
		     patternEditor,
		     SharedMemory::Locked() );

	  if (!force)  // dont do this if there are user edits, unless the engineer knows better.
	    return false;
	}
    }

  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Reload pattern: " + oldPatName);

  ReloadWindow( force,false,false,false);  // 149542 force headers to clear

  /*got_temp_udig =*/ AttachExistingPattern( oldPatName.c_str() );

  int nn=0;
  for ( nn=0; nn<NumUiblock(); nn++ )
    {
      UIBlock *uib = GetUiblock( nn );
      if (uib)
	{
 	  CapPatted *cp = dynamic_cast <CapPatted *>(uib);
	  if ( cp && !cp->isCappatted() )
	    {
	      TR_DEBUG2 ( LWF_TOOL, BIT_10, 0, "PatToolApp::ReloadPattern(%x) init edded `%s`", cp, cp->get_name().c_str() );
	      cp->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
	      cp->send_cap_request( uiblockActionRead );
	    }

	}
    }

  UiblockToDomain ( GetTargetDomain() ); // load the dialog boxes to a specific domain

  SetPatName( oldPatName.c_str() );

  pUndoData *undoo = GetUndo();  // clear undo for everyone
  if ( undoo )
    {
      undoo->ClearUndoList();
      undoo->ClearRedoList();
    }

  // its very flashy - will this calm it down? betterish...still flashy
#if 0
  //set all the pattern editors to 0,0,0
  if(patternEditor)
    {
      patternEditor->RefreshDisplay();
    }
#endif

  TR_DEBUG0( PATTERN_TOOL, BIT_2, 0, "PatToolApp::ReloadPattern() start fill timer ");
  StartFillTimer();

  return true;
}

void PatToolApp::UiblockToDomain ( int domain_number )  // switch dialog blocks to a specific domain.
{
  // find these uiblocks
  // switch their internal domains to the wanted domain_number
  // send in an init & read
 int nn=0;
  for ( nn=0; nn<NumUiblock(); nn++ )
    {
      UIBlock *uib = GetUiblock( nn );
      if (uib)
	{
	  CapItem *ci = dynamic_cast <CapItem *>(uib);
	  CapSheet *cs = dynamic_cast <CapSheet*>(uib);
	  CapPatted *cp = dynamic_cast <CapPatted *>(uib);
	  if (ci)
	    {
	      ci->set_domain ( domain_number );
	      ci->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
	      ci->send_cap_request( uiblockActionRead );
	    }
	  else if (cs)
	    {
	      cs->set_domain ( domain_number );
	      cs->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
	      cs->send_cap_request( uiblockActionRead );
	    }
	  else if (cp && cp->isCappatted() )
	    {
	      cp->ChangeDomain (domain_number);
	      cp->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
	      cp->send_cap_request( uiblockActionRead );
	    }
	}
    }
  // if any dialogs are up,  then kick as a reward.
  if ( GetAliasmapEditor()) GetAliasmapEditor()->Kick();
  if ( GetPinsEditor()) GetPinsEditor()->Kick();
  if ( GetDspEditor()) GetDspEditor()->Kick();
  if ( GetSyncEditor()) GetSyncEditor()->Kick();
  if ( GetDefaultsEditor()) GetDefaultsEditor()->Kick();
  if ( GetScanEditor()) GetScanEditor()->Kick();
  // SPR 155394
  if( isMTDMode() )
  {
    if ( GetMtdEditor()) GetMtdEditor()->Kick();  // 152038
  }
}

// sbadalya 151312 03-20-2015
int PatToolApp::CapClonePattern(const char *cloneName)
{
    Cosmos::CapArea::Pointer loadingCap = GetCap();
    if(loadingCap)
    {
        TR_DEBUG2 ( PATTERN_TOOL, BIT_2, 0, "PatToolApp::CapClonePattern() loadingCap = %s, SEM[%d]",
                    (int)loadingCap.valid()?"valid":"invalid",
                    SharedMemory::Locked() );
    }

    if(cloneName && loadingCap && loadingCap.valid())
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction(std::string("Clone pattern: ") + (cloneName ?: ""));

        try
        {
            // loadingCap->setB("Verbose", true);

            string myc = cloneName;
            loadingCap->setS("pattern.clone.item", myc ); // attempt a clone of current pattern
            TR_DEBUG1 ( PATTERN_TOOL, BIT_5, 0, "PatToolApp::CapClonePattern() -> pattern.clone.item = `%s`", myc.c_str() );

            SharedMemory::lock shmLock;
            if(TR_FindSymbol(cloneName, EV_TI_PATTERN) != NULL)
            {
                return 0; //  clone succeeded
            }
        }
        catch (exception& ee)
        {
            TR_DEBUG2 ( PATTERN_TOOL, BIT_5, 0, "FAIL PatToolApp::CapClonePattern() %s SEM[%d]",
                        EV_NS(ee.what()), SharedMemory::Locked() );
        }
        catch (...)
        {
            // it didnt work, this isnt going to happen...
            TR_DEBUG1 ( PATTERN_TOOL, BIT_5, 0, "FAIL PatToolApp::CapClonePattern() cap operations gone wrong SEM[%d]",
                        SharedMemory::Locked() );
        }
    }

    return 1;
}

// sbadalya 151322 03-20-2015
void PatToolApp::CapRevertPattern()
{
    Cosmos::CapArea::Pointer loadingCap = GetCap();
    if(loadingCap)
    {
        TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapRevertPattern()  loadingCap = %s, SEM[%d]",
                    (int)loadingCap.valid()?"valid":"invalid", SharedMemory::Locked() );
    }

    if(loadingCap && loadingCap.valid())
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Revert pattern");

        try
        {
            std::string myp;
            loadingCap->setS("pattern.revert.item", myp);  // send it
        }
        catch (exception &ee)
        {
            TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapRevertPattern() fails, %s SEM[%d]",
                        EV_NS(ee.what()), SharedMemory::Locked() );
        }
        catch (...)
        {
            // it didnt work, this isnt going to happen...
            TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapRevertPattern() cap operations gone wrong SEM[%d]",
                        SharedMemory::Locked() );
        }
    }
}

void PatToolApp::CapUnloadPattern() // udig, really the close function..
{
  int modified = 0;
  const char *oldPatName = NULL;
  PatternEditor *patternEditor = GetPatternEditor();
  if(patternEditor)
    {
      // Warn user if there's something modified already open, then if
      // ok, open or create the new pattern
      modified = patternEditor->GetData()->IsModified();
      if(modified) {
	oldPatName = GetPatName();
	if(oldPatName == NULL || oldPatName[0] == '\0')
	  {
	    oldPatName = "the loaded pattern";
	  }
      }
    }

  if(modified && m_dialog.WarningDialog("Discard changes to %s?", 2,
					"Discard", "Cancel", oldPatName) != 0)
    {
      return; // cancel was chosen, do not honor the unload request.
    }

  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Unload pattern");

  // discard was chosen - complete close request

  AbortDialogs(False); // close any open dialogs

  Cosmos::CapArea::Pointer loadingCap = GetCap();

  if (loadingCap)
    TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapUnloadPattern()  loadingCap = %s, SEM[%d]",
		(int)loadingCap.valid()?"valid":"invalid",
		SharedMemory::Locked() );

  if ( loadingCap && loadingCap.valid() )
    {
      try
	{
	  // loadingCap->setB("Verbose", true);

	  string myp;
	  loadingCap->getS("pattern.load.item", myp ); // what did we get
	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapUnloadPattern() <- pattern.load.item = `%s`", myp.c_str() );
	  loadingCap->setS("pattern.unload.item", myp ); // attempt a clone of current pattern
 	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapUnloadPattern() -> pattern.unload.item = `%s`", myp.c_str() );
 	}
      catch (exception& ee)
	{
	  TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapUnloadPattern() %s SEM[%d]",
		      EV_NS(ee.what()), SharedMemory::Locked() );
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapUnloadPattern() cap operations gone wrong SEM[%d]",
		      SharedMemory::Locked() );
	}

      if ( isMTDMode() ) // 152653 mtd mode specific action
	{
	  int nn = 0; // swat the domains, editors
	  for ( nn=0; nn<NumDomains(); nn++)   // collect all the max vector counts in the editors
	    {
	      PatternEditor *pe = GetDomainPatternEditor( nn ); // 152653 change API for MTD project
	      if ( pe)
		{
		  if( pe && pe->GetData() )
		    pe->GetData()->SetPatternUnloaded();
		}
	    }
	  // clear the domain trappings too
	  PatternControl *pcx = GetPatternControl();
	  ClearDomainNames();
	  SetTargetDomain(0);
	  pcx->reconfigure_domains( NumDomains() );
	}
      else // single domain
	{
	  // unset pat loaded flag
	  PatternEditor *patternEditor = GetPatternEditor();
	  if( patternEditor && patternEditor->GetData() )
	    patternEditor->GetData()->SetPatternUnloaded();
	}
    }
  SetReloadPosition ( -1 ); // 155651 update pattern location after update workspace
  ClearWindow(true);  // dont ask about discarding, we already answered yes
  PatternControl *pec = GetPatternControl();
  if (pec)
    pec->SetPatName("");     // clear the name, it wasnt getting flushed
  UpdateStatus(""); // 151319 fix statusbat after close
  CheckMenuDimming(); // make it pretty
}

void PatToolApp::CapDeletePattern() // udig
{
  Cosmos::CapArea::Pointer loadingCap = GetCap();
  bool removed = false;

  if (loadingCap)
    TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapDeletePattern () loadingCap = %s, SEM[%d]",
		(int)loadingCap.valid()?"valid":"invalid",
		SharedMemory::Locked() );


  string myp;
  if ( loadingCap && loadingCap.valid() )
    {
      try
	{
	  // loadingCap->setB("Verbose", true);

	  loadingCap->getS("pattern.load.item", myp ); // what did we get
 	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapDeletePattern () <- pattern.load.item = `%s`", myp.c_str() );

          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Delete pattern: " + myp);
 	  loadingCap->setS("pattern.delete.item", myp ); // attempt a delete of current pattern
 	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapDeletePattern () -> pattern.delete.item = `%s`", myp.c_str() );

 	}
      catch (exception& ee)
	{
	  TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapDeletePattern() %s SEM[%d]",
		      EV_NS(ee.what()), SharedMemory::Locked() );
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapDeletePattern() cap operations gone wrong SEM[%d]",
		      SharedMemory::Locked() );
	}
    }

  PatternEditor *patternEditor = GetPatternEditor();
  if(patternEditor) {

      // This is a hack to see if the pattern was removed by the CAP call, The CAP call for delete
      // does not currently pass back the status. If the pattern was used in a burst the pattern will
      // not be deleted and the tool needs to know if it was so it can blank out the window and clean up.

      // When the return status is passed back, there is still a problem when deleting patterns that
      // are inherited by other PatternSetup objects. The call to delete the pattern prompts the user
      // to ask if they want to continue and delete the pattern and the inherited pattern in other PatternSetups.
      // The prompt is a problem because the CAP can timeout in the tool before the operation is complete
      // when this happens the tool will not know if the pattern has been delete or not. This needs to be
      // addressed by a general solution for the CAP interface.
 
      // 152745 removed shared memory hack, and subsituted a cap hack.
      string whatisloaded;
      try
	{
	  loadingCap->getS("pattern.load.item", whatisloaded ); // what did we get
 	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapDeletePattern ()2 <- pattern.load.item = `%s`",  whatisloaded.c_str() );
 	}
      catch (exception& ee)
	{
	  TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapDeletePattern()2 get loaded %s SEM[%d]",
		      EV_NS(ee.what()), SharedMemory::Locked() );
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::CapDeletePattern()2  get loaded cap operations gone wrong SEM[%d]",
		      SharedMemory::Locked() );
	}

      if (whatisloaded.empty()) removed = true;
      TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "PatToolApp::CapDeletePattern ()2 search for `%s` = %d", whatisloaded.c_str(), removed );
    
      if (removed) {
	  PatternData *patData = patternEditor->GetData();
	  if (patData) patData->SetPatternUnloaded(); // 152745 tell the patadata the pattern is gone, so menus will gray out
	  patternEditor->ClearWindow();
	  PatternControl *pec = GetPatternControl();
	  if (pec)
	    pec->SetPatName("");     // clear the name, it wasnt getting flushed
  	  ClearWindow();
	  UpdateStatus("");
	  CheckMenuDimming(); // make it prett
          MotifCommon::SetPrivacyLabel(m_patternControl->getPrivacyLabel(), false);
       }
      else
	  patternEditor->RefreshDisplay();      
  }

}


/// Get the name currently displayed in the Pattern: text field in the
/// window.  Must be freed by the caller with XtFree()
const char *PatToolApp::GetPatName()
{
  if (m_pattern_name.empty()) return NULL;
  return m_pattern_name.c_str();
}


/// Set the pattern name displayed in the window's pattern: text field
void PatToolApp::SetPatName(const char *name)
{
  TR_DEBUG2( PATTERN_TOOL, BIT_3, 0, "PatToolApp::SetPatName(%s) currently `%s`", name?name:"NULL", m_pattern_name.c_str() );
  SharedMemory::lock shmLock;
  if (name)
  {
      m_pattern_name = name;

      BaseSymbol *pat = TR_FindSymbol(name, EV_TI_PATTERN);
      if (pat)
          MotifCommon::SetPrivacyLabel(m_patternControl->getPrivacyLabel(), pat->GetDerivedPrivacy() == stgcore::Privacy::Private);
  }
  else
  {
      m_pattern_name.clear();
      MotifCommon::SetPrivacyLabel(m_patternControl->getPrivacyLabel(), false);
  }
}


bool PatToolApp::LeaveEditDialogs()
{
   return m_bLeaveEditDialogs;
}

// Cancel any current dialogs, regardless
// of what the user may have entered.
// 117814 2007-12-07 MEM
void PatToolApp::AbortDialogs(int leaveLogDialog )
{
    m_dialog.AbortDialog();
    m_bLeaveEditDialogs = false;
}

/// Re-generate the window title for a change in active site name
void PatToolApp::ResetWindowTitle()
{
    EV_SetToolTitle(XtWindow(m_appShell), XtDisplay(m_appShell),
                    "Pattern Tool", tr_sp->tshost, tr_sp->tcid,
                    EV_CURTP->GetProgNumber(), EV_CURTP->GetDisplayableSite());

}

void PatToolApp::UpdateStatus (const  char* string ) //86643 5/12/2004 VG
{
    if(idashboard)
        idashboard->SetMessage ( string );
}

void PatToolApp::AlertStatus (const  char* string ) //86643 5/12/2004 VG
{
    if(idashboard)
        idashboard->SetAlertMessage ( string );
}
//
// Exit the pattern tool, but first ask if there's modified data
//
void PatToolApp::Exit()
{
  TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "PatToolApp::Exit() m_senderid = %d, SEM[%d]",
	      m_senderid, SharedMemory::Locked() );

  PatternControl *pc = GetPatternControl();
  if  (pc)  // If the window contains modified data, ask first before dumping
    {
      if (  pc->GetModifiedIndicator() )  // check all domains
	if(m_dialog.WarningDialog("Discard changes to %s?", 2,
                                      "Discard", "Cancel", GetPatName()?GetPatName():"the loaded pattern") != 0)
                return;
    }

    if ( m_senderid > 0 ) { ev_remove_wnid_rec(m_senderid); m_senderid=0; } // remove control notify or get bad windows

  int nn=0;
  if (m_ae) delete m_ae; m_ae = NULL;
  if (m_pe) delete m_pe; m_pe = NULL;
  if (m_de) delete m_de; m_de = NULL;
  if (m_se) delete m_se; m_se = NULL;
  if (m_fe) delete m_fe; m_fe = NULL;
  if (m_ce) delete m_ce; m_ce = NULL;
  if (m_mtd) delete m_mtd; m_mtd = NULL;

  // this crashes, dont do it
  //  for ( nn=0; nn< m_uiblock.size(); nn++) { delete m_uiblock[nn]; m_uiblock[nn] = NULL; }
  //  m_uiblock.clear();

  if (m_global_headers)
    {
      delete m_global_headers;
      m_global_headers = NULL;
    }
  if (m_smpinfinder)
    {
      delete m_smpinfinder;
      m_smpinfinder = NULL;
    }
  if (m_smpinbfinder)
    {
      delete m_smpinbfinder;
      m_smpinbfinder = NULL;
    }
  if (m_smobjfinder)
    {
      delete m_smobjfinder;
      m_smobjfinder = NULL;
    }
   if( m_icons )
     {
       delete m_icons;
       m_icons = NULL;
     }
  if (m_patternControl)
    {
      delete  m_patternControl;
      m_patternControl=NULL;
    }


    //UnRegister before Exiting !!!
    tool_cleanup();

    exit(0);
}

/// change cursor to a watch
void PatToolApp::WatchCursor()
{
    if(watchCursor == None)
        watchCursor = XCreateFontCursor(XtDisplay(m_appShell), XC_watch);
    XDefineCursor(XtDisplay(m_appShell), XtWindow(m_appShell), watchCursor);
    XFlush( XtDisplay(m_appShell));
}

/// Clear watch cursor displayed when invoking enVision tools.
void PatToolApp::ResetCursor()
{
    XUndefineCursor(XtDisplay(m_appShell), XtWindow(m_appShell));
    XFlush( XtDisplay(m_appShell));
}

void PatToolApp::givePatDispFocus()
{
    PatternEditor * patternEditor = GetPatternEditor();
    if(patternEditor)
    {
        patternEditor->givePatDispFocus();
    }
}


AliasmapEditor *PatToolApp::GetAliasmapEditor()
{
  if ( m_ae == NULL )
    {
      m_ae = new AliasmapEditor( GetShell(), NULL, GetCap() );
    }
 return m_ae;
}

PinsEditor *PatToolApp::GetPinsEditor()
{
  if ( m_pe == NULL )
    {
      m_pe = new PinsEditor( GetShell(), NULL, GetCap() );
    }
  return m_pe;
}

DspEditor *PatToolApp::GetDspEditor()
{
  if (m_de == NULL )
    {
      m_de = new DspEditor( GetShell(), NULL, GetCap() );
    }
  return m_de;
}

SyncEditor *PatToolApp::GetSyncEditor()
{
  if (m_se == NULL )
    {
     m_se = new SyncEditor ( GetShell(), NULL, GetCap() );
    }
  return m_se;
}

DefaultsEditor *PatToolApp::GetDefaultsEditor()
{
  if ( m_fe== NULL )
    {
     m_fe = new DefaultsEditor ( GetShell(), NULL, GetCap() );
    }
  return m_fe;
}

ScanEditor *PatToolApp::GetScanEditor()
{
  if (m_ce == NULL )
    {
     m_ce = new ScanEditor( GetShell(), NULL, GetCap() );
    }
  return m_ce;
}

MtdEditor *PatToolApp::GetMtdEditor() // 152038
{
  if (m_mtd == NULL )
    {
     m_mtd = new MtdEditor( GetShell(), NULL, GetCap() );
    }
  return m_mtd;
}


udig_object_finder *PatToolApp::ObtainObjectFinder ( Widget parent  )
{
   if ( m_objfinder == NULL )
     {
       m_objfinder = new udig_object_finder ( parent );
       m_objfinder->SetPta ( this );
     }
   m_objfinder->ClearObjectNames();
   return m_objfinder;
}

udig_object_finder *PatToolApp::ObtainWfTableFinder(Widget parent)
{
     if (!m_wfTableFinder)
     {
         m_wfTableFinder = new udig_object_finder(parent);
         m_wfTableFinder->SetPta ( this );
     }
     m_wfTableFinder->ClearObjectNames();
     return m_wfTableFinder;
}

aliasmap_finder *PatToolApp::ObtainAliasMapFinder(Widget parent)
{
     if (!m_aliasMapFinder)
     {
         m_aliasMapFinder = new aliasmap_finder(parent);
         m_aliasMapFinder->SetPta(this);
     }
     return m_aliasMapFinder;
}


simp_smfinder *PatToolApp::ObtainSMPinfinder ( CapSheet *cash, int row, int col, const char *seed )
{
  if ( m_smpinfinder && cash )
    {
      // struct to manage the SM pin finder
      //  Widget m_shpinfinder->myPinFinder;
      //  Expr *m_shpinfinder->PinFinderExpr;

      m_smpinfinder->instigator = cash;
      m_smpinfinder->cell_row = row;
      m_smpinfinder->cell_col = col;

      if (seed) m_smpinfinder->seedstring = seed;
      else m_smpinfinder->seedstring.clear();

      // NOW we need the semaphore.
      {
	SharedMemory::lock shmLock;
	if ( m_smpinfinder ->PinFinderExpr == NULL ) //create it
	  {
	    m_smpinfinder->PinFinderExpr = new(BASE_SHMINFO) Expr();
	    m_smpinfinder->PinFinderExpr->FixType(EXPR_PIN);
	  }
	// only change this if it is valid.
	if (m_smpinfinder->PinFinderExpr->Change ( m_smpinfinder->seedstring.c_str() ))
	  {
	    // XmTextSetString(cd->constraintText, pins);
	  }
	m_smpinfinder->myFinder = enVision_pin_finder( cash->GetWidget(), m_smpinfinder->myFinder, m_smpinfinder->PinFinderExpr, (XtCallbackProc)PatToolApp::got_pins );
      }

      if (m_smpinfinder->myFinder) XtVaSetValues( m_smpinfinder->myFinder, XmNuserData, (void *)m_smpinfinder, NULL);

    }
  return m_smpinfinder;  // acesss to shard memory pinfinder
}

simp_smfinder *PatToolApp::ButtonSMPinfinder ( UDigDialog *parent, const char *seed, XtCallbackProc mycb )
{
  if ( m_smpinbfinder && parent )
    {
      // struct to manage the SM pin finder

      if (seed) m_smpinbfinder->seedstring = seed;
      else m_smpinbfinder->seedstring.clear();

      // NOW we need the semaphore.
      {
	SharedMemory::lock shmLock;
	if ( m_smpinbfinder ->PinFinderExpr == NULL ) //create it
	  {
	    m_smpinbfinder->PinFinderExpr = new(BASE_SHMINFO) Expr();
	    m_smpinbfinder->PinFinderExpr->FixType(EXPR_PIN);
	  }
	// only change this if it is valid.
	if (m_smpinbfinder->PinFinderExpr->Change ( m_smpinbfinder->seedstring.c_str() ))
	  {
	    // XmTextSetString(cd->constraintText, pins);
	  }
	m_smpinbfinder->myFinder = enVision_pin_finder( parent->GetForm(), m_smpinbfinder->myFinder, m_smpinbfinder->PinFinderExpr, (XtCallbackProc)mycb );
      }

      if (m_smpinbfinder->myFinder) XtVaSetValues( m_smpinbfinder->myFinder, XmNuserData, (void *)parent, NULL);

    }
  return m_smpinbfinder;  // acesss to shard memory pinfinder
}

//
simp_smfinder *PatToolApp::ObtainSMObjfinder ( CapSheet *cash, int row, int col, int objtype, const char *  )
{
  if ( m_smobjfinder && cash )
    {
      // struct to manage the SM finder
      m_smobjfinder->myEvtype = objtype;
      m_smobjfinder->instigator = cash;
      m_smobjfinder->cell_row = row;
      m_smobjfinder->cell_col = col;

      // NOW we need the semaphore.
      {
	SharedMemory::lock shmLock;
	m_smobjfinder->myFinder = enVision_object_list ( m_smobjfinder->myFinder, cash->GetWidget(), (ev_type)m_smobjfinder->myEvtype, (XtCallbackProc)PatToolApp::got_object );
      }
      if (m_smobjfinder->myFinder) XtVaSetValues( m_smobjfinder->myFinder, XmNuserData, (void *)m_smobjfinder, NULL);

    }
  return m_smobjfinder;  // acesss to shard memory pinfinder
}

void PatToolApp::RegisterUiblock ( UIBlock *blk )
{
  m_uiblock.push_back (blk);
}

int PatToolApp::NumUiblock() const
{
  return m_uiblock.size();
}

void PatToolApp::RemoveUiblock( Widget wid )
{
  for( size_t ii = 0; ii < m_uiblock.size(); )         // wacky way to remove item from vector
    if( m_uiblock[ii]->get_widget() == wid )           // without invalidating iterators
      {                                                // but does change the ordering
	m_uiblock[ii] = m_uiblock.back();
	m_uiblock.pop_back();
      }
    else
      ++ii;
}

UIBlock *PatToolApp::GetUiblock( int nn )
{
  TR_DEBUG2 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::GetUiblock(%d), SEM[%d]",
	      nn,
	      SharedMemory::Locked() );
  if ( nn>= 0 && nn< m_uiblock.size())
    return m_uiblock[nn];
  return NULL;
}

//name format is "resource" : "GenericAccess.pattern.dspref.table"
UIBlock *PatToolApp::GetUiblock( const std::string &name, int view, int target_domain )
{
  TR_DEBUG4 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::GetUiblock(%s,%d,%d), SEM[%d]",
	      name.c_str(), view, target_domain,
	      SharedMemory::Locked() );
  int nn=0;
  for ( nn=0; nn<NumUiblock(); nn++ )
    {
      UIBlock *uib = GetUiblock( nn );
      if (uib)
	{
	  TR_DEBUG7 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::GetUiblock(%s,%d,%d),  uib[%d] %s,%ld,%d",
		      name.c_str(), view, target_domain,
		      nn,  uib->get_name().c_str(), uib->get_view_handle(), uib->get_domain());

	  if ( uib->get_view_handle() == view || view == -1 ) // view number matches
	    {
	      std::string uibname = "GenericAccess.";
	      uibname.append( uib->get_name());
	      if ( strcasecmp( name.c_str(), uibname.c_str() ) == 0 )  // resource names match,
		{
		  return uib;
		}
	    }
	}
    }
  return NULL;
}


std::vector<std::string> &netsplit(const std::string &s, char delim, std::vector<std::string> &elems); // in support_dlogs.cpp
std::vector<std::string> netsplit(const std::string &s, char delim);  // in support_dlogs.cpp
void trim2(string& str);  // in support_dlogs.cpp

struct ptaction
{
  uiblockAction doact;  // action enum
  std::string   dores;  // name of resource
};


void PatToolApp::UiblockAction ( const std::string &str ) // 149542 perform actions after an update
{
  //decompose CSV string into actions
  std::vector <ptaction> mylist;
  TR_DEBUG2 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::UiblockAction ( %s), SEM[%d]",
	      str.c_str(),  SharedMemory::Locked() );

  // unwrap action CSV string into a list of tokens
  std::vector<std::string> mine = netsplit( str, ',');

  int nn=0;
  for ( nn=0; nn<mine.size(); nn+=2 )
    {
      trim2(mine[nn]);    // trim them, incase there is whitespace in the CSV
      trim2( mine[nn+1]);
      ptaction *ptact = new ptaction;
      ptact->doact = UIBlock::getAction ( mine[nn] ); // and convert them into a directly usable form
      ptact->dores = mine[nn+1];
      mylist.push_back ( *ptact );
    }

  for ( nn=0; nn<mylist.size(); nn++)
    {
      UIBlock *uib = GetUiblock( mylist[nn].dores );
      TR_DEBUG4 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::UiblockAction() directive[%d] %X = `%s`, action %d",
		  nn, uib, mylist[nn].dores.c_str(), mylist[nn].doact );
      if(uib) uib->onAction ( mylist[nn].doact );
    }
}

void PatToolApp::synchroscrollme ( int fromvector, int fromdomain )   // 152653 mock close coupled scroll
{
  //  printf ( "PatToolApp::synchroscrollme ( %d, %d ) doms = %d\n", fromvector,fromdomain, NumDomains() );

  if ( isMTDMode() ) // 152653 mtd mode specific action
    {
      int mygroup = GetDomainGroup(fromdomain);   // go and generate the "frame" vectors for the rest of the closely coupled group
      int nn=0, myvec = 0;

      PatternEditor *pem = GetDomainPatternEditor(fromdomain); // 152653 change API for MTD project
      if ( pem)
	{
	  if ( pem->GetLinkState() == false )
	    {
	      for ( nn=0; nn<NumDomains(); nn++) // there should no linking going on...
		{
		  if ( GetDomainGroup(nn) == mygroup ) // were in the mygroup
		    {
		      SetDomainScrollTo ( nn, -1 ); // unlink them
		    }
		}
	      return;
	    }
	}

      std::vector <int> maxvecs;
      for ( nn=0; nn<NumDomains(); nn++)   // collect all the max vector counts in the editors
	{
	  myvec = 0;
	  PatternEditor *pe = GetDomainPatternEditor( nn ); // 152653 change API for MTD project
	  if ( pe)
	    {
	      PatternData *pd = pe->GetData();
	      if (pd)
		{
		  myvec = pd->NVectors();
		}
	    }
	  maxvecs.push_back( myvec);
	}

      float gotit = (((float) fromvector / (float)maxvecs[fromdomain]) );  // convert vector to percentage in pattern


      //in reality, we really only need to calc the from and to domain numbers, but its just as easy to gen them all.

      for ( nn=0; nn<NumDomains(); nn++) // now fill in the calc'd values in the group, and whack the rest.
	{
	  myvec = 0;
	  if ( GetDomainGroup(nn) == mygroup && nn != fromdomain ) // were in the group, and not ourself
	    {
	      myvec = (int) ((float)maxvecs[nn] * gotit ); // calc vector in this domain
	      SetDomainScrollTo ( nn, myvec );  // for locked scrolling
	      //	      printf ( "PatToolApp::synchroscrollme (%d,%d) domain[%d] scrollto[%d]\n", fromvector, fromdomain, nn, myvec );
	    }
	  else if ( nn == fromdomain ) // for the instigator, just plug in the current data
	    {
	      SetDomainScrollTo ( nn, fromvector );  // for locked scrolling
	      //     printf ( "PatToolApp::synchroscrollme (%d,%d) domain[%d] set scrollto[%d]\n", fromvector, fromdomain, nn, fromvector );
	    }
	  else if ( GetDomainGroup(nn) != mygroup ) // for outsiders, reset it
	    {
	      SetDomainScrollTo ( nn, -1 );  // for locked scrolling
	    }
	}
    }
}


// trigger mechanism to check if there are vectors mapped into
// the tilv (rangemap/patbuf) area based on the newposition in
// a pattern widget and uiblock servant. 1/24/13 VG
void PatToolApp::PositionMediator ( Widget widget, int newposition )  // declares a view is looking at a new position
{
  // search the uiblocks until we match widget
  // Widget CapPatted::get_widget() const { return m_widget; }

  int nn=0;
  for ( nn=0; nn<NumUiblock(); nn++ )
    {
      UIBlock *uib = GetUiblock( nn );
      if (uib)
	{
	  TR_DEBUG4 ( PATTERN_TOOL, BIT_28, 0, "PatToolApp::PositionMediator(%X,%d) block[%d] wid = %X ",
		      widget, newposition,  nn,  uib->get_widget() );
	  if ( uib->get_widget() == widget )
	    {
	      CapPatted *cp = dynamic_cast <CapPatted *>(uib);
 	      if (cp)
		{
		  TR_DEBUG3( PATTERN_TOOL, BIT_28, 0, "PatToolApp::PositionMediator(%X,%d) cp=%X",
			      widget, newposition, cp );

		  if (cp->GetNowVector() != newposition)
		    {
		      cp->SetNowVector ( newposition );

		      // if ( cp->FillService() )
		      StartFillTimer();
		    }
		}
	      return;
	    }
	}
    }
}


void PatToolApp::SetReloadPosition ( int topvector ) ///< set position to scroll to onreload
{
  m_reload_vector_pos = topvector;
}

int PatToolApp::GetReloadPosition () const ///< get position to scroll to onreload
{
  return m_reload_vector_pos;
}

bool PatToolApp::isMTDMode() const // 152653  draw clear some lines
{
  if ( m_domaininfo.size() > 1 ) return true;
  return false;
}

int PatToolApp::NumDomains() const //152038 number of domain names
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::NumDomains() = %d",
	      m_domaininfo.size() );
  return m_domaininfo.size();
}

void PatToolApp::ClearDomainNames()   //152038 clears domain names
{
  //  printf ( "ClearDomainNames() %s:%d\n", __FILE__, __LINE__ );

  m_domaininfo.clear();
  // tell the PatternControl to loose some domains.
  if (m_patternControl)
    m_patternControl->RemovePatternEditors ();
}

void PatToolApp::AddDomainName ( int domain_number, const std::string &name, int group_number, int domain_ratio )  //152038 push in domain names.
{

  if ( domain_number >= 0 && domain_number < m_domaininfo.size() )
    m_domaininfo[domain_number].Name = name;
  else
    {
      DomainInfo *di = new DomainInfo;
      di->Name = name;
      di->Group = group_number;
      di->Ratio = domain_ratio;
      di->ScrollTo = -1;
      m_domaininfo.push_back(*di);
    }

  // tell the PatternControl to add a domain.
  if (m_patternControl)
    {
      PatternEditor *pe = m_patternControl->GetDomainPatternEditor (domain_number);
      if (pe == NULL)
	m_patternControl->AppendPatternEditor ( domain_number );
    }
}

void PatToolApp::PatToolApp::GetDomainName( int index, std::string &name )  //152038 return a domain name
{
  name.clear();
  if (index >=0 && index < m_domaininfo.size() )
    {
      name = m_domaininfo[index].Name;
    }
}

int PatToolApp::GetDomainGroup( int index )  //152038 return a domain group number
{
  if (index >=0 && index < m_domaininfo.size() )
    {
      return m_domaininfo[index].Group;
    }
  return -1;
}

void PatToolApp::SetDomainScrollTo ( int index, int value ) // for locked scrolling
{
  if ( index >=0 && index < m_domaininfo.size() )
    {
        m_domaininfo[index].ScrollTo = value;
    }
}

int PatToolApp::GetDomainScrollTo ( int index )  // for locked scrolling
{
  if (index >=0 && index < m_domaininfo.size() )
    {
      return m_domaininfo[index].ScrollTo;
    }
  return -1;
}

void PatToolApp::SetTargetDomain ( int target )   //152038 set target domain index
{
  TR_DEBUG2 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::SetTargetDomain(%d) was  %d",
	      target, m_target_domain );

  if ( target > -1 && target < NumDomains() )
    {
      m_target_domain = target;
    }
  else
    {
      m_target_domain = 0;
    }

}

int PatToolApp::GetTargetDomain() const   //152038 get target domain index
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_3, 0, "PatToolApp::GetTargetDomain() = %d",
	       m_target_domain );
  return m_target_domain;
}

PatternEditor *PatToolApp::SwitchToUndoDomain ( bool undo_or_redo ) // 152653
{
  // in MTD we'll have to switch to the right domain editor 152653
  if ( isMTDMode() ) // 152653 mtd mode specific action
    {
      PatternEditor *pecurrent = GetPatternEditor();
      PatternEditor *peundo = NULL;
      PatternEditor *peredo = NULL;
      //PatternData *pd = NULL, *pu = NULL, *pr = NULL;

      pUndoData *undo = GetUndo();
      int nn=0;

      /*if (pecurrent) pd = pecurrent->GetData();
      if ( undo )
	{
	  pu = undo->GetUndoEditor();
	  pr = undo->GetRedoEditor();
	}*/
//       printf ( "PatToolApp::SwitchToUndoDomain (%d) target[%d] pecurrent=%p,[%p],  peundo[%p],  peredo[%p]\n",
// 	       undo_or_redo, GetTargetDomain(), pecurrent, pd, pu, pr );


      for ( nn=0; nn< NumDomains(); nn++)
	{
	  PatternEditor *pe = GetDomainPatternEditor(nn); // search the editors
	  if (pe)
	    {
	      PatternData *pdd = pe->GetData(); // returns the Editor's pattern data pointer
	       if (pdd)
		 {
//      printf ( "PatToolApp::SwitchToUndoDomain (%d) domain[%d] pe=%p,%p,  peundo=%p, peredo=%p\n",
// 	      undo_or_redo, nn, pe, pdd, pu, pr );
 		   if ( ( undo_or_redo && pdd == undo->GetUndoEditor() )  // it is an undo match
			|| ( !undo_or_redo && pdd == undo->GetRedoEditor()) ) // it is a redo match
		     {
		       if ( nn != GetTargetDomain() ) // we have to switch
			 {
			   GetPatternControl()->select_domain_tab ( nn, true );
			   pe->givePatDispFocus();
			 }
		       return pe;
		     }
		 }
	    }
	}
    }
  return GetPatternEditor();
}

void PatToolApp::StartUpdateWS()  // 152653 start collecting votes for whether UpdateWorkspace is done.
{
  int nn = 0;
  for ( nn=0; nn< m_domaininfo.size(); nn++)
    {
      m_domaininfo[nn].Updatews = 0;
    }
}

void PatToolApp::SetUpdateWS ( int domain, int result )  // set results
{
  if ( domain >=0 && !m_domaininfo.empty() && domain < m_domaininfo.size() )
    {
      m_domaininfo[domain].Updatews = result;
    }
}

int PatToolApp::GetUpdateWS ( int domain ) const  // domains updatews result, 0 = pass, >0 is the number of fails in the domain.
{
   if ( domain >=0 && !m_domaininfo.empty() && domain < m_domaininfo.size() )
    {
      return m_domaininfo[domain].Updatews;
    }
  return 0;
}

int PatToolApp::GetUpdateWSDone() const  // has update workspace for all doamins completed?
{                                        // 0 = all passed
  int nn = 0;
  int votes = 0;
  for ( nn=0; nn< m_domaininfo.size(); nn++)
    {
      votes += m_domaininfo[nn].Updatews;
    }
  return votes;
}


/// Application wide/global call backs

//
// Pattern window close callback
//
static void exitCB(Widget, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Close PatternTool");
    PatToolApp *patApp = (PatToolApp *)clientData;
    if(patApp == NULL){
        return;
    }

    patApp->Exit();
}


void PatToolApp::cap_comment_dialog( Widget parent ) // 151325 main api for object comment
{
  if ( m_comment_widget  == NULL ) // create message box if not initialized, otherwise just show it.
    {
      m_comment_widget  = XmCreateMessageDialog( parent, (String)"commentDialog", NULL, 0 );  // create dialog
      XtUnmanageChild( XmMessageBoxGetChild(  m_comment_widget, XmDIALOG_HELP_BUTTON));  // dump the things that are
      XtUnmanageChild( XmMessageBoxGetChild(  m_comment_widget, XmDIALOG_MESSAGE_LABEL )); // not needed
      XtUnmanageChild( XmMessageBoxGetChild(  m_comment_widget, XmDIALOG_SYMBOL_LABEL ));     // in the dialog.
      Widget comment_text = XmCreateScrolledText (  m_comment_widget, (String)"commentText", NULL, 0 ); // create multiline text
     XtManageChild ( comment_text ); // manage it so  the user can see it...
     XtAddCallback (  m_comment_widget, XmNokCallback, (XtCallbackProc)PatToolApp::cap_comment_ok, (XtPointer)comment_text );
     XtAddCallback (  m_comment_widget, XmNmapCallback, (XtCallbackProc)PatToolApp::cap_comment_map, (XtPointer)comment_text );
    }
  XtVaSetValues ( m_comment_widget, XmNuserData, (XtPointer)this, NULL );  // assign pointer every time
  XtManageChild ( m_comment_widget );   // make the comment dialog box show up on request
}

void PatToolApp::cap_comment_map ( Widget comment_dialog, XtPointer client_data, XmAnyCallbackStruct * ) // 151325
{
  Widget mytext = (Widget)client_data;
  PatToolApp *pta = NULL;
  std::string myp;

  XtVaGetValues ( comment_dialog, XmNuserData, &pta, NULL );  // extract pta from widget user data

  Cosmos::CapArea::Pointer loadingCap = pta->GetCap();  //use cap for object access
  if (loadingCap && loadingCap.valid() )
    {
      try
	{
	  loadingCap->getS("pattern.comment.item", myp ); // what did we get ?
	}
      catch (exception& ee)
	{
	  TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::cap_comment_map() fails, %s SEM[%d]",
		      EV_NS(ee.what()), SharedMemory::Locked() );
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::cap_comment_map() cap operations gone wrong SEM[%d]",
		      SharedMemory::Locked() );
	}
    }
  if (mytext)  // take the string and stuff it into the text widget
    XmTextReplace( mytext, (XmTextPosition)0, XmTextGetLastPosition(mytext),
		   (char*)myp.c_str() );
}

void PatToolApp::cap_comment_ok ( Widget comment_dialog, XtPointer client_data, XmAnyCallbackStruct * )  // 151325
{
  Widget mytext = (Widget)client_data;
  PatToolApp *pta = NULL;
  std::string myp;
  XtVaGetValues ( comment_dialog, XmNuserData, &pta, NULL );  // extract pta from widget user data

  char* str = XmTextGetString( mytext ); // get resulting comment from text widget
  if( str )
    {
      myp = str;
      XtFree( str );
    }

  Cosmos::CapArea::Pointer loadingCap = pta->GetCap();  //use cap for object access
  if (loadingCap && loadingCap.valid() )
    {
      try
	{
	  loadingCap->setS("pattern.comment.item", myp );  // send it
	}
      catch (exception& ee)
	{
	  TR_DEBUG2 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::cap_comment_ok() fails, %s SEM[%d]",
		      EV_NS(ee.what()), SharedMemory::Locked() );
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1 ( LWF_TOOL, BIT_5, 0, "FAIL PatToolApp::cap_comment_ok() cap operations gone wrong SEM[%d]",
		      SharedMemory::Locked() );
	}
    }
}

void PatToolApp::updateAccessDisplay()
{
    PatternEditor *pEditor = GetPatternEditor();
    if (pEditor)
    {
        std::string patName = GetPatName();
        if (isAccessible)
        {
            pEditor->Show();
            if (pEditor->GetData())
                pEditor->GetData()->SetPatternLoaded();
            UpdateStatus("");
        }
        else
        {
          pEditor->Hide();
          if (pEditor->GetData())
              pEditor->GetData()->SetPatternUnloaded();
          std::string status = "Object is set to Private and is not viewable " + (!patName.empty() ? patName : "");
          UpdateStatus(status.c_str());
        }
        // after "loading" or "unloading" of pattern, update Menu items to be selectable or not
        CheckMenuDimming();
    }
}