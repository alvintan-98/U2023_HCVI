//-----------------------------------------------------------------------------
//
//  Workfile:       MainFrm.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        29/4/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation of the CMainFrame class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           29/4/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "fasim2.h"

#include "MainFrm.h"

#include "ChildFrm.h"

#include "CommandEditorDlg.h"

//#include "SimLogger.h"
////#include "LogFGColorsDlg.h"
#include "LogOptionsDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int MAX_CL_NAME = 256;
BOOL g_bIsSelectedEdit = FALSE;
BOOL g_bIsSelectedRichEdit = FALSE;
HWND g_hwndEdit;
HWND g_hwndRichEdit;

BOOL CALLBACK EnumChildProc(HWND hwndChild, LPARAM lParam);


/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_SYSCOMMAND()
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_COMMAND(ID_FILE_SAVE_SESSION_LOG_AS, OnFileSaveSessionLogAs)
	ON_COMMAND(ID_EDIT_MESSAGE_EDITOR, OnEditMessageEditor)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_COMMAND(ID_EDIT_SELECT_ALL, OnEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, OnUpdateEditSelectAll)
	ON_COMMAND(ID_EDIT_CLEAR_CONTENTS, OnEditClearContents)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEAR_CONTENTS, OnUpdateEditClearContents)
	ON_COMMAND(ID_VIEW_PROPERTIES, OnViewProperties)
	ON_COMMAND(ID_HELP_USER_MANUAL, OnHelpUserManual)
	ON_UPDATE_COMMAND_UI(ID_WINDOW_ARRANGE, OnUpdateWindowArrange)
	ON_COMMAND(ID_POPUP_SELECTALL, OnPopupSelectall)
	ON_COMMAND(ID_POPUP_CLEAR, OnPopupClear)
	ON_COMMAND(ID_POPUP_COPY, OnPopupCopy)
	ON_COMMAND(ID_POPUP_CUT, OnPopupCut)
	ON_COMMAND(ID_POPUP_PASTE, OnPopupPaste)
	ON_UPDATE_COMMAND_UI(ID_POPUP_CUT, OnUpdatePopupCut)
	ON_UPDATE_COMMAND_UI(ID_POPUP_COPY, OnUpdatePopupCopy)
	ON_UPDATE_COMMAND_UI(ID_POPUP_PASTE, OnUpdatePopupPaste)
	ON_UPDATE_COMMAND_UI(ID_POPUP_CLEAR, OnUpdatePopupClear)
	ON_UPDATE_COMMAND_UI(ID_POPUP_SELECTALL, OnUpdatePopupSelectall)
	ON_WM_INITMENU()
	ON_COMMAND(ID_POPUP_PROPERTY, OnPopupProperty)
	ON_COMMAND(ID_POPUP_SAVESESSIONLOGAS, OnPopupSavesessionlogas)
	ON_COMMAND(ID_POPUP_OPTIONS, OnPopupOptions)
	ON_COMMAND(ID_TOOLS_LOGOPTIONS, OnToolsLogoptions)
	ON_UPDATE_COMMAND_UI(ID_TOOLS_LOGOPTIONS, OnUpdateToolsLogoptions)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
    m_pEqCfgData = NULL;

    m_ContxtMenu.LoadMenu(IDR_MENUPOPUP);
}

CMainFrame::~CMainFrame()
{
}

void CMainFrame::OnSysCommand(UINT nID, LPARAM lParam)
{
	if (nID == IDD_STAYONTOP)
    {
        OnStayOnTop();
    }
	else
	{
		CWnd::OnSysCommand(nID, lParam);
	}
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | 
        CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        pSysMenu->AppendMenu(MF_SEPARATOR);
        pSysMenu->AppendMenu(MF_STRING | MF_UNCHECKED, 4, "Always On &Top");
    }

    
    ////***GetWindowPlacement()


CMenu* pMenu = GetMenu();
CMenu* pSubMenu = pMenu;//pMenu->GetSubMenu(0);

// set Bitmap to menu from Toolbar
CBitmap bitmapNew;  //CBitmap bitmapOpen; //CBitmap bitmapPaste;
//m_wndToolBar.setSt
CToolBarCtrl& rToolBarCtrl = m_wndToolBar.GetToolBarCtrl();
rToolBarCtrl.SetState(ID_FILE_SAVE_AS, TBSTATE_HIDDEN);
rToolBarCtrl.SetState(ID_EDIT_CLEAR_CONTENTS, TBSTATE_HIDDEN);
rToolBarCtrl.SetState(ID_VIEW_PROPERTIES, TBSTATE_HIDDEN);
rToolBarCtrl.SetState(ID_TBBUTTON_START, TBSTATE_HIDDEN);

CImageList* pImageList = rToolBarCtrl.GetImageList();
int nImageCount = pImageList->GetImageCount();

CBitmap* pbmpUnchecked = NULL;
CBitmap* pbmpChecked = NULL;
//ID_FILE_NEW
GetImageFromList(pImageList, 1, &bitmapNew);
pbmpUnchecked   = &bitmapNew;
pbmpChecked     = &bitmapNew;
BOOL bSet = pSubMenu->SetMenuItemBitmaps(ID_FILE_NEW, MF_BYCOMMAND,
        pbmpUnchecked, pbmpChecked);

/*
//ID_EDIT_COPY
GetImageFromList(pImageList, 4, &bitmapCopy);
pbmpUnchecked = &bitmapCopy;
pbmpChecked = &bitmapCopy;//bmpChecked;
BOOL bCopy = menu->SetMenuItemBitmaps(ID_POPUP_COPY, MF_BYCOMMAND,
        pbmpUnchecked, pbmpChecked);

//ID_EDIT_PASTE
GetImageFromList(pImageList, 5, &bitmapPaste);
pbmpUnchecked = &bitmapPaste;
pbmpChecked = &bitmapPaste;//bmpChecked;
BOOL bPaste = menu->SetMenuItemBitmaps(ID_POPUP_PASTE, MF_BYCOMMAND,
        pbmpUnchecked, pbmpChecked);

*/



	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

    AfxInitRichEdit();

    //StayOnTop(m_bAlwaysOnTop);

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CMDIFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

    

//    CMenu* pSysMenu = ::GetSystemMenu((TRUE);
//    HMENU hSysMenu = GetSystemMenu(FALSE);
//CMenu* pSysMenu = LoadMenu(((FALSE);
//if (pSysMenu != NULL)
//{
//    pSysMenu->AppendMenu(MF_SEPARATOR);
//    pSysMenu->AppendMenu(MF_STRING, IDM_STAYONTOP, "Always On &Top");
//}


	cs.style = WS_OVERLAPPED | WS_CAPTION | FWS_ADDTOTITLE  | 
               WS_THICKFRAME | WS_SYSMENU | 
               WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_MAXIMIZE;

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers

void CMainFrame::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
    TRACE("*** Start closing CMainFrame::OnClose\n");

    //	
	CMDIFrameWnd::OnClose();
}


//////////////////////////////////////////////////////////////////////////

/**
* Create new CEqCfgData object. 
*
* @return A pointer to the new created CEqCfgData object.
*/
CEqCfgData*  CMainFrame::CreateNewEquipment(void)
{
    m_pEqCfgData = new CEqCfgData;
    return m_pEqCfgData;
}

bool CMainFrame::SetNewEquipment()
{
    bool bEqIsNew = true;

    m_pPropSheet = new CPropSheet("Equipment options");
    m_pPropSheet->m_pEqCfgData = NULL;
    if (m_pPropSheet->DoModal() == IDOK)
    {
        CEqCfgData*  pEqCfgData = CreateNewEquipment();

        SetEquipmentData(m_pPropSheet, pEqCfgData);

        bEqIsNew = !IsExistEq(pEqCfgData);

        if (bEqIsNew)
            AddEqCfgData(pEqCfgData);
        else
        {
            delete pEqCfgData;
            AfxMessageBox("Equipment is already existed", 
                           MB_OK | MB_ICONINFORMATION);
        }
    }
    else 
        bEqIsNew = false;
    
    delete m_pPropSheet;

    return bEqIsNew;
}


bool CMainFrame::IsExistEq(CEqCfgData*  pEqCfgData)
{
    bool bIsExistEq = false;
    POSITION pos = m_listEqCfgData.GetHeadPosition();
    while (pos)
    {
        CEqCfgData*  pNextEq = (CEqCfgData*) m_listEqCfgData.GetNext(pos);

        int nComp = pEqCfgData->Compare(pNextEq);
        if (nComp == 0)
        {
            bIsExistEq = true;
            break;
        }
    }
    return bIsExistEq;
}


void CMainFrame::AddEqCfgData(CEqCfgData*  pEqCfgData)
{
    m_listEqCfgData.AddTail(pEqCfgData);
}

void CMainFrame::RemoveEqCfgData(CEqCfgData*  pEqCfgData)
{
    // Clean up m_listEqCfgData Objects
    POSITION position = m_listEqCfgData.Find(pEqCfgData);
    if (position)
        m_listEqCfgData.RemoveAt(position);
}


CEqCfgData* CMainFrame::GetBackEqCfgData()
{
    if (m_listEqCfgData.IsEmpty())
        return NULL;
    else
        return (CEqCfgData*)m_listEqCfgData.GetTail();
}

CEqCfgData* CMainFrame::GetLastEqCfgData()
{
    return m_pEqCfgData;
}


//  private:
//
//  Set Equipment Data from Property sheet. 
void CMainFrame::SetEquipmentData(CPropSheet* pCPropSheet,
                                  CEqCfgData* pEqCfgData)
{
    pEqCfgData->SetID(pCPropSheet->m_PropertyPageNet.m_EqID);
    pEqCfgData->SetNetAddress(pCPropSheet->m_PropertyPageNet.m_szIPAddress);
    pEqCfgData->SetNetPort(pCPropSheet->m_PropertyPageNet.m_Port);

    pEqCfgData->SetCAValue(pCPropSheet->m_PropertyPageTO.m_CA);
    pEqCfgData->SetT3Value(pCPropSheet->m_PropertyPageTO.m_T3);
    pEqCfgData->SetT5Value(pCPropSheet->m_PropertyPageTO.m_T5);
    pEqCfgData->SetT6Value(pCPropSheet->m_PropertyPageTO.m_T6);

    pEqCfgData->SetSECSMsgBufferSize(pCPropSheet->m_PropertyPageBuf.m_BufSize);
    pEqCfgData->SetSECSMsgBufferCount(pCPropSheet->m_PropertyPageBuf.m_VectorSize);

    pEqCfgData->SetEqName();
}



//////////////////////////////////////////////////////////////////////////
//  Menu command handlers

//  File
void CMainFrame::OnFileSaveSessionLogAs() 
{
    ((CChildFrame*)GetActiveFrame())->SaveAsSessionLog();
}


//  Edit
void CMainFrame::OnEditUndo() 
{

}

void CMainFrame::OnEditCut() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->Cut();
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->Cut();
    }
}

void CMainFrame::OnEditCopy() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->Copy();
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->Copy();
    }
}

void CMainFrame::OnEditPaste() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->Paste();
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->Paste();
    }
}


void CMainFrame::OnEditClearContents() 
{

    if (g_bIsSelectedEdit)
    {
        CEdit* pEdit = (CEdit*)FromHandle(g_hwndEdit);
        pEdit->SetSel(0, -1);
        pEdit->ReplaceSel("");
    }

    if (g_bIsSelectedRichEdit)
    {
        if (AfxMessageBox("Do you want to clear the session log?", 
                MB_YESNO) == IDYES)
        {
            CRichEditCtrl* pEdit = (CRichEditCtrl*)FromHandle(g_hwndRichEdit);
            pEdit->SetSel(0, -1);
            pEdit->ReplaceSel("");
        }
    }
    
    // Check Smart Console      [April 25, 2006]
    //if (bEnableCut)   [April 25, 2006]
    {
        CWnd* pWndFocus = GetFocus();
        HWND hWndFocus = pWndFocus->GetSafeHwnd();

        HWND hConsole_hWnd = ((CChildFrame*)GetActiveFrame())->GetConsoleHWND();
        if ( hWndFocus == hConsole_hWnd)
        {
              BOOL bEnableCut = ((CChildFrame*)GetActiveFrame())->GetConsoleSelEditing();

              CRichEditCtrl* pEdit = (CRichEditCtrl*)FromHandle(g_hwndRichEdit);
              pEdit->SetSel(0, -1);
              pEdit->ReplaceSel(">");
        }
    }

}

void CMainFrame::OnEditSelectAll() 
{
    if (g_bIsSelectedEdit)
    {
        ((CEdit*)FromHandle(g_hwndEdit))->SetSel(0, -1);
    }

    if (g_bIsSelectedRichEdit)
    {
        ((CRichEditCtrl*)FromHandle(g_hwndRichEdit))->SetSel(0, -1);
    }
}

void CMainFrame::OnEditMessageEditor() 
{
	CCommandEditorDlg	dlg(this);
    dlg.m_pCmdFileName = ((CFasim2App*)AfxGetApp())->GetCmdMsgCfgFile();
    
	dlg.DoModal();
}

void CMainFrame::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
    BOOL bEnableCut = FALSE;
    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();
    LONG nlWindowLong = GetWindowLong(hWndFocus, GWL_STYLE);

    RECT rcClient;
    g_bIsSelectedEdit = FALSE;
    g_bIsSelectedRichEdit = FALSE;

    HWND hWnd = this->m_hWnd;
    EnumChildWindows(hWnd,  //AfxGetApp()->GetMainWnd()->m_hWnd,
                     EnumChildProc, (LPARAM) &rcClient); 

    bEnableCut = !(nlWindowLong & ES_READONLY);
    bEnableCut &= g_bIsSelectedEdit || g_bIsSelectedRichEdit;

    // Check Smart Console
    if (bEnableCut)
    {
        HWND hConsole_hWnd = ((CChildFrame*)GetActiveFrame())->GetConsoleHWND();
        if ( hWndFocus == hConsole_hWnd)
              bEnableCut = ((CChildFrame*)GetActiveFrame())->GetConsoleSelEditing();
    }

    pCmdUI->Enable(bEnableCut);
}

void CMainFrame::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
    RECT rcClient;
    g_bIsSelectedEdit = FALSE;
    g_bIsSelectedRichEdit = FALSE; 

    HWND hWnd = this->m_hWnd;
    EnumChildWindows(hWnd,  //AfxGetApp()->GetMainWnd()->m_hWnd,
                     EnumChildProc, (LPARAM) &rcClient); 

    pCmdUI->Enable(g_bIsSelectedEdit || g_bIsSelectedRichEdit);
}

void CMainFrame::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
    BOOL bEnablePaste = FALSE;

    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();

    char szClassName[MAX_CL_NAME];
    int iRes = GetClassName(hWndFocus, szClassName, MAX_CL_NAME);

    LONG nlWindowLong = GetWindowLong(hWndFocus, GWL_STYLE);
    if ( strcmp(szClassName, "Edit") == 0)
    {
        bEnablePaste = !(nlWindowLong & ES_READONLY);
        g_bIsSelectedEdit = TRUE;
        g_hwndEdit = hWndFocus;
    }
    else if (strcmp(szClassName, "RICHEDIT") == 0)
    {
        bEnablePaste = !(nlWindowLong & ES_READONLY);
        g_bIsSelectedRichEdit = TRUE;
        g_hwndRichEdit = hWndFocus;
    }

    // Check Smart Console
    if (bEnablePaste)
    {
        HWND hConsole_hWnd = ((CChildFrame*)GetActiveFrame())->GetConsoleHWND();
        if ( hWndFocus == hConsole_hWnd)
              bEnablePaste = ((CChildFrame*)GetActiveFrame())->GetConsoleSelEditing();
    }

    if (bEnablePaste)
    {
        bEnablePaste = FALSE;
        if (::OpenClipboard(NULL))
	    {
            BOOL bIsClipboardFormatAvailable = 
                            IsClipboardFormatAvailable(CF_TEXT);
		    if (IsClipboardFormatAvailable(CF_TEXT))
		    {
                bEnablePaste = TRUE;
            }
            CloseClipboard();
        }
    }

    pCmdUI->Enable(bEnablePaste);
}
    
void CMainFrame::OnUpdateEditClearContents(CCmdUI* pCmdUI) 
{
    BOOL bEnableClearContent = FALSE;

    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();

    char szClassName[MAX_CL_NAME];
    int iRes = GetClassName(hWndFocus, szClassName, MAX_CL_NAME);

    if( strcmp(szClassName, "Edit") == 0 )
    {
        bEnableClearContent = TRUE;
        g_bIsSelectedEdit = TRUE;
        g_hwndEdit = hWndFocus;
    }
    else if (strcmp(szClassName, "RICHEDIT") == 0)
    {
        bEnableClearContent = TRUE;
        g_bIsSelectedRichEdit = TRUE;
        g_hwndRichEdit = hWndFocus;
    }
    
    pCmdUI->Enable(bEnableClearContent);
}

                                                        
void CMainFrame::OnUpdateEditSelectAll(CCmdUI* pCmdUI)
{
    BOOL bEnableSelectAll = FALSE;

    CWnd* pWndFocus = GetFocus();
    HWND hWndFocus = pWndFocus->GetSafeHwnd();

    char szClassName[MAX_CL_NAME];
    int iRes = GetClassName(hWndFocus, szClassName, MAX_CL_NAME);

    if( strcmp(szClassName, "Edit") == 0 )
    {
        bEnableSelectAll = TRUE;
        g_bIsSelectedEdit = TRUE;
        g_hwndEdit = hWndFocus;
    }
    else if (strcmp(szClassName, "RICHEDIT") == 0)
    {
        bEnableSelectAll = TRUE;
        g_bIsSelectedRichEdit = TRUE;
        g_hwndRichEdit = hWndFocus;
    }
    
    pCmdUI->Enable(bEnableSelectAll);
}


//  View

void CMainFrame::OnViewProperties() 
{
    CPropSheet PropSheet("Equipment options");

    CEqCfgData* pEqCfgData = 
                ((CChildFrame*)GetActiveFrame())->GetEqCfgData();

    PropSheet.m_pEqCfgData = pEqCfgData;
    PropSheet.m_bEnable = FALSE;
    PropSheet.DoModal();
}


void CMainFrame::StayOnTop(BOOL bTopmost) const
{	
    CRect rect;

    // get the current window size and position
    GetWindowRect(rect);

    // now change the size, position, and Z order 
    // of the window.
    if (bTopmost)
    {
        ::SetWindowPos(m_hWnd, HWND_TOPMOST, 
            rect.left,	rect.top, rect.Width(), 
            rect.Height(), SWP_SHOWWINDOW);
    }
    else
    {
        ::SetWindowPos(m_hWnd, HWND_NOTOPMOST,
            rect.left, rect.top, rect.Width(), 
            rect.Height(), SWP_SHOWWINDOW);
    }
}

void CMainFrame::OnStayOnTop() const
{
    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        UINT state = pSysMenu->GetMenuState(IDD_STAYONTOP, MF_BYCOMMAND);
        ASSERT(state != 0xFFFFFFFF);

        if (state & MF_CHECKED)
        {
            pSysMenu->CheckMenuItem(IDD_STAYONTOP, MF_UNCHECKED | MF_BYCOMMAND);
            StayOnTop(FALSE);
        }
        else
        {
            pSysMenu->CheckMenuItem(IDD_STAYONTOP, MF_CHECKED | MF_BYCOMMAND);
            StayOnTop(TRUE);
        }
    }
}


//  Tools 
void CMainFrame::OnToolsLogoptions() 
{
    ((CChildFrame*)GetActiveFrame())->SetLogOptions();
}

void CMainFrame::OnUpdateToolsLogoptions(CCmdUI* pCmdUI) 
{
    CFrameWnd* pFrameWnd = ((CChildFrame*)GetActiveFrame());
    CDocument* pDocument = pFrameWnd->GetActiveDocument();
    if (pDocument)
    {
         pCmdUI->Enable(TRUE);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    }
    CView* pView = pFrameWnd->GetActiveView();
    CRuntimeClass* pRuntimeClass = pFrameWnd->GetRuntimeClass();
	//CDocument* pDocument2 = pView->GetDocument();
}


// Help

///////////////////////////////////////////////////////////////////////////////
//  void CMainFrame::OnHelpUserManual()
//
//  Description:        Function displays fasim help information.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           The help information is placed in separate file.
//
///////////////////////////////////////////////////////////////////////////////
void CMainFrame::OnHelpUserManual() 
{
    const char* buffer = ((CFasim2App*)AfxGetApp())->GetCurDir();
    
    CString szCurDir;
    szCurDir.Format(_T("%s//%s"),
                buffer, CONFIG_FOLDER_NAME);

    HINSTANCE hInstance = 
		ShellExecute(this->m_hWnd, "open", HLP_FILE_NAME,
					NULL, szCurDir, SW_MAXIMIZE);

    if ((long)hInstance <= 32)
	{
        CString szMsg(_T("Help not available."));
        AfxMessageBox(szMsg, MB_ICONINFORMATION);
	}
}

void CMainFrame::OnUpdateWindowArrange(CCmdUI* pCmdUI) 
{
    bool bFoundIconicChild = false;

    POSITION pos = m_listEqCfgData.GetHeadPosition();
    while (pos)
    {
        CEqCfgData*  pNextEq = (CEqCfgData*) m_listEqCfgData.GetNext(pos);
        
        if (pNextEq->m_pWnd && pNextEq->m_pWnd->IsIconic())
        {
            bFoundIconicChild = true;
            break;
        }
    }

    if (bFoundIconicChild)
        pCmdUI->Enable(TRUE);
    else 
        pCmdUI->Enable(FALSE);
}



//  Checks: Is there a selected text in an Edit or RichEdit boxes.
//  The correspondence global variable
//      g_bIsSelectedEdit or g_bIsSelectedRichEdit takes on a TRUE value
//      
BOOL CALLBACK EnumChildProc(HWND hwndChild, LPARAM lParam) 
{ 
    char szClassName[MAX_CL_NAME];
    
    int iRes = GetClassName(hwndChild, szClassName, MAX_CL_NAME);

    if(strcmp(szClassName, "Edit") == 0)
    {
        int iChild = GetWindowLong(hwndChild, GWL_ID); 

        CEdit* pEdit = (CEdit*)CWnd::FromHandle(hwndChild);

        int iSelBegin = 0;
        int iSelEnd = 0;
        
        pEdit->GetSel(iSelBegin, iSelEnd);
                
        //if there is a selection and the focus is in current window
        if(iSelBegin != iSelEnd && (GetFocus() == hwndChild))
        {                
            g_bIsSelectedEdit |= TRUE;
            g_hwndEdit = hwndChild;
        }
    }
    else if(strcmp(szClassName, "RICHEDIT") == 0)
    {
        int iChild = GetWindowLong(hwndChild, GWL_ID); 

        CRichEditCtrl* pRichEdit = (CRichEditCtrl*)CWnd::FromHandle(hwndChild);

        CHARRANGE cr;
        pRichEdit->GetSel(cr);
                
        //if there is a selection and the focus is in current window
        if(cr.cpMin != cr.cpMax && (GetFocus() == hwndChild))
        {                
           g_bIsSelectedRichEdit |= TRUE;
           g_hwndRichEdit = hwndChild;
        }
    }
        
    return TRUE; 
} 



//////////////////////////////////////////////////////////////////////////

void CMainFrame::BroadCast(WPARAM wParam)
{
    POSITION pos = m_listEqCfgData.GetHeadPosition();
    while (pos)
    {
        CEqCfgData*  pNextEq = (CEqCfgData*) m_listEqCfgData.GetNext(pos);
        CWnd* pChildWnd = pNextEq->m_pWnd;
        pChildWnd->PostMessage(WM_CONTROL_EQ_LOG, wParam);
    }
}


CMenu* CMainFrame::getContxtMenu()
{
    return &m_ContxtMenu;
}


CToolBar* CMainFrame::getWndToolBar()
{
    return &m_wndToolBar;
}

//////////////////////////////////////////////////////////////////////////
// Floating pop-up menu 

void CMainFrame::OnPopupCut() 
{
    OnEditCut();
}

void CMainFrame::OnPopupCopy() 
{
    OnEditCopy();
}

void CMainFrame::OnPopupPaste() 
{
    OnEditPaste();
}

void CMainFrame::OnPopupClear() 
{
    OnEditClearContents();
}

void CMainFrame::OnPopupSelectall() 
{
	OnEditSelectAll();
}


void CMainFrame::OnPopupOptions() 
{
    ((CChildFrame*)GetActiveFrame())->SetLogOptions();
	
}

void CMainFrame::OnPopupProperty() 
{
	OnViewProperties();
}

void CMainFrame::OnPopupSavesessionlogas() 
{
    OnFileSaveSessionLogAs();
}


void CMainFrame::OnUpdatePopupCut(CCmdUI* pCmdUI) 
{
    OnUpdateEditCut(pCmdUI);	
}

void CMainFrame::OnUpdatePopupCopy(CCmdUI* pCmdUI) 
{
    OnUpdateEditCopy(pCmdUI);
}

void CMainFrame::OnUpdatePopupPaste(CCmdUI* pCmdUI) 
{
    OnUpdateEditPaste(pCmdUI);
}


void CMainFrame::OnUpdatePopupClear(CCmdUI* pCmdUI) 
{
    OnUpdateEditClearContents(pCmdUI);
}

void CMainFrame::OnUpdatePopupSelectall(CCmdUI* pCmdUI) 
{
    OnUpdateEditSelectAll(pCmdUI);
}


void CMainFrame::getToolBarBitmapArray(
                       std::vector<unsigned int>& vecToolbarItemIDs,
                       CPtrArray& arrayBmpPtr)
{
    CImageList* pImageList = getToolBarImageList();

    std::vector<unsigned int> vecToolbarBtnBitmapIndex;
    GetButtonsBitmapIndex(vecToolbarItemIDs, vecToolbarBtnBitmapIndex);

    // get bitmap array from Toolbar image list by ogiven 
    getBmpArrayFromImageList(pImageList, vecToolbarBtnBitmapIndex, 
        arrayBmpPtr);
}



CImageList* CMainFrame::getToolBarImageList()
{
    CToolBar* pWndToolBar = getWndToolBar();

    CToolBarCtrl& rToolBarCtrl = pWndToolBar->GetToolBarCtrl();
    
    CImageList* pImageList = rToolBarCtrl.GetImageList();

    return pImageList;
}

void CMainFrame::getToolBarBitmapArray(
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

void CMainFrame::GetButtonsBitmapIndex(
                   std::vector<unsigned int>& vecToolbarItemIDs,
                   std::vector<unsigned int>& vecToolbarBtnBitmapIndex) const
{
    //const CToolBar* pWndToolBar = getWndToolBar();
    const CToolBar* pWndToolBar = &m_wndToolBar;
    CToolBarCtrl& rToolBarCtrl = pWndToolBar->GetToolBarCtrl();
    
    int nToolBarButtonCount = rToolBarCtrl.GetButtonCount();
    int nToolbarItemCount = vecToolbarItemIDs.size();
    
    for (int k = 0; k < nToolbarItemCount; k++)
    {
        unsigned int uiID = vecToolbarItemIDs[k];

        for (int i = 0; i < nToolBarButtonCount; i++)
        {
            
            TBBUTTON TBButton;
            BOOL bRes = rToolBarCtrl.GetButton(i, &TBButton);

            unsigned int uiID = vecToolbarItemIDs[k];
            if (TBButton.idCommand == uiID)
            {
                vecToolbarBtnBitmapIndex.push_back(TBButton.iBitmap);
                break;
            }
        }
    }
}



void CMainFrame::getBmpArrayFromImageList(
                            CImageList* pImageList,
                            std::vector<unsigned int>& vecToolbarBtnIndexes,
                            CPtrArray& arrayBmpPtr)
{
    int iBmp = 0;
    int nMenuItemCount = vecToolbarBtnIndexes.size();
    int nImageCount = pImageList->GetImageCount();
    if (nMenuItemCount > pImageList->GetImageCount())
    {
        nMenuItemCount = pImageList->GetImageCount();

    }

    if (nMenuItemCount > arrayBmpPtr.GetSize())
    {
        nMenuItemCount = arrayBmpPtr.GetSize();
    }
    for (int i = 0; i < nMenuItemCount; i++)
    {
        CBitmap* pBitmap = (CBitmap*)arrayBmpPtr[i];   //Bmp++];
        int im = vecToolbarBtnIndexes[i];
        GetImageFromList(pImageList, im, pBitmap);
    }
    //catch(FAHSErrCode& exc)
}

/**
* Gets Image (CBitmap object) from list of images (CImageList object) by image 
* index.
*
* @param    lstImages A pointer to CImageList object.
*
* @param    nImage An index.of the desired image.
*
* @param    destBitmap The pointer to the destination bitmap CBitmap object.
*/
void CMainFrame::GetImageFromList(CImageList *lstImages, 
                                  int nImage, CBitmap* destBitmap)
{    
     CImageList tmpList;
     tmpList.Create(lstImages);
     
    //swap the requested image to the first spot in the list 
    tmpList.Copy( 0, nImage, ILCF_SWAP );
    
    IMAGEINFO lastImage;
    tmpList.GetImageInfo(0, &lastImage);
    
    //Create a Compatible Device Context using the valid DC of the calling window.
    CDC dcMem;
    dcMem.CreateCompatibleDC (GetWindowDC()); 
    
    //This rect simply stored the size of the image we need
    CRect rect (lastImage.rcImage);
    
    //Using the bitmap passed in, Create a bitmap compatible with the window DC.
    //The bitmap needs to be a certain size.
    destBitmap->CreateCompatibleBitmap(this->GetWindowDC(), 
                                       rect.Width (), rect.Height ());
    
    //Select the new destination bitmap into the DC we created above
    CBitmap* pBmpOld = dcMem.SelectObject (destBitmap);
    
    //This call apparently "draws" the bitmap from the list, onto the new 
    //destination bitmap
    tmpList.DrawIndirect(&dcMem, 0, CPoint(0, 0), 
        CSize(rect.Width(), rect.Height()), CPoint(0, 0));
    
    //cleanup by reselecting the old bitmap object into the DC.
    dcMem.SelectObject (pBmpOld);
}


void CMainFrame::OnInitMenu(CMenu* pMenu) 
{
	CMDIFrameWnd::OnInitMenu(pMenu);

	// TODO: Add your message handler code here
	
}



//void CMainFrame::GetButtonsBitmapIndex(
//                   std::vector<unsigned int>& vecToolbarItemIDs,
//                   std::vector<unsigned int>& vecToolbarBtnBitmapIndex) const
//{
//    //const CToolBar* pWndToolBar = getWndToolBar();
//    const CToolBar* pWndToolBar = &m_wndToolBar;
//    CToolBarCtrl& rToolBarCtrl = pWndToolBar->GetToolBarCtrl();
//    
//    int nToolBarButtonCount = rToolBarCtrl.GetButtonCount();
//    int nToolbarItemCount = vecToolbarItemIDs.size();
//    
//    int j = 0;
//    for (int i = 0; i < nToolBarButtonCount && j < nToolbarItemCount; i++)
//    {
//        TBBUTTON TBButton;
//        BOOL bRes = rToolBarCtrl.GetButton(i, &TBButton);
//
//        for (int k = 0; k < nToolbarItemCount; k++)
//        {
//            unsigned int uiID = vecToolbarItemIDs[k];
//            if (TBButton.idCommand == uiID)
//            {
//                vecToolbarBtnBitmapIndex.push_back(TBButton.iBitmap);
//                j++;
//                break;
//            }
//        }
//    }
//}
