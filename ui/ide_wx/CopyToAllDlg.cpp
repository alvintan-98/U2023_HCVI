/***************************************************************
 * Name:      DialogCtrlMain.cpp
 * Purpose:   Code for Application Frame
 * Author:     ()
 * Created:   2010-11-15
 * Copyright:  ()
 * License:
 **************************************************************/

#include "CopyToAllDlg.h"
#include <wx/msgdlg.h>

//(*InternalHeaders(CopyToAllDialog)
#include <wx/intl.h>
#include <wx/string.h>
//*)
#include "wx/imaglist.h"
//helper functions
enum wxbuildinfoformat {
    short_f, long_f };
const int NUM_ROWS = 3;

//(*IdInit(CopyToAllDialog)
const signed int CopyToAllDialog::ID_STATICTEXT1 = wxNewId();
const signed int CopyToAllDialog::ID_STATICTEXT2 = wxNewId();
const signed int CopyToAllDialog::ID_LISTCTRL1 = wxNewId();
const signed int CopyToAllDialog::ID_COPYBTN = wxNewId();
//*)

BEGIN_EVENT_TABLE(CopyToAllDialog,wxDialog)
    //(*EventTable(CopyToAllDialog)
	EVT_BUTTON(ID_COPYBTN,CopyToAllDialog::OnCopy)
	EVT_CLOSE(CopyToAllDialog::OnCancel)
    //*)
END_EVENT_TABLE()

void CopyToAllDialog::InitDialogItems(wxWindow* parent,wxWindowID id)
{
	//(*Initialize(CopyToAllDialog)
    wxBoxSizer* BoxSizer2;
    wxBoxSizer* BoxSizer1;
    wxBoxSizer* BoxSizer3;

    Create(parent, wxID_ANY, _("Copy To All"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE, _T("wxID_ANY"));
    BoxSizer1 = new wxBoxSizer(wxVERTICAL);
    BoxSizer3 = new wxBoxSizer(wxHORIZONTAL);
    StaticText1 = new wxStaticText(this, ID_STATICTEXT1, _("Selected Block:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT1"));
    BoxSizer3->Add(StaticText1, 0, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BlockName = new wxStaticText(this, ID_STATICTEXT2, _("<Block Name>"), wxDefaultPosition, wxSize(123,17), 0, _T("ID_STATICTEXT2"));
    BoxSizer3->Add(BlockName, 1, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer1->Add(BoxSizer3, 0, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    ListOfProperties = new UnisonCheckListCtrl(this, ID_LISTCTRL1, wxDefaultPosition, wxSize(362,231), wxLC_REPORT|wxLC_VIRTUAL, wxDefaultValidator, _T("ID_LISTCTRL1"));
    BoxSizer1->Add(ListOfProperties, 1, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
    CancelBtn = new wxButton(this, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("wxID_CANCEL"));
    BoxSizer2->Add(CancelBtn, 1, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer2->Add(-1,-1,1, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    CopyToAllBtn = new wxButton(this, ID_COPYBTN, _("Copy"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON2"));
    BoxSizer2->Add(CopyToAllBtn, 1, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer1->Add(BoxSizer2, 0, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    SetSizer(BoxSizer1);
    BoxSizer1->Fit(this);
    BoxSizer1->SetSizeHints(this);

    Connect(ID_LISTCTRL1,wxEVT_COMMAND_LIST_KEY_DOWN,(wxObjectEventFunction)&CopyToAllDialog::OnKeyDown);
    //*)
}
CopyToAllDialog::CopyToAllDialog(wxWindow* parent,wxWindowID id, IDataProviderInterface *pIf )
{
	InitDialogItems(parent, id);
	InitWithVirtualItems(pIf);

}

CopyToAllDialog::~CopyToAllDialog()
{
    //(*Destroy(CopyToAllDialog)
    //*)
}
void CopyToAllDialog::CreateListHeader()
{
    wxListItem col;
    col.SetId(0);
    col.SetText( _T("Field Name") );
    col.SetWidth(200);
    ListOfProperties->InsertColumn(0, col);

    col.SetId(1);
    col.SetText( _T("") );
    col.SetWidth(150);
    ListOfProperties->InsertColumn(1, col);
    }
void CopyToAllDialog::InitWithVirtualItems(IDataProviderInterface *pIf)
{
    if (ListOfProperties != NULL)
    {
        CreateListHeader();
		SetDataProvider (pIf);
		if (m_pDataProvider!=NULL)
		{
			ListOfProperties->SetItemCount(m_pDataProvider->GetItemCount());

		}
    }
}

void CopyToAllDialog::OnKeyDown(wxListEvent& event)
{
}
void CopyToAllDialog::SetDataProvider (IDataProviderInterface *pDataIf)
{
	ListOfProperties->SetDataProvider (pDataIf);
	m_pDataProvider = dynamic_cast<CopyToAllDataSource *>(pDataIf);
	if (m_pDataProvider!=NULL)
	{
		ListOfProperties->SetItemCount(m_pDataProvider->GetItemCount());
	}
}
void CopyToAllDialog::OnCancel(wxCloseEvent &evt)
{
	SetReturnCode (wxID_CANCEL);
	EndModal(wxID_CANCEL);

}
void CopyToAllDialog::OnCopy(wxCommandEvent &evt)
{
	int nSelItems = ListOfProperties->GetCheckedItemCount();
	SetReturnCode (nSelItems);
	EndModal(nSelItems);

	
}
CopyToAllDialog::CopyToAllDialog ( wxArrayString strNames, wxArrayString strTypes, wxWindow *parent, wxWindowID id)
{
	InitDialogItems(parent, id);
	CopyToAllDataSource *src = new CopyToAllDataSource (strNames, strTypes, strNames.GetCount());
	SetDataProvider(src);
	InitWithVirtualItems(dynamic_cast<IDataProviderInterface *>(src));

}

////////////////////////////////////////////
// CopyToAllDataSource
////////////////////////////////////////////

CopyToAllDataSource::CopyToAllDataSource()
{
}

/// thismethod uses the UUT_BLock's built in arguments structure
// to populate the list of columns in the CopyToAllDialog
// in this version, we only use the parameters that are set as isInput == true
// which means this property can be set by an entity external to the UUT_Block class.
//
CopyToAllDataSource ::CopyToAllDataSource (wxArrayString &names, wxArrayString types, int nItemCount)
{
	if (nItemCount <= 0)
		nItemCount = names.GetCount();
	if ((names.GetCount() == nItemCount) &&(nItemCount == types.GetCount()))
	{

		for (int i = 0; i < nItemCount; i++)
		{
			ListOfProperties.push_back(new BlockProperty(names[i],types[i],i));
		}
		m_nCount = nItemCount;
	}

}
int CopyToAllDataSource::GetItemCount ()
{
	//int nRet = WXSIZEOF(ListOfProperties);
	//return m_nCount;
	return ListOfProperties.size();

}
wxString CopyToAllDataSource::GetItemData (int item, int col)
{
	// there could be an exceptio if the list of properites was not initialized ....
	BlockProperty *prop = ListOfProperties[item];
	 return (((col %2)==0)?prop->Name :prop->Type);

}
int CopyToAllDataSource::GetColumnHeadings (wxArrayString &titles)
{
	titles[0] = _T("Property");
	titles[1] = _T("Type");
    return 2;   // 2 columns
}

void CopyToAllDataSource::SetSelected (int item, bool bSelected)
{
	BlockProperty *prop = ListOfProperties[item];
	prop->bSelected = bSelected;


}
BlockProperties CopyToAllDataSource::GetResults() const
{
	return ListOfProperties ;
}
// int CopyToAllDataSource::GetCheckedItems( BlockProperty **props)
// {
// 	if (m_nCount <= 0) {
// 		return -1;
// 	}
// 	if (props == NULL)
// 	{
// 		return -2;
// 	}
// 	if (*props == NULL) {
// 		*props = new BlockProperty[m_nCount]();
// 		memset (*props, 0, sizeof(BlockProperty) * m_nCount);
// 	}
// 	int i = 0;
// 	int nSelected = 0;
// 	for (i = 0,nSelected=0; i < m_nCount; i++)
// 	{
// 		BlockProperty *blprop = (BlockProperty *)ListOfProperties[i];
//
// 		if (blprop->bSelected == true)
// 		{
// 			if (props[nSelected]==NULL)
// 			{
// 				props[nSelected]=(BlockProperty*)new BlockProperty();
// 			}
// 			props[nSelected] = (BlockProperty *)ListOfProperties[i];
// 			nSelected++;
// 		}
// 	}
// 	return nSelected;
//
// }
