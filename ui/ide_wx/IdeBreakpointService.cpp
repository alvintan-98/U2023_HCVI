//
// Copyright (C) LTX 2007  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeDebugService.cpp
// Created: May 24, 2007
// Description:
//  debugger integration  
#include <sys/types.h>
#include <sys/wait.h>

#ifndef ENVISIONSUPPORTH
#include <enVisionSupport.h>
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif
#ifndef _WX_FILEDLG_H_BASE
#include <wx/filedlg.h>
#endif

#ifndef  IDETRANSCRIPT_H 
#endif
 
#ifndef IDESTCEDITOR_H
#include "IdeStcEditor.h"
#endif

#ifndef IDESTATUSBAR_H
#endif

#include <wx/log.h>
#include <wx/tokenzr.h>
#include "wx/sheet/sheetspt.h"
#include "wx/sheet/sheetatr.h"
#include <wx/textdlg.h>

#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif

#ifndef IDEBREAKPOINTSERVICE_H
#endif

#include <wx/regex.h>//AA.
#include <FindHelper.h>//AA.

extern const char *breakpoint_set[];

IMPLEMENT_DYNAMIC_CLASS(IdeBreakpointDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(DebugBreakpointView, ewView)

BEGIN_EVENT_TABLE ( BrkWindow, wxPanel )
  EVT_SET_FOCUS(               BrkWindow::OnFocusWindow)  // who has the focus?
  EVT_FIND( wxID_ANY,          DebugBreakpointView::OnFind )  // find implementation
  EVT_FIND_NEXT(wxID_ANY,      DebugBreakpointView::OnFind )
  EVT_FIND_CLOSE(wxID_ANY,     DebugBreakpointView::OnFind )
  EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, BrkWindow::OnCellRightDown )
  EVT_MENU_RANGE ( IDE_DEBUG_BRK1, IDE_DEBUG_BRK9, BrkWindow::MenuCommand )  
END_EVENT_TABLE ()

 

newBreakpointDlog ::newBreakpointDlog(wxWindow* parent, 
				      wxWindowID id, 
				      const wxString& title, 
				      const wxPoint& pos,
				      const wxSize& size, 
				      signed int style, 
				      const wxString& name)
  : guibuilderDialog (parent, id, title, pos, size, style, name)
{
}

newBreakpointDlog::~newBreakpointDlog()
{
}

void newBreakpointDlog::OnButtonClick(wxCommandEvent& event )
{
  wxTextCtrl *l_func = (wxTextCtrl*)FindWindowById ( GetHandle("func"), this ); 
  wxTextCtrl *l_line = (wxTextCtrl*)FindWindowById ( GetHandle("line"), this );  
  // if its a radio button, we'll need to gray a text fields accordingly
  if ( event.GetId() == GetHandle("frb"))  // check the radio button state?
    {
       l_func->Enable(true);
       l_line->Enable(false);
    }
  else if (event.GetId() == GetHandle("lrb")) 
    {
       l_func->Enable(false);
       l_line->Enable(true);
    }
  if (event.GetId() == GetHandle("fsb") ) 
    {
      // if its the fsb button, bring up a fsb and send results into text field
      wxLogNull MakeDirDlogShowUpFaster; // magic to stop spinning on missing links
      wxGenericFileDialog dfile(this, "Select a file", wxEmptyString, wxEmptyString, 
			 "Source Files (*.c;*.cxx;*.cpp;*.cc;*.h;*.hxx;*.hpp;*.hh)|*.c;*.cxx;*.cpp;*.cc;*.h;*.hxx;*.hpp;*.hh| All Files (*)|*",   // hnalband: SPR156507 - was "Source Files (*.cpp;*.h)|*.cpp;*.h| All Files (*)|*".
			 wxFD_OPEN|wxFD_FILE_MUST_EXIST, 
			 wxDefaultPosition);
      SharedMemory::reverse_lock reverseShmLock;
      if(dfile.ShowModal() == wxID_OK)
	{
	  wxTextCtrl *l_fname = (wxTextCtrl*)FindWindowById ( GetHandle("fname"), this ); 
	  l_fname->SetValue (dfile.GetPath());
	}
    }
}

void newBreakpointDlog::MapDialog()
{
  wxRadioButton *l_frb = ( wxRadioButton *)FindWindowById ( GetHandle("frb"), this ); 
  wxRadioButton *l_lrb = ( wxRadioButton*)FindWindowById ( GetHandle("lrb"), this ); 
  wxTextCtrl *l_func = ( wxTextCtrl *)FindWindowById ( GetHandle("func"), this ); 
  wxTextCtrl *l_line = ( wxTextCtrl*)FindWindowById ( GetHandle("line"), this );  
  
  Connect( GetHandle("fsb"), wxEVT_COMMAND_BUTTON_CLICKED,
	   wxCommandEventHandler ( newBreakpointDlog::OnButtonClick), NULL, this );  
  Connect( GetHandle("frb"), wxEVT_COMMAND_RADIOBUTTON_SELECTED,
	   wxCommandEventHandler ( newBreakpointDlog::OnButtonClick), NULL, this );
  Connect( GetHandle("lrb"), wxEVT_COMMAND_RADIOBUTTON_SELECTED,
	   wxCommandEventHandler ( newBreakpointDlog::OnButtonClick), NULL, this );
  
  if (l_frb->GetValue()) // functions button set
    {
      l_func->Enable();
      l_line->Enable (false);
    }
  else if ( l_lrb->GetValue()) // linenumber button set
    {
      l_func->Enable(false);
      l_line->Enable ();
    }
}


void make_new_breakpoint_dialog( IdeFrame *parent )
{ 
  int returncode = wxID_ANY;  // the results of the dialog box interaction
  wxGuiBuilder 
    gbf(      
	"V{                                                                             "
	"   F(,2 c1,1){ %w.2a                                                           "
	"      ['Filename']:fsb     [------------]+:fname                               "
 	"      (.)'Line Number':lrb [------------]+:line                                "
	"      ( )'Function':frb    [------------]+:func                                "
	"      'Condition'          [------------]+:cond                                "
	"    }+,1                                                                       "
	"	<hdiv>+                                                                 "
	"    H{ [_CANCEL_] [_OK_] }>                                                    "
	"}                                                                              " 
	);

  // define controls which we need to perform actions on
  wxButton *m_fsb = NULL;
  wxRadioButton *m_frb = NULL, *m_lrb = NULL;
  wxTextCtrl *m_fname = NULL, *m_func = NULL, *m_line = NULL, *m_condition=NULL;
   
  // tell the guibuilder about them
  gbf << wxGbRadioButton(wxT("frb"), &m_frb );
  gbf << wxGbRadioButton(wxT("lrb"), &m_lrb );
  gbf << wxGbButton(wxT("fsb"), &m_fsb);    
  gbf << wxGbTextCtrl( wxT("fname"), &m_fname );
  gbf << wxGbTextCtrl( wxT("func"), &m_func );
  gbf << wxGbTextCtrl( wxT("line"), &m_line );
  gbf << wxGbTextCtrl( wxT("cond"), &m_condition );
  
  signed int def_x = -1, def_y = -1, def_w = 500, def_h = 190; // dialog box config
  wxSize minsize(def_w,def_h);
  if( parent->GetSettings()->IsOk ("/NewBrkDialog/x") == wxConfigBase::Type_Integer )
    def_x = parent->GetSettings()->GetLong ( "/NewBrkDialog/x" );
  if( parent->GetSettings()->IsOk ("/NewBrkDialog/y") == wxConfigBase::Type_Integer )
    def_y = parent->GetSettings()->GetLong ( "/NewBrkDialog/y" );
  if( parent->GetSettings()->IsOk ("/NewBrkDialog/w") == wxConfigBase::Type_Integer )
    def_w = parent->GetSettings()->GetLong ( "/NewBrkDialog/w" );
  if( parent->GetSettings()->IsOk ("/NewBrkDialog/h") == wxConfigBase::Type_Integer )
    def_h = parent->GetSettings()->GetLong ( "/NewBrkDialog/h" );  
  
  newBreakpointDlog *bdialog = new newBreakpointDlog( parent, wxID_ANY,  
						      wxT("New Breakpoint"),
						      wxPoint(def_x,def_y),
						      wxSize(def_w,def_h),
                 wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  
  // create subsitutes, if required.

  if( gbf.Build( bdialog, wxID_ANY)) // build the guibuilder collection
    {
      // dlg->SetSizerAndFit(gbf.GetSizer());
      bdialog->SetSizer(gbf.GetSizer());
      bdialog->SetMinSize ( minsize ); // use programmer minimum, not config size
      if (def_x == -1 && def_y == -1) // center initally, then use config numbers
	bdialog->Centre(); 
      
      // register our controls of interest ( are the ids valid earlier?)
      bdialog->RegisterControl ( "frb", m_frb->GetId() );
      bdialog->RegisterControl ( "lrb", m_lrb->GetId() );
      bdialog->RegisterControl ( "fsb", m_fsb->GetId() );
      bdialog->RegisterControl ( "fname", m_fname->GetId() );
      bdialog->RegisterControl ( "func", m_func->GetId() );
      bdialog->RegisterControl ( "line", m_line->GetId() );
      bdialog->RegisterControl ( "cond", m_condition->GetId() );

      // call the map method, preset states, assign event handlers
      bdialog->MapDialog();

      {
        SharedMemory::reverse_lock reverseShmLock;
        returncode = bdialog->ShowModal();  // show dialog and capture results 
      }

      // call the unmap method (none yet)
      bdialog->UnmapDialog();

      wxSize xsize = bdialog->GetSize(); // save the current size back to config
      wxPoint xpos = bdialog->GetPosition();
      parent->GetSettings()->ObtainLong ("/NewBrkDialog/x", 0, xpos.x );
      parent->GetSettings()->ObtainLong ("/NewBrkDialog/y", 0, xpos.y );
      parent->GetSettings()->ObtainLong ("/NewBrkDialog/w", 0, xsize.GetWidth() );
      parent->GetSettings()->ObtainLong ("/NewBrkDialog/h", 0, xsize.GetHeight() );

      if ( returncode == wxID_CANCEL || returncode == wxID_ANY ) // cancel or escape
	{
	  bdialog->Destroy();
	  return; // do nothing
	}
      else if ( returncode == wxID_OK ) // do the dialog function
	{
	  // parent = frame... get debug doc
	  IdeDebugDocument *debugdoc = (IdeDebugDocument*)parent->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 
	  if ( debugdoc )
	    {
	      debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
	      debuggerController *ctrl = debugdoc->GetController();
	      std::shared_ptr<CommandPackage> cmd;
	      if (m_frb->GetValue())  // function selected
		        cmd = ctrl->setBreakFunction(m_func->GetValue(), m_fname->GetValue(), m_condition->GetValue());
	      else if (m_lrb->GetValue()) // line number selected
		        cmd = ctrl->setBreakpoint(atoi(m_line->GetValue().c_str()), m_fname->GetValue(), m_func->GetValue(), m_condition->GetValue());

	      if ( cmd ) debugdoc->pushCommand ( cmd );
	      parent->GetDocManager()->UpdateAllViews ( (wxObject*)exVIEW_REASON_BRK_ANY );
	    }
	  bdialog->Destroy(); 
	}
    }
}







//   ###                   ######                                  ######
//    #     #####   ###### #     #  ######  #####   #    #   ####  #     #   ####
//    #     #    #  #      #     #  #       #    #  #    #  #    # #     #  #    #
//    #     #    #  #####  #     #  #####   #####   #    #  #      #     #  #    #
//    #     #    #  #      #     #  #       #    #  #    #  #  ### #     #  #    #
//    #     #    #  #      #     #  #       #    #  #    #  #    # #     #  #    #
//   ###    #####   ###### ######   ######  #####    ####    ####  ######    ####  CUMENT


/** constructor for the IdeBreakpointDocument. it creates some 
    child objects and fetches some items from program config
    "/home/val/tools/gdb-6.6.50.20070911/gdb/gdb"  
    "/user/tools/LINUX/Development/gdb-6.5/bin/gdb"  
*/
IdeBreakpointDocument::IdeBreakpointDocument():
  ewDocument(),
  m_brktable(NULL)      ///< breakpoint data interface
{
#ifdef DEBUGSPAM
  wxLogMessage(wxT("IdeBreakpointDocument::IdeBreakpointDocument()") ); 
#endif
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  m_brktable = new breakpointTable (frame);
}
 

/** destructor for the IdeBreakpointDocument. it attempts to
    shut down a debugging process if one is active.
*/
IdeBreakpointDocument::~IdeBreakpointDocument() 
{
  // fprintf (stderr, "IdeBreakpointDocument::~IdeBreakpointDocument()\n" );  
  // delete m_brktable -- we dont own this? 
}
 

// wxSTD ostream& IdeBreakpointDocument::SaveObject(wxSTD ostream& stream)
// wxSTD istream& IdeBreakpointDocument::LoadObject(wxSTD istream& stream)
/** part of the exDocView system, this method is not used, because
    debug is a service, but must be handled.
*/
bool IdeBreakpointDocument::OnSaveDocument(const wxString& )
{
  return false;
}

/** part of the exDocView system, Constructs the debug service
    document, and calls LoadObject (which is empty). If LoadObject 
    returns true (which it will, as a service), the document is set 
    to unmodified; otherwise, an error message box is displayed. 
    Since this document has multiple views, it creates the non-template
    views at this time and all the views are updated.
    @return always returns true
*/
bool IdeBreakpointDocument::OnOpenDocument(const wxString& )
{
  // search views for DebugBreakpointView:
#ifdef DEBUGSPAM
  wxLogMessage(wxT("IdeBreakpointDocument::OnOpenDocument() ") ); 
#endif
  
  UpdateAllViews();
  return true;
}

/** Called just after the document object is created to 
    give it a chance to initialize itself. The default implementation 
    uses the template associated with the document to create an 
    initial view. If this function returns false, the document is 
    deleted.
    @param path unused
    @param userflags  if userflags is not 0, it is assumed to be a valid
    process ID and it will attempt to attach the debugger to that process.
    @return true if the templated view is created successfully, false if
    the view is not created, and the document will be deleted.
*/
bool IdeBreakpointDocument::OnCreate(const wxString& WXUNUSED(path), signed int userflags)
{
  if (GetDocumentTemplate()->CreateView(this, userflags))
    return true;
  else
    return false;
}

/** user flag handler 
    @param userflags the value passed in from the document creation
    @return always returns true
*/
bool IdeBreakpointDocument::OnUserFlags( signed int userflags )
{
#ifdef DEBUGSPAM
  wxLogMessage( wxT("IdeBreakpointDocument::OnUserFlags (%d)"), userflags );
#endif

  return true;
}

/** part of the exDocView system, this method is not used, 
    because debug is a service, but must be handled.
    @return always returns false
*/
bool IdeBreakpointDocument::IsModified(void) const
{
  return false;
}

/** part of the exDocView system, this method is not used, 
    because debug is a service, but must be handled.
*/
void IdeBreakpointDocument::Modify( bool mod )
{
  ewDocument::Modify(mod);
}

// fix breakpoint and curpos marker on all open documents
void IdeBreakpointDocument::UpdateDocuments()   
{
#ifdef DEBUGSPAM
  wxLogMessage(wxT("IdeBreakpointDocument::UpdateDocuments() ") ); 
#endif
  // this functionality is moved to OnUpdate...

  // zap the table
  if ( GetBrkTable() )
    GetBrkTable()->FlushCache();
}
 
 
// ######                  #     #
// #     #  #####   #    # #  #  #     #    #    #  #####    ####   #    #
// #     #  #    #  #   #  #  #  #     #    ##   #  #    #  #    #  #    #
// ######   #    #  ####   #  #  #     #    # #  #  #    #  #    #  #    #
// #     #  #####   #  #   #  #  #     #    #  # #  #    #  #    #  # ## #
// #     #  #   #   #   #  #  #  #     #    #   ##  #    #  #    #  ##  ##
// ######   #    #  #    #  ## ##      #    #    #  #####    ####   #    #

BrkWindow::BrkWindow(ewView *vv, 
		     wxWindow *parentTab, 
		     const wxPoint &pt, 
		     const wxSize &sz, 
		     signed int style )
  : UnisonPanel (vv, parentTab, IDE_BREAK_VIEW, pt, sz, style ),
    m_grid(NULL), m_toolbar(NULL) 
    
{
  // create sizer
  wxBoxSizer *topsizer = new wxBoxSizer( wxVERTICAL); 
  
  m_toolbar = new wxToolBar( this, IDE_BREAK_TB, wxDefaultPosition, wxDefaultSize, 
			     wxTB_NODIVIDER | wxTB_TEXT | wxTB_NOICONS, // wxTB_FLAT |
			    "BreakToolbar" ); 
  if( m_toolbar )
    {
      m_toolbar->SetToolBitmapSize( wxSize( 17,17) );
      m_toolbar->SetMargins(2, 1);
      
      m_toolbar->AddTool( IDE_BREAK_TB0, "New Breakpoint...", wxNullBitmap, "Create a new breakpoint" );
      m_toolbar->AddTool( IDE_BREAK_TB1, "Enable All", wxNullBitmap, "Enable all Breakpoints" );	  
      m_toolbar->AddTool( IDE_BREAK_TB2, "Disable All", wxNullBitmap, "Disable all Breakpoints" );	  
      m_toolbar->AddTool( IDE_BREAK_TB3, "Save", wxNullBitmap, "Save the current breakpoints" );	  
      m_toolbar->AddTool( IDE_BREAK_TB4, "Load", wxNullBitmap, "Load the saved breakpoints" );	  
      m_toolbar->AddTool( IDE_BREAK_TB5, "Delete All", wxNullBitmap, "Delete all Breakpoints" );
      m_toolbar->AddTool( IDE_BREAK_TB6, "Break On Throw", wxNullBitmap, "Add a breakpoint to stop at throws" );
      m_toolbar->Realize();
  	  
      m_toolbar->Connect( IDE_BREAK_TB0, wxEVT_COMMAND_MENU_SELECTED,
			  wxCommandEventHandler( BrkWindow::MenuCommand), NULL, this );
      m_toolbar->Connect( IDE_BREAK_TB1, wxEVT_COMMAND_MENU_SELECTED,
			  wxCommandEventHandler(BrkWindow::MenuCommand ), NULL, this );
      m_toolbar->Connect( IDE_BREAK_TB2, wxEVT_COMMAND_MENU_SELECTED,
			  wxCommandEventHandler(BrkWindow::MenuCommand), NULL, this );
      m_toolbar->Connect( IDE_BREAK_TB3, wxEVT_COMMAND_MENU_SELECTED,
			  wxCommandEventHandler(BrkWindow::MenuCommand), NULL, this );
      m_toolbar->Connect( IDE_BREAK_TB4, wxEVT_COMMAND_MENU_SELECTED,
			  wxCommandEventHandler(BrkWindow::MenuCommand), NULL, this );
      m_toolbar->Connect( IDE_BREAK_TB5, wxEVT_COMMAND_MENU_SELECTED,
			  wxCommandEventHandler(BrkWindow::MenuCommand), NULL, this );
      m_toolbar->Connect( IDE_BREAK_TB6, wxEVT_COMMAND_MENU_SELECTED,
			  wxCommandEventHandler(BrkWindow::MenuCommand), NULL, this );
      topsizer->Add( m_toolbar, 0, wxEXPAND );
    }

  m_grid = new UnisonSheet( this, IDE_BREAK_SHEET, wxDefaultPosition, wxDefaultSize);
  m_grid->SetColWidth( -1, 22 );
  m_grid->SetDefaultRowHeight ( 20 );
  if (m_view) 
    {
      IdeDebugDocument *ddoc = (IdeDebugDocument*) m_view->GetDocument();
      if (ddoc)
	m_grid->SetTable( ddoc->GetBrkTable(), TRUE);  
    }

  // this is needed to establish focus in this editor, otherwise
    // the focus would be on the wxPanel, which is almost entirely
    // covered with controls....
    m_grid->Connect(wxID_ANY, wxEVT_SET_FOCUS,
                     wxFocusEventHandler(BrkWindow::OnFocusWindow),(wxObject*) NULL,this);

  // the col widths should come from config...
  m_grid->SetColWidth( -1, 22 );  // set the row, col widths AFTER the table is set.
  m_grid->SetDefaultRowHeight ( 18 );
  m_grid->DoSheetColSized( IDE_BREAK_ID, 30 );           // NUMBER
  m_grid->DoSheetColSized( IDE_BREAK_STATE, 75 );        // ENABLE
  m_grid->DoSheetColSized( IDE_BREAK_OBJECT, 280 );      // FILE
  m_grid->DoSheetColSized( IDE_BREAK_FUNCTION, 280 );    // FUNCTION
  m_grid->DoSheetColSized( IDE_BREAK_LINE, 40 );         // LINE
  m_grid->DoSheetColSized( IDE_BREAK_CONDITION, 125 );   // Condition
  m_grid->DisableDragRowSize();   	
  m_grid->DisableDragGridSize(); 
  m_grid->SetSelectionMode ( wxSHEET_SelectRows );
  topsizer->Add( m_grid, 1, wxEXPAND | wxFIXED_MINSIZE ); // wxFIXED_MINSIZE magic 3-23-09  
  topsizer->Fit( this ); 
  SetSizerAndFit( topsizer );  
  Show();
}

/** OnFocusWindow() event handler
    used determine if this view is the focused window
    (does this work? )
*/
void BrkWindow::OnFocusWindow( wxFocusEvent & ) 
{ 
  ewView *viewx = GetView();
  if (viewx )
    {
      ewDocManager *edm = viewx->GetDocumentManager();
      if (edm)
	edm->ActivateView( viewx, true ); 
    }
}

void BrkWindow::OnFind(wxFindDialogEvent& event) 
{
  event.Skip();
    
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();

  wxString strInfo = "";
  bool bFind = FindHelper::OnFindInSheet(event, m_grid, strInfo );
  if( frame )
    frame->UnisonStatusText(strInfo);

  if(!bFind)
  {
    dlg->SetInfoString(strInfo);    
  }
}
  
/** OnCellRightDown event handler
    used to bring up a popup menu in the wxSheet
    @param ev event structure from the handler
*/
void BrkWindow::OnCellRightDown( wxSheetEvent& ev )
{
  wxPoint point = ev.GetPosition();
  // If from keyboard
  if (point.x == -1 && point.y == -1) 
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    } 
  else 
    {
      point = ScreenToClient(point);
    }
  ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}

/** ShowContextMenu creates and shows the popup menu in the 
    breakpoint wxSheet.
    @param eventWindow the control the popup is parented from
    @param pos the x,y position the popup should be created at
    @param coords the row,col in the wxsheet the click originated from
*/
void BrkWindow::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  if(eventWindow == NULL){return;}
  
  IdeDebugDocument *debugdoc = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame)
    debugdoc = (IdeDebugDocument*)frame->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 

  wxMenu menu;
  menu.SetTitle (_T("Breakpoint Operations"));
  menu.Append( IDE_DEBUG_BRK1, _T("New Breakpoint..."));
  menu.Append( IDE_DEBUG_BRK2, _T("Delete Breakpoint"));
  menu.AppendSeparator();
  menu.Append( IDE_DEBUG_BRK3, _T("Enable"));
  menu.Append( IDE_DEBUG_BRK4, _T("Enable All"));
  menu.Append( IDE_DEBUG_BRK5, _T("Disable"));
  menu.Append( IDE_DEBUG_BRK6, _T("Disable All"));
  menu.AppendSeparator();
  menu.Append( IDE_DEBUG_BRK7, _T("Delete All Breakpoints"));
  menu.Append( IDE_DEBUG_BRK8, _T("Goto Source"));

  menu.Enable (IDE_DEBUG_BRK1, debugdoc!=NULL ); 
  menu.Enable (IDE_DEBUG_BRK2, debugdoc!=NULL ); 
  menu.Enable (IDE_DEBUG_BRK3, debugdoc!=NULL ); 
  menu.Enable (IDE_DEBUG_BRK4, debugdoc!=NULL ); 
  menu.Enable (IDE_DEBUG_BRK5, debugdoc!=NULL ); 
  menu.Enable (IDE_DEBUG_BRK6, debugdoc!=NULL ); 
  menu.Enable (IDE_DEBUG_BRK7, debugdoc!=NULL ); 

  eventWindow->PopupMenu(&menu, pos.x, pos.y); 
}

/** MenuCommand event handler
    apparently unused, may be removed.
    @param event  event structure from the handler
*/
void BrkWindow::MenuCommand (wxCommandEvent &event ) 
{
#ifdef DEBUGSPAM
  wxLogMessage(wxT("BrkWindow::MenuCommand(%d)"), event.GetId() );  
  //  fprintf ( stderr, "BrkWindow::MenuCommand() id = %d\n", event.GetId() ); 
#endif

  //1-6 IdeBreakpointDocument *docx = NULL; // get doc for ewView
  IdeDebugDocument *debugdoc = NULL;
  DebugBreakpointView *viewx = (DebugBreakpointView *) GetView();  
  //1-6 if ( viewx ) docx = (IdeBreakpointDocument *)viewx->GetDocument(); // get doc for ewView
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
   if (frame)
    debugdoc = (IdeDebugDocument*)frame->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 


  switch ( event.GetId() )
    {
    case IDE_DEBUG_BRK1 : // New Breakpoint dialog... 
    case IDE_BREAK_TB0: // 125933
        make_new_breakpoint_dialog( frame );
      break;
    case IDE_DEBUG_BRK2 : // Delete Breakpoint
      if (frame)
	{ 
	  wxSheet *sheet = GetSheet();
	  if ( debugdoc && sheet)
	    {
	      debuggerBreakpoints *brkii = debugdoc->GetBrkii(); //1-6
	      if ( sheet->HasSelection() )
		{
		  // this is really a little hackish, but there appears to be 
		  // no api to get the selection when you turn on row mode.
		  int row = sheet->GetGridCursorRow(); // get row selected
		  if ( sheet->IsRowSelected (row))
		    {
		      int handle = brkii->getHandle(EVDB_VISIBLE, row);  
		      if ( handle > -1 )
			{
			  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
			  debuggerController *ctrl = debugdoc->GetController();
			  std::shared_ptr<CommandPackage> cmd = ctrl->deleteBreakpoint( handle );
			  if ( cmd ) debugdoc->pushCommand ( cmd );  // boom.
			  frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
			}
		      else
			{
			  wxLogMessage(wxT("Select a valid row to delete.") );  
			  wxBell();
			}
		    }
		  else
		    {
		      wxLogMessage(wxT("Select a row to delete.") );  
		      wxBell();
		    }
		}
	      else
		{
		  wxLogMessage(wxT("Select a row to delete.") );  
		  wxBell();
		}
	    }
	}
      break;
    case IDE_DEBUG_BRK3: // Enable
      if (frame && debugdoc)
	{ 
	  wxSheet *sheet = GetSheet();
	  debuggerBreakpoints *brkii = debugdoc->GetBrkii(); //1-6
 	  if ( brkii && sheet )
	    {
	      int row = sheet->GetGridCursorRow(); // get row
	      int handle = brkii->getHandle( EVDB_VISIBLE, row );
	      if ( handle > 0 ) // has viable handle from debugger
		{
		  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
		  debuggerController *ctrl = debugdoc->GetController();
		  std::shared_ptr<CommandPackage> cmd = ctrl->setBreakEnable ( handle, true );
		  if ( cmd ) debugdoc->pushCommand ( cmd );  // boom.
		  frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
		}
 	    }
	}
      break;
    case IDE_DEBUG_BRK4: // Enable All ( pass in -1 as handle )
    case IDE_BREAK_TB1: // 125933  
      if (debugdoc && frame)
	{ 
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
	  debuggerController *ctrl = debugdoc->GetController();
	  std::shared_ptr<CommandPackage> cmd = ctrl->setBreakEnable ( -1, true );
	  if ( cmd ) debugdoc->pushCommand ( cmd );  // boom.
	  frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
 	}
      break;
    case IDE_DEBUG_BRK5: // Disable
      if (frame && debugdoc )
	{ 
	  wxSheet *sheet = GetSheet();
	  debuggerBreakpoints *brkii = debugdoc->GetBrkii(); //1-6
 	  if ( brkii && sheet )
	    {
	      int row = sheet->GetGridCursorRow(); // get row
	      int handle = brkii->getHandle( EVDB_VISIBLE, row );
	      if ( handle > 0 ) // has viable handle from debugger
		{
		  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
		  debuggerController *ctrl = debugdoc->GetController();
		  std::shared_ptr<CommandPackage> cmd = ctrl->setBreakEnable ( handle, false );
		  if ( cmd ) debugdoc->pushCommand ( cmd );  // boom.
		}
	      frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
	    }
 	}
      break;
    case IDE_DEBUG_BRK6: // Disable All ( pass in -1 as handle )
    case IDE_BREAK_TB2: // 125933  
      if (debugdoc && frame)
	{ 
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
	  debuggerController *ctrl = debugdoc->GetController();
	  std::shared_ptr<CommandPackage> cmd = ctrl->setBreakEnable ( -1, false );
	  if ( cmd ) debugdoc->pushCommand ( cmd );  // boom.
	  frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
 	}
      break;
    case IDE_DEBUG_BRK7: // Delete All Breakpoints 125069
    case IDE_BREAK_TB5: // 125933  
      if (debugdoc && frame )
	{ 
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
	  debuggerController *ctrl = debugdoc->GetController();
	  std::shared_ptr<CommandPackage> cmd = ctrl->deleteBreakpoint ( -1 );
	  if ( cmd ) debugdoc->pushCommand ( cmd );  // boom.
	  frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
 	}
        break;
    case IDE_BREAK_TB6: // brk on throw 125933  
      if (debugdoc && frame )
	{
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
	  debuggerController *ctrl = debugdoc->GetController();
	  std::shared_ptr<CommandPackage> cmd = ctrl->setBreakpoint(0, "" , "__cxa_throw", "" );   
	  if ( cmd ) debugdoc->pushCommand ( cmd );  // boom.
	  frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
	}
      break;
    case IDE_BREAK_TB3: // save 125933 
      if (debugdoc )
	{ 
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
	  debuggerController *ctrl = debugdoc->GetController();
	  std::shared_ptr<CommandPackage> cmd = ctrl->saveBreakpointFile ( wxEmptyString ); //125933   
	  if ( cmd ) debugdoc->pushCommand ( cmd );
	  //docx->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
 	}
      break;
    case IDE_BREAK_TB4: // load 125933  
      if (debugdoc && frame)
	{ 
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
	  debuggerController *ctrl = debugdoc->GetController();
	  std::shared_ptr<CommandPackage> cmd = ctrl->loadBreakpointFile ( wxEmptyString ); //125933   
	  if ( cmd ) debugdoc->pushCommand ( cmd );
	  cmd = ctrl->stepoff_init ("evNotifyServerEvent");
	  if ( cmd ) debugdoc->pushCommand ( cmd ); // fix runpoint number 127884
	  frame->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
 	}
      break;
    case IDE_DEBUG_BRK8: // for Goto Source functionality
      {
 	if (frame && debugdoc )
	  { 
	    wxSheet *sheet = GetSheet();
	    debuggerBreakpoints *brkii = debugdoc->GetBrkii(); //1-6
	    if ( brkii && sheet )
	      {
		int row = sheet->GetGridCursorRow(); // get row
		int handle = brkii->getHandle( EVDB_VISIBLE, row );
		if ( handle > 0 ) // has viable handle from debugger
		  {
		    // figure out if we have file
		    // and line
		    // or function
		    
		    // if its a file + line just use the typical doc manager service
		    // if it has the function, do whatever it is that the test editor 
		    // uses to find the func ( cscope function? )
		    
		    wxString myfile = brkii->getFile ( handle ); 
		    wxString myfunc = brkii->getFunc ( handle );
		    wxString myline = brkii->getLine ( handle );
		    long line = 1;
		    if (!myline.IsEmpty()) 
		      myline.ToLong ( &line );
		    wxString mypath;
		    
		    cscope_engine cse; // cscope text crawling services
		    if ( line != -1 && !myfile.IsEmpty() && frame->GetDocManager() )
		      {
			cse.GetPathForFile ( myfile, mypath );
			frame->GetDocManager()->CreateDocument( mypath, NULL, wxDOC_SILENT, (int)line );   
		      }
		    else if (!myfunc.IsEmpty())
		      {
			cse.GetPathForFunction( myfunc, mypath ); //  gets back path:line
			myline = mypath.AfterLast ( ':' ); // convert line to number
			if (!myline.IsEmpty()) 
			  myline.ToLong ( &line ); 
			mypath = mypath.BeforeLast ( ':' ); // clean up the path
			frame->GetDocManager()->CreateDocument( mypath, NULL, wxDOC_SILENT, (int)line );  
		      }
		  }
	      }
	  }
      }
      break;
    default :
      break;
  }  
  


}

// ######                                  ######
// #     #  ######  #####   #    #   ####  #     #  #####   ######    ##    #    #
// #     #  #       #    #  #    #  #    # #     #  #    #  #        #  #   #   #
// #     #  #####   #####   #    #  #      ######   #    #  #####   #    #  ####
// #     #  #       #    #  #    #  #  ### #     #  #####   #       ######  #  #
// #     #  #       #    #  #    #  #    # #     #  #   #   #       #    #  #   #
// ######   ######  #####    ####    ####  ######   #    #  ######  #    #  #    #POINTVIEW

//1-6-2010 FYI - this view is (again) a view on the IdeDebugDocument VG
 
/** debug breakpoint editor constructor */
DebugBreakpointView::DebugBreakpointView() 
  : ewView(), m_parent(NULL), m_panel(NULL)
{

  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( DebugBreakpointView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( DebugBreakpointView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler( DebugBreakpointView::OnFind));

  SetViewName("DebugBreakpointView");
}

/** debug breakpoint editor destructor */
DebugBreakpointView::~DebugBreakpointView()
{
  m_parent = NULL;
  m_panel = NULL;
}

/** exDocView OnCreate method, for the debug service, its 
    job is to assign the doc pointer into the view. It also 
    biuld the controls for the view and sets it into the 
    AUI framework as a tab + editor.
    @param doc pointer to the associated document type
    @return returns true if successful, false on failure.
*/
bool DebugBreakpointView::OnCreate(ewDocument *doc, signed int ) 
{
  SetDocument(doc); 
  wxAuiNotebook *consolefarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_CONSOLEFARM);
  if (consolefarm && doc)
    {
    // 134144 03-15-2011 MEM 
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
    if(frame){frame->MakeConsoleVisible();}
    m_panel = new BrkWindow( this, consolefarm, wxPoint(0, 0), wxSize(640,240), 0 ); // m_parent
    if (m_panel)
    {
	  SetWindow(m_panel);
	  wxString title = "Breakpoints";
	  //doc->GetPrintableName(title);
	  consolefarm->AddPage(m_panel, title ); 
	  ChangeAuiBitmap( EwIconRegular );


	  return true; // success 
	}
    }
  return false; // didnt work  
}

/** exDocView OnUpdate method 
    Called when the view should be updated. sender is a pointer 
    to the view that sent the update request, or NULL if no single 
    view requested the update (for instance, when the document is 
    opened). hint is as yet unused but may in future contain 
    application-specific information for making updating more efficient.
*/
void DebugBreakpointView::OnUpdate(ewView *myview , wxObject *hint ) 
{
  //  wxLogMessage( wxT("DebugBreakpointView::OnUpdate(view 0x%X, hint=0x%X)"),(int) myview, (int)hint ); 
  exVIEW_REASON reason = exVIEW_REASON_NO;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeDebugDocument *debugdoc = (IdeDebugDocument*)GetDocument(); // get doc for ewView
   
  if (frame )
    {
      wxToolBar *tb = ( wxToolBar *)wxWindow::FindWindowById ( IDE_BREAK_TB );
  
      if (tb)
	{
	  tb->EnableTool(IDE_BREAK_TB0, debugdoc!=NULL );
	  tb->EnableTool(IDE_BREAK_TB1, debugdoc!=NULL );
	  tb->EnableTool(IDE_BREAK_TB2, debugdoc!=NULL );
	  tb->EnableTool(IDE_BREAK_TB3, debugdoc!=NULL );
	  tb->EnableTool(IDE_BREAK_TB4, debugdoc!=NULL );
	  tb->EnableTool(IDE_BREAK_TB5, debugdoc!=NULL );
	  tb->EnableTool(IDE_BREAK_TB6, debugdoc!=NULL );
	}
	  

    }
  {  
    BrkWindow *panel = (BrkWindow*)GetEditor();
    if (panel && frame)
      {
	wxSheet *mysheet = panel->GetSheet();
	if ( mysheet && debugdoc && debugdoc->GetBrkTable()) 
	  {
	    CacheTableWx *cacheTable = debugdoc->GetBrkTable()->GetCacheTablePtr(); //clear out the cache, 
	    if (cacheTable) cacheTable->Zap(); // because we have new info in the breakpoint database
	    
#if 0
	    debuggerBreakpoints *brkii = debugdoc->GetBrkii(); //1-6
	    if (brkii)
	      {
		int rows = brkii->NumRows(EVDB_VISIBLE);
                fprintf ( stderr, "DebugBreakpointView::OnUpdate() rows = %d %s:%d\n", rows, __FILE__, __LINE__ );

		if (rows > 0)
		  {
		    mysheet->UpdateRows (0, rows, wxSHEET_UpdateAll);  // this works...
  		  } 
	      }
#endif
	    (( breakpointTable*)mysheet->GetTable() )->RefreshTable(); //1-6 get it to update -- really works without this line

 	  }
	panel->Refresh();
      }
  }
}


/** exDocView OnClose method, takes into account being
    embedded into a AUI tab and being part of a multiview
    document. Be warned that this view will be deleted by 
    the exDocView system by the end of this method.
    @param deleteWindow f deleteWindow is true, delete the 
    frame associated with the view
    @return always returns true.
*/
bool DebugBreakpointView::OnClose(bool deleteWindow ) 
{
// this closes ALL document views AND closes the document itself,
// which is not exactly what is wanted.
//   if (!GetDocument()->Close())  /// @warn -- this may not work for a multiview document
//     return false;
  
  Activate(false);
   
  if (deleteWindow && GetEditor() )
    {
      // tell the aui to remove the page this view occupies
      wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
      if (ctrl && GetWindow() != NULL)
	{
	  int page = ctrl->GetPageIndex( GetEditor() );
	  if ( page >= 0 )
	    {
	      ctrl->DeletePage(page);
	      SetWindow(NULL);
	      GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
	      return true;
	    }
	}
      // delete m_parent;
      // return true;
    }
  GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
  return true;  
}

/** OnFind event handler
    a standard service for the exView, when the view is the 
    focused view, it may use this event handler to do view
    specific searching
 */
void DebugBreakpointView::OnFind(wxFindDialogEvent& event ) 
{
  event.Skip();
  BrkWindow *brkWin = (BrkWindow *)GetWindow();
  if(brkWin == NULL)
  {
    return;
  }

  brkWin->OnFind(event);
}


/** Changes the string in an AUI tab
    @param str string to display in tab
 */
void DebugBreakpointView::ChangeAuiTitle( const wxString &str )  
{
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*) GetEditor()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex(GetEditor());
      if ( page >= 0 )
	{	
	  ctrl->SetPageText ( page, str );
	}
    }
}

/** Changes the bitmap in an AUI tab
    @param whichicon  icon index to display in tab
 */
void DebugBreakpointView::ChangeAuiBitmap( ewViewIcons whichicon )  ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex ( GetEditor() );
      if ( page >= 0 )
	{
	  wxBitmap m_bitmap = wxNullBitmap;
	  switch (  whichicon )
	    {
	    case EwIconRegular : m_bitmap = wxBitmap( breakpoint_set ); break;
	    default : break;
	    }
	  if ( !m_bitmap.IsOk() ) 
	    m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
	  ctrl->SetPageBitmap  ( page, m_bitmap );
	}
    }
}

 
 

//  #####   #####   ######    ##    #    #  #####    ####      #    #    #   #####
//  #    #  #    #  #        #  #   #   #   #    #  #    #     #    ##   #     #
//  #####   #    #  #####   #    #  ####    #    #  #    #     #    # #  #     #
//  #    #  #####   #       ######  #  #    #####   #    #     #    #  # #     #
//  #    #  #   #   #       #    #  #   #   #       #    #     #    #   ##     #
//  #####   #    #  ######  #    #  #    #  #        ####      #    #    #     #  TABLE
int breakAdapter::SSRowToCache(int ss_row)
{
  return ss_row+1;
}
int breakAdapter::SSColToCache(int ss_col)
{
  return ss_col;
}
int breakAdapter::CacheRowToObj(int cache_row)
{
  // if less than zero, then this is the heading row
  return cache_row-1;
}
int breakAdapter::CacheColToObj(int cache_col)
{
  return cache_col;
}

breakpointTable::breakpointTable ( IdeFrame *doc ) 
  : LTXSheetCacheTable(), m_doc (doc) 
{
  CacheTableWx * cacheTable = new CacheTableWx();
  SetCacheTablePtr(cacheTable);
  if(m_doc)
  {
    SetConfigAccess(m_doc->GetConfigAccess());
  }

  LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
  myattrp->SetGridTablePtr(this);
  SetAttrProvider( myattrp, true );

  breakAdapter *adapter = new breakAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);
}

breakpointTable::~breakpointTable()
{
    m_doc = NULL;

    auto cacheTable = GetCacheTablePtr();
    if (cacheTable != nullptr)
    {
        delete cacheTable;
        cacheTable = nullptr;
    }

    auto adapter = (breakAdapter *) GetSheetAdapter();
    if (adapter != nullptr)
    {
        delete adapter;
        adapter = nullptr;
    }
}

void breakpointTable::RefreshTable()
{
  GetView()->Refresh(); // force redraw on grid???
}

int breakpointTable::GetNumberRows() 
{ 
  //as dd for num in BreakpintArray
  if (m_doc)
    {
      IdeDebugDocument *debugdoc = (IdeDebugDocument*)m_doc->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 
      if (debugdoc)
	{
	  debuggerBreakpoints *brkii = debugdoc->GetBrkii(); //1-6
	  if (brkii)
	    {
// fprintf ( stderr, "breakpointTable::GetNumberRows() rows = %d %s:%d\n", brkii->NumRows(EVDB_VISIBLE), __FILE__, __LINE__  );
	      return brkii->NumRows(EVDB_VISIBLE);
	    }
	}
    }
  return 50;
}

int breakpointTable::GetNumberCols() 
{
  return IDE_BREAK_LAST;
}

// make the fields editable
void breakpointTable::SetValue( const wxSheetCoords &coords, const wxString &str ) 
{
  CacheTableWx *cacheTable = GetCacheTablePtr();
  breakAdapter * adapter = (breakAdapter *) GetSheetAdapter();
  if (m_doc && cacheTable && adapter)
    {
      //int cache_row = coords.GetRow();
      int cache_col = coords.GetCol();
      if(adapter)
	{
	  //cache_row = adapter->CacheRowToObj(coords.GetRow());
	  cache_col = adapter->CacheColToObj(coords.GetCol());
	}
      // fprintf ( stderr, "breakpointTable::SetValue(%d,%d,`%s`) at %d,%d\n",
      //    coords.GetRow(), coords.GetCol(), str.c_str(), cache_row, cache_col );
      if ( cache_col == IDE_BREAK_STATE ) //1-6
	{
	  bool strstate = false; // convert str into bool, cmp for enabled,true,1 else false
	  if ( str.CmpNoCase("Enabled") == 0 ) strstate = true;
	  if ( str.CmpNoCase("True") == 0 ) strstate = true;
	  if ( str.Cmp("1") == 0 ) strstate = true;

	  debuggerBreakpoints *brkii = NULL;
	  IdeDebugDocument *debugdoc = (IdeDebugDocument*)m_doc->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 
	  if (debugdoc)
	    {
	      brkii = debugdoc->GetBrkii(); //1-5
	      // btbl->AddString ( coords.GetRow(), cache_col, str );
	      int handle = brkii->getHandle ( EVDB_VISIBLE, coords.GetRow() );
	      if (handle > -1)
		{
		  debuggerController *ctrl = debugdoc->GetController();
		  std::shared_ptr<CommandPackage> cmd =  ctrl->setBreakEnable( handle, strstate );  
		  if ( cmd ) debugdoc->pushCommand ( cmd ); 
		}
	    }
	}
      // if the cell was editable, zap it, so the contents will be refreshed.
      cacheTable->ZapCell(coords.GetRow(), cache_col );
      // and tell the system
      m_doc->GetDocManager()->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ANY );
    }
}

wxString breakpointTable::GetValue( const wxSheetCoords& coords ) 
{
  SheetAdapterWx * adapter = GetSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  
  if (cacheTable ) // && wxSheet::IsGridCell(coords)) // grid cell excludes title positions
    {
      int cache_row = coords.GetRow();
      int cache_col = coords.GetCol();
      if(adapter)
	{
	  cache_row = adapter->SSRowToCache(coords.GetRow());
	  cache_col = adapter->SSColToCache(coords.GetCol());
	}
      
      CacheCellWx *cell = cacheTable->GetCell( cache_row, cache_col );
      if(cell == NULL)
	{
	  // make cell is expected to work with the adapter, so send in the unconverted coordinates.
	  makeCell( coords.GetRow(), coords.GetCol() );
	  cell = cacheTable->GetCell(cache_row, cache_col);
	}
      if(cell)
	{
	  return(wxString::Format(wxT("%s"), cell?cell->FetchCellDisplayStr():"" ));
	}
    }
  return "";
}

wxSheetCellAttr breakpointTable::GetAttr( const wxSheetCoords &coords, wxSheetAttr_Type kind ) 
{
  LTXSheetAttrProvider *aprov = (LTXSheetAttrProvider *)GetAttrProvider();
  if (aprov)
    {
      return aprov->GetAttr( coords, kind );
    }
  return wxNullSheetCellAttr; 
}

void breakpointTable::makeCell( int grid_row, int grid_col ) 
{
  wxSheetCellBuilder builder(GetConfigAccess());
  CacheCellWx *cell = NULL;
  breakAdapter *adapter = GetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  
  if ( cacheTable == NULL || adapter == NULL ) return;

  int cache_row = adapter->SSRowToCache(grid_row);
  int cache_col = adapter->SSColToCache(grid_col);
  int obj_row = adapter->CacheRowToObj(cache_row);
  
  if( grid_col < 0 || grid_row < IDE_BREAK_ROW_NOTHING )  return; // not in the sheet
  // if( cache_col < 0 || cache_row < 0 ) return; // not in the sheet
  
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN));

  if ( grid_row == IDE_BREAK_ROW_NOTHING ) // labels
    {
      const char *str1 = NULL;
      if ( grid_col == IDE_BREAK_ID ) str1 = "ID"; 
      else if ( grid_col == IDE_BREAK_STATE ) str1 = "State"; 
      else if ( grid_col == IDE_BREAK_OBJECT ) str1 = "File/Object"; 
      else if ( grid_col == IDE_BREAK_FUNCTION ) str1 = "Function"; 
      else if ( grid_col == IDE_BREAK_LINE ) str1 = "Line"; 
      else if ( grid_col == IDE_BREAK_CONDITION ) str1 = "Condition"; 
      else str1 = ""; 
      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(str1))); 
    }
  else if (m_doc)
    {
      	debuggerBreakpoints *brkii = NULL; //1-6
	IdeDebugDocument *debugdoc = (IdeDebugDocument*)m_doc->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 
	if (debugdoc) brkii =  debugdoc->GetBrkii(); //1-6
	// debugBreakpoints *btbl = m_doc->GetBreakpointArray();
      if (brkii)
	{
	  if ( grid_col == IDE_BREAK_ID || grid_col > IDE_BREAK_STATE ) 
	    {
	      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); // 22 GREY, 28 LIGHT GREY
	      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY)); 
	    }
	  
#if 0 //1-6
	  if (grid_col == IDE_BREAK_OBJECT) // only display file name, not pathname 125933
	    {
	      wxString pathn = btbl->GetString (obj_row, cache_col);
	      // wxString filen = wxFileNameFromPath( pathn );
	      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(pathn.c_str())));
	    }
	  else
#endif
	    wxString gott;
	  brkii->getVisibleString ( obj_row, cache_col, gott );
// fprintf ( stderr, "breakpointTable::makeCell (%d, %d, `%s`) %s:%d\n", obj_row, cache_col, gott.c_str(), __FILE__, __LINE__  );

	  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(gott.c_str())));
	}
    }
  cell = builder.MakeCacheCell();
  cacheTable->SetCell(cell, cache_row, cache_col);
}


void breakpointTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
    {
      cacheTable->Zap();
    }
}

void breakpointTable::Rebuild(bool redrawTable)
{
  ApplyColumnWidths();
  FlushCache();
  UpdateSheetRowsCols(wxSHEET_UpdateAll);		  
  
  // keep this upt to date with any possible configuration changes
  //   freeDefaultCell(0);
  //   freeDefaultCell(1);
  //   m_default_cell = makeDefaultCell(0);
  //   m_insensitive_default_cell = makeDefaultCell(1);
  
  if(redrawTable)
    {
      UnisonSheet *sheet = (UnisonSheet*)GetView();
      if (sheet)
	sheet->Refresh();
    }
}

void breakpointTable::ApplyColumnWidths()
{
  wxArrayInt userColWidths = GetUserColumnWidths();
  int last_recorded_col = userColWidths.GetCount();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if(sheet == NULL){return;}
  sheet->BeginBatch();
  int num_cols = GetNumberCols();
  int col = 0;
  
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols && col < last_recorded_col; col++)
    {
      if(userColWidths[col] > -1)
	{
	  sheet->SetColWidth(col, userColWidths[col]);
	}
      else
	{
	  sheet->AutoSizeCol(col, false);
	}
    }
  
  // auto size what's left
  for( ; col < num_cols; col++)
    {
      sheet->AutoSizeCol(col, false);
    }
  
  sheet->EndBatch();
}


