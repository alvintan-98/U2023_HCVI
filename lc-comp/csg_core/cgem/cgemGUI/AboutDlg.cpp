//-----------------------------------------------------------------------------
//
//  Workfile:       AboutDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    About dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/6/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "wxprec.h"
#include "AboutDlg.h"
#include "cgemGUIFrm.h"
#include "cgemGUIid.h"
#include "CfgEquip.h"

#include <wx/statline.h>
#include <wx/listctrl.h>
#include <wx/dynlib.h>

using namespace cgem;
using namespace amcl::mt;

IMPLEMENT_CLASS(AboutDlg, wxDialog)
//BEGIN_EVENT_TABLE(AboutDlg, wxDialog)

//END_EVENT_TABLE()

AboutDlg::AboutDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("About cgemGUI")),
        wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    InitView(this);
    initVersionsWnd();
    fillVersionsWnd();
}

AboutDlg::~AboutDlg(void)
{
}

void AboutDlg::initVersionsWnd()
{
    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    int nColInterval = 13;

    itemCol.m_text = _T("Name");
    itemCol.m_width = nColInterval*  9;
    m_lstVersions->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Verison");
    itemCol.m_width = nColInterval*  5;
    m_lstVersions->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Path");
    itemCol.m_width = nColInterval*  18;
    m_lstVersions->InsertColumn(2, itemCol);
}

void AboutDlg::fillVersionsWnd()
{
    wxDynamicLibraryDetailsArray arrDLL = wxDynamicLibrary::ListLoaded();

    wxDynamicLibraryDetails dlINFO;
    wxString sDLLNAme;

    int iCount = 0;

    for (size_t i = 0; i < arrDLL.size(); ++i)
    {
        dlINFO = arrDLL[i];
        sDLLNAme = dlINFO.GetName();

        if(sDLLNAme.Find(g_szAPPNAME) >= 0 ||
            sDLLNAme.Find("cgemapi") >= 0 ||
            sDLLNAme.Find("secsapi") >= 0 ||
            sDLLNAme.Find("hsmslib") >= 0 ||
            sDLLNAme.Find("hsms") >= 0 ||
            sDLLNAme.Find("amcl_threads") >= 0 ||
            sDLLNAme.Find("libcgem") >= 0 ||
            sDLLNAme.Find("wx") >= 0 ||
            sDLLNAme.Find("libxml") >= 0)
        {
            m_lstVersions->InsertItem(iCount, sDLLNAme);
            m_lstVersions->SetItem(iCount, 1, dlINFO.GetVersion());
            m_lstVersions->SetItem(iCount, 2, dlINFO.GetPath());

            ++iCount;
        }
    }
}

wxSizer* AboutDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    //Font definition
    wxFont fntDefBold = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    fntDefBold.SetWeight(wxFONTWEIGHT_BOLD);

    wxFlexGridSizer* item0 = new wxFlexGridSizer(1, 0, 0);
    item0->AddGrowableCol(0);
    item0->AddGrowableRow(1);

    wxBoxSizer* item1 = new wxBoxSizer(wxHORIZONTAL);

    wxStaticBitmap* item2 = new wxStaticBitmap(parent, ID_STATICBITMAP_LOGO, 
        cgemGUIFrm::Icon(1), wxDefaultPosition, wxDefaultSize);

    item1->Add(item2, 0, wxGROW|wxALL, 5);

    wxFlexGridSizer* item3 = new wxFlexGridSizer(1, 0, 0);

    wxStaticText* item4 = new wxStaticText(parent, ID_TEXT, 
        wxT("cgemGUI\n")
        wxT("Credence Tester Controller with SEMI automation "
        "standards support."), wxDefaultPosition, wxDefaultSize, 0);
    
    item4->SetFont(fntDefBold);
    item3->Add(item4, 0, wxGROW|wxALL, 5);

    item1->Add(item3, 0, wxALL, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_BOTTOM|wxLEFT|wxRIGHT|wxTOP, 5);

    wxFlexGridSizer* item5 = new wxFlexGridSizer(1, 0, 0);
    item5->AddGrowableCol(0);
    item5->AddGrowableRow(1);

    wxFlexGridSizer* item6 = new wxFlexGridSizer(1, 0, 0, 0);
    item6->AddGrowableCol(1);

    wxStaticText* item7 = new wxStaticText(parent, ID_TEXT, 
        wxT("Module versions:"), wxDefaultPosition, wxDefaultSize, 0);

    item7->SetFont(fntDefBold);
    item6->Add(item7, 0, wxALIGN_CENTER|wxALL, 5);

    wxGridSizer* item8 = new wxGridSizer(1, 0, 0);

    wxStaticLine* item9 = new wxStaticLine(parent, ID_LINE, 
        wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);

    item8->Add(item9, 0, wxGROW|wxTOP|wxBOTTOM, 15);

    item6->Add(item8, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 15);

    wxButton* item10 = new wxButton(parent, wxID_CANCEL, wxT("Close"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item10->SetDefault();

    item6->Add(item10, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT, 5);

    item5->Add(item6, 0, wxGROW, 0);

    wxFlexGridSizer* item11 = new wxFlexGridSizer(0, 0, 0);
    item11->AddGrowableCol(0);
    item11->AddGrowableRow(0);

    m_lstVersions = new wxListCtrl(parent, ID_LISTCTRL_VERSIONS, 
        wxDefaultPosition, wxSize(-1,180), 
        wxLC_REPORT|wxLC_SINGLE_SEL|wxSUNKEN_BORDER);

    m_lstVersions->SetName(wxT("m_lstVersions;"));
    item11->Add(m_lstVersions, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item5->Add(item11, 0, wxGROW, 0);

    wxStaticText* item13 = new wxStaticText(parent, ID_TEXT, 
        wxT("Copyright (C) 2006, Credence Systems Corporation"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item13->SetFont(fntDefBold);
    item5->Add(item13, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item14 = new wxStaticText(parent, ID_TEXT, 
        wxT("Warning: this computer program is protected by copyright"
            " law and international treaties. \n")
        wxT("Unauthorized reproduction or distribution of this program,"
            " or any portion of it, may \n")
        wxT("result in severe civil and criminal penalties, and will"
            " be prosecuted to the maximum \n")
        wxT("extent possible under the law."),
        wxDefaultPosition, wxDefaultSize, wxALIGN_CENTRE);
    item5->Add(item14, 0, wxGROW|wxALL, 5);

    item0->Add(item5, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
