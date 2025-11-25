//-----------------------------------------------------------------------------
//
//  Workfile:       TextDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Send text message to Host dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "TextDlg.h"

using namespace cgem;
using namespace amcl::mt;

IMPLEMENT_DYNAMIC(TextDlg, CDialog)
TextDlg::TextDlg(CWnd* pParent /*=NULL*/)
	: CDialog(TextDlg::IDD, pParent)
    , m_sText(_T(""))
    , m_thSendTextMsg(NULL)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);
    
    m_pDrv = pMainDlg->getGEM();
}

TextDlg::~TextDlg()
{

}

void TextDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_MSG, m_sText);
	DDV_MaxChars(pDX, m_sText, 160);
}


BEGIN_MESSAGE_MAP(TextDlg, CDialog)
    ON_BN_CLICKED(IDC_BUTTON_SEND, OnBnClickedButtonSend)
    ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()

void TextDlg::OnBnClickedButtonSend()
{
    UpdateData(TRUE);
    if (!m_sText.IsEmpty())
    {
        if(m_thSendTextMsg && !m_thSendTextMsg->isFinished())
        {
            AfxMessageBox(MSG_TRASACTION_ACTIVE);
        }
        else
        {
            delete m_thSendTextMsg;
            m_thSendTextMsg = NULL;

            try
            {
                m_thSendTextMsg = new Thread(sendTextMessageToHost, this);
            }
            catch(SyncErr& SErr)
            {
                m_pDrv->onError("TMDLGs", SErr.what());
            }   
        }   
    }
    else
    {
        AfxMessageBox("Noting to send, please type the message you"
            " want to send to the Host.");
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

        eSMStat ret = pDlg->m_pDrv->sendTerminalTextMsg(pDlg->m_sText, 0, 
            ACKC10);
        if (ret == SM_OK)
        {
            if(pDlg->m_pDrv->isDiagEnabled())
            {    
                if(ACKC10 == 0)
                {
                    pDlg->m_pDrv->onDiag("TMDLG", "Text message send OK");
                }
                else
                {
                    pDlg->m_pDrv->onDiag("TMDLG", "Text message send failed."
                        " Terminal not available");
                }
            }
        }
        else if(ret == SM_SPOOLED)
        {
            if(pDlg->m_pDrv->isDiagEnabled())
            {    
                pDlg->m_pDrv->onDiag("TMDLG", "Text message send is spooled");
            }
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Text message send error: %s",
                CGStatesDesc::getSMStatDesc(ret));
            pDlg->m_pDrv->onError("DTDLG", sErrDesc.c_str());
        }
    }
    catch(CGEMErr& GErr)
    {
        pDlg->m_pDrv->onError("TMDLG", GErr.what());
    }

    return 0;
}

void TextDlg::OnBnClickedCancel()
{
    if(m_thSendTextMsg && !m_thSendTextMsg->isFinished())
    {
        AfxMessageBox(MSG_TRASACTION_ACTIVE);
    }
    else
    {
        delete m_thSendTextMsg;
        m_thSendTextMsg = NULL;

        CDialog::OnCancel();
    }
}
