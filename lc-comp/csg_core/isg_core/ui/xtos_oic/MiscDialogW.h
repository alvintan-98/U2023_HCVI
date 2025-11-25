#pragma once


// CMiscDialogW dialog

class CMiscDialogW : public CDialog
{
	DECLARE_DYNAMIC(CMiscDialogW)

public:
	CMiscDialogW(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMiscDialogW();

// Dialog Data
	enum { IDD = IDD_MISCDIALOGW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};
