////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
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
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    main.c for the details.  -- Mark
//
// This file contains code for per-window data and operations.  The PatToolApp
// object contains most of the global data for the tool, and handles the main
// window and minor auxiliary dialogs.
//
// The concept of per-window bears some explaining.  Currently, no EnVision
// tools are multi-window.  If you want to open more than one window, you run
// a second copy of the tool.  Because it's very difficult to go back and add
// reentrancy later (or more likely, my own irrational aversion towards
// non-reentrant code), I organized the data such that if someone were to want
// to convert it to display multiple windows, it could still be done.
//

#include <stdio.h>
#include <unistd.h>
#include <glob.h>
#include <errno.h>
#include <X11/Intrinsic.h>
#include <X11/Shell.h>
#include <X11/cursorfont.h>
#include <Xm/Xm.h>
#include <Xm/Form.h>
#include <Xm/PanedW.h>
#include <Xm/PanedWP.h>
#include <Xm/RowColumnP.h>
#include <Xm/Text.h>
#include <Xm/LabelG.h>
#include <Xm/PushBG.h>
#include <Xm/ArrowBG.h>
#include <Xm/ScrollBar.h>
#include <Xm/MessageB.h>
#include <Xm/DialogS.h>
#include <tr_typedefs.h>
#include <ev_motif_common.hxx>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include "pt.hxx"
#include "patData.hxx"
#include "window.hxx"
#include "menu.hxx"
#include <object_load.hxx>
#include <Source_Selection.hxx>
#include <sstream>
#include <string>

#define VALIDATE_INTERVAL 700     // 152249 interval to wait for a servant validation scenerio 800
#define NONVALIDATE_INTERVAL  1   // 152249 interval when no waiting is necessary

/* XPM */
static const char * dirty3_xpm[] = {
"12 24 34 1",
"       c None",
".      c #391A1A",
"+      c #411919",
"@      c #451919",
"#      c #3D1919",
"$      c #641616",
"%      c #811414",
"&      c #871414",
"*      c #6E1515",
"=      c #501818",
"-      c #331A1A",
";      c #5E1717",
">      c #A01111",
",      c #CC0E0E",
"'      c #D30D0D",
")      c #B11010",
"!      c #751515",
"~      c #421919",
"{      c #3A1A1A",
"]      c #771515",
"^      c #C60E0E",
"/      c #EE0B0B",
"(      c #F20B0B",
"_      c #D90D0D",
":      c #921313",
"<      c #4D1818",
"[      c #321A1A",
"}      c #441919",
"|      c #281B1B",
"1      c #401919",
"2      c #6F1515",
"3      c #521717",
"4      c #431919",
"5      c #481919",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"    .+@#    ",
"   +$%&*=   ",
"  -;>,')!~  ",
"  {]^/(_:<  ",
"  .]^/(_:<  ",
"  [;>,')!}  ",
"  |1$%&23   ",
"    .45+    ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            "};


const  char * PatTypeNames[] = {"DPM", "CPM", "BASE", "KAP", "GEN"};
const int NUM_PAT_TYPE_NAMES = sizeof(PatTypeNames)/sizeof(char*);

int patternGroupChange = TRUE;
XtIntervalId validateTimer = 0; // 152249 timer for decoupled validate function
XtIntervalId updateTimer = 0; // 152249 timer for decoupled update workspace function
static int wait_for_validate = VALIDATE_INTERVAL;  // 152249 interval to wait for a validate to complete, start at 800 for initial conditions.

static void dirArrowCB(Widget w, XtPointer clientData, XtPointer callData);
static void focusCB(Widget w, XtPointer clientData, XtPointer callData);
void modifiedCB(int vector, int nVectorsInserted, int nVectorsDeleted,
                int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
                int nCharsDeleted, int nCharsRestyled, const char *deletedText, const void *cbArg);
static void setPaneDesiredHeight(const Widget w, const int height);
static void overrideBBTranslations(Widget w);
void UpdateStatus (const char* string ); //86643 5/12/2004 VG
void AlertStatus (const  char* string ); //86643 5/12/2004 VG
void validateCB( const void *cbArg );

#include <motif_common.hxx>
//extern EV_Comm *ParentComm;


///
/// This routine kludges around an awful design flaw in Motif, that you can't
/// stop the bulletin-board widget from installing it's own translations for
/// return and cancel on its child widgets.  There should be a way to tell the
/// bulletinBoard (via form) widget not to install these translations, but the
/// method it seems to use, appears to install them blindly on any widget
/// which is not an XmText.
///
static void overrideBBTranslations(Widget w)
{
  static XtTranslations table = NULL;
  static const char *translations =
    "Shift Ctrl<KeyPress>Return: insert_comment(\"before\")\n\
	 Ctrl<KeyPress>Return: insert_comment()\n\
	 Shift <KeyPress>Return: insert_vector(\"before\")\n\
	 <KeyPress>Return: insert_vector()\n\
	 <KeyPress>osfCancel: process_cancel()\n";

  if (table == NULL)
    table = XtParseTranslationTable(translations);
  XtOverrideTranslations(w, table);
}


//
/// Called when the direction arrow is pressed
//
static void dirArrowCB(Widget w, XtPointer clientData, XtPointer)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "dirArrowCB()" );
  unsigned char arrowDir = ' ';
  XtVaGetValues(w, XmNarrowDirection, &arrowDir, NULL);		// 32_to_64_porting
  unsigned char newArrowDir = arrowDir == XmARROW_RIGHT ?
    XmARROW_DOWN : XmARROW_RIGHT;
  ((PatternControl *)clientData)->SetTabDir(newArrowDir == XmARROW_DOWN);

  PatternEditor * patternEditor = ThePatApp->GetPatternEditor();
  if (patternEditor)
    {
      patternEditor->SetTabDir(newArrowDir == XmARROW_DOWN); // 119117 04-04-2008 AE
    }

  ThePatApp->givePatDispFocus();
}

//
/// Called when one of the pattern display widgets in the window
/// gets the input focus
//
static void focusCB(Widget w, XtPointer clientData, XtPointer)
{
  // Record which window pane last had the keyboard focus
  PatternEditor *window = (PatternEditor *)clientData;

  //  printf ( "focusCB ( %s ) pe = %p\n", XtName(w), window );

  window->SetLastFocus(w);
}


//
/// Called when the user makes a modification to the pattern displayed in
/// the window
//
void modifiedCB(int vector, int nVectorsInserted, int nVectorsDeleted,
                int nVectorsRestyled, int inField,
                int fieldPos, int nCharsInserted,
                int nCharsDeleted, int nCharsRestyled,
                const char *deletedText, const void *cbArg)
{
  TR_DEBUG10( PATTERN_TOOL, BIT_20, 0, "modifiedCB (V%d, %d,%d,%d, F%d,%d C%d,%d,%d, `%s` )",
	      vector,
	      nVectorsInserted, nVectorsDeleted, nVectorsRestyled,
	      inField, fieldPos,
	      nCharsInserted, nCharsDeleted, nCharsRestyled,
	      deletedText?deletedText:"NULL" );

  ((PatternEditor *)cbArg)->handleModify(vector, nVectorsInserted, nVectorsDeleted,
					 nVectorsRestyled, inField, fieldPos,
					 nCharsInserted, nCharsDeleted,
					 nCharsRestyled, deletedText);
}

//
/// Called when the user makes a modification to the pattern displayed in
/// the window
//
void validateCB( const void *cbArg )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "validateCB (%X)", cbArg );

  PatternEditor *ed = (PatternEditor *)cbArg;
  if (ed)
    {
      CapPatted *cpx = ed->GetDataPort( ed->GetLastFocus() );
      if ( cpx )
	{
	  cpx->RequestValidation();
	}
    }
}

//
/// Paned windows are impossible to adjust after they are created, which makes
/// them nearly useless for any application which needs to dynamically
/// adjust the panes, unless you tweek some private data to overwrite the
/// desired and minimum pane heights which were set at creation time.  These
/// will probably break in a future release of Motif because of dependence on
/// private data.
//
static void setPaneDesiredHeight(const Widget w, const int height)
{
  ((XmPanedWindowConstraintPtr)w->core.constraints)->panedw.dheight = height;
}



//  152249 validate before updateworkspace implementation
void decoupled_validate(XtPointer, XtIntervalId *)
{
  if ( ThePatApp )
    {
      int nd = ThePatApp->NumDomains(); // for MTD patterns this number is correct.
      if( nd == 0 ) nd = 1; // for SDM patterns, they are counted as having 0 domains, but for a loop, they need to have 1.

      wait_for_validate = 0; // init
      int nn = 0; // 152653 walk thur domains
      for ( nn=0; nn<nd; nn++)
	{
	  PatternEditor *ed = ThePatApp->GetDomainPatternEditor(nn);
	  if (ed)
	    {
	      CapPatted *cpx = ed->GetDataPort( ed->GetLastFocus() );
	      if ( cpx )
		{
		  PatternData *patData = ed->GetData();
		  if (patData)
		    {
		      int nov = patData->NumToValidate();   // any pending validates on this vector ?
		      int gef = patData->GetEditedField();  // any edits in the current field ?
		      if ( nov > 0 || gef > -1 )  // if there has been any editing activities, create a validate request
			{
			  patData->AddToValidate ( patData->GetCPosV(), patData->GetCPosF() );
			  TR_DEBUG6( PATTERN_TOOL, BIT_20, 0, " decoupled_validate() domain[%d] at vector %d, field %d, editedfield = %d, numtovalidate = %d, %d\n",
				     nn, patData->GetCPosV(), patData->GetCPosF(), gef, nov, patData->NumToValidate() );
			}
		    }

		  int rgot = cpx->RequestValidation();  // force a line validate to happen anyway
		  if ( rgot > 0 )  // we are asking the servant to validate something
		    {
		      wait_for_validate += VALIDATE_INTERVAL;  // wait 800ms for the action to complete ... per domain
		    }
		  else wait_for_validate += NONVALIDATE_INTERVAL; // no need to wait, nothing needed validation
		}
	    }
	}
      //   printf ( "decoupled_validate() domains[%d] wait_for_validate = %d\n", ThePatApp->NumDomains(), wait_for_validate );
    }
}

//  152249 update workspace implementation
// 1.MTD compatible UpdateWorkspace.
void decoupled_updateworkspace(XtPointer, XtIntervalId *)
{

  //  2. wait for completion of domain validations
  //  how?

  PatternEditor *ed1 = ThePatApp->GetDomainPatternEditor(DOMAIN_ZERO);
  if (ed1) // check global ops on the 1st domain.
    {

      //  3. do global check for pattern loaded
      if (!ed1->GetData()->PatternLoaded())
	{
	  XBell(XtDisplay(ThePatApp->GetShell()), 0);
	  return;
	}


      //  4. do global check for other tool editing same pattern
      int badpid = ed1->SemOtherEditChecker(); // 151643 returns pid of offending tool or 0 for all clear
      if ( badpid > 0 )                   // and include more information to the user.
	{
	  std::string question = "Another PatternTool (pid ";
	  stringstream sint;
	  sint << badpid;
	  question.append(sint.str());
	  question.append( ") has edits for the same pattern. Do you want to continue and\n" );
	  question.append( "lose those edits or cancel this update workspace operation?" );
	  if(ThePatApp->GetDialog()->QuestionDialog( question.c_str(), 2, "Continue", "Cancel") != 0)
	    {
	      return;
	    }
	}
    }
  int nd = ThePatApp->NumDomains();
  if( nd == 0 ) nd = 1; // for SDM patterns, they are counted as having 0 domains, but for a loop, they need to have 1.

  //  5. do per domain update workspaces
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "decoupled_updateworkspace = %X", ThePatApp );
  ThePatApp->StartUpdateWS();  // flag out intent to update the workspace
  int nn = 0; // 152653 walk thur domains
  int isfail = 0;
  std::vector <std::string> uw_results;
  uw_results.resize (nd +1 );

  for ( nn=0; nn<nd; nn++)
    {
      PatternEditor *ed = ThePatApp->GetDomainPatternEditor(nn);
      if (ed)
	{
	   isfail += ed->UpdateWorkspace(uw_results);
	}
    }

  if (isfail == 0) // 155651 update pattern location after update workspace
    {
      int vector = -1, field = -1, pos = -1;
       PatternEditor *current = ThePatApp->GetDomainPatternEditor ( ThePatApp->GetTargetDomain() );  
       if ( current )
	 {
	   current->PatternGetCursorPos( current->GetLastFocus(), &vector, &field, &pos);
	   ThePatApp->SetReloadPosition( vector);
	   TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "decoupled_updateworkspace, set reload vector = ", vector );
	 }
    }

  //  6. if any fail, produce a single error report (and dialog).
  if ( isfail > 0 )
    {
      std::string message_buffer;
      for ( nn=0; nn<nd; nn++)
	{
	  message_buffer += uw_results[nn];
	  message_buffer += "\n";
	}
      message_buffer += "Review errors with the Search menu Next Error and Previous error options.";

      ThePatApp->GetDialog()->WarningDialog(message_buffer.c_str(), 1, "Dismiss"); //NestableWarningDialog was WarningDialog
    }
  else //  7. if all pass, do post processing.
    {
      if ( ThePatApp->GetUpdateWSDone() ) // the process worked for all domains
	{                                 // do the final cleanup
	  PatternControl *pec = ThePatApp->GetPatternControl();
	  if (pec) pec->SetModifiedIndicator(False);
	  ThePatApp->ClearUndoList();  // 152653 clears the global undo,redo
	  ThePatApp->CheckMenuDimming();
	} // if its not done, some domains may be in a failed state fyi.
    }
}


// these two functions are decoupled from the button callback so that they can
// do asynchronous actions , since the validate has the potential to do a round
// trip servant call, which can not be straight line code. Then if validate is
// called, the update workspace must be delayed until the round trip validate
// has finished.  This is annoying the users that believe the patterntool still
// validates when you enter the data, whereas UDIG validates once you move to
// another line. 152249
void do_decoupled_validate()
{
  validateTimer = XtAppAddTimeOut( XtWidgetToApplicationContext(ThePatApp->GetShell()),
				   NONVALIDATE_INTERVAL,
				   (XtTimerCallbackProc) decoupled_validate,
				   NULL );
}


// 152249 decoupled update workspace, with a delay control.
void do_decoupled_updateworkspace()
{
  updateTimer = XtAppAddTimeOut( XtWidgetToApplicationContext(ThePatApp->GetShell() ),
				 wait_for_validate,
				 (XtTimerCallbackProc) decoupled_updateworkspace,
				 NULL );
}









/////////////////////////////////////////////////////////////////////////////////////////////
///
///                  P A T T E R N     E D I T O R - - -  b a s e  c l a s s
///
/// the patternedit widget and scrollbars
/////////////////////////////////////////////////////////////////////////////////////////////

PatternEditor::PatternEditor( PatternControl * controller,    /// the control (top) area of the tool
			      Cosmos::CapArea::Pointer mycap, // cap pointer
			      int domain_number )  // domain number, 0 based
:  _control(controller),
   m_BGMenus(NULL),
   _editorForm(NULL),                   //  the editors all share this one form from PatternTool
   m_replaceDialog(NULL),               // Find/replace dialog data // 119401 06-03-2008 AE - removed obsolete m_numTypeMenuItems
   m_patData("editor", domain_number),	//  Access to the pattern data
   m_splitPane(0),		    	//  Paned win. for splitting text area
   m_patDispPanes(),     	         // patDisp widgets of each pane
   m_nPanes(0),		                //  Number of panes
   m_lastFocus(0), 		    	//  The last pane to have kbd. focus
   m_lastSelType(0),	    	    	//  Used for detecting selection change for dimming/undimming menus
   m_ignoreMod(false),	    	    	// If true, do not record the next modify callback for undo.
   m_capData(),                         // array of cap data source for header and vector data
   m_object_finder(NULL),               // next gen object finder
   m_cap (mycap),                       // next gen data source
   m_domain (domain_number)             /// domain number for this editor
{
  TR_DEBUG3( PATTERN_TOOL, BIT_20, 0, "PatternEditor::PatternEditor(ctrl = %p, domain = %d) ctor %p  ",
	     controller,  domain_number, this );

  if (controller)
    _editorForm = controller->getEditorForm();

  // set everything empty
  int nn = 0;
  for ( nn=0; nn<MAX_PANES; nn++) m_patDispPanes[nn] = 0;

  // Create paned window to manage split window behavior
  m_splitPane = XtVaCreateManagedWidget("pane", xmPanedWindowWidgetClass, _editorForm,
					XmNmarginWidth, 0,
					XmNmarginHeight, 0,
					XmNseparatorOn, False,
					XmNspacing, 0,
					XmNleftAttachment, XmATTACH_FORM,
					XmNtopAttachment, XmATTACH_FORM,
					XmNrightAttachment, XmATTACH_FORM,
					XmNbottomAttachment, XmATTACH_FORM,
					XmNbottomOffset, 0,
					NULL);		// 32_to_64_porting
  m_BGMenus = createBGMenus();

  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "(former) UDIGPatternEditor::UDIGPatternEditor() ctor content" );

  // Create one pane
  m_patDispPanes[0] = createPatDispForm(0, domain_number);
  m_nPanes = 1;

  // Give the pattern display area initial focus
  XtVaSetValues(_editorForm, XmNinitialFocus, m_splitPane, NULL);	// 32_to_64_porting

  // Designate (arbitrarily) the outer form widget as the selection owner
  // for selections made in the window's PatternData object
  m_patData.SetSelOwnerWidget(_editorForm);
  m_patData.RegisterHeaderData (ThePatApp->GetHeaderDomainArray(), ThePatApp->GetHeaderDataArray( domain_number ) );

  // Initialize remaining member variables
  m_lastFocus = m_patDispPanes[0];
  m_ignoreMod = False;
  m_lastSelType = NO_SELECTION;

  // Set the window title and icon
  ThePatApp->ResetWindowTitle();

  m_patData.AddModifyCB(modifiedCB, this);

  m_patData.AddValidateCB(validateCB, this);

  m_replaceDialog = new MSDIReplaceDialog();
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternEditor::PatternEditor() ctor done" );
}

//dtor - what an idea.
PatternEditor::~PatternEditor()
{
   XtDestroyWidget( m_splitPane );

//   m_cap = NULL; // stop talking in class

    if (m_BGMenus )
      delete m_BGMenus;

   if (m_replaceDialog)
     delete m_replaceDialog;

//   m_splitPane = NULL;
}

edded *PatternEditor::GetDataPort( int num ) const
{
  if ( num>= 0 &&  !m_capData.empty() && num < m_capData.size() )
    return m_capData[num];
  return NULL;
}

/// gets the datasource for a given pattern editor widget
edded *PatternEditor::GetDataPort( Widget wid ) const
{
  int nn=0;
  for ( nn = 0; nn<m_capData.size(); nn++ )
    {
      if ( m_capData[nn]->get_widget() == wid )
	return m_capData[nn];
    }
  return NULL;
}

/// destroy all DataPort the requested split
void PatternEditor::DestroyDataPort ( Widget wid )
{
  int nn=0;

  //and do this to unregister the callbacks with this widget pointer, otherwise crash it.
  m_patData.RemoveModifyCB(modifiedCB, wid );
  m_patData.RemoveValidateCB(validateCB, wid );

  for ( nn=0; nn< m_capData.size(); nn++ )
    {
      if ( m_capData[nn]->get_widget() == wid )
	{
	  edded *cpe = m_capData[nn];
	  delete cpe;
	  m_capData[nn] = NULL;
	  m_capData.erase ( m_capData.begin() + nn );
	}
    }
}

/// pattern editor widget destroyed callback, also removes losely coupled datasource
void PatternEditor::destroyPatEdCB ( Widget wid, XtPointer data, XtPointer wtf )
{
  TR_DEBUG3( PATTERN_TOOL, BIT_20, 0, "destroyPatEdCB (%X, %X, %X)", wid, data, wtf );
  PatternEditor *ped = (PatternEditor *)data;
  if (ped)
    {
         ped->DestroyDataPort(wid);
    }
}

/// create this editor's background pop-up menus
BGMenus * PatternEditor::createBGMenus()
{
  return(new BGMenus(this));
}

/// b/c the status bar sits in the same form as the split pane, adjust the pane up a wee bit matey
void PatternEditor::SetBottomOffset(int offset)
{
  //  XtVaSetValues( XtParent(m_splitPane), XmNbottomOffset, offset, 0);

  Widget windowForm = XtParent (m_splitPane); // this is the parent, but we need its parent
  Widget editorFrame = XtParent (windowForm); // because THAT talks to the dashboard-ish

  if (offset > 1) // we want to see the status bar
    {
      Widget dashing = ThePatApp->GetDash(); // the dashboard container widget
      // attach the bottom edge to the dashboard
      XtVaSetValues( editorFrame,
		     XmNbottomAttachment, XmATTACH_WIDGET,
		     XmNbottomWidget, dashing,
		     XmNbottomOffset, 1,
		     NULL );	// 32_to_64_porting
    }
  else // we want no status
    {
      // attach the bottom edge to the frame
      XtVaSetValues( editorFrame,
		     XmNbottomAttachment, XmATTACH_FORM,
		     XmNbottomOffset, 1,
		     NULL );	// 32_to_64_porting
    }
}

Widget PatternEditor::GetLinkWidget()  // for pane[0] only, splits are ignored.
{                               // this call is private, its a little expensive
  WidgetList items = NULL;
  int nn=0,  nItems = 0;  // its a child in the same form as the Patdisp widget
  XtVaGetValues( XtParent(m_patDispPanes[0]), XmNchildren, &items, XmNnumChildren, &nItems, NULL);	// 32_to_64_porting
  for ( nn=0; nn<nItems; nn++)
    {
      if ( XtName( items[nn] ) && strcmp ( XtName(items[nn]), "linkToggle" ) == 0 ) // check the name
	{
	  return ( items[nn] );
	}
    }
  return 0;
}

// show the linked toggles for closely coupled domains 152653
void PatternEditor::SetShowLinkToggle ( bool setl,  bool showl )
{
  Widget mylink = GetLinkWidget();
  if ( mylink > reinterpret_cast<void*>(0) )
    {
      if (showl )
	XtManageChild ( mylink );
      else
	XtUnmanageChild ( mylink );
      XmToggleButtonSetState(mylink, setl, false);
    }
}

bool PatternEditor::GetLinkState()  // for pane[0] only, splits are ignored.
{
  Widget mylink = GetLinkWidget();
  if ( mylink > reinterpret_cast<void*>(0) )
    {
      return XmToggleButtonGetState(mylink);
    }
  return false;
}

void PatternEditor::linkChangedCB(Widget wid, XtPointer clientData, XtPointer cbs )   // tell when the group linking changes
{
  PatternEditor* pe = (PatternEditor*)clientData;
  XmToggleButtonCallbackStruct *cb = (XmToggleButtonCallbackStruct *)cbs;

   if ( ThePatApp->isMTDMode() )  // only for domains, if 1/none, this function shouldnt ever be called.
    {
      int nn = 0;
      int mygroup = ThePatApp->GetDomainGroup( pe->GetDomain() );  // get the group number,
      for ( nn=0; nn<ThePatApp->NumDomains(); nn++ )
	{
	  if ( pe->GetDomain() != nn && ThePatApp->GetDomainGroup(nn) == mygroup )
	    {
	      // get the state, cb->set, and apply the same state to all the other group members
	      PatternEditor *px = ThePatApp->GetDomainPatternEditor( nn ); // 152653 change API for MTD project,returns a pattern editor for a specific domain
	      if (px)
		px->SetShowLinkToggle ( cb->set, true );
	    }
	}
    }
}


void PatternEditor::SetDomain ( int domain_nmber ) // 152653 embed domain number
{
  m_domain = domain_nmber;
}

int PatternEditor::GetDomain() const // 152653 embed domain number
{
  return m_domain;
}

/// manages the editor's split pane and the appropriate control form
void PatternEditor::Show()
{
  // printf ( "PatternEditor::Show() domain[%d] m_splitPane = %X, %p \n", GetDomain(), m_splitPane, this );
  //   GetData()->SetVirtualDraw(1);
  XtManageChild( m_splitPane);
}

/// unmanages the editor's split pane and the appropriate control form
void PatternEditor::Hide()
{
  //printf ( "PatternEditor::Hide() domain[%d] m_splitPane = %X, %p \n", GetDomain(), m_splitPane, this );
  if (m_splitPane != NULL && XtIsManaged(m_splitPane) )
    XtUnmanageChild( m_splitPane );

  //  GetData()->SetVirtualDraw(0);
}

/// returns the string in the pattern controls Pattern: text field
/// must call XtFree on returned string
char * PatternEditor::GetPatName()
{
  return _control->GetPatName();
}

/// Set a resource for in all patDisp panes in the window
//
void PatternEditor::SetPatDispResource(const char *resource, XtArgVal value)
{
  for (int i=0; i<m_nPanes; i++)
    XtVaSetValues(m_patDispPanes[i], resource, value, NULL);	// 32_to_64_porting
}

//
/// Set overstrike mode for non-vector fields for all pattern display panes in
/// the window
//
void PatternEditor::SetOverstrike(int state)
{
  SetPatDispResource(patDispNoverstrike, state);
}

//
/// Set overstrike mode for vector fields for all pattern display panes in
/// the window
//
void PatternEditor::SetVectorOverstrike(int state)
{
  SetPatDispResource(patDispNvecOverstrike, state);
  if (!state)
    {
      ThePatApp->ClearConstrainToHeader();
    }
}

//
/// Set constrain-to-header mode for all pattern display panes in the window
//
void PatternEditor::SetConstrainToHeader(int state)
{
  SetPatDispResource(patDispNconstrainToHdr, state);
}

//
/// Hide/show inline headers for all pattern display panes in the window
//
void PatternEditor::SetInlineHeaders(int state)
{
  SetPatDispResource(patDispNinlineHeaders, state);
}

//
/// Set the modified-pattern visual indicator (currently, inverting the LTX
/// bitmap)
//
void PatternEditor::SetModifiedIndicator(int state)
{
  _control->SetModifiedIndicator(state);
}

//
/// Returns true if the last editing operation can be undone
//
int PatternEditor::CanUndo()
{
  pUndoData * undo = ThePatApp->GetUndo();
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::CanUndo() = %d", undo->UndoDataAvailable() );
  return(undo->UndoDataAvailable());
}

//
/// Returns true if the last undone operation can be redone
//
int PatternEditor::CanRedo()
{
  pUndoData * undo = ThePatApp->GetUndo();
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::CanRedo() = %d", undo->RedoDataAvailable() );
  return(undo->RedoDataAvailable());
}

//
/// Add another independently scrollable window pane to the current window,
/// splitting the pane which currently has keyboard focus.
//
void PatternEditor::Split()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternEditor::Split()" );
  if (m_nPanes == MAX_PANES)
    {
      XBell(XtDisplay(ThePatApp->GetShell()), 0);
      return;
    }
  int focusPane = -1;
  int i = 0;
  for (i=0; i<m_nPanes; i++)
    {
      if (m_patDispPanes[i] == m_lastFocus)
        {
	  focusPane = i;
	  break;
        }
    }
  if (focusPane == -1)
    return;
  for (i=m_nPanes; i>focusPane; i--)
    m_patDispPanes[i] = m_patDispPanes[i-1];

  XtUnmanageChild(m_splitPane);
  m_patDispPanes[focusPane+1] = createPatDispForm(focusPane+1, GetDomain() );

  m_nPanes++;
  for (i=0; i<m_nPanes; i++)
    {
      short curHeight = 0;
      XtVaGetValues(XtParent(m_patDispPanes[i]), XmNheight, &curHeight, NULL);	// 32_to_64_porting
      if (i == focusPane)
        {
	  setPaneDesiredHeight(XtParent(m_patDispPanes[i]), curHeight/2);
	  setPaneDesiredHeight(XtParent(m_patDispPanes[i+1]), curHeight/2);
        }
      else if (i != focusPane + 1)
	setPaneDesiredHeight(XtParent(m_patDispPanes[i]), curHeight);
    }

  int topVector = 0, topVectorLine = 0;
  PatternGetScrollPos(m_patDispPanes[focusPane], &topVector, &topVectorLine);
  PatternScrollTo(m_patDispPanes[focusPane+1], topVector, topVectorLine);
  XtManageChild(m_splitPane);
}

//
/// Close the window pane that last had the keyboard focus
//
void PatternEditor::ClosePane()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternEditor::ClosePane()" );
  if (m_nPanes == 1)
    {
      XBell(XtDisplay(ThePatApp->GetShell()), 0);
      return;
    }
  int focusPane = -1;
  int i = 0;
  for (i=0; i<m_nPanes; i++)
    {
      if (m_patDispPanes[i] == m_lastFocus )
        {
	  focusPane = i;
	  break;
        }
    }

  if (focusPane == -1) return;

  ThePatApp->RemoveUiblock ( m_patDispPanes[i] );
  Widget endersgame = XtParent(m_patDispPanes[i]);

  for (i=focusPane; i<m_nPanes-1; i++) // cover up the one on the way out
    {
      m_patDispPanes[i] = m_patDispPanes[i+1];
    }

  m_nPanes--;

  XtDestroyWidget(endersgame);
  endersgame = NULL;

  m_lastFocus = m_patDispPanes[focusPane>=m_nPanes ? m_nPanes-1 : focusPane];
}


//
/// Open an existing pattern, and update the window controls
//
int PatternEditor::AttachExistingPattern(const char *patName )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::AttachExistingPattern (%s,%d)",
	     patName?patName:"NULL" );

  // Do the real work

  m_ignoreMod = True;  // blind the undo system

  if (!m_patData.AttachExistingPattern(patName))
    {
      m_ignoreMod = False;
      return(False);
    }

  m_ignoreMod = False;

  // Do the editor specific thing here ... arent we already there?
  attachExistingPattern(patName);

  // potential flash reducer  152653
  PatternSetCursorPos( m_lastFocus, 0, m_patData.GetVectorField(), 0, True); // VG UDIG

  return(True);
}

//
/// Set direction for field-to-field tab and cursor movement in vector fields,
/// and update options toggle and direction indicator button
//
void PatternEditor::SetTabDir(int moveVertical)
{
  SetPatDispResource(patDispNmoveVertical, moveVertical); //HAY borken
  _control->SetTabDir(moveVertical);
}


//
/// Update the workspace and present errors on failure.  Returns TRUE on
/// successful update.
//
int PatternEditor::UpdateWorkspace( std::vector <std::string> &resultstr )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_6, 0, "PatternEditor::UpdateWorkspace() domain %d ", GetDomain() );

  // moved higher up
//   if (!m_patData.PatternLoaded())
//     {
//       XBell(XtDisplay(ThePatApp->GetShell()), 0);
//       return(FALSE);
//     }
//   int badpid = SemOtherEditChecker(); // 151643 returns pid of offending tool or 0 for all clear
//   if ( badpid > 0 )                   // and include more information to the user.
//     {
//       std::string question = "Another PatternTool (pid ";
//       stringstream sint;
//       sint << badpid;
//       question.append(sint.str());
//       question.append( ") has edits for the same pattern. Do you want to continue and\n" );
//       question.append( "lose those edits or cancel this update workspace operation?" );
//       if(ThePatApp->GetDialog()->QuestionDialog( question.c_str(), 2, "Continue", "Cancel") != 0)
//         {
// 	  return FALSE;
//         }
//     }

  // clear the unvalidated changes because they didnt get off the line.
  // shouldnt need to do this anymore  m_patData.ClearToValidate();

  Widget ww = m_lastFocus;  // this is a little hacky, but all editors of this type should work...
  edded* cappat = (edded*)GetDataPort( ww );
  if (cappat)
    {
      TR_DEBUG3( PATTERN_TOOL, BIT_6, 0, "PatternEditor::UpdateWorkspace() cappat Getpos=%d, GetVecs=%d bad=%d",
		 cappat->Getpos().size(), cappat->GetVecs().size(), m_patData.NumValidatedBad() );
      cappat->Getpos().clear();
      cappat->GetVecs().clear();
    }

  // Update the workspace from patData
  int failVector = 0;
  int status = m_patData.UpdateWorkspace(&failVector, cappat->Getpos(), cappat->GetVecs() );

  TR_DEBUG1( PATTERN_TOOL, BIT_6, 0, "PatternEditor::UpdateWorkspace() called, result = %X", status );

  std::string str;
  ThePatApp->GetDomainName( GetDomain(), str );
  resultstr[ GetDomain()].append ( str + " " );  // prime the result string for this domain

  TR_DEBUG2( PATTERN_TOOL, BIT_20, 0, "PatternEditor::UpdateWorkspace() got status=%d, failVector=%d",
	     status, failVector );
   if (status == PD_SUCCESS)
    {
      if (cappat)
	cappat->UpdateWorkspaceAction(); // start the action

      ThePatApp->SetUpdateWS ( GetDomain(), 0 );  // vote for passed

      resultstr[ GetDomain()].append (  "Passed." );  // append passing string

      // put this in another function that happens when app domains all complete.
      //  _control->SetModifiedIndicator(False);
      //  ClearUndoLists();
      //  ThePatApp->CheckMenuDimming();
      return( 0 ); // was TRUE
      // put this isn another function that happens when app domains all complete.
    }

  ThePatApp->SetUpdateWS ( GetDomain(), 1 );  // vote for failed, we may have more than 1, but at least 1.

  // Present errors from UpdateWorkspace  ( this part is broken, or overriden )
  m_patData.VectorSelect(failVector, failVector+1);
  PatternScrollTo(m_lastFocus, failVector, 0);

  if (status == PD_MISSING_HEADER)
    {
      resultstr[ GetDomain()].append (  "has a missing header(s)" );
      //       ThePatApp->GetDialog()->WarningDialog("Missing header(s).  Can't update.\n"
      // 					    "Review errors with Next/Prev Error.", 1, "Dismiss");
    }
  else if (status == PD_INVALID_HEADER)
    {
      resultstr[ GetDomain()].append (  "has an invalid header(s)" );
      //      ThePatApp->GetDialog()->WarningDialog("Invalid header(s).  Can't update.\n"
      // 					    "Review errors with Next/Prev Error.", 1, "Dismiss");
    }
  else if (status == PD_MISSING_WFTREF)
    {

    }
  else if (status == PD_INVALID_MICRO)
    {
      resultstr[ GetDomain()].append (  "has an invalid micro-instruction" );
      //       ThePatApp->GetDialog()->WarningDialog("Invalid micro-instruction.  Can't\n"
      // 					    "update.  Review errors with Next/Prev Error.", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetMicroId(), 0, TRUE);
    }
  else if (status == PD_INVALID_BACKGROUND)
    {
      resultstr[ GetDomain()].append (  "has an invalid background id" );
      //       ThePatApp->GetDialog()->WarningDialog("Invalid background id.  Can't\n"
      // 					    "update.  Review errors with Next/Prev Error.", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetMicroId(), 0, TRUE);
    }
  else if (status == PD_MICRO_ON_SYNTH)
    {
      resultstr[ GetDomain()].append (  "has a micro-instruction not allowed on this vector." );
      //       ThePatApp->GetDialog()->WarningDialog("Micro-instruction not allowed on this vector.\n"
      // 					    "Can't update.  Review errors with Next/Prev Error.", 1,
      // 					    "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetMicroId(), 0, TRUE);
    }
  else if (status == PD_LABEL_ON_SYNTH)
    {
      resultstr[ GetDomain()].append (  "has a Label not allowed on this vector." );
      //       ThePatApp->GetDialog()->WarningDialog("Label not allowed on this vector.  Can't\n"
      // 					    "update.  Review errors with Next/Prev Error.", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetMicroId(), 0, TRUE);
    }
  else if (status == PD_DUPLICATE_LABEL)
    {
      resultstr[ GetDomain()].append (  "has duplicate Label(s)." );
      //       ThePatApp->GetDialog()->WarningDialog("Duplicate label(s).  Can't update.", 1,
      // 					    "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetLabelId(), 0, TRUE);
    }
  else if (status == PD_INVALID_DPM_VECTOR_NUMBER)
    {
      resultstr[ GetDomain()].append (  "has an invalid number of vectors in the Pattern. This pattern requires atleast 16 vectors." );
      //       ThePatApp->GetDialog()->WarningDialog("Invalid number of vectors in the Pattern.\n"
      // 					    "This pattern requires atleast 16 vectors.\n"
      // 					    "Can't update.", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(), 0, TRUE);
    }
  else if (status == PD_INVALID_CPM_VECTOR_SIZE)
    {
      resultstr[ GetDomain()].append (  "has an invalid number of vectors in the Pattern. Pattern size is more then allowed limit of CPM Size." );
      //      ThePatApp->GetDialog()->WarningDialog("Invalid number of vectors in the Pattern.\n"
      // 					    "Pattern size is more then allowed limit of CPM Size.\n"
      // 					    "Can't update.", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(), 0, TRUE);
    }
  else if (status == PD_INVALID_KAP_VECTOR_NUMBER)
    {
      char message_buffer[2048];
      message_buffer[0] = '\0';
      sprintf (message_buffer,
	       "Invalid number of vectors in the Pattern.\nThis pattern can not have more than %d vectors.\nCan't update.",
	       -1);
      resultstr[ GetDomain()].append ( message_buffer );
      //       ThePatApp->GetDialog()->WarningDialog(message_buffer, 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(), 0, TRUE);
    }
  else if (status == PD_INVALID_KAP_ALIAS)
    {
      resultstr[ GetDomain()].append ( "Can't update workspace. See Error tool for detail information."  );
      //       ThePatApp->GetDialog()->WarningDialog("Can't update workspace.\n"
      // 					    "See Error tool for detail information.", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(), 0, TRUE);
    }
  else if (status == PD_INVALID_INIT_POSITION)
    {
      resultstr[ GetDomain()].append ( "Can't update workspace. INIT Instruction can not be used until 4 tester cycles."  );
      //       ThePatApp->GetDialog()->WarningDialog("Can't update workspace.\n"
      // 					    "INIT Instruction can not be used until 4 tester cycles", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetMicroId(), 0, TRUE);
    }
  else if (status == PD_INVALID_VECTOR_DATA)
    {
      resultstr[ GetDomain()].append ( "Can't update workspace. Invalid vector data."  );
      //       ThePatApp->GetDialog()->WarningDialog("Can't update workspace.\n"
      // 					    "Invalid vector data", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(), 0, TRUE);
    }
  else if (status == PD_INVALID_EVX_NUM_VECTORS)
    {
      char message_buffer[2048];
      message_buffer[0] = '\0';
      sprintf (message_buffer,
	  "Can't update workspace.\nInvalid number of vectors in the Pattern.\nThe pattern size must be a multiple of %d vectors.",
	       m_patData.NVectorsPerGroup());
      resultstr[ GetDomain()].append ( message_buffer  );
      //       ThePatApp->GetDialog()->WarningDialog(message_buffer, 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(), 0, TRUE);
    }
  else if (status == PD_BAD_DSPREF)
    {
      resultstr[ GetDomain()].append (  "Can't update workspace. Invalid DSP micro-instruction."  );
      //       ThePatApp->GetDialog()->WarningDialog("Can't update workspace.\n"
      // 					    "Invalid DSP micro-instruction.", 1, "Dismiss");
      //       PatternSetCursorPos(m_lastFocus, failVector, GetMicroId(), 0, TRUE);
    }
  else   // status == PD_BAD_FORMAT
    {
      resultstr[ GetDomain()].append (  "Invalid alias character or characters missing or outside of allowed header columns." );
      //       ThePatApp->GetDialog()->WarningDialog(
      // 					    "Invalid alias character or characters missing or\n"
      // 					    "outside of allowed header columns.  Can't update.\n"
      // 					    "Review errors with Next/Prev Error.", 1, "Dismiss");
#if 0
      int badWFRef = 0, badMicro = 0, badLabel = 0;
      char *failMap = NULL, *eventMap = NULL, *dspmap = NULL;
      if (m_patData.IsFailVector(failVector, &failMap,
            {
	      char *cn = NULL;
	      for (cn=failMap; *cn==' '; cn++);
	      PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(),
				  cn - failMap, TRUE);
            }
	  else if (badWFRef)
	    {
	      PatternSetCursorPos(m_lastFocus, failVector, PDFV_WFREF, 0, TRUE);
	    }
	  else if (badMicro)
	    {
	      PatternSetCursorPos(m_lastFocus, failVector, PDFV_MICRO, 0, TRUE);
	    }
	  else if ( dspmap )
            {
	      char *en = NULL;
	      for (en=dspmap; *en==' '; en++);
	      PatternSetCursorPos(m_lastFocus, failVector, PDFV_DSP, en - dspmap, TRUE);
            }
	  else if ( eventMap )
            {
	      char *en = NULL;
	      for (en=eventMap; *en==' '; en++);
	      PatternSetCursorPos(m_lastFocus, failVector, GetEventId(),
				  en - eventMap, TRUE);
            }
         }
#else // install 153059 fix

      char *failMap = NULL, *eventMap = NULL, *dspmap = NULL;
      int badWFRef = 0, badMicro = 0, badLabel = 0, badVec = 0;
      if ( m_patData.IsFailVector(failVector, &failMap, &badWFRef, &badMicro, &badLabel, &eventMap, &dspmap, &badVec ) )
        {  // 153059 pick the cursor position of failures left to right if there are multiple failures.
	  if (badLabel)   //153059 and handle other error sources too.
	    {
	      PatternSetCursorPos(m_lastFocus, failVector, PDFV_LABEL, 0, TRUE);
	    }
	  else if ( failMap )
            {
	      char *cn = NULL;
	      for (cn=failMap; *cn==' '; cn++);
	      PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(),
				  cn - failMap, TRUE);
            }
	  else if ( badVec ) // 153038 empty vector
            {
	      PatternSetCursorPos(m_lastFocus, failVector, GetVectorId(), 0, TRUE);
            }
	  else if (badWFRef)
	    {
	      PatternSetCursorPos(m_lastFocus, failVector, PDFV_WFREF, 0, TRUE);
	    }
	  else if (badMicro)
	    {
	      PatternSetCursorPos(m_lastFocus, failVector, PDFV_MICRO, 0, TRUE);
	    }
	  else if ( dspmap )
            {
	      char *en = NULL;
	      for (en=dspmap; *en==' '; en++);
	      PatternSetCursorPos(m_lastFocus, failVector, PDFV_DSP, en - dspmap, TRUE);
            }
	  else if ( eventMap )
            {
	      char *en = NULL;
	      for (en=eventMap; *en==' '; en++);
	      PatternSetCursorPos(m_lastFocus, failVector, GetEventId(),
				  en - eventMap, TRUE);
            }
         }

#endif

    }
  return(1); // was FALSE
}

//
/// Undo command
//
void PatternEditor::Undo()
{
  pUndoData * undo = ThePatApp->GetUndo();
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::Undo() = %X",undo  );
  if (!CanUndo())
    {
      XBell(XtDisplay(ThePatApp->GetShell()), 0);
      return;
    }

//    printf ( "    PatternEditor::Undo() domain[%d] patdata %p, dirty %d, undo patdata %p dirty %d\n",
//  	   m_patData.GetDomainNumber(), &m_patData, m_patData.IsModified(), undo->GetUndoEditor(), undo->GetUndoEditor()?undo->GetUndoEditor()->IsModified(): 0 );

  // Do the undo operation.  If this undo restores the pattern to the
  // unmodified state, remap changed vectors back to the workspace and
  // discard the modified-data buffer (saving memory, though possibly
  // slowing Redo)
  int restoresToSaved = 0;
  undo->Undo(&m_patData, m_lastFocus, &restoresToSaved);
  if (restoresToSaved)
    {
      m_ignoreMod = True;
      m_patData.DiscardModified(True);
      m_ignoreMod = False;
      _control->SetModifiedIndicator(FALSE);
    }

//     printf ( "    PatternEditor::Undo() post domain[%d] patdata %p dirty %d,     restoresToSaved=%d \n",
// 	     m_patData.GetDomainNumber(), &m_patData,  m_patData.IsModified(), restoresToSaved  );

  if (!CanUndo())
    {
      ThePatApp->CheckMenuDimming();
    }
}

//
/// Redo command
//
void PatternEditor::Redo()
{
  pUndoData * undo = ThePatApp->GetUndo();
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::Redo() = %X", undo );

  if (!CanRedo())
    {
      XBell(XtDisplay(ThePatApp->GetShell()), 0);
      return;
    }

  undo->Redo(&m_patData, m_lastFocus);
  if (!CanRedo())
    {
      ThePatApp->CheckMenuDimming();
    }
}


//
/// Set focus back to the pattern display widget
//
void PatternEditor::givePatDispFocus()
{
  if ( m_lastFocus == NULL && ThePatApp->isMTDMode() ) // in an MTD world, there are multiple pattern Editors
    {
      m_lastFocus = m_patDispPanes[0]; // get the 1st one, in case there are splits
    }
  ev_ProcessTraversal(m_lastFocus, XmTRAVERSE_CURRENT); //152653 use Bob Quinn function to make it work.
}

/// rename the currently loaded pattern
void PatternEditor::doPatternRenameCB(const char* szNewName)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternEditor::doPatternRenameCB()" );
  //SharedMemory::lock shmLock;

  // if there is a pattern already loaded, then we've got some checking to do
  if (GetData()->PatternLoaded())
    {
      const char *oldPatName = ThePatApp->GetPatName();
      if (szNewName == NULL || *szNewName == '\0'
	  ||   0 == strcmp(szNewName, oldPatName))
        {
	  return;
        }

      // so they want to rename it???
      if (ThePatApp->GetDialog()->QuestionDialog(
						 "Change name of pattern %s to: %s?\n\n"
						 "IMPORTANT: re-naming a pattern means re-\n"
						 "naming its pattern files.  After this operation,\n"
						 "the pattern (.uno) and cache (.upf) files will be\n"
						 "out of sync with the .una  files on disk.\n"
						 "You must save your test program, immediately.\n\n"
						 "If you do not save, you must recover by moving\n"
						 "the files back to their former names, before the\n"
						 "program can be re-loaded.",
						 2, "Change", "Cancel", oldPatName, szNewName) != 0)
        {
	  return;
        }

      // hope you know what you're doing buddy, me too.
      PatternControl *pec = ThePatApp->GetPatternControl();
      if (pec)
	pec->SetPatName(szNewName);
    }
}











// FYI : we arent using children for the tabs (yet), so wid will be NULL

// temporary code -----------------------------------------------------------

// tab2->get_widget(), (XtPointer)selected, (XtPointer)this
void page_change_callback ( Widget wid, XtPointer selected, XtPointer evmtc )
{
  // 32_to_64 porting
  intptr_t target = reinterpret_cast<intptr_t>(selected);
  //  printf ( "page_change_callback for control %X, selected %d %X\n", evmtc, target, wid);
  TR_DEBUG3( PATTERN_TOOL, BIT_20, 0, "page_change_callback for control %tX, selected %td %tX", (uintptr_t)evmtc, target, (uintptr_t)wid);

  if ( target < 0 ) return;  // dont send in bad values

  int old_target = ThePatApp->GetTargetDomain();

  if ( old_target != target ) // only changes
    {
      int vector = -1, field = -1, pos = -1, topVector = -1, topVectorLine = -1;
      PatternEditor *peold = ThePatApp->GetDomainPatternEditor( old_target ); // 152653 change API for MTD project
      if (peold )
	{
	  // get the current domain and vector/cursor position
	  peold->PatternGetCursorPos( peold->GetLastFocus(), &vector, &field, &pos);
	  peold->PatternGetScrollPos( peold->GetLastFocus(), &topVector, &topVectorLine);
// 	  printf ( "page_change_callback oldeditor cursor [%d]:%d:%d, scroll %d:%d  in %p\n",  vector, field, pos, topVector, topVectorLine, peold );
 	  peold->Hide();
	}

      ThePatApp->synchroscrollme ( vector, old_target );   // 152653 mock close coupled scroll

      ThePatApp->SetTargetDomain (target);
      ThePatApp->UiblockToDomain ( target );  // switch dialog blocks to a specific domain.

      PatternEditor *penew = ThePatApp->GetDomainPatternEditor( target ); // 152653 change API for MTD project
      if (penew )
	{
	  penew->Show();
	  if (ThePatApp->GetDomainScrollTo(target) != -1 )
	    {
	      penew->PatternSetCursorPos( penew->GetLastFocus(), ThePatApp->GetDomainScrollTo(target), penew->GetVectorId(), 0, True);
	    }
	  penew->givePatDispFocus();
	}
      //    printf ( "page_change_callback for control %X, selected %d %X  reloading pattern gtd = %d in %p\n", evmtc, target, wid, ThePatApp->GetTargetDomain(), penew );
    }
}

// widget, (XtPointer)iselect, (XtPointer) etm);
void doubleclick_callback ( Widget wid, XtPointer selected, XtPointer evmtc )
{
  // 32_to_64 porting
  intptr_t sel = reinterpret_cast<intptr_t>(selected);
  // printf ( "doublecllick_callback for control %X, selected %d %X\n", evmtc, sel,wid) ;
}

// delete_notification_callback( goner, (XtPointer)atpos, (XtPointer)this );
void delete_callback ( Widget wid, XtPointer selected, XtPointer evmtc )
{
  //  printf ( "delete_callback for control %X, atpos %d %X\n", evmtc, (int)selected, wid);
}

void tabby_resize_callback ( Widget widget, XtPointer datum, XtPointer evmtc )
{
  //  printf ( "tabby_resize_callback (%s, %p %p )\n", XtName(widget), datum, evmtc  );
  evm_tab_manager *tabbi = (evm_tab_manager*)evmtc;
  if ( tabbi )
    {
       Dimension width = 0;
      int nn=0, twid=0;
      for ( nn=0; nn<tabbi->num_tabs(); nn++)
	twid += tabbi->get_tab_width(nn);

      XtVaGetValues( tabbi->get_tabs(), XmNwidth, &width, NULL );

      Widget lw = tabbi->get_embed_left();
      Widget rw = tabbi->get_embed_right();
      //        printf ( "tabby_resize_callback (%s, %p %p ) widget=%d, tabs=%d, l=%s,r=%s \n", XtName(widget), datum, evmtc, width, twid, (lw)?XtName(lw):"lw", (rw)?XtName(lw):"rw" );
       if ( twid >= width )  // too big, add scrollers
	{
 	  if (lw) XtSetSensitive ( lw, true );
	  if (rw) XtSetSensitive ( rw, true );
 	}
      else
	{
 	  if (lw) XtSetSensitive ( lw, false );
	  if (rw) XtSetSensitive ( rw, false );
	  tabbi->set_scroll_tab(0,false);  // got room? display them all!
 	}

    }
}

void tabScrollLeft ( Widget widget, XtPointer evmtc, XtPointer datum )
{
  //  printf ( "tabScrollLeft (%s, %p %p )\n", XtName(widget),evmtc,datum  );
  evm_tab_manager *tabbi = (evm_tab_manager*)evmtc;
  if (tabbi)
    {
      int nowtab = tabbi->get_scroll_tab();
      //     printf ( "tabScrollLeft (%s, %p %p ) now=%d  max=%d\n", XtName(widget), evmtc, datum, nowtab, tabbi->num_tabs()-1  );
      if ( nowtab > 0 )
	{
	  //	  printf ( "tabScrollLeft (%s, %p %p ) was=%d, now=%d, setting %d \n", XtName(widget), evmtc, datum, nowtab, nowtab-1 );
	  tabbi->set_scroll_tab ( nowtab-1, true ); //scroll to specified tab 152653
	}
     }
}

void tabScrollRight ( Widget widget, XtPointer evmtc, XtPointer datum )
{
  //  printf ( "tabScrollRight (%s, %p %p )\n", XtName(widget),evmtc,datum  );
  evm_tab_manager *tabbi = (evm_tab_manager*)evmtc;
  if (tabbi)
    {
      int nowtab = tabbi->get_scroll_tab();
      //   printf ( "tabScrollRight (%s, %p %p ) now=%d\n", XtName(widget), evmtc, datum, nowtab );
      if ( nowtab < tabbi->num_tabs()-1 )
	{
	  //	  printf ( "tabScrollRight (%s, %p %p ) was=%d, now=%d, setting %d \n", XtName(widget), evmtc ,datum, nowtab, nowtab+1 );
	  tabbi->set_scroll_tab ( nowtab+1, true );  //scroll to specified tab 152653
	}
    }
}


/////////////////////////////////////////////////////////////////////////////////
///
///                  P A T T E R N     C O N T R O L
///
/////////////////////////////////////////////////////////////////////////////////
//
/// PatternControl::PatternControl() ctor
/// This represents the control panel for the pattern tool. Mainly,
/// it manages the modified LTX display, the Pattern: button,
/// the Pattern Text widget and then the editors -- this is the big kahuna
/// b/c all access to the editor comes through this
/////////////////////////////////////////////////////////////////////////////////

PatternControl::PatternControl(Widget ctrlForm, Widget editorForm, Cosmos::CapArea::Pointer mycap )
  :  _ctrlForm (ctrlForm),       /// PatToolApp container form for the entire control panel
  _editorForm (editorForm),      /// PatToolApp container form for the editor panel
  m_pat_type(0),                 /// pattern type name label
  m_patNameText(0),	         /// Pattern name text field
  m_ltxLbl(0),	    	         /// LTX (Unison) banner label
  m_privacyLabel(0),
  m_dirArrow(0),	    	 /// Tab/vector direction arrow button
  m_PatternTabForm(0),           /// Top part of the tool's container widget for domain tabs
  m_modified(false),     	 /// Modified visual-indicator on/off
  m_pattern_editors(),           /// PatternEditors 152653 change API for MTD project
  m_domain_tabs(NULL),           /// 152038 tab mamanger for domains
  m_error_domain(-1),            // for mtd error traversal
  m_error_vector(-1),
  m_mothball_editors()           // mothball array for PatternEditor reuse 152653
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternControl::PatternControl() ctor %X", this );
  // create the motif widgets for the main part of the control
  initMe();
  // create the pattern editors area
  m_pattern_editors.push_back ( new PatternEditor( this, mycap, DOMAIN_ZERO ) ); //make domain 0's editor, the most common usage.
  m_mothball_editors.push_back (m_pattern_editors[0] );  // and cache
  m_pattern_editors[0]->Hide();
}

PatternControl::~PatternControl()
{
  int nn=0;
  PatternEditor *pe=NULL;
  m_pattern_editors.clear(); // these dont need to be deleted
  for ( nn=0; nn<m_mothball_editors.size(); nn++)
    {
      pe = m_mothball_editors[nn];
      delete pe;
      pe = NULL;
      m_mothball_editors[nn] = NULL;
    }
  m_mothball_editors.clear();
  delete m_domain_tabs;
}


/// sets the m_tool_compile_mode to which, and then manages all of the compile
/// mode's editor's widgets. (eg it calls editor.Show())
void PatternControl::activateEditor()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternControl::activateEditor()" );
  deActivateEditor();
  PatternEditor * editor = GetPatternEditor();
  if (editor)
    {
       editor->Show();
    }
}

/// clears the m_tool_compile_mode and then unmanages all of the current
/// editor's widgets.(eg it calls editor.Hide())
void PatternControl::deActivateEditor()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternControl::deActivateEditor()" );
  PatternEditor * editor = GetPatternEditor();
  if (editor)
    {
      editor->Hide();
    }
}

#define LOOKBETTER 3

/// initMe() creates the top part of the patternTool.
/// it creates the m_ltxLbl, patBtn,m_patNameText, m_exec_mode,
/// m_PatternTechForm and m_dirArrow widgets
void PatternControl::initMe()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternControl::initMe()" );
  // LTX bitmap
  Pixel bg = 0, fg = 0;
  XtVaGetValues(_ctrlForm, XmNbackground, &bg, XmNforeground, &fg, NULL);
  const char *bmFile = EV_NS(tr_find_file(getenv("BITMAP_PATH"), "ltx.bm"));
  m_ltxLbl = XtVaCreateManagedWidget("LTX", xmLabelGadgetClass, _ctrlForm,
				     XmNlabelType, XmPIXMAP,
				     XmNrecomputeSize, False,
				     XmNlabelPixmap, XmGetPixmap(XtScreen(_ctrlForm), (String)bmFile, fg, bg),
				     XmNleftAttachment, XmATTACH_FORM,
				     XmNtopAttachment, XmATTACH_FORM,
				     XmNbottomAttachment, XmATTACH_FORM,
				     XmNrightAttachment, XmATTACH_NONE, NULL);	// 32_to_64_porting
  // "Pattern:" button
  XmString s1 = NULL;
  Widget patBtn = XtVaCreateManagedWidget("patBtn", xmPushButtonGadgetClass, _ctrlForm,
					  XmNlabelString, s1=XmStringCreateSimple((char*)"Pattern:"),
					  XmNleftAttachment, XmATTACH_WIDGET,
					  XmNleftWidget, m_ltxLbl,
					  XmNtopAttachment, XmATTACH_FORM,
					  XmNtopOffset, BM_BTN_OFFSET +  LOOKBETTER,
					  XmNbottomAttachment, XmATTACH_FORM,
					  XmNbottomOffset, BM_BTN_OFFSET + LOOKBETTER,
					  XmNrightAttachment, XmATTACH_NONE,
					  XmNleftOffset, (LOOKBETTER*2),
					  NULL);	// 32_to_64_porting
  XmStringFree(s1);
  XtAddCallback(patBtn, XmNactivateCallback, patBtnCB, this);

  // privacy label
  m_privacyLabel = XtVaCreateManagedWidget("privacyLabel", xmLabelWidgetClass, _ctrlForm,
                                     XmNrecomputeSize, False,
                                     XmNleftAttachment, XmATTACH_WIDGET,
                                     XmNleftWidget, patBtn,
                                     XmNtopAttachment, XmATTACH_FORM,
                                     XmNtopOffset, BM_BTN_OFFSET +  LOOKBETTER,
                                     XmNbottomAttachment, XmATTACH_FORM,
                                     XmNbottomOffset, BM_TEXT_OFFSET + LOOKBETTER,
                                     XmNrightAttachment, XmATTACH_NONE, NULL);

  // Pattern text field
  m_patNameText = XtVaCreateManagedWidget("patNameText", xmTextWidgetClass, _ctrlForm,
					  XmNcolumns, 25,   // this controls the size-ish
					  XmNleftAttachment, XmATTACH_WIDGET,
					  XmNleftWidget, m_privacyLabel,
					  XmNtopAttachment, XmATTACH_FORM,
					  XmNtopOffset, BM_TEXT_OFFSET + LOOKBETTER,
					  XmNbottomAttachment, XmATTACH_FORM,
					  XmNbottomOffset, BM_TEXT_OFFSET + LOOKBETTER,
					  XmNrightAttachment, XmATTACH_POSITION,
					  XmNrightPosition, 40,
					  NULL ); // 41, 0);	// 32_to_64_porting
  XtAddCallback(m_patNameText, XmNactivateCallback, patNameCB, this);

  // Mode label LTXun25900 2-27-03 VG
  m_pat_type = XtVaCreateManagedWidget("PatTypeLabel", xmLabelGadgetClass, _ctrlForm,
					XmNlabelString, s1=XmStringCreateSimple((char*)""),
					XmNalignment, XmALIGNMENT_BEGINNING,
// 					XmNrightAttachment, XmATTACH_POSITION,
// 					XmNrightPosition, 42,
 					XmNrightAttachment, XmATTACH_NONE,  // UDIG, let it float
					XmNleftOffset, 4,
					XmNleftAttachment, XmATTACH_WIDGET,
					XmNleftWidget, m_patNameText,
					XmNtopAttachment, XmATTACH_FORM,
					XmNbottomAttachment, XmATTACH_FORM, NULL);	// 32_to_64_porting
  XmStringFree(s1);

  m_PatternTabForm = XtVaCreateManagedWidget("PatternTabForm", xmFormWidgetClass, _ctrlForm,
					      XmNleftAttachment, XmATTACH_WIDGET,
					      XmNleftWidget, m_pat_type,
					      XmNleftOffset, LOOKBETTER,  // make it look better
					      XmNbottomAttachment, XmATTACH_FORM,
					      XmNrightAttachment, XmATTACH_FORM,
					      XmNrightOffset, 32,
					      XmNtopAttachment, XmATTACH_FORM, NULL);


  // 152038 tab mamanger for domains
  m_domain_tabs = new evm_tab_manager ( m_PatternTabForm, EVM_TAB_TOP );
  m_domain_tabs->set_icon( 0, dirty3_xpm );
  Widget tabby = m_domain_tabs->get_tabs();
  XtVaSetValues(tabby, XmNbottomAttachment, XmATTACH_FORM, XmNbottomOffset, 2, XmNtopOffset, 13, NULL);  // minor spackle
  Widget lparen = m_domain_tabs->get_embed_left(); // if embedding widgets, use this widget as the parent for the left area.
  XtVaSetValues(lparen, XmNtopAttachment, XmATTACH_FORM, XmNbottomAttachment, XmATTACH_FORM, XmNwidth, 30, NULL);  // minor spackle


  Widget rparen  = m_domain_tabs->get_embed_right(); // if embedding widgets, use this widget as the parent for the right area.
  XtVaSetValues( rparen, XmNwidth, 30, NULL);  // minor spackle

#if 0
  Widget mylArrow = XtVaCreateManagedWidget("arrl",xmArrowButtonGadgetClass, lparen,
					    XmNshadowThickness, 0,
					    XmNwidth, 30,
					    XmNarrowDirection, XmARROW_LEFT,
					    0);
  Widget myrArrow = XtVaCreateManagedWidget("arrr",xmArrowButtonGadgetClass, rparen,
					    XmNshadowThickness, 0,
					    XmNwidth, 30,
					    XmNarrowDirection, XmARROW_RIGHT,
					    0);
#else

  Widget mylArrow = XtVaCreateManagedWidget("arrowl",xmPushButtonWidgetClass, lparen,
					    XmNshadowThickness, 0,
					    XmNrecomputeSize, False,
					    XmNwidth, 30,
					    XmNlabelString, s1=XmStringCreateSimple((char*)"<"),
					    XmNarrowDirection, XmARROW_LEFT,
					    NULL);	// 32_to_64_porting
  XmStringFree(s1);
  XtAddCallback( mylArrow, XmNactivateCallback, tabScrollLeft, m_domain_tabs );
  Widget myrArrow = XtVaCreateManagedWidget("arrowr", xmPushButtonWidgetClass, rparen,
					    XmNrecomputeSize, False,
					    XmNshadowThickness, 0,
					    XmNwidth, 30,
					    XmNlabelString, s1=XmStringCreateSimple((char*)">"),
					    NULL);	// 32_to_64_porting
  XmStringFree(s1);
  XtAddCallback( myrArrow, XmNactivateCallback, tabScrollRight, m_domain_tabs );

#endif


  // adds correctly parented widget to the left form area, the form attachments are done inside this function
  m_domain_tabs->add_form_left( mylArrow );
  m_domain_tabs->add_form_right( myrArrow );
  // XtUnmanageChild (lparen); //mylArrow);
  //  XtUnmanageChild (rparen); //myrArrow );

  m_domain_tabs->add_page_change( page_change_callback );
  m_domain_tabs->add_doubleclick ( doubleclick_callback );
  m_domain_tabs->delete_page ( delete_callback );
  m_domain_tabs->add_resize_callback ( tabby_resize_callback );

  reconfigure_domains ( 1 ); // 152038

  // Move direction arrow
  m_dirArrow = XtVaCreateManagedWidget("dirBtn",xmArrowButtonGadgetClass, _ctrlForm,
				       XmNshadowThickness, 0,
				       XmNwidth, 30 - (LOOKBETTER *2),
				       XmNarrowDirection, XmARROW_RIGHT,
				       XmNtopAttachment, XmATTACH_FORM,
				       XmNtopOffset, BM_BTN_OFFSET + LOOKBETTER,
				       XmNbottomAttachment, XmATTACH_FORM,
				       XmNbottomOffset, BM_BTN_OFFSET + LOOKBETTER,
				       XmNrightAttachment, XmATTACH_FORM,
				       XmNleftAttachment, XmATTACH_WIDGET,
				       XmNleftWidget, m_PatternTabForm,
				       XmNrightOffset, (LOOKBETTER *2),
				       NULL);	// 32_to_64_porting

  XtAddCallback(m_dirArrow, XmNactivateCallback, dirArrowCB, this);
}


void PatternControl::reconfigure_domains ( int num ) // 152038
{
  //  printf ( "PatternControl::reconfigure_domains (%d)\n", num );

  if ( m_domain_tabs == NULL)  return;

   int nn=0, ntabs = m_domain_tabs->num_tabs(); // remove all tabs,
  if ( ntabs > 0 )
    {
      for ( nn=0; nn<ntabs; nn++ )
	m_domain_tabs->delete_tab(0);
    }

  m_domain_tabs->set_scroll_tab ( 0, false ); // scroll to specified tab 152653

  PatternEditor *pe0 = NULL;
  if ( num < 2 )
    {
        XtUnmanageChild (m_domain_tabs->get_manager());  // unmanage control assembly
	pe0 = GetDomainPatternEditor( DOMAIN_ZERO ); // 152653 change API for MTD project
	if (pe0 ) pe0->SetShowLinkToggle(false, false);  // if it doesnt have multiple domains, turn it off
    }
  else
    {
       XtManageChild (m_domain_tabs->get_manager());  // manage control assembly
       pe0 = GetDomainPatternEditor( DOMAIN_ZERO ); // 152653 change API for MTD project
       if (pe0 ) pe0->SetShowLinkToggle(true, true); // if it does have multiple domains, turn it on
    }
}

void PatternControl::set_domain_name ( int item, const char *tabname, Pixel bgcolor )  // 152038
{
  //  printf ( "PatternControl::set_domain_name (%d, %s, %ld) \n", item,EV_NS(tabname), bgcolor );
  if (m_domain_tabs)
    m_domain_tabs->append_tab( tabname, NULL, NULL, bgcolor, ThePatApp->GetTargetDomain() ); // append a new tab name, child
}

void PatternControl::select_domain_tab ( int num, int cb )
{
  //  printf ( "PatternControl:: select_domain_tab (%d,%d ) \n", num, cb );
   if (m_domain_tabs)
     {
            int wuz = m_domain_tabs->selected_tab(); // returns the currently selected tab number
	    //  printf ( "PatternControl:: select_domain_tab (%d,%d ) was = %d \n", num, cb, wuz );
       if (num != wuz)
	 m_domain_tabs->select_tab ( num, true, cb ); // select this tab, optional tab redraw, options callback
     }
}

// add a pattern editor for Domain[domain number];
// populates the m_pattern_editors vector from cached content from m_mothball_editors
// or creates an editor and adds it to both  vectors.
void PatternControl::AppendPatternEditor ( int domain_number )
{
  PatternEditor *myed = NULL;
  //check to see if there is a mothballed editor

  if ( !m_mothball_editors.empty() )
    {
       if ( m_mothball_editors.size() > domain_number )
	{
	  myed = m_mothball_editors[domain_number]; // get the editor
	}
    }

//   printf ( "PatternControl::AppendPatternEditor (domain = %d) m_mothball_editors = %d, view = %d, entry pe = %p \n",
// 	   domain_number, m_mothball_editors.size(), m_pattern_editors.size(), myed );

  if ( m_mothball_editors.size() <= domain_number ) m_mothball_editors.resize (domain_number);

  if ( myed == NULL ) // no mothball, create an editor
    {
      myed = new PatternEditor( this, ThePatApp->GetCap(), domain_number); // this registers it also.
      m_mothball_editors.insert ( m_mothball_editors.begin() + domain_number, myed );   // put it in the cache
      m_pattern_editors.insert ( m_pattern_editors.begin() + domain_number, myed );   // and the view vector
    }
  else // yes, there is a mothballed editor, reconstitute it
    {
      if ( m_pattern_editors.size() <= domain_number ) m_pattern_editors.resize (domain_number);

      myed = m_mothball_editors[domain_number]; // get the editor
      m_pattern_editors.insert ( m_pattern_editors.begin() + domain_number, myed );  // assign it
      // prep it ...
      myed->SetDomain(domain_number); // just in case it has a bad memory
      ThePatApp->RegisterUiblock((UIBlock*) myed->GetDataPort(0) ); //  register the block
    }

  if (myed)
    {
      myed->SetShowLinkToggle( true, true );
      myed->Hide(); // buy default hide it
    }

   if ( domain_number > 0 ) // and prep it for domain use, if domain 1-N 152653
    {
      const char *pname = ThePatApp->GetPatName();
      myed->AttachExistingPattern ( pname ); // call this or else the pataData will be RO.
    }

//    printf ( "PatternControl::AppendPatternEditor () m_mothball_editors = %d, view = %d,  \n",
// 	    m_mothball_editors.size(), m_pattern_editors.size() );
//    int nn=0;
//    for ( nn=0; nn<m_mothball_editors.size(); nn++)
//      printf ( "PatternControl::AppendPatternEditor() mothball[%d of %d] = %p\n", nn, m_mothball_editors.size(),  m_mothball_editors[nn] );
//    for ( nn=0; nn< m_pattern_editors.size(); nn++)
//      printf ( "PatternControl::AppendPatternEditor()  view[%d of %d] = %p\n", nn, m_pattern_editors.size(), m_pattern_editors [nn] );

}

// "removes" all pattern editors except the first one from the m_pattern_editors vector.
// take all editors > 0 and unregister and removes them from m_pattern_editors and
// unregisters them, they will still be in m_mothball_editors.
// this is to get around the "Error: Object "(null)" does not have windowed ancestor"
void PatternControl::RemovePatternEditors ()
{
  int nn = 0;
  int last = m_pattern_editors.size();
  if ( last > 1 )
    {
      for (nn=0; nn<last; nn++)  // walk the list
	{
	  PatternEditor *pe = GetDomainPatternEditor(nn);
	  if (pe)
	    {
// 	      printf ( "PatternControl::RemovePatternEditors() pe[%d] = %p,    domain[%d], glf=%p, gsp=%d, dp0=%p\n",
// 		       nn, pe, pe->GetDomain(), pe->GetLastFocus(), pe->GetSplitPane(), pe->GetDataPort(0) );
	      if ( nn > 0 )
 		{
		  pe->Hide();   // no graphics!
		  ThePatApp->RemoveUiblock ( pe->GetLastFocus() );  // unregister mothballed editors
		  m_pattern_editors[nn] = NULL;  // clear the view array
 		}
	    }
	}
      m_pattern_editors.clear();  // clear the old ( should be empty already, well make sure )
      m_pattern_editors.push_back ( m_mothball_editors[0] ); //  m_mothball_editors[0] );  // put back the 0th editor
    }
}

/// SetEditorBottom() is needed if the dashboard is hidden
/// 152653 MTD project does all editors
void PatternControl::SetEditorBottom(int offset)
{
  if ( m_pattern_editors.size() > 0 )
    {
      int nn = 0;
      for ( nn=0; nn< m_pattern_editors.size(); nn++)
 if (GetDomainPatternEditor(nn))
	  GetDomainPatternEditor(nn)->SetBottomOffset(offset);
    }
}

/// get the editor associated with the given tech
PatternEditor *PatternControl::GetDomainPatternEditor( int domain_number )
{
  if (domain_number >= 0 && domain_number < m_pattern_editors.size() )
    return m_pattern_editors[domain_number];
  else return NULL;
}

/// get the editor associated with the active domain
PatternEditor *PatternControl::GetPatternEditor()
{
  int mydomain = ThePatApp->GetTargetDomain();  //152038 get target domain index
  if ( mydomain >= 0 && mydomain < m_pattern_editors.size() )
    return m_pattern_editors[mydomain];
  else return NULL;
}

/// Get the name currently displayed in the Pattern: text field in the
/// window.  Must be freed by the caller with XtFree()
char *PatternControl::GetPatName()
{
  return XmTextGetString(m_patNameText);
}

/// Set the pattern name displayed in the window's pattern: text field
void PatternControl::SetPatName(const char *name)
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternControl::SetPatName(%s)", name?name:"NULL" );
  if ( m_patNameText )
    XmTextSetString(m_patNameText, (char*)( name?name : "" ));
}


//
/// Set the modified-pattern visual indicator (currently, inverting the LTX
/// (now Unison) bitmap)
//
void PatternControl::SetModifiedIndicator(int state)
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternControl::SetModifiedIndicator(%d)", state );
  int howmany = m_pattern_editors.size();

  if ( howmany > 1)   // interrogate the known editors and see about the "I am dirty" vote.
    {
      //  printf ( "PatternControl::SetModifiedIndicator(%d) %d editors\n", state, howmany );
      int nn = 0;
      bool estate = false, ince = false;
      for ( nn=0; nn< howmany; nn++ )  // these are domains...
	{
	  ince = GetDomainPatternEditor(nn)?GetDomainPatternEditor(nn)->GetEditorModified() : false;
	  int ticon = m_domain_tabs->get_tab_icon( nn );
	  // printf ( "PatternControl::SetModifiedIndicator(%d) editor[%d] = %d, ticon = %d \n", state, nn, ince, ticon );
	  if ( ince )
	    {
	      m_domain_tabs->set_tab_icon( nn, 0 ); // update this tab's dirty indicator
	      estate = true; // and adjust the (global) tools indicator too
	    }
	  else
	    m_domain_tabs->set_tab_icon( nn, -1 ); // update this tab's non- dirty status
	  // printf ( "PatternControl::SetModifiedIndicator(%d) the votes are in, the dirty state is %d\n", state, estate );
	  state = estate; // redirect if necessary
	  m_domain_tabs->render(false); // make the render not call XmUpdateDisplay and flush all event queues
 	}
    }

  if (m_modified && state || !m_modified && !state)
    return;

  Pixel bg = 0, fg = 0;
  XtVaGetValues(XtParent(m_ltxLbl), XmNbackground, &bg, XmNforeground, &fg,
		NULL);
  const char *bmFile = EV_NS(tr_find_file(getenv("BITMAP_PATH"), "ltx.bm"));
  XtVaSetValues(m_ltxLbl, XmNlabelType, XmSTRING, NULL);	// 32_to_64_porting
  XtVaSetValues(m_ltxLbl, XmNlabelType, XmPIXMAP, XmNlabelPixmap,
		XmGetPixmap(XtScreen(m_ltxLbl), (char*)bmFile, state ? bg : fg,
			    state ? fg : bg), NULL);	// 32_to_64_porting
  m_modified = state;

  PatternEditor *pattern_editor = GetPatternEditor();  /// MTDHELP this is a hack and will need to be fixed for MTD
  if ( pattern_editor ) pattern_editor->SemSetEditState( m_modified ); // UDIG other edit checker

}

/// set the dir arrow to indicate the direction of the tab traversal. 0 == right, anything else
/// means go down. This function also asks the tool to update the top level menu
void PatternControl::SetTabDir(int moveVertical)
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternControl::SetTabDir(%d)", moveVertical );
  XtVaSetValues(m_dirArrow, XmNarrowDirection,
		moveVertical ? XmARROW_DOWN : XmARROW_RIGHT, NULL);	// 32_to_64_porting

  // now update the top level menus
  ThePatApp->SetVerticalMotionToggle(moveVertical);
}

/// update the pattern type label with the appropriate string
void PatternControl::SetPatTypeName ( const char* execmode_name)
{
  if (execmode_name)
    {
      std::string myname;
      if (execmode_name && execmode_name[0] != '\0' )
	{
	  myname = "Pattern Type : ";
	  myname.append (execmode_name);
	}
      change_motif_label (m_pat_type, myname.c_str() );
    }
  else
    change_motif_label (m_pat_type, "" );
}

///
/// Open an existing pattern, and update the window controls
///
int PatternControl::AttachExistingPattern( const char *patName )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternControl::AttachExistingPattern(%s, %d)", patName? patName: "NULL" );

  // Set the main panel controls to show what's in the pattern
  ThePatApp->SetPatName(patName);  // tell the app
  SetPatName(patName); //  AND sets the m_patNameText widgets text
  SetModifiedIndicator(False);

  PatternEditor *editor = GetPatternEditor();  /// MTDHELP this is a hack and will need to be fixed for MTD
  if (editor == NULL)
    {
      return False;
    }

  activateEditor();

  ThePatApp->ClearUndoList();  // 152653 clears the global undo,redo

  int rtval = editor->AttachExistingPattern(patName  );
  TR_DEBUG2( PATTERN_TOOL, BIT_20, 0, "PatternControl::AttachExistingPattern(%s, %d) returns %d",
	     patName? patName: "NULL",   rtval );

  // loading prologue

  ThePatApp->CheckMenuDimming();  // Reset dimming of menus

  std::string buffer;
  if (ThePatApp->getDisplayAccessAllowed())
      buffer = "Loaded " + (patName ? std::string(patName) : std::string("Anonymous Pattern"));
  else
      buffer = "Object is set to Private and is not viewable " + (patName ? std::string(patName) : "");
  UpdateStatus (buffer.c_str());

  return rtval;
}

///
/// Open an existing pattern, and update the window controls
///
void PatternControl::ClearWindow(int badPattern)
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternControl::ClearWindow(%d)", badPattern);
  int howmany = m_pattern_editors.size();
  if (howmany > 1) // interrogate the known editors for clearing
    {
      int nn = 0;
      for ( nn=0; nn< howmany; nn++ ) // these are domains...
	{
	  if( GetDomainPatternEditor(nn))
	    GetDomainPatternEditor(nn)->ClearWindow(badPattern);
 	}
    }
  else
    {
      // first clear the current (&target domain) pattern
      PatternEditor * patternEditor = GetPatternEditor();
      if (patternEditor)
	{
	  patternEditor->ClearWindow(badPattern);
	}
    }
  deActivateEditor();
}


void PatternControl::ReloadWindow ( bool hrds, bool defs, bool scan, bool ukn )  // clear window for reload
{
  TR_DEBUG4( PATTERN_TOOL, BIT_20, 0, "PatternControl::ReloadWindow(%s,%s,%s,%s)", hrds?"T":"f", defs ?"T":"f", scan ?"T":"f", ukn?"T":"f" );
  int howmany = m_pattern_editors.size();
  if (howmany > 1) // interrogate the known editors for clearing
    {
      int nn = 0;
      for ( nn=0; nn< howmany; nn++ ) // these are domains...
	{
	  if ( ThePatApp->GetUpdateWS(nn) )
	    if( GetDomainPatternEditor(nn))
	      GetDomainPatternEditor(nn)->ReloadDomain ( hrds, defs, scan, ukn );
 	}
    }
  else
    {
      PatternEditor * patternEditor = GetPatternEditor();
      if (patternEditor)
	{
	  patternEditor->ReloadWindow ( hrds, defs, scan, ukn );
	}
    }
  deActivateEditor();
}

/// Called when the Pattern: button is pressed
void PatternControl::patBtnCB(Widget , XtPointer, XtPointer)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternControl::patBtnCB()");
  ThePatApp->FindPattern();
  ThePatApp->givePatDispFocus();
}


/// Called when Return is typed in the pattern name text field
void PatternControl::patNameCB(Widget, XtPointer clientData, XtPointer)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternControl::patNameCB()");
  PatternControl* patControl = (PatternControl*)clientData;
  if (patControl == NULL)
    {
      return;
    }

  ThePatApp->givePatDispFocus();

  char* szPatName = patControl->GetPatName();

  if (szPatName == NULL)
    {
      return;
    }
}



int PatternControl::CheckDomainNextError( bool gothere ) // implementation to seek and display next update workspace errors.
{
  int startDomain = 0;
  int startVector = 0;
  int endDomain = 1;  //single domain value

  if ( ThePatApp->isMTDMode() )
    endDomain = ThePatApp->NumDomains();

  if (m_error_domain != -1)  // look at m_error_domain and m_error_vector to see where to start seeking
    {
      startDomain  = m_error_domain;
      startVector = m_error_vector;
    }
  int domx = 0;
  PatternEditor *patternEditor = NULL;
  for ( domx = startDomain; domx<endDomain; domx++)
    {
      patternEditor = GetDomainPatternEditor (domx);
      if(patternEditor == NULL){ return true; }  // what is wrong now?

      int vector = 0, field = 0, pos = 0;
      Widget focusWidget = patternEditor->GetLastFocus();
      patternEditor->PatternGetCursorPos(focusWidget, &vector, &field, &pos);
      int nVectors = patternEditor->GetData()->NVectors();
      for(int vv=startVector; vv < nVectors; vv++)
	{
	  int badWFRef = 0, badMicro = 0, badLabel = 0, badVec = 0;
	  char *failMap = NULL, *eventMap = NULL, *dspmap = NULL;
	  if(patternEditor->GetData()->IsFailVector(vv, &failMap,  &badWFRef, &badMicro, &badLabel, &eventMap, &dspmap, &badVec))
	    {
	      // check to see if this is the viewed domain
	      if ( m_domain_tabs->selected_tab() != domx )
		select_domain_tab (domx, true);

	      if(failMap != NULL)
		{
		  char *c=NULL;
		  for(c=failMap; *c==' '; c++);
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetVectorId(), c - failMap, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv+1;
		      return false;
		    }
		}
	      else if(eventMap != NULL)
		{
		  char *en=NULL;
		  for(en=eventMap; *en==' '; en++);
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetEventId(), en - eventMap, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv+1;
		      return false;
		    }
		}
	      else if(badLabel)
		{
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetLabelId(), 0, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv+1;
		      return false;
		    }
		}
	      else if(badMicro)
		{
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetMicroId(), 0, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv+1;
		      return false;
		    }
		}
	      else if( badWFRef )  // 152653 add badWFRef back in.
		{
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, PDFV_WFREF, 0, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv+1;
		      return false;
		    }
		}
	      else if(dspmap)
                {
		  char *en=NULL;
		  for(en=dspmap; *en==' '; en++);
		  if(XtClass(focusWidget) == patDispWidgetClass)
                    {
		      if (gothere)
			{
			  PatDispSetCursorPos(focusWidget, vv, PDFV_DSP, en - dspmap, TRUE);// ignore for VLSI
			  patternEditor->GetData()->VectorSelect(vv, vv+1);
			  m_error_domain = domx;
			  m_error_vector = vv+1;
			  return false;
			}
                    }
                }
            }
        }
      // reset these values, we are going to another domain
      m_error_domain = domx+1;
      m_error_vector = -1;
      startVector = 0;
    }
  m_error_domain = -1;
  m_error_vector = -1;
  return true; // we reached the end of all forward seeks
}

int PatternControl::CheckDomainPrevError( bool gothere ) // implementation to seek and display prev update workspace errors.
{
  int startDomain = ThePatApp->NumDomains()-1;

  if (ThePatApp->NumDomains() < 1 ) // let the single domain work
    startDomain = 0;

  int startVector = 0;
  if (m_error_domain != -1)  // look at m_error_domain and m_error_vector to see where to start seeking
    {
      startDomain = m_error_domain;
      startVector = m_error_vector;
    }

  int domx = 0;
  PatternEditor *patternEditor = NULL;
  for(domx=startDomain; domx >= 0; domx--)
    {
      patternEditor = GetDomainPatternEditor(domx);
      if(patternEditor == NULL){ return true; }

      int vector = 0, field = 0, pos = 0;
      Widget focusWidget = patternEditor->GetLastFocus();
      patternEditor->PatternGetCursorPos(focusWidget, &vector, &field, &pos);
      int nVectors = patternEditor->GetData()->NVectors();

      if ( m_error_vector == -1 && startVector == 0 ) // if we come in without startVector set, make it the max.
	startVector = nVectors;

      for(int vv=startVector; vv >= 0; vv--)
	{
	  int badWFRef = 0, badMicro = 0, badLabel = 0, badVec;
	  char *failMap = NULL, *eventMap = NULL, *dspmap = NULL;
	  if(patternEditor->GetData()->IsFailVector(vv, &failMap,  &badWFRef, &badMicro, &badLabel, &eventMap, &dspmap, &badVec))
	    {
	      if ( m_domain_tabs->selected_tab() != domx ) // check to see if this is the viewed domain
		select_domain_tab (domx, true);

	      if(failMap != NULL)
		{
		  char *c=NULL;
		  for(c=failMap; *c==' '; c++);
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetVectorId(), c - failMap, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv-1;
		      return false;
		    }
		}
	      else if(eventMap != NULL)
		{
		  char *en=NULL;
		  for(en=eventMap; *en==' '; en++);
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetEventId(), en - eventMap, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv-1;
		      return false;
		    }
		}
	      else if(badLabel)
		{
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetLabelId(), 0, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv-1;
		      return false;
		    }
		}
	      else if(badMicro)
		{
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, patternEditor->GetMicroId(), 0, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv-1;
		      return false;
		    }
		}
	      else if( badWFRef )  //152653 add badWFRef back in.
		{
		  if (gothere)
		    {
		      patternEditor->PatternSetCursorPos(focusWidget, vv, PDFV_WFREF, 0, TRUE);
		      patternEditor->GetData()->VectorSelect(vv, vv+1);
		      m_error_domain = domx;
		      m_error_vector = vv-1;
		      return false;
		    }
		}
	      else if(dspmap)
                {
		  char *en=NULL;
		  for(en=dspmap; *en==' '; en++);
		  if(XtClass(focusWidget) == patDispWidgetClass)
                    {
		      if (gothere)
			{
			  PatDispSetCursorPos(focusWidget, vv,PDFV_DSP, en - dspmap, TRUE);// ignore for VLSI
			  patternEditor->GetData()->VectorSelect(vv, vv+1);
			  m_error_domain = domx;
			  m_error_vector = vv-1;
			  return false;
			}
                    }
                }
            }
        }
      // reset these values, we are going to another domain
      m_error_domain = domx-1;
      m_error_vector = -1;
      startVector = 0;
    }
  m_error_domain = -1;
  m_error_vector = -1;
  return true; // we reached the end of all forward seeks
}


void PatternControl::SeekNextError()  // way to seek next error without arguments
{
  bool loopme = false;
  do
    {
      loopme = CheckDomainNextError( true );
      if (loopme)
	if(ThePatApp->GetDialog()->QuestionDialog("Continue searching from\n"
						  "start of pattern?", 2, "Continue", "Cancel") != 0) loopme = false;
    }
  while ( loopme == true );

}

void PatternControl::SeekPrevError()  // way to seek prev error without arguments
{
  bool loopme = false;
  do
    {
      loopme = CheckDomainPrevError(true);
      if( loopme )
	if ( ThePatApp->GetDialog()->QuestionDialog("Continue searching from\n"
						    "end of pattern?", 2, "Continue", "Cancel") != 0) loopme = false;
    }
  while ( loopme == true );
}


/*******************************************************************/
/*                                                                 */
/* NAME:      mouseScroll                                          */
/*                                                                 */
/* FUNCTION:  do scrolling on button 4 and 5                       */
/*            scrolling width depend on shift and control keys     */
/*            without pressed key the scrollwidth 1/2 page         */
/*            with the control key                1   page         */
/*            with the shift key                  1   line         */
/*            Control + Shift is handled as Shift                  */
/*                                                                 */
/* INPUT:     Widget w              not relevant                   */
/*            XtPointer client_data really the scrollbar widget    */
/*            Xevent                the mosuse button event        */
/*                                                                 */
/* OUTPUT:    -                                                    */
/*                                                                 */
/* RETURN:    -                                                    */
/*                                                                 */
/* REMARKS:   Scrolling don't modify the selection.                */
/*            VG fixed unmodified scroll value, protected          */
/*            pointer values                                       */
/*                                                                 */
/*******************************************************************/
static void patMouseScroll(Widget wid, XtPointer client_data, XEvent *event)
{
  Widget scrollbar = (Widget)client_data;
  int value_return = 0;
  int slider_size_return = 0;
  int increment_return = 0;
  int page_increment_return = 0;
  int count = 0;
  int step = 0;

  // protect our pointers a little.
  if ( scrollbar == NULL || event == NULL ) return;
  if ( !XmIsScrollBar(scrollbar) ) return;

  // get values for the scrollbar state
  XmScrollBarGetValues ( scrollbar,           // widget
			 &value_return,        // Returns the ScrollBars slider position
			 &slider_size_return,  // size of the slider
			 &increment_return,    // amount of increment and decrement
			 &page_increment_return); // amount of page increment and decrement

  // calculate the step wide according to the pressed keys
  if ( event->xbutton.state & ShiftMask ) // shift == single step
    step = 1;
  else if ( event->xbutton.state & ControlMask ) // ctrl = page
    step = page_increment_return;
  else // without a pressed key, the scrollwidth is 1/2 page...
    {
      // step = page_increment_return >> 1;  (yeah, under ideal conditions...)
      step = (page_increment_return/4);  // may want to adjust this number
      if (step == 0) step = 1; // fallback for calculation failure
    }

  if ( event->xbutton.button == Button4 )
    {
      value_return -= step;
      if ( value_return < 0 )
	value_return = 0;
    }
  else if ( event->xbutton.button == Button5 )
    { // and the max value for increment
      XtVaGetValues(scrollbar, XmNmaximum, &count, NULL);
      value_return += step;
      if ( value_return > count - slider_size_return )
	value_return = count - slider_size_return;
    }

  // finally perform scrolling with the calculated step
  if ( event->xbutton.button == Button4
       || event->xbutton.button == Button5 )
    {
      XmScrollBarSetValues (scrollbar,              // widget
			    value_return,           // value
			    slider_size_return,     // slider_size
			    increment_return,       // increment
			    page_increment_return,  // page increment
			    True);                  // call notify callbacks
    }
}

/*******************************************************************/
/*                                                                 */
/* NAME:      xmAddMouseEventHandler                               */
/*                                                                 */
/* FUNCTION:  Register the event handler for the button 4 and 5    */
/*                                                                 */
/* INPUT:     Widget widget is The list/text widget                */
/*                                                                 */
/*******************************************************************/
void AddPatMouseEventHandler( Widget widget )
{
  Widget scrollbar = NULL;

  XtVaGetValues( widget, patDispNvScrollBar, &scrollbar, NULL);

  TR_DEBUG3( PATTERN_TOOL, BIT_10, 0,
	     "AddPatMouseEventHandler(%X) %s, sb=%X",
	     widget, XmIsScrollBar(widget)?"is a Scrollbar":"some widget", scrollbar );

  if ( XmIsScrollBar(scrollbar ) )
    {
       /* handler for the scrolledList/ScrolledText */
      XtAddEventHandler(widget, ButtonReleaseMask, False,
			(XtEventHandler) patMouseScroll, scrollbar);

      /* and for the scrollbar itself */
      XtAddEventHandler(scrollbar, ButtonReleaseMask, False,
			(XtEventHandler) patMouseScroll, scrollbar);
    }
}


/// API to set the cursor position, and tell the data source we are moving
void PatternEditor::PatternSetCursorPos(Widget ww, int vv, int field, int pos, int scrollTo)
{
  TR_DEBUG5( PATTERN_TOOL, BIT_20, 0, "PatternEditor::PatternSetCursorPos(%X,%d,%d,%d,%d )", ww, vv, field, pos, scrollTo);
  CapPatted *cpx = GetDataPort( ww );
  if (cpx )
    {
      cpx->scrollto( vv, scrollTo, -1 );
    }

  if (XtClass(ww) == patDispWidgetClass)
    {
      PatDispSetCursorPos(ww, vv,field, pos, scrollTo);
    }
}

/// API to get the cursor position
void PatternEditor::PatternGetCursorPos(Widget ww, int *vector, int *field, int *pos)
{
  if (XtClass(ww) == patDispWidgetClass)
    {
      PatDispGetCursorPos(ww, vector, field, pos);
      TR_DEBUG4( PATTERN_TOOL, BIT_20, 0, "PatternEditor::PatternGetCursorPos (%X,%d,%d,%d)", ww, vector, field, pos );
    }
}

/// API to get the scrolled position
void PatternEditor::PatternGetScrollPos(Widget ww, int *topVector, int *topVectorLine)
{
  if (XtClass(ww) == patDispWidgetClass)
    {
      PatDispGetScrollPos(ww, topVector, topVectorLine);
      TR_DEBUG3( PATTERN_TOOL, BIT_20, 0, "PatternEditor::PatternGetScrollPos(%X,%d,%d)", ww, topVector, topVectorLine );
    }
}

/// API to set the scroll position, and tell the data source we are moving
void PatternEditor::PatternScrollTo(Widget ww, int newTopVector, int newVectorLine)
{
  TR_DEBUG3( PATTERN_TOOL, BIT_20, 0, "PatternEditor::PatternScrollTo (%X,%d,%d)", ww, newTopVector, newVectorLine );
  CapPatted *cpx = GetDataPort( ww );
  if (cpx )
    {
      cpx ->scrollto(newTopVector, newVectorLine, -1 );
    }

  if (XtClass(ww) == patDispWidgetClass)
    {
      PatDispScrollTo(ww, newTopVector, newVectorLine);
    }
}


/**
 * Close the currently displayed pattern and update the window controls.
 * Setting badPattern to TRUE means the window needs to be cleared because
 * of a problem with the pattern (for example it has been deleted by another
 * pattern tool), and the user shouldn't be asked and the pattern shouldn't
 * be unregistered from the delete/modify/remap notification mechanism.
 *
 * @param badPattern
 */
void PatternEditor::ClearWindow(int badPattern)
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::ClearWindow (%d)", badPattern );
  // If the window contains modified data, ask first before dumping
  if (!badPattern && m_patData.IsModified())
    if (ThePatApp->GetDialog()->WarningDialog("Discard changes to %s?", 2,
					      "Discard", "Cancel", ThePatApp->GetPatName()?ThePatApp->GetPatName():"the loaded pattern"   ) != 0)
      return;
#if 1
  HeaderDataArray *hdrs = ThePatApp->GetHeaderDataArray( GetDomain() );  // this only work in a single domain scenerio
  //  printf ("PatternEditor::ClearWindow(%d) domain[%d], hdr = %p\n",  badPattern, GetDomain(), hdrs );
  if (hdrs)
    hdrs->Clear();
#else

      int nn = 0, doms = ThePatApp->NumDomains();
      HeaderDataArray *hdr = NULL; // ThePatApp->GetHeaderDataArray( ThePatApp->GetTargetDomain() );
      for ( nn=0; nn<doms; nn++)
	{
	   hdr = ThePatApp->GetHeaderDataArray(nn);
	  if (hdr )
	    {
	      hdr->Clear();
	    }
	}
#endif

  // Do the real work
  m_ignoreMod = True;

  //  printf ( "clearing DefaultsEditor, ScanEditor \n" );
  if ( ThePatApp->GetDefaultsEditor() ) // clear DefaultsEditor
    {
      ThePatApp->GetDefaultsEditor()->GetData()->Clear();
      //   ThePatApp->GetDefaultsEditor()->GetData()->setVirtualVectors (0);
    }
  if ( ThePatApp->GetScanEditor())  // clear ScanEditor
    {
      ThePatApp->GetScanEditor()->GetData()->Clear();
      //    ThePatApp->GetScanEditor()->GetData()->setVirtualVectors (0);
    }

  m_patData.Clear();

  m_ignoreMod = False;

  // Discard the undo/redo lists
  ThePatApp->ClearUndoList();  // 152653 clears the global undo,redo

  SetModifiedIndicator(False);
  _control->SetPatTypeName (  "" );  // LTXun25900  2-27-03 VG

  // Update menu dimming
  ThePatApp->CheckMenuDimming();
}


void PatternEditor::ReloadWindow ( bool hrds, bool defs, bool scan, bool ukn )  // clear window for reload
{
  TR_DEBUG4( PATTERN_TOOL, BIT_20, 0, "PatternEditor::ReloadWindow (%s,%s,%s,%s)", hrds?"T":"f", defs?"T":"f",  scan?"T":"f", ukn ?"T":"f" );

  if ( hrds ) // flag to clear headers, we'll assume they will be reloaded
    {
      int nd = ThePatApp->NumDomains(); // for MTD patterns this number is correct.
      if( nd == 0 ) nd = 1; // for SDM patterns, they are counted as having 0 domains, but for a loop, they need to have 1.
      int nn = 0, doms = nd;
      HeaderDataArray *hdr = NULL; // ThePatApp->GetHeaderDataArray( ThePatApp->GetTargetDomain() );
      for ( nn=0; nn<doms; nn++)
	{
	   hdr = ThePatApp->GetHeaderDataArray(nn);
	  if (hdr )
	    {
	      hdr->Clear();
	    }
	}
    }

  // Do the real work
  m_ignoreMod = True;

  if ( ThePatApp->GetDefaultsEditor() && defs ) // clear DefaultsEditor
    {
      ThePatApp->GetDefaultsEditor()->GetData()->Clear();
    }
  if ( ThePatApp->GetScanEditor() && scan )  // clear ScanEditor
    {
      ThePatApp->GetScanEditor()->GetData()->Clear();
    }

  m_patData.Clear();

  m_ignoreMod = False;

  // Discard the undo/redo lists
  ThePatApp->ClearUndoList();  // 152653 clears the global undo,redo

  // we dont do this on a reload...  SetPatName("");

  SetModifiedIndicator(False);
  // we dont do this on a reload...  _control->SetPatExecMode (  "" );  // LTXun25900  2-27-03 VG

  // Update menu dimming
  ThePatApp->CheckMenuDimming();
}

void PatternEditor::ReloadDomain ( bool hrds, bool defs, bool scan, bool ukn )  // clear doamin for reload
{
  TR_DEBUG5( PATTERN_TOOL, BIT_20, 0, "PatternEditor::ReloadDomain  (%s,%s,%s,%s) domain[%d]",
	     hrds?"T":"f", defs?"T":"f",  scan?"T":"f", ukn ?"T":"f",  GetDomain() );

  if ( hrds ) // flag to clear headers, we'll assume they will be reloaded
    {
      int nd = ThePatApp->NumDomains(); // for MTD patterns this number is correct.
      if( nd == 0 ) nd = 1; // for SDM patterns, they are counted as having 0 domains, but for a loop, they need to have 1.
      int nn = 0, doms = nd;
      HeaderDataArray *hdr = NULL; // ThePatApp->GetHeaderDataArray( GetDomain() );
      // for ( nn=0; nn<doms; nn++)
      nn = GetDomain();
	{
	  hdr = ThePatApp->GetHeaderDataArray(nn);
	  if (hdr )
	    {
	      hdr->Clear();
	    }
	}
    }

  // Do the real work
  m_ignoreMod = True;  // turn off undo system

  if ( ThePatApp->GetTargetDomain() == GetDomain() ) // only do this if we are the target domain
    {
      if ( ThePatApp->GetDefaultsEditor() && defs ) // clear DefaultsEditor
	{
	  ThePatApp->GetDefaultsEditor()->GetData()->Clear();
	}
      if ( ThePatApp->GetScanEditor() && scan )  // clear ScanEditor
	{
	  ThePatApp->GetScanEditor()->GetData()->Clear();
	}
    }

  m_patData.Clear();

  m_ignoreMod = False;

#if 0  // do this in the finalize function for reloadpattern.

  // Discard the undo/redo lists
  ThePatApp->ClearUndoList();  // 152653 clears the global undo,redo

  // we dont do this on a reload...  SetPatName("");

  SetModifiedIndicator(False);
  // we dont do this on a reload...  _control->SetPatExecMode (  "" );  // LTXun25900  2-27-03 VG

  // Update menu dimming
  ThePatApp->CheckMenuDimming();

#endif
}


/// attachExistingPattern is the tail end of loading the pattern,
/// aun updates the gui pattern status portions of the tool.
void PatternEditor::attachExistingPattern(const char *patName  )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::attachExistingPattern(%s)", patName?patName:"NULL"  );

  // Discard the local undo/redo lists

  // flash reducer  152653
  //  ClearUndoLists();

  // MTD moved to PatternControl...
//   // Set the main panel controls to show what's in the pattern
//   ThePatApp->SetPatName(patName);  // tell the app
//   if (_control)
//     {
//       _control->SetPatName(patName); //  AND sets the m_patNameText widgets text
//       _control->SetModifiedIndicator(False);
//       // done later in UDIG   _control->SetPatExecMode ( "" );  // LTXun25900  2-27-03 VG
//     }
//   // Reset dimming of menus
//   ThePatApp->CheckMenuDimming();
//
//   int is_single_segment = TRUE;  // single domain...?
//   int patType = 0;
//
//   char buffer[1024];
//   sprintf (buffer, "Loaded %s ", // [type]%s %s%s [vectors]%ld [SyncRefs]%d",
// 	   patName ? patName : "Anonymous Pattern" //,
// 	   );
//   UpdateStatus ( buffer );
}

///
/// Create a pattern display widget, and the scroll-bars it requires, contained
/// in a form widget, which arranges the scroll bars around the widget.  Also
/// creates the associated background menu.  Returns the pattern display widget.
///
Widget PatternEditor::createPatDispForm(int panePosition, int domain_number )
{
  TR_DEBUG2( PATTERN_TOOL, BIT_20, 0, "PatternEditor::createPatDispForm (%d, %d)", panePosition, domain_number );
  Widget form = NULL, vScrollBar = NULL, hScrollBars[N_PAT_HORIZ_FIELDS];
  Widget linkToggle = NULL;

  // Create a form to hold the pattern display widget and all its
  // associated scroll bars (1 vertical and N_FIELDS horizontal)
  form = XtVaCreateManagedWidget("patDispForm", xmFormWidgetClass,
				 m_splitPane, XmNdefaultButton, NULL,
				 XmNpositionIndex, panePosition, NULL);		// 32_to_64_porting

  // Create the horizontal scroll bars with temporary spacing, to be cor-
  // rected later by the pattern display widget when it knows its final size
  for (int i = 0; i < N_PAT_HORIZ_FIELDS; i++)
    {
      EV_String buf;
      buf.sprintf("hScrollBar%d", i);
      hScrollBars[i] = XtVaCreateManagedWidget(buf.getSafeString(),
					       xmScrollBarWidgetClass, form,
					       XmNorientation, XmHORIZONTAL,
					       XmNbottomAttachment, XmATTACH_FORM,
					       XmNleftAttachment, XmATTACH_FORM,
					       XmNleftOffset, i*5, NULL);	// 32_to_64_porting
    }
  // Create the vertical scroll bar
  vScrollBar = XtVaCreateManagedWidget("vScrollBar", xmScrollBarWidgetClass,
				       form,XmNtopAttachment, XmATTACH_FORM,
				       XmNrightAttachment, XmATTACH_FORM,
				       XmNbottomAttachment, XmATTACH_WIDGET,
				       XmNbottomWidget, hScrollBars[0], NULL);	// 32_to_64_porting

  // Create the pattern display widget, and pass it all the scroll bar
  // widget ids for it to manage
  Widget patDisp = XtVaCreateManagedWidget("patDisp", patDispWidgetClass, form,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_WIDGET,
					   XmNbottomWidget, hScrollBars[0],
					   XmNrightAttachment, XmATTACH_WIDGET,
					   XmNrightWidget, vScrollBar,
					   patDispNdata, &m_patData,
					   patDispNvScrollBar, vScrollBar,
					   patDispNindexScrollBar, hScrollBars[HF_INDEX],
					   patDispNlabelScrollBar, hScrollBars[HF_LABEL],
					   patDispNvectorScrollBar, hScrollBars[HF_VECTOR],
					   patDispNwfRefScrollBar, hScrollBars[HF_WFREF],
					   patDispNmicroInstScrollBar, hScrollBars[HF_MICRO],
					   patDispNdspControlScrollBar, hScrollBars[HF_DSP],
					   patDispNeventScrollBar, hScrollBars[HF_SYNC],
					   patDispNcommentScrollBar, hScrollBars[HF_COMMENT], NULL);	// 32_to_64_porting
  XtAddCallback(patDisp, patDispNfocusCallback, focusCB, this);


  //add tight coupling link toggle widget
  XmString st1 = XmStringCreateSimple((char *)"");
  linkToggle = XtVaCreateManagedWidget("linkToggle", xmToggleButtonWidgetClass, form,
				       XmNlabelString, st1,
				       XmNbottomAttachment, XmATTACH_FORM,
				       XmNrightAttachment, XmATTACH_FORM,
				       XmNbottomOffset, -6,
				       XmNrightOffset, -9,
				       XmNset, false, NULL);	// 32_to_64_porting

  XtAddCallback( linkToggle, XmNvalueChangedCallback, PatternEditor::linkChangedCB, (XtPointer)this);

  XmStringFree(st1);
  XtUnmanageChild(linkToggle);  // and unmanage it, only MTD patterns will show it

  // Install sick hack for getting rid nasty BulletinBoard behavior
  overrideBBTranslations(patDisp);

  // Create background menus
  XtVaSetValues(patDisp,
		patDispNheaderBGMenuPane,m_BGMenus->CreateHeaderBGMenu(patDisp),
		patDispNvectorBGMenuPane,
		m_BGMenus->CreateMSDIVectorBGMenu(patDisp), NULL);

  // add M2 mouse wheel operations
  AddPatMouseEventHandler(patDisp);


  // create data supplier
  edded *cpe = new edded ( GetCapPort(), "Pattern.patedit.Table", patDisp, domain_number );
  // printf ( "create an edded for domain[%d] m_widget = %p, patdata = %p ed = %p, edded = %p\n", domain_number, patDisp, &m_patData, this, cpe );
  m_capData.push_back (cpe); // insert it into vector
  ThePatApp->RegisterUiblock((UIBlock*)cpe ); // and register it with the patapp

  XtAddCallback( patDisp, XmNdestroyCallback, destroyPatEdCB, (XtPointer)this ); // hacky in loose destruction coupling

  return(patDisp);
}

//
/// Refresh the data portion of the display (as for when coloring is changed
/// externally by changing the default waveform table).
//
void PatternEditor::RefreshDisplay()
{
  TR_DEBUG1( PATTERN_TOOL, BIT_20, 0, "PatternEditor::RefreshDisplay() %d panes", m_nPanes );
  for (int i=0; i<m_nPanes; i++)
    PatDispRefreshDataDisplay((PatDispWidget)m_patDispPanes[i]);
}


// MTD editors can be dirty or not, and the PatternControl
// will have to decide who votes to show the tools indicator.
bool PatternEditor::GetEditorModified() const // is this editor dirty
{
  return m_patData.IsModified();
}

//
/// Called when the user makes a modification to the pattern displayed in
/// the window by the pattern data modification callback.  Inverts the LTX
/// bitmap, and saves modification information for undo
//
void PatternEditor::handleModify(int vector, int nVectorsInserted,
                                     int nVectorsDeleted, int , int inField, int fieldPos,
                                     int nCharsInserted, int nCharsDeleted, int ,
                                     const char *deletedText)
{
  TR_DEBUG10( PATTERN_TOOL, BIT_20, 0, "PatternEditor:: handleModify(V%d,%d,%d, F%d,%d, C%d,%d, `%s`) %X, m_ignoreMod=%d",
	     vector,
	     nVectorsInserted,  nVectorsDeleted,
	     inField, fieldPos,
	     nCharsInserted, nCharsDeleted,
	     deletedText?deletedText:"NULL", this, m_ignoreMod );

  // Save changes for undo
  pUndoData * undo = ThePatApp->GetUndo();
  int oldUndoState = undo->UndoDataAvailable(&m_patData);
  int oldRedoState = undo->RedoDataAvailable(&m_patData);
  Boolean isModified = (oldUndoState == True); // 121348 08-27-2008 AE - extant undo data implies modified

//   printf ( "PatternEditor::handleModify(%d) oldUndoState=%d, oldRedoState=%d,     isModified=%d \n",
// 	   vector, oldUndoState,oldRedoState, isModified );


  if (!m_ignoreMod && ( nVectorsInserted != 0 || nVectorsDeleted != 0 ||
			nCharsInserted != 0 || nCharsDeleted != 0))
    {
      TR_DEBUG4( PATTERN_TOOL, BIT_20, 0, "PatternEditor:: handleModify(V%d,`%s`), ou=%d,or=%d, SaveUndoInformation ",
		 vector, deletedText?deletedText:"NULL", oldUndoState, oldRedoState );
      undo->SaveUndoInformation( &m_patData, vector, inField, fieldPos,
				 nVectorsInserted, nVectorsDeleted, nCharsInserted,
				 nCharsDeleted, deletedText, !isModified);
    }

  // Update modified indicator
  // 121348 08-28-2008 AE - note that we leave the widget as reflecting
  // the actual state of the data, rather than the undo state.
  _control->SetModifiedIndicator( m_patData.IsModified());

  // Change menu dimming if selection or undo status changed
  Selection *sel = m_patData.GetSelection();
  if (sel->Type() != m_lastSelType ||
      oldUndoState != undo->UndoDataAvailable() ||
      oldRedoState != undo->RedoDataAvailable())
    ThePatApp->CheckMenuDimming();
  if (sel->Type() != m_lastSelType)
    m_replaceDialog->CheckButtonDimming();
  m_lastSelType = sel->Type();
}


////////////////////////////////////////////////////////////////////////////////////
//
//                  U D I G   P A T T E R N   T E C H
//
////////////////////////////////////////////////////////////////////////////////////
//
/// Cancel any current dialogs, regardless of what the user may have entered.
/// 117814 2007-12-07 MEM
void PatternEditor::AbortDialogs(int /* leaveLogDialog */)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_20, 0, "PatternEditor::AbortDialogs()" );
  ThePatApp->GetDialog()->AbortDialog();

  bool leaveEditDialogs = ThePatApp->LeaveEditDialogs(); // 121184 07-30-2008 AE

  if (m_object_finder && !leaveEditDialogs)
    {
      m_object_finder->Hide();
    }
  if (m_replaceDialog)
    {
      m_replaceDialog->Cancel();
    }
}


// UDIG other edit checker if sem is free
// returns true if the sem is avaliable and another patternTool
// has edits on the same pattern. Returns false if there are
// no other patternTools, or if it cant get the sem, or it can get
// the sem and the other tools either arent looking at the same
// pattern, or they are looking at the same pattern but do not
// have edits on it.
int PatternEditor::SemOtherEditChecker()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock )  // if we can get the sem, or we have the sem...
    {
      char *mypatname = GetPatName();
      EV_Comm_Container *commholder = EV_CURTP->GetCommContainer(); // 88214 9/28/04 VG
      if ( commholder)   // search the ComContainer for patternTools...
	{
	  int nn=0;
  	  EV_Comm *mycomm = NULL;
	  for ( nn=-0; nn<commholder->num_comm(); nn++)
	    {
	      mycomm = commholder->get_comm(nn);
	      if (mycomm)  // check the comm if its a patternTool and not ourself.
		{
		  char *toolname = mycomm->get_tool_name(); // get the comm tool name
		  if ( toolname )
		    {
		      if( strcmp( toolname, "patternTool" ) == 0 )  // is ist a patternTool?
			{
			  if ( mycomm->get_child_pid() != getpid() ) // we are not us
			    {
			      if ( mycomm->get_child_pid() > 0 ) // it appears to be living...
				{
				  if ( kill( mycomm->get_child_pid(), 0 ) == -1 ) // watch out for zombie comms from crashes
				    {                                             // and finish them off 151643
				      mycomm->set_opt_uif1 ( "" ); // clear pattern name
				      mycomm->set_uif3 (0);        // not editing any pattern
				      return 0;                    // double tapped, return 0
				    }
				  else
				    {
				      const char *objnam = mycomm->get_opt_uif1();
				      if ( objnam && strcmp ( objnam, mypatname) == 0 && mycomm->get_uif3() > 0 ) // other patterntool is editting the same pattern
					{
					  if (mypatname) XtFree(mypatname);
					  return mycomm->get_child_pid();  // i knew this would happen. return the offending pid
					}
				    }
				}
			    }
			}
		    }
		}
	    }
	}
      if (mypatname) XtFree(mypatname);
    }
  return 0; // 151643 return 0 if there are no conflicts
}


// UDIG set edit state if sem is free
void PatternEditor::SemSetEditState( int sses )
{
  TR_DEBUG2( PATTERN_TOOL, BIT_20, 0, "PatternEditor::SemSetEditState(%d) sem=%d",
	     sses,  SharedMemory::Locked() );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (  tryShmLock )  // if we can get the sem, or we have the sem...
    {
      EV_Comm_Container *commholder = EV_CURTP->GetCommContainer(); // 88214 9/28/04 VG
      if ( commholder)   // search the ComContainer for patternTools...
	{
	  EV_Comm *mycomm = commholder->lookup_comm ( WindowID ); // find by child window id
	  if (mycomm)
	    {
	      mycomm->set_uif3 (sses);
	    }
	}
    }
}
