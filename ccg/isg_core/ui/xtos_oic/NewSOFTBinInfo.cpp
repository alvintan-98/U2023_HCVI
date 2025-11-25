// NewSOFTBinInfo.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "DataBlock.h"
#include "NewSOFTBinInfo.h"

// CNewSOFTBinInfo

// Message Handler
BEGIN_MESSAGE_MAP(CNewSOFTBinInfo, CMDIChildWnd)
	//{{AFX_MSG_MAP(CNewSOFTBinInfo)
//	ON_COMMAND(ID_BUTTON_SITES_SOFTBIN, OnButtonSitesSOFTBIN)
//	ON_CBN_SELCHANGE(IDC_COMBO_SITE1, OnCbnSelchangeComboSite1)
	ON_CBN_SELCHANGE(IDC_COMBO1_W, OnButtonSitesSOFTBIN)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CNewSOFTBinInfo::menu;     // menu for all HELLO windows

// CNewSOFTBinInfo
// Construction
BOOL CNewSOFTBinInfo::Create(LPCTSTR szTitle, LONG style /* = 0 */,
	const RECT& rect /* = rectDefault */,
	CMDIFrameWnd* parent /* = NULL */)
{
	if (menu.m_hMenu == NULL)
		menu.LoadMenu(IDR_MAINFRAME);
	m_hMenuShared = menu.m_hMenu;

	// Register a custom WndClass and create a window.
	// This must be done because CNewSOFTBinInfo has a custom icon.

	LPCTSTR lpszTestResultsClass =
		  AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
			LoadCursor(NULL, IDC_ARROW),
			(HBRUSH) (COLOR_WINDOW+1),
			LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_oicTYPE)));

	return CMDIChildWnd::Create(lpszTestResultsClass, szTitle, style, rect, parent);
}

IMPLEMENT_DYNCREATE(CNewSOFTBinInfo, CMDIChildWnd)

CNewSOFTBinInfo::CNewSOFTBinInfo()
{
	md_softBinSelectedSite=-1;
	md_displayMode=0;
	firstTimeUpdate=true;
	int valueStatic1_IDD[32]={IDC_STATIC_SOFTBIN_INFO,
	IDC_STATIC_SOFTBIN_INFO2 ,
	IDC_STATIC_SOFTBIN_INFO3 ,
	IDC_STATIC_SOFTBIN_INFO4 ,
	IDC_STATIC_SOFTBIN_INFO5 ,
	IDC_STATIC_SOFTBIN_INFO6 ,
	IDC_STATIC_SOFTBIN_INFO7 ,
	IDC_STATIC_SOFTBIN_INFO8 ,
	IDC_STATIC_SOFTBIN_INFO9 ,
	IDC_STATIC_SOFTBIN_INFO10 ,
	IDC_STATIC_SOFTBIN_INFO11,
	IDC_STATIC_SOFTBIN_INFO12 ,
	IDC_STATIC_SOFTBIN_INFO13 ,
	IDC_STATIC_SOFTBIN_INFO14 ,
	IDC_STATIC_SOFTBIN_INFO15 ,
	IDC_STATIC_SOFTBIN_INFO16 };
	/*,
	IDC_STATIC_SOFTBIN_INFO17 ,
	IDC_STATIC_SOFTBIN_INFO18 ,
	IDC_STATIC_SOFTBIN_INFO19 ,
	IDC_STATIC_SOFTBIN_INFO20 ,
	IDC_STATIC_SOFTBIN_INFO21 ,
	IDC_STATIC_SOFTBIN_INFO22 ,
	IDC_STATIC_SOFTBIN_INFO23 ,
	IDC_STATIC_SOFTBIN_INFO24 ,
	IDC_STATIC_SOFTBIN_INFO25 ,
	IDC_STATIC_SOFTBIN_INFO26 ,
	IDC_STATIC_SOFTBIN_INFO27 ,
	IDC_STATIC_SOFTBIN_INFO28 ,
	IDC_STATIC_SOFTBIN_INFO29 ,
	IDC_STATIC_SOFTBIN_INFO30 ,
	IDC_STATIC_SOFTBIN_INFO31 ,
	IDC_STATIC_SOFTBIN_INFO32}; */
	memcpy(static_softBinSite_no_IDD,valueStatic1_IDD,sizeof(int)*32);

	int static_progress_IDD[32]={IDC_PROGRESS_HDBIN_PCT,
	IDC_PROGRESS_HDBIN_PCT2 ,
	IDC_PROGRESS_HDBIN_PCT3 ,
	IDC_PROGRESS_HDBIN_PCT4 ,
	IDC_PROGRESS_HDBIN_PCT5 ,
	IDC_PROGRESS_HDBIN_PCT6 ,
	IDC_PROGRESS_HDBIN_PCT7 ,
	IDC_PROGRESS_HDBIN_PCT8 ,
	IDC_PROGRESS_HDBIN_PCT9 ,
	IDC_PROGRESS_HDBIN_PCT10 ,
	IDC_PROGRESS_HDBIN_PCT11,
	IDC_PROGRESS_HDBIN_PCT12 ,
	IDC_PROGRESS_HDBIN_PCT13 ,
	IDC_PROGRESS_HDBIN_PCT14 ,
	IDC_PROGRESS_HDBIN_PCT15 ,
	IDC_PROGRESS_HDBIN_PCT16 };/*,
	IDC_PROGRESS_HDBIN_PCT17 ,
	IDC_PROGRESS_HDBIN_PCT18 ,
	IDC_PROGRESS_HDBIN_PCT19 ,
	IDC_PROGRESS_HDBIN_PCT20 ,
	IDC_PROGRESS_HDBIN_PCT21 ,
	IDC_PROGRESS_HDBIN_PCT22 ,
	IDC_PROGRESS_HDBIN_PCT23 ,
	IDC_PROGRESS_HDBIN_PCT24 ,
	IDC_PROGRESS_HDBIN_PCT25 ,
	IDC_PROGRESS_HDBIN_PCT26 ,
	IDC_PROGRESS_HDBIN_PCT27 ,
	IDC_PROGRESS_HDBIN_PCT28 ,
	IDC_PROGRESS_HDBIN_PCT29 ,
	IDC_PROGRESS_HDBIN_PCT30 ,
	IDC_PROGRESS_HDBIN_PCT31 ,
	IDC_PROGRESS_HDBIN_PCT32}; */
	memcpy(static_softBinProgress_IDD,static_progress_IDD,sizeof(int)*32);

	int static_amt_perc[32]={IDC_STATIC_AMT_PERC,
	IDC_STATIC_AMT_PERC2 ,
	IDC_STATIC_AMT_PERC3 ,
	IDC_STATIC_AMT_PERC4 ,
	IDC_STATIC_AMT_PERC5 ,
	IDC_STATIC_AMT_PERC6 ,
	IDC_STATIC_AMT_PERC7 ,
	IDC_STATIC_AMT_PERC8 ,
	IDC_STATIC_AMT_PERC9 ,
	IDC_STATIC_AMT_PERC10 ,
	IDC_STATIC_AMT_PERC11,
	IDC_STATIC_AMT_PERC12 ,
	IDC_STATIC_AMT_PERC13 ,
	IDC_STATIC_AMT_PERC14 ,
	IDC_STATIC_AMT_PERC15 ,
	IDC_STATIC_AMT_PERC16 }; /*,
	IDC_STATIC_AMT_PERC17 ,
	IDC_STATIC_AMT_PERC18 ,
	IDC_STATIC_AMT_PERC19 ,
	IDC_STATIC_AMT_PERC20 ,
	IDC_STATIC_AMT_PERC21 ,
	IDC_STATIC_AMT_PERC22 ,
	IDC_STATIC_AMT_PERC23 ,
	IDC_STATIC_AMT_PERC24 ,
	IDC_STATIC_AMT_PERC25 ,
	IDC_STATIC_AMT_PERC26 ,
	IDC_STATIC_AMT_PERC27 ,
	IDC_STATIC_AMT_PERC28 ,
	IDC_STATIC_AMT_PERC29 ,
	IDC_STATIC_AMT_PERC30 ,
	IDC_STATIC_AMT_PERC31 ,
	IDC_STATIC_AMT_PERC32};  */
//	outputText = NULL;
//	currentTestTime = new CTime(0,0);
	memcpy(static_softBinAmt_Perc,static_amt_perc,sizeof(int)*32);

	resetBinInfo();
}

CNewSOFTBinInfo::~CNewSOFTBinInfo()
{
//	outputText = NULL;
}


// CNewSOFTBinInfo message handlers

// OnPaint:
// Draw a string in the center of the client area.
//

void CNewSOFTBinInfo::CreateWindowObjects(void)
{
	CRect row0Rect[32];
	CRect row1Rect[32];
	CRect row2Rect[32];		
	CRect rectButton1,rectButton2;
	char buffer[128];
	rectButton1 = CRect(90,10,90+100,10+120);
	rectButton2 = CRect(10,10,10+100,10+120);
	if(md_softBinSelectedSite < 0)
	{
		sprintf(buffer,"All Sites:");

		m_comboBox_Sites = new CComboBox;
		m_comboBox_Sites->Create(
			WS_CHILD|WS_VISIBLE|CBS_DROPDOWN |SS_LEFT, 
			rectButton2,this,IDC_COMBO1_W);
		m_comboBox_Sites->ResetContent();
		m_comboBox_Sites->AddString(buffer);
		m_comboBox_Sites->SetCurSel(0);
		for(int i =0; i<16;i++)
		{	
			sprintf(buffer,"Site %d",i);
			m_comboBox_Sites->AddString(buffer);
		}

		for(int i =0; i<16;i++)
		{	
			int left=0;
			static int top=0;
			left =10;
			top = 30*i+40;

			sprintf(buffer,"%d",i);
			row0Rect[i] = new CRect(left,top,left+120,top+24);
			m_stc_softBin_no[i] = new CStatic;
			m_stc_softBin_no[i]->Create(buffer,
				WS_CHILD|WS_VISIBLE|WS_BORDER|SS_LEFT, 
				row0Rect[i],this,static_softBinSite_no_IDD[i]);

			left = left+120+2;
			row1Rect[i] = new CRect(left,top,left+80,top+24);
			m_prog_perc[i] = new CProgressCtrl ;
			m_prog_perc[i]->Create(WS_CHILD|WS_VISIBLE|PBS_SMOOTH,
				row1Rect[i],this,static_softBinProgress_IDD[i]);
			m_prog_perc[i]->SetBkColor(RGB(250, 200, 80)); 
			m_prog_perc[i]->SetRange(0,1000);				
			left = left+80+2;
			row2Rect[i] = new CRect(left,top,left+160,top+24);
			m_stc_softBin_amt_perc[i] = new CStatic;
			m_stc_softBin_amt_perc[i]->Create(buffer,
				WS_CHILD|WS_BORDER|SS_LEFT, 
				row2Rect[i],this,static_softBinAmt_Perc[i]);
		}
	}
	else
	{
		sprintf(buffer,"Site %d:",this->md_softBinSelectedSite);
		sprintf(buffer,"All Sites:");
		m_comboBox_Sites = new CComboBox;
		m_comboBox_Sites->Create(
			WS_CHILD|WS_VISIBLE|CBS_DROPDOWN|SS_LEFT, 
			rectButton2,this,IDC_COMBO1_W);
		m_comboBox_Sites->ResetContent();
		m_comboBox_Sites->AddString(buffer);
		m_comboBox_Sites->SetCurSel(0);
		for(int i =0; i<16;i++)
		{	
			sprintf(buffer,"Site %d",i);
			m_comboBox_Sites->AddString(buffer);
		}

		for(int i =0; i<16;i++)
		{	
			int left=0;
			static int top=0;
			left =10;
			top = 30*i+40;
			/////

			sprintf(buffer,"%d",i);
			row0Rect[i] = new CRect(left,top,left+120,top+24);
			m_stc_softBin_no[i] = new CStatic;
			m_stc_softBin_no[i]->Create(buffer,
				WS_CHILD|WS_VISIBLE|WS_BORDER|SS_LEFT, 
				row0Rect[i],this,static_softBinSite_no_IDD[i]);

			left = left+120;
			row1Rect[i] = new CRect(left,top,left+80,top+24);
			m_prog_perc[i] = new CProgressCtrl ;
			m_prog_perc[i]->Create(WS_CHILD|PBS_SMOOTH,
				row1Rect[i],this,static_softBinProgress_IDD[i]);
			m_prog_perc[i]->SetBkColor(RGB(250,200, 80)); 
			m_prog_perc[i]->SetRange(0,1000);				

			left = left+80;
			row2Rect[i] = new CRect(left,top,left+160,top+24);
			m_stc_softBin_amt_perc[i] = new CStatic;
			m_stc_softBin_amt_perc[i]->Create(buffer,
				WS_CHILD|WS_BORDER|SS_LEFT, 
				row2Rect[i],this,static_softBinAmt_Perc[i]);
			}
	}
}

void CNewSOFTBinInfo::OnPaint()
{ 
	static bool firstTime = true;
	if(firstTime == true)
	{
		firstTime = false;
		this->CreateWindowObjects();
		// EnableWindow(FALSE);
		// SetRedraw(FALSE);
	}
	firstTime = false;
}

void CNewSOFTBinInfo::updateSoftBinTextInfo(long softBin, char* softBinIDBuffer)
{
	int lenStr=0;
	lenStr = strlen(softBinIDBuffer);
	m_comboBox_Sites->EnableWindow(TRUE);
	if(lenStr > 0 && lenStr < ID_STRING_MAX_LEN)
		strncpy(m_soft_bin_id_string[softBin],softBinIDBuffer,ID_STRING_MAX_LEN);
	this->softBinIDTextReceived[softBin] = true;

	for(int l_bin=0;l_bin<16;l_bin++)
	{
					m_stc_softBin_no[l_bin]->ShowWindow(SW_HIDE);
					m_stc_softBin_amt_perc[l_bin]->ShowWindow(SW_HIDE);
					m_prog_perc[l_bin]->ShowWindow(SW_HIDE);
	}
}

void CNewSOFTBinInfo::updateSoftBinInfo(DataBlockProgType  dataBlock)
{	int col1,row1;
	char buffer[256];
	long softBin = dataBlock.m_softBin;
	long site = dataBlock.m_site;
	long status = dataBlock.m_status;

	if(firstTimeUpdate == true)
	{
		firstTimeUpdate = false;
		m_comboBox_Sites->ResetContent();
		sprintf(buffer,"All Sites:");
		m_comboBox_Sites->AddString(buffer);
		m_comboBox_Sites->SetCurSel(0);
		for(int i =0; i<=dataBlock.m_curr_num_sites;i++)
		{	
			sprintf(buffer,"Site %d",i);
			m_comboBox_Sites->AddString(buffer);
		}
	}

	if(md_softBinSelectedSite < 0)
	{
		for(int l_site=0;l_site<16;l_site++)
		{
			if(	dataBlock.m_soft_bin_total_passed_count_per_site[l_site]>0 )
			{
				m_stc_softBin_no[l_site]->EnableWindow(TRUE);
				m_stc_softBin_no[l_site]->ShowWindow(SW_SHOW);
				m_stc_softBin_amt_perc[l_site]->EnableWindow(TRUE);
				m_prog_perc[l_site]->EnableWindow(TRUE);
				m_stc_softBin_amt_perc[l_site]->ShowWindow(SW_SHOW);
				m_prog_perc[l_site]->ShowWindow(SW_SHOW);
				if (dataBlock.m_num_soft_bin == 0)
					break;
				double percVV = (double)100.0 * (double) dataBlock.m_soft_bin_total_passed_count_per_site[l_site] / (double)dataBlock.m_num_soft_bin;
				sprintf(buffer,"%-2d:",l_site);
				m_prog_perc[l_site]->SetPos( 10 * (int)percVV);
				m_stc_softBin_no[l_site]->SetWindowText(buffer);
	//				m_stc_softBin_no[l_site]->ShowWindow(SW_SHOW);
				sprintf(buffer,"%-4d (%3.2f%%)",
						dataBlock.m_soft_bin_total_passed_count_per_site[l_site],percVV);
				m_stc_softBin_amt_perc[l_site]->SetWindowText(buffer);
			}
			else
			{
				m_stc_softBin_no[l_site]->EnableWindow(FALSE);
				m_stc_softBin_no[l_site]->ShowWindow(SW_HIDE);
				m_stc_softBin_amt_perc[l_site]->EnableWindow(FALSE);
				m_prog_perc[l_site]->EnableWindow(FALSE);
				m_stc_softBin_amt_perc[l_site]->ShowWindow(SW_HIDE);
				m_prog_perc[l_site]->ShowWindow(SW_HIDE);
			}
		}
	}
	else
	{
		int l_site = md_softBinSelectedSite;
		int totalForAllBins = 0;
		for(int l_bin=0;l_bin<16;l_bin++)
		{
			totalForAllBins = totalForAllBins +
				dataBlock.m_soft_bin_count_per_bin_per_site[l_bin][l_site];
		}

		sprintf(buffer,"Site %d.",this->md_softBinSelectedSite);
		col1 = 10;
		row1 = 10;

		for(int l_bin=0;l_bin<16;l_bin++)
		{
			if (dataBlock.m_num_soft_bin == 0)
				break;
			if(softBinIDTextReceived[l_bin] == false)
			{ // make invisible the ENTRY
				m_stc_softBin_no[l_bin]->SetWindowText("");
				m_stc_softBin_amt_perc[l_bin]->SetWindowText("");
				m_prog_perc[l_bin]->SetPos(0);
				m_stc_softBin_no[l_bin]->EnableWindow(FALSE);
				m_stc_softBin_no[l_bin]->ShowWindow(SW_HIDE);

				m_stc_softBin_amt_perc[l_bin]->EnableWindow(FALSE);
				m_prog_perc[l_bin]->EnableWindow(FALSE);
				m_stc_softBin_amt_perc[l_bin]->ShowWindow(SW_HIDE);
				m_prog_perc[l_bin]->ShowWindow(SW_HIDE);
			}
			else
			{
				col1=col1+30;
				m_stc_softBin_no[l_bin]->EnableWindow(TRUE);
				m_stc_softBin_no[l_bin]->SetRedraw(TRUE);
				m_stc_softBin_no[l_bin]->ShowWindow(SW_SHOW);
//				m_stc_softBin_amt_perc[l_bin]->ShowWindow(SW_SHOW);
//				m_prog_perc[l_bin]->ShowWindow(SW_SHOW);

				m_stc_softBin_amt_perc[l_bin]->EnableWindow(TRUE);
				m_stc_softBin_amt_perc[l_bin]->SetRedraw(TRUE);
				m_stc_softBin_amt_perc[l_bin]->ShowWindow(SW_SHOW);

				m_prog_perc[l_bin]->EnableWindow(TRUE);
				m_prog_perc[l_bin]->SetRedraw(TRUE);
				m_prog_perc[l_bin]->ShowWindow(SW_SHOW);

				double percVV = (double)100.0 * (double) dataBlock.m_soft_bin_count_per_bin_per_site[l_bin][l_site] / (double)totalForAllBins;
				sprintf(buffer,"%-2d: %s",l_bin,m_soft_bin_id_string[l_bin]); 
				m_stc_softBin_no[l_bin]->SetWindowText(buffer);

				m_prog_perc[l_bin]->SetPos( 10 * (int)percVV);
				sprintf(buffer,"%-4d (%3.2f%%)",
						dataBlock.m_soft_bin_count_per_bin_per_site[l_bin][l_site],percVV);
				m_stc_softBin_amt_perc[l_bin]->SetWindowText(buffer);
			}
		}
	}
	EnableWindow(TRUE);
	UpdateWindow();
}

void CNewSOFTBinInfo::resetBinInfo(void)
{
	firstTimeUpdate= true;
	// INIT SOFT BIN INFO
	for(int soft_index=0;soft_index<MAX_SBIN;soft_index++)
	{
		sprintf(m_soft_bin_id_string[soft_index],"SOFTBIN %d:",soft_index);		//  Description of soft bin
		softBinIDTextReceived[soft_index] = false;

	}
}


void CNewSOFTBinInfo::OnButtonSitesSOFTBIN()
{
	md_softBinSelectedSite=
	m_comboBox_Sites->GetCurSel() - 1;
}

