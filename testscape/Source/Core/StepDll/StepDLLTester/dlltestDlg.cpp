// dlltestDlg.cpp : implementation file
//

#include "stdafx.h"
#include "dlltest.h"
#include "dlltestDlg.h"

#include "stepdll.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <Mmsystem.h>

// Globals

ULONG	addresses[6] = {0l,0l,0l,0l,0l,0l};
BOOL FLAG;
DWORD WINAPI ThreadProc(LPVOID lpParameter);   // thread data
HANDLE hThread;
int sleep_time = 500;

#define TARGET_RESOLUTION 1         // 1-millisecond target resolution

void CDlltestDlg::gray()
{
	c_static_pic.SetBitmap(b_gray);
}

void CDlltestDlg::green()
{
	m_c_status.UpdateWindow();
	c_static_pic.SetBitmap(b_green);
	Sleep(sleep_time);
	gray();
}
void CDlltestDlg::red()
{
	m_c_status.UpdateWindow();
	c_static_pic.SetBitmap(b_red);
	Sleep(sleep_time);
	gray();
}

void CDlltestDlg::fail(char * str)
{
	m_c_status.SetWindowText(str);
	m_c_list.AddString(str);
	m_c_list.UpdateWindow();
	red();
}


/////////////////////////////////////////////////////////////////////////////
// CDlltestDlg dialog

CDlltestDlg::CDlltestDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDlltestDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlltestDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDlltestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlltestDlg)
	DDX_Control(pDX, IDC_LIST, m_c_list);
	DDX_Control(pDX, IDC_STATIC_PIC, c_static_pic);
	DDX_Control(pDX, IDC_STATUS, m_c_status);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDlltestDlg, CDialog)
	//{{AFX_MSG_MAP(CDlltestDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_LED_TEST, OnLedTest)
	ON_BN_CLICKED(IDC_MODULE_ID, OnModuleId)
	ON_BN_CLICKED(IDC_SB_RESET, OnSbReset)
	ON_BN_CLICKED(IDC_SS_PTR_WRITE, OnSsPtrWrite)
	ON_BN_CLICKED(IDC_SS_PTR_READ, OnSsPtrRead)
	ON_BN_CLICKED(IDC_SS_DATA_WRITE, OnSsDataWrite)
	ON_BN_CLICKED(IDC_SS_DATA_READ, OnSsDataRead)
	ON_BN_CLICKED(IDC_SS_CMD_WRITE, OnSsCmdWrite)
	ON_BN_CLICKED(IDC_SS_STATUS_READ, OnSsStatusRead)
	ON_BN_CLICKED(IDC_SS_START, OnSsStart)
	ON_BN_CLICKED(IDC_SS_ABORT, OnSsAbort)
	ON_BN_CLICKED(IDC_ST_WRITE, OnStWrite)
	ON_BN_CLICKED(IDC_ST_SET, OnStSet)
	ON_BN_CLICKED(IDC_ST_RESET, OnStReset)
	ON_BN_CLICKED(IDC_ST_READ, OnStRead)
	ON_BN_CLICKED(IDC_R_0_READ, OnR0Read)
	ON_BN_CLICKED(IDC_R_0_WRITE, OnR0Write)
	ON_BN_CLICKED(IDC_R_1_READ16, OnR1Read16)
	ON_BN_CLICKED(IDC_R_1_WRITE16, OnR1Write16)
	ON_BN_CLICKED(IDC_R_1_WRITE32, OnR1Write32)
	ON_BN_CLICKED(IDC_PH_REG_WRITE, OnPhRegWrite)
	ON_BN_CLICKED(IDC_PH_INP_READ_REG, OnPhInpReadReg)
	ON_BN_CLICKED(IDC_PH_INTER_READ_REG, OnPhInterReadReg)
	ON_BN_CLICKED(IDC_SET_TIMEOUT, OnSetTimeout)
	ON_BN_CLICKED(IDC_GET_BADDR, OnGetBaddr)
	ON_BN_CLICKED(IDC_INIT_BADDR, OnInitBaddr)
	ON_BN_CLICKED(IDC_boxRead, OnboxRead)
	ON_BN_CLICKED(IDC_boxRead_block, OnboxReadblock)
	ON_BN_CLICKED(IDC_boxWrite, OnboxWrite)
	ON_BN_CLICKED(IDC_flashReset, OnflashReset)
	ON_BN_CLICKED(IDC_Flash_Page_Read, OnFlashPageRead)
	ON_BN_CLICKED(IDC_Flash_Page_Write, OnFlashPageWrite)
	ON_BN_CLICKED(IDC_flashIDRead, OnflashIDRead)
	ON_BN_CLICKED(IDC_EEPromRead, OnEEPromRead)
	ON_BN_CLICKED(IDC_EEPromWrite, OnEEPromWrite)
	ON_BN_CLICKED(IDC_StiWait, OnStiWait)
	ON_BN_CLICKED(IDC_boxWrite_block, OnboxWriteblock)
	ON_BN_CLICKED(IDC_A, OnA)
	ON_BN_CLICKED(IDC_B, OnB)
	ON_BN_CLICKED(IDC_C, OnC)
	ON_BN_CLICKED(IDC_D, OnD)
	ON_BN_CLICKED(IDC_ALL, OnAll)
	ON_BN_CLICKED(IDC_Timer, OnTimer)
	ON_COMMAND(ID_LOG_VIEW, OnLogView)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlltestDlg message handlers

BOOL CDlltestDlg::OnInitDialog()
{
ULONG	board  = 0;
ULONG	status = 0;
unsigned long addresses[6] = {0,0,0,0,0,0};
PULONG write_addr0 = NULL;
ULONG datawrite = 0;

    CDialog::OnInitDialog();

	HINSTANCE hInst = AfxGetResourceHandle();
	b_gray = ::LoadBitmap(hInst, MAKEINTRESOURCE(IDB_BITMAP_GRAY));
	b_green = ::LoadBitmap(hInst, MAKEINTRESOURCE(IDB_BITMAP_GREEN));
	b_red = ::LoadBitmap(hInst, MAKEINTRESOURCE(IDB_BITMAP_RED));


	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	status = GET_BADDR(board,addresses);
    m_c_status.SetWindowText("                    ");
    datawrite = 0x01;
    REG_0_WRITE(0,0x21C,1,&datawrite);
    write_addr0 = (PULONG) (addresses[0] + 0x0000021C);
    *write_addr0 = 0x00000002;
    status = STEP_BUS_RESET(0);
    write_addr0 = (PULONG) (addresses[0] + 0x00000000);
    *write_addr0 = 0x00000007;
    *write_addr0 = 0x00000000;
    datawrite = 0x03;
    REG_0_WRITE(0,0x21C,1,&datawrite);
    if (!status) {
        fail("RESET FAILED");
		return FALSE;
    }

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDlltestDlg::OnPaint() 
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
HCURSOR CDlltestDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CDlltestDlg::OnLedTest() 
{
ULONG status = 0;
static short box    = 0x000F;
static short module = 0x000F;
short data   = 0;
unsigned long addr = 0;

        m_c_status.SetWindowText("BOX ID TEST");
        status = boxWrite(box,module,addr, data);
        if (!status) {
            m_c_status.SetWindowText("boxWrite FAILED");
			m_c_list.AddString("boxWrite FAILED");
            return;
        }
        box++;
        if (box == 16) {
            box = 0;
            m_c_status.SetWindowText("BOX ID DONE");
            return;
        }
}

void CDlltestDlg::OnModuleId() 
{
ULONG status = 0;
static short box    = 0;
static short module = 0;
unsigned short data   = 0;
unsigned long addr = 0;

        m_c_status.SetWindowText("                    ");
        status = STEP_BUS_RESET(0);
//        box = 15;
//        module = 0;
//        addr = 512;
//        data = 0;
//        status = boxRead(box,module,addr, &data);
//        if (!status) {
//            m_c_status.SetWindowText("RESET FAILED");red();
//            return;
//        }
        m_c_status.SetWindowText("MODULE ID TEST");
        status = boxWrite(box,module,addr, data);
        if (!status) {
            fail("boxWrite FAILED");
            return;
        }
        module++;
        if (module == 16) {
            module = 0;
            m_c_status.SetWindowText("MODULE ID DONE");green();
            return;
        }
}

void CDlltestDlg::OnOK() 
{
 	CDialog::OnOK();
}

void CDlltestDlg::OnTimer() 
{
//unsigned long mask;
ULONG datawrite;
ULONG status = 3;
short timerID;
HANDLE ghEvent;

    status = StiWait(750000);
    //x = atol(m_s_box_id);
//  status = STEP_BUS_RESET(0);
    if (!(ghEvent=CreateEvent(NULL,FALSE,FALSE,NULL)))
	{
		MessageBox("error"/*GetLastError()*/);
		return;
	}

    FLAG=TRUE;
    UINT res=SETUP_CALLBACK(0/*board*/, (ULONG)ghEvent);

    datawrite=0x00000100;
    status = REG_0_WRITE(0,0x210,1,&datawrite);    // TRIGGER Output Set
    datawrite = 0xa2c2;//x;                 // Set for 1 Sec (MAX)
    timerID = 1;
    //status = STEP_TMR_WRITE(x,timerID); // Timer 1
    datawrite = 0x00000100;                             // 0x00000100 - Timer1, 0x00010000 - PIO_INTA
    status = STEP_INT_ENA(datawrite);
    WaitForSingleObject(ghEvent,INFINITE);
    datawrite=0x00000100;
    status = REG_0_WRITE(0,0x214,1,&datawrite);    // TRIGGER Output RESET
    FLAG=FALSE;
	m_c_status.SetWindowText("SETUP_CALLBACK DONE");//if we not hung up - that means that done :P
//  hThread=CreateThread(NULL,0,(LPTHREAD_START_ROUTINE)ThreadProc,(LPVOID)ghEvent,0,&dwThreadID);
}

DWORD WINAPI ThreadProc( LPVOID lpParameter)    // thread data
{
 ULONG int_status;
 ULONG status;
 ULONG board = 0;
 ULONG toDeviceBuffer = 0;
 ULONG toBufferSize = sizeof ULONG;
 ULONG fromDeviceBuffer = 0;
 ULONG fromBufferSize = sizeof ULONG;

    WaitForSingleObject((HANDLE)lpParameter,INFINITE);
    status = STEP_INT_STATUS(&int_status);
    FLAG=TRUE;
    return 0;
}


void CDlltestDlg::OnSbReset() 
{
	if (STEP_BUS_RESET(0)) {
            m_c_status.SetWindowText("STEP_BUS_RESET DONE");green();
            return;
	}else{
		    fail("STEP_BUS_RESET FAILED");
            return;
	}
}

void CDlltestDlg::OnSsPtrWrite() 
{
	if (STEP_SEQ_PTR_WRITE(0x01000)) {
            m_c_status.SetWindowText("STEP_SEQ_PTR_WRITE DONE");green();
            return;
	}else{
		    fail("STEP_SEQ_PTR_WRITE FAILED");
            return;
	}
}

void CDlltestDlg::OnSsPtrRead() 
{
	unsigned long offset = 0l;

	if (STEP_SEQ_PTR_READ(&offset)) {
            m_c_status.SetWindowText("STEP_SEQ_PTR_READ DONE");green();
            return;
	}else{
		    fail("STEP_SEQ_PTR_READ FAILED");
            return;
	}
}

void CDlltestDlg::OnSsDataWrite() 
{
	if (STEP_SEQ_DATA_WRITE(0x01000,0x1)) {
            m_c_status.SetWindowText("STEP_SEQ_DATA_WRITE DONE");green();
            return;
	}else{
		    fail("STEP_SEQ_DATA_WRITE FAILED");
            return;
	}
}

void CDlltestDlg::OnSsDataRead() 
{
	unsigned long data = 01;
	static unsigned long cnt;
	if (STEP_SEQ_DATA_READ(&data,cnt)) {
		    m_c_status.SetWindowText("STEP_SEQ_DATA_READ DONE");green();
			return;
	}else{
		    fail("STEP_SEQ_DATA_READ FAILED");
		    return;
	}
}

void CDlltestDlg::OnSsCmdWrite() 
{
	if (STEP_SEQ_CMD_WRITE(0)) {
            m_c_status.SetWindowText("STEP_SEQ_CMD_WRITE DONE");green();
            return;
	}else{
		    fail("STEP_SEQ_CMD_WRITE FAILED");
            return;
	}
}

void CDlltestDlg::OnSsStatusRead() 
{
	unsigned long status = 01;
	if (STEP_SEQ_STATUS_READ(&status)) {
            m_c_status.SetWindowText("STEP_SEQ_STATUS_READ DONE");green();
            return;
	}else{
		    fail("STEP_SEQ_STATUS_READ FAILED");
            return;
	}
}

void CDlltestDlg::OnSsStart() 
{
	if (STEP_SEQ_START(0x01)) {
            m_c_status.SetWindowText("STEP_SEQ_START DONE");green();
            return;
	}else{
		    fail("STEP_SEQ_START FAILED");
            return;
	}
}

void CDlltestDlg::OnSsAbort() 
{
	if (STEP_SEQ_ABORT()) {
            m_c_status.SetWindowText("STEP_SEQ_ABORT DONE");green();
            return;
	}else{
		    fail("STEP_SEQ_ABORT FAILED");
            return;
	}
}

void CDlltestDlg::OnStWrite() 
{
	if (STEP_TMR_WRITE(0x0110,1)) {
            m_c_status.SetWindowText("STEP_TMR_WRITE DONE");green();
            return;
	}else{
		    fail("STEP_TMR_WRITE FAILED");
            return;
	}
}

void CDlltestDlg::OnStSet() 
{
	if (STEP_TRIG_SET(0x01)) {
            m_c_status.SetWindowText("STEP_TRIG_SET DONE");green();
            return;
	}else{
		    fail("STEP_TRIG_SET FAILED");
            return;
	}
}

void CDlltestDlg::OnStReset() 
{
	if (STEP_TRIG_RESET(0x01)) {
            m_c_status.SetWindowText("STEP_TRIG_RESET DONE");green();
            return;
	}else{
		    fail("STEP_TRIG_RESET FAILED");
            return;
	}
}

void CDlltestDlg::OnStRead() 
{
	unsigned long trigger = 01;
	if (STEP_TRIG_READ(&trigger)) {
            m_c_status.SetWindowText("STEP_TRIG_READ DONE");green();
            return;
	}else{
		    fail("STEP_TRIG_READ FAILED");
            return;
	}
}

void CDlltestDlg::OnR0Read() 
{
	ULONG board =01, offset=01, count=01;
	ULONG readdata = 01;
	if (REG_0_READ(board,offset,count,&readdata)) {
            m_c_status.SetWindowText("REG_0_READ DONE");green();
            return;
	}else{
		    fail("REG_0_READ FAILED");
            return;
	}
}

void CDlltestDlg::OnR0Write() 
{
	ULONG writedata = 0x4;
	if (REG_0_WRITE(0x1,0x2,0x3,&writedata)) {
            m_c_status.SetWindowText("REG_0_WRITE DONE");green();
            return;
	}else{
		    fail("REG_0_WRITE FAILED");
            return;
	}
}

void CDlltestDlg::OnR1Read16() 
{
	static ULONG board, offset, count;
	unsigned short dataread = 01;
	if (REG_1_READ16(board,offset,count,&dataread)) {
            m_c_status.SetWindowText("REG_1_READ16 DONE");green();
            return;
	}else{
		    fail("REG_1_READ16 FAILED");
            return;
	}
}

void CDlltestDlg::OnR1Write16() 
{
	unsigned short writedata = 0x4;
	if (REG_1_WRITE16(0x1,0x2,0x3,&writedata)) {
            m_c_status.SetWindowText("REG_1_WRITE16 DONE");green();
            return;
	}else{
		    fail("REG_1_WRITE16 FAILED");
            return;
	}
}

void CDlltestDlg::OnR1Write32() 
{
	ULONG writedata = 0x4;
	if (REG_1_WRITE32(0x1,0x2,0x3,&writedata)) {
            m_c_status.SetWindowText("REG_1_WRITE32 DONE");green();
            return;
	}else{
		    fail("REG_0_WRITE FAILED");
            return;
	}
}

void CDlltestDlg::OnPhRegWrite() 
{
	ULONG datawrite = 01;
	short regID =5;
	if (PH_REG_WRITE(&datawrite, regID)) {
            m_c_status.SetWindowText("PH_REG_WRITE DONE");green();
            return;
	}else{
		    fail("PH_REG_WRITE FAILED");
            return;
	}
}

void CDlltestDlg::OnPhInpReadReg() 
{
	ULONG dataread = 01;
	short regID =0;
	if (PH_INP_READ_REG(&dataread, regID)) {
            m_c_status.SetWindowText("PH_INP_READ_REG DONE");green();
            return;
	}else{
		    fail("PH_INP_READ_REG FAILED");
            return;
	}
}

void CDlltestDlg::OnPhInterReadReg() 
{
	ULONG dataread = 01;
	if (PH_INTERRUPT_READ_REG(&dataread)) {
            m_c_status.SetWindowText("PH_INTERRUPT_READ_REG DONE");green();
            return;
	}else{
		    fail("PH_INTERRUPT_READ_REG FAILED");
            return;
	}
}


void CDlltestDlg::OnSetTimeout() 
{
	if (SET_TIMEOUT(0,0x100)) {
            m_c_status.SetWindowText("SET_TIMEOUT DONE");green();
            return;
	}else{
		    fail("SET_TIMEOUT FAILED");
            return;
	}
}

void CDlltestDlg::OnGetBaddr() 
{
	ULONG	board  = 0;
	unsigned long addresses[6] = {0,0,0,0,0,0};
	if (GET_BADDR(board,addresses)) {
		if ((addresses[0]!=0x0)&&(addresses[1]!=0x0)&&(addresses[2]==0x0)&&(addresses[3]==0x0)&&(addresses[4]==0x0)&&(addresses[5]==0x0)){
			
            m_c_status.SetWindowText("GET_BADDR DONE");green();
            return;
		}else{
		    m_c_status.SetWindowText("GET_BADDR FAILED:bad adresses");
            return;

		}
	}else{
		    fail("GET_BADDR FAILED");
            return;
	}
}

void CDlltestDlg::OnInitBaddr() 
{
	if (INIT_BADDR(0)){
            m_c_status.SetWindowText("INIT_BADDR DONE");green();
            return;
	}else{
		    fail("INIT_BADDR FAILED");
            return;
	}
}

void CDlltestDlg::OnboxRead() 
{
	short box=01;
	short module=01;
	unsigned long addr=00;
	unsigned short dataread=01;
	if (boxRead(box,module,addr,&dataread)) {
            m_c_status.SetWindowText("boxRead DONE");green();
            return;
	}else{
		    fail("boxRead FAILED");
            return;
	}
}

void CDlltestDlg::OnboxReadblock() 
{
	short box=01;
	short module=01;
	unsigned long addr=00;
	unsigned long count=01;
	unsigned short dataread=01;
	if (boxRead_block(box,module,addr,count,&dataread)) {
            m_c_status.SetWindowText("boxRead_block DONE");green();
            return;
	}else{
		    fail("boxRead_block FAILED");
            return;
	}
}

void CDlltestDlg::OnboxWrite() 
{
	short box=01;
	short module=01;
	unsigned long addr=00;
	short data=01;
	if (boxWrite(box,module,addr,data)) {
            m_c_status.SetWindowText("boxWrite DONE");green();
            return;
	}else{
		    fail("boxWrite FAILED");
            return;
	}
}

void CDlltestDlg::OnboxWriteblock() 
{
	short box=01;
	short module=01;
	unsigned long addr=00;
	unsigned long count=01;
	unsigned short datawrite=01;
	if (boxWrite_block(box,module,addr,count,&datawrite)) {
            m_c_status.SetWindowText("boxWrite_block DONE");green();
            return;
	}else{
		    fail("boxWrite_block FAILED");
            return;
	}
	
}

void CDlltestDlg::OnflashReset() 
{
	short box=01;
	if (flashReset(box)) {
            m_c_status.SetWindowText("flashReset DONE");green();
            return;
	}else{
		    fail("flashReset FAILED");
            return;
	}
}

void CDlltestDlg::OnFlashPageRead() 
{
	short box =01;
	unsigned short page =01;
	unsigned short pageArray[128];
	ULONG result;
	result = Flash_Page_Read(box, page,&pageArray[0]);
	if (result == 1) {
            fail("Flash_Page_Read FAILED");
            return;
	}else{
		    m_c_status.SetWindowText("Flash_Page_Read DONE");green();
            return;
	}
}

void CDlltestDlg::OnFlashPageWrite() 
{
	short box =01;
	unsigned short page =01;
	unsigned short pageArray[128];
	ULONG result;
	result = Flash_Page_Write(box, page,&pageArray[0]);
	if (result == 1) {
            fail("Flash_Page_Write FAILED");
            return;
	}else if(result == 2){
            fail("Flash_Page_Write TIMEOUT");
            return;
	}else{		 
		    m_c_status.SetWindowText("Flash_Page_Write DONE");green();
            return;
	}
}

void CDlltestDlg::OnflashIDRead() 
{
	short box = 01;
	unsigned short pageArray[128];
	if (flashIDRead(box,&pageArray[0])) {
            m_c_status.SetWindowText("flashIDRead DONE");green();
            return;
	}else{
		    fail("flashIDRead FAILED");
            return;
	}
}

void CDlltestDlg::OnEEPromRead() 
{
	unsigned short address =0x1;
	unsigned short headerArray[256];
	int length =255;
	if (EEPromRead(address,&headerArray[0],length)) {
            m_c_status.SetWindowText("EEPromRead DONE");green();
            return;
	}else{
		    fail("EEPromRead FAILED");
            return;
	}
}

void CDlltestDlg::OnEEPromWrite() 
{
	unsigned short address =0x0;
	unsigned short headerArray[128];
	int length =1;
	if (EEPromWrite(address,&headerArray[0],length)) {
            m_c_status.SetWindowText("EEPromWrite DONE");green();
            return;
	}else{
		    //m_c_status.SetWindowText("EEPromWrite MAYBE FAILED");red();
			//m_c_list.AddString("EEPromWrite MAYBE FAILED");
			fail("EEPromWrite FAILED");
			//m_c_list.
			return;
	}
}

void CDlltestDlg::OnStiWait() 
{
	if (StiWait(750)) {
            m_c_status.SetWindowText("StiWait DONE");green();
            return;
	}else{
		    m_c_status.SetWindowText("StiWait FAILED");red();
			fail("StiWait FAILED");
            return;
	}
}


void CDlltestDlg::OnA() 
{
	char edge = 0;
	unsigned long time_out=0x10;
	if (StiPioAWait(edge, time_out)) {
            m_c_status.SetWindowText("StiPioAWait DONE");green();
            return;
	}else{
		    m_c_status.SetWindowText("StiPioAWait FAILED");red();
			fail("StiPioAWait FAILED");
            return;
	}
}

void CDlltestDlg::OnB() 
{
	char edge = 1;
	unsigned long time_out=0x10;
	if (StiPioBWait(edge, time_out)) {
            m_c_status.SetWindowText("StiPioBWait DONE");green();
            return;
	}else{
		    m_c_status.SetWindowText("StiPioBWait FAILED");red();
			fail("StiPioBWait FAILED");
            return;
	}
}

void CDlltestDlg::OnC() 
{
	char edge = 0;
	unsigned long time_out=0x10;
	if (StiPioCWait(edge, time_out)) {
            m_c_status.SetWindowText("StiPioCWait DONE");green();
            return;
	}else{
		    m_c_status.SetWindowText("StiPioCWait FAILED");red();
			fail("StiPioCWait FAILED");
            return;
	}
}

void CDlltestDlg::OnD() 
{
	char edge = 'd';
	unsigned long time_out=0x10;
	if (StiPioDWait(edge, time_out)) {
            m_c_status.SetWindowText("StiPioDWait DONE");green();
            return;
	}else{
		    fail("StiPioDWait FAILED");
			return;
	}
}

void CDlltestDlg::OnAll() 
{
	sleep_time = 1;
	m_c_list.ResetContent();
	m_c_list.UpdateWindow();
	OnSbReset();
	OnSsPtrWrite();
	OnSsPtrRead();
	OnSsDataWrite();
	OnSsDataRead();
	OnSsCmdWrite();
	OnSsStatusRead();
	OnSsStart();
	OnSsAbort();
	OnStWrite();
	OnStSet();
	OnStReset();
	OnStRead();
	OnR0Read();
	OnR0Write();
	OnR1Read16();
	OnR1Write16();
	OnR1Write32();
	OnPhRegWrite();
	OnPhInpReadReg();
	OnPhInterReadReg();
	OnSetTimeout();
	OnGetBaddr();
	OnInitBaddr();
	OnboxRead();
	OnboxReadblock();
	OnboxWrite();
	OnflashReset();
	OnFlashPageRead();
	OnFlashPageWrite();
	OnflashIDRead();
	OnEEPromRead();
	OnEEPromWrite();
	OnStiWait();
	OnboxWriteblock();
	OnA();
	OnB();
	OnC();
	OnD();
	sleep_time = 500;
}


void CDlltestDlg::OnLogView() 
{
	//
	
}
