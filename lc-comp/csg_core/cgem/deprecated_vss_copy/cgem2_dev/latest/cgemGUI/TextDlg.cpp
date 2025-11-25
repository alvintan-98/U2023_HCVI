//-----------------------------------------------------------------------------
//
//  Workfile:       TextDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Text mesasge send dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "TextDlg.h"
#include "cgemGUIid.h"

#include "CfgEquip.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{
    const char g_szTEXTSEND_REQ[]   = "Text message send status";
};

IMPLEMENT_CLASS(TextDlg, wxDialog)
BEGIN_EVENT_TABLE(TextDlg, wxDialog)
    
    EVT_CLOSE(TextDlg::onCloseWindow)
    EVT_BUTTON(wxID_CANCEL, TextDlg::onCancel)
    EVT_BUTTON(ID_BUTTON_SEND_MSG, TextDlg::onButtonSendMsg)

END_EVENT_TABLE()

TextDlg::TextDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("Send text message to the Host")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
    , m_thSendTextMsg(NULL)
{
    InitView(this);
}

TextDlg::~TextDlg()
{
}

void TextDlg::onCloseWindow(wxCloseEvent& event)
{
    if(m_thSendTextMsg && !m_thSendTextMsg->isFinished())
    {
        wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
            wxICON_EXCLAMATION, this);
    }
    else
    {
        delete m_thSendTextMsg;
        m_thSendTextMsg = NULL;

        this->Destroy();
    }
}

void TextDlg::onCancel(wxCommandEvent& event)
{
    Close(TRUE);
}

void TextDlg::onButtonSendMsg(wxCommandEvent& event)
{
    if(m_txtMsg->GetValue().IsEmpty())
    {
        wxMessageBox("Noting to send, please type the message you"
            " want to send to the Host.", g_szAPPNAME, 
            wxICON_INFORMATION, this);
        return;
    }
    
    if(m_thSendTextMsg && !m_thSendTextMsg->isFinished())
    {
        wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
            wxICON_EXCLAMATION, this);
    }
    else
    {
        delete m_thSendTextMsg;
        m_thSendTextMsg = NULL;

        try
        {
            m_thSendTextMsg = new Thread(sendTextMessageToHost, this);
        }
        catch(SyncErr& sErr)
        {
            m_pParent->logErrr(sErr.what());
        }   
    }    
}

void* TextDlg::sendTextMessageToHost(void* pvParam)
{	
    TextDlg* pDlg = static_cast<TextDlg*>(pvParam);
    assert(pDlg);

    try 
    {
        SECS_B ACKC10 = 0;  //0 = Accepted for display
                            //1 = Message will not be displayed
                            //2 = Terminal not available
                            //3-63 Reserved

        wxString sTermText = pDlg->m_txtMsg->GetValue();
        eSMStat ret = pDlg->m_pDrv->sendTerminalTextMsg(sTermText.c_str(),
            0, ACKC10);

        wxString sMsg;
        sMsg.Printf("%s: %s.", g_szTEXTSEND_REQ, 
            CGStatesDesc::getSMStatDesc(ret));

        if(ret == SM_OK)
        {
            if(ACKC10 == 0)
            {
                logInfo(pDlg->m_pParent, sMsg);
            }
            else
            {
                wxString sMsgACKC10;
                sMsgACKC10.Printf("%s: %s.", g_szTEXTSEND_REQ, 
                    CGStatesDesc::getACKC10Desc((eACKC10)ACKC10));   
                logErrr(pDlg->m_pParent, sMsgACKC10);
            }
        }
        else if(ret == SM_SPOOLED)
        {
            logInfo(pDlg->m_pParent, sMsg, true);
        }
        else
        {
            logErrr(pDlg->m_pParent, sMsg);
        }
    }
    catch(CGEMErr& gErr)
    {
        logErrr(pDlg->m_pParent, gErr.what());
    }

    return 0;
}

wxSizer* TextDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* item1 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, wxT("Message body"));
    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(1, 0, 0);
    item4->AddGrowableCol(0);
    item4->AddGrowableRow(0);

    m_txtMsg = new wxTextCtrl(parent, ID_TEXT_MSG, 
        wxT(""), wxDefaultPosition, wxSize(320,150), 
        wxTE_MULTILINE|wxVSCROLL);

    m_txtMsg->SetName(wxT("m_txtMsg"));
    item4->Add(m_txtMsg, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item1, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item6 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item8 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item7 = new wxStaticBoxSizer(item8, wxVERTICAL);

    wxBoxSizer* item9 = new wxBoxSizer(wxHORIZONTAL);

    m_btnSendMsg = new wxButton(parent, ID_BUTTON_SEND_MSG, 
        wxT("Send message"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnSendMsg->SetName(wxT("m_btnSendMsg"));
    item9->Add(m_btnSendMsg, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item11 = new wxButton(parent, wxID_CANCEL, 
        wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);

    item11->SetDefault();
    item9->Add(item11, 0, wxALIGN_CENTER|wxALL, 5);

    item7->Add(item9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item6->Add(item7, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item6, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
