// dyLoadExeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "dyLoadExe.h"
#include "dyLoadExeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// START OF CHANGES TO WIZARD CREATED CODE /////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

#define __THE_DLL_MASTER__
#include "../common/shared_include.h" // both projects will use this file.

// Declare the handle for the dll

HINSTANCE theDLL = NULL;

CString buttonText = "Press Me";
CString windowHeader = "Plugin Example";

// Make the default functions first.

char *def_call_str(char *str);
int def_call_count(void);
char *def_load_my_dll(char *str);



// Now lets use the typedefs from the shared_include to setup the base function
// pointers.

CHAR_PARAM_FUNC p_call_str = def_call_str;
NO_PARAM_FUNC p_call_count = def_call_count;

NO_PARAM_FUNC p_register_func = NULL;

CHAR_PARAM_FUNC load_my_dll = def_load_my_dll;

// Will write the default functions here just to keep them away from the dialog code.
//
// NOTE : These will NOT get directly called anywhere in the code, they will
//        always be referenced via the p_<> functions.

char *def_call_str(char *str)
{

	return "Going Down";
}

int def_call_count(void)
{
	static int cnt = 0;
	cnt--; // Let this one count down, and the other one count up.
	return cnt;
}

char *def_load_my_dll(char *str)
{
	HINSTANCE loadedDLL = NULL;

	if ((loadedDLL = LoadLibrary(str)) != NULL) {

		NO_PARAM_FUNC npf = (NO_PARAM_FUNC) GetProcAddress(loadedDLL, "my_local_dll_init_func");

		if (npf) npf(); // Call it.

		// Now release it, we are done with this experiment.

		FreeLibrary(loadedDLL);
	}

	return "";
}

// One of the functions will be looked up via get proc address, the other is to be registered
// in the local init. Here is how the register works using the common header function
// "a_simple_register_func" for the call string.

bool a_simple_register_func(CHAR_PARAM_FUNC func)
{
	if (func == NULL) return false;

	p_call_str = func;

	return true;
}

///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// END OF CHANGES TO WIZARD CREATED CODE ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDyLoadExeDlg dialog

CDyLoadExeDlg::CDyLoadExeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDyLoadExeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDyLoadExeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDyLoadExeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDyLoadExeDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDyLoadExeDlg, CDialog)
	//{{AFX_MSG_MAP(CDyLoadExeDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	ON_BN_CLICKED(IDC_LOAD_DLL, OnLoadDll)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDyLoadExeDlg message handlers

BOOL CDyLoadExeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here

	
///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// START OF CHANGES TO WIZARD CREATED CODE /////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

// If a file called exeLdll.dll exists, then load it
// Otherwise use local function.
// Use a pass parameter just to show how the header declare works.

	if ((theDLL = LoadLibrary(_T("./exeLdll.dll"))) != NULL) { // This can be a fully qualified path/filename aswell
		// We found a plugin dll, Give a hint in the window header bar
		windowHeader += _T(" : With plugin exe2dll.dll");

		// lets try to load the init function.
		if ((p_register_func = (NO_PARAM_FUNC) GetProcAddress(theDLL, "local_init_func")) != NULL) {
			// Have a register function, lets run it.
			// Note: There is no exception handling here, I really SHOULD have some.
			// This needs to be added to the example in the near future.

			p_register_func();
		}
		NO_PARAM_FUNC npf = (NO_PARAM_FUNC) GetProcAddress(theDLL, "local_count_func");

		if (npf) p_call_count = npf; // Set counter to dll func instead of internal function.

		CHAR_PARAM_FUNC cpf = (CHAR_PARAM_FUNC) GetProcAddress(theDLL, "local_load_dll_func");

		if (cpf) load_my_dll = cpf;
	} // Plugins are now registered if they exist.
	else {
		windowHeader += _T(" : Standalone, no extensions");
	}


// Update the window header.
	SetWindowText(windowHeader);

// Lets init the button text aswell.

	GetDlgItem(IDC_BUTTON1)->SetWindowText(buttonText);


///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// END OF CHANGES TO WIZARD CREATED CODE ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////


	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CDyLoadExeDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDyLoadExeDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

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

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CDyLoadExeDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CDyLoadExeDlg::OnButton1() 
{
	// TODO: Add your control notification handler code here
	
///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// START OF CHANGES TO WIZARD CREATED CODE /////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

	char buf[1024]; // for char callback function.

	strcpy(buf, "do what you want with this pass parameter");

	// Build up a new button text based on the callback functions.
	
	buttonText.Format("%s : %d", p_call_str(buf), p_call_count());

	GetDlgItem(IDC_BUTTON1)->SetWindowText(buttonText);

	// Only redraw the button, as this is the only thing we changed.
	GetDlgItem(IDC_BUTTON1)->RedrawWindow(); 
	                                         
///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// END OF CHANGES TO WIZARD CREATED CODE ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
}

void CDyLoadExeDlg::OnLoadDll() 
{
	// TODO: Add your control notification handler code here
	static char BASED_CODE szFilter[] = "Dynamic Loadable Libraries (*.dll)|*.dll||";

	CFileDialog cfile(TRUE, "*.dll", NULL, NULL, szFilter);

	// DONT use this type casting if using UNICODE!!!!!
	if (cfile.DoModal() != IDCANCEL) load_my_dll((char *)((LPCTSTR)cfile.GetPathName()));

	return;
}
