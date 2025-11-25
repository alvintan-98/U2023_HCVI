//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      5 $
//  $Date:          06.05.05 14:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The member 
//                      m_bSetFocus,
//                  and message handlers
//                      void CSmartConsole::OnSetFocus(CWnd* pOldWnd) 
//                      void CSmartConsole::OnKillFocus(CWnd* pNewWnd) 
//                  are added.
//                  The functions
//                      BOOL CSmartConsole::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
//                      BOOL CSmartConsole::PreTranslateMessage(MSG* pMsg) 
//                  are modified $
//  ---------------------------------------------------------------------------
//
//  $Revision:      4 $
//  $Date:          11.02.05 14:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The pop-up menu item Command list and function 
//                      void CSmartConsole::OnPopupCommandlist()
//                  are changed by the menu item Message List and functions 
//                      void CSmartConsole::OnPopupMessageList()
//                  The pop-up menu item Run and function
//                      void CSmartConsole::OnPopupRun()
//                  are added $
//-----------------------------------------------------------------------------
//
//  $Revision:      3 $
//  $Date:          08.02.05 14:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The member 
//                      m_bSelEditing,
//                  function
//                      BOOL CSmartConsole::GetSelEditing()
//                  and message handler
//                      void CSmartConsole::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
//                  are added.
//                  The function
//                      BOOL CSmartConsole::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
//                  is modified $
//  ---------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          09.12.04 12:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The functions
//                      void CSmartConsole::OnPopupCommandlist()
//                      void CSmartConsole::OnPopupShowtooltips()
//                  are added.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      SmartConsole.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    Implementation of the CSmartConsole class.
//
//-----------------------------------------------------------------------------

// SmartConsole.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>
#include "SmartConsole.h"
#include "ChoiseDlg.h"
#include "Hint.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static AFX_EXTENSION_MODULE SmartConsoleDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("*** SMARTCONSOLE.DLL Initializing!\n");
		
		if (!AfxInitExtensionModule(SmartConsoleDLL, hInstance))
			return 0;

        new CDynLinkLibrary(SmartConsoleDLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("*** SMARTCONSOLE.DLL Terminating!\n");
		AfxTermExtensionModule(SmartConsoleDLL);
	}
	return 1;
}


#define CMD_PROMPT		">"
#define MAX_LINE_LEN	1024
#define HELP_SIGN		"?"
//  Help text definition
#define	HELP_TEXT_CMD       "HELP: \nShortcuts:\n"
#define	HELP_TEXT_TAB       "\tTab - show message list \n"
#define	HELP_TEXT_EDIT_COPY  "\tCtrl+C - copy selected text into clipboard\n"
#define	HELP_TEXT_EDIT_CUT   "\tCtrl+X - cut selection into clipboard\n"
#define	HELP_TEXT_EDIT_PASTE "\tCtrl+V - paste clipboard content into console\n"
#define	HELP_TEXT_EDIT  HELP_TEXT_EDIT_COPY HELP_TEXT_EDIT_CUT HELP_TEXT_EDIT_PASTE

#define	HELP_TEXT_COLOR    "Colours:\n"
#define	HELP_TEXT_BLACK     "\tBlack color - prompt\n"
#define	HELP_TEXT_B         "\tBlue color - information\n"
#define	HELP_TEXT_G         "\tGreen color - help\n"
#define	HELP_TEXT_R         "\tRed color - error"
#define	HELP_TEXT_COLORS HELP_TEXT_COLOR HELP_TEXT_BLACK HELP_TEXT_B HELP_TEXT_G HELP_TEXT_R

#define	HELP_TEXT_COMMANDS  HELP_TEXT_CMD HELP_TEXT_TAB HELP_TEXT_EDIT

#define	HELP_TEXT       HELP_TEXT_COMMANDS HELP_TEXT_COLORS     

int	Min(int nFirst, int nSecond)
{
	if (nFirst < nSecond)
		return nFirst;
	return nSecond;
}

BOOL	CopyToClipboard(HWND hWnd, const char* szText)
{
	if (::OpenClipboard(hWnd))
	{
		HANDLE hMem = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE,
                                  strlen(szText) + 1);
		char* szClp = (char*)GlobalLock(hMem);
		strcpy(szClp, szText);
		GlobalUnlock(hMem);
		SetClipboardData(CF_TEXT, hMem);
		CloseClipboard();
		return TRUE;
	}
	return FALSE;
}

BOOL	GetClipboardData(HWND hWnd, CString& sData)
{
	BOOL	bSuccess;

	if (::OpenClipboard(hWnd))
	{
		if (IsClipboardFormatAvailable(CF_TEXT))
		{
			HANDLE hMem = GetClipboardData(CF_TEXT);
			sData = (char*)GlobalLock(hMem);
			GlobalUnlock(hMem);
			sData.Remove('\n');
			sData.Remove('\r');
			bSuccess = TRUE;
		}
		else
			bSuccess = FALSE;
		CloseClipboard();
	}
	else
		bSuccess = FALSE;
	return bSuccess;
}

/////////////////////////////////////////////////////////////////////////////
// CSmartConsole

CSmartConsole::CSmartConsole()
{
	m_pFunc = NULL;
	m_pParam = NULL;
	m_arrCmds.SetSize(0);
	m_nCurCmd = 0;
	m_pCommands = NULL;
	m_pCurCmd = NULL;
	m_arrPositions.SetSize(0);
	m_arrParamSet.SetSize(0);
	m_pHint = new CHint();
	m_bEnterPressed = FALSE;
	m_bMoveSel = FALSE;
	m_bSmart = TRUE;

    m_bSelEditing = FALSE;
    m_bSetFocus = FALSE;
}

CSmartConsole::~CSmartConsole()
{
////	delete m_pListBox;
	delete m_pHint;
	if (m_pCurCmd)
		m_pCommands->DeleteObject(m_pCurCmd);
}


BEGIN_MESSAGE_MAP(CSmartConsole, CRichEditCtrl)
	//{{AFX_MSG_MAP(CSmartConsole)
	ON_WM_KEYUP()
	ON_WM_KEYDOWN()
	ON_WM_CHAR()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SETCURSOR()
	ON_COMMAND(ID_POPUP_MESSAGE_LIST, OnPopupMessageList)
	ON_COMMAND(ID_POPUP_SHOWTOOLTIPS, OnPopupShowtooltips)
	ON_COMMAND(ID_POPUP_RUN, OnPopupRun)
	ON_COMMAND(ID_POPUP_SAVE, OnPopupSave)
	ON_COMMAND(ID_POPUP_CLEAR, OnPopupClear)
	ON_COMMAND(ID_POPUP_COPY, OnPopupCopy)
	ON_COMMAND(ID_POPUP_CUT, OnPopupCut)
	ON_COMMAND(ID_POPUP_PASTE, OnPopupPaste)
	ON_COMMAND(ID_POPUP_HELP, OnPopupHelp)
	ON_UPDATE_COMMAND_UI(ID_POPUP_CUT, OnUpdatePopupCut)
	ON_UPDATE_COMMAND_UI(ID_POPUP_PASTE, OnUpdatePopupPaste)
	ON_WM_VSCROLL()
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSmartConsole message handlers

BOOL CSmartConsole::Create(DWORD dwStyle,
                           const RECT& rect,
                           CWnd* pParentWnd,
                           UINT nID) 
{
	dwStyle |=  WS_VSCROLL | WS_HSCROLL | WS_BORDER |
                ES_MULTILINE | ES_WANTRETURN | ES_AUTOHSCROLL;  // | //  ES_READONLY |;

	m_pParentWnd = pParentWnd;
    
    if (CRichEditCtrl::Create(dwStyle, rect, pParentWnd, nID))
	{
		SetEventMask(GetEventMask() | ENM_DRAGDROPDONE);
		
		CHARFORMAT	chFormat;	
		chFormat.dwMask = CFE_BOLD | CFM_SIZE;
		chFormat.dwEffects = CFE_BOLD;
		chFormat.yHeight = 160;
		SetDefaultCharFormat(chFormat);
		ReplaceSel(CMD_PROMPT, FALSE);

		m_Menu.LoadMenu(IDR_CONSPOPUP);

		if (m_pHint->Create(this))
			return TRUE;
	}
	return FALSE;
}

BOOL CSmartConsole::DestroyWindow()
{
	m_pHint->DestroyWindow();
	m_Menu.DestroyMenu();
	return CRichEditCtrl::DestroyWindow();
}


//	ON_WM_KEYDOWN()
void CSmartConsole::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	int		i;
	long	nStart, nEnd;
	int		nShift;
	BOOL	bPosChanged = FALSE;
	dir_type	dir = none;

	if ((GetKeyState(VK_CONTROL) & 0x80) != 0 && 
        (nChar == 'a' || nChar == 'A'))         	//	ctrl + a
		return;

	switch (nChar)
	{
    case (VK_BACK): //8):		//	back
		{
			GetSel(nStart, nEnd);
			if (nStart == nEnd && nStart == 
                (long)(LineIndex() + strlen(CMD_PROMPT)))
				return;

			int nItem = GetSelItem(nStart);
			if (nItem <= 0 || nItem != GetSelItem(nEnd))
                //	deleted name | ( | ) | , | more than 1 item
				DeletePosArray();
			else
			{
				if (nStart == nEnd)
				{
					long itemStart, itemEnd;
					GetItemBounds(nItem, itemStart, itemEnd);
					if (itemStart + LineIndex() + 1 == nStart)
						DeletePosArray();
					else
						ChangeItemLen(nItem, -1);
				}
				else
					ChangeItemLen(nItem, -abs(nEnd - nStart));
			}
		}
		break;
    case (VK_TAB):  //9):		//	tab
		{
            RECT rect;
                GetRect(&rect);
            ClientToScreen(&rect);
            m_Pos.x = rect.left + 100;
            m_Pos.y = rect.top;
            OnPopupMessageList();
			return;
		}
		break;
    case (VK_ESCAPE):   //27):      // Esc
        return;
    case (VK_RETURN):   //13):	//	enter
		{
			int	i = LineIndex();
			SetSel(i, i);
			i += LineLength();
			SetSel(i, i);
			HideInfoControls();
			m_bEnterPressed = TRUE;
		}
		break;
    case (VK_END):  //35):	//	end
		bPosChanged = TRUE;
		break;
    case (VK_HOME): //36):	//	home
		i = LineIndex() + strlen(CMD_PROMPT);
		nShift = GetKeyState(VK_SHIFT);
		if ((nShift & 0x80) == 0)
		{
			SetSel(i, i);
			OnPosChanged(i);
		}
		else
		{
			GetSel(nStart, nEnd);
			SetSel(nStart, i);
		}
		return;
    case (VK_RIGHT):    //39):	//	right
		bPosChanged = TRUE;
		dir = right;
		break;
    case (VK_LEFT): //37):	//	left
		i = LineIndex() + strlen(CMD_PROMPT);
		GetSel(nStart, nEnd);
		nStart = Min(nStart, nEnd);
		if (nStart <= i)
		{
			return;
		}
		else
		{
			if ((GetKeyState(VK_CONTROL) & 0x80) != 0)	//	ctrl + left
			{
				CString	str;

				GetWindowText(str);
				str = str.Mid(i, nStart - i);
				str.TrimLeft();
				if (!str.GetLength())
				{
					SetSel(i, i);
					OnPosChanged(i);
					return;
				}
			}
			else
			{
				bPosChanged = TRUE;
				dir = left;
			}
		}
		break;
    case (VK_PRIOR):    //33):	//	page up
		return;
    case (VK_UP):   //38):	//	up
		DeletePosArray();
		if (m_nCurCmd > 0)
		{
			m_nCurCmd--;
			SetCmdLine(m_arrCmds.GetAt(m_nCurCmd));
			ScrollToEnd();
		}
		return;
    case (VK_DOWN): //40):	//	down
		DeletePosArray();
		if (m_nCurCmd < m_arrCmds.GetSize() - 1)
		{
			m_nCurCmd++;
			SetCmdLine(m_arrCmds.GetAt(m_nCurCmd));
			ScrollToEnd();
		}
		return;
    case (VK_DELETE):   //46):	//	del
        if (!m_bSelEditing)
            return;
		{
			i = LineIndex() + strlen(CMD_PROMPT);
			GetSel(nStart, nEnd);
			if (Min(nStart, nEnd) < i)
			{
				return;
			}
			int nItem = GetSelItem(nStart);
			if (nItem <= 0 || nItem != GetSelItem(nEnd))
                //	deleted name | ( | ) | , | more than 1 item
				DeletePosArray();
			else
			{
				if (nStart == nEnd)
					ChangeItemLen(nItem, -1);
				else
					ChangeItemLen(nItem, -abs(nEnd - nStart));
			}
		}
		break;
	}
	
	CRichEditCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
	if (bPosChanged)
	{
		GetSel(nStart, nEnd);
		OnPosChanged(nStart, dir);
	}
}

//	ON_WM_CHAR()
void CSmartConsole::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (m_arrPositions.GetSize())
	{
		if (nChar >= VK_SPACE)  //32)
		{
			long nStart, nEnd;
			GetSel(nStart, nEnd);
			int nItem = GetSelItem(nStart);
			if (nItem <= 0 || nItem != GetSelItem(nEnd))
                //	name changed | more than 1 item changed
				DeletePosArray();
			else
			{
				if (nChar == ',' || (nChar == ')' && 
                    nItem == ((m_arrPositions.GetSize() + 1) / 2 - 1))
                                                    /* the last item */)
				{
					if (nStart == nEnd)
					{
						long itemStart, itemEnd;
						GetItemBounds(nItem, itemStart, itemEnd);
						itemEnd += LineIndex() + 1;
						if (itemEnd == nStart)
						{
							if (nChar == ')')
								SetSel(nStart + 1, nStart + 1);
							else
							{
								ChangeItemLen(nItem, -abs(nEnd - nStart));
								OnPosChanged(nStart + 1);
							}
							return;					
						}
						else		//	do not allow the ',' sign
							return;
					}
					else		//	do not allow the ',' sign
						return;
				}
				else
					ChangeItemLen(nItem, -abs(nEnd - nStart));
				ChangeItemLen(nItem, 1);
			}
		}
	}

	else if (nChar == '(')
	{
		CICmdList		list;
		if (m_pCommands)
		{
			CString	str = GetLastLine();
			if (str.GetLength())
			{
				m_pCommands->GetCommandsLike(&list, GetLastLine(), TRUE);
				if (list.GetSize() == 1)
				{
					if (m_pCurCmd)
						m_pCommands->DeleteObject(m_pCurCmd);
					m_pCurCmd = list.GetAt(0)->Clone();
					InsertCommand();
					m_pCommands->DeleteObjects(&list);		
					return;
				}
				else
					m_pCommands->DeleteObjects(&list);		
			}
		}
	}
    
	CRichEditCtrl::OnChar(nChar, nRepCnt, nFlags);
}

//	ON_WM_KEYUP()
void CSmartConsole::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar ==  VK_TAB)   //9)	//	tab
		return;
	if (nChar ==  VK_RETURN)    //13)	//	enter 
	{
		if (m_bEnterPressed)
		{
			CString	sCmd = GetLastLine(TRUE);
			sCmd.TrimLeft(); sCmd.TrimRight();
			if (sCmd.CompareNoCase(HELP_SIGN) == 0)
				Print(HELP_TEXT, TT_HELP);
			else
			{
				if (!ExecCmd(sCmd))
					ScrollToEnd();
//                ExecCmd(sCmd);
			}
			DeletePosArray();
			m_nCurCmd = m_arrCmds.GetSize();
			ReplaceSel(CMD_PROMPT, FALSE);
		}
		m_bEnterPressed = FALSE;
	}
	else
	{
		CString	str;

		if ((GetKeyState(VK_SHIFT) & 0x80) != 0)	//	shift is pressed
		{
			switch (nChar)
			{
            case (VK_INSERT):    //45):	//	shift + ins - paste
//                if (m_bSelEditing)
//				    Paste();
				break;
            case (VK_DELETE):   //46):	//	shift + del - cut
                if (!m_bSelEditing)
                    return;
				if (GetSelText().GetLength() && 
                    CopyToClipboard(m_hWnd, GetSelText()))
				{
					ReplaceSel("");
					DeletePosArray();
				}
				break;
			}
		}
        
		else
		{
			if ((GetKeyState(VK_CONTROL) & 0x80) != 0)	//	ctrl is pressed
			{
				switch (nChar)
				{
				case ('c'):	//	ctrl + c - copy
				case ('C'):
                case (VK_INSERT):   //45):	//	ctrl + ins - copy
                    CopyToClipboard(m_hWnd, GetSelText());
					break;
				case ('x'):	//	ctrl + x - cut
				case ('X'):
                    if (m_bSelEditing && 
					    GetSelText().GetLength() && 
                        CopyToClipboard(m_hWnd, GetSelText()))
					{
						ReplaceSel("");
						DeletePosArray();
					}
					break;
				case ('v'):	//	ctrl + v - paste
				case ('V'):
//                    if (m_bSelEditing)
//					    Paste();
					break;
				case ('z'):
				case ('Z'):
					if (CanUndo())
					{
						Undo();
//	??	del pos arr
					}
					break;
				}
			}
		}
	}
	
	CRichEditCtrl::OnKeyUp(nChar, nRepCnt, nFlags);
}

//	ON_WM_LBUTTONDBLCLK()
void CSmartConsole::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	int	nLineEnd = LineIndex() + LineLength();
	SetSel(nLineEnd, nLineEnd);
	OnPosChanged(nLineEnd);
CRichEditCtrl::OnLButtonDblClk(nFlags, point);
}

//	ON_WM_SETCURSOR()
BOOL CSmartConsole::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
    {
        CWnd* pMainWnd = AfxGetMainWnd();
        CString szMFTitle;
        pMainWnd->GetWindowText(szMFTitle);

        CString szFGWindowName;
        CWnd* pWnd = CWnd::GetForegroundWindow();
        if (pWnd)
        {
            pWnd->GetWindowText(szFGWindowName);
        }

        int nRes = szMFTitle.Compare(szFGWindowName);
        if (nRes != 0)
            return TRUE;
    }

	long nStart, nEnd;

	GetSel(nStart, nEnd);

    if (m_bSetFocus && message == WM_MOUSEMOVE)
	{
        int nEndLineNumber = GetLineCount() - 1;
		if (LineFromChar(nStart) != nEndLineNumber ||
			LineFromChar(nEnd) != nEndLineNumber ||
            Min(nStart, nEnd) < (int)(LineIndex() + strlen(CMD_PROMPT)))
		{
			// the selection oversteps the limits of the command line
            if (nStart == nEnd)
			{
				ScrollToEnd();
                int nEndLineNumber = GetLineCount() - 1;
                int	nLineEnd = LineIndex(nEndLineNumber) + LineLength(nEndLineNumber);
                SetSel(nLineEnd, nLineEnd);
			}
			else
			{
                CopyToClipboard(m_hWnd, GetSelText());
			}
            m_bSelEditing = FALSE;
			return TRUE; // 1;
		}
        
        else
        {
            // the selection is in the command line.
            m_bSelEditing = TRUE;
        }

		if (nStart == nEnd)
        {
			OnPosChanged(nStart);
        }
	}

	return CRichEditCtrl::OnSetCursor(pWnd, nHitTest, message);
}

void CSmartConsole::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
    HideInfoControls();
    //	
	CRichEditCtrl::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CSmartConsole::OnSetFocus(CWnd* pOldWnd) 
{
	CRichEditCtrl::OnSetFocus(pOldWnd);
	// TODO: Add your message handler code here
    m_bSetFocus = TRUE;
}

void CSmartConsole::OnKillFocus(CWnd* pNewWnd) 
{
	CRichEditCtrl::OnKillFocus(pNewWnd);
	// TODO: Add your message handler code here
    m_bSetFocus = FALSE;
}


//  PreTranslateMessage
BOOL CSmartConsole::PreTranslateMessage(MSG* pMsg) 
{
	switch (pMsg->message)
	{
		case (WM_LBUTTONDOWN):
			{
				long	nStart, nEnd;
				GetSel(nStart, nEnd);
				if (nStart != nEnd)
					m_bMoveSel = TRUE;
			}
			break;
		case (WM_LBUTTONUP):
			if (m_bMoveSel)
			{
				m_bMoveSel = FALSE;
			}
			break;
            
		case (WM_MOUSEMOVE):
            if (!m_bSetFocus || !m_bSelEditing)
                return TRUE;
			break;

		case (WM_RBUTTONDOWN):
			{
				CPoint	pt(LOWORD(pMsg->lParam), HIWORD(pMsg->lParam));
				CMenu*	pSubMenu = m_Menu.GetSubMenu(0);
				ClientToScreen(&pt);
                m_Pos.x = pt.x;
                m_Pos.y = pt.y;
				if (m_bSmart)
					pSubMenu->CheckMenuItem(ID_POPUP_SHOWTOOLTIPS,
                                            MF_BYCOMMAND | MF_CHECKED);
				else
					pSubMenu->CheckMenuItem(ID_POPUP_SHOWTOOLTIPS, 
                                            MF_BYCOMMAND | MF_UNCHECKED);

				long	nStart, nEnd;
				GetSel(nStart, nEnd);
				if (nStart == nEnd)
				{
					pSubMenu->EnableMenuItem(ID_POPUP_COPY,
                                             MF_BYCOMMAND | MF_GRAYED);
					pSubMenu->EnableMenuItem(ID_POPUP_CUT,
                                             MF_BYCOMMAND | MF_GRAYED);
				}
				else
				{
					pSubMenu->EnableMenuItem(ID_POPUP_COPY,
                                             MF_BYCOMMAND | MF_ENABLED);
                    DWORD dwEnableCut = MF_GRAYED;
                    if (m_bSelEditing)
                        dwEnableCut = MF_ENABLED;
					pSubMenu->EnableMenuItem(ID_POPUP_CUT,
                                             MF_BYCOMMAND | dwEnableCut);//MF_ENABLED);
				}
                
				if (CanPaste())
                {
                    DWORD dwEnablePaste = MF_GRAYED;
                    if (m_bSelEditing)
                        dwEnablePaste = MF_ENABLED;
					pSubMenu->EnableMenuItem(ID_POPUP_PASTE,
                                             MF_BYCOMMAND | dwEnablePaste);//MF_ENABLED);
                }
				else
					pSubMenu->EnableMenuItem(ID_POPUP_PASTE,
                                             MF_BYCOMMAND | MF_GRAYED);

                // set Bitmap to menu from Toolbar
                CBitmap bitmapSave;
                CBitmap bitmapCut;
                CBitmap bitmapCopy;
                CBitmap bitmapPaste;
                CBitmap bitmapDelete;
                CBitmap bitmapStart;
                CBitmap bitmapAbout;
                CPtrArray arrayBmpPtr; 
                arrayBmpPtr.Add(&bitmapSave);
                arrayBmpPtr.Add(&bitmapCut);
                arrayBmpPtr.Add(&bitmapCopy);
                arrayBmpPtr.Add(&bitmapPaste);
                arrayBmpPtr.Add(&bitmapDelete);
                arrayBmpPtr.Add(&bitmapStart);
                arrayBmpPtr.Add(&bitmapAbout);
                
                std::vector<unsigned int> vecToolbarItemIDs;
                vecToolbarItemIDs.push_back(ID_FILE_SAVE);
                vecToolbarItemIDs.push_back(ID_EDIT_CUT);
                vecToolbarItemIDs.push_back(ID_EDIT_COPY);
                vecToolbarItemIDs.push_back(ID_EDIT_PASTE);
                vecToolbarItemIDs.push_back(32773); //ID_EDIT_CLEAR_CONTENTS);
                vecToolbarItemIDs.push_back(32811); //ID_TBBUTTON_START
                vecToolbarItemIDs.push_back(ID_APP_ABOUT);
                ////vecToolbarItemIDs.push_back(ID_TOOLS_LOGOPTIONS);

                m_pContxtMenu(this, vecToolbarItemIDs, arrayBmpPtr);

                std::vector<unsigned int> vecMenuItemIDs;
                vecMenuItemIDs.push_back(ID_POPUP_SAVE);
                vecMenuItemIDs.push_back(ID_POPUP_CUT);
                vecMenuItemIDs.push_back(ID_POPUP_COPY);
                vecMenuItemIDs.push_back(ID_POPUP_PASTE);
                vecMenuItemIDs.push_back(ID_POPUP_CLEAR);
                vecMenuItemIDs.push_back(ID_POPUP_RUN);
                vecMenuItemIDs.push_back(ID_POPUP_HELP);
                
                SetBitmapToMenuFromArray(pSubMenu, vecMenuItemIDs, arrayBmpPtr);

				pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON,
                                         pt.x, pt.y, this);
                
			}
			break;
	}
	return CRichEditCtrl::PreTranslateMessage(pMsg);
}


///////////////////////////////////////////////////////////////////////////////




//  private:    ///////////////////////////////////////////////////////////////
//  void CSmartConsole::SetCmdLine(const char* szCmd)
//
//  Description:        Set command line.
//
//  Arguments:  IN      const char* szCmd - 
//                      The pointer to a text, which is placed in the command
//                      line.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
// 
///////////////////////////////////////////////////////////////////////////////
void CSmartConsole::SetCmdLine(const char* szCmd)
{
    int nLineStart = LineIndex();
	int nLineEnd = nLineStart + LineLength();
	nLineStart += strlen(CMD_PROMPT);
	SetSel(nLineStart, nLineEnd);
	ReplaceSel(szCmd);
	nLineEnd = nLineStart + strlen(szCmd);
	SetSel(nLineEnd, nLineEnd);
}

//  private:    ///////////////////////////////////////////////////////////////
//  char* CSmartConsole::GetLastLine(BOOL bAfterEnter)
//
//  Description         Get text from last line (without first prompt symbol).
//
//  Arguments:  IN      BOOL bAfterEnter - 
//                      The indicator which indicates the state of Enter key.
//
//              OUT     N/A
//
//  Return Value:       char* : The pointer to the null-terminated character
//                      buffer of the text from last line (without first 
//                      prompt symbol).
//
//  Comments:           N/A
// 
///////////////////////////////////////////////////////////////////////////////
char* CSmartConsole::GetLastLine(BOOL bAfterEnter)
{
	static char szCmd[MAX_LINE_LEN];

	int i;
    int nLineIndex = GetLineCount() - 1;
	if (bAfterEnter)
		i = GetLine(nLineIndex - 1, szCmd, MAX_LINE_LEN);
	else
		i = GetLine(nLineIndex, szCmd, MAX_LINE_LEN);

    i--;
	while (i > 0 && szCmd[i] < 32)
        i--;
	szCmd[i + 1] = '\0';
	return szCmd + strlen(CMD_PROMPT);
}

void CSmartConsole::Print(const char* szText, text_type type)
{
	try {
		long	nSelStart, nSelEnd;
		CString	str(szText);
		int	nLineStart;
		str += "\r\n";
		GetSel(nSelStart, nSelEnd);
		nLineStart = LineIndex();
		nSelStart -= nLineStart;
		nSelEnd -= nLineStart;
		SetSel(nLineStart, nLineStart);

		if (type != TT_DEFAULT)
		{
			CHARFORMAT chFormat;
			chFormat.dwMask = CFM_COLOR;
			chFormat.dwEffects &= ~CFE_AUTOCOLOR;
			switch (type)
			{
			case (TT_HELP):
				chFormat.crTextColor = RGB(0, 150, 0);	//	Green
				break;
			case (TT_INFO):
				chFormat.crTextColor = RGB(0, 0, 255);	//	Blue
				break;
			case (TT_ERROR):
				chFormat.crTextColor = RGB(255, 0, 0);	//	Red
				break;
			}
			SetSelectionCharFormat(chFormat);
		}
		ReplaceSel(str, FALSE);
		EmptyUndoBuffer();
		nLineStart = LineIndex();
		SetSel(nLineStart + nSelStart, nLineStart + nSelEnd);

		ScrollToEnd();
	}
	catch (...)
	{}
}


void CSmartConsole::SetInputCallback(PInputCallback pFunc)
{
    m_pFunc = pFunc;
}
	
void CSmartConsole::SetInputCallbackParam(void* pParam)
{
    m_pParam = pParam;
}

void CSmartConsole::setConsoleContxtMenu(PConsoleContxtMenuCallback pContxtMenu)
{
    m_pContxtMenu = pContxtMenu;
}



//  private:    ///////////////////////////////////////////////////////////////
//  void CSmartConsole::ScrollToEnd()
//  
///////////////////////////////////////////////////////////////////////////////
void CSmartConsole::ScrollToEnd()
{
	CRect	rect;
	GetClientRect(rect);
	CDC* pDC = GetDC();
	CSize sz = pDC->GetTextExtent("1");
	int nVisLines = rect.Height() / (sz.cy);
    LineScroll((GetLineCount() - nVisLines) - GetFirstVisibleLine());

	ReleaseDC(pDC);
}


void CSmartConsole::SetCommands(CICmdCollection* pCommands)
{
    m_pCommands = pCommands;
}

//  private:    ///////////////////////////////////////////////////////////////
BOOL CSmartConsole::ExecCmd(const char* szCmd)
{
	if (m_pFunc)
	{
        // command name definition
        CString	sName;
        CString sCmd(szCmd);
		int	i;

		i = sCmd.Find('(');
		if (i != -1)
		{
			sName = sCmd.Left(i);
			sCmd.Delete(0, i + 1);
			sCmd.TrimLeft(); sCmd.TrimRight();
		}
		else
		{
			sName = sCmd;
			sCmd = "";
		}
		sName.TrimLeft(); sName.TrimRight();

		if (sName.GetLength())
		{
			CStringArray	arrParams;
			CString			str;

			arrParams.SetSize(0);
			while (sCmd.GetLength())
			{
				i = sCmd.Find(',');
				if (i == -1)
				{
					i = sCmd.Find(')');
					if (i == -1)
						str = sCmd;
					else
						str = sCmd.Left(i);
					sCmd = "";
				}
				else
				{
					str = sCmd.Left(i);
					sCmd.Delete(0, i + 1);
					sCmd.TrimLeft(); sCmd.TrimRight();
				}
				str.TrimLeft(); str.TrimRight();
				arrParams.Add(str);
			}

			if (m_pCurCmd && m_arrPositions.GetSize())
                //	if positions are valid then set the default values
			{
				i = 0;
				CIPrm*	pPrm;
				while (i < arrParams.GetSize() && i < m_arrParamSet.GetSize())
				{
					if (m_arrParamSet.GetAt(i) == 0)
					{
						pPrm = m_pCurCmd->GetParam(i);
						if (pPrm)
						{
                            CString szDefVal;
                            ////if (pPrm->GetDefault(str))  //[April 17,2006]
                            pPrm->GetDefault(szDefVal);//str);          //[April 17,2006]
						    arrParams.SetAt(i, szDefVal);//str);
							m_pCommands->DeleteObject(pPrm);
						}
					}
					i++;
				}
			}

			if (arrParams.GetSize())
			{
				str = sName + '(';
				for (i = 0; i < arrParams.GetSize(); i++)
				{
                    str += arrParams.GetAt(i);
                    if (i == arrParams.GetSize() - 1)
						str += ")";
					else
						str += ',';
				}
			}
			else
				str = sName;
            
			m_arrCmds.Add(str);
			str += "\r\n";
			ReplaceSel(str, FALSE);
			SetSel(LineIndex(), LineIndex());

            m_pFunc(this, sName, &arrParams, m_pParam);
			return TRUE;
		}
	}
	return FALSE;
}

//  private:    ///////////////////////////////////////////////////////////////
void	CSmartConsole::OnPosChanged(int nPosition, dir_type dir)
{
	int i = GetSelItem(nPosition);
	if (i > -1)
	{
		long nStart, nEnd;
		
		GetItemBounds(i, nStart, nEnd);
		if (i == 0)	//	name selected
			ShowHint(i);
		else
		{
			if (!m_arrParamSet.GetAt(i - 1))
			{
				
				CIPrm*	pPrm = m_pCurCmd->GetParam(i - 1);
				if (pPrm)
				{
					if (pPrm->GetValueCount())
						ShowList(i);
					else
						ShowHint(i);
					m_pCommands->DeleteObject(pPrm);
				}

				if (dir == none)
					SetSel(nStart + LineIndex() + 1, 
                                                    nEnd + LineIndex() + 1);
				else
				if (dir == left)
				{
					if (nPosition == nStart + LineIndex() + 1)
					{
						SetSel(nPosition - 1, nPosition - 1);
						OnPosChanged(nPosition - 1, none);
					}
					else
						SetSel(nEnd + LineIndex() + 1, 
                                                    nStart + LineIndex() + 1);
				}
				else
				{
					if (nPosition == nEnd + LineIndex() + 1)
					{
						SetSel(nPosition + 1, nPosition + 1);
						OnPosChanged(nPosition + 1, none);
					}
					else
						SetSel(nStart + LineIndex() + 1,
                                                    nEnd + LineIndex() + 1);
				}
			}
			else
				HideInfoControls();
		}
	}
	else
		HideInfoControls();
}

//  public  ///////////////////////////////////////////////////////////////////
//  BOOL	InsertCommand(CICmd* pCurCmd)
//
//  Description:        Insert command in console from outside.
//
//  Arguments:  IN      CICmd* pCurCmd - 
//                      The pointer to an command.
//
//              OUT     N/A                     
//
//  Return Value:       BOOL: TRUE if command is inserted in console 
//                      successfully, and False otherwise.
//
//  Comments:           N/A
// 
///////////////////////////////////////////////////////////////////////////////
BOOL CSmartConsole::InsertCommand(CICmd* pCurCmd)
{
    m_pCurCmd = pCurCmd;
    return InsertCommand();
}

//  public  ///////////////////////////////////////////////////////////////////
//  bool CSmartConsole::GetSelEditing()
///////////////////////////////////////////////////////////////////////////////
BOOL CSmartConsole::GetSelEditing()
{
    return m_bSelEditing;
}

//  private  //////////////////////////////////////////////////////////////////
//  BOOL CSmartConsole::InsertCommand()
//  Insert command in console
//  return TRUE if command is inserted successfully, and False otherwise.
///////////////////////////////////////////////////////////////////////////////
BOOL CSmartConsole::InsertCommand()
{
	if (m_pCurCmd)
	{
		CString		str, sType;
		CIPrmList	list;

		m_pCurCmd->GetName(str);
		m_pCurCmd->GetParams(&list);
		if (list.GetSize())
		{
			str += '(';
			if (m_bSmart)
			{
				for (int i = 0; i < list.GetSize(); i++)
				{
					if (list.GetAt(i)->GetType(sType))
						str += sType;
					if (i == list.GetSize() - 1)
						str += ')';
					else
						str += ',';
				}
			}
		}
        
		SetCmdLine(str);

		if (m_bSmart)
			CreatePosArray();

		if (m_bSmart)
		{
			if (list.GetSize())
				SetSelItem(1);
			else
				ShowHint(0);
		}
		else
		{
			long nPos;
			nPos = LineIndex() + str.GetLength() + 1;
			SetSel(nPos, nPos);
		}

		m_pCommands->DeleteObjects(&list);
		return TRUE;
	}
	return FALSE;
}

//  private:     //////////////////////////////////////////////////////////////
//  BOOL	CSmartConsole::GetItemBounds(int nItem, long& nStart, long& nEnd)
//
//  Description:        Get item bounds. 
//                      Item is the name of command or its parameter.
//
//  Arguments:  IN      int nItem -
//                      The number of command item.
//
//              OUT     long& nStart -
//                      the beginning position of the item in console line.
//
//                      long& nEnd -
//                      the ending position of the item in console line.
//
//  Return Value:       BOOL: The TRUE value if the testing item with number
//                      nItem is found. Otherwise, FALSE.
//
//  Comments:           Method gets item bounds. 
//                      Item is the name of command or its parameter.
//
///////////////////////////////////////////////////////////////////////////////
BOOL	CSmartConsole::GetItemBounds(int nItem, long& nStart, long& nEnd)
{
	if (nItem > -1 && nItem < (m_arrPositions.GetSize() + 1) / 2)
	{
		if (nItem == 0)
		{
			nStart = 0;
			nEnd = m_arrPositions.GetAt(0);
		}
		else
		{
			nStart = m_arrPositions.GetAt(nItem * 2 - 1);
			nEnd = m_arrPositions.GetAt(nItem * 2);
		}
		return TRUE;
	}
	return FALSE;
}

//  private:    ///////////////////////////////////////////////////////////////
//  int	CSmartConsole::GetSelItem(int nPosition)
//
//  Description:        Get selected item of a current command.
//
//  Arguments:  IN      int nPosition -
//                      The character index of the selected item in the 
//                      specified line.
//
//              OUT     N/A
//
//  Return Value:       int: The selected item number of a command. .
//                      -1 nothing is selected in the command line
//                      0  command name is selected 
//                      >0 a command parameter is selected.
//
//  Comments:           Item is the name of command or its parameter.
//
///////////////////////////////////////////////////////////////////////////////
int	CSmartConsole::GetSelItem(int nPosition)
{
	if (m_arrPositions.GetSize())
	{
		nPosition -= (LineIndex() + 1);
		long nStart, nEnd, i = 0;
		while (GetItemBounds(i, nStart, nEnd))
		{
			if (nStart <= nPosition && nPosition <= nEnd)
				return i;
			i++;
		}
	}
	return -1;
}

//  private:    ///////////////////////////////////////////////////////////////
//  BOOL	CSmartConsole::SetSelItem(int nItem)
//
//  Description:        Set selection for command or its item.
//
//  Arguments:  IN      int nItem -
//                      An item number.
//
//              OUT     N/A
//
//  Return Value:       BOOL: TRUE if item is determinated.
//                      Otherwise, FALSE.
//
//  Comments:           Item is the name of command or its parameter.
//
///////////////////////////////////////////////////////////////////////////////
BOOL	CSmartConsole::SetSelItem(int nItem)
{
	long	nStart, nEnd;
	if (GetItemBounds(nItem, nStart, nEnd))
	{
		SetSel(nStart + LineIndex() + 1, nEnd + LineIndex() + 1);

		if (nItem > 0)
		{
			CIPrm*	pPrm = m_pCurCmd->GetParam(nItem - 1);
			if (pPrm)
			{
				if (pPrm->GetValueCount())
					ShowList(nItem);
				else
					ShowHint(nItem);
				m_pCommands->DeleteObject(pPrm);
			}
		}
		else
			ShowHint(nItem);
		return TRUE;
	}
	return FALSE;
}

//  private:    ///////////////////////////////////////////////////////////////
//  void	CSmartConsole::ChangeItemLen(int nItem, int nCount)
///////////////////////////////////////////////////////////////////////////////
void	CSmartConsole::ChangeItemLen(int nItem, int nCount)
{
	for (int i = nItem * 2; i < m_arrPositions.GetSize(); i++)
		m_arrPositions.SetAt(i, m_arrPositions.GetAt(i) + nCount);
	long	nStart, nEnd;
	GetItemBounds(nItem, nStart, nEnd);
	if (nStart == nEnd)
		m_arrParamSet.SetAt(nItem - 1, 1);
}

//  private:    ///////////////////////////////////////////////////////////////
//  void	CSmartConsole::DeletePosArray()
///////////////////////////////////////////////////////////////////////////////
void	CSmartConsole::DeletePosArray()
{
	m_arrPositions.SetSize(0);
	m_arrParamSet.SetSize(0);
	if (m_pCurCmd)
	{
		m_pCommands->DeleteObject(m_pCurCmd);
		m_pCurCmd = NULL;
	}
	HideInfoControls();
}

//  private:    ///////////////////////////////////////////////////////////////
//  void	CSmartConsole::CreatePosArray()
//
//  Description:    Creates an array of command parameters beginning positions 
//                  in SmartConsole line to show hints.

//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Item is the name of command or its parameter.
//
///////////////////////////////////////////////////////////////////////////////
void	CSmartConsole::CreatePosArray()
{
	int			nPos;
	CIPrmList	list;

	m_arrPositions.SetSize(0);
	if (m_pCurCmd)
	{
		CString str, sType;
		m_pCurCmd->GetName(str);
		nPos = str.GetLength();
		m_arrPositions.Add(nPos);
		m_pCurCmd->GetParams(&list);
		if (list.GetSize())
		{
			nPos++;
			m_arrPositions.Add(nPos);
			for (int i = 0; i < list.GetSize(); i++)
			{
				if (list.GetAt(i)->GetType(sType))
					nPos += strlen(sType);
				m_arrPositions.Add(nPos);
				nPos++;
				m_arrPositions.Add(nPos);
			}
		}
		m_pCommands->DeleteObjects(&list);
		m_arrParamSet.SetSize(m_arrPositions.GetSize() - 1);
		for (int i = 0; i < m_arrParamSet.GetSize(); i++)
			m_arrParamSet.SetAt(i, 0);
	}
	else
		m_arrParamSet.SetSize(0);
}

#define HEIGHT_OFFSET 13

///////////////////////////////////////////////////////////////////////////////
//  void	CSmartConsole::ShowHint(int nIndex)
//
//  Description:    Shows hint under command line depending on cursor position
//                  in the command line. If the cursor is in the parameter type
//                  field, then the hint shows parameter's description,
//                  otherwise it shows command 
//
//  Arguments:  IN      [in] int nIndex -
//                      The number of the command item 
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Item is the name of command or its parameter.
//
///////////////////////////////////////////////////////////////////////////////
void	CSmartConsole::ShowHint(int nIndex)
{
    if (m_arrPositions.GetSize())
	{
		if (m_pCurCmd)
		{
			CString		sText = "";
			if (nIndex == 0)
				m_pCurCmd->GetDesc(sText);
			else
			{
				CIPrm*	pPrm = m_pCurCmd->GetParam(nIndex - 1);
				if (pPrm)
				{
					pPrm->GetDesc(sText);
					m_pCommands->DeleteObject(pPrm);
				}
			}

			if (sText.GetLength())
			{
				long	nStart, nEnd;
				GetSel(nStart, nEnd);
				nStart = Min(nStart, nEnd);
				CPoint pt = GetCharPos(nStart);
				pt.y += HEIGHT_OFFSET;
				m_pHint->SetWindowText(sText);
				m_pHint->SetPos(pt);
				m_pHint->ShowWindow(SW_SHOW);
				SetFocus();
			}
			else
				m_pHint->ShowWindow(SW_HIDE);
		}
		else
			m_pHint->ShowWindow(SW_HIDE);
	}
}

void	CSmartConsole::ShowList(int nIndex)
{
	if (m_arrPositions.GetSize())
	{
		if (m_pHint->IsWindowVisible())
			m_pHint->ShowWindow(SW_HIDE);
		CIPrm*	pPrm = m_pCurCmd->GetParam(nIndex - 1);
		if (pPrm)
		{
			long	nStart, nEnd, len;
			GetItemBounds(nIndex, nStart, nEnd);
			nStart += LineIndex() + 1;
			nEnd += LineIndex() + 1;
			len = abs(nStart - nEnd);
			nStart = Min(nStart, nEnd);
			CPoint	pt = GetCharPos(nStart);
			CSize	sz;
			sz.cx = GetCharPos(nStart + len).x - GetCharPos(nStart).x;
			sz.cy = HEIGHT_OFFSET;
			pt.y += HEIGHT_OFFSET;
			ClientToScreen(&pt);
			m_pCommands->DeleteObject(pPrm);
		}
	}
}

//  private //////////////////////////////////////////////////
//  Hide the Hint Info from Control window 
void	CSmartConsole::HideInfoControls()
{
	if (m_pHint->IsWindowVisible())
		m_pHint->ShowWindow(SW_HIDE);

	SetFocus();
}

void CSmartConsole::Paste() 
{
	CString	str;
	if (GetClipboardData(m_hWnd, str))
	{
		////str.Replace('\n', ' ');
		ReplaceSel(str);
		DeletePosArray();
	}
}

///////////////////////////////////////////////////////////////////////////////
//  void CSmartConsole::Clear()
//
//  Description:    Clear consol content. The list of the sent commands is kept.
//
///////////////////////////////////////////////////////////////////////////////
void CSmartConsole::Clear() 
{
	CString	str;
	GetWindowText(str);
	SetSel(1, str.GetLength());
	ReplaceSel("");	//CMD_PROMPT
}




///////////////////////////////////////////////////////////////////////////////
//  Pop-up menu command handlers

//    ON_COMMAND(ID_POPUP_COMMAND_LIST, OnPopupMessageList)
void CSmartConsole::OnPopupMessageList() 
{
	if (m_pCommands)
	{
		CICmdList		list;
		BOOL			bFound;

		CString	str = GetLastLine();
		if (str.GetLength())
		{
			m_pCommands->GetCommandsLike(&list, GetLastLine(), FALSE);
			if ((bFound = (list.GetSize() == 1)))
			{
				if (m_pCurCmd)
					m_pCommands->DeleteObject(m_pCurCmd);
				m_pCurCmd = list.GetAt(0)->Clone();
			}
		}
		else
		{
			m_pCommands->GetAllCommands(&list);
			bFound = FALSE;
		}
		if (!bFound)
		{
			CChoiseDlg	dlg(this);
			dlg.SetList(&list, m_pCommands);
            dlg.SetPosition(&m_Pos);
			if ((bFound = (dlg.DoModal() == IDOK)))
			{
				if (m_pCurCmd)
					m_pCommands->DeleteObject(m_pCurCmd);
				m_pCurCmd = dlg.GetSelectedCmd()->Clone();
			}
			SetFocus();
		}
		if (bFound)
			InsertCommand();
		m_pCommands->DeleteObjects(&list);
	}
}


//	ON_COMMAND(ID_POPUP_SHOWTOOLTIPS, OnPopupShowtooltips)
void CSmartConsole::OnPopupShowtooltips() 
{
	if (m_bSmart)
	{
		DeletePosArray();
		HideInfoControls();
	}
    m_bSmart = !m_bSmart;
}

//  ON_COMMAND(ID_POPUP_RUN, OnPopupRun)
void CSmartConsole::OnPopupRun() 
{
    int	i = LineIndex();
	SetSel(i, i);
	i += LineLength();
	SetSel(i, i);
	HideInfoControls();
    ReplaceSel("\n");	

    CString	sCmd = GetLastLine(TRUE);
	sCmd.TrimLeft(); sCmd.TrimRight();
	if (!ExecCmd(sCmd))
        ScrollToEnd();

	DeletePosArray();
	m_nCurCmd = m_arrCmds.GetSize();
	ReplaceSel(CMD_PROMPT, FALSE);
}

//	ON_COMMAND(ID_POPUP_SAVE, OnPopupSave)
void CSmartConsole::OnPopupSave() 
{
	CFileDialog	dlg(FALSE, "txt", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		"Text Text Format (*.txt)|All Files (*.*)|*.*||");
	if (dlg.DoModal() == IDOK)
		Save(dlg.GetPathName());	
}

//	ON_COMMAND(ID_POPUP_CLEAR, OnPopupClear)
void CSmartConsole::OnPopupClear() 
{
	Clear();
}

//	ON_COMMAND(ID_POPUP_COPY, OnPopupCopy)
void CSmartConsole::OnPopupCopy() 
{
	Copy();
}

//	ON_COMMAND(ID_POPUP_CUT, OnPopupCut)
void CSmartConsole::OnPopupCut() 
{
	Cut();	
}

//	ON_UPDATE_COMMAND_UI(ID_POPUP_CUT, OnUpdatePopupCut)
void CSmartConsole::OnUpdatePopupCut(CCmdUI* pCmdUI) 
{
    pCmdUI->Enable(m_bSelEditing);
}


//	ON_COMMAND(ID_POPUP_PASTE, OnPopupPaste)
void CSmartConsole::OnPopupPaste() 
{
	Paste();
}

//	ON_UPDATE_COMMAND_UI(ID_POPUP_PASTE, OnUpdatePopupPaste)
void CSmartConsole::OnUpdatePopupPaste(CCmdUI* pCmdUI) 
{
    pCmdUI->Enable(m_bSelEditing);
}


//	ON_COMMAND(ID_POPUP_HELP, OnPopupHelp)
void CSmartConsole::OnPopupHelp() 
{
	Print(HELP_TEXT, TT_HELP);	
}

///////////////////////////////////////////////////////////////////////////////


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

void CSmartConsole::Save(const char* szFileName)
{
	CFile file(szFileName, CFile::modeCreate | CFile::modeWrite);
	EDITSTREAM es;

	es.dwCookie = (DWORD)&file;
	es.pfnCallback = StreamOutCallback; 
	//StreamOut(SF_RTF, es);
    StreamOut(SF_TEXT, es);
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
void CSmartConsole::SetBitmapToMenuFromArray(
                          CMenu* pMenu, 
                          std::vector<unsigned int>& vecMenuItemIDs,
                          CPtrArray& arrayBmpPtr)
{
    //Exception
    for (int iBmp = 0; iBmp < vecMenuItemIDs.size(); iBmp++)
    {
        CBitmap* pBitmap = (CBitmap*)arrayBmpPtr[iBmp];
        unsigned int uiMenuItem_ID = vecMenuItemIDs[iBmp];
        BOOL bImig = pMenu->SetMenuItemBitmaps(uiMenuItem_ID, MF_BYCOMMAND,
                    pBitmap, pBitmap);
    }
    
    //return true;
}

/*

bool CSmartConsole::SetBitmapToMenuFromToolbar(CMenu* menu, 
    CPtrArray& aBmpPtrs) 
//    CBitmap& bitmapCut, CBitmap& bitmapCopy, CBitmap& bitmapPaste,
//    CBitmap& bitmapDelete)
{
    CImageList imageList;
    WPARAM wParam = 0;
    LPARAM lParam = (LPARAM)&imageList;

//    m_pParentWnd->SendMessage(,0, lParam);
//    m_pParentWnd->getImageListFromToolbar(&imageList);//CImageList*& pImageList);
//CWnd* pParentWnd,
//    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
//    
//    CToolBar* pWndToolBar = pMainFrame->getWndToolBar();
//
//    CToolBarCtrl& rToolBarCtrl = pWndToolBar->GetToolBarCtrl();
//    CImageList* pImageList = rToolBarCtrl.GetImageList();
//    int nImageCount = pImageList->GetImageCount();
//
//    //ID_EDIT_CUT
//    pMainFrame->GetImageFromList(pImageList, 4, &bitmapCut);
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
    return true;
}

*/
