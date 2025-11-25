#if !defined(AFX_DATETIMEDLG_H__7282A351_F609_4E51_947C_D87070558F0E__INCLUDED_)
#define AFX_DATETIMEDLG_H__7282A351_F609_4E51_947C_D87070558F0E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DateTimeDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DateTimeDlg dialog

class EquipCntl;

class DateTimeDlg : public CDialog
{
// Construction
public:
	DateTimeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~DateTimeDlg();

// Dialog Data
	//{{AFX_DATA(DateTimeDlg)
	enum { IDD = IDD_DATETIME_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DateTimeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    void getDateTime();
	static int requestTimeFromHost(void* pvParam, Event* pEvent = NULL);

	Thread*     m_thRequestTime;
	EquipCntl*  m_pGem;

	// Generated message map functions
	//{{AFX_MSG(DateTimeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnButtonGettime();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATETIMEDLG_H__7282A351_F609_4E51_947C_D87070558F0E__INCLUDED_)
