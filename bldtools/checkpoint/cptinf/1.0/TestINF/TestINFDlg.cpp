// TestINFDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TestINF.h"
#include "TestINFDlg.h"
#include "InputDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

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
// CTestINFDlg dialog

CTestINFDlg::CTestINFDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTestINFDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTestINFDlg)
	m_Direction = 0;
	m_XPos = 0;
	m_YPos = 0;
	m_ShowCh = 0;
	m_bPark = TRUE;
	m_Size = 2;
	m_Speed = 0;
	m_Channels = 0;
	m_bAreaScan = FALSE;
	m_bExtSync = FALSE;
	m_LaserIndex = 0;
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_bScan=FALSE;
	m_Frames=0;
	m_Timer=0;
	m_pDibheader=NULL;
	m_pSA=NULL;
	m_AreaScanRect.SetRectEmpty();
}

void CTestINFDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTestINFDlg)
	DDX_Control(pDX, IDC_SPIN1, m_LaserIndex_spin);
	DDX_Control(pDX, IDC_STATIC_LINE, m_Line);
	DDX_Control(pDX, IDC_STATIC_LSPOWER, m_LaserPower);
	DDX_Control(pDX, IDC_STATIC_FRAME, m_Frm_info);
	DDX_Control(pDX, IDC_BUTTON_SET, m_Set_btn);
	DDX_Control(pDX, IDC_CHECK_PARK, m_Park_btn);
	DDX_Control(pDX, IDC_BUTTON_ABORT, m_Abort_btn);
	DDX_Control(pDX, IDC_STATIC_SCREEN, m_Screen);
	DDX_Control(pDX, IDC_SLIDER_ZOOM, m_Zoom_ctl);
	DDX_Control(pDX, IDC_SLIDER_OFFSET, m_Offset_ctl);
	DDX_Control(pDX, IDC_SLIDER_GAIN, m_Gain_ctl);
	DDX_Control(pDX, IDC_BUTTON_START, m_Start_btn);
	DDX_Control(pDX, IDC_COMBO_CHANNELS, m_Channels_ctl);
	DDX_Control(pDX, IDC_COMBO_SPEED, m_Speed_ctl);
	DDX_Control(pDX, IDC_COMBO_SIZE, m_Size_ctl);
	DDX_Radio(pDX, IDC_RADIO_DIR, m_Direction);
	DDX_Text(pDX, IDC_EDIT_X, m_XPos);
	DDV_MinMaxInt(pDX, m_XPos, 0, 1024);
	DDX_Text(pDX, IDC_EDIT_Y, m_YPos);
	DDV_MinMaxInt(pDX, m_YPos, 0, 1024);
	DDX_Radio(pDX, IDC_RADIO_SHOW, m_ShowCh);
	DDX_Check(pDX, IDC_CHECK_PARK, m_bPark);
	DDX_CBIndex(pDX, IDC_COMBO_SIZE, m_Size);
	DDX_CBIndex(pDX, IDC_COMBO_SPEED, m_Speed);
	DDX_CBIndex(pDX, IDC_COMBO_CHANNELS, m_Channels);
	DDX_Check(pDX, IDC_CHECK_AREASCAN, m_bAreaScan);
	DDX_Control(pDX, IDC_CPTINFCTRL1, m_ScanModule);
	DDX_Check(pDX, IDC_CHECK_EXTSYNC, m_bExtSync);
	DDX_Text(pDX, IDC_EDIT_LASER, m_LaserIndex);
	DDV_MinMaxInt(pDX, m_LaserIndex, 0, 2);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CTestINFDlg, CDialog)
	//{{AFX_MSG_MAP(CTestINFDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_SET, OnButtonSet)
	ON_BN_CLICKED(IDC_CHECK_PARK, OnCheckPark)
	ON_BN_CLICKED(IDC_RADIO_SHOW, OnRadioShow)
	ON_BN_CLICKED(IDC_RADIO_DIR, OnRadioDir)
	ON_CBN_SELCHANGE(IDC_COMBO_SIZE, OnSelchangeComboSize)
	ON_CBN_SELCHANGE(IDC_COMBO_SPEED, OnSelchangeComboSpeed)
	ON_CBN_SELCHANGE(IDC_COMBO_CHANNELS, OnSelchangeComboChannels)
	ON_BN_CLICKED(IDC_BUTTON_ABORT, OnButtonAbort)
	ON_BN_CLICKED(IDC_BUTTON_START, OnButtonStart)
	ON_WM_VSCROLL()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_CHECK_AREASCAN, OnCheckAreascan)
	ON_BN_CLICKED(IDC_RADIO5, OnRadioLSM)
	ON_BN_CLICKED(IDC_RADIO1, OnRadioCamera)
	ON_BN_CLICKED(IDC_CHECK_EXTSYNC, OnCheckExtSync)
	ON_BN_CLICKED(IDC_RADIO6, OnRadioShow)
	ON_BN_CLICKED(IDC_RADIO7, OnRadioShow)
	ON_BN_CLICKED(IDC_RADIO2, OnRadioDir)
	ON_BN_CLICKED(IDC_RADIO3, OnRadioDir)
	ON_BN_CLICKED(IDC_RADIO4, OnRadioDir)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTestINFDlg message handlers

BOOL CTestINFDlg::OnInitDialog()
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

	// Max 3 laser
	m_LaserIndex_spin.SetRange(0, 2);
	
	// Get the COM port
	CInputDlg dlg;
	dlg.m_Port=1; // COM port 1
	if(dlg.DoModal()!=IDOK)
		EndDialog(1);

	// Initialize the scan module
	if(m_ScanModule.Init(short(dlg.m_Port))!=S_OK){
		AfxMessageBox("Cannot initialize the scan module control");
		EndDialog(1);
	}

	// Setup scan module
	SetScanModule();

	// Set optical zoom
	m_ScanModule.SetZoom(0);

	// Park the scanner
	m_ScanModule.Park(1);

	// Setup zoom control
	m_Zoom_ctl.SetRange(0, 15);
	m_Zoom_ctl.SetPos(0);

	// Setup gain and offset control
	m_Gain_ctl.SetRange(0, m_ScanModule.GetGainRange());
	m_Gain_ctl.SetPos(m_ScanModule.GetGainRange()/2);
	m_Offset_ctl.SetRange(0, m_ScanModule.GetOffsetRange());
	m_Offset_ctl.SetPos(m_ScanModule.GetOffsetRange()/2);

	// Setup speed list control
	UpdateSpeedList();

	// Star the timer for update the laser power
	m_TimerLaser=SetTimer(ID_TIMER_LASER, 1000, NULL);
	
	// This is a test area scan rect only good for 512 or larger image size
	// Call CheckRect to satisfy the digitizer
	m_AreaScanRect=CRect(30, 30, 384, 284);
	CheckRect(m_AreaScanRect);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CTestINFDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CTestINFDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	if (IsIconic())
	{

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
		// Draw image with selected channel
		if(m_pDibheader&&m_pSA&&m_ShowCh<m_Channels+1){
			// Stretch the DIB onto the Device Context
			::SetStretchBltMode(dc.GetSafeHdc(), COLORONCOLOR);

			CRect rect=GetScreenRect();

			int width=m_ScanModule.GetImageWidth();
			int height=m_ScanModule.GetImageHeight();

			// Get access to our safe array
			BYTE HUGEP *pvData;
			HRESULT hr=SafeArrayAccessData(m_pSA, (void HUGEP* FAR*)&pvData );

			// Draw image
			if(pvData){
				CDC memdc;
				memdc.CreateCompatibleDC(&dc);
				memdc.SetStretchBltMode(COLORONCOLOR);
				CBitmap bitmap;
				bitmap.CreateCompatibleBitmap(&dc, rect.Width(), rect.Height());
				CBitmap* poldbmp=(CBitmap*)memdc.SelectObject(&bitmap);
				::StretchDIBits(memdc.GetSafeHdc(), 0, 0, rect.Width(), rect.Height(), 0, 0, width, height,
					pvData+m_ShowCh*width*height, (PBITMAPINFO)m_pDibheader, DIB_RGB_COLORS, SRCCOPY);

				//Transfer to hdc
				dc.BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &memdc, 0, 0, SRCCOPY);
				memdc.SelectObject(poldbmp);
			}

			// Release access to our safe array
			SafeArrayUnaccessData(m_pSA);

			// Draw Area scan box if any
			if(m_bAreaScan&&!m_AreaScanRect.IsRectEmpty()){
				// Convert the RIO to screen size
				int x0=m_AreaScanRect.left*rect.Width()/width;
				int y0=m_AreaScanRect.top*rect.Height()/height;
				width=m_AreaScanRect.Width()*rect.Width()/width;
				height=m_AreaScanRect.Height()*rect.Height()/height;
				rect.right=rect.left+width;
				rect.bottom=rect.top+height;
				rect.InflateRect(0, 0, 2, 2);
				rect+=CPoint(x0, y0);
				CBrush brush(RGB(0, 255, 0));
				dc.FrameRect(rect, &brush);
			}
		}
		else
			CDialog::OnPaint();
	}
}

// Get the image display window on the dialog
CRect CTestINFDlg::GetScreenRect()
{
	CRect rect, rect1;
	GetWindowRect(rect);
	GetClientRect(rect1);
	int w=(rect.Width()-rect1.Width())/2;
	int h=rect.Height()-rect1.Height()-w;
	m_Screen.GetWindowRect(rect1);
	rect1.left-=rect.left+w;
	rect1.top-=rect.top+h;
	m_Screen.GetClientRect(rect);
	rect.left+=rect1.left;
	rect.right+=rect1.left;
	rect.top+=rect1.top;
	rect.bottom+=rect1.top;
	return rect;
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CTestINFDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

BEGIN_EVENTSINK_MAP(CTestINFDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CTestINFDlg)
	ON_EVENT(CTestINFDlg, IDC_CPTINFCTRL1, 1 /* FrameEnd */, OnFrameEnd, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

// This the event fired by the INF control
// Here is just a test to update the frame number.
void CTestINFDlg::OnFrameEnd() 
{
	m_Frames++;
	CString str;
	str.Format("%d", m_Frames);
	m_Frm_info.SetWindowText(str);
}

void CTestINFDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	//CDialog::OnOK();
}

void CTestINFDlg::OnCancel() 
{
	// Release buffers

	if(m_pDibheader)
		delete [] m_pDibheader;
	m_pDibheader=NULL;
	
	if(m_pSA)
		SafeArrayDestroy(m_pSA);
	m_pSA=NULL;

	CDialog::OnCancel();
}

// Set scanner position
void CTestINFDlg::OnButtonSet() 
{
	// Stop scan first
	if(m_bScan){
		AfxMessageBox("Stop scan first");
		return;
	}

	UpdateData();

	// Unpark the scanner
	if(m_bPark){
		m_bPark=FALSE;
		UpdateData(FALSE);
		OnCheckPark();
	}
	
	// Set the position
	m_ScanModule.SetPosition(short(m_XPos), short(m_YPos));
}

// Toggle park scanner
void CTestINFDlg::OnCheckPark() 
{
	// Stop scan first
	if(m_bScan){
		AfxMessageBox("Stop scan first");
		return;
	}
	
	UpdateData();

	// Park?
	m_ScanModule.Park(short(m_bPark?1:0));
}

// Change the channel for view
void CTestINFDlg::OnRadioShow() 
{
	UpdateData();
}

// CHange the scan direction
void CTestINFDlg::OnRadioDir() 
{
	// Always stop scan first
	OnButtonAbort();

	UpdateData();
	
	// Update the speed name list
	UpdateSpeedList();

	// Reset the scan modue
	SetScanModule();
}

// Update speed list depends on the scan direction
void CTestINFDlg::UpdateSpeedList()
{
	// Clean
	m_Speed_ctl.ResetContent();
	
	// Get the range
	int range=m_ScanModule.GetSpeedRange(0);

	// Get the offset
	// if the X, Y scanner are same, offset is 0
	int offset=m_ScanModule.GetSpeedRange(0)-m_ScanModule.GetSpeedRange(m_Direction);
	
	// Create the name list
	CString str;
	for(int i=offset; i<=range; i++){
		if(i==0)
			str="Normal";
		else
			str.Format("%dXSlow", 1<<i);
		m_Speed_ctl.AddString(str);	
	}

	// Reset current speed
	if(m_Speed>range)m_Speed=range;
	m_Speed_ctl.SetCurSel(m_Speed);
}


// Change the scan size
void CTestINFDlg::OnSelchangeComboSize() 
{
	// Stop scan
	OnButtonAbort();

	UpdateData();

	// Reset scan module
	SetScanModule();
}

// Change channels
void CTestINFDlg::OnSelchangeComboChannels() 
{
	// Stop scan
	OnButtonAbort();

	UpdateData();

	// Reset scan module
	SetScanModule();

	// Check the view channel
	CWnd* pbtn=GetDlgItem(IDC_RADIO6);
	if(pbtn)pbtn->ShowWindow(m_Channels>0?SW_SHOW:SW_HIDE);
	pbtn=GetDlgItem(IDC_RADIO7);
	if(pbtn)pbtn->ShowWindow(m_Channels>1?SW_SHOW:SW_HIDE);
	if(m_ShowCh>m_Channels){
		m_ShowCh=m_Channels;
		UpdateData(FALSE);
	}
}

// SetScanModule
// 1. Setup the INF Scan Module
// 2. Create a DIB header to display the image
// 3. Create a SafeArray to store data
void CTestINFDlg::SetScanModule()
{
	// Resset area scan 
	m_bAreaScan=FALSE;
	UpdateData(FALSE);

	// Set the scan module
	m_ScanModule.SetScan(short(m_Size), short(m_bExtSync?-1:m_Speed), short(m_Channels+1), short(m_Direction));

	// Create DIB header
	if(m_pDibheader)
		delete [] m_pDibheader;
	int width=m_ScanModule.GetImageWidth();
	int height=m_ScanModule.GetImageHeight();
	int size=sizeof(BITMAPINFOHEADER )+256*sizeof(RGBQUAD);
	m_pDibheader=new BYTE[size];
	if(m_pDibheader){
		BITMAPINFO* pBMI = (BITMAPINFO*)m_pDibheader;
		pBMI->bmiHeader.biSize = sizeof( BITMAPINFOHEADER );
		pBMI->bmiHeader.biWidth = width;
		pBMI->bmiHeader.biHeight = -height;
		pBMI->bmiHeader.biPlanes = 1;
		pBMI->bmiHeader.biBitCount = 8;
		pBMI->bmiHeader.biCompression = BI_RGB;
		pBMI->bmiHeader.biSizeImage = width*height;
		pBMI->bmiHeader.biXPelsPerMeter = 0x0ec4;
		pBMI->bmiHeader.biYPelsPerMeter = 0x0ec4;
		pBMI->bmiHeader.biClrUsed = 256;
		pBMI->bmiHeader.biClrImportant = 0;
		for(int i=0; i<256; i++){
			pBMI->bmiColors[i].rgbBlue=i;
			pBMI->bmiColors[i].rgbGreen=i;
			pBMI->bmiColors[i].rgbRed=i;
			pBMI->bmiColors[i].rgbReserved=0;
		}
	}

	// Data buffer size
	size=width*height*m_ScanModule.GetImageChannels();
	SAFEARRAYBOUND rgabound[1];
	rgabound[0].cElements=size;
	rgabound[0].lLbound=0;

	// Create a SafeArray
	if(m_pSA)SafeArrayDestroy(m_pSA);
	m_pSA=SafeArrayCreate(VT_UI1, 1, rgabound);
	if(m_pSA){
		// Get access to our safe array
		BYTE HUGEP *pvData;
		HRESULT hr=SafeArrayAccessData(m_pSA, (void HUGEP* FAR*)&pvData );

		// Clean buffer
		if(pvData){
			for(int i=0; i<size; i++)
				*pvData++=0;
		}

		// Release access to our safe array
		SafeArrayUnaccessData(m_pSA);
	}
}

// Change speed
void CTestINFDlg::OnSelchangeComboSpeed() 
{
	UpdateData();
	
	// Change speed in anytime
	m_ScanModule.ChangeSpeed(short(m_Speed));	
}

// Stop scan
void CTestINFDlg::OnButtonAbort() 
{
	if(!m_bScan)
		return;
	
	// Stop update image data
	if(m_Timer)
		KillTimer(ID_TIMER);
	m_Timer=0;
	
	// Reset
	m_bScan=FALSE;
	m_Line.SetWindowText("");
	CheckButtons();

	// Stop scan
	m_ScanModule.StopScan();

	// Park the scanner or set its position
	m_ScanModule.Park(short(m_bPark?1:0));
}

// Start scan
void CTestINFDlg::OnButtonStart() 
{
	if(m_bScan)
		return;

	// Reset
	m_bScan=TRUE;
	m_Frames=0;
	m_Frm_info.SetWindowText("");
	m_Line.SetWindowText("");
	CheckButtons();

	// Start scan
	m_ScanModule.StartScan();
	
	// Start update image timer
	m_Timer=SetTimer(ID_TIMER, 200, NULL);
}

// Reset button states depends on the scan status
void CTestINFDlg::CheckButtons()
{
	m_Abort_btn.EnableWindow(m_bScan);
	m_Start_btn.EnableWindow(!m_bScan);
	m_Set_btn.EnableWindow(!m_bScan);
	m_Park_btn.EnableWindow(!m_bScan);
}

// Change zoom, gain and offset
void CTestINFDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	switch(pScrollBar->GetDlgCtrlID()){
	case IDC_SLIDER_ZOOM: // Chaneg zoom
		m_ScanModule.SetZoom(short(m_Zoom_ctl.GetPos()));
		break;
	case IDC_SLIDER_GAIN: // Chaneg gain
		m_ScanModule.SetGain(short(m_ScanModule.GetGainRange()-m_Gain_ctl.GetPos()));
		break;
	case IDC_SLIDER_OFFSET: // Chaneg offset
		m_ScanModule.SetOffset(short(m_ScanModule.GetOffsetRange()-m_Offset_ctl.GetPos()));
		break;
	}
	
	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}

// Update image and laser power
void CTestINFDlg::OnTimer(UINT nIDEvent) 
{
	if(m_Timer&&nIDEvent==ID_TIMER)
		UpdateImage(); // Update image

	if(m_TimerLaser&&nIDEvent==ID_TIMER_LASER)
		UpdateLaserPower(); // update laser power

	CDialog::OnTimer(nIDEvent);
}

// Update image 
void CTestINFDlg::UpdateImage()
{
	if(!m_pSA)
		return;

	// Variant is used to pass the data array, pvData allows us access to the array
	VARIANT variant;
	
	// Set up our variant
	V_VT( &variant ) = VT_ARRAY | VT_UI1;
	V_ARRAY( &variant ) = m_pSA;

	// Load the image data from the control to the buffer with converted data
	m_ScanModule.GetImageData(&variant, 0);

	// Update image 
	CRect rect=GetScreenRect();
	InvalidateRect(rect, FALSE);
	UpdateWindow();

	// Indicate the current scan line
	int line=m_ScanModule.GetCurScanLine();
	if(line>=0){
		CString str;
		str.Format("%d", line);
		m_Line.SetWindowText(str);
	}
}

// Enable/disable area scan
// The m_AreaScanRect is just a arbitrary test rectangle
void CTestINFDlg::OnCheckAreascan() 
{
	// Stop scan first
	OnButtonAbort();

	UpdateData();

	// Area scan ?
	if(m_bAreaScan){ // yes
		// Check the rectangle
		CheckRect(m_AreaScanRect);

		if(m_AreaScanRect.IsRectEmpty()) // invalid
			m_ScanModule.SetScan(short(m_Size), short(m_bExtSync?-1:m_Speed), short(m_Channels+1), short(m_Direction));
		else // Set area scan 
			m_ScanModule.AreaScan(short(m_AreaScanRect.left), short(m_AreaScanRect.top), short(m_AreaScanRect.right), short(m_AreaScanRect.bottom));
	}
	else // normal
		m_ScanModule.SetScan(short(m_Size), short(m_bExtSync?-1:m_Speed), short(m_Channels+1), short(m_Direction));

	// Update image 
	CRect rect=GetScreenRect();
	InvalidateRect(rect, FALSE);
	UpdateWindow();
}

// Check the area scan rectangle
// The digitizer needs the faster scan direction has to have a size that can be divided by 4
BOOL CTestINFDlg::CheckRect(CRect& rect)
{
	if(rect.IsRectEmpty())
		return FALSE;

	// Normalize
	rect.NormalizeRect();
	
	int hsize=rect.Width()+1;
	if(m_Direction>1)
		hsize=rect.Height()+1;

	// Round off extra pixels
	hsize=(hsize/4)*4;
	
	// Smallest size is 4
	if(hsize<4){
		rect.SetRectEmpty();
		return FALSE;
	}

	// Adjust the size
	if(m_Direction<2)
		rect.right=rect.left+hsize-1;
	else
		rect.bottom=rect.top+hsize-1;

	return TRUE;
}

// Update the laser power
// The CPTINF does not know which laser is on.
// The Application need to tell CPTINF which factor to be used to convert the power reading.
// Default is:  index=0 for 1064 nm laser;	index=1 for 1340 nm laser
// In the application, additional correction factor maybe required.
//
void CTestINFDlg::UpdateLaserPower()
{
	// Get current laser index of the system.
	UpdateData();

	CString str;
	str.Format("Power: %4.1f mW", m_ScanModule.GetLaserPower(m_LaserIndex));
	m_LaserPower.SetWindowText(str);
}

//  Swicth to Camera port
void CTestINFDlg::OnRadioCamera() 
{
	BeginWaitCursor();

	// 0  for camera
	if(m_ScanModule.SetLSMCAM(0)!=S_OK)
		AfxMessageBox("Set Camera port faild.");

	EndWaitCursor();
}

//  Swicth to LSM port
void CTestINFDlg::OnRadioLSM() 
{
	BeginWaitCursor();

	// 1  for LSM
	if(m_ScanModule.SetLSMCAM(1)!=S_OK)
		AfxMessageBox("Set LSM port faild.");

	EndWaitCursor();
}

// Turn on/off external sync.
void CTestINFDlg::OnCheckExtSync() 
{
	// Stop scan
	OnButtonAbort();

	// Get new m_bExtSync
	UpdateData();

	// Must reset scan module
	m_ScanModule.SetScan(short(m_Size), short(m_bExtSync?-1:m_Speed), short(m_Channels+1), short(m_Direction));

	// Area scan ?
	if(m_bAreaScan){ // yes
		// Check the rectangle
		CheckRect(m_AreaScanRect);
		
		// Set area scan 
		m_ScanModule.AreaScan(short(m_AreaScanRect.left), short(m_AreaScanRect.top), short(m_AreaScanRect.right), short(m_AreaScanRect.bottom));
	}

	m_Speed_ctl.EnableWindow(!m_bExtSync);
}


