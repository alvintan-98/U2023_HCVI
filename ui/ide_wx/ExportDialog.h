#pragma once

#include <IdeFrame.h>
#include <queue>
#include <boost/filesystem.hpp>
#include "test_program/utils/ProgramFiles.h"
#include "test_program/utils/ExportManifest.h"
#include <future>
#include <boost/detail/bitmask.hpp>

namespace sttp = stgcore::TestProgram;

enum class TreeItemFlags
{
    NoFlags   = 0,
    Encrypt   = 1 << 1, // Encrypts the input (Even if already encrypted)
    Decrypt   = 1 << 2, // Decrypts the input before writing, can not be used with the Encrypt flag
    Directory = 1 << 3, // item is a directory
    Required  = 1 << 4,
    Additional= 1 << 5, // 
};
BOOST_BITMASK(TreeItemFlags);

// Provides basic flag check with the enum above
// Done this way due to the "enum class" not converting to bool
inline bool TestItemFlag(TreeItemFlags flags, TreeItemFlags flag)
{
    return (flags & flag) == flag;
}

class ExportDialogTreeItemData: public wxTreeItemData
{
    public:
        ExportDialogTreeItemData(const wxString & relPath = wxString(), TreeItemFlags flags = TreeItemFlags::NoFlags):
            relPath(relPath), flags(flags) {}
        ExportDialogTreeItemData(const wxString & relPath, stgcore::Encryption::StreamKey key, TreeItemFlags flags = TreeItemFlags::NoFlags):
            relPath(relPath), flags(flags), key(key) {}
        ~ExportDialogTreeItemData() {}

        TreeItemFlags flags;
        wxString relPath; // for easier filtering not requiring parents
        stgcore::Encryption::StreamKey key;
};

struct NodeInfo
{
    NodeInfo(ExportDialogTreeItemData * data, const wxTreeItemIdValue moveFromIdPtr = (wxTreeItemIdValue)NULL):
        fromId(moveFromIdPtr), data(data) {}
    wxTreeItemId fromId;
    // wxWidgets will call a delete on the TreeItemData, so no need to delete the data ptr 
    // as long as it gets stuffed into a TreeListCtrl node
    ExportDialogTreeItemData * data;
    private:
    NodeInfo();
};

class ExportDialog; // forward declaration

class ExportDialogTreeList: public wxTreeListCtrl
{
public:
    ExportDialogTreeList()
        : wxTreeListCtrl()
    {}

    ExportDialogTreeList(ExportDialog *parent, wxWindowID id = -1,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTR_DEFAULT_STYLE,
               const wxValidator &validator = wxDefaultValidator,
               const wxString& name = wxTreeListCtrlNameStr )
        : wxTreeListCtrl((wxWindow *)parent, id, pos, size, style, validator, name)
    {
        uncastedParent = parent;
    }

    virtual ~ExportDialogTreeList() {}

    wxTreeItemId FindItemOrPrevious (const wxTreeItemId& item, const wxString& str, wxTreeItemId & previousId);
    wxTreeItemId AddRoot (const wxString& text, 
                          int image = -1, int selectedImage = -1,
                          wxTreeItemData *data = NULL);
    void MoveSelectedNodes(ExportDialogTreeList * to, const wxArrayTreeItemIds& selections, 
                bool addEmptyDirs, bool delDanglingDirs, bool justDeleteAdditionals);
    void AddNode(const NodeInfo & info);
    void UnselectAll();
    // An amalgam of base class InsertItem and PrependItem (idPrevious !ok)
    wxTreeItemId InsertItem(const wxTreeItemId& parent, const wxTreeItemId& idPrevious, const wxString& text,
                             int image = -1, int selectedImage = -1, wxTreeItemData *data = NULL);

    // Traverse tree from node and apply callback functions
    // most callbacks use ExportDialog information (icons and such), so they need the pointer...
    void ApplyCallbacks(wxTreeItemId node,
                        std::function<void (ExportDialogTreeList *, const wxTreeItemId &)> branchcallback,
                        std::function<void (ExportDialogTreeList *, const wxTreeItemId &)> leafcallback);

    // possible callbacks on individual tree nodes
    void FilterNode(const wxTreeItemId & node);
    void SelectNode(const wxTreeItemId & node);
    void SetEncrypt(const wxTreeItemId & node);
    void RemoveEncrypt(const wxTreeItemId & node);
    void RefreshIcon(const wxTreeItemId & node);

    // queue of nodes to add
    bool ProcessAddQueue();
    std::queue<NodeInfo> addQueue;
    static const size_t processChunkSize;

private:
    // store correctly casted parent pointer
    ExportDialog * uncastedParent;

    void MarkNodeRequired(const wxTreeItemId & node);
};

enum class ExportMessageType
{
    info,
    warning,
    error      // :TODO: error will go away
};

class ExportDialog : public wxDialog 
{
protected:
  DECLARE_EVENT_TABLE()

private:

    enum class Activity
    {
        idle,
        gettingProgramFiles,
        buildingInitialTreeQueues,
        loadingTrees,
        gatheringExportData,
        exportingFiles,
    };

    // define controls which we need to perform actions on
    wxButton * includeExcludeButton, *encryptButton, *decryptButton;
    wxButton * clearSelectionsButton, *additionalFilesButton;
    wxButton * exportButton, *closeButton, *cancelButton;
    wxBitmapButton *outputFileButton, *transcriptFileButton, *selectButton;
    wxTextCtrl* outputPath, *transcriptPath;
    wxTextCtrl* debugPassword, *debugPassVerify;
    wxTextCtrl *fileSelectFilter;
    wxTextCtrl *logText;
    ExportDialogTreeList* includedFilesTreeList, * excludedFilesTreeList;
    wxListCtrl *remoteFilesListCtrl;
    wxCheckBox *tarballCheckbox, *encryptionCheckbox;
    wxAuiNotebook * filesNotebook;
    IdeFrame* m_parent;
    wxGauge * progressGauge;
    wxStaticText* activityText;

    //  Keep track of this specific box sizer because progressGauge and activityText are hidden until needed. Ex. Exporting a program
    //  When those variables are hidden, the box sizer does not resize under the hood when you re-size the window.
    //  When adding any additional progressbar hiding/showing, be sure to call rightOptionsSize->Layout() to force an update.
    wxBoxSizer* rightOptionsSizer;

    wxString actingFileFilter;
    bool skipSelectionChangedHandler;
    wxArrayTreeItemIds cachedSelectedIds;
    std::vector<sttp::ProgramFiles::ProgramFile>::iterator loadPfIter;
    Activity currentActivity;
    bool initializing;
    int numErrors, numWarnings;
    int activityStartSize;
    int numIncludedFiles;
    // stopExport, numExportedFiles, exportMessages
    // must always be mutex locked as they are accessed by the export thread and
    // dialog thread
    std::mutex expMutex;
    bool stopExport;
    int numExportedFiles;
    std::queue<std::pair<std::string, ExportMessageType> >exportMessages;

    std::future<void> voidFuture;
    std::future<bool> boolFuture;
    std::future<std::string> registerFuture;
    std::future<sttp::ProgramFiles> progFileFuture;
    sttp::ExportManifest exportManifest;
    sttp::ProgramFiles foundProgramFiles;
    sttp::ExportManifest loadManifest;

    void UpdateFileButtons(ExportDialogTreeList * activeTreeList);
    void UpdateFileButtons();
    int GetExportLogPage();
    void EnableUserControls(bool enable = true);
    void ProcessExportMsgQueue(int chunkSize = -1);
    void AddProgramFile(std::vector<sttp::ProgramFiles::ProgramFile> & files, const ExportDialogTreeList * tree, 
                                  const wxTreeItemId & node, bool isExcluded);
    void AppendErrorText(const std::string & err);
    void AddExportSummary();
    bool GatherData(sttp::ExportManifest & man);
    // DON'T begin busy cursor in OnIdle! It ends up calling OnIdle recursively....GTK/wx bug
    void SetCurrentActivity(const Activity & newActivity, bool startBusyCursor = false);
    void DestroyExportLog();
    void PulseGauge();

    void LoadManifest();
    void FinishExport();
    void SetIdleState();
    void ReportRemoteDebugErrors();

public:
    ExportDialog(IdeFrame*       parent,
                 wxWindowID      id,
                 const wxString& title,
                 const wxPoint&  pos   = wxDefaultPosition,
                 const wxSize&   size  = wxSize(800, 700),
                 signed int      style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER,
                 const wxString& name  = "Export test program");
    ~ExportDialog(){};

    void OnIdle(wxIdleEvent &event);
    void SaveWindowSettings(); // store the window position and size for later use
    // dialog event handlers - event handlers are not virtual.
    void OnFileButtonClicked(wxCommandEvent& event);
    void OnSelectButtonClick(wxCommandEvent& event);
    void OnOutputButtonClick(wxCommandEvent& event);
    void OnCheck(wxCommandEvent& event);
    void OnClose(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);
    void OnExport(wxCommandEvent& event);
    void OnPageChanged(wxCommandEvent& event);
    void OnFilesSelectionChanged(wxCommandEvent& event);
    void ClearSelections(wxCommandEvent& event);
    bool IsEncryptionVisible(const ExportDialogTreeList * tree);
    const wxString * GetFileFilterPtr() { return &actingFileFilter; }
    bool ProcessFileChunk();
    bool Initializing() { return initializing; }
    bool ContinueExport();
    void QueueExportMessage(const std::string & msg, const ExportMessageType & type);
    void IncreaseExportedFileCount(); 

    void OnGetProgramFiles(wxCommandEvent& event);
    void OnBuildInitialTreeQueues(wxCommandEvent& event);
    void OnLoadTrees(wxCommandEvent& event);
    void OnGatherExportData(wxCommandEvent &event);
    void OnRegisterProgram(wxCommandEvent &event);
    void OnExportProgram(wxCommandEvent &event);
    void StartEvent(WXTYPE eventType);

    static const int emptyIconIdx;
    static const int encryptIconIdx;
    static const int notEncryptIconIdx;
};
