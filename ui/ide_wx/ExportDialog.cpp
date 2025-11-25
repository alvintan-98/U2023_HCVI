#include "ExportDialog.h"
#include "TestProg.hxx" 
#include "UTL_LimitTable.h"
#include "IconSupport.h"
#include "SupportDlogs.h"
#include "test_program/utils/ExportProgram.h"
#include "test_program/utils/EncryptContext.h"
#include "test_program/utils/ProgramFileList.h"
#include "test_program/utils/export_program_cli/CliCommon.h"
#include "fileapi/TarFiles.h"
#include "encryption/EncryptionInterface.h"
#include <boost/algorithm/string/predicate.hpp>
#include <boost/date_time.hpp>

using namespace stgcore;
namespace fs = boost::filesystem;


namespace 
{
    wxColour pink(255, 192, 203);

    struct ExportProgress : stgcore::FileAPI::Progress
    {
        void BeginFileCopy(std::string const& filename, bool runningTar) const override
        { if (!parent->ContinueExport()) throw stgcore::FileAPI::Cancel(); }
        void EndFileCopy(std::string const& filename, bool runningTar) const override
        { 
            if (!parent->ContinueExport()) throw stgcore::FileAPI::Cancel(); 
            parent->IncreaseExportedFileCount();
        }
        void Warning(std::string const& warning) const override
        {
            parent->QueueExportMessage(warning, ExportMessageType::warning);
            if (!parent->ContinueExport()) throw stgcore::FileAPI::Cancel();
        }
        void Info(std::string const& string) const override
        { if (!parent->ContinueExport()) throw stgcore::FileAPI::Cancel(); }

        ExportProgress(ExportDialog * ed) { parent = ed; }
    private:
        ExportProgress();
        ExportDialog * parent;
    };

    std::shared_ptr<ExportProgress> expProgPtr;
    std::shared_ptr<sttp::ExportProgData> expProgData;
    wxString mfaChallenge;
    std::promise<std::string> mfaCode;
    std::future<std::string> getMfaCode;

    void addLimitTableCSVFileInfo(sttp::ProgramFiles& progFiles)
    {
        SharedMemory::lock shmLock;

        // find the limit table using the csv file and get the derived privacy
        for (auto& file: progFiles.files)
        {
            std::string fullpath  = (fs::path(progFiles.basePath) / file.path).string();
            bool        isPrivate = false;
            if (file.required &&
                fs::path(file.path).extension() == ".csv" &&
                UTL_LimitTable::MatchCSVFile(fullpath, isPrivate))
                progFiles.csvPrivateLimitTable[fullpath] = isPrivate;
        }
    }
}


const size_t ExportDialogTreeList::processChunkSize = 50;

wxTreeItemId ExportDialogTreeList::AddRoot (const wxString& text, int image, int selectedImage, wxTreeItemData *data)
{
    wxTreeItemId rt = wxTreeListCtrl::AddRoot(text, image, selectedImage, data);
    MarkNodeRequired(rt);
    return rt;
}

wxTreeItemId ExportDialogTreeList::FindItemOrPrevious (const wxTreeItemId& levelStart, const wxString& str, wxTreeItemId & previousId) {
    wxString itemText;
    wxTreeItemId item = levelStart;
    previousId = (wxTreeItemId*)NULL;
    bool strIsDir = str.EndsWith("/");

    // start checking the items
    while (item.IsOk()) {
        itemText = GetItemText (item);
        int comparison = itemText.Cmp(str);
        bool itemIsDir = itemText.EndsWith("/");
        if (comparison == 0) return item;
        else if (!(strIsDir ^ itemIsDir)) 
        {
            if (comparison < 0) previousId = item;
            else break; // found something that comes after, so an insert between already sorted items
        }
        else if (itemIsDir)
        {
            previousId = item; // dirs come first
        }
        item = GetNextSibling (item);
    }
    return (wxTreeItemId*)NULL;
}

wxTreeItemId ExportDialogTreeList::InsertItem(const wxTreeItemId& parent, const wxTreeItemId& idPrevious, const wxString& text,
                             int image, int selectedImage, wxTreeItemData *data)
{
    if (idPrevious.IsOk())
        return (wxTreeListCtrl::InsertItem(parent, idPrevious, text, image, selectedImage, data));
    else
        return (wxTreeListCtrl::PrependItem(parent, text, image, selectedImage, data));
}

void ExportDialogTreeList::AddNode(const NodeInfo & info)
{
    bool visibleEncryption = uncastedParent->IsEncryptionVisible(this);
    size_t start = 0; //info.data->relPath.find('/') + 1; // don't want leading '/'
    size_t end;
    size_t lastPathCharIdx = info.data->relPath.size()-1;
    bool last;
    wxTreeItemIdValue unusedCookie;
    wxTreeItemId parent = GetRootItem();
    // only adding relpaths from root, so skip over root
    wxTreeItemId firstChild = GetFirstChild(parent, unusedCookie);
    bool newNodeRequired = TestItemFlag(info.data->flags, TreeItemFlags::Required);
    do 
    {
        end = info.data->relPath.find('/', start+1);
        // if there were no more '/' or the '/' was the last char in the string, this is the last
        last = ((end == std::string::npos) || (end == lastPathCharIdx));
        wxString label = last ? info.data->relPath.substr(start) : info.data->relPath.substr(start, end-start+1);
        wxTreeItemId found, previous;
        found = FindItemOrPrevious(firstChild, label, previous);
        // go to next layer if found the node in this tree already
        if (found.IsOk())
        {
            Expand(parent); // just in case it's not expanded and already has children
            parent = found;
            firstChild = GetFirstChild(parent, unusedCookie);
            // already there, so don't select 

            // marked out here to even mark the directories with required data as required
            if (newNodeRequired) MarkNodeRequired(parent);
        }
        else
        {
            wxTreeItemId added;
            if (last)
            {
                int itemImage;
                if (visibleEncryption)
                    itemImage = TestItemFlag(info.data->flags, TreeItemFlags::Encrypt) ? 
                                    ExportDialog::encryptIconIdx : ExportDialog::notEncryptIconIdx;
                else
                    itemImage = ExportDialog::emptyIconIdx;
                added = InsertItem(parent, previous, label, itemImage, -1, info.data);
            }
            else
            {
                // if we aren't the last, it has to be a directory
                added = InsertItem(parent, previous, label, ExportDialog::emptyIconIdx, -1, 
                        new ExportDialogTreeItemData(info.data->relPath.substr(0, end+1), TreeItemFlags::Directory | 
                                (info.data->flags & (TreeItemFlags::Additional | TreeItemFlags::Required))));
            }
            // marked out here to even mark the directories with required data as required
            if (newNodeRequired) MarkNodeRequired(added); 
            Expand(parent); // have to wait for expand until after adding the child
            parent = added;
            firstChild = (wxTreeItemId*)NULL; // just added, can't have children
            // annoying to see everything highlighted on initial load
            if (!uncastedParent->Initializing()) SelectItem(added, (wxTreeItemId*)NULL, false);
        }
        start = end + 1; // don't want leading '/'
    } while (!last);
}

void ExportDialogTreeList::UnselectAll()
{
    wxTreeListCtrl::UnselectAll();
    // current item redraw has a box around it...looks strange without selection highlight
    // but Unselect doesn't clear current item...
    MakeItemCurrent((wxTreeListItem*)NULL);
}

void ExportDialogTreeList::ApplyCallbacks(wxTreeItemId node,
                    std::function<void (ExportDialogTreeList *, const wxTreeItemId &)> branchcallback,
                    std::function<void (ExportDialogTreeList *, const wxTreeItemId &)> leafcallback)
{
    if (((branchcallback == NULL) && (leafcallback == NULL)) || !node.IsOk())
        return;
    if(HasChildren(node))
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId child = GetFirstChild(node, cookie);
        while(child.IsOk())
        {
            ApplyCallbacks(child, branchcallback, leafcallback);
            child = GetNextChild(node, cookie);
        }
        if (branchcallback != NULL)
        {
            branchcallback(this, node);
        }
    }
    else if (leafcallback != NULL)
        leafcallback(this, node);
}

void ExportDialogTreeList::SelectNode(const wxTreeItemId & node)
{
    if (!node.IsOk())
        return;
    if (!IsSelected(node))
        SelectItem(node, NULL, false);
}

void ExportDialogTreeList::FilterNode(const wxTreeItemId & node)
{
    if (!node.IsOk())
        return;
    ExportDialogTreeItemData* data = static_cast<ExportDialogTreeItemData*>(GetItemData(node));
    if (data->relPath.Matches(*(uncastedParent->GetFileFilterPtr())) && !IsSelected(node))
        // could be a directory, so do it recursively
        ApplyCallbacks(node, &ExportDialogTreeList::SelectNode, &ExportDialogTreeList::SelectNode);
}

void ExportDialogTreeList::RefreshIcon(const wxTreeItemId & node)
{
    if (!node.IsOk())
        return;

    // shortcut - don't check data if we don't need to
    if (!uncastedParent->IsEncryptionVisible(this))
    {
        SetItemImage(node, ExportDialog::emptyIconIdx);
        return;
    }

    ExportDialogTreeItemData* data = static_cast<ExportDialogTreeItemData*>(GetItemData(node));
    if (TestItemFlag(data->flags, TreeItemFlags::Directory))
        SetItemImage(node, ExportDialog::emptyIconIdx);
    else
        SetItemImage(node, TestItemFlag(data->flags, TreeItemFlags::Encrypt) ? ExportDialog::encryptIconIdx : ExportDialog::notEncryptIconIdx);
}

void ExportDialogTreeList::SetEncrypt(const wxTreeItemId & node)
{
    if (!node.IsOk())
        return;

    ExportDialogTreeItemData* data = static_cast<ExportDialogTreeItemData*>(GetItemData(node));
    // don't act on directories
    if (TestItemFlag(data->flags, TreeItemFlags::Directory) || TestItemFlag(data->flags, TreeItemFlags::Required))
        return;

    data->flags |= TreeItemFlags::Encrypt;
    SetItemImage(node, ExportDialog::encryptIconIdx);
}

void ExportDialogTreeList::RemoveEncrypt(const wxTreeItemId & node)
{
    if (!node.IsOk())
        return;

    ExportDialogTreeItemData* data = static_cast<ExportDialogTreeItemData*>(GetItemData(node));
    // don't act on directories or on required files
    if (TestItemFlag(data->flags, TreeItemFlags::Directory) || TestItemFlag(data->flags, TreeItemFlags::Required))
        return;

    if (TestItemFlag(data->flags, TreeItemFlags::Encrypt))
        data->flags = data->flags ^ TreeItemFlags::Encrypt;
    SetItemImage(node, ExportDialog::notEncryptIconIdx);
}

void ExportDialogTreeList::MoveSelectedNodes(ExportDialogTreeList * to, const wxArrayTreeItemIds & selections, 
            bool addEmptyDirs, bool delDanglingDirs, bool justDeleteAdditionals)
{
    if (!to)
        return;

    int numSelected = selections.GetCount();
    if (numSelected < 1)
        return;

    to->UnselectAll();
    UnselectAll();

    // Want the map to store the nodes with the longest ancestry first.
    // This way, we can delete the youngest children first to check for dangling dirs
    std::map<size_t, std::list<NodeInfo>, std::greater<size_t> > nodeAncestryMap;

    for (int i = 0; i < numSelected; ++i)
    {
        wxTreeItemId cur = selections[i];
        if (!cur.IsOk() || cur == GetRootItem()) continue; // AddNode find skips over root...besides, root already exists in both trees, so don't move it
        ExportDialogTreeItemData * oldTreeData = static_cast<ExportDialogTreeItemData*>(GetItemData(cur));
        if (TestItemFlag(oldTreeData->flags, TreeItemFlags::Required)) continue; // don't move required files
        ExportDialogTreeItemData * newTreeData = new ExportDialogTreeItemData(oldTreeData->relPath, oldTreeData->key, oldTreeData->flags);
        size_t ancestryCount = 0;
        while (cur.IsOk())
        {
            ++ancestryCount;
            cur = GetItemParent(cur);
        }
        nodeAncestryMap[ancestryCount].push_back(NodeInfo(newTreeData, selections[i].m_pItem));
    }

    // now delete in the 'from' tree if it has no children (deleting yougest first, so children gone first)
    // and add to the 'to' tree
    for (auto mapIt = nodeAncestryMap.begin(); mapIt != nodeAncestryMap.end(); ++mapIt) 
    {
        for (auto nodeIter = mapIt->second.begin(); nodeIter != mapIt->second.end(); ++nodeIter)
        {
            // don't add dirs that have children left unless we are adding empty dirs
            // remember that we are deleting selected children as we go along, so if 
            // children are left, then the dir in the 'to' tree might be empty
            if ((addEmptyDirs || (!HasChildren(nodeIter->fromId))) &&  
                !(justDeleteAdditionals && TestItemFlag(nodeIter->data->flags, TreeItemFlags::Additional)))
                to->addQueue.push(*nodeIter);

            if (!HasChildren(nodeIter->fromId))
            {
                if (delDanglingDirs)
                {
                    wxTreeItemId itemToDel = nodeIter->fromId;
                    wxTreeItemId parent = GetItemParent(itemToDel);
                    wxTreeItemId root = GetRootItem();
                    // keep looking for parents until one has more children than 'me'
                    while (parent.IsOk() && (parent != root) && (GetChildrenCount(parent, false) == 1))
                    {
                        bool parentAlreadyQueued = false;
                        auto upMapIter = mapIt; // get possible parents (one ancestry up)
                        if (++upMapIter != nodeAncestryMap.end())
                        {
                            for (auto uncleIter = upMapIter->second.begin(); uncleIter != upMapIter->second.end(); ++uncleIter)
                            {
                                parentAlreadyQueued = (parent == uncleIter->fromId);
                                if (parentAlreadyQueued) break;
                            }
                        }
                        if (parentAlreadyQueued) break; // don't delete twice!!
                        itemToDel = parent;
                        parent = GetItemParent(itemToDel);
                    }
                    Delete(itemToDel); // deletes children, too
                }
                else 
                {
                    Delete(nodeIter->fromId);
                }
            }
        }
    }
}

void ExportDialogTreeList::MarkNodeRequired(const wxTreeItemId & node)
{
    SetItemBackgroundColour(node, *wxLIGHT_GREY);
}

bool ExportDialogTreeList::ProcessAddQueue()
{
    if (addQueue.empty()) return false;
    
    bool more = true;
    for (size_t i = 0; i < processChunkSize; ++i)
    {
        AddNode(addQueue.front());
        addQueue.pop();
        if (addQueue.empty())
        {
            more = false;
            break;
        }
    }
    return more;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// ExportDialog
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
DECLARE_EVENT_TYPE(EVT_BUILD_TREE_QUEUES, -1);
DECLARE_EVENT_TYPE(EVT_LOAD_TREES, -1);
DECLARE_EVENT_TYPE(EVT_GATHER_EXPORT_DATA, -1);
DECLARE_EVENT_TYPE(EVT_REGISTER_PROGRAM, -1);
DECLARE_EVENT_TYPE(EVT_EXPORT_PROGRAM, -1);
DECLARE_EVENT_TYPE(EVT_GET_PROGRAM_FILES, -1);
DEFINE_EVENT_TYPE(EVT_BUILD_TREE_QUEUES);
DEFINE_EVENT_TYPE(EVT_LOAD_TREES);
DEFINE_EVENT_TYPE(EVT_GATHER_EXPORT_DATA);
DEFINE_EVENT_TYPE(EVT_REGISTER_PROGRAM);
DEFINE_EVENT_TYPE(EVT_EXPORT_PROGRAM);
DEFINE_EVENT_TYPE(EVT_GET_PROGRAM_FILES);

BEGIN_EVENT_TABLE(ExportDialog, wxDialog)
  EVT_IDLE      (ExportDialog::OnIdle)
  EVT_COMMAND   (wxID_ANY, EVT_GET_PROGRAM_FILES, ExportDialog::OnGetProgramFiles)
  EVT_COMMAND   (wxID_ANY, EVT_BUILD_TREE_QUEUES, ExportDialog::OnBuildInitialTreeQueues)
  EVT_COMMAND   (wxID_ANY, EVT_LOAD_TREES, ExportDialog::OnLoadTrees)
  EVT_COMMAND   (wxID_ANY, EVT_GATHER_EXPORT_DATA, ExportDialog::OnGatherExportData)
  EVT_COMMAND   (wxID_ANY, EVT_REGISTER_PROGRAM, ExportDialog::OnRegisterProgram)
  EVT_COMMAND   (wxID_ANY, EVT_EXPORT_PROGRAM, ExportDialog::OnExportProgram)
END_EVENT_TABLE()

enum 
{
    CLOSE_BUTTON = wxID_HIGHEST + 1,
    CANCEL_BUTTON,
    EXPORT_BUTTON
};

const int ExportDialog::emptyIconIdx(0);
const int ExportDialog::encryptIconIdx(1);
const int ExportDialog::notEncryptIconIdx(2);

ExportDialog::ExportDialog(IdeFrame*       parent,
                           wxWindowID      id,
                           const wxString& title,
                           const wxPoint&  pos,
                           const wxSize&   size,
                           signed int      style,
                           const wxString& name)
    : wxDialog(parent, id, title, pos, size, style, name)
    , m_parent(parent), skipSelectionChangedHandler(false), currentActivity(Activity::idle),
    remoteFilesListCtrl(NULL), logText(NULL), filesNotebook(NULL), includedFilesTreeList(NULL), excludedFilesTreeList(NULL),
    initializing(true), numWarnings(0), numErrors(0)
{ 
    cachedSelectedIds.Clear();
    wxBoxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer* horizontalSizer = new wxBoxSizer(wxHORIZONTAL);

    wxStaticBoxSizer* filesSizer = new wxStaticBoxSizer(wxVERTICAL, this, wxT("Program Package Files"));

    // MAKE SURE these stay in the same order as the static const ints above
    wxImageList* imageList = new wxImageList(25, 25);
    imageList->Add(wxBitmap(mini2xpm(MINI_EMPTY)));
    imageList->Add(wxBitmap(mini2xpm(MINI_12x12_LOCK)));
    imageList->Add(wxBitmap(mini2xpm(MINI_UNLOCK)));

    // Notebook
    filesNotebook = new wxAuiNotebook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                      wxAUI_NB_TOP | wxAUI_NB_TAB_FIXED_WIDTH);
    excludedFilesTreeList = new ExportDialogTreeList(this, wxID_ANY,
                                    wxDefaultPosition,
                                    wxDefaultSize,
                                    wxTR_HAS_BUTTONS | wxTR_MULTIPLE | wxTR_FULL_ROW_HIGHLIGHT);
    includedFilesTreeList = new ExportDialogTreeList(this, wxID_ANY,
                                    wxDefaultPosition,
                                    wxDefaultSize,
                                    wxTR_HAS_BUTTONS | wxTR_MULTIPLE | wxTR_FULL_ROW_HIGHLIGHT);
    includedFilesTreeList->SetImageList(imageList);
    excludedFilesTreeList->SetImageList(imageList);
    includedFilesTreeList->AddColumn ("Included files - required (light grey rows) cannot be modified", 480);
    excludedFilesTreeList->AddColumn ("Excluded program files", 480);
    includedFilesTreeList->Enable(false);
    excludedFilesTreeList->Enable(false);
    Connect (excludedFilesTreeList->GetId(), wxEVT_COMMAND_TREE_SEL_CHANGED,
			 wxCommandEventHandler ( ExportDialog::OnFilesSelectionChanged), NULL, this );
    Connect (includedFilesTreeList->GetId(), wxEVT_COMMAND_TREE_SEL_CHANGED,
			 wxCommandEventHandler ( ExportDialog::OnFilesSelectionChanged), NULL, this );
    filesNotebook->AddPage(includedFilesTreeList, "Included");
    filesNotebook->AddPage(excludedFilesTreeList, "Excluded");
    filesSizer->Add(filesNotebook, wxSizerFlags(1).Expand().Border(wxALL, 5));

    // Buttons under the notebook
    wxBoxSizer* filesButtonsSizer = new wxBoxSizer(wxHORIZONTAL);
    wxFlexGridSizer* buttonGrid   = new wxFlexGridSizer(2, 2, 5, 15);
    includeExcludeButton = new wxButton(this, wxID_ANY, wxT("Exclude"));
    includeExcludeButton->SetToolTip("Mark program files to be included in the exported package.");
    Connect( includeExcludeButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnFileButtonClicked), NULL, this );
    additionalFilesButton = new wxButton(this, wxID_ANY, wxT("Add..."));
    additionalFilesButton->SetToolTip("Add additional files to be included in the export package.");
    Connect( additionalFilesButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnFileButtonClicked), NULL, this );
    encryptButton = new wxButton(this, wxID_ANY, wxT("Encrypt"));
    encryptButton->SetToolTip("Mark program files to be encrypted in the exported package.");
    Connect( encryptButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnFileButtonClicked), NULL, this );
    decryptButton = new wxButton(this, wxID_ANY, wxT("Decrypt"));
    encryptButton->SetToolTip("Mark program files to be unencrypted in the exported package.");
    Connect( decryptButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnFileButtonClicked), NULL, this );
    buttonGrid->Add(includeExcludeButton);
    buttonGrid->Add(encryptButton);
    buttonGrid->Add(additionalFilesButton);
    buttonGrid->Add(decryptButton);
    filesButtonsSizer->Add(buttonGrid);
    includeExcludeButton->Enable(false);
    additionalFilesButton->Enable(false);
    encryptButton->Enable(false);
    decryptButton->Enable(false);

    // selection stuff
    wxBoxSizer* selectionSizer = new wxBoxSizer(wxVERTICAL);
    clearSelectionsButton = new wxButton(this, wxID_ANY, wxT("Clear Selections"));
    Connect( clearSelectionsButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
            wxCommandEventHandler ( ExportDialog::ClearSelections), NULL, this );
    selectionSizer->Add(clearSelectionsButton, wxSizerFlags().Align(wxALIGN_RIGHT).Border(wxBOTTOM, 5));
    wxBoxSizer* selectionFilterSizer = new wxBoxSizer(wxHORIZONTAL);
    fileSelectFilter = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
    fileSelectFilter->SetToolTip("Select files that match a comma-delimited wildcard list (ie '*.uno' or '*.bak.*,*.bak')");
    Connect (fileSelectFilter->GetId(), wxEVT_COMMAND_TEXT_ENTER,
			 wxCommandEventHandler ( ExportDialog::OnSelectButtonClick), NULL, this );
    selectionFilterSizer->Add(fileSelectFilter, wxSizerFlags(1).Expand());
    selectButton = new wxBitmapButton(this, wxID_ANY, wxArtProvider::GetBitmap(wxART_FIND), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
    selectionFilterSizer->Add(selectButton, wxSizerFlags().Expand().Border(wxLEFT, 5));
    selectionSizer->Add(selectionFilterSizer, wxSizerFlags(1).Expand());
    Connect( selectButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnSelectButtonClick), NULL, this );
    filesButtonsSizer->Add(selectionSizer, wxSizerFlags(1).Expand().Border(wxLEFT, 100));
    
    filesSizer->Add(filesButtonsSizer, wxSizerFlags().Expand().Border(wxALL, 5));

    Connect (filesNotebook->GetId(), wxEVT_COMMAND_AUINOTEBOOK_PAGE_CHANGED,
			 wxCommandEventHandler ( ExportDialog::OnPageChanged), NULL, this );

    horizontalSizer->Add(filesSizer, wxSizerFlags(2).Expand().Border(wxALL, 5));

    // Right side
    ///////////////////////////////////////////////////////////////////////////////////////////////////
    rightOptionsSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticBoxSizer* optionsSizer = new wxStaticBoxSizer(wxVERTICAL, this, wxT("Options"));
    encryptionCheckbox = new wxCheckBox(this, wxID_ANY, wxT("Enable encryption"));
    encryptionCheckbox->SetToolTip("Enable files to be encrypted in the export package.");
    Connect( encryptionCheckbox->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnCheck), NULL, this );
    optionsSizer->Add(encryptionCheckbox, wxSizerFlags().Expand().Border(wxALL, 5));
    tarballCheckbox = new wxCheckBox(this, wxID_ANY, wxT("Output tarball"));
    tarballCheckbox->SetToolTip("Output a zipped tarball file package instead of an open directory of included files.");
    optionsSizer->Add(tarballCheckbox, wxSizerFlags().Expand().Border(wxALL, 5));
    rightOptionsSizer->Add(optionsSizer, wxSizerFlags().Expand());

    wxStaticBoxSizer* remoteDebugSizer = new wxStaticBoxSizer(wxVERTICAL, this, wxT("Remote Debug Access"));
    wxFlexGridSizer* rdPassSizer     = new wxFlexGridSizer(2, 2, 5, 5);
    wxStaticText* remoteDebugPassLabel = new wxStaticText(this, wxID_ANY, wxT("Password"), wxDefaultPosition, wxDefaultSize);
    debugPassword = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD);
    debugPassword->SetToolTip("Password used to unlock Remote Debug.");
    wxStaticText* rdPassVerifyLabel = new wxStaticText(this, wxID_ANY, wxT("Verify"), wxDefaultPosition, wxDefaultSize);
    debugPassVerify = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD);
    debugPassVerify->SetToolTip("Verify password.");

    rdPassSizer->Add(remoteDebugPassLabel, wxSizerFlags().Align(wxALIGN_CENTER_VERTICAL|wxALIGN_RIGHT).Border(wxLEFT|wxTOP,5));
    rdPassSizer->Add(debugPassword, wxSizerFlags(1).Expand().Border(wxTOP,5));
    rdPassSizer->Add(rdPassVerifyLabel, wxSizerFlags().Align(wxALIGN_CENTER_VERTICAL|wxALIGN_RIGHT).Border(wxLEFT|wxBOTTOM,5));
    rdPassSizer->Add(debugPassVerify, wxSizerFlags(1).Expand().Border(wxBOTTOM,5));
    rdPassSizer->SetFlexibleDirection(wxHORIZONTAL);
    rdPassSizer->AddGrowableCol(1,1);
    remoteDebugSizer->Add(rdPassSizer, wxSizerFlags().Expand());
    rightOptionsSizer->Add(remoteDebugSizer, wxSizerFlags().Expand().Border(wxTOP, 10));

    rightOptionsSizer->AddStretchSpacer();
    
    wxBoxSizer* progressSizer = new wxBoxSizer(wxVERTICAL);
    activityText  = new wxStaticText(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize);
    progressSizer->Add(activityText, wxSizerFlags().Expand());
    progressGauge = new wxGauge(this, wxID_ANY, 100);
    progressSizer->Add(progressGauge, wxSizerFlags().Expand());
    rightOptionsSizer->Add(progressSizer, wxSizerFlags().Expand().Border(wxTOP, 10));

    horizontalSizer->Add(rightOptionsSizer, wxSizerFlags(1).Expand().Border(wxALL, 5));

    wxFlexGridSizer* outputsSizer     = new wxFlexGridSizer(2, 3, 5, 5);
    wxStaticText*    outputPathLabel  = new wxStaticText(this, wxID_ANY, wxT("Output Path"), wxDefaultPosition, wxDefaultSize);
    outputPath                        = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize);
    outputPath->SetToolTip("Path to the exported package. Either directory or tarball file path.");
    outputFileButton                  = new wxBitmapButton(this, wxID_ANY, wxArtProvider::GetBitmap(wxART_FOLDER), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
    Connect( outputFileButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnOutputButtonClick), NULL, this );
    wxStaticText* transcriptPathLabel = new wxStaticText(this, wxID_ANY, wxT("Transcript Path"), wxDefaultPosition, wxDefaultSize);
    transcriptPath                    = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize);
    transcriptPath->SetToolTip("Path to a log of the export process.");
    transcriptFileButton              = new wxBitmapButton(this, wxID_ANY, wxArtProvider::GetBitmap(wxART_FOLDER), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
    Connect( transcriptFileButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnOutputButtonClick), NULL, this );

    // bottom
    ///////////////////////////////////////////////////////////////////////////////////////////////////
    outputsSizer->Add(outputPathLabel, wxSizerFlags().Align(wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT));
    outputsSizer->Add(outputPath, wxSizerFlags(1).Expand());
    outputsSizer->Add(outputFileButton);
    outputsSizer->Add(transcriptPathLabel, wxSizerFlags().Align(wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT));
    outputsSizer->Add(transcriptPath, wxSizerFlags(1).Expand());
    outputsSizer->Add(transcriptFileButton);
    outputsSizer->SetFlexibleDirection(wxHORIZONTAL);
    outputsSizer->AddGrowableCol(1, 1);

    topSizer->Add(horizontalSizer, wxSizerFlags(1).Expand().Border(wxALL, 5));
    topSizer->Add(outputsSizer, wxSizerFlags().Expand().Border(wxALL, 5));

    closeButton = new wxButton(this, CLOSE_BUTTON, wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);
    closeButton->SetToolTip("Close this dialog box. Only accessible when not exporting.");
    cancelButton = new wxButton(this, CANCEL_BUTTON, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);
    cancelButton->SetToolTip("Cancel a running export process.");
    cancelButton->Enable(false);
    exportButton = new wxButton(this, EXPORT_BUTTON, wxT("Export"), wxDefaultPosition, wxDefaultSize, 0);
    exportButton->SetToolTip("Export the program as configured in this dialog.");
    wxBoxSizer* mainButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    mainButtonSizer->Add(closeButton, 0, wxRIGHT, 10);
    mainButtonSizer->Add(cancelButton, 0, wxRIGHT, 10);
    mainButtonSizer->Add(exportButton);
    topSizer->Add(mainButtonSizer, wxSizerFlags().Align(wxALIGN_BOTTOM | wxALIGN_RIGHT).Border(wxALL, 5));
    Connect( EXPORT_BUTTON, wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnExport), NULL, this );
    Connect( CLOSE_BUTTON, wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( ExportDialog::OnClose), NULL, this );
    Connect( CANCEL_BUTTON, wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( ExportDialog::OnCancel), NULL, this );
    SetSizer(topSizer);
    SetMinSize(wxDefaultSize);

    wxCommandEvent cmd(EVT_GET_PROGRAM_FILES, GetId());
    GetEventHandler()->AddPendingEvent(cmd);
}

bool ExportDialog::ProcessFileChunk() 
{
    static const size_t chunkSize = 100;
    size_t i = 0;
    for (size_t i = 0; ((i < chunkSize) && (loadPfIter != loadManifest.files.files.end())); ++i, ++loadPfIter)
    {
        if (loadPfIter->localToProgram)
        {   
            if (loadPfIter->path.empty()) continue;
            std::string pathName = loadPfIter->path.c_str();
            TreeItemFlags flags = TreeItemFlags::NoFlags;
            if (loadPfIter->required)
            {
                flags |= TreeItemFlags::Required;
                if (loadPfIter->encrypted)
                    flags |= TreeItemFlags::Encrypt;
            }
            else if (loadPfIter->encrypted)
                flags |= TreeItemFlags::Encrypt;
            ExportDialogTreeItemData * data;
            if (loadPfIter->key == stgcore::Encryption::StreamKey::Global)
                data = new ExportDialogTreeItemData(loadPfIter->path.c_str(), flags);
            else
                data = new ExportDialogTreeItemData(loadPfIter->path.c_str(), loadPfIter->key, flags);
            if (loadPfIter->excluded)
                excludedFilesTreeList->addQueue.push(data);
            else
                includedFilesTreeList->addQueue.push(data);
        }
        else
        {
            if (!remoteFilesListCtrl && filesNotebook)
            {
                remoteFilesListCtrl = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                    wxLC_REPORT);
                filesNotebook->AddPage(remoteFilesListCtrl, "Unsupported", false, wxArtProvider::GetBitmap(wxART_WARNING));
                remoteFilesListCtrl->InsertColumn(0, "Outside program. If package needs, change program to use local links.", wxLIST_AUTOSIZE_USEHEADER);
                remoteFilesListCtrl->SetColumnWidth(0, wxLIST_AUTOSIZE_USEHEADER);
            }
            remoteFilesListCtrl->InsertItem(0, loadPfIter->path);
        }
    }
    return(loadPfIter != loadManifest.files.files.end());
}

bool ExportDialog::ContinueExport() 
{
    bool keepTruckin;
    expMutex.lock();
    keepTruckin = !stopExport && (numErrors < 1);
    expMutex.unlock();
    return keepTruckin;
}
void ExportDialog::DestroyExportLog()
{
    if (logText)
    {
        int idx = filesNotebook->GetPageIndex(logText);
        if (idx != wxNOT_FOUND)
        {
            filesNotebook->SetSelection(filesNotebook->GetPageIndex(includedFilesTreeList));
            includedFilesTreeList->SetFocus();
            filesNotebook->DeletePage(idx); // deletes the logText, too
        }
        logText = NULL;
    }
}

int ExportDialog::GetExportLogPage()
{
    if (!logText)
    {
        logText = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize, 
                                        wxTE_MULTILINE | wxTE_READONLY | wxTE_WORDWRAP);
    }
    int idx = filesNotebook->GetPageIndex(logText);
    if (idx == wxNOT_FOUND)
    {
        filesNotebook->AddPage(logText, wxT("Export Log"), true);
        idx = filesNotebook->GetPageIndex(logText);
    }
    return idx;
}

void ExportDialog::AppendErrorText(const std::string & err) 
{
    ++numErrors;
    int idx = GetExportLogPage();
    // no way to check bitmaps to see if page already has error, so only assign 
    // error bitmap on first error
    if ((idx != wxNOT_FOUND) && (numErrors == 1))
        filesNotebook->SetPageBitmap(idx, wxArtProvider::GetBitmap(wxART_ERROR));
    long start = logText->GetLastPosition();
    wxTextAttr curStyle;
    logText->GetStyle(start, curStyle);
    wxString errMsg;
    errMsg.Printf("Error: %s\n", err.c_str());
    logText->AppendText(errMsg);
    long end = logText->GetLastPosition();
    curStyle.SetTextColour(*wxRED);
    logText->SetStyle(start, end, curStyle);
}

void ExportDialog::IncreaseExportedFileCount()
{
    expMutex.lock();
    ++numExportedFiles;
    expMutex.unlock();
}

void ExportDialog::QueueExportMessage(const std::string & msg, const ExportMessageType & type)
{
    expMutex.lock();
    exportMessages.push(std::pair<std::string, ExportMessageType>(msg, type));
    expMutex.unlock();
}

void ExportDialog::ProcessExportMsgQueue(int chunkSize)
{
    expMutex.lock();
    int logIdx = wxNOT_FOUND;
    int i = 0;
    while (!exportMessages.empty() && ((chunkSize < 0) || (i < chunkSize)))
    {
        switch (exportMessages.front().second)
        {
        case ExportMessageType::info: // don't really care
            break;
        case ExportMessageType::warning:
            ++numWarnings;
            if (logIdx == wxNOT_FOUND) { logIdx = GetExportLogPage(); }
            if (logText)
            {
                wxString msg;
                msg.Printf("Warning: '%s'\n", exportMessages.front().first.c_str());
                logText->AppendText(msg);
            }
            if ((numErrors < 1) && (numWarnings == 1))
            {
                    filesNotebook->SetPageBitmap(logIdx, wxArtProvider::GetBitmap(wxART_WARNING));
            }
            break;
        case ExportMessageType::error:
            AppendErrorText(exportMessages.front().first);
            break;
        }
        exportMessages.pop();
    }
    expMutex.unlock();
}

void ExportDialog::AddExportSummary()
{
    wxString msg;
    if (logText) 
    {
        if (numWarnings || numErrors)
        {
            if (numWarnings)
            {
                msg.Printf("Exporting program encountered %d Warnings.\n", numWarnings);
                logText->AppendText(msg);
            }
            if (numErrors)
            {
                msg.Printf("Exporting program encountered %d Errors.", numErrors);
                AppendErrorText(msg.c_str());
            }
            logText->AppendText("Exporting program encountered issues. Please review. \nClick Export to try again after fixing issues or Close to exit.\n");
        }
    }
    else
    {
        GetExportLogPage();
        msg = "Exporting program finished successfully.\nClick Close to exit.\n";
        logText->AppendText(msg);
    }
    
}
void ExportDialog::PulseGauge()
{
    static boost::posix_time::ptime lastPulseTime = boost::posix_time::microsec_clock::local_time();
    static boost::posix_time::time_duration pulsePeriod = boost::posix_time::milliseconds(100);

    auto currentTime = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::time_duration timeDiff = currentTime - lastPulseTime;
    if (timeDiff > pulsePeriod)
    {
        progressGauge->Pulse();
        lastPulseTime = currentTime;
    }
}
void ExportDialog::SetIdleState()
{
    activityText->Hide();
    progressGauge->Hide();
    progressGauge->SetValue(0);
    currentActivity=Activity::idle;
    EnableUserControls();
    if (wxIsBusy())
        wxEndBusyCursor(); // calls OnIdle - so you know, so make sure currentActivity set above
}
void ExportDialog::OnIdle(wxIdleEvent &event)
{
    if (!filesNotebook || !includedFilesTreeList || !excludedFilesTreeList)
        return; // don't start processing events until things are created
    
    int progCtr; 

    switch(currentActivity)
    {
    case Activity::gettingProgramFiles:
        if (progFileFuture.valid() && progFileFuture.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
        {
            try 
            { 
                foundProgramFiles = progFileFuture.get();
                LoadManifest();
            }
            catch (const std::exception & e)
            { 
                AppendErrorText(e.what());
                FinishExport();
                return;
            }
        }
        else 
        {
            PulseGauge();
            event.RequestMore();
        }
        break;
    case Activity::buildingInitialTreeQueues:
        PulseGauge();
        if (ProcessFileChunk())
        {
            event.RequestMore();
        }
        else 
        {
            if (!includedFilesTreeList->addQueue.empty() || !excludedFilesTreeList->addQueue.empty())
                StartEvent(EVT_LOAD_TREES);
            else
                SetIdleState();
        }
        break;
    case Activity::loadingTrees:
        if (includedFilesTreeList->ProcessAddQueue() || excludedFilesTreeList->ProcessAddQueue())
        {
            progCtr = 100 - ( ((includedFilesTreeList->addQueue.size() + excludedFilesTreeList->addQueue.size()) * 100) 
                                / activityStartSize);
            if (progCtr > 98) progCtr = 98;
            progressGauge->SetValue(progCtr);
            event.RequestMore();
        }
        else
        {
            initializing = false;
            SetIdleState();
        }
        break;
    case Activity::gatheringExportData:
        PulseGauge();
        ProcessExportMsgQueue();
        if (!ContinueExport())
        {
            FinishExport();
            return;
        }
        // just check if it's done (0s wait)
        if (boolFuture.valid() && boolFuture.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
        {
            try 
            { 
                if (boolFuture.get())
                {
                    auto whichEvt = (encryptionCheckbox && encryptionCheckbox->IsChecked()) ? EVT_REGISTER_PROGRAM : EVT_EXPORT_PROGRAM;
                    StartEvent(whichEvt);
                } 
                else 
                {
                    FinishExport();
                    return;
                }
            }
            catch (const std::exception & e)
            { 
                AppendErrorText(e.what());
                FinishExport();
                return;
            }
        }
        else 
        {
            event.RequestMore();
        }
        break;
    case Activity::exportingFiles:
        // progress exception handler will cancel the export for us there
        ProcessExportMsgQueue();
        progCtr = (numExportedFiles * 100) / activityStartSize;
        if (progCtr > 98) progCtr = 98;
        progressGauge->SetValue(progCtr);
           
        // just check if it's done (0s wait)
        if (voidFuture.valid() && voidFuture.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
        {
            try { voidFuture.get(); }
            catch (const std::exception & e)
            { 
                AppendErrorText(e.what());
            }
            FinishExport();
        }
        else 
        {
            event.RequestMore();
        }
        break;
    default:
        break;
    }
}
void ExportDialog::FinishExport()
{
    try
    {
        // clean out keys so it doesn't cause issues if they keep working in unencrypted 
        // program context.
        Encryption::ResetKeys();
    }
    catch (...)
    {}
    // may be some left with errors
    ProcessExportMsgQueue();
    AddExportSummary();
    SetIdleState();
}
void ExportDialog::LoadManifest()
{
    try
    {
        loadManifest = MergeManifest(foundProgramFiles);
    }
    catch (const std::exception& e)
    {
        AppendErrorText(e.what());
        FinishExport();
        return;
    }
    tarballCheckbox->SetValue(!loadManifest.tarFilePath.empty());
    if (!loadManifest.tarFilePath.empty())
        outputPath->SetValue(loadManifest.tarFilePath.c_str());
    else 
        outputPath->SetValue(loadManifest.outputDirectory.c_str());
    transcriptPath->SetValue(loadManifest.logFilePath.c_str());
    encryptionCheckbox->SetValue(loadManifest.encryptionFlag);

    StartEvent(EVT_BUILD_TREE_QUEUES);
}

void ExportDialog::OnBuildInitialTreeQueues(wxCommandEvent &event)
{
    PulseGauge();
    activityText->SetLabel("Building tree data...");
    loadPfIter = loadManifest.files.files.begin();
    SetCurrentActivity(Activity::buildingInitialTreeQueues);
}
void ExportDialog::OnLoadTrees(wxCommandEvent &event)
{
    activityText->Show();
    activityText->SetLabel("Editing trees...");
    progressGauge->Show();
    progressGauge->SetValue(0);
    rightOptionsSizer->Layout();
    activityStartSize = includedFilesTreeList->addQueue.size() + excludedFilesTreeList->addQueue.size();
    includedFilesTreeList->Freeze();
    excludedFilesTreeList->Freeze();
    includedFilesTreeList->Enable(false);
    excludedFilesTreeList->Enable(false);

    fs::path dirPath(loadManifest.files.basePath);
    wxString rootText = (dirPath.filename().string()+"/").c_str();
    includedFilesTreeList->AddRoot(rootText, emptyIconIdx, -1, new ExportDialogTreeItemData(rootText, 
                TreeItemFlags::Directory | TreeItemFlags::Required));
    excludedFilesTreeList->AddRoot(rootText, emptyIconIdx, -1, new ExportDialogTreeItemData(rootText, 
                TreeItemFlags::Directory));
    SetCurrentActivity(Activity::loadingTrees, true);
}
void ExportDialog::OnGatherExportData(wxCommandEvent &event)
{
    DestroyExportLog();
    if (GatherData(exportManifest))
    {
        numExportedFiles = 0;
        activityStartSize = numIncludedFiles;
        activityText->Show();
        activityText->SetLabel("Gathering export data...");
        progressGauge->Show();
        progressGauge->SetValue(0);
        rightOptionsSizer->Layout();
        stopExport = false;
        bool decrypt = false;
        expProgPtr = std::make_shared<ExportProgress>(this);
        expProgData = std::make_shared<sttp::ExportProgData>(exportManifest);
        boolFuture = std::async (std::launch::async, &sttp::GetExportProgData, exportManifest, expProgData, expProgPtr, decrypt);
        SetCurrentActivity(Activity::gatheringExportData, true);
    }
    else // There should be errors in the queue
    {
        ProcessExportMsgQueue();
        AddExportSummary();
        SetIdleState();
    }
}
void ExportDialog::StartEvent(WXTYPE eventType)
{
    wxCommandEvent cmd(eventType, GetId());
    GetEventHandler()->ProcessEvent(cmd);
}

void ExportDialog::OnRegisterProgram(wxCommandEvent &event)
{
    try
    {
        std::string key;
        try 
        {
            key = GetSiteTrustedKey(true);
        }
        catch (const std::exception& e)
        {
            throw std::runtime_error(e.what());
        }
        try
        {
            Encryption::ImportTrusted(key);
            try
            {
                expProgData->writtenManifest.programKey = Encryption::Generate(debugPassword->GetValue().c_str());
            }
            catch (const std::exception& e)
            {
                throw std::runtime_error(e.what());
            }
        }
        catch (const std::exception & e)
        {
            throw std::runtime_error(e.what());
        }
        catch (...)
        {
            // errors thrown by ImportTrusted/Generate might be a bit more sensitive, so show the user
            // something generic and/or easier to understand
            std::string err = "Encryption key generation failed.\nWas \"" + Encryption::TrustedKeyFilename();
            err += "\" properly generated with the GenerateTrustedKey program?";
            throw std::runtime_error(err);
        }
        StartEvent(EVT_EXPORT_PROGRAM);
    }
    catch (const std::exception & e)
    {
        AppendErrorText(e.what());
        FinishExport();
    }
}
void ExportDialog::OnExportProgram(wxCommandEvent &event)
{
    activityText->SetLabel("Exporting files...");

    // TODO: find a better place for this
    sttp::SetEncryptContext({
        .toBase64 = &stgcore::Encryption::ToBase64,
        .fromBase64 = &stgcore::Encryption::FromBase64
    });  
    voidFuture = std::async (std::launch::async, &sttp::ExportProgramExecute, exportManifest, expProgData, expProgPtr);
    SetCurrentActivity(Activity::exportingFiles);
}

void ExportDialog::OnGetProgramFiles(wxCommandEvent &event)
{
    activityText->Show();
    activityText->SetLabel("Inspecting program files...");
    progressGauge->Show();
    rightOptionsSizer->Layout();
    progressGauge->Pulse();
    EnableUserControls(false);
    cancelButton->Enable(false);
    closeButton->Enable(true);
    try 
    {
        std::string progPath;
        {
            SharedMemory::lock shmLock;
            progPath = EV_CURTP->GetProgramControlPtr()->getProgramPath();
        }
        progFileFuture = std::async (std::launch::async, &sttp::GetFilesForProgram, progPath);
        SetCurrentActivity(Activity::gettingProgramFiles, true);
    }
    catch (const std::exception & e)
    {
        AppendErrorText(e.what());
        FinishExport();
    }
}

void ExportDialog::SetCurrentActivity(const Activity & newActivity, bool startBusyCursor)
{
    currentActivity = newActivity;
    if (!wxIsBusy())
    {
        wxBeginBusyCursor();
    }
}
bool ExportDialog::IsEncryptionVisible(const ExportDialogTreeList * tree)
{
    return ((tree == includedFilesTreeList) && encryptionCheckbox && encryptionCheckbox->IsChecked());
}

void ExportDialog::OnCancel(wxCommandEvent& event)
{
    expMutex.lock();
    stopExport = true;
    expMutex.unlock();
    AppendErrorText("User request to cancel export process.");
    activityText->SetLabel("Cancelling export");
}

void ExportDialog::OnClose(wxCommandEvent& event)
{
    SaveWindowSettings();
    if (wxIsBusy())
        wxEndBusyCursor();
    EndModal(wxID_CANCEL);
}

void ExportDialog::EnableUserControls(bool enable)
{
    includedFilesTreeList->Enable(enable);
    excludedFilesTreeList->Enable(enable);
    outputFileButton->Enable(enable);
    transcriptFileButton->Enable(enable);
    encryptionCheckbox->Enable(enable);
    tarballCheckbox->Enable(enable);
    exportButton->Enable(enable);
    closeButton->Enable(enable);
    // cancelButton is mutually exclusive with Export
    cancelButton->Enable(!enable);
    if (enable)
    {
        includedFilesTreeList->Enable(true);
        excludedFilesTreeList->Enable(true);
        includedFilesTreeList->Thaw();
        excludedFilesTreeList->Thaw();
        UpdateFileButtons();
    }
    else 
    {
        includeExcludeButton->Enable(false);
        encryptButton->Enable(false);
        decryptButton->Enable(false);
        selectButton->Enable(false);
        clearSelectionsButton->Enable(false);
    }
    debugPassword->Enable(enable && encryptionCheckbox->IsChecked());
    debugPassVerify->Enable(enable && encryptionCheckbox->IsChecked());
}

void ExportDialog::AddProgramFile(std::vector<sttp::ProgramFiles::ProgramFile> & files, const ExportDialogTreeList * tree, 
                                  const wxTreeItemId & node, bool isExcluded)
{
    if (!tree || !node.IsOk())
        return;
    if(tree->HasChildren(node))
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId child = tree->GetFirstChild(node, cookie);
        while(child.IsOk())
        {
            AddProgramFile(files, tree, child, isExcluded);
            child = tree->GetNextChild(node, cookie);
        }
    }
    else
    {
        if (node == tree->GetRootItem()) return; // don't add empty roots (could happen in exclude)
        ExportDialogTreeItemData * data = static_cast<ExportDialogTreeItemData*>(tree->GetItemData(node));
        if (!isExcluded) ++numIncludedFiles;
        // don't add excluded additional files to manifest...we only have them in the excluded tree if they are editing 
        // during a session and accidentally excluded them.
        else if (TestItemFlag(data->flags, TreeItemFlags::Additional)) return;
        files.push_back(sttp::ProgramFiles::ProgramFile());
        files.back().path = data->relPath;
        files.back().exists = true; // Is this important for backend or only frontend?
        files.back().required = TestItemFlag(data->flags, TreeItemFlags::Required);
        files.back().encrypted = TestItemFlag(data->flags, TreeItemFlags::Encrypt);
        files.back().excluded = isExcluded;
        files.back().key = data->key;
        files.back().localToProgram = true; // won't be in tree if not...more likely a frontend rather than backend option
    }
}

bool ExportDialog::GatherData(sttp::ExportManifest & man)
{
    if (outputPath->IsEmpty())
    {
        AppendErrorText("Output Path is required for export. Cannot continue.");
        outputPath->SetBackgroundColour(pink);
    }
    else
    {
        if (tarballCheckbox->IsChecked())
        {
            std::string strPath = outputPath->GetValue().c_str();
            bool isExtensionSupported = false;
            std::vector<stgcore::FileAPI::TarExtensionData> extTypes = stgcore::FileAPI::SupportedTarExtensions();
            for (auto& extType : extTypes)
            {
                if (boost::algorithm::ends_with(strPath, extType.extension))
                {
                    isExtensionSupported = true;
                    break;
                }
            }
            if (isExtensionSupported)
            {
                outputPath->SetBackgroundColour(*wxWHITE);
            }
            else
            {
                std::string errStr = "Unsupported tarfile extension. Only the following extensions are allowed: ";
                int i = 0;
                for (; i < extTypes.size() - 1; ++i)
                {
                    errStr += "'" + extTypes[i].extension + "', ";
                }
                errStr += "or '" + extTypes[i].extension + "'";
                AppendErrorText(errStr);
                outputPath->SetBackgroundColour(pink);
            }
        }
        else
        {   
            outputPath->SetBackgroundColour(*wxWHITE);
        }
    }
    ReportRemoteDebugErrors();
    if (numErrors < 1)
    {
        numIncludedFiles = 0;
        man.files.files.clear();

        // outputPath is multi-purpose, manifest is not
        if (tarballCheckbox->IsChecked())
        {
            man.tarFilePath = outputPath->GetValue().c_str();
            man.outputDirectory = "";
        }
        else 
        {
            man.outputDirectory = outputPath->GetValue().c_str();
            man.tarFilePath = "";
        }
        man.logFilePath = transcriptPath->GetValue().c_str();
        man.encryptionFlag = encryptionCheckbox->IsChecked();
        man.files.basePath = loadManifest.files.basePath;
        man.files.unaFileName = loadManifest.files.unaFileName;
        // build file lists
        AddProgramFile(man.files.files, includedFilesTreeList, includedFilesTreeList->GetRootItem(), false);
        if (man.files.files.size() < 1)
            AppendErrorText("No files are included for export. Cannot continue.");
        else
        {
            if (man.encryptionFlag)
                addLimitTableCSVFileInfo(man.files);
            AddProgramFile(man.files.files, excludedFilesTreeList, excludedFilesTreeList->GetRootItem(), true);
        }
    }
    return (numErrors < 1);
}

void ExportDialog::OnExport(wxCommandEvent& event)
{
    if (currentActivity != Activity::idle)
        return; 

    numWarnings = 0;
    numErrors = 0;
    EnableUserControls(false);
    StartEvent(EVT_GATHER_EXPORT_DATA);
}

void ExportDialog::ClearSelections(wxCommandEvent& event)
{
    ExportDialogTreeList * activeTree = dynamic_cast<ExportDialogTreeList *>(filesNotebook->GetPage(filesNotebook->GetSelection()));
    if (activeTree)
    {
        activeTree->UnselectAll();
        UpdateFileButtons(activeTree);
    }
}

void ExportDialog::OnSelectButtonClick(wxCommandEvent& event)
{
    ExportDialogTreeList * activeTree = dynamic_cast<ExportDialogTreeList *>(filesNotebook->GetPage(filesNotebook->GetSelection()));
    if (!activeTree)
        return;

    wxString filterText = fileSelectFilter->GetValue();
    if (filterText.IsEmpty())
        return;

    size_t start = 0;
    size_t end;
    skipSelectionChangedHandler = true;
    while((end = filterText.find(',', start)) != std::string::npos)
    {
        actingFileFilter = filterText.substr(start, end-start);
        actingFileFilter = actingFileFilter.Trim(true).Trim(false);
        start = end+1;
        activeTree->ApplyCallbacks(activeTree->GetRootItem(), &ExportDialogTreeList::FilterNode, &ExportDialogTreeList::FilterNode);
    }
    actingFileFilter = filterText.substr(start);
    actingFileFilter = actingFileFilter.Trim(true).Trim(false);
    activeTree->ApplyCallbacks(activeTree->GetRootItem(), &ExportDialogTreeList::FilterNode, &ExportDialogTreeList::FilterNode);
    skipSelectionChangedHandler = false;
    UpdateFileButtons(activeTree);

    actingFileFilter.Clear();
    filesNotebook->SetSelection(filesNotebook->GetPageIndex(activeTree));
    activeTree->SetFocus();
}

void ExportDialog::OnOutputButtonClick(wxCommandEvent& event)
{
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

    if (event.GetId() == outputFileButton->GetId())
    {
        if (tarballCheckbox->IsChecked())
        {
            wxString msg = "Output tarball";
            wxString ffilter = "BZIP2, GZIP, or XZ tarball files (*.t[bgx]z)|*.tbz;*.tgz;*.txz|.tar.gz files (*.tar.gz)|*.tar.gz|.tar.bz2 files (*.tar.bz2)|*.tar.bz2|.tar.xz files (*.tar.xz)|*.tar.xz";
	        wxGenericFileDialog outputFileDialog(this, msg, frame->GetLastDirectory(), wxT(""), ffilter, 
                    wxFD_SAVE|wxFD_OVERWRITE_PROMPT,  wxDefaultPosition);
            if(outputFileDialog.ShowModal() == wxID_OK)
            {
                outputPath->SetValue(outputFileDialog.GetPath());
            }
        }
        else
        {
            wxString msg = "Output directory";
            wxGenericDirDialog outputDirDialog(this, msg, frame->GetLastDirectory(), wxDD_DEFAULT_STYLE);
            if(outputDirDialog.ShowModal() == wxID_OK)
            {
                outputPath->SetValue(outputDirDialog.GetPath());
            }
        }
    }
    else if (event.GetId() == transcriptFileButton->GetId())
    {
        wxString msg = "Output transcript";
        wxString ffilter = "Transcript files (*.transcript)|*.transcript";
	    wxGenericFileDialog transcriptDialog(this, msg, frame->GetLastDirectory(), wxT(""), ffilter, wxFD_SAVE|wxFD_OVERWRITE_PROMPT,  wxDefaultPosition);
        if(transcriptDialog.ShowModal() == wxID_OK)
        {
            wxString tmp = transcriptDialog.GetPath();
            transcriptPath->SetValue(tmp);
        }
    }
}

namespace 
{
    bool path_contains_file(fs::path dir, fs::path file)
    {
        // If dir ends with "/" and isn't the root directory, then the final
        // component returned by iterators will include "." and will interfere
        // with the std::equal check below, so we strip it before proceeding.
        if (dir.filename() == ".")
            dir.remove_filename();
        if (file.filename() == ".")
            file.remove_filename();

        // If dir has more components than file, then file can't possibly
        // reside in dir.
        auto dir_len = std::distance(dir.begin(), dir.end());
        auto file_len = std::distance(file.begin(), file.end());
        if (dir_len >= file_len) // equal, then they're the same so it can't contain it - file IS dir
            return false;

        // This stops checking when it reaches dir.end(), so it's OK if file
        // has more directory components afterward. They won't be checked.
        return std::equal(dir.begin(), dir.end(), file.begin());
    }
}

void ExportDialog::OnFileButtonClicked(wxCommandEvent& event)
{
    ExportDialogTreeList * activeTree = dynamic_cast<ExportDialogTreeList *>(filesNotebook->GetPage(filesNotebook->GetSelection()));
    if (!activeTree)
        return;

    wxArrayTreeItemIds selectedIds;
    int numSelectedNodes = activeTree->GetSelections(selectedIds);

    if (event.GetId() == encryptButton->GetId())
    {
        for (size_t i = 0; i < numSelectedNodes; ++i)
        {
            activeTree->SetEncrypt(selectedIds[i]);
        }
    }
    else if (event.GetId() == decryptButton->GetId())
    {
        for (size_t i = 0; i < numSelectedNodes; ++i)
        {
            activeTree->RemoveEncrypt(selectedIds[i]);
        }
    }
    else if (event.GetId() == includeExcludeButton->GetId())
    {
        bool includeActive = (activeTree == includedFilesTreeList);
        ExportDialogTreeList * oppositeTree = includeActive ? excludedFilesTreeList : includedFilesTreeList;
        activeTree->MoveSelectedNodes(oppositeTree, selectedIds, false, true, includeActive);
        if (!oppositeTree->addQueue.empty())
        {
            StartEvent(EVT_LOAD_TREES);
        }
    }
    else if (event.GetId() == additionalFilesButton->GetId())
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

        wxString msg = "Add additional file/directory";
        wxGenericFileDialog addFileDirDialog(this, msg, frame->GetLastDirectory(), wxEmptyString, wxFileSelectorDefaultWildcardStr,  
                                       wxFD_FILE_MUST_EXIST | wxFD_MULTIPLE);
        if(addFileDirDialog.ShowModal() == wxID_OK)
        {
            fs::path basePath(foundProgramFiles.basePath);
            wxArrayString paths;
            addFileDirDialog.GetPaths(paths);
            bool error = false;
            wxString err("Export files may not be outside the program root directory. Files that cannot be added:\n");
            includedFilesTreeList->UnselectAll();
            for (int i = 0; i < paths.GetCount(); ++i)
            {
                boost::system::error_code ec;
                fs::path fPath(paths[i].c_str());
                if (path_contains_file(basePath, fPath)) // checks for equality, too so no need to guard against size() +1 below
                {
                    // boost filesystem path relative() follows symlinks. We don't want that.
                    std::string baseP = basePath.string();
                    std::string fpth = fPath.string();
                    std::string relativePath = fpth.substr(baseP.size()+1); // +1 for the trailing '/'
                    std::string ext = fPath.has_extension() ? fPath.extension().string() : "";
                    includedFilesTreeList->AddNode(NodeInfo(new ExportDialogTreeItemData(relativePath.c_str(), sttp::GetKeyForExtension(ext), 
                        TreeItemFlags::Additional)));
                }
                else
                {
                    error = true;
                    err.Append(paths[i]);
                    err.Append("\n");
                }
            }
            if (error) 
            {
                wxMessageDialog dialog(this, err, "WARNING", wxOK | wxICON_WARNING );
                dialog.ShowModal();
            }
        }
    }
    UpdateFileButtons();
    filesNotebook->SetSelection(filesNotebook->GetPageIndex(activeTree));
    activeTree->SetFocus();
}

void ExportDialog::OnCheck(wxCommandEvent& event)
{
    if (event.GetId() == encryptionCheckbox->GetId())
    {
        debugPassword->Enable(encryptionCheckbox->IsChecked());
        debugPassVerify->Enable(encryptionCheckbox->IsChecked());
        ExportDialogTreeList * activeTree = dynamic_cast<ExportDialogTreeList *>(filesNotebook->GetPage(filesNotebook->GetSelection()));
        if (activeTree && (activeTree == includedFilesTreeList))
        {
            if (encryptionCheckbox->IsChecked())
            {
                UpdateFileButtons(activeTree);
            }
            else // quicker to just disable than check selections
            {
                encryptButton->Enable(false);
                decryptButton->Enable(false);
            }
        }
        includedFilesTreeList->ApplyCallbacks(includedFilesTreeList->GetRootItem(), NULL, &ExportDialogTreeList::RefreshIcon);
    }
}

void ExportDialog::UpdateFileButtons(ExportDialogTreeList * activeTreeList)
{
    if (currentActivity != Activity::idle)
        return;

    if (!activeTreeList)
    {
        includeExcludeButton->Enable(false);
        includeExcludeButton->SetLabel("Exclude");
        additionalFilesButton->Enable(false);
        encryptButton->Enable(false);
        decryptButton->Enable(false);
        clearSelectionsButton->Enable(false);
        fileSelectFilter->Enable(false);
        selectButton->Enable(false);
    }
    else
    {
        clearSelectionsButton->Enable(true);
        fileSelectFilter->Enable(true);
        selectButton->Enable(true);
        wxArrayTreeItemIds selectedIds;
        size_t numSelected = activeTreeList->GetSelections(selectedIds);

        if (activeTreeList == excludedFilesTreeList)
        {
            includeExcludeButton->Enable(numSelected > 0);
            includeExcludeButton->SetLabel("Include");
            encryptButton->Enable(false);
            decryptButton->Enable(false);
            additionalFilesButton->Enable(false);
        }
        else 
        {
            includeExcludeButton->SetLabel("Exclude");
            bool encryptionChecked = encryptionCheckbox->IsChecked();
            bool enableEncrypt = false;
            bool enableDecrypt = false;
            bool enableExclude = false;
            additionalFilesButton->Enable(true);
            for (int i = 0; i < numSelected; ++i)
            {
                ExportDialogTreeItemData * data = static_cast<ExportDialogTreeItemData*>(activeTreeList->GetItemData(selectedIds[i]));
                bool required = TestItemFlag(data->flags, TreeItemFlags::Required);
                bool isDir = TestItemFlag(data->flags, TreeItemFlags::Directory);
                if (required || isDir)
                    continue;
                bool encrypt = TestItemFlag(data->flags, TreeItemFlags::Encrypt);
                enableEncrypt |= !(encrypt);
                enableDecrypt |= (encrypt);
                enableExclude |= true;
                if (!encryptionChecked || (enableEncrypt && enableDecrypt) && enableExclude)
                    break;
            }

            if (encryptionChecked)
            {           
                encryptButton->Enable(enableEncrypt);
                decryptButton->Enable(enableDecrypt);
            }
            else
            {
                encryptButton->Enable(false);
                decryptButton->Enable(false);
            }
            includeExcludeButton->Enable(enableExclude);
        }
    }
}

void ExportDialog::UpdateFileButtons()
{
    ExportDialogTreeList * activeTree = dynamic_cast<ExportDialogTreeList *>(filesNotebook->GetPage(filesNotebook->GetSelection()));
    UpdateFileButtons(activeTree);
}

void ExportDialog::OnPageChanged(wxCommandEvent& event)
{
    UpdateFileButtons();
    wxWindow * active = dynamic_cast<wxWindow *>(filesNotebook->GetPage(filesNotebook->GetSelection()));
    if (active)
        active->SetFocus();
}

namespace {
    void GetAddedAndRemoved(const wxArrayTreeItemIds & old, const wxArrayTreeItemIds & current, 
                std::vector<wxTreeItemId> & added, std::vector<wxTreeItemId> & removed)
    {
        added.clear();
        removed.clear();
        for (size_t i = 0; i < old.GetCount(); ++i)
        {
            bool found = false;
            for (size_t j = 0; j < current.GetCount(); ++j)
            {
                if (old[i] == current[j])
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                removed.push_back(old[i]);
        }
        for (size_t j = 0; j < current.GetCount(); ++j)
        {
            bool found = false;
            for (size_t i = 0; i < old.GetCount(); ++i)
            {
                if (old[i] == current[j])
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                added.push_back(current[j]);
        }
    }
}

void ExportDialog::OnFilesSelectionChanged(wxCommandEvent& event)
{
    if (skipSelectionChangedHandler || !filesNotebook)
        return;

    ExportDialogTreeList * activeTree = dynamic_cast<ExportDialogTreeList *>(filesNotebook->GetPage(filesNotebook->GetSelection()));
    if (!activeTree)
        return;

    // any recursive changes are automated
    skipSelectionChangedHandler = true;

    wxArrayTreeItemIds selectedIds;
    std::vector<wxTreeItemId> added, removed;
    size_t numSelected = activeTree->GetSelections(selectedIds);

    if (numSelected == 1)
    {
        activeTree->ApplyCallbacks(selectedIds.Item(0), &ExportDialogTreeList::SelectNode, &ExportDialogTreeList::SelectNode);
    }
    else if (numSelected  > 1)
    {
        GetAddedAndRemoved(cachedSelectedIds, selectedIds, added, removed);

        for (std::vector<wxTreeItemId>::iterator it = removed.begin(); it != removed.end(); ++it)
        {
            wxTreeItemId parent = activeTree->GetItemParent(*it);
            while (parent.IsOk() && activeTree->IsSelected(parent))
            {
                // selectitem is a toggle if more than one, so selecting something already selected turns it off
                activeTree->SelectItem(parent, NULL, false);
                parent = activeTree->GetItemParent(parent);
            }
            activeTree->UnselectAllChildren(*it);
        }

        for (std::vector<wxTreeItemId>::iterator it = added.begin(); it != added.end(); ++it)
        {
            activeTree->ApplyCallbacks(*it, &ExportDialogTreeList::SelectNode, &ExportDialogTreeList::SelectNode);
        }
    }

    skipSelectionChangedHandler = false;
    UpdateFileButtons(activeTree);
}

void ExportDialog::ReportRemoteDebugErrors()
{
    if (!encryptionCheckbox->IsChecked())
        return;
    
    std::string passErr = checkPasswordRules(debugPassword->GetValue().c_str());
    if (!passErr.empty())
    {
        AppendErrorText(passErr);
        debugPassword->SetBackgroundColour(pink);
    }
    else
    {
        debugPassword->SetBackgroundColour(*wxWHITE);
    }
    if (debugPassVerify->IsEmpty())
    {
        AppendErrorText("Remote debug password verification is required for encrypted programs.");
        debugPassVerify->SetBackgroundColour(pink);
    }
    else
    {
        debugPassVerify->SetBackgroundColour(*wxWHITE);
    }
    if (numErrors > 0)
        return; // don't bother nagging they aren't equal if one is empty
    
    if (debugPassword->GetValue() != debugPassVerify->GetValue())
    {
        AppendErrorText("Remote debug password and verification do not match. Try again.");
        debugPassword->SetBackgroundColour(pink);
        debugPassVerify->SetBackgroundColour(pink);
    }
    else
    {
        debugPassword->SetBackgroundColour(*wxWHITE);
        debugPassVerify->SetBackgroundColour(*wxWHITE);
    }
}

void ExportDialog::SaveWindowSettings()
{
}
