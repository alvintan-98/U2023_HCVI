//-----------------------------------------------------------------------------
//
//  Workfile:       PPEditDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Program Editor dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "PPEditDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

#include <wx/statline.h>
#include <wx/stc/stc.h>  // styled text control

using namespace cgem;
using namespace amcl::mt;

IMPLEMENT_CLASS(PPEditDlg, wxDialog)
    BEGIN_EVENT_TABLE(PPEditDlg, wxDialog)
    EVT_BUTTON(wxID_OK, PPEditDlg::onOK)

END_EVENT_TABLE()

PPEditDlg::PPEditDlg(cgemGUIFrm* parent, bool bNew)
    : wxDialog(parent, wxID_ANY, wxString(_T("Process Program editor")),
        wxDefaultPosition, wxDefaultSize, 
        wxDEFAULT_FRAME_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
    , m_bNew(bNew)
{
    InitView(this);
}

PPEditDlg::~PPEditDlg(void)
{
}

void PPEditDlg::InitDialog()
{
    //first update validators
    wxDialog::InitDialog();

    //then initialize the PPContent window
    initPPContentWindow();

    if(m_bNew)
    {
        this->SetTitle("Create new Process Program");

        //add the PP template text to the PP content window
        m_txtPPContent->AddText(m_pParent->getEquipPPTempl());
        m_txtPPContent->EmptyUndoBuffer();
    }
    else
    {
        wxString sWndTitle;
        sWndTitle.Printf("Edit Process Program: '%s'", m_sPPID.c_str());
        this->SetTitle(sWndTitle);
        
        m_txtPPName->SetEditable(false);
        m_txtPPName->SetBackgroundColour(GetBackgroundColour());

        try
        {
            std::string sPPIDHex = str2hex(m_sPPID.c_str());
            std::string sFileName;
            m_pDrv->mapPPtoFile(sPPIDHex.c_str(), sFileName);
            long lFileLen = File::getSize(sFileName.c_str());
            if (lFileLen)
            {
                File file(sFileName.c_str(), "rb");
                char* pBuf = new char[lFileLen + 1];
                file.read(pBuf, lFileLen, 1);
                pBuf[lFileLen] = '\0';

                m_txtPPContent->AddText(pBuf);
                m_txtPPContent->EmptyUndoBuffer();

                delete[] pBuf;
            }
            else
            {
                wxString sErrDesc;
                sErrDesc.Printf("Unable to open Process Program file '%s'", 
                    m_sPPID.c_str());

                logErrr(m_pParent, sErrDesc);
            }
        }
        catch(CGEMErr& gErr)
        {
            wxString sErrDesc;
            sErrDesc.Printf("Unable to open Process Program file '%s': %s", 
                m_sPPID.c_str(), gErr.what());

            logErrr(m_pParent, sErrDesc);    
        }

    }
}

void PPEditDlg::onOK(wxCommandEvent& event)
{
    m_sPPID = m_txtPPName->GetValue();
    m_sPPContent = m_txtPPContent->GetText();

    if(m_sPPID.IsEmpty())
    {
        wxMessageBox("Please define the Process Program ID.", g_szAPPNAME);
        return;
    }
    if(m_sPPContent.IsEmpty())
    {
        wxMessageBox("Please define the Process Program content.", 
            g_szAPPNAME);
        return;
    }
   
#if wxCHECK_VERSION(2,8,0)
    EndDialog(wxID_OK);
#else
    wxDialog::OnOK(event);
#endif
}

void PPEditDlg::initPPContentWindow()
{
    wxFont lFont;
    lFont.SetFamily(wxMODERN); 
    lFont.SetFaceName(wxString("Courier")); 
    lFont.SetPointSize(10); 

    wxFontData lFontData;
    lFontData.SetChosenFont(lFont); 
    lFontData.SetColour(*wxBLACK); 

    m_txtPPContent->SetLexer(wxSTC_LEX_XML); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_DEFAULT, 
        wxColour (_T("BLACK"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_DEFAULT, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_TAG, 
        wxColour (_T("BLUE"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_TAG, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_TAGUNKNOWN, 
        wxColour (_T("BLUE"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_TAGUNKNOWN, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_ATTRIBUTE, 
        wxColour (_T("BLACK"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_ATTRIBUTE, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_ATTRIBUTEUNKNOWN, 
        wxColour (_T("BLACK"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_ATTRIBUTEUNKNOWN, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_NUMBER, 
        wxColour (_T("RED"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_NUMBER, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_DOUBLESTRING, 
        wxColour (_T("MAROON"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_DOUBLESTRING, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_SINGLESTRING, 
        wxColour (_T("MAROON"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_SINGLESTRING, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_OTHER, 
        wxColour (_T("FOREST GREEN"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_OTHER, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_COMMENT, 
        wxColour (_T("FOREST GREEN"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_COMMENT, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->StyleSetForeground (wxSTC_H_ENTITY, 
        wxColour (_T("FOREST GREEN"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_H_ENTITY, 
        wxColour (_T("WHITE"))); 

    m_txtPPContent->SetTabWidth(4); 
    m_txtPPContent->SetUseTabs(false); 

    wxFont chosenFont = lFontData.GetChosenFont();
    m_txtPPContent->StyleSetFont(wxSTC_STYLE_DEFAULT, 
        chosenFont); 
    m_txtPPContent->StyleSetForeground (wxSTC_STYLE_DEFAULT, 
        wxColour(_T("BLACK"))); 
    m_txtPPContent->StyleSetBackground (wxSTC_STYLE_DEFAULT, 
        wxColour(_T("WHITE"))); 

}

wxSizer* PPEditDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    //Font definition
    wxFont fntDefBold = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    fntDefBold.SetWeight(wxFONTWEIGHT_BOLD);

    wxFlexGridSizer* item0 = new wxFlexGridSizer(1, 0, 0);
    item0->AddGrowableCol(0);
    item0->AddGrowableRow(1);

    wxFlexGridSizer* item1 = new wxFlexGridSizer(1, 0, 0);
    item1->AddGrowableCol(0);

    wxFlexGridSizer* item2 = new wxFlexGridSizer(1, 0, 0, 0);
    item2->AddGrowableCol(1);

    wxStaticText* item3 = new wxStaticText(parent, ID_TEXT, 
        wxT("Process Program ID (PPID):"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item3->SetFont(fntDefBold);
    item2->Add(item3, 0, wxALIGN_CENTER|wxALL, 5);

    wxGridSizer* item4 = new wxGridSizer(1, 0, 0);

    wxStaticLine* item5 = new wxStaticLine(parent, ID_LINE, 
        wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);

    item4->Add(item5, 0, wxGROW|wxTOP|wxBOTTOM, 15);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 15);

    item1->Add(item2, 0, wxGROW, 0);

    wxFlexGridSizer* item6 = new wxFlexGridSizer(1, 0, 0);
    item6->AddGrowableCol(0);

    //WARINING: the following block has NOT been generated with 
    //          wxDesigner application
    //BLOCK BEGIN--------------------------------------------------------------
    m_txtPPName = new wxTextCtrl(parent, ID_TEXT_PP_NAME, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0, 
        wxTextValidator(wxFILTER_NONE, &m_sPPID));
    m_txtPPName->SetMaxLength(80);
    //BLOCK END  --------------------------------------------------------------

    m_txtPPName->SetName(wxT("m_txtPPName"));
    item6->Add(m_txtPPName, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item6, 0, wxGROW, 0);

    item0->Add(item1, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxFlexGridSizer* item8 = new wxFlexGridSizer(1, 0, 0);
    item8->AddGrowableCol(0);
    item8->AddGrowableRow(1);

    wxFlexGridSizer* item9 = new wxFlexGridSizer(1, 0, 0, 0);
    item9->AddGrowableCol(1);

    wxStaticText* item10 = new wxStaticText(parent, ID_TEXT, 
        wxT("Process Program content:"), wxDefaultPosition, wxDefaultSize, 0);

    item10->SetFont(fntDefBold);
    item9->Add(item10, 0, wxALIGN_CENTER|wxALL, 5);

    wxGridSizer* item11 = new wxGridSizer(1, 0, 0);

    wxStaticLine* item12 = new wxStaticLine(parent, ID_LINE, 
        wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);

    item11->Add(item12, 0, wxGROW|wxTOP|wxBOTTOM, 15);

    item9->Add(item11, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 15);

    item8->Add(item9, 0, wxGROW, 0);

    wxFlexGridSizer* item13 = new wxFlexGridSizer(1, 0, 0);
    item13->AddGrowableCol(0);
    item13->AddGrowableRow(0);
    
    wxPanel* item14 = new wxPanel(parent, ID_PANEL, 
        wxDefaultPosition, wxSize(200,160), 0);

    item13->Add(item14, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    //WARINING: the following block has NOT been generated with 
    //          wxDesigner application
    //BLOCK BEGIN--------------------------------------------------------------
    wxFlexGridSizer* item100 = new wxFlexGridSizer(1, 0, 0);
    item100->AddGrowableCol(0);
    item100->AddGrowableRow(0);

    item14->SetSizer(item100);

    m_txtPPContent = new wxStyledTextCtrl(item14, ID_TEXT_PP_CONTENT, 
        wxDefaultPosition, wxSize(600,400));

    m_txtPPContent->SetName(wxT("m_txtPPContent"));
    item100->Add(m_txtPPContent, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 0);
    //BLOCK END  --------------------------------------------------------------

    item8->Add(item13, 0, wxGROW, 0);

    item0->Add(item8, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxBoxSizer* item16 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item18 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item17 = new wxStaticBoxSizer(item18, wxVERTICAL);

    wxBoxSizer* item19 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item20 = new wxButton(parent, wxID_OK, 
        wxT("Ok"), wxDefaultPosition, wxDefaultSize, 0);

    item19->Add(item20, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item21 = new wxButton(parent, wxID_CANCEL, 
        wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);

    item21->SetDefault();
    item19->Add(item21, 0, wxALIGN_CENTER|wxALL, 5);

    item17->Add(item19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item16->Add(item17, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item16, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

