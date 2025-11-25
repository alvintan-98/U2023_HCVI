#pragma once


// CHandlerSelectionDialog dialog

class CHandlerSelectionDialog : public CDialog
{
	DECLARE_DYNAMIC(CHandlerSelectionDialog)

public:
	CHandlerSelectionDialog(CLoadConfigWnd* ptrProdMgrForOic,CWnd* pParent = NULL);   // standard constructor
	virtual ~CHandlerSelectionDialog();

public:
	inline bool haveValidHandler(void) const { return m_haveValidHandler; }
	inline const CString& HandlerSelection(void) const { return m_HandlerSelection; }

// Dialog Data
	enum { IDD = IDD_HANDLER_SELECT_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();

	DECLARE_MESSAGE_MAP()
private:	
	bool m_haveValidHandler;
	CString m_HandlerSelection;
	std::vector<std::string> m_prepList;
	CListBox m_handlerList;
	CLoadConfigWnd* m_ptrProdMgrForOic;
public:
	afx_msg void OnBnClickedConfig();
};
