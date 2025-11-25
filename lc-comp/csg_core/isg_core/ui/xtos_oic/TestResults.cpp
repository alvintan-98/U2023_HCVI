// TestResults.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "TestResults.h"


// Message Handler
BEGIN_MESSAGE_MAP(CTestResults, CMDIChildWnd)
	//{{AFX_MSG_MAP(CHelloWnd)
	ON_WM_PAINT()
	ON_COMMAND(IDC_TEST_MODE, OnModeBtnPressed)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CTestResults::menu;     // menu for all HELLO windows

// CTestResults

// Construction
BOOL CTestResults::Create(LPCTSTR szTitle, LONG style /* = 0 */,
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

IMPLEMENT_DYNCREATE(CTestResults, CMDIChildWnd)

void CTestResults::OnModeBtnPressed()
{
	this->MessageBox(_T("OPEN"),_T("Z"),MB_OK);
}

CTestResults::CTestResults()
{	numberOfSites = 0;
	btnTest_Mode = NULL;
	int index =0;
	for(index=0;index<16;index++)
	{
		siteLabelText[index] = NULL;
		siteProgCtrl[index] = NULL;
		siteCummPassedText[index] = NULL;
		siteCummFailedText[index] = NULL;
		passedDevAmount[index] = 0;
		failedDevAmount[index] = 0;
		totalOfDevices[index] = 0;
	}

	index=0;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD2;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD3;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD4;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD5;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD6;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD7;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD8;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD9;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD10;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD11;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD12;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD13;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD14;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD15;
	siteTextProgCtrl_IDD[index++] = IDC_GRP_BOX_SITE_CUM_YIELD16;


	index=0;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE0;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE1;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE2;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE3;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE4;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE5;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE6;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE7;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE8;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE9;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE10;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE11;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE12;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE13;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE14;
	siteProgCtrl_IDD[index++] = IDC_PROG_SITE15;

	index=0;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_0;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_1;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_2;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_3;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_4;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_5;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_6;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_7;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_8;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_9;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_10;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_11;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_12;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_13;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_14;
	siteProgPassedText_IDD[index++] = IDC_TEST_CUMM_PASS_15;

	index=0;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_0;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_1;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_2;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_3;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_4;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_5;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_6;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_7;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_8;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_9;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_10;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_11;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_12;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_13;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_14;
	siteProgFailedText_IDD[index++] = IDC_TEST_CUMM_FAILED_15;

	currentTestTime = new CTime(0,0);
}

CTestResults::~CTestResults()
{
	btnTest_Mode = NULL;
}


// CTestResults message handlers

// OnPaint:
// Draw a string in the center of the client area.
//
void CTestResults::OnPaint()
{	int index;
	char buffer[256];
	int left,top;
	int adjustWide = 10;
	CPaintDC dc(this);
	CRect rect;
	CRect rctBtnTest_Mode_Pos = new CRect(10,10,70,150);

	//dc.SetTextColor(m_clrText);
	//dc.SetBkColor(::GetSysColor(COLOR_WINDOW));
	GetClientRect(rect);
	//dc.DrawText(_T("Hello, World!"), -1, rect,
	//	DT_SINGLELINE | DT_CENTER | DT_VCENTER);

	// First Labels 'Site 0' to 'Site 15'
	for(index=0;index<16;index++)
	{	
		left = 10+((110+adjustWide)*(index%4));
		top = 10+60*((index/4)%16);
		
		if( siteLabelText[index] == NULL)
		{	sprintf(buffer,"<Site %d>",index);
			siteTextProgRectValues[index] = new CRect(
				left,
				top,
				left+ 100+adjustWide, 
				top + 30 );
			siteLabelText[index] = new CStatic;
			siteLabelText[index]->Create(buffer,
				WS_CHILD|WS_VISIBLE|SS_CENTER,
				*siteTextProgRectValues[index],
				this,
				siteTextProgCtrl_IDD[index]);
				siteLabelText[index]->EnableWindow(FALSE);
		}
		else if(index <= numberOfSites)
		{
			siteLabelText[index]->EnableWindow(TRUE);
		}

	// Second Progress Bars for each site: 'Site 0' to 'Site 15'
		left = left; // same left parameter
		top = top+20; // add 30 points to place below text
		if( siteProgCtrl[index] == NULL)
		{
			siteCtrlProgRectValues[index] = new CRect(
				left,
				top,
				left+ 100 + adjustWide, 
				top + 10 );
			siteProgCtrl[index] = new CProgressCtrl();
			siteProgCtrl[index]->Create(
				WS_CHILD|WS_VISIBLE|PBS_SMOOTH,
				*siteCtrlProgRectValues[index],
				this,
				siteProgCtrl_IDD[index]);
				siteProgCtrl[index]->SetBkColor(RGB(250, 200, 80));
				siteProgCtrl[index]->SetRange(0,1000);
				siteProgCtrl[index]->SetPos(0);
				siteProgCtrl[index]->EnableWindow(FALSE);
		}
		else if(index <= numberOfSites)
		{
			siteProgCtrl[index]->EnableWindow(TRUE);
		}

	// Thirds Progress Passed for each site: 'Site 0' to 'Site 15'
		left = left;
		top = top +10;
		if( siteCummPassedText[index] == NULL)
		{	sprintf(buffer,"%3.1f%%",0.0);
			siteCummProgPassedRectValues[index] = new CRect(
				left,
				top,
				left+ 48+(adjustWide/2), 
				top + 20 );
			siteCummPassedText[index] = new CStatic;
			siteCummPassedText[index]->Create(buffer,
				WS_CHILD|WS_VISIBLE|SS_CENTER,
				*siteCummProgPassedRectValues[index],
				this,
				siteProgPassedText_IDD[index]);
			//siteCummPassedText[index]->SetFo

			siteCummPassedText[index]->EnableWindow(FALSE);
		}
		else if(index <= numberOfSites)
		{
			siteCummPassedText[index]->EnableWindow(TRUE);
		}

	// Fourth Progress Failed for each site: 'Site 0' to 'Site 15'
		left = left+50+adjustWide/2;
		top = top;
		if( siteCummFailedText[index] == NULL)
		{	sprintf(buffer,"%3.1f%%",0.0);
			siteCummProgFailedRectValues[index] = new CRect(
				left,
				top,
				left+ 50+adjustWide/2, 
				top + 20 );
			siteCummFailedText[index] = new CStatic;
			siteCummFailedText[index]->Create(buffer,
				WS_CHILD|WS_VISIBLE|SS_CENTER,
				*siteCummProgFailedRectValues[index],
				this,
				siteProgFailedText_IDD[index]);
//			CFont *tFont = siteCummFailedText[index]->GetFont();
//			siteCummFailedText[index]->SetFont(
			siteCummFailedText[index]->EnableWindow(FALSE);

		}
		else if(index <= numberOfSites)
		{
			siteCummFailedText[index]->EnableWindow(TRUE);
		}
	}
	if(btnTest_Mode == NULL)
	{
		// btnTest_Mode = new CButton;
		// btnTest_Mode->Create(_T("Mode"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,rctBtnTest_Mode_Pos,this,IDC_TEST_MODE);
	}

	// currentTestTime->GetLocalTm(0);// GetLocalTm
	// btnTest_Mode->SetWindowText(
	currentTestTime->GetCurrentTime();

}

void CTestResults::updateSiteInfoResults(long site,long passedAmt1, long failedAmt1)
{	
	char buffer[32];
	double  passY_Perc=0.0;
	double  failedY_Perc=0.0;
	numberOfSites = site;
	passedDevAmount[site] = passedAmt1;
	failedDevAmount[site] = failedAmt1;	
	passY_Perc = 100.0*(double)passedDevAmount[site]/(double)(passedDevAmount[site]+failedDevAmount[site]);
	failedY_Perc = 100.0*(double)failedDevAmount[site]/(double)(passedDevAmount[site]+failedDevAmount[site]);

//	sprintf(buffer,"Site %d: %d(P)+%d(F)=%d(T)",site,passedDevAmount[site],failedDevAmount[site],passedDevAmount[site]+failedDevAmount[site]);
//	siteLabelText[site]->SetWindowText(buffer);


	sprintf(buffer,"%3.1f%%P",passY_Perc);
	siteCummPassedText[site]->SetWindowText(buffer);
	sprintf(buffer,"%3.1f%%F",failedY_Perc);
	siteCummFailedText[site]->SetWindowText(buffer);
	siteCummFailedText[site]->SendMessage(PBM_SETBKCOLOR, 0,RGB(0xD4, 0x00, 0xC8));
	siteCummFailedText[site]->SendMessage(PBM_SETBARCOLOR, 0, RGB(0xD4, 0xD0, 0xC8));
	siteProgCtrl[site]->SetPos((int)(10*(long)passY_Perc)%1000);
	return ;
}

// // to refresh window after a value update
void CTestResults::updateRefreshWindow(void)
{
	this->UpdateWindow();
}
void CTestResults::resetSiteInfoResults(void)
{	int i;
	for(i=0;i<16;i++)
	{
		siteProgCtrl[i]->SetPos(0);
		siteCummPassedText[i]->SetWindowText("0.0%");
		siteCummFailedText[i]->SetWindowText("0.0%");

		passedDevAmount[i] = 0;
		failedDevAmount[i] = 0;
		totalOfDevices[i] = 0;
	}
}