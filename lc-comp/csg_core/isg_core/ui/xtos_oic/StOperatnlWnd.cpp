// StOperatnlWnd.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "StOperatnlWnd.h"


// CStOperatnlWnd

// Message Handler
BEGIN_MESSAGE_MAP(CStOperatnlWnd, CMDIChildWnd)
	//{{AFX_MSG_MAP(CHelloWnd)
	ON_WM_PAINT()
	ON_COMMAND(IDC_TEST_MODE, OnModeBtnPressed)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CStOperatnlWnd::menu;     // menu for all HELLO windows

// CStOperatnlWnd

// Construction
BOOL CStOperatnlWnd::Create(LPCTSTR szTitle, LONG style /* = 0 */,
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

IMPLEMENT_DYNCREATE(CStOperatnlWnd, CMDIChildWnd)

void CStOperatnlWnd::OnModeBtnPressed()
{
	this->MessageBox(_T("OPEN"),_T("Z"),MB_OK);
}

CStOperatnlWnd::CStOperatnlWnd()
{

	modeStateText = NULL;

	activeSitesText= NULL;

	lotID_Text = NULL;

	loadedText= NULL;
	lotSizeText= NULL;
	avgTestTimeText= NULL;

	   totalPassedText= NULL;
	   totalPassPercText= NULL;

	   totalTested_Text       = NULL ;

	   loadedText             = NULL ;

	   lotSizeText            = NULL ;
	   lotSizeBtn             = NULL ;

	   currentTestTimeBtn     = NULL ;

	   avgTestTimeText        = NULL ;
	   avgTestTime_Text         = NULL ;
}

CStOperatnlWnd::~CStOperatnlWnd()
{
	btnTest_Mode = NULL;
}


// CStOperatnlWnd message handlers

// OnPaint:
// Draw a string in the center of the client area.
//
void CStOperatnlWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rect;

//	dc.SetTextColor(m_clrText);
	//dc.SetBkColor(	RGB(120, 12, 25));
	//dc.SetBkColor(::GetSysColor(COLOR_WINDOW));

	int xLevel=0,yLevel=0;

	dc.SetTextColor(m_clrText);
	//dc.SetBkColor(	RGB(120, 120, 120));
	//dc.SetBkColor(::GetSysColor(COLOR_WINDOW));
	GetClientRect(rect);

	if(modeStateText == NULL)
	{
		CRect rctModeStateText = new CRect( 5,10,155,10+20);
		modeStateText = new CStatic;
		modeStateText->Create(_T("Mode: N/A"),
			WS_CHILD|WS_VISIBLE|SS_CENTER|BS_TEXT|WS_BORDER,
			rctModeStateText,
			this,IDC_STATIC_MODE_TEXT);
	}

	if(activeSitesText == NULL)
	{
		CRect rctActiveSitesText = new CRect( 160,10,310,10+20);
		activeSitesText = new CStatic;
		activeSitesText->Create(_T("Active Sites: 0"),
			WS_GROUP|WS_CHILD|WS_VISIBLE| SS_CENTER  | BS_TEXT |WS_BORDER  ,
				rctActiveSitesText,this,IDC_STATIC_MODE_TEXT);
	}

	if(lotID_Text == NULL)
	{	CRect rctLotIdText  = new CRect(5,40,5+305,40+20);
		lotID_Text = new CStatic;
		lotID_Text->Create(_T("Lot ID: <Unknown Lot>"),
			WS_GROUP|WS_CHILD|WS_VISIBLE| SS_CENTER  | BS_TEXT |WS_BORDER ,
			rctLotIdText,this, IDD_STATUS_BUTTON_LIST);
	}

	if(totalPassedText == NULL)
	{	totalPassedText= new CStatic;
		totalPassPercText= new CStatic;
	   
		CRect rctTotalPassedText =		new CRect(5,70,5+305,70+20);
		totalPassedText->Create(_T("Total Passed: Units 0 of 0."),
			WS_GROUP|WS_CHILD|WS_VISIBLE| BS_TEXT| SS_CENTER |WS_BORDER,
			rctTotalPassedText,this, IDC_STATIC_TOTAL_PASSED);

		CRect rctTotalPassPerc  =		new CRect(5,100,5+305,100+20);
		totalPassPercText->Create(_T("Total Percentage: 0.0%"),
			WS_GROUP|WS_CHILD|WS_VISIBLE| BS_TEXT| SS_CENTER |WS_BORDER,
			rctTotalPassPerc, this, IDC_BUTTON_PASSED_PERC);
	}

	if(totalTested_Text == NULL)
	{	CRect rctTotalTestedText =		new CRect(5,130,5+305,130+20);
		totalTested_Text= new CStatic;
		totalTested_Text->Create(_T("Total Tested: 0 Units"),
			WS_GROUP|WS_BORDER|WS_CHILD|WS_VISIBLE| BS_TEXT| SS_CENTER,
			rctTotalTestedText,this, IDC_STATIC_TOTAL_TESTED);

	}

	if(loadedText == NULL)
	{
		yLevel=330;
		xLevel+=10;
		CRect rectLoadedtext = new CRect(yLevel+5,xLevel,yLevel+250,xLevel+20);

		loadedText = new CStatic();
		loadedText->Create("Loaded: N/A",
			WS_GROUP|WS_CHILD|WS_VISIBLE|WS_BORDER| BS_TEXT| SS_CENTER,
			rectLoadedtext,this,IDC_STATIC_LOADED_TEXT);
	}

	if(lotSizeBtn == NULL)
	{
		xLevel+=30;
		CRect rectLotSizeText = new CRect(yLevel+5,xLevel,yLevel+250,xLevel+30);
		// xLevel+=30;
		CRect rectLotSizeBtn= new CRect(yLevel+5,xLevel,yLevel+250,xLevel+20);

	   lotSizeText= new CStatic();
	   lotSizeBtn= new CStatic();
	  // lotSizeText->Create("Lot Size: Unkown Size",WS_GROUP|WS_CHILD|WS_VISIBLE| BS_TEXT| SS_CENTER,
		// 	rectLotSizeText,this, IDC_BUTTON_UNKNWN_SIZE_BTN );
		lotSizeBtn->Create("Lot Size: Unknown Size",WS_CHILD|WS_VISIBLE| BS_TEXT| SS_CENTER |WS_BORDER,
			rectLotSizeBtn,this,IDC_STATIC_LOT_SIZE_TEXT);
	}
	if(currentTestTimeBtn == NULL)
	{
		xLevel+=30;
		// CRect rectCurrentTestTimeText = new CRect(yLevel+5,xLevel,yLevel+250,xLevel+30);
		//xLevel+=15;
		CRect rectCurrentTestTimeBtn= new CRect(yLevel+5,xLevel,yLevel+250,xLevel+20);

		currentTestTimeBtn= new CStatic();
		currentTestTimeBtn->Create("Current Test Time 0:T",WS_CHILD|WS_VISIBLE| BS_TEXT| SS_CENTER |WS_BORDER,
			rectCurrentTestTimeBtn,this,IDC_BUTTON_CURR_TEST_TIME_BTN);
	}

	if(avgTestTime_Text == NULL)
	{	xLevel+=30;
		CRect rectAvgTestTimeText = new CRect(yLevel+5,xLevel,yLevel+250,xLevel+20);
		//xLevel+=15;
		CRect rectAvgTestTime_Text= new CRect(yLevel+5,xLevel,yLevel+250,xLevel+20);

		avgTestTime_Text= new CStatic();
		avgTestTime_Text->Create("Avg. Test Time: 0 ms",WS_CHILD|WS_VISIBLE| BS_TEXT| SS_CENTER |WS_BORDER,
			rectAvgTestTime_Text,this,IDC_STATIC_AVG_TEST_TIME_TEXT); //IDC_BUTTON_AVG_TEST_TIME_BTN
	} 
}

void CStOperatnlWnd::setLoadedProgName(std::string buffer) 
{
	char localBuffer[256];
	sprintf(localBuffer,"Name: %s",buffer.c_str());
	if(buffer.length() <= 0)
		loadedText->SetWindowText("Unknown Name");
	else
		loadedText->SetWindowText(localBuffer);
}
void CStOperatnlWnd::setLoadedProgLotID(std::string buffer) 
{
	char localBuffer[256];
	sprintf(localBuffer,"Lot ID: %s",buffer.c_str());
	if(buffer.length() <= 0)
		lotID_Text->SetWindowText("Lot ID: Unknown ID");
	else
		lotID_Text->SetWindowText(localBuffer);
}

void CStOperatnlWnd::setProgModeStdStr(std::string buffer) 
{
	if(buffer.length() <= 0)
		modeStateText->SetWindowText("Unknown Mode");
	else
		modeStateText->SetWindowText(buffer.c_str());
}

