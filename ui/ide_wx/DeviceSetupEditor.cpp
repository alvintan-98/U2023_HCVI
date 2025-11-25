#include "DeviceSetupEditor.h"
#include "IdeFrame.h"
#include "IdeStcEditor.h"
#include "UnisonFramework.h"
#include "mtplib/ev_type.h"
#ifndef GEN_FINDERS_H
  #include <GeneratedFinders.h>
  #include "include/symtab.hxx"
#endif
#ifndef SUPPORT_DLOGS_H
  #include <SupportDlogs.h>
#endif
#include <wx/event.h>
#include <wx/sheet/sheetspt.h>
#include <wx/sheet/sheetatr.h>
#include <wx/toolbar.h>
#include <wx/choicdlg.h>
#include <wx/clipbrd.h>
#include <wx/tokenzr.h>
#include <wx/statline.h>
#include <wx/html/htmlwin.h>
#include <EVSODescription.hxx>
#include <UTL_BaseMid.h>
#include <wx/gdicmn.h>
#ifndef MULTILINETEXTDIALOG_H
#include <MultilineTextDialog.h>
#endif
#include <FindHelper.h>
#include <wx/dataobj.h>
#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
#include <wx/dynarray.h>
#include "UNO_DeviceSetupTasks.h"

using namespace DeviceSetupGUICommon;
using namespace DeviceSetupGUICommon::DeviceSetupLocal;
namespace
{
    bool StoppedAtDeviceSetupBreakpoint()
    {
        bool rval = false;
        auto breakpointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
        if (breakpointHelper->isStopped)
        {
            UUT_Block::Section section = breakpointHelper->section;
            rval = (section == UUT_Block::Section::Setup || section == UUT_Block::Section::ExitSetup);
        }
        return rval;
    }
    bool IsDeviceSetupTask(const PrivacyWrapper<UNO_DeviceSetup> & obj, int objRow)
    {
        return obj->getCell(objRow, UNO_DeviceSetupRowField::Task, ev_ShowValue) == "DeviceSetup";
    }
    // TODO remove comment code once DeviceSetup is incorporated into TestEditor. This is only kept around
    // as an example for TestEditor use for the Breakpoint gutter
    // bool IsIconColumn(int col) { return (col < 0 || col == int(DeviceSetupCTColumns::COL_DEBUG)); }
    bool IsExprColumn(int col) { return (col == int(DeviceSetupCTColumns::PINS) || col == int(DeviceSetupCTColumns::VALUE));}
    UNO_DeviceSetupRowField ColToField(int col)
    {
        switch(col)
        {
            case 1:
                return UNO_DeviceSetupRowField::Task;
            case 2:
                return UNO_DeviceSetupRowField::Pins;
            case 3:
                return UNO_DeviceSetupRowField::Value;
            case 4:
                return UNO_DeviceSetupRowField::Comment;
            default:
                return UNO_DeviceSetupRowField::Tag;
        }
    }
    // a local no-throw getTaskInfo implementation with a few tweaks
    DeviceSetupLookup::TaskInfo GetTaskInfo(const std::string & taskName)
    {
        DeviceSetupLookup::TaskInfo taskInfo{DeviceSetupLookup::TaskCategory::DELAY, false, "", DeviceSetupLookup::ValueRequired::No, false, DeviceSetupLookup::FinderType::NO_FINDER, ""};
        try
        {
            if (!taskName.empty())
            {
                taskInfo = DeviceSetupLookup::getTaskInfo(taskName);
            }
        }
        catch(std::runtime_error& e) 
        {
            // let base symbol deal with reporting Task errors (or we'll generate a lot on redraws)
        }
        return taskInfo;
    }
}
IMPLEMENT_DYNAMIC_CLASS(DeviceSetupDocument, ewDocument)
extern int resultToColor(const char* cell_value, const char* cell_expr);
void DeviceSetupPanel::IgnoreRightClick(wxMouseEvent& event)
{
    if (event.ButtonDown(wxMOUSE_BTN_RIGHT))
    {
        event.Skip(false);
        event.StopPropagation();
    }
}
// temporarily turning off the default context menu since this behavior is not yet defined.
void DeviceSetupPanel::disableRightClick(wxWindow* control)
{
    if (control)
    {
        control->Connect(control->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler(DeviceSetupPanel::IgnoreRightClick), NULL, this);
    }
}
DeviceSetupDocument::DeviceSetupDocument()
    : deviceSetupObj(NULL)
    , m_table(NULL)
{
    IdeConfigAccess* access = NULL;
    IdeFrame*        frame  = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
    {
        access = frame->GetConfigAccess();
    }
    m_table = new DeviceSetupCacheTable(this, access);
}
DeviceSetupDocument::~DeviceSetupDocument() { }
void DeviceSetupDocument::UpdateRow(ewView* sender, wxObject* hint, int row)
{
    if (deviceSetupObj == NULL || m_table == NULL)
    {
        return; // bad ptr
    }
    for (int col = 0; col < m_table->GetNumberCols(); ++col)
    {
        UpdateCell(sender, hint, row, col);
    }
}
void DeviceSetupDocument::UpdateCell(ewView* sender, wxObject* hint, int row, int col)
{
    DeviceSetupCacheTable *cTable = GetDeviceSetupCacheTable();
    CacheTableWx * cacheTable = cTable->GetCacheTablePtr();
    if (cTable == NULL) {
        return;
    }
    CacheCellWx *cell = cTable->makeCacheCell(row, col);
    cacheTable->SetCell(cell, row, col);
}
void DeviceSetupDocument::UpdateAllViews(ewView* sender, wxObject* hint)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock)
    {
        ewDocument::UpdateAllViews(sender, hint);
    }
}
bool DeviceSetupDocument::OnSaveDocument(const wxString& filename)
{
    return (true);
}
bool DeviceSetupDocument::RefreshContext(const wxString& filename)
{
    if (!UnisonCanAccessSharedMemory())
    {
        return (false);
    }
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (tryShmLock) // is the semaphore avaliable?
    {
        PrivacyWrapper<UNO_DeviceSetup> xDS = NULL;
        xDS                              = (UNO_DeviceSetup*)TR_FindSymbol(filename.c_str());
        if (xDS == NULL) // if it still fails, return false
        {
            SetFilename("", true);
            return (false);
        }
        deviceSetupObj = xDS;
        SetObject(deviceSetupObj);
        SetFilename(filename, true);
        xDS->Register();
        UpdateAllViews();
        return (true);
    }
    return (false);
}
bool DeviceSetupDocument::OnOpenDocument(const wxString& filename)
{
    // RefreshContext checks for shmem
    return (RefreshContext(filename));
}
bool DeviceSetupDocument::IsModified(void) const
{
    return false;
}
void DeviceSetupDocument::Modify(bool mod)
{
    ewDocument::Modify(mod);
}
PrivacyWrapper<UNO_DeviceSetup> DeviceSetupDocument::GetObject()
{
    return deviceSetupObj;
}

void DeviceSetupDocument::RenameObject(BaseSymbol *bs)
{
    if (bs->GetType() == EV_DEVICE_SETUP && bs->GetDisplayName() != nullptr)
    {
        wxString newFilename = bs->GetDisplayName();
        RefreshContext(newFilename);
        if (GetFirstView())
            ((DeviceSetupView*)GetFirstView())->ChangeAuiTitle(newFilename);
    }
}

int DeviceSetupDocument::SetObject(PrivacyWrapper<UNO_DeviceSetup> deviceSetup)
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
    {
        if (deviceSetupObj != NULL && deviceSetupObj != deviceSetup && WindowID != 0 && deviceSetupObj->AmIRegistered())
        {
            deviceSetupObj->UnRegister(WindowID);
        }
        deviceSetupObj = deviceSetup;
        m_table->SetObject( deviceSetup );
        RegisterObjects();
    }
    return 0;
}
bool DeviceSetupDocument::OnNewDocument()
{
    if (!UnisonCanAccessSharedMemory())
        return false;
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    // fix the tab, both the filename and (document)title are valid
    if (tryShmLock)
    {
        if (GetFirstView())
            ((DeviceSetupView*)GetFirstView())->ChangeAuiTitle(GetFilename());
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH);
        EV_CURTP->SetDoNotify(FALSE);
        XFlush(DisplayP);
        PrivacyWrapper<UNO_DeviceSetup> deviceSetup = (UNO_DeviceSetup*)new (BASE_SHMINFO) UNO_DeviceSetup(GetFilename().c_str());
        EV_CURTP->SetDoNotify(TRUE);
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);
        XFlush(DisplayP);
        if (deviceSetup)
            SetObject(deviceSetup);
        return true;
    }
    return false;
}
void DeviceSetupDocument::DebugDump()
{
}
// default for handling a client message is to do nothing and return false
bool DeviceSetupDocument::OnClientMessage(void* client_obj_ptr, int16 message1, int16 message2, int16 message3, int16 message4, int16 message5)
{
    static int  mypid             = getpid();
    BaseSymbol* objPtr            = (BaseSymbol*)client_obj_ptr;
    wxString    localDocumentName = GetFilename().IsEmpty() ? wxT("DeviceSetupDocument") : GetFilename().c_str();
    IdeFrame*   frame             = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    ewDocManager* docManager = GetDocumentManager();
    if (docManager && docManager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
        wxLogMessage(wxT("%s::OnClientMessage() message1 = %d %s message2 = %d message3 = %d message4 = %d message5 = %d"),
                     localDocumentName.c_str(),
                     message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
    }
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (!UnisonCanAccessSharedMemory() || !tryShmLock)
        return false;

    IdeStatusBar* sob = (IdeStatusBar*)wxWindow::FindWindowById(IDE_IDESTATUSBAR);
    {
        switch (message1)
        {
            case EV_DISPLAY_SITE_CHANGE: // multisite work
                UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
            break;
            case EV_GLOBAL_REFRESH:
            {
                wxString current_name = GetFilename();
                RefreshContext(current_name);
            }
            break;
            case EV_QUEUED_EVENTS:
                break;
            case EV_TEST_PROG:
            {
                if (message2 == EV_TP_NT_ENDBATCH) // MEM 146032 04-15-2013
                {
                    UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_GLOBAL_REFRESH);
                }
            }
            break;
            case EV_INTERTOOL:
            {
                switch (message2)
                {
                    case UNO_DeviceSetup::VALUE_CHANGED: 
                        UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
                        break;
                    case UNO_DeviceSetup::STRUCTURE_CHANGED:
                        UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
                        break;
                    default:
                        break;
                }
            }
            break;
        }
    }
    return true;
}
void DeviceSetupDocument::RegisterObjects()
{
}
void DeviceSetupDocument::UnregisterObjects()
{
}
IMPLEMENT_DYNAMIC_CLASS(DeviceSetupView, ewView)
    BEGIN_EVENT_TABLE(DeviceSetupView, ewView)
    EVT_MENU_RANGE(EXPAND_ALL_ID, COLLAPSE_ALL_ID, DeviceSetupView::OnCommand)
    EVT_MENU(COMMENTS_MENU_ID, DeviceSetupView::OnCommand)
    EVT_MENU(COPY_PRIMARY_MENU_ID, DeviceSetupView::OnCommand)
    EVT_MENU(PASTE_MENU_ID, DeviceSetupView::OnCommand)
    EVT_MENU(CUT_MENU_ID, DeviceSetupView::OnCommand)
END_EVENT_TABLE()
/// @warn REQUIRED to establish the focus control
//IMPLEMENT_DYNAMIC_CLASS(DeviceSetupPanel, UnisonPanel)
/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE(DeviceSetupPanel, UnisonPanel)
    EVT_CHAR(DeviceSetupPanel::KeyPressed)
END_EVENT_TABLE()
const signed int DeviceSetupPanel::ID_FORMULA_BAR = wxNewId();
wxColour         DeviceSetupPanel::defaColor      = wxColor("WHITE"); // saved bkColor
DeviceSetupPanel::DeviceSetupPanel(ewView* vv, wxWindow* parent, wxWindowID id,
                             const wxPoint&  pos,
                             const wxSize&   size,
                             signed int      style,
                             const wxString& name)
    : UnisonPanel(vv, parent, id, pos, size, style, name)
{
    m_view = vv;
    DeviceSetupDocument* tdoc;
    if (m_view)
    {
        tdoc = (DeviceSetupDocument*)(m_view->GetDocument());
    }
    // Create spreadsheet
    wxBoxSizer* mainSizer;
    wxBoxSizer* dbSizer;
    mainSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer* formulaSizer = new wxBoxSizer(wxHORIZONTAL);
    m_command_text           = new FormulaBar(this, ID_FORMULA_BAR);
    disableRightClick(m_command_text);
    formulaSizer->Add(m_command_text, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand());
    mainSizer->Add(formulaSizer, 0, wxEXPAND);
    dsSheet = new DeviceSetupSheet(this, wxID_ANY);
    mainSizer->Add(dsSheet, 1, wxEXPAND | wxFIXED_MINSIZE);
    SetSizerAndFit(mainSizer); // put this level of sizer in the panel
    SetMinSize(wxDefaultSize);
    // attach the sheet to its data provider
    // Set the height of a row or width of a col, -1 notation for labels
    //  use height/width = -1 to autosize from the row/col labels
    //  if ignore_min_size then set the value as is
    dsSheet->SetColWidth(-1, 1);
    dsSheet->SetRowHeight(-1, 0);
    dsSheet->SetDefaultRowHeight(20);
    dsSheet->SetRowLabelWidth(20);
    dsSheet->SetFormulaBar(m_command_text);
    dsSheet->SetView(m_view);
    m_command_text->SetActiveId(dsSheet->GetId());
    if(tdoc)
    {
      dsSheet->SetTable( tdoc->GetDeviceSetupCacheTable(), false);
    }
}
void DeviceSetupPanel::KeyPressed(wxKeyEvent& keyEvt)
{
    dsSheet->OnKeyCellUpdate(keyEvt);
}
DeviceSetupPanel::~DeviceSetupPanel()
{
}
void DeviceSetupPanel::DoRefresh()
{
    ewView* viewx = m_view;
    if (viewx && viewx->GetDocument())
    {
        Layout();
    }
}
//////////////////////////////////////
// DeviceSetupView::
// ///////////////////////////////////
DeviceSetupView::DeviceSetupView()
    : ewView()
    , m_parent(NULL)
    , m_panel(NULL)
{
    Connect(wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler(DeviceSetupView::OnFind));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler(DeviceSetupView::OnFind));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler(DeviceSetupView::OnFind));      
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler(DeviceSetupView::OnFind)); 
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler(DeviceSetupView::OnFind));  
}
DeviceSetupView::~DeviceSetupView()
{
}
void DeviceSetupView::OnActivateView(bool WXUNUSED(activate), ewView* WXUNUSED(activeView), ewView* WXUNUSED(deactiveView))
{
}
void DeviceSetupView::OnChangeFilename()
{
}
void DeviceSetupView::UpdateMenus()
{
    IdeFrame*         mainFrame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    DeviceSetupDocument* tdoc      = (DeviceSetupDocument*)GetDocument();
    if (mainFrame && mainFrame->GetDocManager() && tdoc)
    {
        ex_menubar_manager* menu_bar_manager = mainFrame->GetDocManager()->GetMenuManager();
        if (menu_bar_manager)
        {
            bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();
            // add the test execution menus as appropriate
            exIdHandles viewMenuHandles;
            if (amCurrentView)
            {
                viewMenuHandles.Add(wxID_PRINT_SETUP);
                viewMenuHandles.Add(wxID_PREVIEW);
                viewMenuHandles.Add(wxID_PRINT);
                // if we've got a flow node and it's not at a source breakpoint
                if (UnisonCanExecGhost() && !UnisonCompileInProcess())
                {
                    menu_bar_manager->enable_on(viewMenuHandles);
                }
                else
                {
                    menu_bar_manager->enable_off(viewMenuHandles);
                }
            }
        }
    }
}
BaseSymbol* DeviceSetupView::GetBaseSymbol() //SPR 147304
{
    DeviceSetupDocument* fdoc = (DeviceSetupDocument*)GetDocument();
    return (fdoc != NULL) ? fdoc->GetObject().GetBasePointer() : NULL;
}
void DeviceSetupView::UpdateToolbars()
{
    IdeFrame*         mainFrame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    DeviceSetupDocument* tdoc      = (DeviceSetupDocument*)GetDocument();
    if (mainFrame && mainFrame->GetDocManager() && tdoc)
    {
        ex_toolbar_manager* tool_bar_manager = mainFrame->GetDocManager()->GetToolbarManager();
        if (tool_bar_manager)
        {
            bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();
            // add the test execution menus as appropriate
            exIdHandles viewMenuHandles;
            // if we're not the current view, then we're not responsible for keeping these up to date
            if (amCurrentView)
            {
                viewMenuHandles.Add(CUT_MENU_ID);
                {
                    SharedMemory::reverse_lock rlock;
                    if (wxTheClipboard->IsSupported(wxDF_TEXT))
                        viewMenuHandles.Add(PASTE_MENU_ID);
                }
                viewMenuHandles.Add(wxID_PRINT_SETUP);
                viewMenuHandles.Add(wxID_PREVIEW);
                viewMenuHandles.Add(wxID_PRINT);
                if (UnisonCanExecGhost() && !UnisonCompileInProcess())
                {
                    tool_bar_manager->enable_on(viewMenuHandles);
                }
                else
                {
                    tool_bar_manager->enable_off(viewMenuHandles);
                }
                tool_bar_manager->update_manager(true);
            }
        }
    }
}
exIdHandles DeviceSetupView::GetMenuHandles()
{
    exIdHandles       viewMenuHandles;
    ewDocument* adoc          = GetDocument();
    bool              amCurrentView = (adoc == GetDocumentManager()->GetCurrentDocument());
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();
    if (amCurrentView)
    {
        viewMenuHandles.Add(wxID_PRINT_SETUP);
        viewMenuHandles.Add(wxID_PREVIEW);
        viewMenuHandles.Add(wxID_PRINT);
        viewMenuHandles.Add(EXPAND_ALL_ID);
        viewMenuHandles.Add(COLLAPSE_ALL_ID);
        viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
        viewMenuHandles.Add(CUT_MENU_ID);
        {
            SharedMemory::reverse_lock rlock;
            if (wxTheClipboard->IsSupported(wxDF_TEXT))
            viewMenuHandles.Add(PASTE_MENU_ID);
        }
        viewMenuHandles.Add(COMMENTS_MENU_ID);
        viewMenuHandles.Add(REPLACE_MENU_ID);

        if (canExecGhost && !compileInProcess)
        {
            viewMenuHandles.Add(CLONE_MENU_ID);
            viewMenuHandles.Add(RENAME_MENU_ID);
            viewMenuHandles.Add(DELETE_MENU_ID);
        }
    }
    viewMenuHandles.Add(CLOSE_MENU_ID);
    viewMenuHandles.Add(CLOSE_ALL_MENU_ID);
    return viewMenuHandles;
}
// get the view's set of toolbar handles that it can support at the moment
exIdHandles DeviceSetupView::GetToolbarHandles()
{
    exIdHandles       viewMenuHandles;
    ewDocument* adoc          = GetDocument();
    bool              amCurrentView = (adoc == GetDocumentManager()->GetCurrentDocument());
    if (amCurrentView)
    {
        viewMenuHandles.Add(wxID_PRINT);
        viewMenuHandles.Add(DELETE_MENU_ID);
        viewMenuHandles.Add(REPLACE_MENU_ID); 
    }
    return viewMenuHandles;
}
bool DeviceSetupView::OnCreate(ewDocument* doc, signed int flags)
{
    bool      addpageselect = false;
    IdeFrame* frame         = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame && frame->GetSettings())
        addpageselect = true;
    wxAuiNotebook* editorfarm = (wxAuiNotebook*)wxWindow::FindWindowById(IDE_EDITORFARM);
    if (editorfarm && doc)
    {
        m_panel = new DeviceSetupPanel(this, editorfarm, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL | wxVSCROLL);
        if (m_panel)
        {
            SetWindow(m_panel);
            wxString title;
            doc->GetPrintableName(title);
            editorfarm->AddPage(m_panel, title, addpageselect);
            ChangeAuiBitmap(EwIconObject);
            return (true); // success
        }
    }
    return (false); // didnt work
}
void DeviceSetupView::OnDraw(wxDC* dc)
{
}
void DeviceSetupView::OnUpdate(ewView* sender, wxObject* hint)
{
    UpdateMenus();
    UpdateToolbars();
    ChangeAuiBitmap(EwIconObject); ///< for aui gui changes
    if (!UnisonCanAccessSharedMemory())
        return;

    DeviceSetupDocument* tdoc    = (DeviceSetupDocument*)GetDocument();
    DeviceSetupPanel*    dsPanel = (DeviceSetupPanel*)GetEditor();
    DeviceSetupCacheTable * table = tdoc->GetDeviceSetupCacheTable();
    DeviceSetupSheet* sheet = (DeviceSetupSheet*)table->GetView();
    std::intptr_t castHint = reinterpret_cast<std::intptr_t>(hint);
    if (castHint == exVIEW_REASON_CONFIG_ANY || castHint == exVIEW_REASON_TEST_STRUCT || castHint == exVIEW_REASON_GLOBAL_REFRESH)
    {
        time_t current_time = time(NULL);
        bool   skip_rebuild = (difftime(current_time, m_last_rebuild) < REBUILD_FREQUENCY);
        if (skip_rebuild)
        {
            // skip rebuilding if we just rebuilt
            return;
        }
        // go ahead and rebuild
        table->Rebuild();
        m_last_rebuild = time(NULL); // do it again to get the freshest time
    }
    else if (castHint == exVIEW_REASON_TEST_DATA || castHint == exVIEW_REASON_DISPLAY_MODE)
    {
        table->Rebuild();
    }
    if (dsPanel)
    {
        dsPanel->DoRefresh();
    }
    sheet->AdjustScrollbars();
    sheet->Refresh();
    sheet->Update();
}
bool DeviceSetupView::OnClose(bool deleteWindow)
{
    if (!GetDocument()->Close())
        return (false);
    Activate(false);
    DeviceSetupDocument* doc = (DeviceSetupDocument*)GetDocument();
    doc->UnregisterObjects();
    if (deleteWindow)
    {
        // tell the aui to remove the page this view occupies
        wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
        if (ctrl && GetWindow() != NULL)
        {
            int page = ctrl->GetPageIndex(m_panel);
            if (page >= 0)
            {
                ctrl->DeletePage(page);
                SetWindow(NULL);
                return (true);
            }
        }
    }
    return (true);
}
void DeviceSetupView::OnFind(wxFindDialogEvent& event)
{
    event.Skip();
    DeviceSetupPanel* dsPanel = (DeviceSetupPanel*)GetWindow();
    if (dsPanel == NULL)
    {
        return;
    }
    DeviceSetupSheet* sheet = (DeviceSetupSheet*)(dsPanel->GetSheet());
    if (sheet == NULL)
    {
        return;
    }
    sheet->OnFind(event);
}
void DeviceSetupView::OnCommand(wxCommandEvent& event)
{
    if (!UnisonCanAccessSharedMemory())
        return;

    DeviceSetupDocument* tdoc = (DeviceSetupDocument*)(GetDocument());
    if (tdoc == NULL || m_panel == NULL)
        return;

    bool                         amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();
    PrivacyWrapper<UNO_DeviceSetup> tobj          = tdoc->GetObject();
    if (amCurrentView && tobj)
    {
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (event.GetId() >= EXPAND_ALL_ID && event.GetId() <= COLLAPSE_ALL_ID && tryShmLock) // is the semaphore avaliable?
        {
            DeviceSetupCacheTable *ltxTable = tdoc->GetDeviceSetupCacheTable();
            if(ltxTable)
            {
                event.Skip(false);
                ltxTable->SeedExpansionMap(ltxTable->GetObject(), "");
                for (auto it = ltxTable->tagExpansionMap.begin(); it != ltxTable->tagExpansionMap.end(); ++it)
                {
                    it->second.isExpanded = event.GetId()==EXPAND_ALL_ID;
                }
                ltxTable->Rebuild();
                if (ltxTable->GetView()) ltxTable->GetView()->Refresh();
            }
        }
        else if (event.GetId() == COMMENTS_MENU_ID)
        {
            {
                SharedMemory::reverse_lock reverseShmLock;
                ewObjectCommentDialog(GetEditor(), tobj.GetBasePointer());
            }
            // instruct event processing that we have dealt with this event
            event.Skip(false);
        }
        event.Skip(); // let the docmanager handle this event or keep fishing
    }
    event.Skip(); // let the docmanager handle this event or keep fishing
}

void DeviceSetupView::ChangeAuiTitle(wxString const& fileName) ///< for aui gui changes
{
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if(ctrl && GetWindow() != nullptr)
    {
        int page = ctrl->GetPageIndex(m_panel);
        if(page >= 0)
            ctrl->SetPageText(page, fileName);
    }
}

void DeviceSetupView::ChangeAuiBitmap(ewViewIcons) ///< for aui gui changes
{
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if (ctrl && GetWindow() != NULL)
    {
        int page = ctrl->GetPageIndex(m_panel);
        if (page >= 0)
        {
            stgcore::Privacy   priv = stgcore::Privacy::Public;
            SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
            if (tryShmLock)
            {
                BaseSymbol* bs = GetBaseSymbol();
                if (bs)
                {
                    priv = bs->GetDerivedPrivacy();
                }
            }
            int      icon     = (priv == stgcore::Privacy::Private) ? MINI_16x16_LOCK : MINI_DEVICE_SETUP;
            wxBitmap m_bitmap = wxBitmap(mini2xpm(icon));
            if (!m_bitmap.IsOk())
            {
                m_bitmap = wxArtProvider::GetBitmap(wxART_MISSING_IMAGE);
            }
            ctrl->SetPageBitmap(page, m_bitmap);
        }
    }
}
wxString DeviceSetupView::GetSelection()
{
    wxString value = "";
    DeviceSetupPanel* dsPanel = (DeviceSetupPanel*)GetWindow();
    if (dsPanel == NULL)
        return "";
    DeviceSetupSheet* sheet  = (DeviceSetupSheet*)dsPanel->GetSheet();
    wxSheetCoords  coords = sheet->GetGridCursorCell();
    LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();
    if(table)
    {
        value = table->GetString(coords);
    }
    return value;
}
/****************************************************************************************************************
                                    		DUT SETUP   S H E E T
*****************************************************************************************************************
*/
BEGIN_EVENT_TABLE(DeviceSetupSheet, UnisonSheet)
    EVT_SHEET_CELL_LEFT_UP(-1, DeviceSetupSheet::OnCellLeftUp)
    EVT_SHEET_CELL_LEFT_DOWN (-1, DeviceSetupSheet::OnCellLeftDown)
    EVT_SHEET_CELL_RIGHT_DOWN(-1, DeviceSetupSheet::OnCellRightDown)
    EVT_SHEET_LABEL_RIGHT_DOWN(-1, DeviceSetupSheet::OnRowLabelRightDown)
    EVT_SHEET_LABEL_LEFT_DOWN(-1, DeviceSetupSheet::OnRowLabelLeftDown)
    EVT_SHEET_RANGE_SELECTED(-1, DeviceSetupSheet::RangeSelected)
    EVT_SHEET_RANGE_SELECTING(-1, DeviceSetupSheet::RangeSelecting)
    EVT_SHEET_CELL_VALUE_CHANGED(-1, DeviceSetupSheet::ValueChanged)
    EVT_MENU_RANGE (IDE_DS_FIRST, IDE_DS_LAST, DeviceSetupSheet::OnCommand )
    EVT_MENU_RANGE(EXPAND_ALL_ID, COLLAPSE_ALL_ID, DeviceSetupSheet::OnCommand)
    EVT_MENU_RANGE(CUT_MENU_ID, PASTE_MENU_ID, DeviceSetupSheet::OnCommand)
    EVT_MENU_RANGE(IDE_UTEST_EXAMINE,IDE_UTEST_FIND,DeviceSetupSheet::OnCommand)
    EVT_MENU (IDE_UTEST_EXPR, DeviceSetupSheet::OnCommand)
    EVT_MENU(IDE_UTEST_HELP, DeviceSetupSheet::OnCommand)
    EVT_FIND(wxID_ANY, DeviceSetupSheet::OnFind)
    EVT_FIND_NEXT(wxID_ANY, DeviceSetupSheet::OnFind)
    EVT_FIND_CLOSE(wxID_ANY, DeviceSetupSheet::OnFind)
    EVT_TIMER(wxID_ANY, DeviceSetupSheet::OnTipTimer)
    EVT_CHAR(DeviceSetupSheet::OnKeyCellUpdate)
END_EVENT_TABLE()
IMPLEMENT_CLASS(DeviceSetupSheet, UnisonSheet)
DeviceSetupSheet::DeviceSetupSheet(wxWindow* parent, wxWindowID id, const wxPoint& pos,
                             const wxSize& size, signed int style, const wxString& name)
    : UnisonSheet(parent, id, pos, size, style, name)
    , parentWindow(NULL)
    , bSelectingRows(false)
    , isPasting(false)
    , tipper(NULL)
    // , m_tip_timer(NULL)
    , m_tip_timer(this, -2)
    , m_current_tip(wxEmptyString)
    , m_tip_delay(1000)
    , m_show_tool_tips(true)
    , enableToolTip(true)
{
    parentWindow = (DeviceSetupPanel*)parent;
    EnableGridLines(wxVERTICAL);
}
DeviceSetupSheet::~DeviceSetupSheet()
{
    killTipTimer();
}

void DeviceSetupSheet::OnUpKillTipWindow(wxKeyEvent& event)
{
    killTipTimer();
    event.Skip(false);
}

void DeviceSetupSheet::UpdateToolTipHandler(wxMouseEvent &event, bool killTimer)
{
    int x, y;
    wxPoint mousePos = event.GetPosition();
    CalcUnscrolledPosition(mousePos.x, mousePos.y, &x, &y);
    wxSheetCoords coords(XYToGridCell(x, y));
    if (killTimer)
        killTipTimer();
    else if (GetShowToolTips())
    {
        static int last_Row = -1, last_Col = -1;
        wxSize cellSize = GetCellSize(coords);
        int eventX = event.GetX();
        int eventY = event.GetY();
        ClientToScreen(&eventX, &eventY);
        wxRect cellRect(eventX, eventY, cellSize.GetHeight(), cellSize.GetWidth());
        DeviceSetupCacheTable *ltxTable = (DeviceSetupCacheTable *)GetTable();
        if (ltxTable == NULL)
            return;

        CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
        int row = coords.GetRow();
        int col = coords.GetCol();
        CacheCellWx *cell = cacheTable->GetCell(row, col);
        if (cell == NULL)
            return;
        // no tip here, stop the timer or we get stale data
        if (cell->GetSpareString1() == NULL)
        {
            killTipTimer(); 
            return;
        }
        wxString tip = cell->GetSpareString1();
        // now they move again so pop it up again.
        if (last_Row != coords.GetRow() || last_Col != coords.GetCol() || (!m_tip_timer.IsRunning() && tipper == nullptr))
        {
            killTipTimer();
            if (!tip.IsEmpty())
                startTipTimer(tip, cellRect);
        }
        last_Row = coords.GetRow();
        last_Col = coords.GetCol();
        // if the tip timer went NULL, then restart it. This happens when we've dismissed the timer for some reason
    }
}

void DeviceSetupSheet::OnTipTimer(wxTimerEvent &WXUNUSED(event))
{
    if (!enableToolTip)
        return;

    if (tipper)
    {
        tipper->SetTipWindowPtr(NULL);
        tipper->Destroy();
        tipper = NULL;
    }
    if (IsCellEditControlCreated() || IsCellEditControlShown())
        return;

    tipper = new wxTipWindow(this, m_current_tip, 100, &tipper, &m_current_rect);
    tipper->Connect(wxEVT_KEY_UP, wxKeyEventHandler(DeviceSetupSheet::OnUpKillTipWindow), NULL, this);
}
void DeviceSetupSheet::killTipTimer()
{
  if (tipper)
  {
    tipper->SetTipWindowPtr(NULL);
    tipper->Destroy();
    tipper = NULL;
  }

    m_tip_timer.Stop();
}
void DeviceSetupSheet::startTipTimer(const wxString &tip, wxRect &cellRect)
{
  m_current_tip = tip;
  m_current_rect = cellRect;
  if (!m_tip_timer.IsRunning())
    m_tip_timer.Start(m_tip_delay, wxTIMER_ONE_SHOT); // one shot
}
void DeviceSetupSheet::ProcessRowLabelMouseEvent(wxMouseEvent& event)
{
    int x, y;
    m_mousePos = event.GetPosition();
    CalcUnscrolledPosition(m_mousePos.x, m_mousePos.y, &x, &y);
    wxSheetCoords coords(YToGridRow(y), -1);
    int           row_num = coords.GetRow();
    if (event.Entering() || event.Leaving())
    {
        if (!event.Dragging() && !m_isDragging)
            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_rowLabelWin);
        return;
    }
    if (event.Dragging() && event.LeftIsDown())
    {
        if (!m_isDragging)
        {
            m_isDragging = true;
            SetCaptureWindow(m_rowLabelWin);
        }
        if (event.LeftIsDown())
        {
            bool can_scroll = true;
            switch (GetMouseCursorMode())
            {
            case WXSHEET_CURSOR_RESIZE_ROW: {
                int row_top    = GetRowTop(m_dragRowOrCol);
                int min_height = GetMinimalRowHeight(m_dragRowOrCol);
                y              = wxMax(y, row_top + min_height);
                can_scroll     = false; // y != m_dragLastPos;
                if (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZING, wxSheetCoords(m_dragRowOrCol, -1),
                                      y - row_top, &event)
                    != EVT_VETOED)
                {
                    DrawRowColResizingMarker(y);
                }
                break;
            }
            case WXSHEET_CURSOR_SELECT_ROW: {
                if (HasSelectionMode(wxSHEET_SelectNone | wxSHEET_SelectCols | wxSHEET_SelectSingle))
                    break;
                int row_num = coords.GetRow();
                // check for clearing here since we didn't if editing allowed
                bool add = event.ShiftDown() || event.ControlDown();
                if (HasSelection(false) && !add)
                    ClearSelection(true);
                bSelectingRows = true;
                break;
            }
            default:
                break;
            }
            if (can_scroll && ((m_mousePos.y < 0) || (m_mousePos.y > m_rowLabelWin->GetClientSize().GetHeight())))
            {
                if (!m_mouseTimer)
                    StartMouseTimer();
            }
            else
                StopMouseTimer();
        }
        return;
    }
    StopMouseTimer();
    SetCaptureWindow(NULL);
    m_isDragging = false;
    if (event.LeftDown())
    {
        if (IsCellEditControlShown())
            DisableCellEditControl(true);
        m_dragRowOrCol = YToEdgeOfGridRow(y);
        if (m_dragRowOrCol >= 0)
        {
            // starting to drag-resize a row
            if (CanDragRowSize() && (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZING, wxSheetCoords(m_dragRowOrCol, -1), GetRowHeight(m_dragRowOrCol), &event) != EVT_VETOED))
            {
                SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW, m_rowLabelWin);
                SetCaptureWindow(m_rowLabelWin);
            }
            else
                m_dragRowOrCol = -1; // maybe they want to select cells instead
        }
        // don't send a label click event for a hit on the edge of the row label
        // this is probably the user wanting to resize the row
        if (m_dragRowOrCol < 0) //YToEdgeOfGridRow(y) < 0 )
        {
            if (ContainsRowLabelCell(coords) && (SendEvent(wxEVT_SHEET_LABEL_LEFT_DOWN, coords, &event) == EVT_SKIPPED) && !HasSelectionMode(wxSHEET_SelectNone | wxSHEET_SelectCols | wxSHEET_SelectSingle))
            {
                bool         add = event.ShiftDown() || event.ControlDown();
                wxSheetBlock block;
                if (event.ShiftDown())
                {
                    SetSelectingAnchor(wxSheetCoords(GetGridCursorRow(), 0));
                    block = wxSheetBlock(GetSelectingAnchor(),
                                         wxSheetCoords(coords.m_row, GetNumberCols() + 1));
                }
                else
                {
                    SetSelectingAnchor(wxSheetCoords(coords.m_row, 0));
                    block = wxSheetBlock(GetSelectingAnchor(), 1, GetNumberCols() + 1);
                }
                // if you can edit the row label then don't select row until drag
                bool can_edit = CanEnableCellControl(coords);
                if (!add && HasSelection() && (SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING, block, false, false, &event) != EVT_VETOED))
                {
                    ClearSelection(true);
                }
                if (!can_edit)
                    HighlightSelectingBlock(block);
                SetMouseCursorMode(WXSHEET_CURSOR_SELECT_ROW, m_rowLabelWin);
            }
        }
    }
    else if (event.LeftDClick())
    {
        int row = YToEdgeOfGridRow(y);
        if (row < 0)
        {
            if (ContainsRowLabelCell(coords) && (SendEvent(wxEVT_SHEET_LABEL_LEFT_DCLICK, coords, &event) == EVT_SKIPPED))
            {
                if (CanEnableCellControl(coords))
                {
                    m_waitForSlowClick = false;
                    ClearSelection(true);
                    EnableCellEditControl(coords);
                    if (IsCellEditControlCreated())
                        GetSheetRefData()->m_cellEditor.StartingClick(event);
                }
            }
        }
        else
        {
            // adjust row height depending on label text
            if (CanDragRowSize())
                AutoSizeRowLabelHeight(row);
            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_colLabelWin);
            m_dragLastPos = -1;
        }
    }
    else if (event.LeftUp())
    {
        StopMouseTimer();
        SetCaptureWindow(NULL);
        if (HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW))
        {
            // Note: send event *after* doing default processing in this case
            if (DoEndDragResizeRowCol())
                SendCellSizeEvent(wxEVT_SHEET_ROW_SIZED, wxSheetCoords(m_dragRowOrCol, -1),
                                  GetRowHeight(m_dragRowOrCol), &event);
        }
        else if (HasMouseCursorMode(WXSHEET_CURSOR_SELECT_ROW))
        {
            if (!GetSelectingBlock().IsEmpty())
            {
                bool add = event.ShiftDown(); // || event.ControlDown();
                if (SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                         GetSelectingBlock(), true, add, &event)
                    != EVT_VETOED)
                {
                    SelectRows(GetSelectingBlock().GetTop(), GetSelectingBlock().GetBottom(), add, true);
                }
            }
        }
        SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_rowLabelWin);
        m_dragLastPos = -1;
        if (!m_keySelecting)
            SetSelectingAnchor(wxNullSheetCoords);
        // send after default processing, they can use own evt handler
        SendEvent(wxEVT_SHEET_LABEL_LEFT_UP, coords, &event);
    }
    else if (event.RightDown())
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);
        if (ContainsRowLabelCell(coords) && (SendEvent(wxEVT_SHEET_LABEL_RIGHT_DOWN, coords, &event) == EVT_SKIPPED))
        {
            // no default action at the moment
        }
    }
    else if (event.RightDClick())
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);
        if (ContainsRowLabelCell(coords) && (SendEvent(wxEVT_SHEET_LABEL_RIGHT_DCLICK, coords, &event) == EVT_SKIPPED))
        {
            // no default action at the moment
        }
    }
    else if (event.RightUp())
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);
        if (ContainsRowLabelCell(coords) && (SendEvent(wxEVT_SHEET_LABEL_RIGHT_UP, coords, &event) == EVT_SKIPPED))
        {
            // no default action at the moment
        }
    }
    else if (event.Moving())
    {
        m_dragRowOrCol = YToEdgeOfGridRow(y);
        if (m_dragRowOrCol >= 0)
        {
            if (HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL))
            {
                // don't capture the mouse yet
                if (CanDragRowSize() && (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZE, wxSheetCoords(m_dragRowOrCol, -1), GetRowHeight(m_dragRowOrCol), &event) != EVT_VETOED))
                {
                    SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW, m_rowLabelWin);
                }
            }
        }
        else if (!HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL))
        {
            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_rowLabelWin);
        }
    }
}
void DeviceSetupSheet::RangeSelecting(wxSheetRangeSelectEvent& evt)
{
    if (bSelectingRows)
        evt.Veto();
}
/** GetColRangeBestWidth
 *  returns the best column width for the designated rows
 *  (to_row is inclusive)
 *  we ignore the group rows, so pass back 0 if this is a
 *  group row we will replace with the default value
*/
int DeviceSetupSheet::GetColRangeBestWidth(int col, int from_row, int to_row) const
{
    DeviceSetupCacheTable* table = (DeviceSetupCacheTable*)GetTable();
    if (table == NULL)
    {
        return 0;
    } 
    wxClientDC    dc(m_gridWin);
    int           bestWidth = 0;
    const int     numRows   = GetNumberRows();
    wxSheetCoords coords(from_row, col);
    for (coords.m_row = from_row; coords.m_row <= to_row && coords.m_row < numRows; coords.m_row++)
    {
        int width = GetCellBestSize(coords, &dc).GetWidth();
        if (width > bestWidth)
            bestWidth = width;
    }
    return bestWidth;
}
/** AutoSizeColRange
 * Sizes the column based upon the best column width for
 * the designated rows.(to_row is inclusive)
 * 
 *  @returns the true if the column was resized
*/
bool DeviceSetupSheet::AutoSizeColRange(int col, int from_row, int to_row)
{
    bool uses_bestWidth = false;
    int  bestWidth      = GetColRangeBestWidth(col, from_row, to_row);
    if (bestWidth == 0)
    {
        // replace with the default value
        DeviceSetupCacheTable* table = (DeviceSetupCacheTable*)GetTable();
        if (table)
        {
            bestWidth = table->GetDefaultColWidth(col);
            if (bestWidth < 0)
            {
                bestWidth = wxSheet::GetDefaultColWidth();
            }
        }
    }
    else
    {
        // TODO remove comment code once DeviceSetup is incorporated into TestEditor. This is only kept around
        // as an example for TestEditor use for the Breakpoint gutter
        // bestWidth += ::IsIconColumn(col) ? 6 : 10; // leave some space around text
        bestWidth += 10;
    }
    bestWidth = (bestWidth > 200) ? 200 : bestWidth;
    if (GetColWidth(col) != bestWidth)
    {
        // TODO remove comment code once DeviceSetup is incorporated into TestEditor. This is only kept around
        // as an example for TestEditor use for the Breakpoint gutter
        // SetColWidth(col, bestWidth, ::IsIconColumn(col));
        SetColWidth(col, bestWidth);
    }
    return uses_bestWidth;
}
void DeviceSetupSheet::ValueChanged(wxSheetEvent& evt)
{
    wxMouseEvent event;
    event.SetEventObject(evt.GetEventObject());
    wxSheetCoords coords = evt.GetCoords();
    bool          force  = true;
    // to keep the editor behavior more consistent with the LTX spreadsheet widget,
    // we do a little fiddling with the set-up here.
    LTXSheetCacheTable* table = (LTXSheetCacheTable*)GetTable();
    if (table)
    {
        wxSheetCellAttr attr = table->GetAttr(coords, wxSHEET_AttrAny);
        if (attr != wxNullSheetCellAttr && attr.HasRenderer())
        {
            wxSheetCellRenderer         ren    = attr.GetRenderer(this, coords);
            wxSheetCellRendererRefData* renRef = (wxSheetCellRendererRefData*)ren.GetRefData();
            // the first click once and active editor we have is the toggle (wxChoice) See if
            // that is the renderer that we have.
            if (renRef && renRef->IsKindOf(CLASSINFO(LtxSheetBoolRendererRefData)))
            {
                LtxSheetBoolRendererRefData* renderer = (LtxSheetBoolRendererRefData*)renRef;
                // if it's up to the mouse click to determine if the editor is created,
                // check it here
                if (!force)
                {
                    wxRect cellRect = CellToRect(coords); //logical rectangle
                    // if the renderer's rect doesn't contain the mouse click, then get out
                    if (!renderer->HitTest(attr, cellRect, event.m_x, event.m_y))
                        return; // we handle anything that is a LtxSheetBoolRendererRefData
                }
                // I'm trying to get to what is the hotspot and if mouse clicked then
                // activate cell's editor
                if (!IsCellEditControlCreated())
                {
                    // Enable the editor
                    EnableCellEditControl(GetGridCursorCell());
                    if (IsCellEditControlCreated())
                    {
                        wxWindow* controlWindow = GetSheetRefData()->m_cellEditor.GetControl();
                        if (controlWindow && controlWindow->IsKindOf(CLASSINFO(wxCheckBox)))
                        {
                            wxCheckBox* checkbox = (wxCheckBox*)controlWindow;
                            wxRect      rect     = controlWindow->GetRect();
                            // was the click with in the toggle button or some where else in the cell?
                            if (rect.Contains(event.m_x, event.m_y))
                            {
                                bool     value    = checkbox->IsChecked();
                                wxString strValue = value ? wxT("on") : wxT("off");
                                if (SendEvent(wxEVT_SHEET_CELL_VALUE_CHANGING, coords, NULL, strValue, value ? 1 : 0) != wxSheet::EVT_VETOED)
                                {
                                    wxSheetTable* table = GetTable();
                                    if (table && table->CanSetValueAs(coords, wxSHEET_VALUE_BOOL))
                                        table->SetValueAsBool(coords, value);
                                    else
                                        table->SetValue(coords, strValue);
                                    // send the click event into the editor
                                    GetSheetRefData()->m_cellEditor.StartingClick(event);
                                }
                            }
                        }
                    }
                }
            }
        } // end LtxSheetBoolRendererRefData
    }
    return;
}
void DeviceSetupSheet::RangeSelected(wxSheetRangeSelectEvent& evt)
{
    // wxSheetRangeSelectEvent event = evt;
}
void DeviceSetupSheet::OnFind(wxFindDialogEvent& event) // find event handlers
{
    event.Skip();
    IdeFrame*            frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    TTFindReplaceDialog* dlg   = (TTFindReplaceDialog*)event.GetDialog();
    wxString strInfo   = "";
    bool     bGoodInfo = FindHelper::OnFindReplaceInSheet(event, this, strInfo);
    if (frame)
        frame->UnisonStatusText(strInfo);
    if (!bGoodInfo)
    {
        dlg->SetInfoString(strInfo);
    }
}
void DeviceSetupSheet::OnRowLabelLeftDown(wxSheetEvent& ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if (point.x == -1 && point.y == -1)
    {
        wxSize size = GetSize();
        point.x     = size.x / 2;
        point.y     = size.y / 2;
    }
    else
    {
        point = ScreenToClient(point);
    }
    if (HasSelection() && bSelectingRows == false)
    {
        ClearSelection();
    }
    bSelectingRows = true;
    int row_num = ev.GetCoords().GetRow();
    SelectRow(row_num, true, true);
    SetGridCursorCell(wxSheetCoords(row_num, 1));
    ev.Skip(true);
}
void DeviceSetupSheet::OnRowLabelRightDown(wxSheetEvent& ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if (point.x == -1 && point.y == -1)
    {
        wxSize size = GetSize();
        point.x     = size.x / 2;
        point.y     = size.y / 2;
    }
    else
    {
        point = ScreenToClient(point);
    }
    ShowLabelContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}
void DeviceSetupSheet::OnCellLeftUp(wxSheetEvent& event)
{
    DeviceSetupDocument * dsdoc = NULL;
    if(parentWindow)
    {
        DeviceSetupView *view = (DeviceSetupView*)parentWindow->GetView();
        if(view)
        {
            DeviceSetupDocument* dsdoc = (DeviceSetupDocument*) view->GetDocument();
            if (dsdoc)
            {
                auto cTable = dsdoc->GetDeviceSetupCacheTable();
                if (!HasMouseCursorMode(LTX_CURSOR_HAND) || !cTable)
                {
                    event.Skip(true);
                    return;
                }
                // toggle the expansion if a DeviceSetup
                if (event.GetCoords().GetCol() == int(DeviceSetupCTColumns::TAG))
                {
                    int visRow = event.GetCoords().GetRow();
                    if (visRow >= cTable->deviceSetupVisualInfo.size()) return;
                    auto vInfo = cTable->deviceSetupVisualInfo[visRow];
                    if (vInfo.fullTag.empty()) return;
                    auto it = cTable->tagExpansionMap.find(vInfo.fullTag);
                    if (it != cTable->tagExpansionMap.end())
                        it->second.isExpanded = !it->second.isExpanded;
                    else // not there, assume it wasn't expanded and they want it to be
                        cTable->tagExpansionMap.emplace(vInfo.fullTag, ExpandInfo(vInfo.objOwner->GetBasePointer(), true));
                    // the sheet cache attributes. since things have moved around, get
                    // rid of them.
                    ClearAttrCache();
                    cTable->Rebuild();
                    cTable->ApplyColumnWidths();
                    AdjustScrollbars();
                    Refresh();
                }
            }
        }
    }
}
void DeviceSetupSheet::OnCellLeftDown(wxSheetEvent& event)
{
    if (IsRowLabelCell(event.GetCoords()))
        return;
    bSelectingRows = false;
    bool add = event.ShiftDown() || event.ControlDown();
    if (!add)
        ClearSelection(true);
    // we aren't done, go find default handler - just wanted to clear the selection
    event.Skip(true);
}
void DeviceSetupSheet::OnCellRightDown(wxSheetEvent& ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if (point.x == -1 && point.y == -1)
    {
        wxSize size = GetSize();
        point.x     = size.x / 2;
        point.y     = size.y / 2;
    }
    else
    {
        point = ScreenToClient(point);
    }
    // kill tip timer on Mouse right down
    killTipTimer();
    ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}
void DeviceSetupSheet::ShowLabelContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
    DeviceSetupCacheTable* ltxTable = (DeviceSetupCacheTable*)GetTable();
    if (ltxTable == NULL || eventWindow == NULL)
        return;
    CacheTableWx*           cacheTable = ltxTable->GetCacheTablePtr();
    if (cacheTable == NULL || !IsRowLabelCell(coords))
        return;
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
    bool compileInProgress     = UnisonCompileInProcess();
    // set up the sheet context prior to causing the menu event
    m_context_point  = pos;    // point where the context menu was popped.
    m_context_coords = coords; // coords where the context menu was popped.
    bool bMultiRowSel = false;
    bool stoppedAtDeviceSetupBreakpoint = StoppedAtDeviceSetupBreakpoint();

    // we need to disable certain menu items if multiple rows are selected
    {
        wxSheetSelection* sel = GetSelection();
        if (sel && sel->HasSelection())
        {
            wxSheetBlock block = sel->GetBoundingBlock();
            int          ht    = block.GetHeight();
            if (ht > 1)
            {
                bMultiRowSel = true;
            }
        }
    }
    wxMenu      menu;
    wxMenuItem* item;
    menu.SetTitle(_T("Row Label Operations"));
    if (coords.GetRow() == 0)
    {
        // If column is Tag (index 1), just return since no context menus should be displayed for that
        if (coords.GetCol() == 1)
            return;

        item = menu.Append(IDE_UTEST_HELP, "Parameter Comments...");
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory);
    }
    else
    {
        item = menu.Append(EXPAND_ALL_ID, "Expand All");
        menu.Enable(item->GetId(), canAccessSharedMemory);
        item = menu.Append(COLLAPSE_ALL_ID, "Collapse All");
        menu.Enable(item->GetId(), canAccessSharedMemory);

        menu.AppendSeparator();
        item = menu.Append(IDE_DS_CUT_ROW, "Cut Row(s)");
        menu.Enable(item->GetId(), canAccessSharedMemory && !stoppedAtDeviceSetupBreakpoint);
        item = menu.Append(IDE_DS_COPY_ROW, _T("Copy Row(s)"));
        menu.Enable(item->GetId(), canAccessSharedMemory && !stoppedAtDeviceSetupBreakpoint);
        item = menu.Append(IDE_DS_PASTE_ROW, _T("Paste Row(s)"));
        menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported(wxDF_TEXT) && !stoppedAtDeviceSetupBreakpoint);
        item = menu.Append(IDE_DS_INSERT_COPIED_ROWS, _T("Insert Copied Row(s)"));
        menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported(wxDF_TEXT) && !stoppedAtDeviceSetupBreakpoint);

        menu.AppendSeparator();
        if (bMultiRowSel == false)
        {
            item = menu.Append(IDE_DS_INSERT_ROW, _T("Insert Before"));
            menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && !stoppedAtDeviceSetupBreakpoint);
            item = menu.Append(IDE_DS_APPEND_ROW, _T("Insert After"));
            menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && !stoppedAtDeviceSetupBreakpoint);
        }
        item = menu.Append(IDE_DS_DELETE_ROW, _T("Delete Row(s)"));
        menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && !stoppedAtDeviceSetupBreakpoint);
    }

    eventWindow->PopupMenu(&menu, pos.x, pos.y);
    return;
}
void DeviceSetupSheet::AddDefaultMenuItems(DeviceSetupDocument* doc, wxMenu* menu, bool bSpecialFlag, bool headerRow)
{
    wxMenuItem* item;
    bool        canAccessSharedMemory = UnisonCanAccessSharedMemory();
    bool        compileInProgress     = UnisonCompileInProcess();
    bool stoppedAtDeviceSetupBreakpoint = StoppedAtDeviceSetupBreakpoint();
    item = menu->Append(EXPAND_ALL_ID, "Expand All");
    menu->Enable(item->GetId(), canAccessSharedMemory);
    item = menu->Append(COLLAPSE_ALL_ID, "Collapse All");
    menu->Enable(item->GetId(), canAccessSharedMemory);

    menu->AppendSeparator();
    item = menu->Append(IDE_DS_INSERT_ROW, _T("Insert Row"));
    menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && !headerRow && !stoppedAtDeviceSetupBreakpoint);
    item = menu->Append(IDE_DS_APPEND_ROW, _T("Append Row"));
    menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && !headerRow && !stoppedAtDeviceSetupBreakpoint);
    item = menu->Append(IDE_DS_DELETE_SELECTED_ROWS, _T("Delete Row(s)"));
    menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && !headerRow && !stoppedAtDeviceSetupBreakpoint);

    menu->AppendSeparator();
    item = menu->Append(CUT_MENU_ID, _T("Cut"));
    menu->Enable(item->GetId(), canAccessSharedMemory && bSpecialFlag && !headerRow);
    item = menu->Append(COPY_PRIMARY_MENU_ID, _T("Copy"));
    menu->Enable(item->GetId(), canAccessSharedMemory && bSpecialFlag);
    item = menu->Append(PASTE_MENU_ID, _T("Paste"));
    menu->Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && wxTheClipboard->IsSupported(wxDF_TEXT) && !headerRow);
}
void DeviceSetupSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
    DeviceSetupCacheTable* ltxTable = (DeviceSetupCacheTable*)GetTable();
    if (ltxTable == NULL || eventWindow == NULL)
        return;
    CacheTableWx*           cacheTable = ltxTable->GetCacheTablePtr();
    if (cacheTable == NULL)
        return;
    int row = coords.GetRow();
    int col = coords.GetCol();
    CacheCellWx* cell             = cacheTable->GetCell(row, col);
    if (cell == NULL && !IsRowLabelCell(coords))
            return;
    DeviceSetupDocument* tdoc = nullptr;
    DeviceSetupPanel*    dsPanl = GetDeviceSetupPanel();
    if (dsPanl)
    {
        DeviceSetupView* view = (DeviceSetupView*)dsPanl->GetView();
        if (view == nullptr || (tdoc = (DeviceSetupDocument*)view->GetDocument()) == nullptr)
            return;
    }
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
    bool canExecGhost          = UnisonCanExecGhost(); // must be READY
    bool compileInProgress     = UnisonCompileInProcess();
    // set up the sheet context prior to causing the menu event
    m_context_point  = pos;    // point where the context menu was popped.
    m_context_coords = coords; // coords where the context menu was popped.
    bool isSelecting = AdjustRightMouseSelection(m_context_coords);
    if (coords.GetRow() == 0)
    {
        wxMenu      menu;
        wxMenuItem* item = nullptr;
        // If column is Tag (index 0), just return since no context menus should be displayed for that
        if (coords.GetCol() == 0)
            return;

        item = menu.Append(IDE_UTEST_HELP, "Parameter Comments...");
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory);
        eventWindow->PopupMenu(&menu, pos.x, pos.y);
    }
    else
    {
        if (cell->FetchCellCacheType() == WX_EXPR_CELL)
        {
            ExprCacheCellWx* exprCell = (ExprCacheCellWx*)cell;
            wxMenu           menu;
            menu.SetTitle(_T("Expression"));
            wxMenuItem* item = NULL;
            if (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)
            {
                item = menu.Append(IDE_UTEST_EXAMINE, _T("Examine..."));
                menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists() && !isSelecting);
            }
            item = menu.Append(IDE_UTEST_FIND, _T("Find..."));
            menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting);
            item = menu.Append(IDE_UTEST_EXPR, _T("Expr..."));
            menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists() && !isSelecting);

            menu.AppendSeparator();
            AddDefaultMenuItems(tdoc, &menu, exprCell->FetchCellExprExists());
            eventWindow->PopupMenu(&menu, pos.x, pos.y);
        }
        else
        {
            wxMenu      menu;
            wxMenuItem* item = NULL;
            if (col == int(DeviceSetupCTColumns::TASK))
            {
                item = menu.Append(IDE_UTEST_FIND, _T("Find..."));
                menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting);
                menu.AppendSeparator();
            }
            {
                menu.SetTitle(_T("Cell operations"));
                AddDefaultMenuItems(tdoc, &menu, strlen(cell->FetchCellDisplayStr()), row==0);
            }
            eventWindow->PopupMenu(&menu, pos.x, pos.y);
        }
    }
    m_context_point  = wxPoint(-1, -1);                               // point where the context menu was popped.
    m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}
bool DeviceSetupSheet::DeleteRows(int row, bool skipCursorLoc)
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (tryShmLock) // is the semaphore avaliable?
    {
        map<BaseSymbol*, set<int> > rowsToDel;
        stack<string> tagsToDel;
        LTXSheetCacheTable* ltxCacheTable = GetCacheTable();
        if (ltxCacheTable == NULL)
        {
            return false;
        }
        DeviceSetupCacheTable* ltxTable   = (DeviceSetupCacheTable*)GetTable();
        CacheTableWx*       cacheTable = ltxTable->GetCacheTablePtr();
        wxSheetSelection sel;
        wxSheetCoords cell;
        wxString      strCells;
        int           lastDeletedRow = -1;
        // 	contiguous block selection
        // so we have to find out the first and last rows of the block
        // and delete each row in reverse order.
        if (skipCursorLoc)
            sel = GetRowSelection(row); // skips cursor and also looks at 'row'
        else
            sel = GetEffectiveSelection();
        wxSheetSelectionIterator selIter(sel, wxSHEET_SELITER_REVERSE);
        while (selIter.GetNext(cell) != wxSHEET_SELITER_GET_END)
        {
            int row = cell.m_row;
            int col = cell.m_col;
            // get the cell and see what's in it
            CacheCellWx* cell = cacheTable->GetCell(row, col);
            if (cell == NULL)
            {
                continue;
            }
            if (row != lastDeletedRow)
            {
                if (row < ltxTable->deviceSetupVisualInfo.size())
                {
                    auto vInfo = ltxTable->deviceSetupVisualInfo[row];
                    if (!vInfo.objOwner || vInfo.objRow < 0) continue;
                    tagsToDel.push(vInfo.fullTag);
                    rowsToDel[vInfo.objOwner->GetBasePointer()].insert(vInfo.objRow);
                }
                lastDeletedRow = row;
            }
        }
        for (auto & mit : rowsToDel)
        {
            for (auto rowNumIt = mit.second.rbegin(); rowNumIt != mit.second.rend(); ++rowNumIt)
            {
                PrivacyWrapper<UNO_DeviceSetup> temp = (UNO_DeviceSetup*)mit.first;
                temp->deleteRow(*rowNumIt, true);
            }
        }
        while (!tagsToDel.empty())
        {
            ltxTable->ExchangeExpansionTag(tagsToDel.top(), NULL, "");
            tagsToDel.pop();
        }
        bSelectingRows = false;
        ClearSelection(true);
    }
    return true;
}
bool DeviceSetupSheet::CutRows(int row)
{
    bool bRet = false;
    // copy row contents
    bRet = CopyRows(row);
    // delete selected rows
    if (bRet)
        bRet = DeleteRows(row, true);
    else 
        UnisonSetStatusText("Cannot copy rows. Cancelling operation.");
    return bRet;
}
bool DeviceSetupSheet::CopyRows(int row)
{
    LTXSheetCacheTable* ltxTable = GetCacheTable();
    if (ltxTable == NULL)
    {
        return false;
    }
    wxPairArrayIntPairArraySheetString& copiedData = GetSheetRefData()->m_copiedData.GetData();
    copiedData.Clear();
    bool copy_success = true;
    ltxTable->BeginCopy(); // make sure you don't return from here unless we EndCopy
    wxSheetSelection sel = GetRowSelection(row);
    wxSheetSelectionIterator selIter(sel);
    wxSheetCoords            cell;
    wxString                 strCells;
    while (selIter.GetNext(cell) != wxSHEET_SELITER_GET_END)
    {
        copiedData.GetOrCreateValue(cell.m_row).Add(cell.m_col, GetCellValue(cell));
    }
    copy_success = DoCopyInternalSelectionToClipboard();
    ltxTable->EndCopy();
    return copy_success;
}
void DeviceSetupSheet::PasteCells(bool ignoreEmptyCells)
{
    isPasting = true;
    UnisonSheet::PasteCells();
    isPasting = false;
}
wxSheetSelection DeviceSetupSheet::GetRowSelection(int row)
{
    wxSheetSelection sel;
    if (GetSelection())
        sel = *GetSelection();
    if (!GetSelectingBlock().IsEmpty())
    {                 
        sel.SelectBlock(GetSelectingBlock());
    }
    else if (row > 0)// use the row
    {
        sel.SelectBlock(wxSheetBlock(row, 0, 1, GetNumberCols()));
    }
    // bound out header row, the add row, and the debug/tag columns
    sel.SetBoundingBlock(wxSheetBlock(1, int(DeviceSetupCTColumns::TASK), GetNumberRows()-2, GetNumberCols()));
    return sel;
}
bool DeviceSetupSheet::InsertCopiedCells(int row)
{
    // because we don't want to recreate the whole cache table after
    // inserting rows to set the values before the final redraw from the BaseSymbol update
    // so let's ignore the CacheCells for now
    class DontCheckCacheCells
    {
    public:
        DontCheckCacheCells(DeviceSetupCacheTable* t): table(t) {if (table) table->skipCacheOnSetValue = true; }
        ~DontCheckCacheCells() { if (table) table->skipCacheOnSetValue = false; }
    private:
        DeviceSetupCacheTable* table;
    };
    bool changed = false;
    DeviceSetupCacheTable* ltxTable = (DeviceSetupCacheTable*)GetTable();
    if (ltxTable == NULL)
        return changed;
    LTXSheetCacheTable* ltxCacheTable = GetCacheTable();
    if (ltxCacheTable == NULL)
        return changed;
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    DontCheckCacheCells dontDoIt(ltxTable);
    // make sure data on the clipboard is text data
    if (wxTheClipboard->Open() && tryShmLock)
    {
        isPasting = true;
        wxSheetSelection sel;
        if (GetSelection())
            sel = *GetSelection();
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            // send command to paste data into cell, use the command processor for undo capability
            LTXTextDataObject clipData;
            if (wxTheClipboard->GetData(clipData))
            {
                int               nRows = 0, nCols = 0;
                wxArrayString     cellValues;
                wxString          clipString = clipData.GetText();
                wxStringTokenizer clipRowTokenizer(clipString, _T("\n"), wxTOKEN_RET_EMPTY_ALL);
                while (clipRowTokenizer.HasMoreTokens())
                {
                    nCols = 0;
                    wxStringTokenizer clipCellTokenizer(clipRowTokenizer.GetNextToken(), _T("\t"), wxTOKEN_RET_EMPTY_ALL);
                    while (clipCellTokenizer.HasMoreTokens())
                    {
                        cellValues.Add(clipCellTokenizer.GetNextToken());
                        ++nCols;
                    }
                    if (nCols > 0)
                    {
                        ++nRows;
                    }
                }
                PrivacyWrapper<UNO_DeviceSetup> tobj;
                int objRow;
                if (row >= ltxTable->deviceSetupVisualInfo.size())
                {
                    // same as appending a row to the end
                    tobj = ltxTable->GetObject();
                    objRow = -1;
                }
                else
                {
                    tobj = ltxTable->deviceSetupVisualInfo[row].objOwner;
                    objRow = ltxTable->deviceSetupVisualInfo[row].objRow;
                }
                if (tobj && nRows > 0)
                {
                    changed = true;
                    for (int i = 0; i < nRows; ++i)
                    {
                        tobj->insertRow(objRow, "", true);
                    }
                }
                // have to rebuild this data or else issues with SetValue...
                if (changed)
                {
                    ltxTable->deviceSetupVisualInfo.clear();
                    ltxTable->deviceSetupVisualInfo.emplace_back(ltxTable->GetObject(), -1, 0, ""); // header row
                    ltxTable->BuildDeviceSetupVisualInfo(ltxTable->GetObject(), "", true, 0);
                }
                wxSheetSelection sel;
                // start with TASK, that's all we Insert rows from
                wxSheetBlock     block = wxSheetBlock(row, int(DeviceSetupCTColumns::TASK), nRows, nCols);
                sel.SelectBlock(block);
                if (tobj != NULL)
                {
                    ltxCacheTable->SetValue(block, cellValues);
                }
            }
        }
        wxTheClipboard->Close();
        isPasting = false;
    }
    return (changed);
}
void DeviceSetupSheet::PasteRow(int row)
{
    LTXSheetCacheTable* ltxTable = GetCacheTable();
    if (ltxTable == NULL)
    {
        return;
    }
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    // make sure data on the clipboard is text data
    if (wxTheClipboard->Open() && tryShmLock)
    {
        isPasting = true;
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            // send command to paste data into cell, use the command processor for undo capability
            LTXTextDataObject clipData;
            if (wxTheClipboard->GetData(clipData))
            {
                int               nRows = 0, nCols = 0;
                wxArrayString     cellValues;
                wxString          clipString = clipData.GetText();
                wxStringTokenizer clipRowTokenizer(clipString, _T("\n"), wxTOKEN_RET_EMPTY_ALL);
                while (clipRowTokenizer.HasMoreTokens())
                {
                    nCols = 0;
                    wxStringTokenizer clipCellTokenizer(clipRowTokenizer.GetNextToken(), _T("\t"), wxTOKEN_RET_EMPTY_ALL);
                    while (clipCellTokenizer.HasMoreTokens())
                    {
                        cellValues.Add(clipCellTokenizer.GetNextToken());
                        nCols++;
                    }
                    nRows++;
                }
                wxSheetSelection sel = GetRowSelection(row);
                wxSheetBlock     grp = sel.GetBlock(0);
                int              n   = sel.GetCount();
                if (sel.GetCount() == 1 && nRows == grp.GetHeight()) //&& nCols == grp.GetWidth())
                {
                    ltxTable->SetValue(grp, cellValues);
                }
                else
                {
                    UnisonSetStatusText(wxString::Format("Selected region of %d rows and %d cols did not match clipboard data with %d rows and %d cols",
                                                         grp.GetHeight(), grp.GetWidth(), nRows, nCols));
                }
            }
        }
        else
            UnisonSetStatusText(wxString::Format("There is no text on the clipboard to paste."));
        wxTheClipboard->Close();
        isPasting = false;
    }
}
void DeviceSetupSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
    if (!HasMouseCursorMode(LTX_CURSOR_HAND))
    {
        event.Skip(true);
        return;
    }
    DeviceSetupCacheTable* ltxTable = (DeviceSetupCacheTable*)GetTable();
    if (ltxTable == NULL)
    {
        return;
    }
    // get the cell and see what's in it
    CacheTableWx*   cacheTable = ltxTable->GetCacheTablePtr();
    int cache_row = 0, cache_col = 0;
    int row = event.GetCoords().GetRow();
    int col = event.GetCoords().GetCol();
    // get the cell and see what's in it
    CacheCellWx* cell = cacheTable->GetCell(row, col);
    if (cell == NULL)
    {
        return;
    }
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (!UnisonCanAccessSharedMemory())
    {
        if (frame)
            frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
        wxLogMessage(wxT("Cannot access object while system is busy."));
        return;
    }
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    // why is the semaphore handling so complex in this function? b/c we must not
    // keep the semaphore while we have a dialog up!
    if (tryShmLock) // is the semaphore avaliable?
    {
        // if boolean expression then check the string and toggle if no user setting
        ExprCacheCellWx* exprCell = (ExprCacheCellWx*)cell;
        if (cell->FetchCellCacheType() == WX_EXPR_CELL
            && exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
        {
            Expr* ee = ltxTable->GetObjExprCell(row, col);
            if (!ee) return;
            if (UnisonCompileInProcess())
            {
                UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
                return;
            }
            // now, figure out what's in the cell to look at
            const char* cell_expr  = cell->FetchCellString(ev_ShowExpr);
            const char* cell_value = cell->FetchCellString(ev_ShowValue);
            const char* expr_str = (cell_expr && *cell_expr) ? cell_expr : cell_value;
            if (expr_str)
            {
                // if there is an existing expression
                if (ee)
                {
                    //  if the expression is an output expression
                    if (ee->IsStatusFlagSet(OUTPUT_EXPR))
                    {
                        if (frame)
                            frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that defined as output expression."));
                    }
                    else
                    {
                        if ((strcmp(expr_str, "") == 0) || (strcasecmp(expr_str, "FALSE") == 0))
                        { // if empty or false then set it to true
                            ltxTable->SetValue(event.GetCoords(), "TRUE");
                        }
                        else if (strcasecmp(expr_str, "TRUE") == 0)
                        { // if currently True then set to False
                            ltxTable->SetValue(event.GetCoords(), "FALSE");
                        }
                        else
                        {
                            if (frame)
                                frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that have user changes."));
                        }
                    }
                }
                else
                {
                    // no expression defined yet, default it to TRUE
                    ltxTable->SetValue(event.GetCoords(), "TRUE");
                }
            }
            else
            {
                if (frame)
                    frame->UnisonStatusText(wxT("Cannot toggle empty boolean expressions."));
            }
        }
        // did not copy cell->FetchCellCacheType() == WX_META_CELL  condition
        else if (cell->FetchCellCacheType() == WX_EXPR_CELL
                 && exprCell->FetchCellExprFund() == EXPR_ENUM)
        {
            wxArrayString EnumItems;
            int           enum_index = -1;
            int           seed       = 0;
            wxString      seedString = exprCell->FetchCellDisplayStr();
            if (UnisonCompileInProcess())
            {
                UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
                return;
            }
            Expr* ee = ltxTable->GetObjExprCell(row, col);
            int num_enums = 0;
            if (ee)
            {
                const ExprType& etype = ee->GetExprType();
                enum_index    = etype.GetEnumIndex();
            }
            else
            {
                enum_index = exprCell->FetchEnumIndex();
            }
            // if this is an enum, show the single selection finder
            num_enums     = ev_EnumNumberOfElements(enum_index);
            if (num_enums < 1)
            {
                return;
            }
            for (int ii = 0; ii < num_enums; ii++)
            {
                const char* str = ev_EnumGetFullElement(enum_index, ii);
                if (str && *str)
                {
                    EnumItems.Add(str);
                    if (!seedString.IsEmpty() && seedString.IsSameAs(str))
                    {
                        seed = ii;
                    }
                }
            }
            wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Argument Enumeration"), EnumItems);
            dlog.SetSelection(seed);
            int answer = wxID_CANCEL;
            {
                SharedMemory::reverse_lock reverseShmLock;
                answer = dlog.ShowModal();
            }
            if (answer == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                wxString           usersChoice = dlog.GetStringSelection();
                ltxTable->SetValue(wxSheetCoords(row, col), usersChoice);
            }
        }
        else if (cell->FetchCellCacheType() == WX_EXPR_CELL
                 && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF))
        {
            Expr* ee = ltxTable->GetObjExprCell(row, col);
            if (ee)
            {
                BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
                BaseSymbol* what = bs.dref();
                ExamineObject(what, NULL);
            }
        }
        else
        {
            Examine();
        }
    }
}
void DeviceSetupSheet::OnCommand(wxCommandEvent& event)
{
    wxString   objname;
    signed int item = -1;
    DeviceSetupCacheTable* ltxTable = (DeviceSetupCacheTable*)GetTable();
    if (ltxTable == NULL)
        return;
    PrivacyWrapper<UNO_DeviceSetup> tobj       = ltxTable->GetObject();
    CacheTableWx*                cacheTable = ltxTable->GetCacheTablePtr();
    if (cacheTable == NULL || tobj == NULL)
        return;
    // which group of events does this event belong to?
    bool editMenuEvent  = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID);
    if (m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
    {
        m_context_coords = GetGridCursorCell();
    }
    DeviceSetupPanel*     dsPanl      = GetDeviceSetupPanel();
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (!editMenuEvent)
    {
        ewDocManager*     docmanager = NULL;
        DeviceSetupDocument* tdoc       = NULL;
        if (dsPanl)
        {
            DeviceSetupView* view = (DeviceSetupView*)dsPanl->GetView();
            if (view && view->GetDocument())
            {
                tdoc       = (DeviceSetupDocument*)view->GetDocument();
                docmanager = tdoc->GetDocumentManager();
                if (docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
                {
                    wxLogMessage(wxT("DeviceSetupSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                                 m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
                }
            }
        }
        if (!UnisonCanAccessSharedMemory())
            return;

        int row    = m_context_coords.GetRow();
        int col    = m_context_coords.GetCol();
        CacheCellWx* cell = cacheTable->GetCell(row, col);
        if (cell == NULL && !IsRowLabelCell(m_context_coords))
            return;
        int      id      = event.GetId();
        switch (id)
        {
        case EXPAND_ALL_ID:
        case COLLAPSE_ALL_ID:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                ltxTable->SeedExpansionMap(ltxTable->GetObject(), "");
                for (auto it = ltxTable->tagExpansionMap.begin(); it != ltxTable->tagExpansionMap.end(); ++it)
                {
                    it->second.isExpanded = id==EXPAND_ALL_ID;
                }
                ltxTable->Rebuild();
                Refresh();
            }
            break;
        case IDE_DS_CUT_ROW:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                if (CutRows(row)) // don't rebuild if we failed
                {
                    ltxTable->Rebuild();
                    Update();
                }
            }
            break;
        case IDE_DS_COPY_ROW:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                CopyRows(row);
            }
            break;
        case IDE_DS_PASTE_ROW:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                PasteRow(row);
                ltxTable->Rebuild();
                Update();
            }
            break;
        case IDE_DS_INSERT_COPIED_ROWS:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                // Begin Insert (hold display update)
                // Create New rows based on # to copy
                // Copy Cell info from SheetSelection to newly created rows.
                InsertCopiedCells(row); // Rebuild inside if it added rows
                Update();
            }
            break;
        case IDE_UTEST_HELP:
            if (cell->GetSpareString2() != nullptr && row == 0)
            {
                wxString name = cell->FetchCellDisplayStr();
                wxString caption = wxString::Format(wxT("DeviceSetup Arg: %s"), name.c_str());
                wxString value = cell->GetSpareString2();

                // create a dialog with an html window and an OK button
                wxDialog dlog(this, wxID_ANY, caption, wxDefaultPosition, wxSize(400, 300),
                            wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);
                wxBoxSizer *dlogSizer = new wxBoxSizer(wxVERTICAL);
                wxHtmlWindow htmlWin(&dlog); // html display widget
                dlogSizer->Add(&htmlWin, wxSizerFlags().Expand().Border().Proportion(1));
                wxStaticLine line(&dlog);
                dlogSizer->Add(&line, wxSizerFlags().Expand().Border());
                wxButton okButton(&dlog, wxID_OK);
                dlogSizer->Add(&okButton, wxSizerFlags().Center().Border().Proportion(0));
                htmlWin.SetPage(value); // put our HTML code into the widget
                dlog.SetSizer(dlogSizer);
                {
                    SharedMemory::reverse_lock reverseShmLock;
                    dlog.ShowModal();
                }
            }
        break;
        case IDE_UTEST_EXPR:
            if (tryShmLock) // is the semaphore avaliable?
            {
                Expr* ee = ltxTable->GetObjExprCell(row, col);
                if (ee)
                {
                    ExamineExpr(ee);
                }
            }
            break;
        case IDE_DS_INSERT_ROW:
        case IDE_DS_APPEND_ROW:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                // Insert a new task row
                if (row >= ltxTable->deviceSetupVisualInfo.size())
                {
                    // same as appending a row to the end
                    tobj->insertRow(-1, "", true);
                }
                else
                {
                    int offset = (id == IDE_DS_APPEND_ROW) ? 1 : 0;
                    auto vInfo = ltxTable->deviceSetupVisualInfo[row];
                    if (!vInfo.objOwner || vInfo.objRow < 0) return;
                    vInfo.objOwner->insertRow(vInfo.objRow + offset, "", true);
                }
                ltxTable->Rebuild();
                Refresh();
            }
            break;
        case IDE_DS_DELETE_ROW:
        case IDE_DS_DELETE_SELECTED_ROWS:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
            {
                wxString message = wxT("Ok to delete Device Setup row? It cannot be redone.");
                if (id == IDE_DS_DELETE_ROW)
                    message = wxT("Ok to delete Device Setup rows? It cannot be redone.");
                if (wxMessageBox(message, _T("Confirm"), wxOK | wxCANCEL) == wxOK)
                {
                    DeleteRows(row, id == IDE_DS_DELETE_ROW);
                    ltxTable->Rebuild();
                    Refresh();
                }
            }
            break;
        case IDE_UTEST_EXAMINE:
            if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
                Examine();
            break;
        case IDE_UTEST_FIND: 
        {
            bool isAutoFinderChecked = false;
            bool doRebuild = false;
            int wasTaskSet = wxID_CANCEL;;
            if (col == int(DeviceSetupCTColumns::TASK))
            {
                wxArrayString TaskItems;
                for (auto & taskName : DeviceSetupLookup::getTaskNames())
                    TaskItems.Add(taskName);
                wxString seedString = cell->FetchCellDisplayStr();
                int seed = 0;
                if (!seedString.IsEmpty())
                {
                    int foundIdx = TaskItems.Index(seedString);
                    if (foundIdx != wxNOT_FOUND)
                        seed = foundIdx;
                }
                wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Task List"), TaskItems);
                dlog.SetSelection(seed);

                // create checkbox button and set value from IdeFrame
                wxBoxSizer *boxSizer = (wxBoxSizer *)dlog.CreateTextSizer("");
                wxCheckBox* checkboxButton = new wxCheckBox(&dlog, wxID_ANY, wxT("Auto Finder"));
                boxSizer->Add(checkboxButton);
                boxSizer->SetOrientation(wxHORIZONTAL);
                boxSizer->SetDimension(15, 290, 50, 20);
                IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
                if (frame)
                    checkboxButton->SetValue(frame->GetDeviceSetupAutoFinder());

                {
                    SharedMemory::reverse_lock reverseShmLock;
                    wasTaskSet = dlog.ShowModal();
                }
                if (wasTaskSet == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
                {
                    wxString           usersChoice = dlog.GetStringSelection();
                    ltxTable->SetValue(m_context_coords, usersChoice);
                    doRebuild = true;
                }
                if (checkboxButton)
                    isAutoFinderChecked = checkboxButton->GetValue();
                if (frame)
                    frame->SetDeviceSetupAutoFinder(isAutoFinderChecked);
            }
            else if (col == int(DeviceSetupCTColumns::PINS))
            {
                Expr* ee = nullptr;
                if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
                {
                    auto vInfo = ltxTable->deviceSetupVisualInfo[row];
                    if (!vInfo.objOwner || vInfo.objRow < 0) 
                    {
                        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
                        if (frame)
                            frame->UnisonStatusText(string("Could not generate the Pins finder."));
                        return;
                    }
                    ee = vInfo.objOwner->getCellExpr(vInfo.objRow, ::ColToField(col));
                }
                wxString pin_expr_string;
                int answer = wxID_CANCEL;
                {
                    SharedMemory::reverse_lock reverseShmLock;
                    answer = ewPinFinder(this, ee, pin_expr_string);
                }
                // create the dialog from UnisonPinFinder subclass
                if (answer == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
                {
                    ltxTable->SetValue(m_context_coords, pin_expr_string);
                    doRebuild = true;
                }
            }

            if (col == int(DeviceSetupCTColumns::VALUE) || (isAutoFinderChecked && !StoppedAtDeviceSetupBreakpoint() && wasTaskSet == wxID_OK))
            {
                string taskName = ltxTable->GetString(wxSheetCoords(row, int(DeviceSetupCTColumns::TASK))).c_str();

                // If finder is coming from the Task Finder, update the col and coordinates appropriately
                if (isAutoFinderChecked && wasTaskSet == wxID_OK)
                {
                    m_context_point = wxPoint(-1, -1);
                    col = int(DeviceSetupCTColumns::VALUE);
                    m_context_coords = wxSheetCoords(row, col);
                }

                DeviceSetupLookup::TaskInfo taskInfo = ::GetTaskInfo(taskName);
                switch (taskInfo.finder)
                {
                case DeviceSetupLookup::FinderType::NO_FINDER:
                    {
                        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
                        if (frame)
                            frame->UnisonStatusText(string("No Finder available for Task ") + taskName);
                    }
                    break;
                case DeviceSetupLookup::FinderType::DEVICE_SETUP:
                    {
                        wxArrayString arrytypes;
                        wxString      seed = wxEmptyString;
                        if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
                        {
                            wxString eTypeName = ewObjectTypeName(EV_DEVICE_SETUP);
                            arrytypes.Add(eTypeName);
                            // scope the sem lock
                            {
                                // get the current value so we can seed the dialog.
                                Expr* ee = ltxTable->GetObjExprCell(row, col);
                                if (ee)
                                {
                                    BaseSymbolPtr     bs   = ee->GetObjectRefValue(getSiteNumber());
                                    const BaseSymbol* what = bs.dref();
                                    if (what)
                                        seed = what->GetName();
                                }
                            } // done with sem lock
                        }
                        wxArrayString objectList;
                        // invoke the object finder in single selection and non creation modes
                        int numReturn = 0;
                        {
                            SharedMemory::reverse_lock reverseShmLock;
                            numReturn = ewFindObjectName2(this, arrytypes, objectList, seed, true, false);
                        }
                        if (numReturn > 0 && UnisonCanAccessSharedMemory() && tryShmLock)
                        {
                            wxString           objectName = objectList[0];
                            ltxTable->SetValue(m_context_coords, objectName);
                            doRebuild = true;
                        }                        
                    }
                    break;
                case DeviceSetupLookup::FinderType::FUNCTION_CALL:
                    {
                        Expr* ee = ltxTable->GetObjExprCell(row, col);
                        if (!UnisonCanAccessSharedMemory() || !tryShmLock)
                            return;
                        BaseSymbolPtr bs;
                        const BaseSymbol *what = nullptr;
                        wxString seed = wxEmptyString;
                        if (ee)
                        {
                            bs = ee->GetObjectRefValue(getSiteNumber());
                            what = bs.dref();
                            if (what)
                                seed = what->GetName();
                        }
                        wxArrayString objectList;
                        wxArrayString arrTypes;
                        arrTypes.Add("FunctionCall");
                        int num_obj = 0;
                        {
                            SharedMemory::reverse_lock reverseShmLock;
                            num_obj = ewFindObjectName2(this, arrTypes, objectList, seed, true, false);
                        }
                        if (num_obj > 0 && UnisonCanAccessSharedMemory() && tryShmLock)
                        {
                            wxString objectName = objectList[0];
                            wxArrayInt         inttypes;
                            ltxTable->SetValue(m_context_coords, objectName);
                            doRebuild = true;
                        }
                    }
                    break;
                case DeviceSetupLookup::FinderType::SPEC:
                    {
                        Expr*    ee = NULL;
                        ExprType expr_type;
                        if (!UnisonCanAccessSharedMemory() || !tryShmLock) // is the semaphore avaliable?
                            return;

                        wxString expr_str;
                        wxString value_str;
                        ev_ShmDebugInfo deflt;
                        ExprTypeArray units(deflt);
                        // scope this
                        {
                            Expr* ee = ltxTable->GetObjExprCell(row, col);
                            expr_type = ee ? ee->GetExprType() : ExprType(EXPR_REAL);
                            expr_str  = (ee) ? ee->DisplayCell(ev_ShowExpr) : "";
                            value_str = (ee) ? ee->DisplayCell(ev_ShowValue) : "";
                            units.PreSize(0);
                            units[0] = new (deflt) ExprType(EXPR_REAL);
                            units[0]->SetUnits(taskInfo.exprType.c_str());
                        }
                        wxString paramValueStr;
                        // Create dialog from UnisonSpecFinder class - to select a spec parameter
                        int answer = wxID_CANCEL;
                        {
                            SharedMemory::reverse_lock reverseShmLock;
                            answer = ewSpecFinder(this, expr_str, value_str, &units, expr_type, paramValueStr);
                        }
                        if ((answer == wxID_OK) || (answer == wxID_APPLY) && UnisonCanAccessSharedMemory() && tryShmLock)
                        {
                            ltxTable->SetValue(m_context_coords, paramValueStr);
                            doRebuild = true;
                        }
                        units.Zap();    
                    }
                    break;
                case DeviceSetupLookup::FinderType::ENUM:
                    {
                        int           seed       = 0;
                        int           enum_index = -1;
                        wxArrayString EnumItems;
                        if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
                        {
                            ExprType etype;
                            etype.SetType(taskInfo.exprType.c_str());
                            // if this is an enum, show the single selection finder
                            enum_index    = etype.GetEnumIndex();
                            int num_enums = ev_EnumNumberOfElements(enum_index);
                            if (num_enums < 1)
                            {
                                return;
                            }
                            wxString      seedString = cell->FetchCellDisplayStr();
                            for (int ii = 0; ii < num_enums; ii++)
                            {
                                const char* str = ev_EnumGetFullElement(enum_index, ii);
                                if (str && *str)
                                {
                                    EnumItems.Add(str);
                                    if (!seedString.IsEmpty() && seedString.IsSameAs(str))
                                    {
                                        seed = ii;
                                    }
                                }
                            }
                        }
                        wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Argument Enumeration"), EnumItems);
                        dlog.SetSelection(seed);
                        int answer = wxID_CANCEL;
                        {
                            SharedMemory::reverse_lock reverseShmLock;
                            answer = dlog.ShowModal();
                        }
                        if (answer == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
                        {
                            wxString           usersChoice = dlog.GetStringSelection();
                            ltxTable->SetValue(m_context_coords, usersChoice);
                            doRebuild = true;
                        }                        
                    }
                    break;
                case DeviceSetupLookup::FinderType::PATTERN:
                    {
                        DeviceSetupFinderContext* finderContext = nullptr;
                        ExprFinderMetaData metaData(ExprFinderMetaData::FinderType::PATTERN);
                        // SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

                        if(UnisonCanAccessSharedMemory() && tryShmLock)
                        {
                            EVO_Test* tobj = NULL;
                            DeviceSetupDocument * dsdoc = NULL;
                            DeviceSetupView *view = NULL;
                            DeviceSetupPanel * dswin = GetDeviceSetupPanel();
                            if(dswin)
                            {
                                view = (DeviceSetupView*)dswin->GetView();
                                if(view)
                                {
                                    dsdoc = (DeviceSetupDocument*)view->GetDocument();
                                    if(dsdoc)
                                    {
                                        ewContext * econ = dsdoc->GetContext();
                                        if(econ && econ->GetBaseSymbolType() == EV_TESTGROUP)
                                        {
                                            UNO_TestGroup* tgroup = (UNO_TestGroup*)econ->GetBaseSymbol();
                                            if(tgroup)
                                                tobj = tgroup->GetTestGroupExecObj();
                                        }
                                    }
                                }
                            }
                            // create the interface to the finder context
                            auto vInfo = ltxTable->deviceSetupVisualInfo[row];
                            if (!vInfo.objOwner || vInfo.objRow < 0) 
                            {
                                IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
                                if (frame)
                                    frame->UnisonStatusText(string("Could not generate the Pattern finder."));
                                return;
                            }
                            finderContext = new DeviceSetupFinderContext(vInfo.objOwner, vInfo.objRow, ::ColToField(col), tobj);
                            finderContext->SetMetaData(&metaData);
                        }
                        // let go of the semaphore here
                        // if the above failed, we don't do any of this
                        if(finderContext && finderContext->IsValid())
                        {
                            GeneratedFinder dlog(this, wxID_ANY, finderContext); //internally gets the semaphore and releases before returning
                            if(dlog.IsValid()) // will not be valid if ShowsRequiresTestObject returned true
                            {
                                int answer = wxID_CANCEL;
                                {
                                    SharedMemory::reverse_lock reverseShmLock;          
                                    answer = dlog.ShowModal();
                                }
                                if (answer == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
                                {
                                    wxString finderSelection = dlog.ConvertForInput();
                                    ltxTable->SetValue(m_context_coords, finderSelection);
                                    doRebuild = true;
                                }
                            }
                        }
                        if (finderContext)
                            delete finderContext;
                    } // end PATTERN find
                    break;
                } // end switch finder type
            } // else if Value column
            if (doRebuild)
            {
                ltxTable->Rebuild();
                Refresh();
            }
            break;
        } // case IDE_UTEST_FIND block scope
        } // end switch id
    } // end !edit menu
    else if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        int num_rows_before = GetNumberRows();
        switch (event.GetId())
        {
        case CUT_MENU_ID:
            CutCells();
            break;
        case COPY_PRIMARY_MENU_ID:
            CopyCells();
            break;
        case PASTE_MENU_ID:
            PasteCells();
            break;
        }
    }
}
void DeviceSetupSheet::Examine()
{
    DeviceSetupPanel* dswin      = GetDeviceSetupPanel();
    DeviceSetupView*  view      = (DeviceSetupView*)dswin->GetView();
    DeviceSetupDocument* tdoc       = (DeviceSetupDocument*)view->GetDocument();
    ewDocManager*     docManager = tdoc->GetDocumentManager();
    DeviceSetupCacheTable* ltxTable = (DeviceSetupCacheTable*)GetTable();
    if (ltxTable == NULL)
        return;
    m_context_coords = GetGridCursorCell();
    PrivacyWrapper<UNO_DeviceSetup> tobj = ltxTable->GetObject();
    CacheTableWx*           cacheTable = ltxTable->GetCacheTablePtr();
    if (cacheTable == NULL || tobj == NULL)
        return;
    int row    = m_context_coords.GetRow();
    int col    = m_context_coords.GetCol();
    CacheCellWx* cell = cacheTable->GetCell(row, col);
    if (IsRowLabelCell(m_context_coords))
        return;
    if (cell == NULL)
        return;
    const char*      name     = cell->FetchCellString(ev_ShowValue);
    ExprCacheCellWx* exprCell = (ExprCacheCellWx*)cell; // may not be valid so check it first
    if (name == NULL)
        return;
    const BaseSymbol*  what      = NULL;
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
    {
        if (cell->FetchCellCacheType() == WX_EXPR_CELL && UnisonCanAccessSharedMemory() && tryShmLock)
        {
            if (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)
            {
                // need to get the object's name from the expresion, then get the object
                Expr* ee = ltxTable->GetObjExprCell(row, col);
                if (ee)
                {
                    BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
                    BaseSymbol* what = bs.dref();
                    ExamineObject(what, NULL);
                }
            }
            else if (exprCell->FetchCellExprFund() == EXPR_PIN)
            {
                Loadboard *lb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
                ExamineObject(lb, NULL);
            }
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////
// DeviceSetupCacheTable
// ///////////////////////////////////////////////////////////////////////////////////////
DeviceSetupCacheTable::DeviceSetupCacheTable(DeviceSetupDocument* doc, IdeConfigAccess* access)
    : LTXSheetCacheTable()
    , dsObj(NULL)
    , _ds_document(doc)
    , m_formula_string(wxEmptyString)
    , skipCacheOnSetValue(false)
{
    SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
    DSCacheTable *cacheTable = new DSCacheTable();
    SetCacheTablePtr (cacheTable);
    SetConfigAccess(access);
    // make this so it is always wide enough and initialize all elements to -1 so
    // we know that the column width has not been calculated
    for (int col = 0; col < GetNumberCols(); ++col)
    {
        SetUserColumnWidth(col, -1);
        if (::ColToField(col) == UNO_DeviceSetupRowField::Tag)
            AddDefaultColumnWidth(150);
        else
            AddDefaultColumnWidth(100);
    }
    m_default_cell             = makeDefaultCell();
}
DeviceSetupCacheTable::~DeviceSetupCacheTable()
{
    freeDefaultCell();
}
void DeviceSetupCacheTable::AddDefaultColumnWidth(int width)
{
    // this will need to be redone when we start having disappearing columns
    // but, for now we'll just hard code this in since I have no way to test
    // disappearing columns.
    // assumes the array is filled in order
    _defaultWidths.Add(width);
}
int DeviceSetupCacheTable::GetDefaultColWidth(int col)
{
    if (col >= 0 && col < _defaultWidths.GetCount())
    {
        return _defaultWidths[col];
    }
    return -1;
}
// // find the best column width for the columns currently visible on screen.
void DeviceSetupCacheTable::ApplyColumnWidths()
{
    int                     num_cols = GetNumberCols();
    DeviceSetupSheet*          sheet    = (DeviceSetupSheet*)(GetView());
    if (sheet)
    {
        wxSheetBlock visible_block = sheet->GetVisibleGridCellsBlock(false);
        sheet->BeginBatch();
        wxArrayInt& colWidths = GetUserColumnWidths();
        for (int col = 0; col < GetNumberCols(); ++col)
        {
            // now figure out what to do about it.
            if (colWidths[col] > 0)
                sheet->SetColWidth(col, colWidths[col]);
            else
            {
                sheet->AutoSizeColRange(col, visible_block.GetTop(), visible_block.GetBottom());
                // makes things not jump around so much. Has side effect of causing things not to be recalulated
                SetUserColumnWidth(col, sheet->GetColWidth(col));
            }
        }
        sheet->EndBatch();
    }
}
void DeviceSetupCacheTable::SetObject(PrivacyWrapper<UNO_DeviceSetup> inDS)
{
    dsObj = inDS;
    if (dsObj)
    {
        tagExpansionMap.clear();
        SeedExpansionMap(dsObj, "");
    }
    Rebuild();
    ApplyColumnWidths();
}
void DeviceSetupCacheTable::Rebuild(bool redrawTable)
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (!UnisonCanAccessSharedMemory() || !tryShmLock) // is the semaphore avaliable?
    {
        return;
    }
    FlushCache();
    // keep this upt to date with any possible configuration changes
    freeDefaultCell();
    m_default_cell             = makeDefaultCell();
    makeAll();
}
void DeviceSetupCacheTable::FlushCache()
{
    CacheTableWx * cacheTable = GetCacheTablePtr();
    if(cacheTable)
    {
        cacheTable->Zap();
    }
}
int DeviceSetupCacheTable::GetNumberRows()
{
    return deviceSetupVisualInfo.size()+1; // 1 for add row
}
void DeviceSetupCacheTable::SetValue(const wxSheetCoords& coords, const wxString& mystr)
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    bool stoppedAtDeviceSetupBreakpoint = StoppedAtDeviceSetupBreakpoint();
    wxString errorMessage = wxT("");
    if (UnisonCompileInProcess() || (!tryShmLock))
        errorMessage = wxT("Cannot change values in the test object while the system is busy.");
    else if (stoppedAtDeviceSetupBreakpoint)
        errorMessage = wxT("Cannot change values in DeviceSetup Editor while stopped at a DeviceSetup Breakpoint.");

    if (!errorMessage.IsEmpty())
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame)
            frame->UnisonStatusText(errorMessage);
        wxLogMessage(errorMessage);
        return;
    }
    DeviceSetupSheet* sheet = (DeviceSetupSheet*)GetView();
    if (sheet == NULL)
    {
        return;
    }
    if (wxSheet::IsGridCell(coords))
    {
        DeviceSetupPanel* parent = ((DeviceSetupSheet*)sheet)->GetDeviceSetupPanel(); // get its parent (x2)
        if (parent)
        {
            DeviceSetupView* view = (DeviceSetupView*)parent->GetView(); // get view from parent
            if (view)
            {
                DeviceSetupDocument* tdoc = (DeviceSetupDocument*)view->GetDocument();
                SetString(coords, mystr);
                if (tdoc && tdoc->GetCommandProcessor())
                {
                    bool currentlyPasting = sheet->AreWePasting();
                    tdoc->GetCommandProcessor()->Submit(new D_S_SheetEnterCommand(tdoc, coords, mystr, skipCacheOnSetValue, currentlyPasting));
                }
            }
        }
    }
    // already checked for NULL
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}
void DeviceSetupCacheTable::ResetString()
{
    // cause us to reread the cached cell
    m_formula_string = wxEmptyString;
    SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}
// if this isn't the edit coordinates, then we want the cached data.
// if we're in the cell under edit, then we want the saved formula string
wxString DeviceSetupCacheTable::GetString(const wxSheetCoords& coords)
{
    if (m_formula_string.IsEmpty() || !IsEditMode(coords))
    {
        CacheTableWx*   cacheTable = GetCacheTablePtr();
        wxSheet*        sheet      = GetView();
        wxString        buffer     = wxEmptyString;
        if (cacheTable && wxSheet::IsGridCell(coords)) // && adapter
        {
            CacheCellWx* cell = cacheTable->GetCell(coords.GetRow(), coords.GetCol());
            if (cell)
            {
                buffer = cell->FetchCellCmdStr();
            }
        }
        return (buffer);
    }
    return (m_formula_string);
}
/// So, we have to save the temp string in our formula buffer as we don't
// send it to the object until there is an actual enter
void DeviceSetupCacheTable::SetString(const wxSheetCoords& coords, const wxString& buffer)
{
    m_formula_string = buffer;
    SetEditMode(coords);
}
wxString DeviceSetupCacheTable::GetValue(const wxSheetCoords& coords)
{
    CacheTableWx*           cacheTable = GetCacheTablePtr();
    ev_ExprDisplayMode      mode       = getDisplayMode();
    wxSheet* sheet = GetView();
    // if we are in edit mode and this is the cell that is edit mode, then return the string
    if (IsEditMode(coords))
        return (GetString(coords));
    if (cacheTable && (wxSheet::IsGridCell(coords) || wxSheet::IsColLabelCell(coords)))
    {
        int cache_row = coords.GetRow();
        int cache_col = coords.GetCol();
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        CacheCellWx* cell = cacheTable->GetCell(cache_row, cache_col);
        if (cell == NULL && UnisonCanAccessSharedMemory() && tryShmLock)
        {
            int end_cache_row = 0;
            cell = makeCacheCell(cache_row, cache_col);
            cacheTable->SetCell(cell, cache_row, cache_col);
        }
        if (InCopyMode())
        {
            mode = ev_ShowExpr; // override this
        }
        if (cell)
        {
            if (mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
            {
                ExprCacheCellWx *exprCell = (ExprCacheCellWx *)cell;
                if (exprCell->FetchCellExprFund() == EXPR_ENUM)
                {
                    return (wxString::Format(wxT("%s"), exprCell ? exprCell->FetchCellValueString() : ""));
                }
            }
            return (wxString::Format(wxT("%s"), cell ? cell->FetchCellString((ev_ExprDisplayMode)mode) : ""));
        }
    }
    return ("");
}
wxSheetCellAttr DeviceSetupCacheTable::GetAttr(const wxSheetCoords& coords, wxSheetAttr_Type kind)
{
    CacheTableWx*           cacheTable = GetCacheTablePtr();
    if (cacheTable && wxSheet::IsGridCell(coords))
    {
        int          cache_row = coords.GetRow(); //0;
        int          cache_col = coords.GetCol();
        CacheCellWx* cell      = NULL;
        cell = cacheTable->GetCell(cache_row, cache_col);
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (cell == NULL && UnisonCanAccessSharedMemory() && tryShmLock)
        {
            cell = makeCacheCell(cache_row, cache_col);
            cacheTable->SetCell(cell, cache_row, cache_col);
        }
        if (cell)
        {
            SheetTechCell* techHandler = cell->GetSheetTechHandler();
            if (techHandler)
            {
                wxSheetCellAttr attr = techHandler->FetchCellAttr();
                attr.SetOverflow(false);
                // you need this to fill in the missing attrs, unless attr gets more initialized.
                attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));
                return (attr);
            }
        }
        else
        {
            CacheCellWx* defaultCell = getDefaultCell(); 
            if (defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
            {
                wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
                attr.SetOverflow(false);
                // you need this to fill in the missing attrs, unless attr gets more initialized.
                attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));
                return (attr);
            }
        }
    }
    wxSheetCellAttr attr;
    // you need this to fill in the missing attrs, unless attr gets more initialized.
    attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));
    return (attr);
}
CacheCellWx* DeviceSetupCacheTable::getDefaultCell()
{
    return (m_default_cell);
}
void DeviceSetupCacheTable::freeDefaultCell()
{
    if (m_default_cell != NULL)
    {
        delete m_default_cell;
        m_default_cell = NULL;
    }
}
CacheCellWx* DeviceSetupCacheTable::makeDefaultCell()
{
    wxSheetCellBuilder builder(GetConfigAccess());
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("string")));
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("string")));
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
    builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN));
    builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
    CacheCellWx* cell = builder.MakeCacheCell();
    return cell;
}
int evm_is_spec_param(const char* param_name); // returns true is param is known.
CacheCellWx* DeviceSetupCacheTable::makeHeaderCell(int col)
{
    const char** bitmap            = nullptr; 
    wxSheet*     sheet             = GetView();
    if (sheet == nullptr)
        return nullptr;

    CacheCellWx* cell              = nullptr;
    wxSheetCellBuilder builder(GetConfigAccess());
    auto columnData = GetColLabel(col);
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR)); // TODO find best color, was EX_READ_ONLY_COLOR));
    builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(columnData.labelStr.c_str())), true);
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(columnData.labelStr.c_str())), true);
    builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY | WX_GRID_LINES), true);
    builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_GRID_TOP | WX_GRID_BOTTOM), true);

    if (!columnData.toolTipStr.empty())
        builder.SetAttribute(ATTR_SPARE_STRING_1, new StringAData(SHStrDup(columnData.toolTipStr.c_str())));
    if (!columnData.descriptionStr.empty())
        builder.SetAttribute(ATTR_SPARE_STRING_2, new StringAData(SHStrDup(columnData.descriptionStr.c_str())));

    cell = builder.MakeCacheCell();
    if (cell != nullptr)
    {
        SheetTechCell* sheetTech = cell->GetSheetTechHandler();
        if (sheetTech == nullptr)
            return cell;

        wxSheetCellAttr* attr = sheetTech->FetchCellAttrPointer();
        if (attr == nullptr || !attr->HasRenderer())
            return cell;

        LtxSheetRendererRefData* renderer = cell->SheetRendererFactory();
        if (renderer)
        {
            if (bitmap != nullptr)
            {
                renderer->set_bitmap(bitmap);
                renderer->set_offset(20);
            }
            attr->SetRenderer(renderer);
        }
    }

    return cell;
}

CacheCellWx* DeviceSetupCacheTable::makeAddCell(int col)
{
    const char** bitmap            = nullptr;
    std::string cellVal = "";
    wxSheet*     sheet             = GetView();
    if (sheet == nullptr)
        return nullptr;
    CacheCellWx* cell              = nullptr;
    wxSheetCellBuilder builder(GetConfigAccess());
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));
    if (col == int(DeviceSetupCTColumns::TASK))
        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN));
    else
    {
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN));
        builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
    }
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(cellVal.c_str())), true);
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cellVal.c_str())), true);
    builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_GRID_LINES), true);
    builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_GRID_BOTTOM), true);
    cell = builder.MakeCacheCell();
    if (cell != NULL)
    {
        SheetTechCell* sheetTech = cell->GetSheetTechHandler();
        if (sheetTech == NULL)
            return cell;
        wxSheetCellAttr* attr = sheetTech->FetchCellAttrPointer();
        if (attr == NULL || !attr->HasRenderer())
            return cell;

        LtxSheetRendererRefData* renderer = cell->SheetRendererFactory();
        if (renderer)
        {
            if (bitmap != NULL)
            {
                renderer->set_bitmap(bitmap);
                renderer->set_offset(20);
            }
            attr->SetRenderer(renderer);
        }
    }

    return cell;
}

CacheCellWx* DeviceSetupCacheTable::makeCacheCell(int row, int col)
{
    CacheCellWx* cell              = NULL;
    wxSheet*     sheet             = GetView();
    const char** bitmap            = NULL;    // pointer to icon data if used
    bool         boolCell = false;
    if (row < 0 || col < 0)
        return nullptr;
    if (row == 0)
        return makeHeaderCell(col);
    if (sheet == nullptr || !UnisonCanAccessSharedMemory())
        return nullptr;

    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (tryShmLock)
    {
        if (row >= deviceSetupVisualInfo.size())
            return makeAddCell(col);
        auto vInfo = deviceSetupVisualInfo[row];
        if (!vInfo.objOwner || vInfo.objRow < 0) return NULL;
        wxSheetCellBuilder builder(GetConfigAccess());
        if (vInfo.layersDeep > 0) // has a parent DeviceSetup
            builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_NESTED_OBJECT_COLOR), true);
        UNO_DeviceSetupRowField fld = ::ColToField(col);
        int prepend_offset = 0; 
        switch (col)
        {
            case int(DeviceSetupCTColumns::TAG): // UNO_DeviceSetupRowField::Tag:
                builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
                builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);
                builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN), true);
                {
                   int iconOffset = 1;
                    if (::IsDeviceSetupTask(vInfo.objOwner, vInfo.objRow)) 
                    {
                        auto it = tagExpansionMap.find(vInfo.fullTag);
                        bitmap = (it != tagExpansionMap.end() && it->second.isExpanded) ? sheet_tree_open : sheet_tree_close;
                       iconOffset = 0;
                    }
                    prepend_offset = (vInfo.layersDeep+iconOffset)* 20;
                }
                break;
            case int(DeviceSetupCTColumns::TASK): // UNO_DeviceSetupRowField::Task
                {
                    DeviceSetupLookup::TaskInfo taskInfo = ::GetTaskInfo(vInfo.objOwner->getCell(vInfo.objRow, UNO_DeviceSetupRowField::Task, ev_ShowValue));
                    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
                    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);
                    builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN), true);
                    if (!taskInfo.tooltip.empty())
                        builder.SetAttribute(ATTR_SPARE_STRING_1, new StringAData(SHStrDup(taskInfo.tooltip.c_str())));
                }
                break;
            case int(DeviceSetupCTColumns::PINS): // UNO_DeviceSetupRowField::Pins
                {
                    int styleFlags = WX_STY_PLAIN;
                    DeviceSetupLookup::TaskInfo taskInfo = ::GetTaskInfo(vInfo.objOwner->getCell(vInfo.objRow, UNO_DeviceSetupRowField::Task, ev_ShowValue));
                    if (!taskInfo.hasPins)
                    {
                        bitmap = NULL;
                        styleFlags |= WX_READ_ONLY;
                        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
                        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);
                        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR), true);
                        builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR), true);
                    }
                    else 
                    {
                        bitmap = mini2xpm(MINI_PIN);
                        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER), true);
                        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL), true);
                        builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE), true);
                        Expr* ee          = vInfo.objOwner->getCellExpr(vInfo.objRow, fld);
                        const ExprType& etype     = (ee) ? ee->GetExprType() : EXPR_PIN;
                        builder.FishExpr(ee, etype, getDisplayMode(), getSiteNumber());
                    }
                    builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(styleFlags), true);
                }
                break;
            case int(DeviceSetupCTColumns::VALUE): // UNO_DeviceSetupRowField::Value
                {
                    int styleFlags = WX_STY_PLAIN;
                    DeviceSetupLookup::TaskInfo taskInfo = ::GetTaskInfo(vInfo.objOwner->getCell(vInfo.objRow, UNO_DeviceSetupRowField::Task, ev_ShowValue));
                    if (taskInfo.finder == DeviceSetupLookup::FinderType::NO_FINDER)
                    {
                        bitmap = NULL;
                        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN|WX_READ_ONLY), true);
                        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
                        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);
                        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR), true);
                        builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR), true);
                    }
                    else 
                    {
                        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN), true);
                        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER), true);
                        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL), true);
                        builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE), true);
                        builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(1), true);
                        int   styleFlags = 0;
                        Expr* ee          = vInfo.objOwner->getCellExpr(vInfo.objRow, fld);
                        ExprType etype;
                        if (!ee)
                        {
                            switch (taskInfo.finder)
                            {
                            case DeviceSetupLookup::FinderType::ENUM:
                                {
                                    etype.SetType(taskInfo.exprType.c_str());
                                    int enum_index = etype.GetEnumIndex();
                                    builder.SetAttribute(ATTR_EXPR_FUND, new IntAData(EXPR_ENUM));
                                    builder.SetAttribute(ATTR_ENUM_INDEX, new IntAData(enum_index));
                                    builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup("")));
                                    bitmap = LTXGetExprBitmapData((ExprFundementalType)EXPR_ENUM);
                                    break;
                                }
                            case DeviceSetupLookup::FinderType::DEVICE_SETUP:
                                builder.SetAttribute(ATTR_EXPR_FUND, new IntAData(EXPR_OBJECT_REF));
                                builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(EV_DEVICE_SETUP), true);
                                bitmap = LTXGetObjectBitmapData(EV_DEVICE_SETUP);
                                break;
                            default:
                                bitmap = NULL;
                                break;
                            }
                        }
                        else
                        {
                            int fundType = -1;
                            etype = ee->GetExprType();
                            builder.FishExpr(ee, etype, getDisplayMode(), getSiteNumber());
                            builder.GetIntAttribute(ATTR_EXPR_FUND, &fundType);
                            builder.GetIntAttribute(ATTR_STYLE_FLAGS, &styleFlags);
                            if (fundType == EXPR_OBJECT_REF || fundType == EXPR_ANY_OBJECT_REF)
                            {
                                ev_type objType = etype.GetObjectGroupType();
                                // check if there is something there first.If there is, then
                                // figure it out so we can put the icon. This will override the
                                // group
                                BaseSymbol* what = NULL;
                                if (ee)
                                {
                                    BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
                                    what             = bs.dref();
                                    if (what)
                                        objType = what->GetType();
                                }
                                builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(objType), true);
                                if (what)
                                    bitmap = LTXGetObjectBitmapData(objType, what->GetDerivedPrivacy());
                                else
                                    bitmap = LTXGetObjectBitmapData(objType);
                            }
                            else
                            {
                                bitmap = LTXGetExprBitmapData((ExprFundementalType)fundType);
                            }
                            if (ee && fundType == EXPR_ENUM)
                            {
                                // For expr which are EXPR_ENUM, returns a string containing only the value
                                // portion of the enum, e.g. if the enum value is tm_rslt:PASS, returns "PASS"
                                // For a multi-site display, pass in ev_AllSites.
                                // If expr is not an EXPR_ENUM, return NULL.
                                const char* prettyValue = ee->GetEnumValueOnly(getSiteNumber());
                                builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(prettyValue)));
                            }
                        }
                    }
                }
            break;
            case int(DeviceSetupCTColumns::COMMENT): // UNO_DeviceSetupRowField::Comment
                builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
                builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);
                builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN), true);
                break;
            default:
                break;
        }
        string displayString;
        string cmdString;
        // then we need to fill it create the cell contents based on this spec.
        {
            displayString = vInfo.objOwner->getCell(vInfo.objRow, fld, getDisplayMode());
            cmdString = vInfo.objOwner->getCell(vInfo.objRow, fld, ev_ShowExpr);
            builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_GRID_LINES), true);
            builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_GRID_BOTTOM), true);
        }
        if (::IsExprColumn(col) && !cmdString.empty() && evm_is_spec_param(cmdString.c_str()))
            builder.SetAttribute(ATTR_IS_PARAM, new BoolAData(True));

        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(displayString.c_str())));
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmdString.c_str())));
        cell = builder.MakeCacheCell();
        if (cell != NULL)
        {
            SheetTechCell* sheetTech = cell->GetSheetTechHandler();
            if (sheetTech == NULL)
                return (cell); /*we're done here*/
            wxSheetCellAttr* attr = sheetTech->FetchCellAttrPointer();
            if (attr == NULL || !attr->HasRenderer())
                return (cell); /*we're done here*/
            if (boolCell) // we use the default renderer for the toggle btn
            {
                LtxSheetBoolRendererRefData* renderer = cell->SheetBoolRendererFactory();
                if (renderer)
                    attr->SetRenderer(renderer);
            }
            else 
            {
                LtxSheetRendererRefData* renderer = cell->SheetRendererFactory();
                if (renderer)
                {
                    if (bitmap != NULL)
                    {
                        renderer->set_bitmap(bitmap);
                        renderer->set_offset(20);
                        if (prepend_offset > 0) 
                            renderer->set_bitmap_offset(prepend_offset);
                    }
                    else if (prepend_offset > 0)
                        renderer->set_offset(prepend_offset);

                    attr->SetRenderer(renderer);
                }
            }
        }
    }
    return (cell);
}
void DeviceSetupCacheTable::makeAll()
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (!UnisonCanAccessSharedMemory() || !tryShmLock)
        return;

    // because of the need to figure out the width of the columns, we have to
    // wait until we have the sheet to get the text extent.
    if (dsObj == NULL)
        return;

    DeviceSetupDocument* doc   = _ds_document;
    IdeFrame*         frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    deviceSetupVisualInfo.clear();
    deviceSetupVisualInfo.emplace_back(dsObj, -1, 0, ""); // header row
    BuildDeviceSetupVisualInfo(dsObj, "", true, 0);

    // collect the geometry
    int          num_cache_rows = 0;
    DSCacheTable* cacheTable = (DSCacheTable*)GetCacheTablePtr();
    cacheTable->set_grow_size(num_cache_rows); // now that we know how many rows there are.
    UpdateSheetRowsCols(wxSHEET_UpdateAll);
}

Expr* DeviceSetupCacheTable::GetObjExprCell(int row, int col)
{   
    if (row < 0 || row >= deviceSetupVisualInfo.size())
        return nullptr;

    auto vInfo = deviceSetupVisualInfo[row];
    if (!vInfo.objOwner || vInfo.objRow < 0)
        return nullptr;

    return vInfo.objOwner->getCellExpr(vInfo.objRow, ::ColToField(col));
}

void DeviceSetupCacheTable::BuildDeviceSetupVisualInfo(const PrivacyWrapper<UNO_DeviceSetup> & dsObj, const string & parentTag, bool isExpanded, int embeddedLayers)
{
    for (int i = 0; i < dsObj->getNumRows(); ++i)
    {
        string tag = dsObj->getCell(i, UNO_DeviceSetupRowField::Tag, ev_ShowValue);
        string fullTag = parentTag.empty() ? tag : parentTag + '.' + tag;
        if (isExpanded)
        {
            deviceSetupVisualInfo.emplace_back(dsObj, i, embeddedLayers, fullTag);
            if (::IsDeviceSetupTask(dsObj, i))
            {
                PrivacyWrapper<UNO_DeviceSetup> embedded = 
                    (UNO_DeviceSetup *) TR_FindSymbol(dsObj->getCell(i, UNO_DeviceSetupRowField::Value, ev_ShowValue).c_str(), EV_DEVICE_SETUP);
                if (embedded)
                {
                    // just a double-check if they insert objects to add it to the map
                    auto it = tagExpansionMap.find(fullTag);
                    if (it == tagExpansionMap.end())
                    {
                        tagExpansionMap.emplace(fullTag, ExpandInfo(dsObj->GetBasePointer(), false));
                        it = tagExpansionMap.find(fullTag);
                    }
                    if (isExpanded)
                        BuildDeviceSetupVisualInfo(embedded, fullTag, it->second.isExpanded, embeddedLayers+1);
                }
            }
        }
    }
}
void DeviceSetupCacheTable::SeedExpansionMap(const PrivacyWrapper<UNO_DeviceSetup> & dsObj, const string & parentTag)
{
    for (int i = 0; i < dsObj->getNumRows(); ++i)
    {
        string tag = dsObj->getCell(i, UNO_DeviceSetupRowField::Tag, ev_ShowValue);
        string fullTag = parentTag.empty() ? tag : parentTag + '.' + tag;
        if (::IsDeviceSetupTask(dsObj, i))
        {
            PrivacyWrapper<UNO_DeviceSetup> embedded = 
                (UNO_DeviceSetup *) TR_FindSymbol(dsObj->getCell(i, UNO_DeviceSetupRowField::Value, ev_ShowValue).c_str(), EV_DEVICE_SETUP);
            if (embedded)
            {
                auto it = tagExpansionMap.find(fullTag);
                if (it == tagExpansionMap.end())
                    tagExpansionMap.emplace(fullTag, ExpandInfo(dsObj->GetBasePointer(), false));

                SeedExpansionMap(embedded, fullTag);
            }
        }
    }
}
void DeviceSetupCacheTable::ExchangeExpansionTag(const string & oldTag, const BaseSymbol* tagObj, const string & newTag)
{
    struct NewTagData
    {
        string tag;
        bool isExpanded;
        const BaseSymbol* bs;
        NewTagData(const string & tag, const BaseSymbol* bs, bool isExpanded): tag(tag), bs(bs), isExpanded(isExpanded) {}
        ~NewTagData() {}
    };
    bool tagFound = false;
    stack<map<string, ExpandInfo>::iterator> tagsToDelete;
    stack<NewTagData> tagsToAdd;
    // have to check for this tag and possible other inheritance prefixes that 
    // we may have to update as we go
    vector<string> additionalPrefixes;
    additionalPrefixes.push_back(oldTag);
    for (auto it = tagExpansionMap.begin(); it != tagExpansionMap.end(); ++it)
    {
        bool found = false;
        string newTVal;
        for (auto & pref: additionalPrefixes)
        {
            if (pref == it->first)
            {
                tagsToDelete.push(it);
                // in the editor, we can only edit the last tag, though, so even if old matched, 
                // only the tail is updated
                auto tailpos = it->first.rfind('.');
                if (tailpos != string::npos)
                    newTVal = it->first.substr(0,tailpos+1);
                newTVal += newTag;
                auto it2 = tagExpansionMap.find(newTVal);
                if (!newTag.empty() && it2 == tagExpansionMap.end())
                {
                    tagsToAdd.emplace(newTVal, it->second.taggedObj, it->second.isExpanded);
                }
                found = true;
                break;
            }
            else if (it->first.find(pref+'.') == 0) // this is a sub-object, so update the sub-tag
            {
                auto prefixPos = it->first.rfind('.', pref.size()-1);
                tagsToDelete.push(it);
                if (!newTag.empty())
                {
                    if (prefixPos != string::npos)
                        newTVal = it->first.substr(0, prefixPos+1);
                    newTVal += newTag + it->first.substr(pref.size());
                    auto it2 = tagExpansionMap.find(newTVal);
                    if (!newTVal.empty() && it2 == tagExpansionMap.end())
                    {
                        tagsToAdd.emplace(newTVal, it->second.taggedObj, it->second.isExpanded);
                    }
                }
                found = true;
                break;
            }
        }
        // if we didn't find it, it could still be used here with a different inheritance trail
        // so look for the matching parent object and line-tag (last piece after the final '.')
        if (!found && it->first.rfind('.') != 0)
        {
            auto start = it->first.rfind('.');
            start = (start == string::npos) ? 0 : start+1;
            auto oldStart = oldTag.rfind('.');
            oldStart = (oldStart == string::npos) ? 0 : oldStart+1;
            if (it->first.substr(start) == oldTag.substr(oldStart) && tagObj == it->second.taggedObj)
            {
                additionalPrefixes.push_back(it->first);
                tagsToDelete.push(it);
                newTVal = it->first.substr(0, start) + newTag;
                auto it2 = tagExpansionMap.find(newTVal);
                if (!newTVal.empty() && it2 == tagExpansionMap.end())
                {
                    tagsToAdd.emplace(newTVal, it->second.taggedObj, it->second.isExpanded);
                }
            }
        }
    }
    while (!tagsToDelete.empty())
    {
        tagExpansionMap.erase(tagsToDelete.top());
        tagsToDelete.pop();
    }
    while (!tagsToAdd.empty())
    {
        tagExpansionMap.emplace(tagsToAdd.top().tag, ExpandInfo(tagsToAdd.top().bs, tagsToAdd.top().isExpanded));
        tagsToAdd.pop();
    }
}
/**
* SetCell overrides the cachetable's function so that we can
* grow the size once. Otherwise, it's the same funtion.
*/
void DSCacheTable::SetCell(CacheCellWx * cell, int ss_row, int ss_col)
{
	int item = SSToItem(ss_row, ss_col);
	int element = SSToElement(ss_row, ss_col);
	wxCacheItem * it = get_item(item);
	if(it == NULL && cell)
	{
		// create the new row/column here
		set_index( item, (void*)new wxCacheItem() );
		it = get_item(item);
    if(it)
    {
      it->set_grow_size(DeviceSetupColLabels().size());
    }
	}
	// now set the cell into the item
	if(it)
	{
		it->SetCell(cell, element);
	}
}
// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int DSCacheTable::SSToItem(int ss_row, int ss_col)
{
	if(GetOrientation() == WX_ROW_ORIENTATION)	return(ss_row);
	return(ss_col);
}
// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int DSCacheTable::SSToElement(int ss_row, int ss_col)
{
	if(GetOrientation() == WX_ROW_ORIENTATION)	return(ss_col);
	return(ss_row);
}
// wrapper for the pointer_base get_index for maintainability
wxCacheItem * DSCacheTable::get_item(int item)
{
	return(wxCacheItem*)get_index(item);
}
//   ####    ####   #    #  #    #    ##    #    #  #####    ####
//  #    #  #    #  ##  ##  ##  ##   #  #   ##   #  #    #  #
//  #       #    #  # ## #  # ## #  #    #  # #  #  #    #   ####
//  #       #    #  #    #  #    #  ######  #  # #  #    #       #
//  #    #  #    #  #    #  #    #  #    #  #   ##  #    #  #    #
//   ####    ####   #    #  #    #  #    #  #    #  #####    ####
//   DeviceSetupDocument *m_doc;        // document it resides in
//   int m_col;                  // abs column in sheet
//   int m_row;                  // abs row in sheet
//   wxString m_newname;         // name of entered object
//   wxString m_oldname;         // save old object name
D_S_SheetEnterCommand::D_S_SheetEnterCommand(DeviceSetupDocument* ddoc, const wxSheetCoords& coords, const wxString& objname, bool skipCacheCell, bool isPasting)
    : ewCommand(true, "Edit Text")
    , m_doc(ddoc)
    , m_coords(coords)
    , m_selection()
    , m_newname_array()
    , m_oldname_array()
    , m_newname(objname)
    , m_oldname()
    , skipCacheCell(skipCacheCell)
    , isPasting(isPasting)
{
}
D_S_SheetEnterCommand::~D_S_SheetEnterCommand()
{
}
bool D_S_SheetEnterCommand::Do()
{
    bool success           = true;
    if (!m_doc)
        return (false);
    PrivacyWrapper<UNO_DeviceSetup> deviceSetup = m_doc->GetObject();
    DeviceSetupCacheTable*          table    = m_doc->GetDeviceSetupCacheTable();
    if (!table)
        return (false);
    CacheTableWx*           cacheTable = table->GetCacheTablePtr();
    if (!deviceSetup || !cacheTable) // || !UnisonCanExecGhost() )
        return (false);
    // wxLogMessage( wxT("D_S_SheetEnterCommand::Do() %d:%d:%d:%s "),
    // m_block, m_row, m_col, m_newname.c_str() );
    {
        SharedMemory::lock shmLock;
        if (wxSheet::IsGridCell(m_coords))
        {
            int row = m_coords.GetRow();
            int col = m_coords.GetCol();
            CacheCellWx* cell = cacheTable->GetCell(row, col);
            // TODO remove comment code once DeviceSetup is incorporated into TestEditor. This is only kept around
            // as an example for TestEditor use for the Breakpoint gutter
            // if ((skipCacheCell || cell)  && !::IsIconColumn(col))
            if (skipCacheCell || cell)
            {
                // For every case, we want to skip if we are pasting and the row field is Tag
                if (isPasting && ::ColToField(col) == UNO_DeviceSetupRowField::Tag)
                {
                    return true;
                }
                // sometimes we don't want to check the CacheCell because we know it's stale (inserted row and haven't rebuilt 
                // the cache table yet)
                if (!skipCacheCell)
                {
                    // added this way to reduce the number of times we get the ErrorTool
                    m_oldname = cell->FetchCellCmdStr();
                    // value hasn't changed, skip this one
                    if (m_oldname.Cmp(m_newname) == 0)
                    {
                        return (true);
                    }
                }
                // and write new data
                if (row >= table->deviceSetupVisualInfo.size())
                {
                    if (::ColToField(col) != UNO_DeviceSetupRowField::Task) // shouldn't happen
                    {
                        return false;
                    }
                    table->GetView()->AppendRows(1); // so the cursor will move down
                    success &= deviceSetup->insertRow(-1, "", true);
                    success &= deviceSetup->setCell(deviceSetup->getNumRows()-1, UNO_DeviceSetupRowField::Task, m_newname.c_str(), true);
                }
                else
                {
                    auto vInfo = table->deviceSetupVisualInfo[row];
                    if (!vInfo.objOwner || vInfo.objRow < 0) return false;
                    // If we are currently pasting stuff, let's handle the tag updates here
                    // if (!isPasting && ::ColToField(col) == UNO_DeviceSetupRowField::Tag)
                    //     m_newname = FindUniqueTagName(vInfo.objOwner);
                    success &= vInfo.objOwner->setCell(vInfo.objRow, ::ColToField(col), m_newname.c_str(), true);
                    // check if we need to fix expansion map (breakpoint map will rebuild on well...rebuild)
                    if (success && ::ColToField(col) == UNO_DeviceSetupRowField::Tag && ::IsDeviceSetupTask(vInfo.objOwner, vInfo.objRow))
                    {
                        table->ExchangeExpansionTag(vInfo.fullTag, vInfo.objOwner->GetBasePointer(), m_newname.c_str());
                    }
                }
                if (!skipCacheCell && success)
                {
                    // BaseSymbol notification will update us and cause redraw, but in the meantime (to avoid blips)
                    cell->StoreCellDisplayStr(m_newname.c_str());
                    cell->StoreCellCmdStr(m_newname.c_str());
                }
            } // if ( cell ) {
            if (table->IsEditMode(m_coords))
            {
                table->SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
            }
        }         // if( table->IsGridCell(coords) )
        return (success);
    } // if(tryShmLock )
    return (false);
}
bool D_S_SheetEnterCommand::Undo()
{
    return (false);
}
IMPLEMENT_ABSTRACT_CLASS(DeviceSetupPrintout, UnisonPrintout)
///////////////////////////////////////////////////////////////////
// PRINTING
// /////////////////////////////////////////////////////////////////
wxPrintout* DeviceSetupView::OnCreatePrintout()
{
    DeviceSetupPanel*      window = (DeviceSetupPanel*)(this->GetEditor());
    wxString            Name   = "DeviceSetup ";
    DeviceSetupPrintout* rval   = new DeviceSetupPrintout(window, Name, Name, Name);
    return (rval);
}
DeviceSetupPrintout::DeviceSetupPrintout(DeviceSetupPanel* panelCtrl, const wxString& title, wxString header_arg, wxString footer_arg)
    : UnisonPrintout(panelCtrl->GetView()->GetDocumentManager(), title, header_arg, footer_arg)
    , m_panel(panelCtrl)
{
    m_minPage  = 1;
    m_LTHeight = 30;
    //
    // get font for header/footer
    int       fontSize = 11;
    IdeFrame* frame    = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");
    wxFont headerFont = wxFont(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);
    SetFont(headerFont);
}
bool DeviceSetupPrintout::OnPrintPage(int page)
{
    return DrawPage(GetDC(), page);
}
bool DeviceSetupPrintout::HasPage(int page)
{
    return (page >= m_minPage && page <= m_maxPage);
}
void DeviceSetupPrintout::GetPageInfo(int* minPage, int* maxPage, int* selPageFrom, int* selPageTo)
{
    *minPage     = m_minPage;
    *maxPage     = m_maxPage;
    *selPageFrom = m_minPage;
    *selPageTo   = m_maxPage;
}
//
// printout a single page
bool DeviceSetupPrintout::DrawPage(wxDC* dc, int page)
{
    CalculatePagination();
    PrintHeaderFooter(page); // header, footer and page number
    //
    // draw sheet
    DeviceSetupSheet* sheet = m_panel->GetSheet();
    if (sheet)
        sheet->PrintSheetPage(dc, m_drawRect, page - m_minPage, UnisonSheet::PrintRowHeader);
    return true;
}
//
// Determine how many pages are in our printout.
void DeviceSetupPrintout::CalculatePagination()
{
    // get the drawable area of the screen after headers and footers
    m_drawRect = GetDrawRect();
    // remove the space taken by the binmap line
    wxRect sheetDrawRect(m_drawRect.GetLeft(), m_drawRect.GetTop() + m_LTHeight, m_drawRect.GetWidth(), m_drawRect.GetHeight() - m_LTHeight);
    // pass remaining area to the sheet and see how many pages worth it has
    DeviceSetupSheet* sheet = m_panel->GetSheet();
    if (sheet)
        m_maxPage = sheet->GetNumPages(sheetDrawRect);
}
void DeviceSetupPrintout::OnPreparePrinting()
{
    CalculatePagination();
}
DeviceSetupFinderContext::DeviceSetupFinderContext(PrivacyWrapper<UNO_DeviceSetup> & dsobj, int objRow, UNO_DeviceSetupRowField fld, EVO_Test * tobj):
FinderContext(dsobj->GetBasePointer(), 0), objRow(objRow), fld(fld), testObj(tobj)
{}
Expr * DeviceSetupFinderContext::GetCellExpr()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( _bs && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if(_bs->GetType() == EV_DEVICE_SETUP)
    {
      PrivacyWrapper<UNO_DeviceSetup> ds = PrivacyWrapper<UNO_DeviceSetup>((UNO_DeviceSetup*)_bs);
      return ds->getCellExpr(objRow, fld);
    }
  }
  return NULL;
}
// get the evo test object so we get the right thing context for patterns
EVO_Test*  DeviceSetupFinderContext::GetTestObject()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( testObj && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if(testObj->GetType() == EV_UTEST || testObj->GetType() == EV_CTEST)
    {
      return (EVO_Test*)testObj;
    }
  }
  return NULL;
}
// returns the caption string from the object
wxString DeviceSetupFinderContext::GetCaption()
{
  if(_finderMetaData)
  {
    EVO_Test* tobj = GetTestObject();
    return _finderMetaData->GetCaption(tobj);
  }
  return wxEmptyString;
}
// checks if we need a test object in order to run this finder.
bool DeviceSetupFinderContext::ShowsRequiresTestObject()
{
  if(_finderMetaData)
   {
     EVO_Test* tobj = GetTestObject();
     if(tobj != NULL)
     {
       return false; // we don't even need to check if this requires a test object since we already have one.
     }
     int numberOfLists = GetNumberOfLists();
     for(int ii = 0; ii < numberOfLists; ii++)
     {
       if (_finderMetaData->FinderRequiresTestObject(ii, true))
         return true;
     }
  }
  return false;
}
// gets an array of strings from the object that are the contents of the list indexed by which
ExprFinderListEntryArray*  DeviceSetupFinderContext::GetListEntries(int which, Expr *expr)
{
  if(_finderMetaData)
  {
    EVO_Test* tobj = GetTestObject();
    return _finderMetaData->GetListEntries(which, expr, tobj);
  }
  return NULL;
}
