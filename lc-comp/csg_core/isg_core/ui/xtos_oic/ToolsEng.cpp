// ToolsEng.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "ToolsEng.h"


// CToolsEng

// Message Handler
BEGIN_MESSAGE_MAP(CToolsEng, CMDIChildWnd)
	//{{AFX_MSG_MAP(CHelloWnd)
	ON_WM_PAINT()
	ON_COMMAND(IDC_TEST_MODE, OnModeBtnPressed)
	ON_BN_CLICKED(IDC_UNLOAD_BTN, OnBtnUnloadCommand)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CToolsEng::menu;     // menu for all HELLO windows

// CToolsEng

// Construction
BOOL CToolsEng::Create(LPCTSTR szTitle, LONG style /* = 0 */,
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

IMPLEMENT_DYNCREATE(CToolsEng, CMDIChildWnd)

CToolsEng::CToolsEng()
{
	btnTest_Mode = NULL;
	currentTestTime = new CTime(0,0);
	 btnUnloadCmd= NULL;
	 btnDatalogCmd= NULL;
	 btnEngineeringCmd= NULL;
	 btnViewSummary= NULL;
	 btnManualTestCmd= NULL;
	 btnCalibrationCmd= NULL;
	 btnAbortCmd= NULL;
	 btnExitCmd= NULL;
}

CToolsEng::~CToolsEng()
{
	 btnTest_Mode = NULL;

	 btnUnloadCmd= NULL;
	 btnDatalogCmd= NULL;
	 btnEngineeringCmd= NULL;
	 btnViewSummary= NULL;
	 btnManualTestCmd= NULL;
	 btnCalibrationCmd= NULL;
	 btnAbortCmd= NULL;
	 btnExitCmd= NULL;

}


// CToolsEng message handlers

// OnPaint:
// Draw a string in the center of the client area.
//
void CToolsEng::OnPaint()
{
	CPaintDC dc(this);
	CRect rect;
	CRect rctBtnTest_Mode_Pos = new CRect(10,10,70,150);
	int x,y,x2,y2;

	dc.SetTextColor(m_clrText);
	//dc.SetBkColor(::GetSysColor(COLOR_WINDOW));
	GetClientRect(rect);
	//dc.DrawText(_T("Hello, World!"), -1, rect,
	//	DT_SINGLELINE | DT_CENTER | DT_VCENTER);

	x=10;y=10;x2=x+120;y2=y+50;
	if(btnTest_Mode == NULL)
	{
		//btnTest_Mode = new CButton;
		//btnTest_Mode->Create(_T("Mode"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,rctBtnTest_Mode_Pos,this,IDC_TEST_MODE);
	}

	if (btnUnloadCmd == NULL)
	{
		// x=10;y=y2+10;x2=x+120;y2=y+50;
		CRect stdRect = new CRect(x,y,x2,y2);
		btnUnloadCmd = new CButton;
		btnUnloadCmd->Create(_T("UNLOAD"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			stdRect,this,IDC_UNLOAD_BTN);
	}
	if (btnDatalogCmd == NULL)
	{
		x=10;y=y2+10;x2=x+120;y2=y+50;
		CRect stdRect = new CRect(x,y,x2,y2);
		btnDatalogCmd = new CButton;
		btnDatalogCmd->Create(_T("Datalog"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			stdRect,this,IDC_DATALOG_BTN);
	}
	if (btnEngineeringCmd == NULL)
	{
		x=10;y=y2+10;x2=x+120;y2=y+50;
		CRect stdRect = new CRect(x,y,x2,y2);
		btnEngineeringCmd = new CButton;
		btnEngineeringCmd->Create(_T("Eningeering"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			stdRect,this,IDC_ENGINR_BTN);
	}
	if (btnViewSummary == NULL)
	{
		x=10;y=y2+10;x2=x+120;y2=y+50;
		CRect stdRect = new CRect(x,y,x2,y2);
		btnViewSummary = new CButton;
		btnViewSummary->Create(_T("View Summary"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			stdRect,this,IDC_VIEW_SUM_BTN);
	}
	if (btnManualTestCmd == NULL)
	{
		x=10;y=y2+10;x2=x+120;y2=y+50;
		CRect stdRect = new CRect(x,y,x2,y2);
		btnManualTestCmd = new CButton;
		btnManualTestCmd->Create(_T("Manual Test"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			stdRect,this,IDC_MAN_TEST_BTN);
	}
	if (btnCalibrationCmd == NULL)
	{
		x=10;y=y2+10;x2=x+120;y2=y+50;
		CRect stdRect = new CRect(x,y,x2,y2);
		btnCalibrationCmd = new CButton;
		btnCalibrationCmd->Create(_T("Calibration"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			stdRect,this,IDC_CALIBR_BTN);
	}
	if (btnAbortCmd == NULL)
	{
		x=10;y=y2+10;x2=x+120;y2=y+50;
		CRect stdRect = new CRect(x,y,x2,y2);
		btnAbortCmd = new CButton;
		btnAbortCmd->Create(_T("About"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			stdRect,this,IDC_ABOUT_BTN);
	}
	if (btnExitCmd == NULL)
	{
		x=10;y=y2+10;x2=x+120;y2=y+50;
//		CRect stdRect = new CRect(x,y,x2,y2);
//		btnExitCmd = new CButton;
//		btnExitCmd->Create(_T("Exit"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
//			stdRect,this,IDC_TOOLENGR_EXIT_BTN);
	}

	// currentTestTime->GetLocalTm(0);// GetLocalTm
	// btnTest_Mode->SetWindowText(
	currentTestTime->GetCurrentTime();

}

void CToolsEng::OnModeBtnPressed()
{

}

void CToolsEng::OnBtnUnloadCommand()
{

}
