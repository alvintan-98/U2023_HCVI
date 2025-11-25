#pragma once


// CNewSOFTBinInfo frame

class CNewSOFTBinInfo : public CMDIChildWnd
{
private:
	using CMDIChildWnd::Create;
	int static_softBinSite_no_IDD[32];
	int static_softBinProgress_IDD[32];
	int static_softBinAmt_Perc[32];
	int numberOfSites;
	int md_softBinSelectedSite;
	short md_displayMode;
	bool softBinIDTextReceived[MAX_SBIN]; //NUM_SITES
	bool firstTimeUpdate;
public:
	CNewSOFTBinInfo();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);
	void updateSoftBinInfo(DataBlockProgType dataBlock);

	void updateSoftBinTextInfo(long softBin, char* softBinIDBuffer);

	void resetBinInfo(void);
	void lf_EnableWindow(void)	{	EnableWindow(TRUE);SetRedraw(TRUE);}
	void lf_HideWindow(void)	{	ShowWindow(SW_HIDE);}
	void lf_ShowWindow(void)	{	EnableWindow(TRUE); ShowWindow(SW_SHOW); SetRedraw(TRUE);UpdateWindow();}
	void lf_UpdateWindow(void)	{	this->UpdateWindow(); }
	void pauseUpdateOfWindow(void)  { this->SetRedraw(FALSE); }

	int countProgSites(int testProgramSites) {numberOfSites=testProgramSites; return(numberOfSites);}
	void OnButtonSitesSOFTBIN(void);

private:
		CStatic* m_stc_softBin_no[32];
		CStatic* m_stc_softBin_amt_perc[32];
		CProgressCtrl* m_prog_perc[32];
		CComboBox *m_comboBox_Sites;
	void CreateWindowObjects(void);

		//  Variables for
		// SOFT BINNING
	enum{ID_STRING_MAX_LEN = 64};
//	int m_num_soft_bin;										//  Total number of soft bins
//	long m_soft_bin_count_per_bin_per_site[MAX_SBIN][NUM_SITES];	//  Total number per soft bin per site
//	long m_soft_bin_total_count_per_bin[MAX_SBIN];			//  Total number per soft bin
//	long m_soft_bin_total_passed_count_per_site[NUM_SITES];			//  Total number per soft bin
	char m_soft_bin_id_string[MAX_SBIN][ID_STRING_MAX_LEN];				//  Description of soft bin
//	long m_soft_bin[MAX_SBIN];								//  Total number of devices per soft bin

protected:
	DECLARE_DYNCREATE(CNewSOFTBinInfo)
	static CMenu NEAR menu;     // menu for all HELLO windows
	virtual ~CNewSOFTBinInfo();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	void OnSitesBtnPressed();

protected:
	DECLARE_MESSAGE_MAP()
};

