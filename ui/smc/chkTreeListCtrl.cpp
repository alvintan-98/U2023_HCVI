#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include <wx/image.h>
#include "chkTreeListCtrl.h"

using namespace SMC;

// Modified wxTreeListMainWindow::FindItem() to return path
wxTreeItemId FindItemEx(wxTreeListCtrl* pTreeCtrl, const wxTreeItemId& item, const wxString& strPath, int mode = wxTL_MODE_NAV_EXPANDED)
{
    if(!item.IsOk())
        return item; // Return an invalid item if starting item is invalid

    // Find next part of the path
    size_t n = 0;
    const char* ptr = strPath.c_str();
    while(*ptr   &&   *ptr != '/')
    {
        ++n;
        ++ptr;
    }

        smcASSERT(*ptr == '\0'   ||   *ptr == '/');

    wxString strNext = strPath.Left(ptr - strPath.c_str());

    wxTreeItemId next = pTreeCtrl->FindItem(item, strNext, mode);
    if(!next.IsOk())
    {
        return next;  // Invalid item == not found
    }

    if(*ptr == '\0')
    {
        return next;
    }

    strNext = strPath.Mid(ptr - strPath.c_str() + 1);

    return FindItemEx(pTreeCtrl, next, strNext, mode);
}

//////////////////////////////////////////////////////////////////////////////////////
// SmcEtlcSavedStateNode implementation

SmcEtlcSavedStateNode::~SmcEtlcSavedStateNode()
{
    size_t n = m_arrpSubNodes.GetCount();
    while(n--)
    {
        delete m_arrpSubNodes[n];
    }
}


SmcEtlcSavedStateNode* SmcEtlcSavedStateNode::GetSubNode(const wxString& strPath)
{
    size_t n = 0;
    const char* ptr = strPath.c_str();
    while(*ptr   &&   *ptr != '/')
    {
        ++n;
        ++ptr;
    }

    wxString strNextNode(ptr, n);

    int nSubNodes = m_arrpSubNodes.GetCount();
    while(nSubNodes--)
    {
        if(0 == strNextNode.CmpNoCase(m_arrpSubNodes[nSubNodes]->GetName()))
        {
                smcASSERT(*ptr == '\0'   ||   *ptr == '/');

            if(*ptr == '\0'  ||   *(ptr+1) == '\0')
            {
                return m_arrpSubNodes[nSubNodes];
            }

            return m_arrpSubNodes[nSubNodes]->GetSubNode(++ptr);
        }
    }

    return NULL;
}


SmcEtlcSavedStateNode* SmcEtlcSavedStateNode::AddSubNode(const wxString& strName)
{
        smcASSERT(!strName.IsEmpty());

    SmcEtlcSavedStateNode* pSubNode = GetSubNode(strName);
    if(pSubNode == NULL)
    {
        pSubNode = new SmcEtlcSavedStateNode(strName, this);
        m_arrpSubNodes.Add(pSubNode);
    }

    return pSubNode;
}


void SmcEtlcSavedStateNode::GetState(wxTreeListCtrl* pTreeCtrl, const wxTreeItemId& item)
{
        smcASSERT(item.IsOk());
    // wxString strDbgDummy = pTreeCtrl->GetItemText(item);
        smcASSERT(0 == pTreeCtrl->GetItemText(item).CmpNoCase(m_strName));
        smcASSERT(pTreeCtrl->IsExpanded(item));

    m_bSelected = pTreeCtrl->IsSelected(item);
    
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = pTreeCtrl->GetFirstChild(item, cookie);
    if(idChild.IsOk())
    {
        do
        {
            if(pTreeCtrl->IsExpanded(idChild))
            {
//if(0 == pTreeCtrl->GetItemText(idChild).Cmp("HDVI Memory Tests"))
//{
//    int dummyDbgStop = 0;
//    dummyDbgStop++;
//}
                AddSubNode(pTreeCtrl->GetItemText(idChild))->GetState(pTreeCtrl, idChild);
            }

            idChild = pTreeCtrl->GetNextChild(item, cookie);

        } while(idChild.IsOk());
    }
}


void SmcEtlcSavedStateNode::SetState(wxTreeListCtrl* pTreeCtrl, const wxTreeItemId& item) const
{
        smcASSERT(item.IsOk());
    // wxString strDbgDummy = pTreeCtrl->GetItemText(item);
        smcASSERT(0 == pTreeCtrl->GetItemText(item).CmpNoCase(m_strName));

    pTreeCtrl->Expand(item);
    if(m_bSelected)
    {
        pTreeCtrl->SelectItem(item, NULL, false);
    }

    SmcEtlcSavedStateNode* pSubNode;
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = pTreeCtrl->GetFirstChild(item, cookie);
    size_t nSubNodes = m_arrpSubNodes.GetCount();

    if(!idChild.IsOk())
    {
        return;
    }

    bool bStartFromBeginningIfNotFound = false; // To resolve broken context
    bool bFound = false;

    for(size_t i = 0;   i < nSubNodes;   ++i)
    {
        pSubNode = m_arrpSubNodes[i];

        if(!idChild.IsOk())
        {
            if(bStartFromBeginningIfNotFound)
            {
                idChild = pTreeCtrl->GetFirstChild(item, cookie);
                bStartFromBeginningIfNotFound = false;
            }
            else
            {
                bStartFromBeginningIfNotFound = true;
                continue; //with next saved node
            }
        }

        bFound = false;

        do
        {
            if(0 == pSubNode->m_strName.CmpNoCase(pTreeCtrl->GetItemText(idChild)))
            {
                pSubNode->SetState(pTreeCtrl, idChild);

                idChild = pTreeCtrl->GetNextChild(item, cookie);

                bFound = true;
                bStartFromBeginningIfNotFound = true;

                break;
            }
    
            idChild = pTreeCtrl->GetNextChild(item, cookie);
    
        } while(idChild.IsOk());

        if(!bFound   &&   bStartFromBeginningIfNotFound)
        {
            // Go for i-th element again
            --i;
        }
    }
}


//////////////////////////////////////////////////////////////////////////////////////
//  SmcEtlcSavedState implementation

SmcEtlcSavedState::~SmcEtlcSavedState()
{
    delete m_pRootNode;
}

void SmcEtlcSavedState::SetRootNode(SmcEtlcSavedStateNode* pRootNode)
{
    delete m_pRootNode;
    m_pRootNode = pRootNode; // <-- can be NULL
}


void SmcEtlcSavedState::AddRootNode(const wxString& strName)
{
    SetRootNode(new SmcEtlcSavedStateNode(strName, NULL));
}


void SmcEtlcSavedState::GetState(wxTreeListCtrl* pTreeCtrl)
{
    m_strLastVisibleItem.Empty();

    wxTreeItemId idRoot = pTreeCtrl->GetRootItem();

    if(idRoot.IsOk()   &&   pTreeCtrl->IsExpanded(idRoot))
    {
        wxString strName = pTreeCtrl->GetItemText(idRoot);
        AddRootNode(strName);
        if(m_pRootNode)
        {
            m_pRootNode->GetState(pTreeCtrl, idRoot);

            // Find last visible item
            wxTreeItemId item = pTreeCtrl->GetFirstVisibleItem();
            if(item.IsOk())
            {
                wxTreeItemId nextItem = item;
                while(nextItem.IsOk())
                {
                    item = nextItem;
                    nextItem = pTreeCtrl->GetNextVisible(item);
                };

                while(item.IsOk())
                {
                    nextItem = pTreeCtrl->GetItemParent(item);
                    // Do not add root name
                    if(nextItem.IsOk())
                    {
                        if(!m_strLastVisibleItem.IsEmpty())
                        {
                            m_strLastVisibleItem = "/" + m_strLastVisibleItem;
                        }
                        m_strLastVisibleItem = pTreeCtrl->GetItemText(item) + m_strLastVisibleItem;
                    }
    
                    item = nextItem;
                }
            }
        }
    }
    else
    {
        SetRootNode(NULL);
    }
}


void SmcEtlcSavedState::SetState(wxTreeListCtrl* pTreeCtrl) const
{
    wxTreeItemId idRoot = pTreeCtrl->GetRootItem();
    if(IsOk()   &&   idRoot.IsOk())
    {
        pTreeCtrl->CollapseAll(idRoot);

            smcASSERT(m_pRootNode);

        if(0 == pTreeCtrl->GetItemText(idRoot).CmpNoCase(m_pRootNode->GetName()))
        {
            m_pRootNode->SetState(pTreeCtrl, idRoot);
        }

        if(!m_strLastVisibleItem.IsEmpty())
        {
            wxTreeItemId item = FindItemEx(pTreeCtrl, idRoot, m_strLastVisibleItem, wxTL_MODE_NAV_EXPANDED);
            if(item.IsOk())
            {
                pTreeCtrl->EnsureVisible(item);
            }
        }
    }
}


#ifdef UNUSED_WX_CODE
wxTreeItemId SmcEtlcSavedState::GetLastVisibleItem(wxTreeListCtrl* pTreeCtrl) const
{
    wxTreeItemId lastVisibleItem;

    if(!m_strLastVisibleItem.IsEmpty()   &&   pTreeCtrl->GetRootItem().IsOk())
    {
        lastVisibleItem = FindItemEx(pTreeCtrl, pTreeCtrl->GetRootItem(), 
                                     m_strLastVisibleItem, wxTL_MODE_NAV_EXPANDED);
    }

    return lastVisibleItem;
}
#endif // UNUSED_WX_CODE

//////////////////////////////////////////////////////////////////////////////////////
//  wxEtlcColumn implementation

static const int gs_defaultColSize = DEFAULT_COL_WIDTH;

wxEtlcColumn::wxEtlcColumn(wxExtTreeListCtrl* pCtrl, const char* szTitle, unsigned int id, int ndxPos, 
                           int width, int image, int flag)
    : wxTreeListColumnInfo(szTitle, (width > 0  ?  width : gs_defaultColSize), flag, image)
    , m_pTreeListCtrl(pCtrl)
//    , m_strTitle(szTitle)
    , m_id(id)
    , m_ndxPosition(ndxPos)
//    , m_width(width > 0   ?   width : gs_defaultColSize)
//    , m_bHidden(false)
{
    smcASSERT(pCtrl);
}


#ifdef UNUSED_WX_CODE
wxEtlcColumn::wxEtlcColumn(const wxTreeListColumnInfo& colInfo)
    : wxTreeListColumnInfo(colInfo)
    , m_pTreeListCtrl(NULL)
//    , m_strTitle(szTitle)
    , m_id(-1)
    , m_ndxPosition(-1)
{
}
#endif // UNUSED_WX_CODE

#ifdef UNUSED_WX_CODE
void wxEtlcColumn::SetTitle(const char szTitle, bool bUpdate)
{
    SetText(szTitle);

    if(bUpdate   &&   m_ndxPosition >= 0)
    {
            smcASSERT(m_pTreeListCtrl);
            smcASSERT(m_ndxPosition < m_pTreeListCtrl->GetColumnCount());
        m_pTreeListCtrl->SetColumnText(m_ndxPosition, szTitle);
    }
}
#endif // UNUSED_WX_CODE


void wxEtlcColumn::Show(bool bShow)
{
    SetShown(bShow);
    if(m_ndxPosition > 0) // We don't alow to hide column 0 (tree column)
    {
            smcASSERT(m_pTreeListCtrl);
            smcASSERT(m_ndxPosition < m_pTreeListCtrl->GetColumnCount());
        m_pTreeListCtrl->SetColumnShown(m_ndxPosition, bShow);
    }
}


#ifdef UNUSED_WX_CODE
void wxEtlcColumn::SetColWidth(int width)
{
    SetWidth(width);
    if(m_ndxPosition >= 0) // We don't alow to hide column 0 (tree column)
    {
            smcASSERT(m_pTreeListCtrl);
            smcASSERT(m_ndxPosition < m_pTreeListCtrl->GetColumnCount());
        m_pTreeListCtrl->SetColumnWidth(m_ndxPosition, width);
    }
}
#endif // UNUSED_WX_CODE


void wxEtlcColumn::SaveLayout(wxConfigBase* pCfg) const
{
    if(pCfg)
    {
            smcASSERT(m_pTreeListCtrl);

        // Wrte position, width and hide/show state etc. from pCfg
        wxString str = GetText();
        str.Replace(" ", "_", true);

        pCfg->SetPath(str);

        int width = (signed int)GetWidth();
        pCfg->Write("width", (signed int)width);

        pCfg->Write("position", (signed int)m_ndxPosition);
    }
}


wxTreeListColumnInfo& wxEtlcColumn::operator=(const wxTreeListColumnInfo& colInfo)
{
    SetText(colInfo.GetText());
    SetWidth(colInfo.GetWidth());
    SetAlignment(colInfo.GetAlignment());
    SetImage(colInfo.GetImage());
    SetSelectedImage(colInfo.GetSelectedImage());
    SetEditable(colInfo.IsEditable());
    SetShown(colInfo.IsShown());

    return *this;
}


//////////////////////////////////////////////////////////////////////////////////////
// wxExtTreeListCtrl implementation

IMPLEMENT_DYNAMIC_CLASS(wxExtTreeListCtrl, wxTreeListCtrl);
BEGIN_EVENT_TABLE(wxExtTreeListCtrl, wxTreeListCtrl)
END_EVENT_TABLE()


wxExtTreeListCtrl::wxExtTreeListCtrl(wxWindow* pParent, wxWindowID id, 
                                     const wxPoint& pos, const wxSize& size,
                                     signed int style, const wxValidator& validator,
                                     const wxString& name)
    : wxTreeListCtrl(pParent, id, pos, size, style, validator, name)
{
}


wxExtTreeListCtrl::~wxExtTreeListCtrl()
{
    ClearColumns();
}


void wxExtTreeListCtrl::InitFonts()
{
        smcASSERT(GetRootItem().IsOk());
    m_fontItalic = GetItemFont(GetRootItem());
    m_fontItalic.SetPointSize(10);
    m_fontItalic.SetStyle(wxFONTSTYLE_ITALIC);
}


void wxExtTreeListCtrl::MakeItalic(const wxTreeItemId& id)
{
        smcASSERT(id.IsOk());
    SetItemFont(id, m_fontItalic);
}


void wxExtTreeListCtrl::ClearColumns()
{
    size_t n = m_arrpColumns.GetCount();

    while(n--)
    {
        delete m_arrpColumns[n];
    }
    m_arrpColumns.Empty();
}


int wxExtTreeListCtrl::AddEtlcColumn(const char* szTitle,  wxConfigBase* pCfg,  int initialWidth, 
                                     int image, int flag)
{
    unsigned int id = m_arrpColumns.GetCount();
    int position = -1;
    int width = gs_defaultColSize;

    if(pCfg)
    {
        // Initialize position, width and hide/show state etc. from pCfg
        wxString str = szTitle;
        str.Replace(" ", "_", true);

        signed int n;

        pCfg->Read(str + "/width", &n, (signed int)initialWidth);
        width = n;

        pCfg->Read(str + "/position", &n, (signed int)id);
        position = n;
    }
    else
    {
        if(initialWidth > 0)
        {
            width = initialWidth;
        }
    
        position = id;
    }

    wxEtlcColumn* pColumn = new wxEtlcColumn(this, szTitle, id, position, width, image, flag);
    m_arrpColumns.Add(pColumn);

//    if(bAddToCtrl)
//    {
//        AddColumn(szTitle);
//        SetColumnWidth(position, size);
//    }
//    else
//    {
//        pColumn->Show(false);
//    }

    return (int)id;
}


int CmpEtlcColumnsByPosition(wxEtlcColumn** pColumn1, wxEtlcColumn** pColumn2)
{
        smcASSERT(pColumn1  &&  *pColumn1);
        smcASSERT(pColumn2  &&  *pColumn2);
        smcASSERT((*pColumn1)->GetID() != (*pColumn2)->GetID());  // IDs expected to be unique

    if((*pColumn1)->GetPosition() == (*pColumn2)->GetPosition())
    {
        return (*pColumn1)->GetID() - (*pColumn2)->GetID();
    }

    return (*pColumn1)->GetPosition() - (*pColumn2)->GetPosition();
}



// RealizeColumns() is called to set initial order of columns and add them to
// an extended tree list control trying to get best match for position values of columns.
// In case of corrupted or conflicting position values will try to solve by applying the 
// following rule:  the column with lower ID has higher priority
// This is under assumption that column IDs reflect their initial (default) order positions
// 
int wxExtTreeListCtrl::RealizeColumns()
{
    // This function should be called only once to add columns to the control!
        smcASSERT(GetColumnCount() <= 1);

    wxEtlcColumn* pColumn;
    int pos;

    // Create a separate array for columns and sort it by their positions
    size_t i, nColumns = m_arrpColumns.GetCount();
    wxArrayOfEtlcColumns arrpColsSortedByPos(nColumns, NULL);
    for(i = 0;   i < nColumns;   ++i)
    {
        arrpColsSortedByPos[i] = m_arrpColumns[i];
    }
    arrpColsSortedByPos.Sort(CmpEtlcColumnsByPosition);

    // Create an array to contain columns in final order
    wxArrayOfEtlcColumns arrpColsInOrder(2 * nColumns, NULL);
//    arrpColsInOrder.Add(NULL, 2 * nColumns);
    int posForExcessiveValues = nColumns;

    for(i = 0;   i < nColumns;   ++i)
    {
        pColumn = arrpColsSortedByPos[i];
        pos = pColumn->GetPosition();
        if(pos >= 0)
        {
            // Adjust excessive positions if any putting them above nColumns
            // but keeping their relative order
            if(pos >= nColumns)
            {
                pos = posForExcessiveValues++;
            }

            // See if the position has already been occupied
            while(arrpColsInOrder[pos])
            {
                    smcASSERT(pos < 2 * nColumns);
                    smcASSERT(arrpColsInOrder[pos]->GetID() < pColumn->GetID());  // <-- because we sorted 'arrpColsSortedByPos'

                // Try to put pColumn in the next item in arrpColsInOrder
                pColumn->SetPosition(++pos);
            }

            arrpColsInOrder[pColumn->GetPosition()] = pColumn;
        }
    }
    arrpColsSortedByPos.Clear(); // <-- no need any more


    // We'll use position correction to handle possible 'holes'
    int posCorrection = 0;

    // Now add columns to the control at their final positions
    for(i = 0;   i < 2 * nColumns;   ++i)
    {
        pColumn = arrpColsInOrder[i];
        if(pColumn)
        {
                smcASSERT(i == pColumn->GetPosition());

            // Make position correction if necessary
                smcASSERT(posCorrection <= i);
            pColumn->SetPosition(i - posCorrection);

            // Add the pColumn to a tree list control
            AddColumn(static_cast<wxTreeListColumnInfo>(*pColumn));
        }
        else
        {
            // Update position adjustement in case of 'holes'
            ++posCorrection;
        }
    }
    arrpColsInOrder.Clear();

    return i;
}


wxEtlcColumn* wxExtTreeListCtrl::GetEtlcColumn(unsigned int colType) const
{
    if(colType < m_arrpColumns.GetCount())
    {
        return m_arrpColumns[colType];
    }

    return NULL;
}

/*
wxEtlcColumn& wxExtTreeListCtrl::GetEtlcColumn(unsigned int position) const
{
        smcASSERT(position < GetColumnCount());

    wxEtlcColumn* pColumn;

    int n = m_arrpColumns.GetCount();
    while(n--)
    {
        pColumn = m_arrpColumns[n];
        if(position == pColumn->GetPosition())
        {
            break;
        }
    }

        smcASSERT(pColumn   &&   n >= 0);

    wxTreeListColumnInfo colInfo = GetColumn(position);

    pColumn->SetText(colInfo.GetText());
    pColumn->SetWidth(colInfo.GetWidth());
    pColumn->SetAlignment(colInfo.GetAlignment());
    pColumn->SetImage(colInfo.GetImage());
    pColumn->SetSelectedImage(colInfo.GetSelectedImage());
    pColumn->SetEditable(colInfo.IsEditable());
    pColumn->SetShown(colInfo.IsShown());

    return *pColumn;
}
*/

int wxExtTreeListCtrl::GetColumnNdx(unsigned int colType) const
{
    wxEtlcColumn* pColumn = GetEtlcColumn(colType);
    if(pColumn)
    {
        return pColumn->GetPosition();
    }
    return -1;
}


int wxExtTreeListCtrl::GetColumnType(const int columnPosition) const
{
    size_t n = m_arrpColumns.GetCount();
    while(n--)
    {
        if(columnPosition == m_arrpColumns[n]->GetPosition())
        {
                smcASSERT(n == m_arrpColumns[n]->GetID());
            return n;
        }
    }

    return -1;
}


void wxExtTreeListCtrl::SetTypeItemText(const wxTreeItemId& item, int columnType, const wxString& text)
{
    int pos = GetColumnNdx(columnType);
    if(pos >= 0)
    {
        SetItemText(item, pos, text);
    }
}


bool wxExtTreeListCtrl::IsTypeColumnShown(int columnType) const
{
    int pos = GetColumnNdx(columnType);
    if(pos >= 0)
    {
        return wxTreeListCtrl::IsColumnShown(pos);
    }
    return false;
}


bool wxExtTreeListCtrl::HasSubNodes(const wxTreeItemId& item) const
{
        smcASSERT(item.IsOk());
    
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(item, cookie);
    if(idChild.IsOk())
    {
        do
        {
            if(HasChildren(idChild))
                return true;
    
            idChild = GetNextChild(item, cookie);
    
        } while(idChild.IsOk());
    }
    
    return false;
}


#ifdef UNUSED_WX_CODE
void wxExtTreeListCtrl::ExpandToAllNodes()
{
    wxTreeItemId rootItem = GetRootItem();
    
    if(rootItem.IsOk())
    {
        ExpandToAllNodes(rootItem);
    
        if(!HasSubNodes(rootItem))
        {
            Collapse(rootItem);
        }
    }
}
#endif // UNUSED_WX_CODE


void wxExtTreeListCtrl::ExpandToAllNodes(const wxTreeItemId& item)
{
        smcASSERT(item.IsOk());

    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(item, cookie);
    if(idChild.IsOk())
    {
        bool bHasSubNodes  = false;
        do
        {
            if(HasChildren(idChild))
            {
                bHasSubNodes = true;

                ExpandToAllNodes(idChild);

//                if(HasSubNodes(idChild))
//                {
//                    ExpandToAllNodes(idChild);
//
//                        smcASSERT(IsExpanded(idChild));
//                }
//                else
//                {
//                    Collapse(idChild);
//                }
            }
    
            idChild = GetNextChild(item, cookie);
    
        } while(idChild.IsOk());

        if(bHasSubNodes)
        {
            Expand(item);
        }
        else
        {
            Collapse(item);
        }
    }
}


bool wxExtTreeListCtrl::IsExpandedToAll(const wxTreeItemId& item) const
{
        smcASSERT(item.IsOk());

    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(item, cookie);

    if(idChild.IsOk())
    {
        do
        {
            if(!IsExpandedToAll(idChild))
            {
                return false;
            }

            idChild = GetNextChild(item, cookie);

        } while(idChild.IsOk());

        return IsExpanded(item);
    }

    return true;
}


bool wxExtTreeListCtrl::IsExpandedToNodes(const wxTreeItemId& item) const
{
        smcASSERT(item.IsOk());
    
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(item, cookie);
    
    if(idChild.IsOk())
    {
        do
        {
            if(HasChildren(idChild))
            {
                if(HasSubNodes(idChild))
                {
                    if(!IsExpanded(idChild)  ||  !IsExpandedToNodes(idChild))
                    {
                        return false;
                    }
                }
                else
                {
                    if(IsExpanded(idChild))
                    {
                        return false;
                    }
                }
            }
    
            idChild = GetNextChild(item, cookie);
    
        } while(idChild.IsOk());

        if(HasSubNodes(item))
        {
            return IsExpanded(item);
        }
        else
        {
            return !IsExpanded(item);
        }
    }
    
    return true;
}


bool wxExtTreeListCtrl::IsExpandedTillSpecifiedDepth(const wxTreeItemId& item, unsigned int depth) const
{
        smcASSERT(item.IsOk());
    
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(item, cookie);
    
    if(idChild.IsOk())
    {
        do
        {
            if(HasChildren(idChild))
            {
                if(depth)
                {
                    if(!IsExpandedTillSpecifiedDepth(idChild, depth - 1))
                    {
                        return false;
                    }
                }
                else
                {
                    if(IsExpanded(idChild))
                    {
                        return false;
                    }
                }
            }
    
            idChild = GetNextChild(item, cookie);
    
        } while(idChild.IsOk());
    
        return IsExpanded(item);
    }
    
    return true;
}


void wxExtTreeListCtrl::ExpandTillSpecifiedDepth(const wxTreeItemId& item, unsigned int depth)
{
        smcASSERT(item.IsOk());
    
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(item, cookie);
    
    if(idChild.IsOk())
    {
        do
        {
            if(HasChildren(idChild))
            {
                if(depth)
                {
                    ExpandTillSpecifiedDepth(idChild, depth - 1);
                }
                else
                {
                    CollapseAll(idChild);
                }
            }
    
            idChild = GetNextChild(item, cookie);
    
        } while(idChild.IsOk());

        Expand(item);
    }
}

/*
void wxExtTreeListCtrl::ExpandToLevel(unsigned int level)
{
    wxTreeItemId rootItem = GetRootItem();
    
    if(level   &&   rootItem.IsOk())
    {
        ExpandToLevel(rootItem, level);
    }
}


void wxExtTreeListCtrl::ExpandToLevel(const wxTreeItemId& item, unsigned int level)
{
        smcASSERT(item.IsOk());
    
    if(level--)
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(item, cookie);
        if(idChild.IsOk())
        {
            do
            {
                if(HasChildren(idChild))
                {
                    if(level)
                    {
                        ExpandToLevel(idChild, level);
                    }
                    else
                    {
                        CollapseAll(idChild);
                    }
                }
        
                idChild = GetNextChild(item, cookie);
        
            } while(idChild.IsOk());
    
            Expand(item);
        }
    }
    else if(HasChildren(item))
    {
        CollapseAll(item);
    }
}


void wxExtTreeListCtrl::ExpandBranchToLevel(const wxTreeItemId& item, unsigned int level, bool bForseCollapseAfterLevel)
{
        smcASSERT(item.IsOk());
    wxArrayTreeItemIds arrBranchNodes;

    wxTreeItemId idParent = GetItemParent(item);
    while(idParent.IsOk())
    {
        arrBranchNodes.Add(idParent);
        idParent = GetItemParent(idParent);
    }

    unsigned int nItemLevel = arrBranchNodes.GetCount();

    if(nItemLevel > level)
    {
        if(bForseCollapseAfterLevel)
        {
            // Need to collapse also some of the parents
    
            if(level < nItemLevel + 1)
            {
                // If have parents to collaps before level 'level'
                // Make sure they all are collapsed
                idParent = arrBranchNodes[level + 1];
                if(IsExpanded(idParent))
                {
                    CollapseAll(idParent);
                }
            }
            else if(HasChildren(item))
            {
                CollapseAll(item);
            }
        }

        // Make sure all higher nodes are expanded
        ExpandAllUpByTree(arrBranchNodes[level]);
    }
    else if(nItemLevel > level)
    {
        if(HasChildren(item))
        {
            ExpandToLevel(item, level - nItemLevel, bForseCollapseAfterLevel);
        }
    }
    else // nItemLevel == level
    {
        // Just expand
        ExpandAllUpByTree(item);
    }

    arrBranchNodes.Clear();
}
*/

void wxExtTreeListCtrl::ExpandAllUpByTree(const wxTreeItemId& item)
{
        smcASSERT(item.IsOk());
    
    if(HasChildren(item)   &&   !IsExpanded(item))
    {
        Expand(item);
    }

    wxTreeItemId idParent = GetItemParent(item);
    while(idParent.IsOk())
    {
        if(!IsExpanded(idParent))
        {
            Expand(idParent);
        }
        idParent = GetItemParent(idParent);
    }
}


void wxExtTreeListCtrl::SaveLayout(const char* szName, wxConfigBase* pCfg) const
{
    if(pCfg->Exists(szName))
    {
        pCfg->DeleteGroup(szName);
    }

    wxString strMainPath = pCfg->GetPath();
    strMainPath << "/" << szName;

    wxEtlcColumn* pColumn;
    size_t nColumns = m_arrpColumns.GetCount();

    for(size_t i = 0;   i < nColumns;   ++i)
    {
        pColumn = m_arrpColumns[i];
        if(0 <= pColumn->GetPosition())
        {
                smcASSERT(pColumn->GetPosition() < GetColumnCount());
            *pColumn = GetColumn(pColumn->GetPosition());
        }

        pCfg->SetPath(strMainPath);

        pColumn->SaveLayout(pCfg);
    }
}


//////////////////////////////////////////////////////////////////////////////////////
// wxChkTreeListCtrl custom event implementation

DEFINE_EVENT_TYPE(wxSmcEVT_TLC_ITEM_ICONPRESSED)
DEFINE_EVENT_TYPE(wxSmcEVT_TLC_ITEM_CHK_CHANGING)
DEFINE_EVENT_TYPE(wxSmcEVT_TLC_ITEM_CHK_CHANGED)
DEFINE_EVENT_TYPE(wxSmcEVT_TLC_CHANGE_MULTI_CHK)


wxChkTreeListCtrlEvent::wxChkTreeListCtrlEvent(const wxTreeItemId& id, const int ctrlID, wxEventType eventType,
                                                     const int state, const wxTreeItemId* pIdItemCausedChk)
    : wxTreeEvent(eventType, 0)
    , m_bCanVeto(true)
    , m_bState(state)
{
    SetId(ctrlID);
    SetItem(id);

    m_itemCausedChk = (pIdItemCausedChk  ?  *pIdItemCausedChk  :  id);
}


wxChkTreeListCtrlEvent::wxChkTreeListCtrlEvent(const wxChkTreeListCtrlEvent& event)
    : wxTreeEvent(event)
{
    m_bCanVeto = event.m_bCanVeto;
    m_bState = event.m_bState;
    m_itemCausedChk = event.m_itemCausedChk;
}


wxChkTreeListCtrlEvent::~wxChkTreeListCtrlEvent()
{
}


wxEvent* wxChkTreeListCtrlEvent::Clone() const
{
    wxChkTreeListCtrlEvent* pEvt = new wxChkTreeListCtrlEvent(*this);

    return pEvt;
}


//////////////////////////////////////////////////////////////////////////////////////
// wxChkTreeListCtrl implementation


IMPLEMENT_DYNAMIC_CLASS(wxChkTreeListCtrl, wxExtTreeListCtrl);
BEGIN_EVENT_TABLE(wxChkTreeListCtrl, wxExtTreeListCtrl)
    EVT_MOUSE_EVENTS(wxChkTreeListCtrl::OnMouseEvent)
    EVT_TREE_KEY_DOWN(wxID_ANY, wxChkTreeListCtrl::OnTreeKeyDown)
    EVT_SMCTLC_ICONPRESSED(wxID_ANY, wxChkTreeListCtrl::OnItemIconPressed)
    EVT_SMCTLC_ITEM_CHECK_CHANGED(wxID_ANY, wxChkTreeListCtrl::OnUserImplExpectedEvent)
    EVT_SMCTLC_ITEM_CHECK_CHANGING(wxID_ANY, wxChkTreeListCtrl::OnUserImplExpectedEvent)
//    EVT_SMCTLC_CHANGE_MULTI_CHECK(wxID_ANY, wxChkTreeListCtrl::OnUserImplExpectedEvent)
END_EVENT_TABLE()


wxChkTreeListCtrl::wxChkTreeListCtrl(wxWindow* pParent, wxWindowID id, 
                                     const wxPoint& pos, const wxSize& size,
                                     signed int style, const wxValidator& validator,
                                     const wxString& name)
    : wxExtTreeListCtrl(pParent, id, pos, size, style, validator, name)
    , m_imgChkOffset(1)
    , m_bNoClickOnNodes(false)
{
    // Create minimal set of images in case if SetImageList() nor AssignImageList() is not called
    CreateInternalImageList();
}


wxChkTreeListCtrl::~wxChkTreeListCtrl()
{
    delete m_pInteralImagList;
}


void wxChkTreeListCtrl::SetImageList(wxImageList* pImageList, unsigned int nmbPureImages)
{
    wxTreeListCtrl::SetImageList(pImageList);
    m_imgChkOffset = nmbPureImages;

    if(m_pInteralImagList)
    {   delete m_pInteralImagList;
        m_pInteralImagList = NULL;
    }
}


#ifdef UNUSED_WX_CODE
void wxChkTreeListCtrl::AssignImageList(wxImageList* pImageList, unsigned int nmbPureImages)
{
    wxTreeListCtrl::AssignImageList(pImageList);
    m_imgChkOffset = nmbPureImages;

    if(m_pInteralImagList)
    {   
        delete m_pInteralImagList;
        m_pInteralImagList = NULL;
    }
}
#endif // UNUSED_WX_CODE


/*
int  wxChkTreeListCtrl::AdjustImageCheck(const int idImage, const int chkState) const
{
    int idNew = idImage;

    if(chkState != wxCHK_UNCHECKED)
    {
        idNew += m_imgChkOffset;

        if(chkState == wxCHK_CHECKED)
        {
            idNew += m_imgChkOffset;
        }
    }

    return idNew;
}
*/

#ifdef UNUSED_WX_CODE
int wxChkTreeListCtrl::GetItemCheckImage(const wxTreeItemId& id, const int checkState)
{
        smcASSERT(id.IsOk());
    int img = GetItemImage(id);

    return GetCheckImage(img, checkState);
}
#endif // UNUSED_WX_CODE


int wxChkTreeListCtrl::GetCheckImage(const int image, const int checkState)
{
    int idNew = (image % m_imgChkOffset);

    if(checkState != wxCHK_UNCHECKED)
    {
        idNew += m_imgChkOffset;

        if(checkState == wxCHK_CHECKED)
        {
            idNew += m_imgChkOffset;
        }
    }

    return idNew;
}


wxTreeItemId wxChkTreeListCtrl::AddRoot(const wxString& text, int pureImage, int pureSelImage, 
                                        const int initialCheckState, void* pClientData)
{
    pureImage = GetCheckImage(pureImage, initialCheckState);
    pureSelImage = GetCheckImage(pureSelImage, initialCheckState);
    return wxTreeListCtrl::AddRoot(text, pureImage, pureSelImage, 
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}


wxTreeItemId wxChkTreeListCtrl::AppendItem(const wxTreeItemId& parent, const wxString& text, 
                                           int pureImage, int pureSelImage, 
                                           const int initialCheckState, void* pClientData)
{
    pureImage = GetCheckImage(pureImage, initialCheckState);
    pureSelImage = GetCheckImage(pureSelImage, initialCheckState);
    return wxTreeListCtrl::AppendItem(parent, text, pureImage, pureSelImage,
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}


wxTreeItemId wxChkTreeListCtrl::InsertItem(const wxTreeItemId& parent, const wxTreeItemId& previous, 
                                           const wxString& text, int pureImage, int pureSelImage, 
                                           const int initialCheckState, void* pClientData)
{
    pureImage = GetCheckImage(pureImage, initialCheckState);
    pureSelImage = GetCheckImage(pureSelImage, initialCheckState);
    return wxTreeListCtrl::InsertItem(parent, previous, text, pureImage, pureSelImage,
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}


wxTreeItemId wxChkTreeListCtrl::InsertItem(const wxTreeItemId& parent, size_t indexBefore, 
                                           const wxString& text, int pureImage, int pureSelImage, 
                                           const int initialCheckState, void* pClientData)
{
    pureImage = GetCheckImage(pureImage, initialCheckState);
    pureSelImage = GetCheckImage(pureSelImage, initialCheckState);
    return wxTreeListCtrl::InsertItem(parent, indexBefore, text, pureImage, pureSelImage,
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}


void wxChkTreeListCtrl::SetItemPureImage(const wxTreeItemId& id, int image)
{
        smcASSERT(0 <= image    &&    image < 3 * m_imgChkOffset);

    int checkState = GetCheckState(id);

    if(checkState != wxCHK_UNCHECKED)
    {
        image += m_imgChkOffset;
        if(checkState == wxCHK_CHECKED)
            image += m_imgChkOffset;
    }

    if(image != GetItemImage(id))
    {
        SetItemImage(id, image, wxTreeItemIcon_Normal);
        SetItemImage(id, image, wxTreeItemIcon_Selected);
    }
}


int  wxChkTreeListCtrl::GetItemPureImage(const wxTreeItemId& id)
{
    return GetItemImage(id) % m_imgChkOffset;
}


int wxChkTreeListCtrl::GetCheckState(const wxTreeItemId& id) const
{
    if(id.IsOk())
    {
        unsigned int ndxImage = GetItemImage(id);
        if(ndxImage < m_imgChkOffset)
        {
            return wxCHK_UNCHECKED;
        }
        else if(ndxImage >= (m_imgChkOffset << 1)) // >= 2*m_imgChkOffset
        {
            return wxCHK_CHECKED;
        }
    }
    return wxCHK_UNDETERMINED;
}


bool wxChkTreeListCtrl::AdjustChkedImageId(const wxTreeItemId& id, int checkState)
{
    // Set new image
    int idPrevImage = GetItemImage(id);
    int idNewImage = idPrevImage % m_imgChkOffset;

    if(checkState != wxCHK_UNCHECKED)
        idNewImage += m_imgChkOffset;
    if(checkState == wxCHK_CHECKED)
        idNewImage += m_imgChkOffset;

        smcASSERT(idNewImage < GetImageList()->GetImageCount());

    if(idNewImage != idPrevImage)
    {
        SetItemImage(id, idNewImage, wxTreeItemIcon_Normal);
        SetItemImage(id, idNewImage, wxTreeItemIcon_Selected);
        return true;
    }

    return false;
}


void wxChkTreeListCtrl::SetCheckState(const wxTreeItemId& id, int checkState)
{
    SetCheckState(id, checkState, id, true);
}


void wxChkTreeListCtrl::SetCheckState(const wxTreeItemId& id, int checkState, 
                                       const wxTreeItemId& idItemCauseChange,
                                       bool  bUpdateChkStateUpByTree)
{
        smcASSERT(id.IsOk());

    if(checkState != GetCheckState(id))
    {
        // Set a new image
        AdjustChkedImageId(id, checkState);

        // Set selection for children for node items
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);
        if(idChild.IsOk())
        {
            do
            {
                SetCheckState(idChild, checkState, id, false);
    
                idChild = GetNextChild(id, cookie);
    
            } while(idChild.IsOk());
        }

        // Send notification event that the item selection state has been changed
        wxChkTreeListCtrlEvent smcEvtChecked(id, GetId(), wxSmcEVT_TLC_ITEM_CHK_CHANGED,
                                             checkState, &id);
        smcEvtChecked.SetClientData(GetItemClientPtr(id));
    
        ProcessEvent(smcEvtChecked);
    }

    // Update uppers nodes' check state if requested
    if(bUpdateChkStateUpByTree)
    {
        UpdateChkStateUpByTree(id);
    }
}


// Update upper nodes' check state
void wxChkTreeListCtrl::UpdateChkStateUpByTree(const wxTreeItemId& id)
{
    wxTreeItemId idParent = GetItemParent(id);
    if(idParent.IsOk())
    {
        int chkState = GetCheckState(id);
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(idParent, cookie);
        while(idChild.IsOk()   &&   chkState == GetCheckState(idChild))
        {
            idChild = GetNextChild(idParent, cookie);
        }
    
        if(idChild.IsOk())
            chkState = wxCHK_UNDETERMINED;
    
        AdjustChkedImageId(idParent, chkState);

        UpdateChkStateUpByTree(idParent);
    }
}


void wxChkTreeListCtrl::UpdateChkState(const wxTreeItemId& id)
{
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(id, cookie);
    if(idChild.IsOk())
    {
        bool bAllChecked = true;
        bool bAllUnchecked = true;
        do
        {
            UpdateChkState(idChild);

            switch(GetCheckState(idChild))
            {
                case wxCHK_UNDETERMINED:    bAllChecked = false;
                case wxCHK_CHECKED:         bAllUnchecked = false;
                                            break;

                default:    smcASSERT(wxCHK_UNCHECKED == GetCheckState(idChild));
                                            bAllChecked = false;
            }

            idChild = GetNextChild(id, cookie);

        } while(idChild.IsOk());

            smcASSERT(!(bAllChecked  &&  bAllUnchecked));
        int chkState = wxCHK_UNDETERMINED;
        if(bAllChecked)
        {
            chkState = wxCHK_CHECKED;
        }
        else if(bAllUnchecked)
        {
            chkState = wxCHK_UNCHECKED;
        }

        AdjustChkedImageId(id, chkState);
    }
}


void wxChkTreeListCtrl::ToggleCheckState(const wxTreeItemId& idTree)
{
        smcASSERT(idTree.IsOk());

    // Toggle check state:
    // Either for node or leaf we change to unchecked if previously was checked.
    // Otherwise set checked state. For nodes that means that clicking on indeterminated
    // state will make the node checked.
    int checkState = (wxCHK_CHECKED == GetCheckState(idTree)  ?   wxCHK_UNCHECKED  :  wxCHK_CHECKED);

    wxChkTreeListCtrlEvent smcEvtChecking(idTree, GetId(), wxSmcEVT_TLC_ITEM_CHK_CHANGING, 
                                          checkState, &idTree);
    smcEvtChecking.SetClientData(GetItemClientPtr(idTree));

    // See if changing check state is allowed
    ProcessEvent(smcEvtChecking);

    if(smcEvtChecking.IsAllowed())
    {
        if((m_windowStyle & wxTR_MULTIPLE)  &&   IsSelected(idTree))
        {
            // In multiple selection turns check state of the whole selection
            // to the inverted state of the clicked item
            wxArrayTreeItemIds arrSelected;
            size_t i, nSelecteds = GetSelections(arrSelected);
                smcASSERT(nSelecteds == arrSelected.GetCount());

            if(nSelecteds > 1)
            {
                // Allow User to process multiple checking event separately
                wxChkTreeListCtrlEvent smcEvtProcessMultiCheck(idTree, GetId(), wxSmcEVT_TLC_CHANGE_MULTI_CHK, 
                                                               checkState, &idTree);
                smcEvtProcessMultiCheck.SetClientData(GetItemClientPtr(idTree));
    
                // (Note that derived control is responsible to call SetCheckState() for all selected items)
                if(ProcessEvent(smcEvtProcessMultiCheck))
                {
                    return;
                }
            }

            // In case of single selection or if derived control has no custom processing of multiple 
            // selection check change simply toggle selection according item clicked and 
            // call SetCheckState() for all selected items.
            for(i = 0;   i < nSelecteds;   ++i)
            {
                if(checkState != GetCheckState(arrSelected[i]))
                {
                    SetCheckState(arrSelected[i], checkState, idTree, true);
                }
            }
        }
        else
        {
            // Single selection state or if clicked on unselected item
            SetCheckState(idTree, checkState, idTree, true);
        }
    }
}


#ifdef UNUSED_WX_CODE
void wxChkTreeListCtrl::SetItemClientPtr(const wxTreeItemId& id, void* ptrClientData)
{
    SetItemData(id, new wxChkTreeItemData(ptrClientData));
}
#endif // UNUSED_WX_CODE


void* wxChkTreeListCtrl::GetItemClientPtr(const wxTreeItemId& id) const
{
    wxChkTreeItemData* pItemData = static_cast<wxChkTreeItemData*>(GetItemData(id));
    if(pItemData)
        return pItemData->GetPtr();

    return NULL;
}


void wxChkTreeListCtrl::CreateInternalImageList()
{
    m_pInteralImagList = new wxImageList(16, 16);

    static const char* xpm_16xNone[] =      {   "16 16 1 1",
                                                "  c None",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                ",
                                                "                "
                                            };

    m_pInteralImagList->Add(wxBitmap(xpm_16xNone));

    static const char* xpm_16xMixedChk[] =  {   "16 16 2 1",
                                                "  c None",
                                                "a c #808080",
                                                "                ",
                                                "          a     ",
                                                "         a      ",
                                                "        a       ",
                                                "       aa       ",
                                                "      aa        ",
                                                "a     aa        ",
                                                " aa  aa         ",
                                                "  aaaaa         ",
                                                "   aaa          ",
                                                "   aaa          ",
                                                "    a           ",
                                                "    a           ",
                                                "                ",
                                                "                ",
                                                "                "
                                            };
    m_pInteralImagList->Add(wxBitmap(xpm_16xMixedChk));

    static const char* xpm_16xChk[] =       {   "16 16 2 1",
                                                "  c None",
                                                "a c Black",
                                                "                ",
                                                "          a     ",
                                                "         a      ",
                                                "        a       ",
                                                "       aa       ",
                                                "      aa        ",
                                                "a     aa        ",
                                                " aa  aa         ",
                                                "  aaaaa         ",
                                                "   aaa          ",
                                                "   aaa          ",
                                                "    a           ",
                                                "    a           ",
                                                "                ",
                                                "                ",
                                                "                "
                                            };


    m_pInteralImagList->Add(wxBitmap(xpm_16xChk));

    wxTreeListCtrl::SetImageList(m_pInteralImagList);
}

//////////////   W I N D O W    E V E N T S    /////////////////////////

void wxChkTreeListCtrl::OnMouseEvent(wxMouseEvent& event)
{
    if(event.GetEventType() == wxEVT_LEFT_DOWN)
    {
        wxPoint pt = event.GetPosition();
        int where;

        wxTreeItemId idTree = HitTest(pt, where);
        if(idTree.IsOk()  &&  (where & wxTREE_HITTEST_ONITEMICON))
        {
            // Do nothing if clicked on Node item when m_bNoClickOnNodes is set
            if(!(m_bNoClickOnNodes   &&   wxTreeListCtrl::HasChildren(idTree)))
            {
                wxChkTreeListCtrlEvent smcEvtChecking(idTree, GetId(), wxSmcEVT_TLC_ITEM_ICONPRESSED, 
                                                      GetCheckState(idTree), &idTree);
                smcEvtChecking.SetClientData(GetItemClientPtr(idTree));
                ProcessEvent(smcEvtChecking);
                
                return;
            }
        }
    }
    else if(event.GetEventType() == wxEVT_LEFT_UP)
    {
        wxPoint pt = event.GetPosition();
        int where;

        wxTreeItemId idTree = HitTest(pt, where);
        if(idTree.IsOk()  &&  (where & wxTREE_HITTEST_ONITEMICON))
        {
            // Just return to make this as 'processed' so that base class doesn't change 
            // (multiple) selection when changing check state
            return;
        }
    }

    event.Skip();
}


void wxChkTreeListCtrl::OnTreeKeyDown(wxTreeEvent& event)
{
    if(' ' == event.GetKeyEvent().GetKeyCode())
    {
        // Make space bar toggle selection
        if(HasFlag(wxTR_MULTIPLE))
        {
            wxArrayTreeItemIds arrSelected;
            size_t nSelecteds = GetSelections(arrSelected);
            if(nSelecteds)
            {
                ToggleCheckState(arrSelected[0]);
            }
        }
        else
        {
            wxTreeItemId idSelectedItem = GetSelection();
            if(idSelectedItem.IsOk())
            {
                ToggleCheckState(idSelectedItem);
            }
        }
    }
    else
    {
        event.Skip();
    }
}


// If not processed by derived class sets/unsets check marks of clicked item.
// Processes multiple selection case.
void wxChkTreeListCtrl::OnItemIconPressed(wxChkTreeListCtrlEvent& event)
{
    wxTreeItemId idTree = event.GetItem();
        smcASSERT(idTree.IsOk());

    ToggleCheckState(idTree);
}


void wxChkTreeListCtrl::OnUserImplExpectedEvent(wxChkTreeListCtrlEvent& event)
{
    // Typially is expected to be handled by derived class or other handler
    smcASSERT(event.GetItem().IsOk());
}


