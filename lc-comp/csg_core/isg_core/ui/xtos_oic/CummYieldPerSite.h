#pragma once


// CCummYieldPerSite frame

class CCummYieldPerSite : public CMDIChildWnd
{
	private:
	using CMDIChildWnd::Create;
	bool initCompleted;

public:
	CCummYieldPerSite();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);

// Implementation
protected:
	static CMenu NEAR menu;     // menu for all HELLO windows

	UINT m_nIDColor;
	COLORREF m_clrText;
	CButton *btnTest_Mode;
	CStatic *siteNumberText[16];
	CStatic *siteSoftBinPerc[16];
	CStatic *siteHardBinPerc[16];
	CProgressCtrl *siteProgressPerc[16];

	void OnModeBtnPressed();
	int lotID;
	int lotSize;
	CTime *currentTestTime;

	// message handlers

///////
	DECLARE_DYNCREATE(CCummYieldPerSite)
protected:
	virtual ~CCummYieldPerSite();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	afx_msg void OnColor();
	afx_msg void OnCustomColor();
	afx_msg void OnUpdateColor(CCmdUI* pCmdUI);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

