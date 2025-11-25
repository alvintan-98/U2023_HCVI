// TestProgOutput.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "TestProgOutput.h"


// CTestProgOutput

// Message Handler
BEGIN_MESSAGE_MAP(CTestProgOutput, CMDIChildWnd)
	//{{AFX_MSG_MAP(CHelloWnd)
	ON_WM_PAINT()
	ON_COMMAND(IDC_TEST_MODE, OnModeBtnPressed)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CTestProgOutput::menu;     // menu for all HELLO windows

// CTestProgOutput

// Construction
BOOL CTestProgOutput::Create(LPCTSTR szTitle, LONG style /* = 0 */,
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

IMPLEMENT_DYNCREATE(CTestProgOutput, CMDIChildWnd)

void CTestProgOutput::OnModeBtnPressed()
{
	this->MessageBox(_T("OPEN"),_T("Z"),MB_OK);
}

CTestProgOutput::CTestProgOutput()
{
	outputText = NULL;
	currentTestTime = new CTime(0,0);
}

CTestProgOutput::~CTestProgOutput()
{
	outputText = NULL;
}


// CTestProgOutput message handlers

// OnPaint:
// Draw a string in the center of the client area.
//
void CTestProgOutput::OnPaint()
{
	CPaintDC dc(this);
	CRect rect;
	CRect thisWinRect;
	int height=260,wide=650;
	CRect rctProgOutText = new CRect(10,10,wide,height);

	//dc.SetBkColor(::GetSysColor(COLOR_WINDOW));
	dc.SetTextColor(m_clrText);
	GetClientRect(rect);

	GetWindowRect(thisWinRect);
	height = abs(thisWinRect.bottom-thisWinRect.top)-40;
	wide = abs(thisWinRect.right - thisWinRect.left)-40;
	if( outputText == NULL )
	{
		outputText = new CEdit;

		outputText->Create(ES_MULTILINE | WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER
			|ES_AUTOVSCROLL|ES_AUTOHSCROLL | ES_READONLY |WS_BORDER | WS_VSCROLL 
			,rctProgOutText,this,IDC_PROG_OUTP_EDT);
	}
	else
	{	
		outputText->SetRedraw(TRUE);
		// outputText->SetWindowPlacement(SW_SHOWMAXIMIZED);
		outputText->SetRect(CRect(10,10,wide,height));
	}
}
void CTestProgOutput::setProgOutputNextLine(std::string str1)
{
	static int lineC=0;
	lineC++;

	char buffer[256];
	if(this != NULL && outputText != NULL)
	{
		sprintf(buffer,"%s\n\n",str1.c_str());
		outputText->SetWindowText(str1.c_str());
	}
}