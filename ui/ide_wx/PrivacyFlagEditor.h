#pragma once

#include "UnisonFramework.h"
#include <IconSupport.h>
#include "include/primitives.h"
#include "treelistctrl.h"

class PrivacyFlagView;
class UTL_LimitStruct;
class UUT_Block;
class BaseSymbol;

class PrivacyTreeItemData : public wxTreeItemData
{
public:
    PrivacyTreeItemData(ev_type theType = EV_NOTHING, BaseSymbol* baseSym = nullptr, UUT_Block* block = nullptr, UTL_LimitStruct* limitStruct = nullptr)
        : myType(theType)
        , symPtr(baseSym)
        , blockPtr(block)
        , limitStructPtr(limitStruct)
    {
    }
    ~PrivacyTreeItemData() {}

    bool             IsValidNode() const { return (symPtr || blockPtr || limitStructPtr); }
    BaseSymbol*      GetBaseSymbolPtr() const { return symPtr; }
    UUT_Block*       GetBlockPtr() const { return blockPtr; }
    UTL_LimitStruct* GetLimitStructPtr() const { return limitStructPtr; }
    ev_type          GetType() const { return myType; }
    void             SetUserPrivacy(stgcore::Privacy privacy);
    stgcore::Privacy GetUserPrivacy() const;
    // LimitStructs based on CSV should have empty privacy string, 
    // so as an odd-ball, have a function look up UserPrivacyStrings
    std::string GetUserPrivacyString() const;
    stgcore::Privacy GetDerivedPrivacy() const;
    std::string GetDerivationTrail() const;

private:
    PrivacyTreeItemData() {}
    BaseSymbol*      symPtr;
    UUT_Block*       blockPtr;      
    UTL_LimitStruct* limitStructPtr; 
                                     // type used for folders to find children base symbols for deletion
    ev_type myType;
};

class PrivacyFlagTree  : public wxTreeListCtrl
{
private:
    ewView *view;
    wxArrayInt imageMap;
    wxArrayTreeItemIds cachedSelectedIds;
    // std::less (used by std::set) won't work with wxTreeItemId
    // We could create a compare function, but just use the void* inside wxTreeItemId
    // in the set as void* works with std::less
    std::set<void *> newlyAddedItems;

    // Traverse tree from node and apply callback functions
    // most callbacks use other information (icons and such), so they need the pointer...
    void ApplyCallbacks(wxTreeItemId node,
                        std::function<void (PrivacyFlagTree *, const wxTreeItemId &)> branchcallback,
                        std::function<void (PrivacyFlagTree *, const wxTreeItemId &)> leafcallback);
public:
    PrivacyFlagTree(): wxTreeListCtrl() {view = NULL;}
    PrivacyFlagTree(ewView* vw, wxWindow *parent, wxWindowID id = -1,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTR_DEFAULT_STYLE,
               const wxValidator &validator = wxDefaultValidator,
               const wxString& name = wxTreeListCtrlNameStr );
    ~PrivacyFlagTree() {}
    void SelectNode(const wxTreeItemId & node);
    void OnUpdate();
    void UpdateTreeItemList();
    wxTreeItemId GetNextItem(wxTreeItemId item);
    wxTreeItemId GetChildWithLabel(wxTreeItemId item, const std::string& label);
    void UpdateTreeItemData();
    bool         IsValidDeviceSetup(BaseSymbol * bs);
    wxTreeItemId AddBaseSymbolItem(wxTreeItemId & objectFolder, const std::string& label, BaseSymbol * bs);
    wxTreeItemId AddTestBlockItem(wxTreeItemId & objectFolder, const std::string& label, size_t index, UUT_Block * blPtr);
    wxTreeItemId AddLimitStructItem(wxTreeItemId & objectFolder, const std::string& label, size_t index, UTL_LimitStruct * lsPtr);
    void UpdateItem(wxTreeItemId & item);
    void AddSimpleTypeBranch(wxTreeItemId& parentFolder, ev_type theType);
    void AddLimitTableBranch(wxTreeItemId& parentFolder);
    void AddLimitTables(wxTreeItemId& parentFolder, BaseSymbol** base_list, int numobj);    
    void AddTestGroupBranch(wxTreeItemId& parentFolder);
    void AddTestGroups(wxTreeItemId& parentFolder, BaseSymbol** base_list, int numobj);
    void AddObjectChildren(wxTreeItemId& parentFolder, BaseSymbol** base_list, int numobj,
                                            ev_type theType);
    virtual int OnCompareItems (const wxTreeItemId& item1, const wxTreeItemId& item2) override;
    bool SearchString(wxFindDialogEvent& event);
    void OnItemActivated(wxTreeEvent& event);

    friend class PrivacyFlagPanel;
};

class PrivacyFlagPanel : public UnisonPanel  
{ 
	  DECLARE_EVENT_TABLE()
private:

    wxRadioButton      *defaultRadioPublic, *defaultRadioPrivate;
    wxButton           *publicButton, *privateButton, *inheritButton;
    PrivacyFlagTree    *privacyTree;
    int                cacheSelectedDefaultRadioId;

protected:
    void SetToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay);

public:

    /** constructor
        @param vv  is the view this controls is linked to
        @param parentw  is the aui notebook tab in the editor farm
        @param pos  is the position (aui notbook will override this)
        @param size  is the size of the control (aui notbook will override this)
        @param style  is the window styles flag
    */
    PrivacyFlagPanel(ewView *vv, wxWindow *parentw, bool tooltipsEnable, signed int tooltipsDelay, const wxPoint& pos, const wxSize& size, signed int style);
    ~PrivacyFlagPanel();
    ewView *GetView() const { return(m_view);}
    PrivacyFlagTree *GetPrivacyTree() const { return (privacyTree); }
    void OnUpdate();

    void OnFocusWindow( wxFocusEvent & event); // focus 
    void OnFind(wxFindDialogEvent & event);

    void SetToolTipEnable(bool enable, signed int delay);

    /// let the internal notebook tell the aui manager that it has the focus
    void OnChildFocus(wxChildFocusEvent& event);

    void OnRadioButtonChange(wxCommandEvent& event);
    void OnPrivacyButtonClick(wxCommandEvent& event);
    void OnTreeSelectionChanged(wxCommandEvent& event);
    void UpdatePrivacyButtons();

    friend class PrivacyFlagView;
};

class PrivacyFlagView : public ewView
{
    DECLARE_DYNAMIC_CLASS(PrivacyFlagView )
 
private:
	  wxWindow     *m_parent;	 ///< pointer to the parent wxWindow object
	  wxPanel      *m_panel;		///< pointer to the composite parent

protected:

public:  
    PrivacyFlagView();
    virtual ~PrivacyFlagView();

    wxPanel *GetEditor() const { return(m_panel);}
    bool OnCreate(ewDocument *doc, signed int flags);
    void OnDraw(wxDC *dc);
    void OnUpdate( ewView *sender, wxObject *hint = (wxObject *) NULL);
    bool OnClose(bool deleteWindow = true);
    void OnFind(wxFindDialogEvent & event);

    void OnChangeFilename();

    virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
    virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
};


/** The ewDocument class can be used to model an application's object and 
		file-based data. It is part of the document/view framework, and cooperates 
		with the ewView, ewDocTemplate and ewDocManager classes.
 */
class PrivacyFlagDocument: public ewDocument
{
	  DECLARE_DYNAMIC_CLASS(PrivacyFlagDocument)
private:

protected: 

public:
    PrivacyFlagDocument();
    ~PrivacyFlagDocument();

    virtual bool OnSaveDocument(const wxString& filename);
    virtual bool OnOpenDocument(const wxString& filename);
    virtual bool IsModified(void) const;
    virtual void Modify(bool mod);

	virtual bool ShouldIBeOpen();

    virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored name

    virtual bool OnNewDocument(); 

    bool OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
                                        int16 message3, int16 message4, int16 message5);
};
