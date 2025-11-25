// ChoiseDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ChoiseDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChoiseDlg dialog


CChoiseDlg::CChoiseDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CChoiseDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CChoiseDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pChoise = NULL;
	m_pCommands = NULL;
	m_pCmdCollection = NULL;

}


void CChoiseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CChoiseDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CChoiseDlg, CDialog)
	//{{AFX_MSG_MAP(CChoiseDlg)
	ON_LBN_DBLCLK(IDC_CHOISELIST, OnDblclkChoiselist)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChoiseDlg message handlers

void CChoiseDlg::OnDblclkChoiselist() 
{	
	CListBox* pListBox = (CListBox*)GetDlgItem(IDC_CHOISELIST);
	if (pListBox->GetCurSel() == -1)
	{
		m_pChoise = NULL;
		EndDialog(IDCANCEL);
	}
	else
	{
		m_pChoise = (CICmd*)pListBox->GetItemData(pListBox->GetCurSel());
		EndDialog(IDOK);
	}
}

BOOL CChoiseDlg::OnInitDialog() 
{
	if (!CDialog::OnInitDialog())
		return FALSE;
    
	if (m_pCommands && m_pCmdCollection)
	{
		CListBox* pListBox = (CListBox*)GetDlgItem(IDC_CHOISELIST);
		int				i, nPos = 0;
		CString		str, sType;
		CICmd*		pCmd;
		CIPrmList	list;
		CIPrm*		pParam;
		while (nPos < m_pCommands->GetSize())
		{
			pCmd = m_pCommands->GetAt(nPos);
			pCmd->GetName(str);
			pCmd->GetParams(&list);
			if (list.GetSize() > 0)
			{
				str += '(';
				for (i = 0; i < list.GetSize(); i++)
				{
					pParam = list.GetAt(i);
					if (pParam->GetType(sType))
						str += sType;
					if (i == list.GetSize() - 1)
						str += ')';
					else
						str += ',';
				}
				m_pCmdCollection->DeleteObjects(&list);
			}
			pListBox->SetItemData(pListBox->AddString(str), 
					(DWORD)m_pCommands->GetAt(nPos));	
			nPos++;
		}
	}
	return TRUE;	              
}

BOOL CChoiseDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == 13)
		return TRUE;
	if (pMsg->message == WM_KEYUP && pMsg->wParam == 13)
	{
		CListBox* pListBox = (CListBox*)GetDlgItem(IDC_CHOISELIST);
		if (pListBox->GetCurSel() != -1)
			OnDblclkChoiselist();
		return(TRUE);
	}

	return CDialog::PreTranslateMessage(pMsg);
}


int CChoiseDlg::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
    POINT ptPos = m_Pos;

    int nCx = ::GetSystemMetrics(SM_CXSCREEN);
    int nCy = ::GetSystemMetrics(SM_CYSCREEN);

    if (ptPos.x > nCx - lpCreateStruct->cx)
        ptPos.x = nCx - lpCreateStruct->cx - 20;
    if (ptPos.y > nCy - lpCreateStruct->cy)
        ptPos.x = nCy - lpCreateStruct->cy - 20;

    BOOL bRes = this->SetWindowPos(&CWnd::wndTop, ptPos.x, ptPos.y, 0, 0, 
                               SWP_NOSIZE | SWP_NOZORDER |SWP_SHOWWINDOW);
    //	
	return 0;
}

/////////////////////////////////////////////////////////////////////////

void CChoiseDlg::SetPosition(POINT* pPos)
{
    m_Pos.x = pPos->x;
    m_Pos.y = pPos->y;
}
