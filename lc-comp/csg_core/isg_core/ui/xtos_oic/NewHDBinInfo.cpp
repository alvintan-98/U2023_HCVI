// NewHDBinInfo.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "DataBlock.h"
#include "NewHDBinInfo.h"

// CNewHDBinInfo

// Message Handler
BEGIN_MESSAGE_MAP(CNewHDBinInfo, CMDIChildWnd)
	//{{AFX_MSG_MAP(CNewHDBinInfo)
	ON_CBN_SELCHANGE(IDC_COMBO_SELECT_HD_SITE, OnButtonSitesSOFTBIN)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CNewHDBinInfo::menu;     // menu for all HELLO windows

// CNewHDBinInfo
// Construction
BOOL CNewHDBinInfo::Create(LPCTSTR szTitle, LONG style /* = 0 */,
	const RECT& rect /* = rectDefault */,
	CMDIFrameWnd* parent /* = NULL */)
{
	if (menu.m_hMenu == NULL)
		menu.LoadMenu(IDR_MAINFRAME);
	m_hMenuShared = menu.m_hMenu;

	// Register a custom WndClass and create a window.
	// This must be done because CNewHDBinInfo has a custom icon.

	LPCTSTR lpszTestResultsClass =
		  AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
			LoadCursor(NULL, IDC_ARROW),
			(HBRUSH) (COLOR_WINDOW+1),
			LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_oicTYPE)));

	return CMDIChildWnd::Create(lpszTestResultsClass, szTitle, style, rect, parent);
}

IMPLEMENT_DYNCREATE(CNewHDBinInfo, CMDIChildWnd)

CNewHDBinInfo::CNewHDBinInfo(){

	md_softBinSelectedSite=-1;
	firstTimeUpdate=true;
	int static1_IDD[32]={IDC_STATIC_HDBIN_NUM,
	IDC_STATIC_HDBIN_NUM2 ,
	IDC_STATIC_HDBIN_NUM3 ,
	IDC_STATIC_HDBIN_NUM4 ,
	IDC_STATIC_HDBIN_NUM5 ,
	IDC_STATIC_HDBIN_NUM6 ,
	IDC_STATIC_HDBIN_NUM7 ,
	IDC_STATIC_HDBIN_NUM8 ,
	IDC_STATIC_HDBIN_NUM9 ,
	IDC_STATIC_HDBIN_NUM10 ,
	IDC_STATIC_HDBIN_NUM11,
	IDC_STATIC_HDBIN_NUM12 ,
	IDC_STATIC_HDBIN_NUM13 ,
	IDC_STATIC_HDBIN_NUM14 ,
	IDC_STATIC_HDBIN_NUM15 ,
	IDC_STATIC_HDBIN_NUM16 ,
	IDC_STATIC_HDBIN_NUM17 ,
	IDC_STATIC_HDBIN_NUM18 ,
	IDC_STATIC_HDBIN_NUM19 ,
	IDC_STATIC_HDBIN_NUM20 ,
	IDC_STATIC_HDBIN_NUM21 ,
	IDC_STATIC_HDBIN_NUM22 ,
	IDC_STATIC_HDBIN_NUM23 ,
	IDC_STATIC_HDBIN_NUM24 ,
	IDC_STATIC_HDBIN_NUM25 ,
	IDC_STATIC_HDBIN_NUM26 ,
	IDC_STATIC_HDBIN_NUM27 ,
	IDC_STATIC_HDBIN_NUM28 ,
	IDC_STATIC_HDBIN_NUM29 ,
	IDC_STATIC_HDBIN_NUM30 ,
	IDC_STATIC_HDBIN_NUM31 ,
	IDC_STATIC_HDBIN_NUM32};
	memcpy(static_hardBinSite_no_IDD,static1_IDD,sizeof(int)*32);

	int progress_IDD[32]={IDC_PROGRESS_HDBIN_PCT,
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
	IDC_PROGRESS_HDBIN_PCT16 ,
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
	IDC_PROGRESS_HDBIN_PCT32};
	memcpy(static_progress_IDD,progress_IDD,sizeof(int)*32);

	int static2_amt_perc[32]={IDC_STATIC_AMT_PERC,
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
	IDC_STATIC_AMT_PERC16 ,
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
	IDC_STATIC_AMT_PERC32}; 
//	outputText = NULL;
//	currentTestTime = new CTime(0,0);
	memcpy(static_amt_perc,static2_amt_perc,sizeof(int)*32);
	resetBinInfo();
}

CNewHDBinInfo::~CNewHDBinInfo()
{
//	outputText = NULL;
}


// CNewHDBinInfo message handlers

// OnPaint:
// Draw a string in the center of the client area.
//

void CNewHDBinInfo::CreateWindowObjects(void)
{	char buffer[256];
	CRect row0Rect[32];
	CRect row1Rect[32];
	CRect row2Rect[32];		
	CRect rectButton1,rectButton2;
	rectButton1 = CRect(90,10,90+100,10+120);
	rectButton2 = CRect(10,10,10+100,10+120);

	sprintf(buffer,"All Sites:");

	m_comboBox_Sites = new CComboBox;
	m_comboBox_Sites->Create(
		WS_CHILD|WS_VISIBLE|CBS_DROPDOWN |SS_LEFT, 
		rectButton2,this,IDC_COMBO_SELECT_HD_SITE);
	m_comboBox_Sites->ResetContent();
	m_comboBox_Sites->AddString(buffer);
	m_comboBox_Sites->SetCurSel(0);
	for(int i =0; i<MAXIMUM_NUMBER_OF_SITES;i++)
	{	
		sprintf(buffer,"Site %d",i);
		m_comboBox_Sites->AddString(buffer);
	}

	for(int i =0; i<MAXIMUM_NUMBER_OF_SITES;i++)
	{
		int left=0;
		static int top=0;
		left =10;
		top = 30*i+40;
		/////
		sprintf(buffer,"%d:",i);
		row0Rect[i] = new CRect(left,top,left+120,top+24);
		m_stc_hdbin_no[i] = new CStatic;
		m_stc_hdbin_no[i]->Create(buffer,
			WS_CHILD|WS_VISIBLE|WS_BORDER|SS_LEFT, 
			row0Rect[i],this,static_hardBinSite_no_IDD[i]);
		/////
		left = 10+120+2;
		row1Rect[i] = new CRect(left,top,left+50,top+24);
		m_prog_perc[i] = new CProgressCtrl;
		m_prog_perc[i]->Create(
			WS_CHILD|WS_VISIBLE|PBS_SMOOTH,
			row1Rect[i],
			this,
			static_progress_IDD[i]);
			m_prog_perc[i]->SetBkColor(RGB(250, 200, i)); 
			m_prog_perc[i]->SetRange(0,1000);
			m_prog_perc[i]->SetPos(0);

		sprintf(buffer,"%d (%3.1f%%)",0,0.0);
		left = left+50+2;
		row2Rect[i] = new CRect(left,top,left+200,top+24);
		m_stc_hdbin_amt_perc[i] = new CStatic;
		m_stc_hdbin_amt_perc[i]->Create(buffer,
			WS_CHILD|WS_VISIBLE|WS_BORDER|SS_CENTER, 
			row2Rect[i],this,static_hardBinSite_no_IDD[i]);

	}
	resumeUpdateOfWindow();
}

void CNewHDBinInfo::OnPaint()
{ 
	static bool firstTime = true;
	if(firstTime == true)
	{
		firstTime = false;
		this->CreateWindowObjects();
	}
	firstTime = false;
}

void CNewHDBinInfo::updateHardBinTextInfo(long hardBin, char* hardBinIDBuffer)
{
	int lenStr=0;
	lenStr = strlen(hardBinIDBuffer);
	m_comboBox_Sites->EnableWindow(TRUE);
	if(lenStr > 0 && lenStr < ID_STRING_MAX_LEN)
		strncpy(m_hard_bin_id_string[hardBin],hardBinIDBuffer,ID_STRING_MAX_LEN);

	for(int l_bin=0;l_bin<MAXIMUM_NUMBER_OF_SITES;l_bin++)
	{
					m_stc_hdbin_no[l_bin]->ShowWindow(SW_HIDE);
					m_stc_hdbin_amt_perc[l_bin]->ShowWindow(SW_HIDE);
					m_prog_perc[l_bin]->ShowWindow(SW_HIDE);
	}
}
//long site,
//	long status, long hardBin) // char* hardBinIDBuffer)

void CNewHDBinInfo::updateHardBinInfo(DataBlockProgType dataBlock)
{   static bool firstTime = true;
	char buffer[256];
	long hardBin = dataBlock.m_hardBin;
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
	// this is done to improve GUI performance only update some many results
	// if(dataBlock.m_num_hard_bin%5 == 0 || dataBlock.m_num_hard_bin%11 == 0)
	{
		if(md_softBinSelectedSite < 0)
		{
			for(int site_index=0;site_index<MAXIMUM_NUMBER_OF_SITES;site_index++)
			{
				if(	dataBlock.m_hard_bin_total_passed_count_per_site[site_index]>0 )
				{
					m_stc_hdbin_no[site_index]->EnableWindow(TRUE);
					m_stc_hdbin_no[site_index]->ShowWindow(SW_SHOW);
					m_stc_hdbin_amt_perc[site_index]->EnableWindow(TRUE);
					m_stc_hdbin_amt_perc[site_index]->ShowWindow(SW_SHOW);
					m_prog_perc[site_index]->EnableWindow(TRUE);
					m_prog_perc[site_index]->ShowWindow(SW_SHOW);

					if (dataBlock.m_num_hard_bin == 0)
						break;
					double percVV = (double)100.0 * (double) dataBlock.m_hard_bin_total_passed_count_per_site[site_index] / (double)dataBlock.m_num_hard_bin;
					sprintf(buffer," %3d: ",site_index);
					m_stc_hdbin_no[site_index]->SetWindowText(buffer);
					sprintf(buffer,"%7d (%3.2f%%)",dataBlock.m_hard_bin_total_passed_count_per_site[site],percVV);
					m_stc_hdbin_amt_perc[site_index]->SetWindowText(buffer);
					m_prog_perc[site_index]->SetPos((int)10*(int)percVV);
				}
				else
				{
					m_stc_hdbin_no[site_index]->EnableWindow(FALSE);
					m_stc_hdbin_no[site_index]->ShowWindow(SW_HIDE);
					m_stc_hdbin_amt_perc[site_index]->EnableWindow(FALSE);
					m_stc_hdbin_amt_perc[site_index]->ShowWindow(SW_HIDE);
					m_prog_perc[site_index]->EnableWindow(FALSE);
					m_prog_perc[site_index]->ShowWindow(SW_HIDE);
				}
			}
		}
		else
		{
			int l_site = md_softBinSelectedSite;
			int totalForAllBins = 0;
			for(int l_bin=0;l_bin<MAXIMUM_NUMBER_OF_SITES;l_bin++)
			{
				totalForAllBins = totalForAllBins +
					dataBlock.m_hard_bin_count_per_bin_per_site[l_bin][l_site];
			}
			for(int l_bin=0;l_bin<MAXIMUM_NUMBER_OF_SITES;l_bin++)
			{
				if (dataBlock.m_num_hard_bin == 0)
					break;
				if( dataBlock.m_hard_bin_total_count_per_bin[l_bin]>0 )
				{
					m_stc_hdbin_no[l_bin]->EnableWindow(TRUE);
					m_stc_hdbin_no[l_bin]->ShowWindow(SW_SHOW);
					m_stc_hdbin_amt_perc[l_bin]->EnableWindow(TRUE);
					m_stc_hdbin_amt_perc[l_bin]->ShowWindow(SW_SHOW);
					m_prog_perc[l_bin]->EnableWindow(TRUE);
					m_prog_perc[l_bin]->ShowWindow(SW_SHOW);
					double percVV = (double)100.0 * (double) dataBlock.m_hard_bin_count_per_bin_per_site[l_bin][l_site] / (double)totalForAllBins;
					sprintf(buffer,"%3d: ",l_bin);
					m_stc_hdbin_no[l_bin]->SetWindowText(buffer);
					sprintf(buffer,"%7d (%3.2f%%)",dataBlock.m_hard_bin_count_per_bin_per_site[l_bin][l_site],percVV);
					m_stc_hdbin_amt_perc[l_bin]->SetWindowText(buffer);
					m_prog_perc[l_bin]->SetPos((int)10*(int)percVV);
				}
				else
				{
					m_stc_hdbin_no[l_bin]->EnableWindow(FALSE);
					m_stc_hdbin_no[l_bin]->ShowWindow(SW_HIDE);
					m_stc_hdbin_amt_perc[l_bin]->EnableWindow(FALSE);
					m_stc_hdbin_amt_perc[l_bin]->ShowWindow(SW_HIDE);
					m_prog_perc[l_bin]->EnableWindow(FALSE);
					m_prog_perc[l_bin]->ShowWindow(SW_HIDE);
				}

			}
		}
	}
	EnableWindow(TRUE);
	UpdateWindow();
}

void CNewHDBinInfo::resetBinInfo(void)
{
	// INIT HARD BIN INFO
	firstTimeUpdate= true;
	for(int hard_index=0;hard_index<MAX_HBIN;hard_index++)
	{
		sprintf(m_hard_bin_id_string[hard_index],"HARDBIN %d:",hard_index);				//  Description of hard bin
	}
}

void CNewHDBinInfo::OnButtonSitesSOFTBIN()
{
	md_softBinSelectedSite=
	m_comboBox_Sites->GetCurSel() - 1;
}
