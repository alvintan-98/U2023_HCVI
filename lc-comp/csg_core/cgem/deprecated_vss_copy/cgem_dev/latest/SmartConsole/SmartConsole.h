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
//  $Workfile:      SmartConsole.h $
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
//  Description:    Defines the initialization routines for the DLL.
//
//-----------------------------------------------------------------------------


#if !defined(SMARTCONSOLE_H_INCLUDED)
#define SMARTCONSOLE_H_INCLUDED



#include "CmdInterface.h"

#include <vector>       //[Apr 28, 2006]

static AFX_EXTENSION_MODULE ConsDLLDLL = {NULL, NULL};

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved);


//	text types
enum text_type { TT_DEFAULT = 0, TT_HELP = 2, TT_INFO = 4, TT_ERROR = 8 };

class CSmartConsole;
class CHint;
//class CConsListDlg;
typedef	void (*PInputCallback)(CSmartConsole* pConsole,
                               const char* szName,
                               CStringArray* arrParams,
                               void* pParam);

typedef	void (*PConsoleContxtMenuCallback)(CSmartConsole* pConsole,
                       std::vector<unsigned int>& vecToolbarItemIDs,
                       CPtrArray& arrayBmpPtr);

class AFX_EXT_CLASS CSmartConsole : public CRichEditCtrl
{
// Construction
public:
	CSmartConsole();

	    
    /**
    *  Output text in console.
    *
    * @param    szText The pointer to a character buffer of the text.
    *
    * @param    type A text type indicator.
    */
    void Print(const char* szText, text_type type = TT_DEFAULT);
	
    void SetInputCallback(PInputCallback pFunc);//{ m_pFunc = pFunc; }
	
    void SetInputCallbackParam(void* pParam);    //{ m_pParam = pParam; }

    void setConsoleContxtMenu(PConsoleContxtMenuCallback pContxtMenu);

    //void	SetMainHwnd(HWND hWnd)
    //{   m_hMainWnd = hWnd;   }

    BOOL GetSelEditing();

	void Paste();

    /**
    * Clear console content.
    *
    * @coment   The list of the sent commands is kept.
    */
	void Clear();

    /**
    * Save console content in a file
    *
    * @param    szFileName a pointer to file name character buffer.
    */
	void Save(const char* szFileName);

    /**
    * Set current command collection.
    *
    * @param    pCommands a pointer to a CICmdCollection object..
    */
    void SetCommands(CICmdCollection* pCommands);

    /**
    * Insert command in console from outside module
    *
    * @param    pCurCmd The pointer to inserting command
    *
    * @return   TRUE if command is inserted successfully, and False otherwise.
    */
    BOOL	InsertCommand(CICmd* pCurCmd);

    //Menu				m_Menu;

private:
	PInputCallback		m_pFunc;
    PConsoleContxtMenuCallback m_pContxtMenu;
	void*				m_pParam;
	CStringArray		m_arrCmds;
	int					m_nCurCmd;
	int					m_nCmdStart;
	CICmdCollection*	m_pCommands;
	CICmd*				m_pCurCmd;
	CHint*				m_pHint;
//	CConsListDlg*       m_pListBox;
	CUIntArray			m_arrPositions;
	CUIntArray			m_arrParamSet;
	BOOL				m_bEnterPressed;    // TRUE if Enter key is already pressed. 
	BOOL				m_bMoveSel;         // TRUE if there was selected text in console.
	CMenu				m_Menu;
	BOOL				m_bSmart;           // TRUE means that the command tool tip will be shown.
	enum	dir_type	{ none = 0, left, right };
    POINT               m_Pos;

    BOOL m_bSelEditing;     // TRUE if selected range is in the current command line

    BOOL m_bSetFocus;       // TRUE if the focus is set, and FALSE if the ficus is killed
    //HWND m_hMainWnd;
    
    CWnd*   m_pParentWnd;
    

    /**
    * Get text from last line (without first prompt symbol). 
    *
    * @param    szCmd The pointer to a sending message.
    *
    * @return   TRUE if message was formed and sent.Otherwise, FALSE 
    *
    * comment   FALSE if callback function for sending message is not defined 
    */
	BOOL	ExecCmd(const char* szCmd);

	char*	GetLastLine(BOOL bAfterEnter = FALSE);
	void	ScrollToEnd();
	void	SetCmdLine(const char* szCmd);
	BOOL	InsertCommand();
	void	DeletePosArray();
	void	CreatePosArray();	

    /**
    * Processing of the cursor position changing.
    *
    * @param    nPosition The cursor position.
    *
    * @param    dir_type dir The cursor moving direction.
    */
    void	OnPosChanged(int nPosition, dir_type dir = none);
	
    int		GetSelItem(int nPosition);
	BOOL	SetSelItem(int nItem);
	BOOL	GetItemBounds(int nItem, long& nStart, long& nEnd);
	void	ChangeItemLen(int nItem, int nCount);
	void	ShowHint(int nIndex);
	void	ShowList(int nIndex);
	void	HideInfoControls();


//bool CSmartConsole::SetBitmapToMenuFromToolbar(CMenu* menu,
//    CBitmap& bitmapCut, CBitmap& bitmapCopy, CBitmap& bitmapPaste,
//    CBitmap& bitmapDelete);
//bool CSmartConsole::SetBitmapToMenuFromToolbar(CMenu* menu, 
//    CPtrArray& aBmpPtrs);

void SetBitmapToMenuFromArray(CMenu* pMenu, 
                          std::vector<unsigned int>& vecMenuItemIDs,
                          CPtrArray& arrayBmpPtr);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSmartConsole)
	public:
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSmartConsole();

	// Generated message map functions
protected:
	//{{AFX_MSG(CSmartConsole)
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
    afx_msg void OnPopupMessageList();
	afx_msg void OnPopupShowtooltips();
	afx_msg void OnPopupRun();
    afx_msg void OnPopupSave();
	afx_msg void OnPopupClear();
	afx_msg void OnPopupCopy();
	afx_msg void OnPopupCut();
	afx_msg void OnPopupPaste();
	afx_msg void OnPopupHelp();
	afx_msg void OnUpdatePopupCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePopupPaste(CCmdUI* pCmdUI);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG
//	LRESULT	OnLBClosed(WPARAM wParam, LPARAM lParam);
//	LRESULT	OnSetSel(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};


#endif  //#if !defined(SMARTCONSOLE_H_INCLUDED)
