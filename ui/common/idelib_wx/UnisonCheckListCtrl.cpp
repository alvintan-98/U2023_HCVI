// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif



#include "wx/imaglist.h"
#include "wx/listctrl.h"
#include "wx/timer.h"           // for wxStopWatch
#include "wx/colordlg.h"        // for wxGetColourFromUser
#include "wx/settings.h"
#include "wx/sysopt.h"
#include "UnisonCheckListCtrl.h"

//#include "unchecked.xpm"
//#include "checked.xpm"
extern const char *unchecked[];
extern const char *checked[];
BEGIN_EVENT_TABLE(UnisonCheckListCtrl, wxListCtrl)
    EVT_LEFT_DOWN(UnisonCheckListCtrl::OnMouseEvent)
    EVT_KEY_UP(UnisonCheckListCtrl::OnKeyUp)
END_EVENT_TABLE()
// UnisonCheckListCtrl
UnisonCheckListCtrl::UnisonCheckListCtrl(wxWindow *parent,
               const wxWindowID id,
               const wxPoint& pos,
               const wxSize& size,
               signed int style,
               const wxValidator &val,
               const wxString &name
              )
        : wxListCtrl(parent, id, pos, size, style),
          pDataProvider (0),
		  m_nChecked (0),
          m_attr(*wxBLUE, *wxLIGHT_GREY, wxNullFont)
{
#ifdef __POCKETPC__
            EnableContextMenu();
#endif
	bChecked = NULL; 
	InitCheckBoxImageList();
 }
void UnisonCheckListCtrl::SetItemCount (int nCount)
{
//	static bool bEntered = false;
//	if (false == bEntered) {
//		InitCheckBoxImageList();
//		bEntered = true;
//	}
	InitCheckedStates ();
	wxListCtrl::SetItemCount (nCount);
}

void UnisonCheckListCtrl::InitCheckedStates()
{
    if (pDataProvider != NULL)
    {
        int nItems = pDataProvider->GetItemCount();
		if (bChecked != NULL) 
		{
			delete [] bChecked;
		}
        bChecked = new bool [nItems];
        for (int i = 0; i < nItems; i++)
            bChecked[i] = false;
    }
}
void UnisonCheckListCtrl::UpdateColumnHeadings()
{
    DeleteAllColumns();

    if (pDataProvider != NULL)
    {
    //    DeleteAllColumns();
        wxArrayString colNames;
        int nCols = pDataProvider->GetColumnHeadings(colNames);
        if (nCols <= 0)
            return;
       int i = -1;
        for (i = 0; i < nCols; i++)
        {
            AddColumn(i,colNames[i]);
        }
     }
  //  CreateDefaultColumns(2);
}

void UnisonCheckListCtrl::AddColumn (int nCol, wxString &colName)
{
      wxListItem col;
        col.SetId(nCol);
        col.SetText( colName );
        col.SetWidth(150);
        InsertColumn(nCol, col);
}
void UnisonCheckListCtrl:: CreateDefaultColumns(int nCols)
{
    for (int nCol = 0; nCol< nCols; nCol++)
    {

        wxString colName ;
        colName.sprintf ("Column %d", nCol);
        AddColumn (nCol, colName);
    }

}
void UnisonCheckListCtrl::DeleteAllColumns()
{
    int nCols = GetColumnCount();
        for (int ctr = 0; ctr < nCols; ctr++)
        {
            DeleteColumn(ctr);
        }
}
void UnisonCheckListCtrl::SetColumnImage(int col, int image)
{
    wxListItem item;
    item.SetMask(wxLIST_MASK_IMAGE);
    item.SetImage(image);
    SetColumn(col, item);
}

void UnisonCheckListCtrl::InitCheckBoxImageList()
{
    //wxIcon *ch = new wxIcon("checked.xpm",wxBITMAP_TYPE_ANY);
    //wxIcon *unch = new wxIcon("unchecked.xpm",wxBITMAP_TYPE_ANY);
     m_imageList = new wxImageList(16, 16, true);
    //m_imageList->Add( *unch );
    //m_imageList->Add( *ch);
    m_imageList->Add( wxBitmap(unchecked) );
    m_imageList->Add( wxBitmap(checked) );
    SetImageList(m_imageList, wxIMAGE_LIST_SMALL);
    //delete ch;
    //delete unch;

}

wxString UnisonCheckListCtrl::OnGetItemText(long item, long col) const
{
    if (pDataProvider != NULL)
        return pDataProvider->GetItemData(item,col);
//  if ( GetItemCount() == WXSIZEOF(SMALL_VIRTUAL_VIEW_ITEMS) )
//    {
//        wxString strBuf = SMALL_VIRTUAL_VIEW_ITEMS[item][col]; // just to check what it is.
//       return SMALL_VIRTUAL_VIEW_ITEMS[item][col];
//    }
//    else
//    {
//        return wxString::Format(_T("Column %ld of item %ld"), col, item);
//    }
    return "";
}

int UnisonCheckListCtrl::OnGetItemColumnImage(long item, long column) const
{
    if (GetItemCount() <= 0)
        return -1;
    if (!column)
    {
        if (bChecked[item] == false)
            return 0;
        else
            return 1;
    }
    else
        return -1;

}

wxListItemAttr *UnisonCheckListCtrl::OnGetItemAttr(long item) const
{
    return NULL;
 //return item % 2 ? NULL : (wxListItemAttr *)&m_attr;
}

/// =============================
/// Making it a checkbox
///=================================

void UnisonCheckListCtrl::OnMouseEvent(wxMouseEvent& event)
   {

      if (event.LeftDown())
      {
         int flags;
         signed int item = HitTest(event.GetPosition(), flags);
         if (item > -1 && (flags & wxLIST_HITTEST_ONITEMICON))
         {

                SetChecked(item, !IsChecked(item));

         }
        if (event.ShiftDown() == true)
                ToggleSelectMultipleRows();

         else
            event.Skip();
      }
      else
      {
         event.Skip();
      }
   }

bool UnisonCheckListCtrl::IsChecked(signed int item) const
{
   wxListItem info;
   info.m_mask = wxLIST_MASK_IMAGE ;
   info.m_itemId = item;

   if (GetItem(info))
   {
      return (info.m_image == 1);
   }
   else
      return FALSE;
}

void UnisonCheckListCtrl::SetChecked(signed int item, bool checked)
{
    SetItemImage(item, (checked ? 1 : 0), 1);
    bChecked[item] = checked;
	pDataProvider->SetSelected(item, bChecked);
	m_nChecked += (checked ? 1:-1);
   //SetItemImage(item, (checked ? 1 : 0), -1);
}
//========================
//Other handlers
//=========================

void UnisonCheckListCtrl::ToggleSelectMultipleRows()
{
    signed int itemIndex = -1;

  int n = GetItemCount();

    for (int i = 0; i < n; i++)
    {
       // SetItemState(i,((bSelectState == true)?wxLIST_STATE_SELECTED:0), wxLIST_STATE_SELECTED);
        //SetChecked(i, !IsChecked(i));
        SetChecked(i, !bChecked[i]);
    }
}

int UnisonCheckListCtrl::SelectAll(bool bSelectState)
{
    int n = GetItemCount();

    for (int i = 0; i < n; i++)
    {
       // SetItemState(i,((bSelectState == true)?wxLIST_STATE_SELECTED:0), wxLIST_STATE_SELECTED);
        SetChecked(i, bSelectState);
    }
    return (bSelectState == true)?n:0;
}

void UnisonCheckListCtrl::OnKeyUp(wxKeyEvent& event)
{
    int keycode = event.GetKeyCode();
    int mods = event.GetModifiers();
    switch ( event.GetKeyCode() )
    {

        case ' ':
            if (mods == 0) // no special ctrl shift alt combinations
                ToggleSelectMultipleRows();
            break;
        case 'A':
        case 'a':
            if (mods ==(wxMOD_CONTROL |wxMOD_SHIFT))
            {
                SelectAll (false);
            }
            else if (mods==wxMOD_CONTROL)
            {
                SelectAll (true);
            }

            break;
            default:
             event.Skip();

    }
}



void UnisonCheckListCtrl::  SetDataProvider (IDataProviderInterface *pIf)
{
    pDataProvider = pIf;
	InitCheckedStates();
}

int UnisonCheckListCtrl:: GetCheckedItemCount()
{
	return m_nChecked;
}

