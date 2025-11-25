#pragma once


// CMiscWnd

class CMiscWnd : public CMDIChildWnd
{
	private:
	using CMDIChildWnd::Create;

public:
	CMiscWnd();           // protected constructor used by dynamic creation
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

	// message handlers

///////
	DECLARE_DYNCREATE(CMiscWnd)
protected:
	virtual ~CMiscWnd();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	afx_msg void OnColor();
	afx_msg void OnCustomColor();
	afx_msg void OnUpdateColor(CCmdUI* pCmdUI);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

