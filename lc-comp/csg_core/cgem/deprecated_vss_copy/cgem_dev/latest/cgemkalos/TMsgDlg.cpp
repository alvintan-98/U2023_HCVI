// TMsgDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "cgemkalosDlg.h"
#include "TMsgDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// TMsgDlg dialog


TMsgDlg::TMsgDlg(CWnd* pParent /*=NULL*/)
	: CDialog(TMsgDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(TMsgDlg)
	m_sText = _T("");
	//}}AFX_DATA_INIT

    cgemkalosDlg* pMainDlg = (cgemkalosDlg*)AfxGetApp()->GetMainWnd();
    m_pGem = &(pMainDlg->getGEM());
}


void TMsgDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(TMsgDlg)
	DDX_Text(pDX, IDC_EDIT_MSG, m_sText);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(TMsgDlg, CDialog)
	//{{AFX_MSG_MAP(TMsgDlg)
	ON_BN_CLICKED(IDC_BUTTON_SEND, OnButtonSend)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// TMsgDlg message handlers

void TMsgDlg::OnButtonSend() 
{
    UpdateData(TRUE);

    if (!m_sText.IsEmpty())
    {
        try
        {
            SECS_B ACKC10 = 0;  //0 = Accepted for display
                                //1 = Message will not be displayed
                                //2 = Terminal not available
                                //3-63 Reserved

            int iRet = m_pGem->sendTerminalTextMsg(m_sText, 0, ACKC10);
            if (iRet == MSG_SEND_OK)
            {
                m_pGem->getLog()->add(DiagL03, "TMDLG", "Text message send OK, %s",
					SECSHelper::getACKC10Desc(ACKC10));
            }
            else if(iRet == MSG_SEND_NOT_ALLOWED)
			{
				m_pGem->getLog()->add(DiagL03, "TMDLG", 
					"Text message send is not allowed");
			}
			else if(iRet == MSG_SEND_SPOOLED)
			{
				m_pGem->getLog()->add(DiagL03, "TMDLG", 
					"Text message send is spooled");
			}
			else
			{
				m_pGem->getLog()->add(PrgError, "TMDLG", 
					"Text message send error");
			}
        }
        catch(CGEMErr& E)
        {
            m_pGem->getLog()->add(PrgError, "TMDLG", E.what());
        }
    }
    else
    {
        AfxMessageBox("Noting to send, please type the message you "\
            "want to send to the host");
    }
}
