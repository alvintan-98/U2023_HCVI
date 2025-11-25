// WaferTestResults.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "WaferTestResults.h"


// CWaferTestResults

// Message Handler
BEGIN_MESSAGE_MAP(CWaferTestResults, CMDIChildWnd)
	//{{AFX_MSG_MAP(CHelloWnd)
	ON_WM_PAINT()
	ON_COMMAND(IDC_TEST_MODE, OnModeBtnPressed)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CWaferTestResults::menu;     // menu for all HELLO windows

// CWaferTestResults

// Construction
BOOL CWaferTestResults::Create(LPCTSTR szTitle, LONG style /* = 0 */,
	const RECT& rect /* = rectDefault */,
	CMDIFrameWnd* parent /* = NULL */)
{
	// Setup the shared menu
	if (menu.m_hMenu == NULL)
		menu.LoadMenu(IDR_MAINFRAME);
	m_hMenuShared = menu.m_hMenu;

	// Register a custom WndClass and create a window.
	// This must be done because CHelloWnd has a custom icon.

	LPCTSTR lpszTestResultsClass =
		  AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
			LoadCursor(NULL, IDC_ARROW),
			(HBRUSH) (COLOR_WINDOW+1),
			LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_oicTYPE)));

	return CMDIChildWnd::Create(lpszTestResultsClass, szTitle, style, rect, parent);
}

IMPLEMENT_DYNCREATE(CWaferTestResults, CMDIChildWnd)

void CWaferTestResults::OnModeBtnPressed()
{
	this->MessageBox(_T("OPEN"),_T("Z"),MB_OK);
}

CWaferTestResults::CWaferTestResults()
{
	btnTest_Mode = NULL;
	currentTestTime = new CTime(0,0);
}

CWaferTestResults::~CWaferTestResults()
{
	btnTest_Mode = NULL;
}


// CWaferTestResults message handlers

// OnPaint:
// Draw a string in the center of the client area.
//
void CWaferTestResults::OnPaint()
{
	CPaintDC dc(this);
	CRect rect;
	CRect rctBtnTest_Mode_Pos = new CRect(10,10,70,150);

	dc.SetTextColor(m_clrText);
	//dc.SetBkColor(::GetSysColor(COLOR_WINDOW));
	GetClientRect(rect);
	//dc.DrawText(_T("Hello, World!"), -1, rect,
	//	DT_SINGLELINE | DT_CENTER | DT_VCENTER);

	if(btnTest_Mode == NULL)
	{
		btnTest_Mode = new CButton;
		btnTest_Mode->Create(_T("Mode"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,rctBtnTest_Mode_Pos,this,IDC_TEST_MODE);
	}

	// currentTestTime->GetLocalTm(0);// GetLocalTm
	// btnTest_Mode->SetWindowText(
	currentTestTime->GetCurrentTime();

	//currentTestTime->GetTime();
}
