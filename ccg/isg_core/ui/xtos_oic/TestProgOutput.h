#pragma once


// CTestProgOutput frame

class CTestProgOutput : public CMDIChildWnd
{
	private:
	using CMDIChildWnd::Create;

public:
	void setProgOutputNextLine(std::string str1);
	CTestProgOutput();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);

// Implementation
		enum { IDD = IDD_PROG_OUTPUT_DLG };
protected:
	static CMenu NEAR menu;     // menu for all HELLO windows

	UINT m_nIDColor;
	COLORREF m_clrText;
	CEdit *outputText;
	char bigBuffer[40][256];

	void OnModeBtnPressed();
	int lotID;
	int lotSize;
	CTime *currentTestTime;

	// message handlers

///////
	DECLARE_DYNCREATE(CTestProgOutput)
protected:
	virtual ~CTestProgOutput();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	afx_msg void OnColor();
	afx_msg void OnCustomColor();
	afx_msg void OnUpdateColor(CCmdUI* pCmdUI);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};


