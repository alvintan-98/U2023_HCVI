//   
// Copyright (C) LTXC 2012
//               ALL RIGHTS RESERVED
//
// Module: NewFile.cpp
// Created: Mar 15, 2012
// Description:
//  New File dialog
// 
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include "SupportDlogs.h"
#include <IdeNewFile.h>
#include <IdeBrowserService.h>
#include <IdeFrame.h>
#include <iostream>
#include <sstream>
#include <wx/splitter.h>
#include <wx/button.h>

using namespace std;
UTL_ApplicationLibrary *CreateApplicationLibraryObject(const char * libraryName);

//
// List control's resize behavior is retarded. Check the width of the header
// and the contents and choose the larger.
int GetColWidth (UnisonListCtrl *listCtrl, int col)
{
    if (!listCtrl)
        return -1;

    int maxWidth = 0;
    listCtrl->SetColumnWidth (col, -1);
    maxWidth = max (maxWidth, listCtrl->GetColumnWidth(col));
    listCtrl->SetColumnWidth (col, -2);
    maxWidth = max (maxWidth, listCtrl->GetColumnWidth(col));
    listCtrl->SetColumnWidth (col, maxWidth);
    return maxWidth;
}

void AutosizeListColumn (UnisonListCtrl *listCtrl, int expandColumn = -1)
{
    if (!listCtrl)
        return;
    int totalWidth = 0;
    int ncol = listCtrl->GetColumnCount();
    expandColumn = (expandColumn == -1) ? ncol-1 : expandColumn;
    //
    // Autosize the columns, tracking the sum width of all columns
    for (int col = 0; col < ncol; col++)
    {
        int width = GetColWidth (listCtrl, col);
        totalWidth += width;
    }

    //
    // get the width of the control
    wxSize ctrlSize = listCtrl->GetSize();
    int ctrlWidth = ctrlSize.GetWidth() - 5;
    //
    // if the control is wider than the total width of the columns, resize the
    // expand column to take up the extra space
    if (ctrlWidth > totalWidth)
    {
        int currentExpandColumnWidth = listCtrl->GetColumnWidth(expandColumn);
        listCtrl->SetColumnWidth (expandColumn, currentExpandColumnWidth + ctrlWidth  - totalWidth);
    }
}

BEGIN_EVENT_TABLE ( CodeTemplateList, UnisonListCtrl )
EVT_LIST_ITEM_SELECTED( wxID_ANY, CodeTemplateList::OnListSelected )
EVT_SIZE( CodeTemplateList::OnSize )
END_EVENT_TABLE ()

IMPLEMENT_CLASS( CodeTemplateList, UnisonListCtrl )

CodeTemplateList::CodeTemplateList (wxWindow *parent, const wxWindowID id) : UnisonListCtrl ( parent, id, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxHSCROLL | wxVSCROLL |wxLC_SINGLE_SEL | wxBORDER_SUNKEN, NULL)
{
    DoRefresh();
}

/// destructor
CodeTemplateList::~CodeTemplateList()  
{
}

void CodeTemplateList::ClearList()
{
    ClearAll();
}

void CodeTemplateList::DoRefresh()
{
    m_templates.clear();
    int i = 0;
    wxArrayString templates;
    ClearAll();
    InsertColumn (0, "Templates", wxLIST_FORMAT_LEFT, -2);
    InsertColumn (1, "Description", wxLIST_FORMAT_LEFT, -2);
    InsertItem (i, "<empty h file>");
    SetItem (i++, 1, "");
    InsertItem (i, "<empty cpp file>");
    SetItem (i++, 1, "");
    for (vector<CodeTemplate>::iterator tmplItr = CodeTemplate::knownTemplates.begin(); 
        tmplItr != CodeTemplate::knownTemplates.end(); tmplItr++)
    {
        if (!tmplItr->validForNewFile)
            continue;
        InsertItem (i, tmplItr->name);
        SetItem (i++, 1, tmplItr->description);
        m_templates.push_back (*tmplItr);
    }
}

void CodeTemplateList::OnListSelected(wxListEvent& event)
{
    NewFileDialog *parent = (NewFileDialog*)(GetParent()->GetParent()->GetParent());
    if (parent)
    {
        int idx = event.GetIndex() - 2;
        switch (idx)
        {
        case -2: parent->SetTemplate (hTemplate); break;// empty h file
        case -1: parent->SetTemplate (cppTemplate); break;// empty cpp file
        default:
            if (idx>= 0 && idx < m_templates.size())
                 parent->SetTemplate (m_templates[idx]);
        }
    }
    parent->UpdateFiles();
}

void CodeTemplateList::OnSize(wxSizeEvent& event)
{  
    AutosizeListColumn (this);
    event.Skip();
}


BEGIN_EVENT_TABLE(NewFileDialog, wxDialog)
EVT_BUTTON(wxID_OK, NewFileDialog::OnOK)
EVT_BUTTON(IDE_NEW_FILE_ADDAPP, NewFileDialog::OnApplLib)
END_EVENT_TABLE()
IMPLEMENT_CLASS(NewFileDialog, wxDialog)

NewFileDialog::NewFileDialog(wxWindow *parent, const wxString& message,const wxString& caption,
                             const wxString& type_value, const wxPoint& pos)
: wxDialog(parent, wxID_ANY, caption, pos, wxSize (500,600), wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER)  // MEM 01-17-2012 Don't let it be always on top
                                                                                                      // otherwise the secondary dialogs will not be viewable
{
    wxBoxSizer *topsizer = new wxBoxSizer( wxVERTICAL ); // top level sizer
    //
    // Create a splitter window, the template list goes in the top half, variables go
    // into the bottom half
    wxSplitterWindow * splitter = new wxSplitterWindow(this, wxID_ANY, wxDefaultPosition, 
                                                       wxDefaultSize, wxSP_3D);
    topsizer->Add (splitter, wxSizerFlags(1).Border().Expand());
    splitter->SetMinimumPaneSize(20); // prevent unsplitting

    // This window contains the templates list and its label
    wxPanel *templatesWindow = new wxPanel (splitter, wxID_ANY, wxDefaultPosition);
    wxBoxSizer *templatesSizer = new wxBoxSizer ( wxVERTICAL );

    // templates list
    CodeTemplate::LoadTemplates();
    templateList = new CodeTemplateList ( templatesWindow, wxID_ANY);
    templatesSizer->Add(templateList, wxSizerFlags(1).Align(wxALIGN_LEFT).Border().Expand());

    templatesWindow->SetSizer(templatesSizer);

    // this window contains the variables spreadsheet and its label
    wxPanel *variablesWindow = new wxPanel (splitter, wxID_ANY, wxDefaultPosition);
    wxBoxSizer *variablesSizer = new wxBoxSizer ( wxVERTICAL );

    // variables Sheet
    variables = new VariablesSheet(variablesWindow, wxID_ANY);
    variablesSizer->Add(variables, wxSizerFlags(3).Border().Expand());
    variablesTable = new VariablesTable ();
    variables->SetTable( variablesTable, TRUE); 
    variablesTable->SetSheet (variables);
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    IdeSettings *settings = (frame) ? frame->GetSettings() : NULL;  
    if (settings)
    {
        variables->SetShowToolTips(frame->GetShowToolTips());
        variables->SetTipDelay(settings->GetLong(wxT("/Appearance/ToolTips/Delay")));
    }
    variablesWindow->SetSizer(variablesSizer);

    // files list
    m_filesList = new FilesList (variablesWindow, wxID_ANY);
    variablesSizer->Add (m_filesList, wxSizerFlags(2).Align(wxALIGN_LEFT).Border().Expand());

    // add to application library button
    wxBoxSizer *addApplibSizer = new wxBoxSizer ( wxHORIZONTAL );
    wxButton *addApplibButton = new wxButton (variablesWindow, IDE_NEW_FILE_ADDAPP, "Add to Application Library...");

    addApplibSizer->Add(addApplibButton, wxSizerFlags().Border());
    m_applibName = new wxTextCtrl (variablesWindow, wxID_ANY);
    addApplibSizer->Add(m_applibName, wxSizerFlags(1).Border().Center());
    variablesSizer->Add(addApplibSizer, wxSizerFlags().Border().Expand());

    // configure the splitter
    splitter->SplitHorizontally(templatesWindow, variablesWindow);
    splitter->SetSashPosition (200);

    // buttons for the dialog are at the top level, not in the splitter window
    signed int buttons_style = wxOK|wxCANCEL;
    wxSizer *buttonSizer = CreateSeparatedButtonSizer(buttons_style & ButtonSizerFlags);

    if ( buttonSizer )
        topsizer->Add(buttonSizer, wxSizerFlags().Border().Expand());

    SetSizer( topsizer );

}

NewFileDialog::~NewFileDialog()
{
}

void NewFileDialog::SetTemplate (CodeTemplate templ)
{
    variablesTable->SetTemplate(templ);
}

//
// populate the files list from the template and it's parameters
void NewFileDialog::UpdateFiles()
{
    CodeTemplateInstantiation values = GetVariables();
    CodeTemplate tmpl = GetTemplate();
    int numFiles = tmpl.GetNumFiles();
    wxArrayString files;
    m_filesList->ClearAll();
    m_filesList->InsertColumn (0, "Files to be generated:", wxLIST_FORMAT_LEFT, -2);
    m_filesList->InsertColumn (1, "");
    if (numFiles != 0)
    {
        for (int idx = 0; idx < numFiles; idx++)
        {
            string filename, body;
            // get the filename and body for this file with all of the
            // values substituted in for the variables
            tmpl.GetFilename (idx, filename, values);
            files.Add (filename.c_str());
            m_filesList->InsertItem (idx, filename.c_str());
            m_filesList->SetItem (idx, 1, "");
            m_filesList->SetItemColumnImage (idx, 1, 0);
        }
    }
    AutosizeListColumn (m_filesList, 0);
}

void NewFileDialog::OnApplLib(wxCommandEvent& event)
{

   wxArrayString arrytypes (1, ewObjectTypeName(EV_APPL_LIB));
   wxString seed = "";
   wxArrayString objectList;

   int num_obj = ewFindObjectName2( this, arrytypes, objectList, seed, true, false);// in ewObjectFinder.cpp
   if (num_obj >0)
        m_applibName->SetValue (objectList[0]);
}

BEGIN_EVENT_TABLE(FilesList, UnisonListCtrl)
EVT_LIST_ITEM_ACTIVATED(wxID_ANY, FilesList::OnListboxActivated)
EVT_LIST_ITEM_RIGHT_CLICK(wxID_ANY, FilesList::OnListboxRightClick)
EVT_LIST_ITEM_SELECTED( wxID_ANY, FilesList::OnListSelected )
EVT_LEFT_DOWN (FilesList::OnMouseClick)
EVT_MENU(wxID_ANY, FilesList::OnMenu)
EVT_SIZE( FilesList::OnSize )
END_EVENT_TABLE()
IMPLEMENT_CLASS(FilesList, UnisonListCtrl)

FilesList::FilesList(wxWindow* parent, wxWindowID id) : UnisonListCtrl (parent, id, wxDefaultPosition, wxDefaultSize, wxLC_REPORT|wxLC_SINGLE_SEL | wxLC_EDIT_LABELS|wxBORDER_SUNKEN, NULL), m_imagelist(NULL), listItem(-1), m_clickPos(-1,-1) {
    InsertColumn (0, "Files to be generated:");
    InsertColumn (1, "");

    wxIcon icon(tab_ltx_xpm);
    m_imagelist = new wxImageList(16, 16, true);
    int index = m_imagelist->Add(wxArtProvider::GetBitmap( wxART_FOLDER,wxART_OTHER, wxSize(16,16)) );   // fallback
    SetImageList (m_imagelist, wxIMAGE_LIST_SMALL);
}

FilesList::~FilesList()
{
    if (m_imagelist)
    {
        delete m_imagelist;
        m_imagelist = NULL;
    }
}

// double click
void FilesList::OnListboxActivated(wxListEvent& event)
{
    EditLabel(event.GetIndex());
    return;
}

//
// The item selected event doesn't populate the click
// location or the column in the wxListEvent class :/
// So it's kind of a hack, but I am counting on both
// the click event and the selected event working together.
// I save the position from the mouse click event and use
// it to determine the column for the selection event.
void FilesList::OnMouseClick (wxMouseEvent& event)
{
    m_clickPos = event.GetPosition();
    event.Skip();
}

void FilesList::OnListSelected(wxListEvent& event)
{
    
    wxPoint point = m_clickPos;
    int colWidth = GetColumnWidth(0);
    if (point.x > colWidth)
    {
        listItem = event.GetIndex();
        EditItem();
    }
    return;
}

void FilesList::OnListboxRightClick(wxListEvent& event)
{
    listItem = event.GetIndex();
    wxPoint pos = event.GetPoint();
    wxMenu menu;
    menu.SetTitle (_T("Edit File"));
    menu.Append( wxID_ANY, _T("Edit..."));
    PopupMenu(&menu, pos.x, pos.y);
    return;
}

void FilesList::EditItem()
{
    if (listItem < 0)
        return;
    wxString filePath = GetItemText(listItem);
    wxGenericFileDialog dfile(this, wxT("Change File"), wxPathOnly(filePath), wxFileNameFromPath(filePath), 
                              "*.*", wxFD_SAVE|wxFD_OVERWRITE_PROMPT,  wxDefaultPosition);
    SharedMemory::reverse_lock reverseShmLock;
    if(dfile.ShowModal() == wxID_OK)
    {
        wxString tmp = dfile.GetPath();
        SetItemText (listItem, tmp);
        AutosizeListColumn (this, 0);
    }
}

void FilesList::OnMenu(wxCommandEvent& event)
{
    wxCommandEvent dummy;
    EditItem();
}

void FilesList::OnSize(wxSizeEvent& event)
{
    AutosizeListColumn (this, 0);
    event.Skip();
}

void NewFileDialog::OnOK(wxCommandEvent& WXUNUSED(event) )
{
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    ewDocManager *docManager = (frame) ? frame->GetDocManager() : NULL;
    if (!docManager)
        return;
    CodeTemplateInstantiation values = GetVariables();
    //
    // make sure that all variables have a value
    for (CodeTemplateInstantiation::iterator valueItr = values.begin(); valueItr != values.end(); valueItr++)
    {
        if (valueItr->second.size() == 0)
            return;
    }
    //
    // if an application library was requested, get the pointer
    UTL_ApplicationLibrary *appLibObj = NULL;
    wxString applicationLibrary = m_applibName->GetValue();
    if (!applicationLibrary.IsEmpty())
    {
        SharedMemory::lock shmLock;
        // Get the application library
        appLibObj = (UTL_ApplicationLibrary *)TR_FindSymbol ( applicationLibrary.c_str(), EV_APPL_LIB );
        // check if it was allowed...can't just NULL the pointer because of the CreateApplicationLibrary below
        if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(appLibObj))
        {
            LTXMessageDialog("Private libraries may not be altered in a protected program unless you are in a Remote Debug Session.", "Attempting to alter Private library", wxOK, this);
            return;
        }
        // if it did not exist, create it.
        if (appLibObj == NULL)
            appLibObj = CreateApplicationLibraryObject(applicationLibrary.c_str());
    }
    ApplLibReturnCode retCode = ApplLib_Succeeded;//AA. SPR 145663
    std::list<wxString> lsDupFiles;

    CodeTemplate tmpl = GetTemplate();
    int numFiles = tmpl.GetNumFiles();
    for (int idx = 0; idx < numFiles; idx++)
    {
        string filename, body;
        ewDocTemplate *docTemplate = NULL;
        // get the filename and body for this file with all of the
        // values substituted in for the variables
        filename = m_filesList->GetItemText(idx).c_str();
        if (filename.empty()) // shouldn't happen, but just in case
             continue;

        wxString name = wxGetCwd() + "/" + filename.c_str(); // convert to full path
        //
        // if the document already exists, close it. We want this new file instead.
        ewDocument *existingDocument = docManager->FindDocument(name);
        if (existingDocument)
            frame->CloseDocuments(existingDocument);
        //
        // find an appropriate docmanager template for the file
        // if no docmanager template found, just get the generic cpp template
        wxString ext;
        wxSplitPath(name, NULL, NULL, &ext);
        if (!ext.IsEmpty())
            docTemplate = docManager->FindTemplateForExt(ext);
        if (!docTemplate)
            docTemplate = docManager->FindTemplateForExt("cpp");
        if (!docTemplate)
            continue;
        //
        // spawn the document
        ewDocument *newDoc = docTemplate->CreateDocument(name, NULL, 0);
        if (!newDoc)
            continue;
        //
        // configure and populate the document
        newDoc->SetDocumentName(docTemplate->GetDocumentName());
        newDoc->SetDocumentTemplate(docTemplate);
        newDoc->SetTitle (wxFileNameFromPath(name)); // name the buffer
        newDoc->SetFilename (name, true); // full path

        tmpl.GetFileBody (idx, body, values); // the the body of the file
        wxString bufferText(body.c_str());
        newDoc->AppendText(bufferText);   // insert body of code into the buffer

        // it's kind of weird to pre-save the document, but if they are
        // adding this file to an application library, we really want the
        // file to be there. We also don't want to give the user another
        // chance to rename the file after we have added it to an application
        // library. We might want to execute this only if an application 
        // library was selected.
        newDoc->OnSaveDocument(name);     // save the document
        //
        // Add the new file to an application library if requested
        if (appLibObj != NULL)
        {    // add the file
            if (ext == "h" || ext == "hxx")
            {
                retCode = appLibObj->addIncludeFileFullname(name);
                if(retCode == ApplLib_DupFileName)//AA. SPR 145663
                {
                  if(lsDupFiles.size() <= MAX_DUP_FILES)
                  {
                    lsDupFiles.push_back(name);
                  }
                }
            }
            else
            {
                retCode = appLibObj->addSourceFileFullname(name);
                if(retCode == ApplLib_DupFileName)//AA. SPR 145663
                {
                  if(lsDupFiles.size() <= MAX_DUP_FILES)
                  {
                    lsDupFiles.push_back(name);
                  }
                }
            }
        }
    }

    ShowDupFiles(lsDupFiles);//AA. SPR 145663

    //
    // Update the GUI to reflect application library changes
    if (appLibObj != NULL)
    {
        IdeBrowserDocument *browserDoc = (IdeBrowserDocument *)docManager->FindDocument("BrowserService", ewDOCVIEW_SERVICE );
        if (browserDoc)
            browserDoc->ApplicationLibrariesChanged(appLibObj, true);
    }

    EndModal(wxID_OK);
}


IMPLEMENT_CLASS( VariablesSheet, UnisonSheet )
BEGIN_EVENT_TABLE ( VariablesSheet, UnisonSheet )
EVT_TIMER       ( wxID_ANY, VariablesSheet::OnTipTimer )
EVT_SIZE ( VariablesSheet::OnSize )
END_EVENT_TABLE ()

VariablesSheet::VariablesSheet(wxWindow *parent, wxWindowID id,
                               const wxPoint& pos, const wxSize& size,
                               signed int style, const wxString& name)
: UnisonSheet( parent,id,pos, size, wxBORDER_SUNKEN | style, name ), m_tip_timer(NULL), tipper(NULL)
{
    SetRowHeight( -1, 0); // hide the title row/column
    SetColWidth( -1, 0 );
}

VariablesSheet::~VariablesSheet() // destructor
{
}


void VariablesSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
    event.Skip(true);
    return;
}

void VariablesSheet::UpdateToolTipHandler(wxMouseEvent& event, bool killTimer)
{
    int x, y;
    wxPoint mousePos = event.GetPosition();
    CalcUnscrolledPosition( mousePos.x, mousePos.y, &x, &y );
    wxSheetCoords coords(XYToGridCell( x, y ));

    if (killTimer)
    {
        killTipTimer();
    }
    else if (GetShowToolTips())
    {
        static int last_Row = -1, last_Col = -1;
        wxSize cellSize = GetCellSize(coords);

        int eventX = event.GetX();
        int eventY = event.GetY();  
        ClientToScreen(&eventX, &eventY);

        wxRect cellRect(eventX, eventY, cellSize.GetWidth(), cellSize.GetHeight());

        VariablesTable* ltxTable = (VariablesTable*)GetTable();
        if (ltxTable == NULL)
        {
            return;
        }

        CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
        SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
        int cache_row = 0, cache_col = 0;
        if (adapter == NULL || 
            !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
            return;

        // get the cell and see what's in it
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if (cell == NULL || cell->GetSpareString1() == NULL)
        {
            return;
        }

        wxString tip = cell->GetSpareString1();

        // now they move again so pop it up again.
        if (last_Row != coords.GetRow() || last_Col != coords.GetCol() ||
            (( m_tip_timer == NULL || !m_tip_timer->IsRunning()) && tipper == NULL))
        {
            killTipTimer();
            if (!tip.IsEmpty())
            {
                startTipTimer(tip, cellRect);
            }
        }
        last_Row = coords.GetRow();
        last_Col = coords.GetCol();
        // if the tip timer went NULL, then restart it. This happens when we've dismissed the timer for some reason

    }
}
void VariablesSheet::OnTipTimer( wxTimerEvent &WXUNUSED(event) )
{
    if (tipper)
    {
        tipper->SetTipWindowPtr(NULL);
        tipper->Close();
    }
    tipper = NULL;

    if (IsCellEditControlCreated() || IsCellEditControlShown())
        return;

    tipper = new wxTipWindow(this, m_current_tip, 100, &tipper, &m_current_rect);
}

void VariablesSheet::killTipTimer()
{
    if (tipper)
    {
        tipper->SetTipWindowPtr(NULL);
        tipper->Close();
    }
    tipper = NULL;

    if (m_tip_timer)
    {
        if (m_tip_timer->IsRunning())
            m_tip_timer->Stop();

        delete m_tip_timer;
        m_tip_timer = NULL;
    }
}

void VariablesSheet::startTipTimer(const wxString& tip, wxRect& cellRect)
{
    m_current_tip = tip;
    m_current_rect = cellRect;

    if (!m_tip_timer)
        m_tip_timer = new wxTimer(this, wxID_ANY);

    if (!m_tip_timer->IsRunning())
        m_tip_timer->Start(m_tip_delay, true); // one shot
}


void VariablesSheet::OnSize(wxSizeEvent &event)
{
    VariablesTable* ltxTable = (VariablesTable*)GetTable();
    if (ltxTable)
        ltxTable->ApplyColumnWidths();
    event.Skip(true);
}


/** VariablesTable is the data interface for debug data database */
VariablesTable::VariablesTable()
: LTXSheetCacheTable()
{
    CacheTableWx * cacheTable = new CacheTableWx();
    SetCacheTablePtr(cacheTable);

    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        SetConfigAccess(frame->GetConfigAccess());

    LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
    myattrp->SetGridTablePtr(this);
    SetAttrProvider( myattrp, true );

    SheetAdapterWx *adapter = new SheetAdapterWx();
    adapter->SetSheetTable(this);
    SetSheetAdapter(adapter);
}

/** VariablesTable destructor */
VariablesTable::~VariablesTable() 
{
}

int VariablesTable::GetNumberRows() 
{
    return m_variables.size()+1;
}

int VariablesTable::GetNumberCols() 
{
    return 2;
}

void VariablesTable::ApplyColumnWidths()
{
    wxArrayInt userColWidths = GetUserColumnWidths();
    int last_recorded_col = userColWidths.GetCount();
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if (sheet == NULL)
    {
        return;
    }
    sheet->BeginBatch();
    int num_cols = GetNumberCols();
    int col = 0;

    wxSize ctrlSize = sheet->GetSize();
    sheet->AutoSizeCol (0, false);
    int colWidth = sheet->GetColWidth (0);
    sheet->AutoSizeCol (1, false);
    int remainingWidth = ctrlSize.GetWidth() - 5 - colWidth;
    if (remainingWidth > sheet->GetColWidth (1))
        sheet->SetColWidth (1, remainingWidth);

    sheet->EndBatch();
}

void VariablesTable::Rebuild(bool redrawTable)
{
    FlushCache();
    UpdateSheetRowsCols(wxSHEET_UpdateAll);         
    ApplyColumnWidths();

    if (redrawTable)
    {
        UnisonSheet * sheet = (UnisonSheet*)GetView();
        sheet->Refresh();
    }
    VariablesSheet *sheet = GetSheet();
    NewFileDialog *parent = (NewFileDialog*)(sheet->GetParent()->GetParent()->GetParent());
    parent->UpdateFiles();
}

void VariablesTable::FlushCache()
{
    CacheTableWx * cacheTable = GetCacheTablePtr();
    if (cacheTable)
        cacheTable->Zap();
}

void VariablesTable::SetValue( const wxSheetCoords& coords, const wxString &str ) 
{
    string label;
    int idx = coords.GetRow();
    if (idx > 0 && idx <= m_templ.variables.size())
        label = m_templ.variables[idx-1].label;
    if (label.size() > 0)
    {
        m_variables[label] = str.c_str();
        Rebuild(); // and push it out...
    }
}

wxString VariablesTable::GetValue( const wxSheetCoords& coords ) 
{
    SheetAdapterWx * adapter = GetSheetAdapter();
    CacheTableWx *cacheTable = GetCacheTablePtr();

    if (cacheTable ) // && wxSheet::IsGridCell(coords)) // grid cell excludes title positions
    {
        int cache_row = coords.GetRow();
        int cache_col = coords.GetCol();
        if (adapter)
        {
            cache_row = adapter->SSRowToCache(coords.GetRow());
            cache_col = adapter->SSColToCache(coords.GetCol());
        }

        CacheCellWx *cell = cacheTable->GetCell( cache_row, cache_col );
        if (cell == NULL)
        {
            // make cell is expected to work with the adapter, so send in the unconverted coordinates.
            makeCell( coords.GetRow(), coords.GetCol() );
            cell = cacheTable->GetCell(cache_row, cache_col);
        }
        if (cell)
        {
            return(wxString::Format(wxT("%s"), cell?cell->FetchCellDisplayStr():"" ));
        }
    }
    return("");
}

void VariablesTable::SetTemplate (CodeTemplate templ)
{
    m_templ = templ; 
    m_variables.clear();
    for (vector<TemplateVariable>::iterator varIter = m_templ.variables.begin(); varIter != m_templ.variables.end(); varIter++)
        m_variables.insert (pair<string,string>(varIter->label, varIter->defaultValue));
    Rebuild();
}

void VariablesTable::makeCell( int grid_row, int grid_col ) 
{
    wxSheetCellBuilder builder( GetConfigAccess());
    CacheCellWx *cell = NULL;
    CacheTableWx *cacheTable = GetCacheTablePtr();
    const char **bitmap = NULL; // pointer to icon data if used

    if ( cacheTable == NULL ) return;

    int cache_row = grid_row;
    int cache_col = grid_col;
    if ( cache_col < 0 || cache_row < 0 ) return; // not in the sheet

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  

    if ( cache_row == 0) // labels
    {
        const char *str1 = NULL;
        if ( cache_col == 0) str1 = "Template Parameter";
        else if ( cache_col == 1 ) str1 = "Value";
        else  str1 = ""; 
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));   
        builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(str1))); 
    }
    else if (cache_row >= 0 && cache_row < m_variables.size()+1)
    {
        int idx = cache_row-1;
        string label = m_templ.variables[idx].label;
        if (cache_col == 0) // variable name
        {
            wxString displayText = label.c_str();
//            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));   
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));   
            builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(displayText)));            string tooltip = m_templ.variables[idx].description;
            if (!tooltip.empty())
                builder.SetAttribute(ATTR_SPARE_STRING_1, new StringAData(SHStrDup(tooltip.c_str())));
        }
        else if (cache_col == 1 ) // value 
        {
            string value = (m_variables.count(label)) ? m_variables[label] : "";
            wxString displayText = value.c_str();
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(displayText)));  
        }
    }
    else
    {
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); // 22 GREY, 28 LIGHT GREY
        builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY)); 
    }

    cell = builder.MakeCacheCell();
    cacheTable->SetCell(cell, cache_row, cache_col);
}


