#include "PrivacyFlagEditor.h"
#include "UTL_LimitTable.h"
#include "IdeFrame.h"
#include <TestProg.hxx>
#include "TestEditor.h"
#include "PrivacyEnum.h"
#include "UTL_LimitTable.h"
#include "encryption/EncryptionInterface.h"

void PrivacyTreeItemData::SetUserPrivacy(stgcore::Privacy privacy)
{
    if (blockPtr)
        return blockPtr->SetUserPrivacy(privacy);
    else if (limitStructPtr)
    {
        return limitStructPtr->SetUserPrivacy(privacy);
    }
    else if (symPtr)
        return symPtr->SetUserPrivacy(privacy);

    wxLogError("PrivacyFlagEditor error, item data has no valid pointer");
}

stgcore::Privacy PrivacyTreeItemData::GetUserPrivacy() const
{
    if (blockPtr)
        return blockPtr->GetUserPrivacy();
    else if (limitStructPtr)
        return limitStructPtr->GetUserPrivacy();
    else if (symPtr)
        return symPtr->GetUserPrivacy();
    wxLogError("PrivacyFlagEditor error, item data has no valid pointer");
    return stgcore::Privacy::Public; // should never happen
}

std::string PrivacyTreeItemData::GetUserPrivacyString() const
{
    if (blockPtr)
        return stgcore::to_string(blockPtr->GetUserPrivacy());
    else if (limitStructPtr)
        return stgcore::to_string(limitStructPtr->GetUserPrivacy());
    else if (symPtr)
        return stgcore::to_string(symPtr->GetUserPrivacy());
    wxLogError("PrivacyFlagEditor error, item data has no valid pointer");
    return "Public"; // should never happen
}

stgcore::Privacy PrivacyTreeItemData::GetDerivedPrivacy() const
{
    if (blockPtr)
        return blockPtr->GetDerivedPrivacy();
    else if (limitStructPtr)
        return limitStructPtr->GetDerivedPrivacy();
    else if (symPtr)
        return symPtr->GetDerivedPrivacy();
    wxLogError("PrivacyFlagEditor error, item data has no valid pointer");
    return stgcore::Privacy::Public; // should never happen
}

std::string PrivacyTreeItemData::GetDerivationTrail() const 
{
    std::vector<const char*> ptrTrail;
    if (blockPtr)
        ptrTrail = blockPtr->GetDerivedPrivacyTrail();
    else if (limitStructPtr)
        ptrTrail = limitStructPtr->GetDerivedPrivacyTrail();
    else if (symPtr)
        ptrTrail = symPtr->GetDerivedPrivacyTrail();

    std::stringstream trailss;
    for (std::vector<const char*>::reverse_iterator it = ptrTrail.rbegin(); it != ptrTrail.rend(); ++it)
        trailss << " <- " << *it;
    
    return trailss.str();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  PrivacyFlagTree
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
PrivacyFlagTree::PrivacyFlagTree(ewView* vw, wxWindow* parent, wxWindowID id,
                                 const wxPoint&     pos,
                                 const wxSize&      size,
                                 signed int         style,
                                 const wxValidator& validator,
                                 const wxString&    name)
    : wxTreeListCtrl(parent, id, pos, size, style, validator, name)
{
    cachedSelectedIds.Clear();
    view = vw;
    AddColumn(_T("Object"));
    SetColumnEditable(0, false);
    SetColumnAlignment(0, wxALIGN_LEFT);
    SetColumnWidth(0, 350); // autosize with resize event handler?

    // indent is the number of pixels the children are indented relative to
    // the parents position. SetIndent() also redraws the control
    // immediately.
    SetIndent(1);

    AddColumn(_T("Programmed Privacy"));
    SetColumnEditable(1, false);
    SetColumnAlignment(1, wxALIGN_LEFT);
    SetColumnWidth(1, 160); // autosize with resize event handler?

    AddColumn(_T("Effective Privacy"));
    SetColumnEditable(2, false);
    SetColumnAlignment(2, wxALIGN_LEFT);
    SetColumnWidth(2, 650); // autosize with resize event handler?

    wxImageList* imagelist = new wxImageList(16, 16, true);
    imageMap.Clear();
    imageMap.Alloc(MINI_LAST_VALID + 1); // allocate space for all possible

    for (int mini = 0; mini <= MINI_LAST_VALID; mini++)
    {
        int index = imagelist->Add(wxBitmap(mini2xpm(mini)));
        imageMap.Insert(index, mini);
    }
    SetImageList(imagelist);
}

void PrivacyFlagTree::OnUpdate()
{
    UpdateTreeItemList();
}

void PrivacyFlagTree::UpdateTreeItemList()
{
    wxTreeItemId rootx;
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
    {
        // This is a list of items seen in this update
        newlyAddedItems.clear();

        // Get the wxTree control root. If we don't have one, then we'll create it.
        rootx = GetRootItem();
        if (!rootx.IsOk())
            rootx = AddRoot("Test Program"); // this will be hidden.
        newlyAddedItems.insert(rootx.m_pItem);

        for (int loop = EV_NOTHING; loop < EV_END_VALUES; loop++)
        {
            switch ((ev_type)loop)
            {
            case EV_LEVELS:
            case EV_SPEC:
            case EV_TEST_OPTIONS: // opvar
            case EV_SHMOO:
            case EV_MASK:
            case EV_AXIS:
            case EV_UWAVEFORM_TABLE:
            case EV_MARGIN:
            case EV_PAT_SETUP:
            case EV_FUNCTION_CALL:
            case EV_APPL_LIB:
            case EV_SHARED_SUBFLOW:
            case EV_CTESTGROUP:
            case EV_DEVICE_SETUP:
                AddSimpleTypeBranch(rootx, (ev_type)loop);
                break;
            case EV_TESTGROUP:
                AddTestGroupBranch(rootx);
                break;
            case EV_LIMIT_TABLE:
                AddLimitTableBranch(rootx);
                break;
            default:
                break;
            }
        }

        // Delete any items that are in the tree that weren't
        // needed in this update.
        wxTreeItemId           next = GetRootItem();
        wxTreeItemId           parent;
        std::list<wxTreeItemId> itemsToDelete;
        do
        {
            if ((newlyAddedItems.count(next.m_pItem) == 0) && // next wasn't added
                parent.IsOk() && // only root has NULL parent
                (newlyAddedItems.count(parent.m_pItem) != 0)) // only queue child if parent will not queue
                itemsToDelete.push_back(next);
            next = GetNextItem(next);
            parent = GetItemParent(next);
        } while (next.IsOk());
        for (auto item : itemsToDelete)
            Delete(item); // delete will delete children, too (why we check parents above)

        UpdateTreeItemData(); // Refresh the data in each node
    }
    SortChildren(rootx);
    Expand(rootx);
}

wxTreeItemId PrivacyFlagTree::GetNextItem(wxTreeItemId item)
{
    wxTreeItemIdValue cookie;
    wxTreeItemId      next = GetFirstChild(item, cookie);
    if (next.IsOk())
        return next;
    next = GetNextSibling(item);
    if (next.IsOk())
        return next;

    wxTreeItemId parent = GetItemParent(item);
    do
    {
        next = GetNextSibling(parent);
        if (next.IsOk())
            return next;
        parent = GetItemParent(parent);
    } while (parent.IsOk());
    return wxTreeItemId();
}

wxTreeItemId PrivacyFlagTree::GetChildWithLabel(wxTreeItemId item, const std::string& label)
{
    wxTreeItemIdValue cookie;
    wxTreeItemId      next = GetFirstChild(item, cookie);
    while (next.IsOk())
    {
        if (GetItemText(next) == label)
            return next;
        next = GetNextChild(item, cookie);
    }
    return wxTreeItemId();
}

void PrivacyFlagTree::UpdateTreeItemData()
{
    wxTreeItemId next = GetRootItem();
    if (next.IsOk())
    {
        do
        {
            UpdateItem(next);
            next = GetNextItem(next);
        } while (next.IsOk());
    }
}
bool PrivacyFlagTree::IsValidDeviceSetup(BaseSymbol* bs)
{
    UNO_DeviceSetup* deviceSetupObject = nullptr;
    try
    {
        deviceSetupObject = static_cast<UNO_DeviceSetup*>(bs);
        if (!deviceSetupObject)
            return false;
    }
    catch (std::exception&)
    {
        return false;
    }

    bool rval = true;
    UUT_Block* blockObject = deviceSetupObject->GetBlock();
    // If DeviceSetup does not contain a parent block, it is standalone.  Display it
    if (!blockObject)
        rval = true;
    else if (!blockObject->GetIsSureTest()) // If DeviceSetup has a parent block and is NOT a SureTest, don't display it
        rval = false;

    return rval;
}

// caller must have the shmlock
wxTreeItemId PrivacyFlagTree::AddBaseSymbolItem(wxTreeItemId& objectFolder, const std::string& label, BaseSymbol* bs)
{
    wxTreeItemId rval = GetChildWithLabel(objectFolder, label);
    if (!rval.IsOk() && bs)
    {
        ev_type theType = bs->GetType();
        int     mini    = ev_type2mini(theType, bs->GetDerivedPrivacy());
        rval            = AppendItem(objectFolder, label.c_str(), imageMap.Index(mini), -1, new PrivacyTreeItemData(theType, bs, nullptr, nullptr));
    }
    if (rval.IsOk())
        newlyAddedItems.insert(rval.m_pItem);
    return rval;
}

// caller must have the shmlock
wxTreeItemId PrivacyFlagTree::AddTestBlockItem(wxTreeItemId& objectFolder, const std::string& label, size_t index, UUT_Block* blPtr)
{
    wxTreeItemId rval = GetChildWithLabel(objectFolder, label);
    if (!rval.IsOk() && blPtr)
    {
        int mini = ev_type2mini(EV_TESTGROUP, blPtr->GetDerivedPrivacy());
        // Don't use Append here as blocks need to stay in order and adding/renaming the new one needs to be in the proper order.
        rval     = InsertItem(objectFolder, index, label.c_str(), imageMap.Index(mini), -1, 
                                new PrivacyTreeItemData(EV_TESTGROUP, nullptr, blPtr, nullptr));
    }
    if (rval.IsOk())
        newlyAddedItems.insert(rval.m_pItem);
    return rval;
}

// caller must have the shmlock
wxTreeItemId PrivacyFlagTree::AddLimitStructItem(wxTreeItemId& objectFolder, const std::string& label, 
                                                 size_t index, UTL_LimitStruct* lsPtr)
{
    wxTreeItemId rval = GetChildWithLabel(objectFolder, label);
    if (!rval.IsOk() && lsPtr)
    {
        int mini = ev_type2mini(EV_LIMIT_STRUCT, lsPtr->GetDerivedPrivacy());
        // Don't use Append here to keep structs in same order as LimitTable to make it easier for user to compare/manage
        rval     = InsertItem(objectFolder, index, label.c_str(), imageMap.Index(mini), -1, 
                                new PrivacyTreeItemData(EV_LIMIT_STRUCT, nullptr, nullptr, lsPtr));
    }
    if (rval.IsOk())
    {
        newlyAddedItems.insert(rval.m_pItem);
    }
    return rval;
}

void PrivacyFlagTree::UpdateItem(wxTreeItemId& item)
{
    PrivacyTreeItemData* itemData = static_cast<PrivacyTreeItemData*>(GetItemData(item));
    if (itemData && itemData->IsValidNode())
    {
        // main column image
        int mini = ev_type2mini(itemData->GetType(), itemData->GetDerivedPrivacy());
        SetItemImage(item, imageMap.Index(mini));

        // Programmed Privacy
        SetItemText(item, 1, itemData->GetUserPrivacyString().c_str());

        // Effective Privacy
        stringstream ss;
        ss << stgcore::to_string(itemData->GetDerivedPrivacy()) << itemData->GetDerivationTrail();
        SetItemText(item, 2, ss.str().c_str());
        if (stgcore::Privacy::Private == itemData->GetDerivedPrivacy())
            SetItemImage(item, 2, imageMap.Index(MINI_12x12_LOCK));
        else
            SetItemImage(item, 2, imageMap.Index(MINI_UNLOCK));
    }
}

void PrivacyFlagTree::AddObjectChildren(wxTreeItemId& parentFolder, BaseSymbol** base_list, int numobj,
                                        ev_type theType)
{
    for (int nn = 0; nn < numobj; nn++)
    {
        BaseSymbol* bs = base_list[nn];
        if (bs != NULL && bs->GetDisplayName())
        {
            // returns shared flow node name if EV_FLOWNODE/EV_UTEST/EV_CTEST
            std::string name = bs->GetDisplayName();
            if (!name.empty())
            {
                ev_type bsType = bs->GetType();
                if (bsType == EV_DEVICE_SETUP && !IsValidDeviceSetup(bs))
                    continue;

                AddBaseSymbolItem(parentFolder, name, bs);
            }
        }
    }
}

void PrivacyFlagTree::AddSimpleTypeBranch(wxTreeItemId& parentFolder, ev_type theType)
{
    int numobj = TR_GetNumOfNames(theType, NULL, NULL, true);
    if (numobj > 0)
    {
        BaseSymbol** base_list = new BaseSymbol*[numobj];
        memset(base_list, 0, sizeof(BaseSymbol*) * numobj);

        numobj = EV_GetObjectPtrList(base_list, numobj, theType, NULL, true);
        if (numobj > 0)
        {
            std::string     typeString   = (const char*)ewGetDisplayTypeName(theType);
            wxTreeItemId objectFolder = GetChildWithLabel(parentFolder, typeString);
            if (!objectFolder.IsOk())
                objectFolder = AppendItem(parentFolder, typeString, -1, -1, new PrivacyTreeItemData(theType));
            newlyAddedItems.insert(objectFolder.m_pItem);
            AddObjectChildren(objectFolder, base_list, numobj, theType);
            SortChildren(objectFolder);
        }
        delete[] base_list;
    }
}

void PrivacyFlagTree::AddLimitTableBranch(wxTreeItemId& parentFolder)
{
    int numobj = TR_GetNumOfNames(EV_LIMIT_TABLE, NULL, NULL, true);
    if (numobj > 0)
    {
        BaseSymbol** base_list = new BaseSymbol*[numobj];
        memset(base_list, 0, sizeof(BaseSymbol*) * numobj);

        numobj = EV_GetObjectPtrList(base_list, numobj, EV_LIMIT_TABLE, NULL, true);
        if (numobj > 0)
        {
            std::string     typeString   = (const char*)ewGetDisplayTypeName(EV_LIMIT_TABLE);
            wxTreeItemId objectFolder = GetChildWithLabel(parentFolder, typeString);
            if (!objectFolder.IsOk())
                objectFolder = AppendItem(parentFolder, typeString, -1, -1, new PrivacyTreeItemData(EV_LIMIT_TABLE));
            newlyAddedItems.insert(objectFolder.m_pItem);
            AddLimitTables(objectFolder, base_list, numobj);
            SortChildren(objectFolder);
        }
        delete[] base_list;
    }
}

void PrivacyFlagTree::AddLimitTables(wxTreeItemId& parentFolder, BaseSymbol** base_list, int numobj)
{
    for (int nn = 0; nn < numobj; nn++)
    {
        BaseSymbol* bs = base_list[nn];
        if (bs != NULL && bs->GetDisplayName())
        {
            // returns shared flow node name if EV_FLOWNODE/EV_UTEST/EV_CTEST
            wxString name = bs->GetDisplayName();

            if (!name.IsEmpty())
            {
                UTL_LimitTable* limTablePtr = dynamic_cast<UTL_LimitTable*>(bs);
                if (limTablePtr)
                {
                    wxTreeItemId limTableItem = AddBaseSymbolItem(parentFolder, limTablePtr->GetDisplayName(), bs);
                    if (limTableItem.IsOk())
                    {
                        int numGroups = limTablePtr->GetNumGroups();
                        size_t treeIdx = 0;
                        for (int group = 0; group < numGroups; ++group)
                        {
                            int numLimits = limTablePtr->GetNumLimits(group);
                            for (int lim = 0; lim < numLimits; ++lim)
                            {
                                UTL_LimitStruct* limStructPtr = limTablePtr->GetLimit(group, lim);
                                // deleting mid-table keeps num limits the same, but inserts a nullptr as the struct ptr
                                if (limStructPtr != nullptr)
                                {
                                    AddLimitStructItem(limTableItem, to_string(limStructPtr->GetTestNumber()), treeIdx, limStructPtr);
                                    ++treeIdx;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void PrivacyFlagTree::AddTestGroupBranch(wxTreeItemId& parentFolder)
{
    int numobj = TR_GetNumOfNames(EV_TESTGROUP, NULL, NULL, true);
    if (numobj > 0)
    {
        BaseSymbol** base_list = new BaseSymbol*[numobj];
        memset(base_list, 0, sizeof(BaseSymbol*) * numobj);

        numobj = EV_GetObjectPtrList(base_list, numobj, EV_TESTGROUP, NULL, true);
        if (numobj > 0)
        {
            const std::string typeString   = (const char*)ewGetDisplayTypeName(EV_TESTGROUP);
            wxTreeItemId objectFolder = GetChildWithLabel(parentFolder, typeString);
            if (!objectFolder.IsOk())
                objectFolder = AppendItem(parentFolder, typeString, -1, -1, new PrivacyTreeItemData(EV_TESTGROUP));
            newlyAddedItems.insert(objectFolder.m_pItem);
            AddTestGroups(objectFolder, base_list, numobj);
            SortChildren(objectFolder);
        }
        delete[] base_list;
    }
}

void PrivacyFlagTree::AddTestGroups(wxTreeItemId& parentFolder, BaseSymbol** base_list, int numobj)
{
    for (int nn = 0; nn < numobj; nn++)
    {
        BaseSymbol* bs = base_list[nn];
        if (bs != NULL && bs->GetDisplayName())
        {
            // returns shared flow node name if EV_FLOWNODE/EV_UTEST/EV_CTEST
            const std::string name = bs->GetDisplayName();

            if (!name.empty())
            {
                wxTreeItemId testItem = AddBaseSymbolItem(parentFolder, name, bs);
                if (testItem.IsOk())
                {
                    EVO_SharedFlowNode* nodePtr = dynamic_cast<EVO_SharedFlowNode*>(bs);
                    if (nodePtr && nodePtr->IsTestGroup())
                    {
                        UTL_UTest* testPtr = nodePtr->GetTestGroupExecObj();
                        if (testPtr)
                        {
                            int numBlocks = testPtr->GetNumBlocks(false);
                            for (int i = 0; i < numBlocks; ++i)
                            {
                                UUT_Block* blPtr = testPtr->GetBlock(i);
                                if (blPtr)
                                    AddTestBlockItem(testItem, blPtr->GetTitle(), i, blPtr);
                            }
                        }
                    }
                }
            }
        }
    }
}
// sorting
// this function is called to compare 2 items and should return -1, 0
// or +1 if the first item is less than, equal to or greater than the
// second one. The base class version performs alphabetic comparaison
// of item labels (GetText)
int PrivacyFlagTree::OnCompareItems(const wxTreeItemId& item1, const wxTreeItemId& item2)
{
    if (item1.IsOk() && item2.IsOk())
    {
        const char* s1 = GetItemText(item1).c_str();
        const char* s2 = GetItemText(item2).c_str();
        if (s1 == NULL && s2 == NULL)
            return 0;
        if (s1 == NULL)
            return 1; // This stuff makes the
        if (s2 == NULL)
            return -1; // empty and NULL strings get
        if (s1[0] == '\0' && s2[0] == '\0')
            return 0; // put at the bottom of the list
        if (s1[0] == '\0')
            return 1; //  a VG special.  6-26-02
        if (s2[0] == '\0')
            return -1;
        char* Ls1 = NULL; /* Local copies of strings */
        char* Ls2 = NULL;
        /* Now check that s1 and s2 have strlen > 0 */
        int Len_s1 = strlen(s1);
        int Len_s2 = strlen(s2);
        if (Len_s1 == 0)
            return (-1); /* don't crash if no length */
        if (Len_s2 == 0)
            return (1);
        /* make local copies of the strings with pad  */
        /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
        if (Ls1 = (char*)malloc(Len_s1 + 5 + 1))
        {
            strcpy(Ls1, s1);
        }
        else
        {
            fprintf(stderr, "Malloc failed !! out of memory\n");
            return (0);
        }
        if (Ls2 = (char*)malloc(Len_s2 + 5 + 1))
        {
            strcpy(Ls2, s2);
        }
        else
        {
            fprintf(stderr, "Malloc failed !! out of memory\n");
            return (0);
        }
        /* The malloc errors above should be handled better  */

        /* change the strings, add enough 0s to make the number MAXDIG long*/
        AddZerosBeforeNumber(Ls1);
        AddZerosBeforeNumber(Ls2);

        int return_int = strcmp(Ls1, Ls2);
        /* do standard strcmp on local strings */
        if (Ls1)
        {
            free(Ls1);
            Ls1 = NULL;
        } /* Free these babies */
        if (Ls2)
        {
            free(Ls2);
            Ls2 = NULL;
        }
        return return_int; /* return standard strcmp on local strings */
    }
    return (0);
}

void PrivacyFlagTree::SelectNode(const wxTreeItemId& node)
{
    if (!node.IsOk())
        return;
    if (!IsSelected(node))
        SelectItem(node, NULL, false);
}

void PrivacyFlagTree::ApplyCallbacks(wxTreeItemId                                               node,
                                     std::function<void(PrivacyFlagTree*, const wxTreeItemId&)> branchcallback,
                                     std::function<void(PrivacyFlagTree*, const wxTreeItemId&)> leafcallback)
{
    if (((branchcallback == NULL) && (leafcallback == NULL)) || !node.IsOk())
        return;
    if (HasChildren(node))
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId      child = GetFirstChild(node, cookie);
        while (child.IsOk())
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

bool PrivacyFlagTree::SearchString(wxFindDialogEvent& event)
{
    int evFlags = event.GetFlags();

    int flags = 0;
    if(!(event.GetFlags() & wxFR_WHOLEWORD)) flags |= wxTL_MODE_FIND_PARTIAL;
    if(!(event.GetFlags() & wxFR_MATCHCASE)) flags |= wxTL_MODE_FIND_NOCASE;
    if(event.GetFlags() & wxFR_DOWN) flags |= wxTL_MODE_NAV_FULLTREE;// find next

    int dir = (evFlags & TT_FR_DOWN) == 0 ;
    bool whole_word = ( evFlags & TT_FR_WHOLEWORD) != 0 ;
    bool csen = (evFlags & wxFR_MATCHCASE) != 0;
    bool wrap = (evFlags & TT_FR_WRAP) != 0;
    bool regex = (evFlags & TT_FR_REGEXP) != 0;

    wxTreeItemId selectedItem =  GetSelection();
    wxTreeItemId beginItem;
    wxEventType type = event.GetEventType();
    if( selectedItem.IsOk())
    {
        beginItem = selectedItem;
    }
    else
    {
        beginItem = GetRootItem();
    }

    wxTreeItemId foundItem = FindItemR (beginItem, event.GetFindString(), dir,
                                        whole_word, csen, wrap, regex, flags|wxTL_MODE_NAV_FULLTREE);

    if(!foundItem.IsOk())
    {
        wxBell();
        TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();
        wxString strInfo = "There are no more matches.";
        dlg->SetInfoString(strInfo);
    }
    else
    {
        EnsureVisible(foundItem);
        SelectItem(foundItem);
    }
    return(true);
}

void PrivacyFlagTree::OnItemActivated(wxTreeEvent & event)
{
    wxTreeItemId actId = event.GetItem();

    if (!actId.IsOk())
        return;

    wxTreeItemId root = GetRootItem();
    // LimitStruct & Test blocks can't be opened, but we want to open the parent Test or LimitTable
    // So if there is no base symbol, then try opening parent
    PrivacyTreeItemData* itemData = static_cast<PrivacyTreeItemData*>(GetItemData(actId));
    if (!itemData->GetBaseSymbolPtr()) // could be object type folder, a limit struct or test block
    {
        actId = GetItemParent(actId); // object folder will have root as parent
        if (!actId.IsOk() || actId == root)
        {
            event.Skip(true); // let 'basic' handler expand/collapse object folders
            return;
        }
    }

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(tryShmLock ) // is the semaphore avaliable?
    {
        // try to open the object activated
        wxString itemText = GetItemText(actId);
        BaseSymbol *what = TR_FindSymbol (itemText.c_str());

        if( what && what->GetType() != EV_NOTHING)
        {
            IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
            frame->SetCurrentObject(what);
            if(!what->AmIRegistered() && WindowID != 0)
            {
                what->Register();
            }
            ExamineObject ( what, NULL );// find a tool for a basesymbol in IdeFrame.cxx
            frame->SetCurrentObject(NULL);
            return;
        }
    }
}

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE(PrivacyFlagPanel, UnisonPanel)
    EVT_SET_FOCUS(PrivacyFlagPanel::OnFocusWindow) // who has the focus?
    EVT_FIND( wxID_ANY, PrivacyFlagPanel::OnFind)
    EVT_FIND_NEXT( wxID_ANY, PrivacyFlagPanel::OnFind)
    EVT_FIND_CLOSE(wxID_ANY, PrivacyFlagPanel::OnFind)
END_EVENT_TABLE()


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  PrivacyFlagView
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(PrivacyFlagView, ewView)

PrivacyFlagView::PrivacyFlagView()
    : ewView()
    , m_parent(NULL)
    , m_panel(NULL)
{
    SetViewName(wxT("Privacy"));
    Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( PrivacyFlagView::OnFind));
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( PrivacyFlagView::OnFind));
}

PrivacyFlagView::~PrivacyFlagView()
{
}

bool PrivacyFlagView::OnCreate(ewDocument* doc, signed int)
{
    bool       addpageselect    = false;
    bool       tooltips_enabled = true;
    signed int tooltip_delay    = 1000; // in ms

    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame && frame->GetSettings())
    {
        addpageselect    = frame->GetSettings()->GetBool("/Aui/AddPageSelect");
        tooltips_enabled = frame->GetShowToolTips(); // using the View->Tooltips menu that has been hooked up to the settings.
                                                     // GetSettings()->GetBool("/Appearance/ToolTips/Enable");
        tooltip_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
    }

    // 147751 MEM 2013-04-22 Per 141633 They don't want the Global Paths editor ending up in the consoles. The area is
    // too small and no one ever looks down there.
    wxAuiNotebook* editorfarm = (wxAuiNotebook*)wxWindow::FindWindowById(IDE_EDITORFARM);
    if (editorfarm && doc && frame)
    {
        m_panel = new PrivacyFlagPanel(this, editorfarm, tooltips_enabled, tooltip_delay, wxDefaultPosition, editorfarm->GetClientSize(), 0); // m_parent
        if (m_panel)
        {
            SetWindow(m_panel);
            wxString title;
            doc->GetPrintableName(title);
            editorfarm->AddPage(m_panel, title, addpageselect); // 147751 MEM 2013-04-22
            ChangeAuiBitmap(EwIconObject);

            if (frame->GetAui())
                frame->GetAui()->Update(); // and make sure its all done.

            return (true);
        }
    }
    return (false); // didnt work
}


void PrivacyFlagView::OnUpdate(ewView*, wxObject* hint)
{
    PrivacyFlagPanel* win = dynamic_cast<PrivacyFlagPanel*>(GetWindow());
    if (win)
    {
        win->OnUpdate();
    }
}


void PrivacyFlagView::OnFind(wxFindDialogEvent & event)
{
    PrivacyFlagPanel* win = dynamic_cast<PrivacyFlagPanel*>(GetWindow());
    if (win)
    {
        win->OnFind(event);
    }
}


bool PrivacyFlagView::OnClose(bool deleteWindow)
{
    if (!GetDocument()->Close())
        return (false);

    Activate(false);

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


///< for aui gui changes
void PrivacyFlagView::ChangeAuiTitle(const wxString& str)
{
    // lookup just wtf this things is...
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if (ctrl && GetWindow() != NULL)
    {
        int page = ctrl->GetPageIndex(m_panel);
        if (page >= 0)
        {
            ctrl->SetPageText(page, str);
        }
    }
}
void PrivacyFlagView::OnChangeFilename()
{
    PrivacyFlagDocument* adoc = (PrivacyFlagDocument*)GetDocument();
    if (adoc)
    {
        ChangeAuiTitle(adoc->GetFilename());
    }
}

void PrivacyFlagView::ChangeAuiBitmap(ewViewIcons whichicon) ///< for aui gui changes
{
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if (ctrl && GetWindow() != NULL)
    {
        int page = ctrl->GetPageIndex(m_panel);
        if (page >= 0)
        {
            wxBitmap m_bitmap = wxNullBitmap;
            switch (whichicon)
            {
            case EwIconObject:
                m_bitmap = wxBitmap(mini2xpm(MINI_EYE)); // tab_object_xpm );
                break;
            default: break;
            }
            if (!m_bitmap.IsOk())
                m_bitmap = wxArtProvider::GetBitmap(wxART_MISSING_IMAGE);
            ctrl->SetPageBitmap(page, m_bitmap);
        }
    }
}

void PrivacyFlagView::OnDraw(wxDC* dc)
{
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  PrivacyFlagPanel
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

PrivacyFlagPanel::PrivacyFlagPanel(ewView* vv, wxWindow* parentTab, bool tooltipEnable, signed int tooltipDelay,
                                   const wxPoint& pos, const wxSize& size, signed int style)
    : UnisonPanel(vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("PrivacyFlagPanel")))
{
    wxBoxSizer* mainSizer       = new wxBoxSizer(wxVERTICAL);
    mainSizer->AddSpacer(8);
    wxBoxSizer* globalPolicySizer = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText* stext = new wxStaticText(this, wxID_ANY,
                                           wxT("Default Privacy Policy"));
    defaultRadioPublic  = new wxRadioButton(this, wxID_ANY, "Public");
    defaultRadioPrivate = new wxRadioButton(this, wxID_ANY, "Private");
    stgcore::Privacy defPriv;
    {
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (UnisonCanAccessSharedMemory() && tryShmLock)
        {
            defPriv = EV_CURTP->GetPrivacyDefault();
        }
    }
    switch (defPriv)
    {
    case stgcore::Privacy::Private:
        cacheSelectedDefaultRadioId = defaultRadioPrivate->GetId();
        defaultRadioPrivate->SetValue(true);
        defaultRadioPublic->SetValue(false);
        break;
    case stgcore::Privacy::Public:
    default:
        cacheSelectedDefaultRadioId = defaultRadioPublic->GetId();
        defaultRadioPrivate->SetValue(false);
        defaultRadioPublic->SetValue(true);
        break;
    }
    Connect(defaultRadioPublic->GetId(), wxEVT_COMMAND_RADIOBUTTON_SELECTED,
            wxCommandEventHandler(PrivacyFlagPanel::OnRadioButtonChange), NULL, this);
    Connect(defaultRadioPrivate->GetId(), wxEVT_COMMAND_RADIOBUTTON_SELECTED,
            wxCommandEventHandler(PrivacyFlagPanel::OnRadioButtonChange), NULL, this);

    globalPolicySizer->Add(stext, wxSizerFlags(0).HorzBorder());
    globalPolicySizer->AddSpacer(16);
    globalPolicySizer->Add(defaultRadioPublic);
    globalPolicySizer->AddSpacer(8);
    globalPolicySizer->Add(defaultRadioPrivate);
    globalPolicySizer->AddSpacer(8);

    mainSizer->Add(globalPolicySizer);
    mainSizer->AddSpacer(8);

    privacyTree = new PrivacyFlagTree(vv, this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                      wxTR_HAS_BUTTONS | wxTR_HIDE_ROOT | wxTR_MULTIPLE | wxTR_FULL_ROW_HIGHLIGHT);

    privacyTree->Connect(privacyTree->GetId(), wxEVT_COMMAND_TREE_SEL_CHANGED,
                         wxCommandEventHandler(PrivacyFlagPanel::OnTreeSelectionChanged), NULL, this);
    privacyTree->Connect(privacyTree->GetId(), wxEVT_COMMAND_TREE_ITEM_ACTIVATED,
                           wxTreeEventHandler (PrivacyFlagTree::OnItemActivated), NULL, privacyTree);

    mainSizer->Add(privacyTree, wxSizerFlags(1).Expand());
    mainSizer->AddSpacer(4);

    wxBoxSizer* treePolicyButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    publicButton                      = new wxButton(this, wxID_ANY, wxT("Public"));
    publicButton->SetToolTip("Set privacy policy to Public for selected objects.");
    privateButton = new wxButton(this, wxID_ANY, wxT("Private"));
    privateButton->SetToolTip("Set privacy policy to Private for selected objects.");
    inheritButton = new wxButton(this, wxID_ANY, wxT("Inherit"));
    inheritButton->SetToolTip("Set privacy policy to be inherited from the parent for selected objects.");
    treePolicyButtonSizer->Add(publicButton);
    treePolicyButtonSizer->AddSpacer(8);
    treePolicyButtonSizer->Add(privateButton);
    treePolicyButtonSizer->AddSpacer(8);
    treePolicyButtonSizer->Add(inheritButton);
    Connect(publicButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
            wxCommandEventHandler(PrivacyFlagPanel::OnPrivacyButtonClick), NULL, this);
    Connect(privateButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
            wxCommandEventHandler(PrivacyFlagPanel::OnPrivacyButtonClick), NULL, this);
    Connect(inheritButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
            wxCommandEventHandler(PrivacyFlagPanel::OnPrivacyButtonClick), NULL, this);

    mainSizer->Add(treePolicyButtonSizer, wxSizerFlags(0).Center());
    mainSizer->AddSpacer(4);


    //////////////////////////////////////////////////////////////////
    //////////////////        Finish It        //////////////////////
    //////////////////////////////////////////////////////////////////
    SetSizerAndFit(mainSizer);
    SetMinSize(wxDefaultSize); // recover from fit
    SetToolTipEnable(tooltipEnable, tooltipDelay);
}

void PrivacyFlagPanel::OnFind(wxFindDialogEvent & event)
{
    wxEventType type = event.GetEventType();
    if( privacyTree && ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT ) )
    {
        if(privacyTree->SearchString(event))
        {
        }
        // we processed this so stop processing it
        event.Skip(false);
    }
}

void PrivacyFlagPanel::OnTreeSelectionChanged(wxCommandEvent& event)
{
    UpdatePrivacyButtons();
}

void PrivacyFlagPanel::UpdatePrivacyButtons()
{
    bool enableInherit = false;
    bool enablePrivate = false;
    bool enablePublic  = false;

    wxArrayTreeItemIds selectedIds;
    int numSelectedNodes = privacyTree->GetSelections(selectedIds);

    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        for (int i = 0; i < numSelectedNodes; ++i)
        {
            if (enableInherit && enablePrivate && enablePublic)
                break;
            PrivacyTreeItemData* data = static_cast<PrivacyTreeItemData*>(privacyTree->GetItemData(selectedIds[i]));
            if (data && data->IsValidNode())
            { 
                stgcore::Privacy userPriv = data->GetUserPrivacy();
                enableInherit |= (userPriv != stgcore::Privacy::Inherit);
                enablePublic |= (userPriv != stgcore::Privacy::Public);
                enablePrivate |= (userPriv != stgcore::Privacy::Private);
            }
        }
    }
    publicButton->Enable(enablePublic);
    privateButton->Enable(enablePrivate);
    inheritButton->Enable(enableInherit);
}

void PrivacyFlagPanel::OnRadioButtonChange(wxCommandEvent& event)
{
    if (cacheSelectedDefaultRadioId == event.GetId())
        return;

    if (!UnisonCanExecGhost() || UnisonCompileInProcess() || !UnisonCanAccessSharedMemory())
    {
        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

        wxString msg = wxT("Cannot change privacy values while the system is busy.");
        if (frame)
            frame->UnisonStatusText(msg);
        wxLogMessage(msg);
        
        // put it back
        if (cacheSelectedDefaultRadioId == defaultRadioPublic->GetId())
            defaultRadioPublic->SetValue(true);
        else
            defaultRadioPrivate->SetValue(true);
        
        return;
    }

    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)    
    {
        if (defaultRadioPublic->GetValue())
            EV_CURTP->SetPrivacyDefault(stgcore::Privacy::Public);
        else if (defaultRadioPrivate->GetValue())
            EV_CURTP->SetPrivacyDefault(stgcore::Privacy::Private);

        cacheSelectedDefaultRadioId = event.GetId();
    }
}

void PrivacyFlagPanel::OnPrivacyButtonClick(wxCommandEvent& event)
{
    wxArrayTreeItemIds selectedIds;
    if (!privacyTree)
        return;

    if (!UnisonCanExecGhost() || UnisonCompileInProcess() || !UnisonCanAccessSharedMemory())
    {
        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

        wxString msg = wxT("Cannot change privacy values while the system is busy.");
        if (frame)
            frame->UnisonStatusText(msg);
        wxLogMessage(msg);

        return;
    }

    int numSelectedNodes = privacyTree->GetSelections(selectedIds);
    stgcore::Privacy privClicked;
    if (event.GetId() == publicButton->GetId())
        privClicked = stgcore::Privacy::Public;
    else if (event.GetId() == privateButton->GetId())
        privClicked = stgcore::Privacy::Private;
    else
        privClicked = stgcore::Privacy::Inherit;

    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        for (size_t i = 0; i < numSelectedNodes; ++i)
        {
            wxTreeItemId item = selectedIds[i];
            if (item.IsOk())
            {
                PrivacyTreeItemData* data = static_cast<PrivacyTreeItemData*>(privacyTree->GetItemData(item));
                if (data && data->IsValidNode())
                    data->SetUserPrivacy(privClicked);
            }
        }
        UpdatePrivacyButtons();
        GetPrivacyTree()->UpdateTreeItemData();
    }
}

void PrivacyFlagPanel::OnChildFocus(wxChildFocusEvent& event)
{
    // wxLogMessage(wxT("AppLibWindow::OnChildFocus"));
    UnisonAuiChildFocusEvent(this);
    event.Skip(false);
}

void PrivacyFlagPanel::SetToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay)
{
    if (parent)
    {
        const wxWindowList children     = parent->GetChildren();
        int                num_children = children.GetCount();
        for (int ii = 0; ii < num_children; ii++)
        {
            SetToolTipEnable(children[ii], tooltipEnable, tooltipDelay);
        }

        wxToolTip* tip = parent->GetToolTip();
        if (tip)
        {
            tip->Enable(tooltipEnable);
            tip->SetDelay(tooltipDelay);
        }
    }
}
void PrivacyFlagPanel::SetToolTipEnable(bool tooltipEnable, signed int tooltipDelay)
{
    SetToolTipEnable(this, tooltipEnable, tooltipDelay);
}

PrivacyFlagPanel::~PrivacyFlagPanel()
{
}

void PrivacyFlagPanel::OnUpdate()
{
    if (privacyTree)
        privacyTree->OnUpdate();
}

void PrivacyFlagPanel::OnFocusWindow(wxFocusEvent& event)
{
    // tell the docmanager that this is the focused view
    ewView* viewx = GetView();
    if (viewx)
    {
        ewDocManager* edm = viewx->GetDocumentManager();
        if (edm)
        {
            edm->ActivateView(viewx, true);
        }
    }

    //tell the aui manager something happend with the focus
    UnisonAuiChildFocusEvent(this);
    event.Skip(false);
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  PrivacyFlagDocument
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(PrivacyFlagDocument, ewDocument)


PrivacyFlagDocument::PrivacyFlagDocument()
    : ewDocument()
{
}

PrivacyFlagDocument::~PrivacyFlagDocument()
{
}

bool PrivacyFlagDocument::ShouldIBeOpen()
{
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
        return false;
    return true;
}

bool PrivacyFlagDocument::OnClientMessage(void* client_obj_ptr, int16 message1, int16 message2,
                                          int16 message3, int16 message4, int16 message5)
{
    bool        wasHandled = false;

    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
    {
        if ((message1 == EV_TEST_PROG && (message2 == EV_OBJECT_NEW  ||  message2 == EV_OBJECT_DEL ||
                                         message2 == EV_RENAME      ||  message2 == EV_TP_NT_ENDBATCH)) ||
            (message1 == EV_INTERTOOL && (message2 == UTL_UTest::STRUCTURE_CHANGED || // test block add/delete
                                          message2 == UTL_UTest::VALUE_CHANGED)) ||    // test block rename
             message1 == EV_GLOBAL_REFRESH)
        {
            GlobalRefresh();
            wasHandled = true;
        }
            
    }
    return (wasHandled);
}

// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool PrivacyFlagDocument::OnSaveDocument(const wxString&) // filename
{
    // doesnt need to implement save
    return (true);
}

void PrivacyFlagDocument::GlobalRefresh()
{
    PrivacyFlagView* pfview = dynamic_cast<PrivacyFlagView*>(GetFirstView());
    if (pfview)
    {
        PrivacyFlagPanel* panel = dynamic_cast<PrivacyFlagPanel*>(pfview->GetEditor());
        if (panel && panel->GetPrivacyTree())
            panel->GetPrivacyTree()->UpdateTreeItemList();
    }
}


bool PrivacyFlagDocument::OnOpenDocument(const wxString& filename)
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
    {
        PrivacyFlagView* pfview = dynamic_cast<PrivacyFlagView*>(GetFirstView());
        if (pfview)
        {
            PrivacyFlagPanel* panel = dynamic_cast<PrivacyFlagPanel*>(pfview->GetEditor());
            if (panel && panel->GetPrivacyTree())
                panel->GetPrivacyTree()->UpdateTreeItemList();
        }
        SetFilename(filename, true);
    }
    return (true);
}


bool PrivacyFlagDocument::OnNewDocument()
{
    // fix the tab, both the filename and (document)title are valid
    if (GetFirstView())
        ((PrivacyFlagView*)GetFirstView())->ChangeAuiTitle(GetFilename());
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
    {
        // if it works return true, otherwise return false.
        return (true);
    }
    return false;
}

/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool PrivacyFlagDocument::IsModified(void) const
{
    // object are fuuny about modified, they only need
    // to note this for undo...
    return (false);
}

/** You may need to override this if your document view maintains its
    own record of being modified (for example if using wxTextWindow to
    view and edit the document).
    @param mod  Call with true to mark the document as modified
    since the last save, false otherwise. 
*/
void PrivacyFlagDocument::Modify(bool mod)
{
    ewDocument::Modify(mod);
    /// @bug what to do about this! the STC has no DiscardEdits type function - do we care?
}
