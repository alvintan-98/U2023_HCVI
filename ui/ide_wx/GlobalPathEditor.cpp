//
// Copyright (C)  LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Author: Mylene Marquez
// Module: GlobalPathEditor.cpp
// Created: June 23, 2011
// Description: Global Search Paths Editor
// 
// 

#ifndef GLOBAL_PATHS_H
#include "GlobalPathEditor.h"
#endif

#ifndef _WX_FILEDLG_H_BASE
#include <wx/filedlg.h>
#endif

#ifndef IDEFRAME_H
  #include "IdeFrame.h"
#endif
#include <TestProg.hxx>
#include "encryption/EncryptionInterface.h"

void WaitForObjectProcessorDone();

wxString LIST_DOUBLE_CLICK_TO_ADD_PROMPT = wxT("<Double click to add>");

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE ( GlobalPathWindow, UnisonPanel )
EVT_SET_FOCUS(              GlobalPathWindow::OnFocusWindow)  // who has the focus?
END_EVENT_TABLE ()

/**
*                 G L O B A L    P A T H S    W I N D O W
*/

GlobalPathWindow::GlobalPathWindow(ewView *vv, wxWindow *parentTab, bool tooltipEnable,  signed int tooltipDelay,
                           const wxPoint& pos, const wxSize& size, signed int style)
: UnisonPanel (vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("GlobalPathWindow"))),
  m_pathsList(NULL), m_pathsAdd(NULL)
{
  GlobalPathWindow *tdoc = (GlobalPathWindow *) m_view->GetDocument();

  //////////////////////////////////////////////////////////////////
  //////////////////    Main Panel is this    //////////////////////
  //////////////////////////////////////////////////////////////////

  wxBoxSizer *mainSizer = new wxBoxSizer( wxVERTICAL); 
  mainSizer->AddSpacer(8);
  wxStaticText * stext = new wxStaticText(this, wxID_ANY, 
                   wxT("Global paths are saved relative to the location of the test program and cannot be directly edited or deleted once they are added."));

  mainSizer->Add(stext, wxSizerFlags(0).HorzBorder());
  mainSizer->AddSpacer(8);

  m_pathsList = new GlobalPathListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                       (wxLC_REPORT | wxLC_NO_HEADER | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                         | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL),
                                       vv, true);

  _pathsList_id = m_pathsList->GetId();
  m_pathsList->InsertColumn ( 0, "Search Paths" ); // stupido
  m_pathsList->SetColumnWidth(0, 400);
  m_pathsList->SetToolTip(wxT("Add to the Global Paths list."));

  disableRightClick(m_pathsList);

  mainSizer->Add(m_pathsList,  wxSizerFlags(1).Expand().HorzBorder());
  mainSizer->AddSpacer(4);
  m_pathsAdd = new wxButton(this, wxID_ANY, wxT("Add Path..."));
  _pathsAdd_id = m_pathsAdd->GetId();
  m_pathsAdd->Connect(m_pathsAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (GlobalPathWindow::OnFileButton), NULL, this );
  disableRightClick(m_pathsAdd);

  mainSizer->Add(m_pathsAdd,  wxSizerFlags(0).Center());
  mainSizer->AddSpacer(4);

  //////////////////////////////////////////////////////////////////
  //////////////////        Finish It        //////////////////////
  //////////////////////////////////////////////////////////////////
  SetSizerAndFit(mainSizer);
  SetMinSize(wxDefaultSize);// recover from fit 
  SetToolTipEnable(tooltipEnable, tooltipDelay);  
}


void GlobalPathWindow::OnChildFocus(wxChildFocusEvent& event)
{
 // wxLogMessage(wxT("AppLibWindow::OnChildFocus"));
  UnisonAuiChildFocusEvent(this);
  event.Skip(false);
}

void GlobalPathWindow::setToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay)
{
  if(parent)
  {  
    const wxWindowList children = parent->GetChildren();
    int num_children = children.GetCount();
    for(int ii = 0; ii < num_children; ii++)
    {
      setToolTipEnable(children[ii], tooltipEnable, tooltipDelay);
    }

    wxToolTip * tip = parent->GetToolTip();
    if(tip)
    {
      tip->Enable(tooltipEnable);
      tip->SetDelay(tooltipDelay);
    }
  }
}
void GlobalPathWindow::SetToolTipEnable(bool tooltipEnable, signed int tooltipDelay)
{
  setToolTipEnable(this, tooltipEnable, tooltipDelay);
}



//////////////////////////////////////////////////////////////////
//////////////    R E M O V E   R I G H T  C L I C K    //////////
//////////////////////////////////////////////////////////////////

void GlobalPathWindow::IgnoreMouseDown(wxMouseEvent& event)
{
  if(event.ButtonDown(wxMOUSE_BTN_RIGHT))
  {
    event.Skip(false);
    event.StopPropagation();
  }
}


// temporarily turning off the default context menu since this behavior is not yet defined.
void GlobalPathWindow::disableRightClick(wxWindow * control)
{
  if(control)
  {
    control->Connect(control->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( GlobalPathWindow::IgnoreMouseDown), NULL, this);
  }
}

void GlobalPathWindow::addItems(const wxArrayString& fileList, bool convertToRelative)
{
  GlobalPathView * view =  (GlobalPathView*)GetView();
  if(view == NULL){return;}

  view->AddItems(fileList, convertToRelative);
}

GlobalPathWindow::~GlobalPathWindow()
{
}




void GlobalPathWindow::OnUpdate()
{
  if(m_pathsList)
  {
    m_pathsList->OnUpdate();
  }
}
void GlobalPathWindow::OnFocusWindow( wxFocusEvent &event ) 
{ 
  // tell the docmanager that this is the focused view
  ewView *viewx = GetView();
  if(viewx)
  {
    ewDocManager *edm = viewx->GetDocumentManager();
    if(edm)
    {
      edm->ActivateView( viewx, true ); 
    }
  }

  //tell the aui manager something happend with the focus
  UnisonAuiChildFocusEvent(this);
  event.Skip(false);
}



void GlobalPathWindow::OnFileButton(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
    if(eventobject->GetId() == m_pathsAdd->GetId())
    {
      wxString startingDir = wxEmptyString;


      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
      if(frame != NULL)
      {
        startingDir = frame->GetLastDirectory();
      }

      wxGenericDirDialog dfile(this, "Select a path", startingDir, wxDD_DEFAULT_STYLE);
      SharedMemory::reverse_lock reverseShmLock;
      if(dfile.ShowModal() == wxID_OK)
      {
        wxArrayString dirArray;
        dirArray.Add(dfile.GetPath());
        if(!dirArray[0].IsEmpty())
        {
          addItems(dirArray,true);
          m_pathsList->SetSelectAll(false);
          if (frame)
          {
            frame->SetLastDirectory(dirArray[0]);
          }
        }
      }
    }
  }
}

////////////////// reread the target list /////////////////////
void GlobalPathWindow::ReloadItemsList()
{
  m_pathsList->Reload();
}
/****************************************************************************************************************
*            												G L O B A L  P A T H  L I S T
****************************************************************************************************************/
IMPLEMENT_CLASS(GlobalPathListCtrl, UnisonListCtrl)

BEGIN_EVENT_TABLE ( GlobalPathListCtrl, UnisonListCtrl )
EVT_LIST_END_LABEL_EDIT( wxID_ANY,    GlobalPathListCtrl::OnEditLabel)
EVT_LIST_ITEM_ACTIVATED( wxID_ANY,    GlobalPathListCtrl::OnListDClick) 
EVT_SIZE(                             GlobalPathListCtrl::OnSize)
EVT_CONTEXT_MENU(                     GlobalPathListCtrl::IgnoreRightClick)
EVT_SET_FOCUS(GlobalPathListCtrl::OnSetFocus)
END_EVENT_TABLE ()

GlobalPathListCtrl::GlobalPathListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,
                                       const wxSize& size,signed int style,ewView *view, bool usesBlankAttr )
: UnisonListCtrl (parent, id, pos, size, style, view), m_usesBlankAttr(usesBlankAttr) 
{

  IdeConfigAccess * access = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
  {
    access = frame->GetConfigAccess();
  }
  if(access)
  {
    m_row_attr.SetTextColour(access->GetColor(EX_INSENSITIVE_FONT_COLOR));
  }
}

void GlobalPathListCtrl::OnUpdate()
{
  IdeConfigAccess * access = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
  {
    access = frame->GetConfigAccess();
  }
  if(access)
  {
    m_row_attr.SetTextColour(access->GetColor(EX_INSENSITIVE_FONT_COLOR));
  }
}

GlobalPathView * GlobalPathListCtrl::GetGlobalPathView() 
{return dynamic_cast<GlobalPathView*>(GetView());}

/** 
		clears the arrays that hold the object names and
		icon indexes.
*/
void GlobalPathListCtrl::ClearList() 
{
	SetItemCount(0);
}

/// make us turn into edit mode
void GlobalPathListCtrl::OnListDClick(wxListEvent& event) 
{ 
	Edit(event.GetIndex());
}

void GlobalPathListCtrl::DoRefresh() ///< gets fresh composition data from the view
{
  GlobalPathView * view =  (GlobalPathView*)GetView();
  if(view == NULL){return;}

  view->RebuildItemsList();
  Reload();
}

void GlobalPathListCtrl::Reload()
{
	ClearList(); 
  GlobalPathView * view =  (GlobalPathView*)GetView();
  if(view == NULL){return;}

  int num_items = view->GetNumItems();
  SetItemCount(num_items);	// since we are wxLC_VIRTUAL, we need to update this manually.
}

void GlobalPathListCtrl::IgnoreRightClick(wxContextMenuEvent& event)
{
  event.Skip(false);
  event.StopPropagation();
}

/** 
	This function may be overloaded in the derived class for a control 
	with wxLC_VIRTUAL style. It should return the attribute for the for 
	the specified item or NULL to use the default appearance parameters.
	wxListCtrl will not delete the pointer or keep a reference of it. 
		You can return the same wxListItemAttr pointer for every 
	OnGetItemAttr call.
		The base class version always returns NULL.

	@param  item is the row index in the list control
	@return  returns an wxListItemAttr or NULL.
*/
  wxListItemAttr *GlobalPathListCtrl::OnGetItemAttr( long item ) const 
{
	if( item < 0 ) return(NULL);
  wxString fileName = OnGetItemText(item, 0);

	if(m_usesBlankAttr && fileName.Cmp(LIST_DOUBLE_CLICK_TO_ADD_PROMPT)== 0)
	{
	  return (wxListItemAttr *)&m_blank_row_attr;
	}
  else 
    return (wxListItemAttr *)&m_row_attr;
} 

/**
	 This function must be overloaded in the derived class for a control 
	 with wxLC_VIRTUAL style. It should return the string containing the 
	 text of the given column for the specified item.
	 
	 @param  item is the row index in the list control.
	 @return  returns a string from the virtual datasource.
*/
wxString GlobalPathListCtrl::OnGetItemText( long item, long col) const 
{
	// wxLogMessage( wxT("IdeTranscript::OnGetItemText (%d,%d)"), item, col  );
  GlobalPathListCtrl * non_const_this = (GlobalPathListCtrl*)this;
  GlobalPathView * view =  (GlobalPathView*)non_const_this->GetView();
	if( item < 0 || view == NULL) return(wxEmptyString);

  return view->GetItemText( item, col);
}

/**
	 This function must be overloaded in the derived class for a 
	 control with wxLC_VIRTUAL style having an image list (if the 
	 control doesn't have an image list, it is not necessary to overload 
	 it). It should return the index of the items image in the controls 
	 image list or -1 for no image. In a control with wxLC_REPORT 
	 style, OnGetItemImage only gets called for the first column of
	 each line.
	 The base class version always returns -1.

	 @param  item is the row index in the list control.
	 @return  returns the icon index for the row in the imagelist. or -1
 */
int GlobalPathListCtrl::OnGetItemImage(long item) const
{
	return(-1);
}

/**
	 Overload this function in the derived class for a control with 
	 wxLC_VIRTUAL and wxLC_REPORT styles in order to specify the 
	 image index for the given line and column.
	 The base class version always calls OnGetItemImage for the 
	 first column, else it returns -1.
	 @param  item is the row index in the list control.
	 @return  returns the icon index for the row in the imagelist. or -1
*/
int GlobalPathListCtrl::OnGetItemColumnImage(long item, long ) const
{
  return(-1);
} 

void GlobalPathListCtrl::OnSize(wxSizeEvent& event)
{
  wxSize newSize = event.GetSize();

  int num_columns = GetColumnCount();
  if(num_columns > 0)
  {
    int reserved_size = 0;
    for(int cc = 0; cc < num_columns - 1; cc++)
    {
      reserved_size += GetColumnWidth(cc);
    }
    int new_width = newSize.GetWidth() - reserved_size;
    if (new_width > 0) SetColumnWidth(num_columns-1, new_width);

  }

  event.Skip();
}

// event handlers
void GlobalPathListCtrl::OnEditLabel(wxListEvent& event)
{
  GlobalPathView * view =  GetGlobalPathView();
  if(view == NULL || event.IsEditCancelled()){return;}

  signed int index = event.GetIndex();

  wxListItem oldItem;
  oldItem.SetId(index);
  GetItem(oldItem);
  wxString oldString = oldItem.GetText();

  if(!event.GetText().IsEmpty())
  {
    if (event.GetText().Cmp(LIST_DOUBLE_CLICK_TO_ADD_PROMPT) == 0)
    {
      event.Veto();
    }
    // else this is a simple append
    else if(oldString.Cmp(LIST_DOUBLE_CLICK_TO_ADD_PROMPT) == 0)
    {
      wxArrayString fileArray;
      fileArray.Add(event.GetText());
      if (view->AddItems(fileArray, false))
      {
        Reload(); // to update the number of items in the virtual list
        EnsureVisible(GetItemCount()-1);
        SelectRange(GetItemCount()-1, 1); // select last
        RefreshItems(0, GetItemCount()-1);
      }
    }
  }
}

/// List control tells the AUI manager that they've got focus. 
/// That way the pane will show as active
void GlobalPathListCtrl::OnSetFocus(wxFocusEvent& event)
{
  // call the virtual handler
 // wxLogMessage(wxT("list control::OnListCtrlSetFocus"));
  UnisonAuiChildFocusEvent(this);
  event.Skip(false);
}


/**
*                            G L O B A L  P A T H   V i e w
*/

IMPLEMENT_DYNAMIC_CLASS(GlobalPathView, ewView)
BEGIN_EVENT_TABLE( GlobalPathView, ewView)
END_EVENT_TABLE ()

GlobalPathView::GlobalPathView(): ewView(),
m_parent(NULL),
m_panel(NULL)
{

}

GlobalPathView::~GlobalPathView() 
{  
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool GlobalPathView::OnCreate( ewDocument *doc, signed int ) // flags)
{
  bool addpageselect = false;
  bool tooltips_enabled = true;
  signed int tooltip_delay = 1000; // in ms

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame && frame->GetSettings())
  {
    addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");
    tooltips_enabled = frame->GetShowToolTips(); // using the View->Tooltips menu that has been hooked up to the settings.
                                                 // GetSettings()->GetBool("/Appearance/ToolTips/Enable");
    tooltip_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
  }

  // 147751 MEM 2013-04-22 Per 141633 They don't want the Global Paths editor ending up in the consoles. The area is
  // too small and no one ever looks down there.
  wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
  if(editorfarm && doc && frame)
  {
    m_panel = new GlobalPathWindow(this, editorfarm, tooltips_enabled, tooltip_delay, wxDefaultPosition,  editorfarm->GetClientSize(), 0 ); // m_parent
    if(m_panel)
    {
      SetWindow(m_panel);
      wxString title;
      doc->GetPrintableName(title);
      editorfarm->AddPage( m_panel, title, addpageselect ); // 147751 MEM 2013-04-22
      ChangeAuiBitmap(  EwIconObject );

      if (frame->GetAui()) 
        frame->GetAui()->Update(); // and make sure its all done.

      return(true); // success

    }
  }
  return(false); // didnt work
}

/** Override this function to render the view on the given device context. */
void GlobalPathView::OnDraw(wxDC *)
{
  // wxLogMessage( wxT("GlobalPathWindow::OnDraw()") );
}

/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened).
    hint is as yet unused but may in future contain application-specific
    information for making updating more efficient.
*/
void GlobalPathView::OnUpdate(ewView *, wxObject *hint)
{
  GlobalPathWindow * win = dynamic_cast<GlobalPathWindow*>(GetWindow());
  if(win)
  {
    win->OnUpdate();
  }
}


void GlobalPathView::DoUpdateViews()
{
  ChangeAuiBitmap(EwIconObject);
}


int GlobalPathView::GetNumItems()
{
  return m_paths.GetCount();
}

wxString GlobalPathView::GetItemText( signed int item, int col)
{
  GlobalPathWindow * awin = (GlobalPathWindow*)GetEditor();
  if(awin == NULL || item == wxNOT_FOUND){return wxEmptyString;}

 return item < m_paths.GetCount()? m_paths[item] : wxString(wxEmptyString);
}
     

void GlobalPathView::RebuildItemsList( bool doReload)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock)
  {
    return;
  }

  UTL_ApplLibSearchPath * appSearch = EV_CURTP->getSearchPath();

  GlobalPathWindow* awin = (GlobalPathWindow*)GetEditor();
  if(awin == NULL ||  appSearch == NULL){return;}

  m_paths.Empty();

  unsigned num_paths = appSearch->getNumLoadedPaths();
  for(int nn = 0; nn < num_paths; nn++)
  {
    const char * path = appSearch->getLoadedPath(nn);
    m_paths.Add(wxT(path));
  }
  m_paths.Add(wxT(LIST_DOUBLE_CLICK_TO_ADD_PROMPT));


  if (doReload) awin->ReloadItemsList();
}


bool  GlobalPathView::AddItems( const wxArrayString& itemArray, bool convertToRelative)
{
  if( !UnisonCanAccessSharedMemory() )
  {
    return false;
  }

  bool doRebuild = addDirectories(itemArray, convertToRelative);
  if(doRebuild)
  {
    RebuildItemsList();
    DoUpdateViews();
  }
  return doRebuild;
}


bool GlobalPathView::addDirectories(const wxArrayString& itemArray, bool convertToRelative)
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame == NULL){return false;}
  UTL_ApplLibSearchPath * appSearch = EV_CURTP->getSearchPath();

  GlobalPathWindow* awin = (GlobalPathWindow*)GetEditor();
  if(awin == NULL || appSearch == NULL ||  itemArray.IsEmpty()){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
   {
    int num_items = itemArray.GetCount();
    for(int ii = 0; ii < num_items; ii++)
    {
      if(!itemArray[ii].IsEmpty())
      {
        wxString path = itemArray[ii];
        appSearch->appendAndLoadSearchPath(path.c_str());
        doRebuild = true;
      }
    }
   }
   // WaitFor... releases the semaphore for us
   WaitForObjectProcessorDone();
  }
  return doRebuild;
}


///< for aui gui changes 
void GlobalPathView::ChangeAuiTitle( const wxString &str )  
{
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if(ctrl && GetWindow() != NULL )
  {
    int page = ctrl->GetPageIndex(m_panel);
    if( page >= 0 )
    { 
      ctrl->SetPageText ( page, str);
    }
  }
}
void GlobalPathView::OnChangeFilename()
{
  GlobalPathDocument * adoc = (GlobalPathDocument*)GetDocument();
  if(adoc)
  {
    ChangeAuiTitle ( adoc->GetFilename() );
  }
}

void GlobalPathView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if(ctrl && GetWindow() != NULL )
  {
    int page = ctrl->GetPageIndex(m_panel);
    if( page >= 0 )
    {
      wxBitmap m_bitmap = wxNullBitmap;
      switch(  whichicon )
      {
        case EwIconObject : m_bitmap = wxBitmap( mini2xpm(MINI_GLOBAL_PATH) ); // tab_object_xpm );
             break;
        default : break;
      }
      if( !m_bitmap.IsOk() )
        m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
      ctrl->SetPageBitmap  ( page, m_bitmap );
    }
  }
}


/** Implements closing behaviour. The default implementation calls 
    ewDocument::Close to close the associated document. Does not delete 
    the view. The application may wish to do some cleaning up operations 
    in this function, if a call to ewDocument::Close succeeded. For 
    example, if your views all share the same window, you need to 
    disassociate the window from the view and perhaps clear the window. 
    If deleteWindow is true, delete the frame associated with the view. 
*/
bool GlobalPathView::OnClose(bool deleteWindow )
{
  if(!GetDocument()->Close())
    return(false);

  Activate(false);

  if(deleteWindow)
  {
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if(ctrl && GetWindow() != NULL)
    {
      int page = ctrl->GetPageIndex(m_panel);
      if( page >= 0 )
      {
        ctrl->DeletePage(page);
        SetWindow(NULL);
        return(true);
      }
    }
  }
  return(true);
}


/**
*             G L O B A L   P A T H   D O C U M E N T
*/

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(GlobalPathDocument, ewDocument)


GlobalPathDocument::GlobalPathDocument()
:ewDocument()
{
}

GlobalPathDocument::~GlobalPathDocument()
{
}

bool GlobalPathDocument::ShouldIBeOpen()
{
  return  (    !stgcore::Encryption::IsProtectedProgram() 
            ||  stgcore::Encryption::IsRemoteDebug() 
          ); 
}

bool GlobalPathDocument::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
                                       int16 message3, int16 message4, int16 message5)
{
  return(true);
}



// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool GlobalPathDocument::OnSaveDocument( const wxString& ) // filename
{
  // doesnt need to implement save 
  return(true);
}

void GlobalPathDocument::GlobalRefresh()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    // we need to recover from the global refresh
  }
}

/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */
bool GlobalPathDocument::OnOpenDocument(const wxString& filename)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    if (!ShouldIBeOpen()) return false; // don't open
    
    GlobalPathView * gview = dynamic_cast<GlobalPathView*>(GetFirstView());
    if(gview)
    {
      gview->RebuildItemsList();
    }
    SetFilename(filename, true);
  }
  return(true);
}


/** The default implementation calls OnSaveModified and
    DeleteContents, makes a default title for the document, 
    and notifies the views that the filename (in fact, the 
    title) has changed. 

    116488 needed to add new object naming...
    Hmmm this happens too late in the sequence.
*/
bool GlobalPathDocument::OnNewDocument()
{
  // fix the tab, both the filename and (document)title are valid
  if(GetFirstView())
    ((GlobalPathView*)GetFirstView())->ChangeAuiTitle ( GetFilename() );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    // if it works return true, otherwise return false.
    return(true);
  }
  return false;
}



/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool GlobalPathDocument::IsModified(void) const
{
  // object are fuuny about modified, they only need
  // to note this for undo...
  return(false);
}

/** You may need to override this if your document view maintains its
    own record of being modified (for example if using wxTextWindow to
    view and edit the document).
    @param mod  Call with true to mark the document as modified
    since the last save, false otherwise. 
*/
void GlobalPathDocument::Modify(bool mod)
{  
  ewDocument::Modify(mod);
  /// @bug what to do about this! the STC has no DiscardEdits type function - do we care?
}





