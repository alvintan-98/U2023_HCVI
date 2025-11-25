// SmartConsoleView.cpp : implementation file
//

#include "stdafx.h"
#include "fasim2.h"

#include "MainFrm.h"
#include "SmartConsoleView.h"



#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSmartConsoleView

IMPLEMENT_DYNCREATE(CSmartConsoleView, CFormView)

CSmartConsoleView::CSmartConsoleView()
	: CFormView(CSmartConsoleView::IDD)
{
	//{{AFX_DATA_INIT(CSmartConsoleView)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CSmartConsoleView::~CSmartConsoleView()
{
}

void CSmartConsoleView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSmartConsoleView)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSmartConsoleView, CFormView)
	//{{AFX_MSG_MAP(CSmartConsoleView)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSmartConsoleView diagnostics

#ifdef DEBUG
void CSmartConsoleView::AssertValid() const
{
	CFormView::AssertValid();
}

void CSmartConsoleView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSmartConsoleView message handlers

BOOL CSmartConsoleView::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, 
                               DWORD dwStyle, const RECT& rect, 
                               CWnd* pParentWnd, UINT nID, 
                               CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	//return CFormView::Create(lpszClassName, lpszWindowName, dwStyle, rect, 
    //      pParentWnd, nID, pContext);
    if (CFormView::Create(lpszClassName, lpszWindowName, dwStyle, rect, 
        pParentWnd, nID, pContext))
    {
        //  dwStyle = WS_CHILD | WS_VISIBLE
        m_SmartConsole.Create(WS_CHILD | WS_VISIBLE, rect, this, 0); //dwStyle

		return TRUE;
    }
    return FALSE;
}

void CSmartConsoleView::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
    // TODO: Add your message handler code here

    ArrangeControls();
}


//////////////////////////////////////////////////////////////////////////

//  protected:
void	CSmartConsoleView::ArrangeControls()
{
	//	resize controls
	if (::IsWindow(m_SmartConsole.m_hWnd))
	{
		CRect		rect;
		GetClientRect(rect);

        m_SmartConsole.MoveWindow(rect);
		//	repaint after resizing
		Invalidate();
		UpdateWindow();
	}
}


//  protected:
void CSmartConsoleView::SetConsole(
                      PInputCallback OnConsoleInput,
                      PConsoleContxtMenuCallback OnConsoleContxtMenuCallback)
{
    CFasim2App* pFasimApp = (CFasim2App*)AfxGetApp();

    m_SmartConsole.SetCommands(pFasimApp->m_pCmdCollection);
    m_SmartConsole.SetInputCallback(OnConsoleInput);
    m_SmartConsole.SetInputCallbackParam(&pFasimApp->m_commands);

    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
    m_SmartConsole.setConsoleContxtMenu(OnConsoleContxtMenuCallback);
}

/*
//  protected:
void CSmartConsoleView::SetConsole(PInputCallback OnConsoleInput)
{
    CFasim2App* pFasimApp = (CFasim2App*)AfxGetApp();

    m_SmartConsole.SetCommands(pFasimApp->m_pCmdCollection);
    m_SmartConsole.SetInputCallback(OnConsoleInput);
    m_SmartConsole.SetInputCallbackParam(&pFasimApp->m_commands);
}
*/



HWND CSmartConsoleView::GetConsoleHWND()
{
    return m_SmartConsole.m_hWnd;
}

BOOL CSmartConsoleView::GetConsoleSelEditing()
{
    return m_SmartConsole.GetSelEditing();
}

