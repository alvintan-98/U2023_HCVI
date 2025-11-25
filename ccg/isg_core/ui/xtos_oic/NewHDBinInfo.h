#pragma once

#define MAX_HBIN				32
#define MAX_SBIN				250
#define MAX_BIN				    130
#define MAX_TESTIO_CHAR         5000
#define NUM_SITES				16

// CNewHDBinInfo frame

class CNewHDBinInfo : public CMDIChildWnd
{
private:
	using CMDIChildWnd::Create;
	int static_hardBinSite_no_IDD[32];
	int static_progress_IDD[32];
	int static_amt_perc[32];
	int numberOfSites;
	int md_softBinSelectedSite;
	bool firstTimeUpdate;

public:
	CNewHDBinInfo();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);
	void updateHardBinInfo(DataBlockProgType dataBlock);
	// void updateHardBinInfo( long site,	long status,  long hardBin); // ,char* hardBinIDBuffer);
	void updateHardBinTextInfo(long hardBin, char* hardBinIDBuffer);
	void resetBinInfo(void);
	int countProgSites(int testProgramSites) {numberOfSites=testProgramSites; return(numberOfSites);}
	void resumeUpdateOfWindow(void) { this->EnableWindow(TRUE);}
	void lf_EnableWindow(void)	{	EnableWindow(TRUE);SetRedraw(TRUE);}
	void lf_ShowWindow(void)	{	EnableWindow(TRUE); ShowWindow(SW_SHOW); SetRedraw(TRUE);UpdateWindow();}
	void lf_HideWindow(void)	{	ShowWindow(SW_HIDE);}
	void lf_UpdateWindow(void)	{	UpdateWindow(); }
	void pauseUpdateOfWindow(void)  { SetRedraw(FALSE); }

private:
		CStatic* m_stc_hdbin_no[32];
		CStatic* m_stc_hdbin_amt_perc[32];
		CProgressCtrl* m_prog_perc[32];
		CComboBox *m_comboBox_Sites;
	void CreateWindowObjects(void);

	//  Variables for
	// HARD BINNING
	enum{ID_STRING_MAX_LEN = 64};
	enum{MAXIMUM_NUMBER_OF_SITES=16};
	char m_hard_bin_id_string[MAX_HBIN][ID_STRING_MAX_LEN];				//  Description of hard bin
/*	long m_hard_bin_count_per_bin_per_site[MAX_HBIN][NUM_SITES];	//  Total number per hard bin per site
	long m_hard_bin_total_count_per_bin[MAX_HBIN];			//  Total number per hard bin per
	long m_hard_bin_total_passed_count_per_site[NUM_SITES];			//  Total number per hard bin per
	long m_num_hard_bin; */

protected:
	DECLARE_DYNCREATE(CNewHDBinInfo)
	static CMenu NEAR menu;     // menu for all HELLO windows
	virtual ~CNewHDBinInfo();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	void OnSitesBtnPressed();
	void OnButtonSitesSOFTBIN(void);

protected:
	DECLARE_MESSAGE_MAP()
};


