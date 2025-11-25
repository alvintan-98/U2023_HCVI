#pragma once

// CTestResults frame

class CTestResults : public CMDIChildWnd
{
	private:
	int numberOfSites;
	int passedDevAmount[16];
	int failedDevAmount[16];
	int totalOfDevices[16];
	using CMDIChildWnd::Create;

public:
	CTestResults();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);

// Implementation
protected:
	static CMenu NEAR menu;     // menu for all HELLO windows

	UINT m_nIDColor;
	COLORREF m_clrText;
	CButton *btnTest_Mode;

	void OnModeBtnPressed();
	int lotID;
	int lotSize;
	CTime *currentTestTime;
	CStatic *siteLabelText[16];
	CStatic *siteCummPassedText[16];
	CStatic *siteCummFailedText[16];
	CProgressCtrl *siteProgCtrl[16];
	CRect *siteTextProgRectValues[16];
	CRect *siteCtrlProgRectValues[16];
	CRect *siteCummProgPassedRectValues[16];
	CRect *siteCummProgFailedRectValues[16];
	int siteTextProgCtrl_IDD[16];
	int siteProgCtrl_IDD[16];
	int	siteProgPassedText_IDD[16];
	int	siteProgFailedText_IDD[16];



	// message handlers

///////
	DECLARE_DYNCREATE(CTestResults)
protected:
	virtual ~CTestResults();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	afx_msg void OnColor();
	afx_msg void OnCustomColor();
	afx_msg void OnUpdateColor(CCmdUI* pCmdUI);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:

	// // to set of number of sites to display correctly the amount of sites in the tester
	void updateSiteInfoResults(long site,long passedAmt1, long failedAmt1);

	// to refresh window after a value update
	void updateRefreshWindow(void);
	
	// reset the internal INfo and visible data of the previous program if any
	void resetSiteInfoResults(void);

};

