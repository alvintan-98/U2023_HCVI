#pragma once


// CDialogPropertiesForGPIB dialog

class CDialogPropertiesForGPIB : public CDialog
{
	DECLARE_DYNAMIC(CDialogPropertiesForGPIB)

public:
	CDialogPropertiesForGPIB(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDialogPropertiesForGPIB();

// Dialog Data
	enum { IDD = IDD_DIALOGPROPERTIESFORGPIB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};
