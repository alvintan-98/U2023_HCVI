// SessionLogDlg.cpp : implementation file
//

#include "stdafx.h"
#include "FASIM.h"
#include "SessionLogDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSessionLogDlg dialog


CSessionLogDlg::CSessionLogDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSessionLogDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSessionLogDlg)
	//}}AFX_DATA_INIT
	m_nTextLen = 0;
}


void CSessionLogDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSessionLogDlg)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSessionLogDlg, CDialog)
	//{{AFX_MSG_MAP(CSessionLogDlg)
	ON_WM_SIZE()
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_POPUP_CLEAR, OnPopupClear)
	ON_COMMAND(ID_POPUP_SAVEAS, OnPopupSaveas)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSessionLogDlg message handlers

BOOL CSessionLogDlg::Create(CWnd* pParentWnd) 
{
	// TODO: Add your specialized code here and/or call the base class
    //	
	return CDialog::Create(IDD, pParentWnd);
}

void CSessionLogDlg::OnSize(UINT nType, int cx, int cy) 
{
	CWnd* pEdit = GetDlgItem(IDC_RICHEDIT1);
	if (pEdit && ::IsWindow(pEdit->m_hWnd))
	{
		CRect	rect;
		GetClientRect(rect);
		rect.DeflateRect(2, 15, 2, 2);
		pEdit->MoveWindow(rect);
	}
}

void CSessionLogDlg::ScrollToEnd()
{
	CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	if (pEdit && ::IsWindow(pEdit->m_hWnd))
	{
		CRect	rect;
		pEdit->GetClientRect(rect);
		CDC* pDC = pEdit->GetDC();
		CSize sz = pDC->GetTextExtent("1");
		int nVisLines = rect.Height() / (sz.cy);
		pEdit->LineScroll((pEdit->GetLineCount() - nVisLines) - 
                          pEdit->GetFirstVisibleLine());
		pEdit->ReleaseDC(pDC);
	}
}

///////////////////////////////////////////////////////////////////////////////
//  void	CSessionLogDlg::AddLog(const char* szText, COLORREF crColour)
//
//  Description:        Add text to Session log with given as RGB colour
//
//  Arguments:  IN      const har* szText -
//                      A pointer to the adding text.
//
//                      COLORREF crColour - 
//                      A specifier an RGB colour of the being added text.
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void	CSessionLogDlg::AddLog(const char* szText, COLORREF crColour)
{
	CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	if (pEdit && ::IsWindow(pEdit->m_hWnd))
	{
		CString str;
		pEdit->SetSel(m_nTextLen, m_nTextLen);
		CHARFORMAT chFormat;
		chFormat.dwMask = CFM_COLOR;
		chFormat.dwEffects &= ~CFE_AUTOCOLOR;

		chFormat.crTextColor = crColour;

		pEdit->SetSelectionCharFormat(chFormat);


	    //set date/time
	    time_t ltime;
        struct tm* today;
         
        time(&ltime);
        today = localtime(&ltime);
        char szDateTime [MAX_TIME_BUF_LEN + 1];
  //    strftime(logData.szDateTime, MAX_TIME_BUF_LEN, "%m/%d/%Y %H:%M:%S", today);
        strftime(szDateTime, MAX_TIME_BUF_LEN, "%m/%d/%Y %H:%M:%S", today);

		//str.Format("%s\r\n", szText);
		str.Format("%s: %s\r\n", szDateTime, szText);
		m_nTextLen += str.GetLength();
		pEdit->ReplaceSel(str);
		ScrollToEnd();
	}
}

/*
void	CSessionLogDlg::SetLog(const char* szText)
{
	CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	if (pEdit && ::IsWindow(pEdit->m_hWnd))
	{
		pEdit->SetWindowText(szText);
		ScrollToEnd();
	}
}
*/

void	CSessionLogDlg::Clear()
{
    if (AfxMessageBox("Do you want to clear the session log?", 
            MB_YESNO) == IDYES)
    {
	    CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	    if (pEdit && ::IsWindow(pEdit->m_hWnd))
	    {
		    pEdit->SetSel(0, -1);
		    pEdit->ReplaceSel("");
	    }
    }
}


static DWORD CALLBACK StreamOutCallback(DWORD dwCookie, 
                                        LPBYTE pbBuff, 
                                        LONG cb, 
                                        LONG *pcb)
{
   CFile* pFile = (CFile*)dwCookie;
   pFile->Write(pbBuff, cb);
   *pcb = cb;
   return 0;
}

void	CSessionLogDlg::Save(const char* szFileName)
{
	CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	if (pEdit && ::IsWindow(pEdit->m_hWnd))
	{
		CFile file(szFileName, CFile::modeCreate | CFile::modeWrite);
		EDITSTREAM es;

		es.dwCookie = (DWORD)&file;
		es.pfnCallback = StreamOutCallback; 
//		pEdit->StreamOut(SF_RTF, es);
        pEdit->StreamOut(SF_TEXT, es);
	}
}


void	CSessionLogDlg::SaveAs()
{
   	CFileDialog	dlg(FALSE, "txt", "Log", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		"Text Files, (*.txt)|All Files (*.*)|*.*||");

    if (dlg.DoModal() == IDOK)
		Save(dlg.GetPathName());
}


void CSessionLogDlg::OnOK()
{
//	CDialog::OnOK();
}

void CSessionLogDlg::OnCancel()
{
//	CDialog::OnCancel();
}

BOOL CSessionLogDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
	//
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSessionLogDlg::OnContextMenu(CWnd* pWnd, CPoint point) 
{
	CMenu menu;
	menu.LoadMenu(IDR_SLOGWPOPUP);
	menu.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON,
                                           point.x, point.y, this);
}

void CSessionLogDlg::OnPopupClear() 
{
    Clear();
}

void CSessionLogDlg::OnPopupSaveas() 
{
    SaveAs();
}
