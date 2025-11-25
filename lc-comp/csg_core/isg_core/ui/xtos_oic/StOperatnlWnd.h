#pragma once


// CStOperatnlWnd frame

class CStOperatnlWnd : public CMDIChildWnd
{
	private:
	using CMDIChildWnd::Create;

public:
	CStOperatnlWnd();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);

	void setLoadedProgName(std::string buffer);
	void setProgModeStdStr(std::string buffer);
	void setLoadedProgLotID(std::string buffer);

	CStatic *totalPassedText;
	CStatic *totalPassPercText;
	CStatic *totalTested_Text;
	CStatic *currentTestTimeBtn;
	CStatic *avgTestTime_Text;
	CStatic *lotSizeBtn;
	CStatic *activeSitesText;

private:
// Implementation
protected:
	static CMenu NEAR menu;     // menu for all HELLO windows

	UINT m_nIDColor;
	COLORREF m_clrText;
	CButton *btnTest_Mode;

	void OnModeBtnPressed();
	int lotID;
	int lotSize;

	CStatic *modeStateText;
	CStatic *lotID_Text;
	CStatic *loadedText;
	// CButton *loadedSt_Btn;
	CStatic *lotSizeText;

	CStatic *avgTestTimeText;

	CButton *currentTest;
	// message handlers

///////
	DECLARE_DYNCREATE(CStOperatnlWnd)
protected:
	virtual ~CStOperatnlWnd();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	afx_msg void OnColor();
	afx_msg void OnCustomColor();
	afx_msg void OnUpdateColor(CCmdUI* pCmdUI);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};
