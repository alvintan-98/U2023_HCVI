#pragma once


// CHelpInstructions dialog

class CHelpInstructions : public CDialog
{
	DECLARE_DYNAMIC(CHelpInstructions)

public:
	CHelpInstructions(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHelpInstructions();

// Dialog Data
	enum { IDD = IDD_HELP_INSTRUCTIONS };

private:
	CString m_helpInfoText;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};
