//-----------------------------------------------------------------------------
//
//  Workfile:       SessionLogDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/3/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation file.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/3/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "stdafx.h"
#include "fasim2.h"
#include "SessionLogDlg.h"

#include "MainFrm.h"

#include "SimLogger.h"
#include "LogOptionsDlg.h"

#include "fasimDef.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFasim2App theApp;

//#define SESSION_LOG_SIZE    1000

/////////////////////////////////////////////////////////////////////////////
// CSessionLogDlg dialog


CSessionLogDlg::CSessionLogDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSessionLogDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSessionLogDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_nTextLen = 0;

    //m_CntxtMenu = LoadMenu();
}

void CSessionLogDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSessionLogDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSessionLogDlg, CDialog)
	//{{AFX_MSG_MAP(CSessionLogDlg)
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BUTTON_PAUSE, OnButtonPause)
	ON_NOTIFY(NM_RCLICK, IDC_RICHEDIT1, OnRclickRichedit1)
	ON_BN_CLICKED(IDC_BUTTON_OPTIONS, OnButtonOptions)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSessionLogDlg message handlers

//BOOL CSessionLogDlg::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
BOOL CSessionLogDlg::Create(CWnd* pParentWnd)
{
	// TODO: Add your specialized code here and/or call the base class
    m_PauseState = false;
    m_pCharFormat = theApp.GetLogCharFormat();
    //
	return CDialog::Create(IDD, pParentWnd);
}

void CSessionLogDlg::OnSize(UINT nType, int cx, int cy) 
{
//	CDialog::OnSize(nType, cx, cy);
	// TODO: Add your message handler code here
	CWnd* pEdit = GetDlgItem(IDC_RICHEDIT1);
	if (pEdit && ::IsWindow(pEdit->m_hWnd))
	{
		CRect	rect;
		GetClientRect(rect);
        rect.DeflateRect(2, 30, 2, 2);

        pEdit->MoveWindow(rect);
	}
}

BOOL CSessionLogDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
    SetLogMaxSize();
    SetLogBgColor();
    //	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

//////////////////////////////////////////////////////////////////////////


void CSessionLogDlg::SetLoggger(void* pSimLogger)
{
    m_pSimLogger = (SimLogger*)pSimLogger;
}

void CSessionLogDlg::SetLogMaxSize()
{
    m_nLogMaxSize = theApp.GetLogMaxSize();
}

void CSessionLogDlg::SetLogBgColor()
{
    //COLORREF crBackgroundC = theApp.GetLogBgColor();
    m_crBackground = theApp.GetLogBgColor();
    CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	if (pEdit)  //&& ::IsWindow(pEdit->m_hWnd))
	{
        pEdit->SetBackgroundColor(FALSE, m_crBackground);//crBackgroundC);
        UpdateData();
    }
}

void CSessionLogDlg::SetLogFont()
{
    m_pCharFormat = theApp.GetLogCharFormat();
    CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	if (pEdit)  // && ::IsWindow(pEdit->m_hWnd))
	{
        pEdit->SetSelectionCharFormat(*m_pCharFormat);
        UpdateData();
    }
}

void CSessionLogDlg::SetLogOptions()
{
    OnButtonOptions();
}


///////////////////////////////////////////////////////////////////////////////
//  void	CSessionLogDlg::AddLog(const char* szText, COLORREF crColor)
//
//  Description:        Add text to Session log with given as RGB Color
//
//  Arguments:  IN      const har* szText -
//                      A pointer to the adding text.
//
//                      COLORREF crColor - 
//                      A specifier an RGB Color of the being added text.
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void	CSessionLogDlg::AddLog(void* pLogData)
{
    Logger::prm* pPrm = (Logger::prm*)pLogData;

    LogType aLogType = pPrm->type;

    CString szLogData;
    szLogData.Format(_T("%s %s %s %s"), 
              pPrm->szDateTime,
		      pPrm->sFrom.c_str(),
			  Logger::getLogTypeDesc(aLogType),
			  pPrm->sMsg.c_str());

    if (m_crBackground != theApp.GetLogBgColor())
        SetLogBgColor();

    if (m_nLogMaxSize != theApp.GetLogMaxSize())
        SetLogMaxSize();

	CRichEditCtrl* pEdit = (CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT1);
	if (pEdit && ::IsWindow(pEdit->m_hWnd))
	{
        int nLogDataLength = szLogData.GetLength();
        int nLineCount = pEdit->GetLineCount();

        if (nLineCount >= m_nLogMaxSize)
        {
            TRACE1("+++      ++++  line count > %d   ++++\n", m_nLogMaxSize);
            TRACE2("+++   log line count %d > %d log max line count +++\n", 
                nLineCount, m_nLogMaxSize);
    
            int nBegin = 0;
            int nEnd = 0;
            for (int i = 0; i < nLineCount && nLineCount >= m_nLogMaxSize - 1; i++)
            {
                nBegin = pEdit->LineIndex(0);   // >= 0
                nEnd   = pEdit->LineIndex(1);   // >= 0
                int nLineLength = nEnd - nBegin;

                pEdit->SetSel(nBegin, nEnd);
                pEdit->ReplaceSel("");
        
                m_nTextLen -= nLineLength;
                nLineCount--;
            }
        }

        pEdit->SetSel(m_nTextLen, m_nTextLen);
        m_pCharFormat->crTextColor = theApp.GetLogltColor(aLogType);
        pEdit->SetSelectionCharFormat(*m_pCharFormat);
        
		CString str;
		str.Format("%s\r\n", szLogData);
		m_nTextLen += str.GetLength();
		pEdit->ReplaceSel(str);
		ScrollToEnd();

        UpdateData();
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


//////////////////////////////////////////////////////////////////////////
//  


void CSessionLogDlg::OnButtonPause() 
{
    if (m_PauseState)
    {
        m_PauseState = false;
        m_pSimLogger->resumeOutput();
        SetDlgItemText(IDC_BUTTON_PAUSE, "PAUSE");
    }
    else
    {
        m_PauseState = true;
        m_pSimLogger->pauseOutput();
        SetDlgItemText(IDC_BUTTON_PAUSE, "RESUME");
    }
}

void CSessionLogDlg::OnButtonOptions() 
{
    CLogOptionsDlg dlg(this);
    
    dlg.m_nLogMaxSize = theApp.GetLogMaxSize();

    dlg.m_checkDate = m_pSimLogger->isPrefixFiltered(Log_Date);
    dlg.m_checkTime = m_pSimLogger->isPrefixFiltered(Log_Time);
	dlg.m_checkFrom = m_pSimLogger->isPrefixFiltered(Log_From);
	dlg.m_checkType = m_pSimLogger->isPrefixFiltered(Log_Type);

    dlg.m_checkINFO = m_pSimLogger->isFiltered(Info);
    dlg.m_checkPERR = m_pSimLogger->isFiltered(PrgError);
    dlg.m_checkDI01 = m_pSimLogger->isFiltered(DiagL01);
    dlg.m_checkDI03 = m_pSimLogger->isFiltered(DiagL03);
    dlg.m_checkDI04 = m_pSimLogger->isFiltered(DiagL04);
    dlg.m_checkDI06 = m_pSimLogger->isFiltered(DiagL06);
    dlg.m_checkDI07 = m_pSimLogger->isFiltered(DiagL07);
    dlg.m_checkDI08 = m_pSimLogger->isFiltered(DiagL08);
    dlg.m_checkDI09 = m_pSimLogger->isFiltered(DiagL09);

    if ( dlg.DoModal() == IDOK)
    {
        unsigned int uiLogFormChanged = dlg.m_uiLogFormChanged;

        if ((uiLogFormChanged & LOG_COMMON_CFG) == LOG_COMMON_CFG)
        {
            theApp.SetLogMaxSize(dlg.m_nLogMaxSize);
        }
        if ((uiLogFormChanged & LOG_BGCOLOR) == LOG_BGCOLOR)
        {
        }
        if ((uiLogFormChanged & LOG_FGCOLOR) == LOG_FGCOLOR)
        {
        }
        if ((uiLogFormChanged & LOG_CHARFORMAT) == LOG_CHARFORMAT)
        {
        }
        if ((uiLogFormChanged & LOG_PREFIX) == LOG_PREFIX)
        {
            bool bEnPrefix = (dlg.m_checkDate == TRUE);
            EnableLogPrefixFilter(Log_Date, bEnPrefix);
            
            bEnPrefix = (dlg.m_checkTime == TRUE);
            EnableLogPrefixFilter(Log_Time, bEnPrefix);

            bEnPrefix = (dlg.m_checkFrom == TRUE);
            EnableLogPrefixFilter(Log_From, bEnPrefix);

            bEnPrefix = (dlg.m_checkType == TRUE);
            EnableLogPrefixFilter(Log_Type, bEnPrefix);
        }
        if ((uiLogFormChanged & LOG_FILTER) == LOG_FILTER)
        {
            bool bEnTypeFilter = (dlg.m_checkINFO == TRUE);
            EnableLogTypeFilter(Info, bEnTypeFilter);

            bEnTypeFilter = (dlg.m_checkPERR == TRUE);
            EnableLogTypeFilter(PrgError, bEnTypeFilter);

            bEnTypeFilter = (dlg.m_checkDI01 == TRUE);
            EnableLogTypeFilter(DiagL01, bEnTypeFilter);

            bEnTypeFilter = (dlg.m_checkDI03 == TRUE);
            EnableLogTypeFilter(DiagL03, bEnTypeFilter);

            bEnTypeFilter = (dlg.m_checkDI04 == TRUE);
            EnableLogTypeFilter(DiagL04, bEnTypeFilter);

            bEnTypeFilter = (dlg.m_checkDI06 == TRUE);
            EnableLogTypeFilter(DiagL06, bEnTypeFilter);

            bEnTypeFilter = (dlg.m_checkDI07 == TRUE);
            EnableLogTypeFilter(DiagL07, bEnTypeFilter);

            bEnTypeFilter = (dlg.m_checkDI08 == TRUE);
            EnableLogTypeFilter(DiagL08, bEnTypeFilter);
            
            bEnTypeFilter = (dlg.m_checkDI09 == TRUE);
            EnableLogTypeFilter(DiagL09, bEnTypeFilter);
        }
        
        theApp.SaveOptions();

        CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
        pMainFrame->BroadCast((WPARAM)dlg.m_uiLogFormChanged);
    }
}

void CSessionLogDlg::EnableLogPrefixFilter(LogPrefix logPrefix, 
                                     bool bEnPrefix /*=true*/)
{
    theApp.SetLogPrefixFilter(logPrefix, bEnPrefix);
    m_pSimLogger->EnableLogPrefixFilter(logPrefix, bEnPrefix);
}

void CSessionLogDlg::EnableLogTypeFilter(LogType logType, 
                                         bool bEnTypeFilter /*=true*/)
{
    m_pSimLogger->EnableLogTypeFilter(logType, bEnTypeFilter);
    theApp.SetLogTypeFilter(logType, bEnTypeFilter);
}

void CSessionLogDlg::OnRclickRichedit1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	
	*pResult = 0;
}


BOOL CSessionLogDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
    switch (pMsg->message)
	{
        case (WM_RBUTTONDOWN):
			{
                CPoint	pt(LOWORD(pMsg->lParam), HIWORD(pMsg->lParam));
                CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
                CMenu* menu_Contxt = pMainFrame->getContxtMenu();
                CMenu* menu = menu_Contxt->GetSubMenu(0);

                // set Bitmap to menu from Toolbar
                CBitmap bitmapSaveAs;
                CBitmap bitmapCut;
                CBitmap bitmapCopy;
                CBitmap bitmapPaste;
                CBitmap bitmapDelete;
                CBitmap bitmapProperties;
                CBitmap bitmapLogOptions;

                CPtrArray arrayBmpPtr; 
                arrayBmpPtr.Add(&bitmapSaveAs);
                arrayBmpPtr.Add(&bitmapCut);
                arrayBmpPtr.Add(&bitmapCopy);
                arrayBmpPtr.Add(&bitmapPaste);
                arrayBmpPtr.Add(&bitmapDelete);
                arrayBmpPtr.Add(&bitmapProperties);
                arrayBmpPtr.Add(&bitmapLogOptions);
                
                std::vector<unsigned int> vecToolbarItemIDs;
                vecToolbarItemIDs.push_back(ID_FILE_SAVE_AS);
                vecToolbarItemIDs.push_back(ID_EDIT_CUT);
                vecToolbarItemIDs.push_back(ID_EDIT_COPY);
                vecToolbarItemIDs.push_back(ID_EDIT_PASTE);
                vecToolbarItemIDs.push_back(ID_EDIT_CLEAR_CONTENTS);
                vecToolbarItemIDs.push_back(ID_VIEW_PROPERTIES);
                vecToolbarItemIDs.push_back(ID_TOOLS_LOGOPTIONS);

                pMainFrame->getToolBarBitmapArray(vecToolbarItemIDs, 
                    arrayBmpPtr);

                std::vector<unsigned int> vecMenuItemIDs;
                vecMenuItemIDs.push_back(ID_POPUP_SAVESESSIONLOGAS);
                vecMenuItemIDs.push_back(ID_POPUP_CUT);
                vecMenuItemIDs.push_back(ID_POPUP_COPY);
                vecMenuItemIDs.push_back(ID_POPUP_PASTE);
                vecMenuItemIDs.push_back(ID_POPUP_CLEAR);
                vecMenuItemIDs.push_back(ID_POPUP_PROPERTY);
                vecMenuItemIDs.push_back(ID_POPUP_OPTIONS);
                
                SetBitmapToMenuFromArray(menu, vecMenuItemIDs, arrayBmpPtr);

				ClientToScreen(&pt);
                menu->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON,
                           pt.x, pt.y, pMainFrame);
			}
			break;
        case (WM_KEYDOWN):
            {
                if (pMsg->wParam == VK_ESCAPE)
                    return TRUE;
            }
            break;
	}

	return CDialog::PreTranslateMessage(pMsg);
}




/**
* set Bitmap to menu from Bitmap Array.
*
* @param    vecToolbarItemIDs A reference to a vector of the given Toolbar 
*           button IDs.
*
* @param    pMenu A pointer to menu 
*
* @param    vecToolbarItemIDs A reference to a vector of the given Toolbar 
*           button IDs.
*
* @param    arrayBmpPtr The reference to the array of bitmaps (CBitmap objects)
*           which will content Toolbar Bitmaps.
*/
void CSessionLogDlg::SetBitmapToMenuFromArray(
                          CMenu* pMenu, 
                          std::vector<unsigned int>& vecMenuItemIDs,
                          CPtrArray& arrayBmpPtr)
{
    for (int iBmp = 0; iBmp < vecMenuItemIDs.size(); iBmp++)
    {
        CBitmap* pBitmap = (CBitmap*)arrayBmpPtr[iBmp];
        unsigned int uiMenuItem_ID = vecMenuItemIDs[iBmp];
        BOOL bImig = pMenu->SetMenuItemBitmaps(uiMenuItem_ID, MF_BYCOMMAND,
                    pBitmap, pBitmap);
    }
    
    //return true;
}




bool CSessionLogDlg::SetLogCharFormat()
{
    bool bRet = false;
    
    CFasim2App* pApp = ((CFasim2App*)AfxGetApp());

    //CHARFORMAT* pLogCharFormat = pApp->GetLogCharFormat();
    CHARFORMAT* pLogCharFormat = m_pCharFormat;
    CClientDC dc(NULL);
	
    LOGFONT lf;
    strcpy(lf.lfFaceName, pLogCharFormat->szFaceName);

    lf.lfItalic = (pLogCharFormat->dwEffects & CFE_ITALIC);
    lf.lfWeight = (pLogCharFormat->dwEffects & CFE_BOLD)? FW_BOLD : FW_NORMAL;

    lf.lfHeight = pLogCharFormat->yHeight /20;

    int nDeviceCaps = dc.GetDeviceCaps(LOGPIXELSY);
	lf.lfHeight = -::MulDiv(-lf.lfHeight, dc.GetDeviceCaps(LOGPIXELSY), 72);

    DWORD   dwFlags = CF_INITTOLOGFONTSTRUCT | CF_SCREENFONTS;
            dwFlags |= CF_NOSCRIPTSEL  | CF_SCALABLEONLY   | CF_BOTH;

    CFontDialog dlg(&lf, dwFlags);

	if (dlg.DoModal() == IDOK)
	{
        if (dlg.IsBold())
            pLogCharFormat->dwEffects  |= CFE_BOLD;
        else
            pLogCharFormat->dwEffects  &= ~CFE_BOLD;
        
        if (dlg.IsItalic())
            pLogCharFormat->dwEffects |= CFE_ITALIC;
        else
            pLogCharFormat->dwEffects &= ~CFE_ITALIC;
        
        CString szFaceName = dlg.GetFaceName();

        pLogCharFormat->yHeight = dlg.GetSize() * 2;/// 10 * 20;

        strcpy(pLogCharFormat->szFaceName, (LPCTSTR)szFaceName);

        pApp->SetLogCharFormat(pLogCharFormat);

        bRet = true;
	}
    return bRet;
}




/*
 CImageList* CSessionLogDlg::getToolBarImageList()
{
    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();

    CImageList* pImageList = pMainFrame->getToolBarImageList();
    
//    CToolBar* pWndToolBar = pMainFrame->getWndToolBar();
//
//    CToolBarCtrl& rToolBarCtrl = pWndToolBar->GetToolBarCtrl();
//    CImageList* pImageList = rToolBarCtrl.GetImageList();

    return pImageList;
}

void CSessionLogDlg::getToolBarBitmapArray(
                       std::vector<unsigned int>& vecToolbarItemIDs,
                       CImageList* pImageList,
                       CPtrArray& arrayBmpPtr)
{
    std::vector<unsigned int> vecToolbarBtnBitmapIndex;
    GetButtonsBitmapIndex(vecToolbarItemIDs, 
        vecToolbarBtnBitmapIndex);

    // get bitmap array from Toolbar image list by ogiven 
    getBmpArrayFromImageList(pImageList, vecToolbarBtnBitmapIndex, 
        arrayBmpPtr);
}

void CSessionLogDlg::GetButtonsBitmapIndex(
                   std::vector<unsigned int>& vecToolbarItemIDs,
                   std::vector<unsigned int>& vecToolbarBtnBitmapIndex) const
{
    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
    
    CToolBar* pWndToolBar = pMainFrame->getWndToolBar();
    CToolBarCtrl& rToolBarCtrl = pWndToolBar->GetToolBarCtrl();
    
    int nToolBarButtonCount = rToolBarCtrl.GetButtonCount();
    int nToolbarItemCount = vecToolbarItemIDs.size();
    
    int j = 0;
    for (int i = 0; i < nToolBarButtonCount && j < nToolbarItemCount; i++)
    {
        TBBUTTON TBButton;
        BOOL bRes = rToolBarCtrl.GetButton(i, &TBButton);

        unsigned int uiID = vecToolbarItemIDs[j];
        if (TBButton.idCommand == uiID)
        {
            vecToolbarBtnBitmapIndex.push_back(TBButton.iBitmap);
            j++;
        }
    }
}

void CSessionLogDlg::getBmpArrayFromImageList(
                                CImageList* pImageList,
                                std::vector<unsigned int>& vecToolbarBtnIndexes,
                                CPtrArray& aBmpPtrs)
{
    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
    
    int iBmp = 0;
    int nMenuItemCount = vecToolbarBtnIndexes.size();
    for (int i = 0; i < nMenuItemCount; i++)
    {
        CBitmap* pBitmap = (CBitmap*)aBmpPtrs[i];   //Bmp++];
        int im = vecToolbarBtnIndexes[i];
        pMainFrame->GetImageFromList(pImageList, im, pBitmap);
    }
}
*/



//void CSessionLogDlg::getToolBarCmdIndexes(
//    std::vector<unsigned int>& vecToolbarItemIDs,
//    std::vector<unsigned int>& vecToolbarBtnIndexes)
//{
//    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
//    
//    CToolBar* pWndToolBar = pMainFrame->getWndToolBar();
//    CToolBarCtrl& rToolBarCtrl = pWndToolBar->GetToolBarCtrl();
//    int nToolBarButtonCount = rToolBarCtrl.GetButtonCount();
//
//    int nToolbarItemCount = vecToolbarItemIDs.size();
//    for (int i = 0; i < nToolbarItemCount; i++)
//    {
//        unsigned int uiID = vecToolbarItemIDs[i];
//        unsigned int uiCmdIndex = rToolBarCtrl.CommandToIndex(uiID);
//        vecToolbarBtnIndexes.push_back(uiCmdIndex);
//    }
//}

//bool CSessionLogDlg::SetBitmapToMenuFromToolbar(
//    CMenu* menu, CImageList* pImageList,
//    CBitmap& bitmapCut, CBitmap& bitmapCopy, CBitmap& bitmapPaste,
//    CBitmap& bitmapDelete, CBitmap& bitmapProperties)
//{
//    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
//    
//    //ID_EDIT_CUT
//    pMainFrame->GetImageFromList(pImageList, 4, &bitmapCut);
//    
//    BOOL bCut = menu->SetMenuItemBitmaps(ID_POPUP_CUT, MF_BYCOMMAND,
//            &bitmapCut, &bitmapCut);
//
//    //ID_EDIT_COPY
//    pMainFrame->GetImageFromList(pImageList, 5, &bitmapCopy);
//    BOOL bCopy = menu->SetMenuItemBitmaps(ID_POPUP_COPY, MF_BYCOMMAND,
//            &bitmapCopy, &bitmapCopy);
//
//    //ID_EDIT_PASTE
//    pMainFrame->GetImageFromList(pImageList, 6, &bitmapPaste);
//    BOOL bPaste = menu->SetMenuItemBitmaps(ID_POPUP_PASTE, MF_BYCOMMAND,
//            &bitmapPaste, &bitmapPaste);
//
//    //ID_EDIT_CLEAR_CONTENTS
//    pMainFrame->GetImageFromList(pImageList, 7, &bitmapDelete);
//    BOOL bDelete = menu->SetMenuItemBitmaps(ID_POPUP_CLEAR, MF_BYCOMMAND,
//            &bitmapDelete, &bitmapDelete);
//    
//    //ID_VIEW_PROPERTIES
//    pMainFrame->GetImageFromList(pImageList, 8, &bitmapProperties);
//    BOOL bProperties = menu->SetMenuItemBitmaps(ID_POPUP_PROPERTY, MF_BYCOMMAND,
//            &bitmapProperties, &bitmapProperties);
//
//
//    return true;
//}

//bool CSessionLogDlg::getBmpArrayFromImageList(
//                                CImageList* pImageList,
//                                std::vector<unsigned int>& vecToolbarBtnIndexes,
//                                CPtrArray& aBmpPtrs)
//{
//    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
//    
//    int iBmp = 0;
//    int nMenuItemCount = vecToolbarBtnIndexes.size();
//    for (int i = 0; i < nMenuItemCount; i++)
//    {
//        CBitmap* pBitmap = (CBitmap*)aBmpPtrs[i];   //Bmp++];
//        int im = vecToolbarBtnIndexes[i];
//        pMainFrame->GetImageFromList(pImageList, im, pBitmap);
//    }
//
////    int im = 4;
////    //ID_EDIT_CUT
////    CBitmap* pBitmap = (CBitmap*)aBmpPtrs[iBmp++];
////    pMainFrame->GetImageFromList(pImageList, im++, pBitmap);
////    
////
////    //ID_EDIT_COPY
////    pBitmap = (CBitmap*)aBmpPtrs[iBmp++];
////    pMainFrame->GetImageFromList(pImageList, im++, pBitmap);
////
////    //ID_EDIT_PASTE
////    pBitmap = (CBitmap*)aBmpPtrs[iBmp++];
////    pMainFrame->GetImageFromList(pImageList, im++, pBitmap);
////
////    //ID_EDIT_CLEAR_CONTENTS
////    pBitmap = (CBitmap*)aBmpPtrs[iBmp++];
////    pMainFrame->GetImageFromList(pImageList, im++, pBitmap);
////    
////    //ID_VIEW_PROPERTIES
////    pBitmap = (CBitmap*)aBmpPtrs[iBmp++];
////    pMainFrame->GetImageFromList(pImageList, im++, pBitmap);
//
//    return true;
//}
//


//bool CSessionLogDlg::SetBitmapToMenuFromArray(CMenu* menu, 
//                                              CPtrArray& aBmpPtrs)
//{
//    unsigned int nPOPPU_IDs[] = 
//    {
//        ID_POPUP_CUT, ID_POPUP_COPY, ID_POPUP_PASTE, ID_POPUP_CLEAR,
//        ID_POPUP_PROPERTY
//    };
//
//    for (int iBmp = 0; iBmp < 5; iBmp++)
//    {
//        CBitmap* pBitmap = (CBitmap*)aBmpPtrs[iBmp];
//        BOOL bImig = menu->SetMenuItemBitmaps(nPOPPU_IDs[iBmp], MF_BYCOMMAND,
//                    pBitmap, pBitmap);
//    }
//    
//    return true;
//}
