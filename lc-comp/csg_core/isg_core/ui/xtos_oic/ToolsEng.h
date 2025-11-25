#pragma once


// CToolsEng frame

class CToolsEng : public CMDIChildWnd
{
	private:
	using CMDIChildWnd::Create;

public:
	CToolsEng();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);

	void setManualTestBtn(bool enable) { btnManualTestCmd->EnableWindow(TRUE); }

// Implementation
protected:
	static CMenu NEAR menu;     // menu for all HELLO windows

	UINT m_nIDColor;
	COLORREF m_clrText;
	CButton *btnTest_Mode;

	CButton *btnUnloadCmd;
	CButton *btnDatalogCmd;
	CButton *btnEngineeringCmd;
	CButton *btnViewSummary;
	CButton *btnManualTestCmd;
	CButton *btnCalibrationCmd;
	CButton *btnAbortCmd;
	CButton *btnExitCmd;

	void OnModeBtnPressed();
	void OnBtnUnloadCommand();
	int lotID;
	int lotSize;
	CTime *currentTestTime;

	// message handlers

///////
	DECLARE_DYNCREATE(CToolsEng)
protected:
	virtual ~CToolsEng();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	afx_msg void OnColor();
	afx_msg void OnCustomColor();
	afx_msg void OnUpdateColor(CCmdUI* pCmdUI);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};



