// TimingVCDDlg.h : header file
//

#pragma once
#include "afxwin.h"

/////////////////////////////////////////////////////////////////////////////

// CTimingVCDDlg dialog
class CTimingVCDDlg : public CDialog
{
// Construction
public:
	CTimingVCDDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_TIMINGVCD_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnEnChangeEditFolder();
	DECLARE_MESSAGE_MAP()

private:
	CEdit m_EDIT_Folder;
	CEdit m_EDIT_Input_files;
	CEdit m_EDIT_Output_file_name;
	CButton m_CHECK_Launch_viewer;

private:
	CString m_sLastError;

public:
	CString m_sFolder;
	CString m_sOutput_file_name;

private:
	CStringArray m_saInputFiles;
	DWORD m_delta; // full range including start holdoff and extra ticks

protected:
	virtual void OnOK();
	virtual void OnCancel();

private:
	void update_input_files_array();
	bool save_vcd_file();
	bool write_vcd_header(CStdioFile&);
	bool write_vcd_data  (CStdioFile&);
	void save_layout_file();
	bool launch_viewer();

};
