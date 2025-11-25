// read_bimDlg.cpp : implementation file
//

#include "stdafx.h"
#include <afxcmn.h> // For List Ctrl boxes.

#include "read_bim.h"
#include "read_bimDlg.h"

#include <winsock2.h>

#include "ecr.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool bigEndian = false;

//inline unsigned long endian_conv(unsigned long l) { return (bigEndian ? ntohl(l) : l);}
inline unsigned long endian_conv(unsigned long l) { return l;}


/////////////////////////////////////////////////////////////////////////////
// CRead_bimDlg dialog

CRead_bimDlg::CRead_bimDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRead_bimDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRead_bimDlg)
	m_fastAddrLines = 8;
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_xSpan = 10;
	m_ySpan = 10;
	m_internalWrite = true;
}

void CRead_bimDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRead_bimDlg)
	DDX_Control(pDX, IDC_FBM_INT_ATTRIBUTES, m_fbmIntDataList);
	DDX_Control(pDX, IDC_FBM_DATA_LIST, m_fbmDataList);
	DDX_Control(pDX, IDC_FBM_ATTRIBUTES, m_fbmAttrList);
	DDX_Control(pDX, IDC_ATTRIBUTES, m_attrList);
	DDX_Control(pDX, IDC_LIST2, m_bdh_list);
	DDX_Control(pDX, IDC_LIST1, m_bidh_list);
	DDX_Text(pDX, IDC_FAST_ADDR, m_fastAddrLines);
	DDV_MinMaxUInt(pDX, m_fastAddrLines, 0, 64);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CRead_bimDlg, CDialog)
	//{{AFX_MSG_MAP(CRead_bimDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_LOAD_BIM, OnLoadBim)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST1, OnClickBitImageData)
	ON_EN_CHANGE(IDC_FAST_ADDR, OnChangeFastAddr)
	ON_BN_CLICKED(IDC_BIM_TO_FBM, OnBimToFbm)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRead_bimDlg message handlers

BOOL CRead_bimDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here

	SetWindowText(_T("No File Selected"));

    CRect rect;

	m_attrList.GetWindowRect(&rect);
    int width = (int)(rect.Width()/5);
    m_attrList.InsertColumn(0, "Attribute",    LVCFMT_LEFT, width, -1);
    m_attrList.InsertColumn(1, "Value",        LVCFMT_LEFT, (width*4), -1);

    m_bidh_list.GetWindowRect(&rect);
    width = (int)(rect.Width()/17);

    m_bidh_list.InsertColumn(0, "Block",         LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(1, "Test Name",     LVCFMT_LEFT, (width*3), -1);
    m_bidh_list.InsertColumn(2, "Block Name",    LVCFMT_LEFT, (width*3), -1);

    m_bidh_list.InsertColumn(3, "X",             LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(4, "Y",             LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(5, "IO #",          LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(6, "Row Min",       LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(7, "Col Min",       LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(8, "Row Max",       LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(9, "Col Max",       LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(10, "Left/Top",     LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(11, "Right/Bottom", LVCFMT_LEFT, width, -1);
    m_bidh_list.InsertColumn(12, "Scan",         LVCFMT_LEFT, width, -1);


    m_bdh_list.GetWindowRect(&rect);
    width = (int)(rect.Width()/7);
	
    m_bdh_list.InsertColumn(0, "Block",         LVCFMT_LEFT, width, -1);
    m_bdh_list.InsertColumn(1, "Die X",         LVCFMT_LEFT, width, -1);
    m_bdh_list.InsertColumn(2, "Die Y",         LVCFMT_LEFT, width, -1);
    m_bdh_list.InsertColumn(3, "Bin Name",      LVCFMT_LEFT, width, -1);
    m_bdh_list.InsertColumn(4, "Hard Bin",      LVCFMT_LEFT, width, -1);
    m_bdh_list.InsertColumn(5, "Soft Bin",      LVCFMT_LEFT, width, -1);
    m_bdh_list.InsertColumn(6, "Test Result",   LVCFMT_LEFT, width, -1);

	


	m_fbmIntDataList.GetWindowRect(&rect);
    width = (int)(rect.Width()/3);
    m_fbmIntDataList.InsertColumn(0, "Attribute",    LVCFMT_LEFT, width, -1);
    m_fbmIntDataList.InsertColumn(1, "Value",        LVCFMT_LEFT, width, -1);
    m_fbmIntDataList.InsertColumn(2, "Value (HEX)",  LVCFMT_LEFT, width, -1);
	
	m_fbmAttrList.GetWindowRect(&rect);
    width = (int)(rect.Width()/3);
    m_fbmAttrList.InsertColumn(0, "Attribute",    LVCFMT_LEFT, width, -1);
    m_fbmAttrList.InsertColumn(1, "Value",        LVCFMT_LEFT, (width*2), -1);
	
	m_fbmAttrList.GetWindowRect(&rect);
    width = (int)(rect.Width()/4);
    m_fbmDataList.InsertColumn(0, "Run Length",    LVCFMT_LEFT, width, -1);
    m_fbmDataList.InsertColumn(1, "Value",        LVCFMT_LEFT, width, -1);
    m_fbmDataList.InsertColumn(2, "Run Length (Hex)",   LVCFMT_LEFT, width, -1);
    m_fbmDataList.InsertColumn(3, "Value (Hex)",  LVCFMT_LEFT, width, -1);

	m_internalWrite = false;

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CRead_bimDlg::OnPaint() 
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
	else CDialog::OnPaint();
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CRead_bimDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}



void CRead_bimDlg::OnLoadBim() 
{
	// TODO: Add your control notification handler code here
	
	static char BASED_CODE szFilter[] = "Bitmap Files (*.bim;FB*.*)|*.bim;FB*.*||";
	CFileDialog cfile(TRUE, "*.bim", NULL, NULL, szFilter);
	
	
	if (cfile.DoModal() != IDCANCEL)  m_loadFile = cfile.GetPathName();
	else {
		SetWindowText(_T("No File Selected"));
		return;
	}
	
	SetWindowText(m_loadFile);

//////////////////////////////////////////////////////////////////////////
// Loading, so clear both panels now.

	m_fastAddrLines = 8;

	GetDlgItem(IDC_ENDIAN)->SetWindowText("<Unknown>");
	GetDlgItem(IDC_FILE_REVISION)->SetWindowText("<Unknown>");
	GetDlgItem(IDC_END_WAFER)->SetWindowText("<Unknown>");

	m_attrList.DeleteAllItems(); // Clear the list box for new settings.
	m_bidh_list.DeleteAllItems(); // Clear the list box for new settings.
	m_bdh_list.DeleteAllItems(); // Clear the list box for new settings.

	m_fbmIntDataList.DeleteAllItems(); // Clear the list box for new settings.
	m_fbmAttrList.DeleteAllItems(); // Clear the list box for new settings.
	m_fbmDataList.DeleteAllItems(); // Clear the list box for new settings.



//////////////////////////////////////////////////////////////////////////

	_ECR_MAP_ ecrFileType = ecr_scan_file((LPCTSTR)m_loadFile);

//////////////////////////////////////////////////////////////////////////

	m_xSpan = m_ySpan = 0; // Tell it to best guess the ECR dims.

	switch (ecrFileType) {
	case ECR_BIM: updateBimPanel();
		updateEcrBitmap(ECR_BIM, -1);
		break;
	case ECR_FBM: updateFbmPanel();
		updateEcrBitmap(ECR_FBM, -1);
		break;
	}
}

void CRead_bimDlg::updateFbmPanel(void) 
{
	int nAttr;
	int i;
	char hdr[64], sVal[256];
	int iVal;

	m_fbmIntDataList.DeleteAllItems(); // Clear the list box for new settings.
	m_fbmAttrList.DeleteAllItems(); // Clear the list box for new settings.
	m_fbmDataList.DeleteAllItems(); // Clear the list box for new settings.

	nAttr = ecr_get_IntInfoCount(ECR_FBM);


	for (i = 0; i < nAttr; i++) {
		iVal = ecr_getIntHdrInfo(ECR_FBM, i, hdr);
		m_fbmIntDataList.InsertItem(LVIF_TEXT, i, hdr, 0, 0, 0, 0);
		sprintf(sVal, "%d", iVal); m_fbmIntDataList.SetItem(i, 1,  LVIF_TEXT, sVal, 0, 0, 0, 0);
		sprintf(sVal, "0x%X", iVal); m_fbmIntDataList.SetItem(i, 2,  LVIF_TEXT, sVal, 0, 0, 0, 0);
	}

	nAttr = ecr_get_StrInfoCount(ECR_FBM);

	for (i = 0; i < nAttr; i++) {
		if (ecr_getHdrInfo(ECR_FBM, i, hdr, sVal) != NULL) {
			m_fbmAttrList.InsertItem(LVIF_TEXT, i, hdr, 0, 0, 0, 0);
			m_fbmAttrList.SetItem(i, 1,  LVIF_TEXT, sVal, 0, 0, 0, 0);
		}
	}

	nAttr = ecr_get_RleCount();
	unsigned int runLength;
	union { _int64 i64; BYTE b[8]; } bitData;
	bitData.i64 = 0;

	char buf[128];

	for (i = 0; i < nAttr; i++) {
		if (ecr_get_RlePair(i, &runLength, bitData.b)) {
			sprintf(buf, "%d", runLength); m_fbmDataList.InsertItem(LVIF_TEXT, i, buf, 0, 0, 0, 0);
			sprintf(buf, "0x%X", runLength); m_fbmDataList.SetItem(i, 2,  LVIF_TEXT, buf, 0, 0, 0, 0);
			sprintf(buf, "%d", bitData.i64); m_fbmDataList.SetItem(i, 1,  LVIF_TEXT, buf, 0, 0, 0, 0);
			sprintf(buf, "0x%X", bitData.i64); m_fbmDataList.SetItem(i, 3,  LVIF_TEXT, buf, 0, 0, 0, 0);
		}
	}

}

void CRead_bimDlg::updateBimPanel(void) 
{	
	GetDlgItem(IDC_ENDIAN)->SetWindowText((ecr_bigEndian(ECR_BIM) ? "BIG" : "Little"));


	CString strBuf;

	strBuf.Format("%d", ecr_get_fileRevision(ECR_BIM));
	GetDlgItem(IDC_FILE_REVISION)->SetWindowText(strBuf);

	GetDlgItem(IDC_END_WAFER)->SetWindowText((ecr_eow(ECR_BIM) ? "TRUE" : "FALSE"));

	m_attrList.DeleteAllItems(); // Clear the list box for new settings.
	m_bidh_list.DeleteAllItems(); // Clear the list box for new settings.
	m_bdh_list.DeleteAllItems(); // Clear the list box for new settings.



	int nAttr = ecr_get_StrInfoCount(ECR_BIM);

	int i;
	char hdr[64], sVal[256];

	for (i = 0; i < nAttr; i++) {
		if (ecr_getHdrInfo(ECR_BIM, i, hdr, sVal) != NULL) {
			m_attrList.InsertItem(LVIF_TEXT, i, hdr, 0, 0, 0, 0);
			m_attrList.SetItem(i, 1,  LVIF_TEXT, sVal, 0, 0, 0, 0);
		}
	}



	nAttr = ecr_get_numBlocks(ECR_BIM);
	char buf[256];

	for (i = 0; i < nAttr; i++) {
		sprintf(buf, "%d", i);
		m_bidh_list.InsertItem(LVIF_TEXT | LVIF_PARAM, i, buf, 0, 0, 0, i);
		m_bidh_list.SetItem(i, 1,  LVIF_TEXT, ecr_get_testName(ECR_BIM, i), 0, 0, 0, 0);
		m_bidh_list.SetItem(i, 2,  LVIF_TEXT, ecr_get_blockName(ECR_BIM, i), 0, 0, 0, 0);

		sprintf(buf, "%d", ecr_get_x(ECR_BIM, i));		 	m_bidh_list.SetItem(i, 3,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_y(ECR_BIM, i)); 			m_bidh_list.SetItem(i, 4,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_numIO(ECR_BIM, i)); 		m_bidh_list.SetItem(i, 5,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_minRow(ECR_BIM, i)); 	m_bidh_list.SetItem(i, 6,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_minCol(ECR_BIM, i)); 	m_bidh_list.SetItem(i, 7,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_maxRow(ECR_BIM, i)); 	m_bidh_list.SetItem(i, 8,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_maxCol(ECR_BIM, i)); 	m_bidh_list.SetItem(i, 9,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_minMargin(ECR_BIM, i)); 	m_bidh_list.SetItem(i, 10,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_maxMargin(ECR_BIM, i)); 	m_bidh_list.SetItem(i, 11,  LVIF_TEXT, buf, 0, 0, 0, 0);
		
		m_bidh_list.SetItem(i, 12,  LVIF_TEXT, ecr_get_scanDir(ECR_BIM, i), 0, 0, 0, 0);
	}

    
	nAttr = ecr_get_numBinBlocks(ECR_BIM);

	for (i = 0; i < nAttr; i++) {
		sprintf(buf, "%d", i);
		m_bdh_list.InsertItem(LVIF_TEXT | LVIF_PARAM, i, buf, 0, 0, 0, i);

		sprintf(buf, "%d", ecr_get_binX(ECR_BIM, i));		 	m_bdh_list.SetItem(i, 1,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_binY(ECR_BIM, i)); 			m_bdh_list.SetItem(i, 2,  LVIF_TEXT, buf, 0, 0, 0, 0);
		
		m_bdh_list.SetItem(i, 3,  LVIF_TEXT, ecr_get_binName(ECR_BIM, i), 0, 0, 0, 0);

		sprintf(buf, "%d", ecr_get_hardBin(ECR_BIM, i)); 		m_bdh_list.SetItem(i, 4,  LVIF_TEXT, buf, 0, 0, 0, 0);
		sprintf(buf, "%d", ecr_get_softBin(ECR_BIM, i)); 		m_bdh_list.SetItem(i, 5,  LVIF_TEXT, buf, 0, 0, 0, 0);
		
		m_bdh_list.SetItem(i, 6,  LVIF_TEXT, ecr_get_testResultStr(ECR_BIM, i), 0, 0, 0, 0);
	}

}

void CRead_bimDlg::OnClickBitImageData(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	*pResult = 0;

    int sel = m_bidh_list.GetNextItem(-1, LVNI_SELECTED);


	if (sel < 0) return;

	updateEcrBitmap(ECR_BIM, sel);
}

bool CRead_bimDlg::updateEcrBitmap(int m, int section)
{
	if (!ecr_get_bmp_settings((_ECR_MAP_)m, section, &m_xSpan, &m_ySpan, &m_bitsPerWord, &m_nStackedBits)) return false;

	m_fastAddrLines = ecrGetFastAddrSize();

//	GetDlgItem(IDC_FAST_ADDR)->SetWindowLong(m_fastAddrLines);
	CString addrLines;
	addrLines.Format("%d", m_fastAddrLines);


	m_internalWrite = true;
	GetDlgItem(IDC_FAST_ADDR)->SetWindowText(addrLines);
	m_internalWrite = false;

	if (m_xSpan*m_ySpan) displayEcr(m_loadFile, m_xSpan, -((int)m_ySpan), m_bitsPerWord, m_nStackedBits, (void *)ecr_get_bmp());

	return true;
}

void CRead_bimDlg::OnChangeFastAddr() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	// Reset the ecr data for the bitmaps.

	if (m_internalWrite) return;

		CString addrLines;
		GetDlgItem(IDC_FAST_ADDR)->GetWindowText(addrLines);

		m_fastAddrLines = atoi ((LPCTSTR)addrLines);
		
		bool ret = ecrSetFastAddrSize(m_fastAddrLines, &m_xSpan, &m_ySpan);
		
		if (ret) displayEcr(m_loadFile, m_xSpan, -((int)m_ySpan), m_bitsPerWord, m_nStackedBits, (void *)ecr_get_bmp());
		
}

void CRead_bimDlg::OnBimToFbm() 
{
	// TODO: Add your control notification handler code here

	int pos = m_loadFile.ReverseFind('\\');;
	CString outDir = m_loadFile.Left(pos);

	if (ecrBimToFbm((LPCTSTR)outDir)) updateFbmPanel();
	
}
