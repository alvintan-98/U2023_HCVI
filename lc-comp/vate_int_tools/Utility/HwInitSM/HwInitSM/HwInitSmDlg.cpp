// HwInitSmDlg.cpp : implementation file
//

#include "stdafx.h"
#include "HwInitSM.h"
#include "HwInitSmDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CHwInitSmDlg dialog




CHwInitSmDlg::CHwInitSmDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHwInitSmDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CHwInitSmDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_LIST1);
}

BEGIN_MESSAGE_MAP(CHwInitSmDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_REFRESH, &CHwInitSmDlg::OnRefresh)
END_MESSAGE_MAP()


// CHwInitSmDlg message handlers

BOOL CHwInitSmDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	OnRefresh();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CHwInitSmDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CHwInitSmDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

/////////////////////////////////////////////////////////////////////////////

#define MAX_NUMBER_OF_SLOTS 32

#define HW_INIT_FILE_MAPPING_NAME "ASL_HW_INIT_FILE_MAPPING"

#define HW_INIT_SLOT_NOT_INITIALIZED (0xFF)
#define HW_INIT_SLOT_NOT_USED        (0x00)

/////////////////////////////////////////////////////////////////////////////

void CHwInitSmDlg::OnRefresh()
{
	m_LIST1.ResetContent();

	/////////////////////////////////////////////////////////////////////////

	CString s;

	/////////////////////////////////////////////////////////////////////////

	HANDLE mapping = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, HW_INIT_FILE_MAPPING_NAME);
	if (mapping == NULL)
	{
		AfxMessageBox("OpenFileMapping failed.");
		return;
	}

	PBYTE status = (PBYTE)MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0,0, MAX_NUMBER_OF_SLOTS);                   

	if (status == NULL) 
	{ 
		AfxMessageBox("MapViewOfFile failed.");
		return;
	}

	/////////////////////////////////////////////////////////////////////////

	for (int i = 0; i < MAX_NUMBER_OF_SLOTS; i++)
	{
		s.Format("slot_%02d = 0x%02X", i + 1, status[i]);		
		m_LIST1.AddString(s);
	}

	/////////////////////////////////////////////////////////////////////////

	UnmapViewOfFile(status);

	CloseHandle(mapping);

}
