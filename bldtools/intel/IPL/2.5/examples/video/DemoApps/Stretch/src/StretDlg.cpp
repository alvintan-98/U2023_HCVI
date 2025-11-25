/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

// StretDlg.cpp : implementation file

#include "stdafx.h"
#include "Stret.h"
#include "StretDlg.h"
#include <math.h>
#include "vel.h"
#include "cpuinf32.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TICKS(ticks) (((__int64)(ticks).High<<32)+(ticks).Low)

const float  SCALE = 100.f;
const int NFRAMES = 1;

// CAboutDlg dialog used for App About
class CAboutDlg : public CDialog
{
public:
	CAboutDlg();
	enum { IDD = IDD_ABOUTBOX };
protected:
	virtual void DoDataExchange(CDataExchange* pDX);// DDX/DDV support
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
    END_MESSAGE_MAP()

// CTransDlg dialog
    CTransDlg::CTransDlg(CWnd* pParent /*=NULL*/)
        : CDialog(CTransDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_bmpA  = m_bmpB = m_bmpC = 0;
}

void CTransDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTransDlg, CDialog)
	//{{AFX_MSG_MAP(CTransDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
    ON_WM_HSCROLL()
    ON_WM_ERASEBKGND()
	ON_BN_CLICKED(IDC_RADIO1, OnRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	ON_BN_CLICKED(IDC_RADIO3, OnRadio3)
	ON_BN_CLICKED(IDC_RADIO4, OnRadio4)
	ON_BN_CLICKED(IDC_RADIO5, OnRadio5)
	ON_BN_CLICKED(IDC_RADIO6, OnRadio6)
	ON_BN_CLICKED(IDC_RADIO7, OnRadio7)
	ON_BN_CLICKED(IDC_LEFT, OnLeft)
	ON_BN_CLICKED(IDC_RIGHT, OnRight)
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
    END_MESSAGE_MAP()

///////////////////////////////////////////////////////////////////////////
//                                                                       //
//                           Message Handlers                            //
//                                                                       //
///////////////////////////////////////////////////////////////////////////

// CTransDlg message handlers
    BOOL CTransDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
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

	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// Set monospaced font for IDC_FPS control.
    BOOL  rc;
    rc = MonospacedFont.CreatePointFont( 100, "FixedSys" );
    if ( rc )
    {
        GetDlgItem(IDC_FPS)->SetFont( &MonospacedFont );
    };

    m_errStatus = 0;
    DefaultSettings();
    return TRUE;
}

BOOL CTransDlg::OnEraseBkgnd(CDC *dc)
{
    CRect r,r0;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    dc->GetClipBox(&r0);
    return ((r & r0) == r0) ? TRUE : CDialog::OnEraseBkgnd(dc);
}

BOOL CTransDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	UpdateResult();
    return CDialog::OnCommand(wParam, lParam);
}

void CTransDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

HCURSOR CTransDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CTransDlg::OnDestroy()
{
	CDialog::OnDestroy();
	if (m_bmpA) DeleteObject(m_bmpA);
    if (m_bmpB) DeleteObject(m_bmpB);
    if (m_bmpC) DeleteObject(m_bmpC);
}

void CTransDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    killing = 1;
	CDialog::OnLButtonDblClk(nFlags, point);
    if (IsIn(IDC_IMAGE_A,point))
        LoadImage(m_bmpA);
    else if (IsIn(IDC_IMAGE_B,point))
        LoadImage(m_bmpB);
    RecreateResult();
}

BOOL CTransDlg::IsIn(int id,CPoint pt)
{
    CRect r;
    GetDlgItem(id)->GetWindowRect(&r);
    ScreenToClient(&r);
    return r.PtInRect(pt);
}

void CTransDlg::OnDefaults()
{
    DefaultSettings();
    InvalidateRect(0);
}

void CTransDlg::OnHScroll(UINT /*nSBCode*/, UINT /*nPos*/, CScrollBar* /*pScrollBar*/)
{
    UpdateResult();
    RECT     r;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    InvalidateRect(&r);

    killing = 1;

    return;
}

void CTransDlg::OnPaint()
{
    if (IsIconic())
	{
		CPaintDC dc(this);
		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC dc(this);
        CRect r,r0;
        GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
        ScreenToClient(&r);
        dc.GetClipBox(&r0);
        if ((r & r0) != r0)
        {
            CDialog::OnPaint();
        }

        dc.SetStretchBltMode(COLORONCOLOR);
        dc.SetMapMode(MM_TEXT);

        ShowImage(&dc,IDC_IMAGE_A,m_bmpA);
        ShowImage(&dc,IDC_IMAGE_B,m_bmpB);
        ShowImage(&dc,IDC_RESULT ,m_bmpC);
	}
}

////////////////////////////////////////////////////////////////////
//                                                                //
//                   Utility methods                              //
//                                                                //
////////////////////////////////////////////////////////////////////

void CTransDlg::ShowImage(CDC* dc,int id, HBITMAP hBmp)
{
    if (!hBmp) return;
    RECT     r;
    GetDlgItem(id)->GetWindowRect(&r);
    ScreenToClient(&r);

    CDC      tmp;
    tmp.CreateCompatibleDC(0);
    CBitmap *old = tmp.SelectObject(CBitmap::FromHandle(hBmp));
    BITMAP   bmp;
    ::GetObject(hBmp,sizeof(BITMAP),&bmp);

    int      w   = r.right  - r.left;
    int      h   = r.bottom - r.top;

    if (h*bmp.bmWidth < w*bmp.bmHeight)
        w = bmp.bmWidth*h/bmp.bmHeight;
    else
        h = bmp.bmHeight*w/bmp.bmWidth;

    r.left   = (r.right + r.left - w)/2;
    r.top    = (r.bottom + r.top - h)/2;

    dc->StretchBlt(r.left,r.top,w,h,&tmp,0,0,bmp.bmWidth,bmp.bmHeight,SRCCOPY);
    tmp.SelectObject(old);
}

void CTransDlg::LoadImage(HBITMAP &outBmp)
{
    HANDLE           hFile;
    DWORD            dwBytesRead=0,dwPaletteSize=0;
    HBITMAP          hBmp   = 0;

    BITMAPFILEHEADER bfh;
    BYTE             buffer[sizeof(BITMAPINFO)+255*4];
    BITMAPINFO      *bi = (BITMAPINFO*)(&buffer);
    TCHAR           *pstrFileName = (TCHAR*)buffer;
    OPENFILENAME     ofn;
    BOOL             readFlag=FALSE;
    DWORD            bytesToRead;

    memset(&ofn,0,sizeof(OPENFILENAME));
    memset(buffer,0,sizeof(buffer));
    ofn.lStructSize  = sizeof(OPENFILENAME);
    ofn.hwndOwner    = m_hWnd;
    ofn.lpstrFilter  = "Bitmaps (*.BMP,*DIB)\0*.BMP;*.DIB\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFile    = (LPTSTR)buffer;
    ofn.nMaxFile     = sizeof(buffer)/sizeof(TCHAR);
    ofn.Flags        = OFN_EXPLORER | OFN_FILEMUSTEXIST;

    if (!GetOpenFileName(&ofn)) return;

    hFile = CreateFile(ofn.lpstrFile,GENERIC_READ,0,0,OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,0);

    if (hFile!=INVALID_HANDLE_VALUE &&
        ReadFile(hFile,&bfh,sizeof(BITMAPFILEHEADER),&dwBytesRead,0) &&
        dwBytesRead == sizeof(BITMAPFILEHEADER) &&
        bfh.bfType == MAKEWORD('B','M') &&
        ReadFile(hFile,&bi->bmiHeader,sizeof(BITMAPINFOHEADER),&dwBytesRead,0) &&
        dwBytesRead == sizeof(BITMAPINFOHEADER) &&
        bi->bmiHeader.biSize == sizeof(BITMAPINFOHEADER))
    {
        HDC     dstDC  = CreateCompatibleDC(0);
        WORD    nBits  = bi->bmiHeader.biBitCount;
        LPVOID  lpData = 0;

        if (nBits <= 8)
        {
            dwPaletteSize=((bi->bmiHeader.biClrUsed) ? bi->bmiHeader.biClrUsed :
                           (1 << nBits))*4;
            if (ReadFile(hFile,bi->bmiColors,dwPaletteSize,&dwBytesRead,0)==FALSE ||
                dwBytesRead < dwPaletteSize)
            {
                CloseHandle(hFile);
                return;
            }
        }

        dstDC = CreateCompatibleDC(0);
        hBmp  = CreateDIBSection(dstDC,bi,DIB_RGB_COLORS,&lpData,0,0);
        SetFilePointer(hFile,bfh.bfOffBits,NULL,FILE_BEGIN);
        if ( bi->bmiHeader.biSizeImage )
        {
            bytesToRead=bi->bmiHeader.biSizeImage;
        }
        else if ( bi->bmiHeader.biCompression == BI_RGB )
        {
            bytesToRead=bi->bmiHeader.biWidth*bi->bmiHeader.biHeight*
                bi->bmiHeader.biBitCount/8;
        }
        else
        {
            if ( hBmp )
            {
                ::DeleteObject ( hBmp );
            }
            hBmp = NULL ;
        }

        if (hBmp != NULL &&
            ReadFile(hFile,lpData,bytesToRead,&dwBytesRead,0) &&
            dwBytesRead == bytesToRead)
        {
//            if (nBits <= 8)  // can be used for error raising (m_errStatus=1)
            if (nBits!=24)
            {
                HGDIOBJ srcOld,dstOld;
                HBITMAP hBmp1  = hBmp;
                HDC     srcDC  = CreateCompatibleDC(0);

                bi->bmiHeader.biBitCount = 24;
                hBmp   = CreateDIBSection(srcDC,bi,DIB_RGB_COLORS,0,0,0);
                srcOld = SelectObject(srcDC,hBmp1);
                dstOld = SelectObject(dstDC,hBmp);
                BitBlt(dstDC,0,0,bi->bmiHeader.biWidth,bi->bmiHeader.biHeight,
                       srcDC,0,0,SRCCOPY);
                SelectObject(dstDC,dstOld);
                DeleteObject(SelectObject(srcDC,srcOld));
                DeleteDC(srcDC);
            }
            readFlag=TRUE;
        }
        DeleteDC(dstDC);
    }

    CloseHandle(hFile);
    if ( readFlag )
    {
        if (outBmp) ::DeleteObject(outBmp);
        outBmp = hBmp;
        InvalidateRect(0);
    }
    else
    {
        if ( hBmp )
        {
            ::DeleteObject ( hBmp );
        }
        MessageBox( "Error loading bitmap", "Error", MB_OK | MB_ICONERROR );
    }
}


HBITMAP CTransDlg::CreateBitmap(int w,int h,WORD bpp)
{
    HDC         hDC = ::CreateCompatibleDC(0);
    BYTE        tmp[sizeof(BITMAPINFO)+255*4];
    BITMAPINFO *bmi = (BITMAPINFO*)tmp;
    HBITMAP     hBmp;

    memset(bmi,0,sizeof(BITMAPINFO));
    bmi->bmiHeader.biSize     = sizeof(BITMAPINFOHEADER);
    bmi->bmiHeader.biWidth    = w;
    bmi->bmiHeader.biHeight   = h;
    bmi->bmiHeader.biPlanes   = 1;
    bmi->bmiHeader.biBitCount = bpp;

    ((long*)&(bmi->bmiColors))[0] = 0;
    ((long*)&(bmi->bmiColors))[1] =-1;

    hBmp = ::CreateDIBSection(hDC,bmi,DIB_RGB_COLORS,0,0,0);
    ::DeleteDC(hDC);
    return hBmp;
}

void CTransDlg::RecreateResult()
{
    m_errStatus = 0;

    if (!m_bmpA || !m_bmpB) return;
    if (m_bmpC) ::DeleteObject(m_bmpC);

    BITMAP bmpA,bmpB;

    ::GetObject(m_bmpA,sizeof(BITMAP),&bmpA);
    ::GetObject(m_bmpB,sizeof(BITMAP),&bmpB);

//  int w = max(bmpA.bmWidth,bmpB.bmWidth);
//  int h = max(bmpA.bmHeight,bmpB.bmHeight);

    int w = min(bmpA.bmWidth,bmpB.bmWidth);
    int h = min(bmpA.bmHeight,bmpB.bmHeight);

    m_bmpC = CreateBitmap(w,h,24);

    UpdateResult();
}


IplImage* CTransDlg::Dib2Ipl(HBITMAP hBmp)
{
    BITMAP bmp;
    ::GetObject(hBmp,sizeof(BITMAP),&bmp);

    //if (*((DWORD*)((BYTE*)bmp.bmBits-sizeof(BITMAPINFO))) == sizeof(BITMAPINFOHEADER))
    //  MessageBox("Hit!");
    //else
    //  MessageBox("Miss!");

    int    nChannels = bmp.bmBitsPixel == 1 ? 1 : bmp.bmBitsPixel/8;
    int    depth     = bmp.bmBitsPixel == 1 ? IPL_DEPTH_1U : IPL_DEPTH_8U;

    IplImage  *img = iplCreateImageHeader(nChannels,    // number of channels
                                          0,            // # of alpha channel, 0-absent
                                          depth,        // bit depth of channel
                                          "RGB",        // color model
                                          "BGR",        // channel sequence
                                          IPL_DATA_ORDER_PIXEL,// data ordering,
                                          // by pixels or
                                          // by channels
                                          IPL_ORIGIN_BL,       // bitmap origin
                                          // ..._BL - bottom left
                                          IPL_ALIGN_DWORD,// scan lines alignment
                                          bmp.bmWidth,    // width in pixels
                                          bmp.bmHeight,   // height and
                                          0,              // ROI, 0 - entire image
                                          0,              // MASK ROI, 0 - entire image
                                          0,              // image ID - reserved
                                          0);             // tile info.

    img->imageData=img->imageDataOrigin = (char*)(bmp.bmBits);
    return img;
}

/////////////////////////////////////////////////////////////////////////
//                                                                     //
//                  Setup and update methods                           //
//                                                                     //
/////////////////////////////////////////////////////////////////////////

void CTransDlg::DefaultSettings()
{
    if (m_bmpA) ::DeleteObject(m_bmpA);
    if (m_bmpB) ::DeleteObject(m_bmpB);

    CBitmap  bmp;
    CDC      srcDC,dstDC;
    BITMAP   bi;

    srcDC.CreateCompatibleDC(0);
    dstDC.CreateCompatibleDC(0);

    bmp.LoadBitmap(IDB_BITMAP_A);
    bmp.GetObject(sizeof(BITMAP),&bi);
    CBitmap *oldSrc = srcDC.SelectObject(&bmp),
        *oldDst;

    m_bmpA = CreateBitmap(bi.bmWidth,bi.bmHeight,24);

    if (m_bmpA)
    {
        oldDst = dstDC.SelectObject(CBitmap::FromHandle(m_bmpA));
        dstDC.BitBlt(0,0,bi.bmWidth,bi.bmHeight,&srcDC,0,0,SRCCOPY);
        dstDC.SelectObject(oldDst);
    }

    bmp.DeleteObject();
    bmp.LoadBitmap(IDB_BITMAP_B);
    bmp.GetObject(sizeof(BITMAP),&bi);
    oldSrc = srcDC.SelectObject(&bmp);

    m_bmpB = CreateBitmap(bi.bmWidth,bi.bmHeight,24);

    if (m_bmpB)
    {
        oldDst = dstDC.SelectObject(CBitmap::FromHandle(m_bmpB));
        dstDC.BitBlt(0,0,bi.bmWidth,bi.bmHeight,&srcDC,0,0,SRCCOPY);
        dstDC.SelectObject(oldDst);
    }

    //  setting for type of transition
    OnRadio2();
    ((CButton *) GetDlgItem(IDC_RADIO1))->SetCheck(0);
    ((CButton *) GetDlgItem(IDC_RADIO2))->SetCheck(1);
    ((CButton *) GetDlgItem(IDC_RADIO3))->SetCheck(0);

    // setting for direction of stretch
    OnRadio4();
    ((CButton *) GetDlgItem(IDC_RADIO4))->SetCheck(1);
    ((CButton *) GetDlgItem(IDC_RADIO5))->SetCheck(0);
    ((CButton *) GetDlgItem(IDC_RADIO6))->SetCheck(0);
    ((CButton *) GetDlgItem(IDC_RADIO7))->SetCheck(0);

    // setting for fraction
    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetRange(0,(int)SCALE);
    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetPos((int)SCALE/10);

    RecreateResult();
}

void CTransDlg::UpdateResult()
{
    if (!m_bmpC) return;

    static int          counter = 0;
    static unsigned     counter_time = 0;
    char                buf[256];
    struct TIME_STAMP   ticks_start;
    struct TIME_STAMP   ticks_stop;
    struct FREQ_INFO    freq_info;

    IplImage *imgA    = Dib2Ipl(m_bmpA);
    IplImage *imgB    = Dib2Ipl(m_bmpB);
    IplImage *imgC    = Dib2Ipl(m_bmpC);

    fraction  = (float)((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->GetPos()/(float)SCALE;

    iplSetErrMode(IPL_ErrModeSilent);
    iplSetErrStatus(IPL_StsOk);

    if (m_errStatus == 0)
    {

        // Start timer.
        ticks_start = winrdtsc();

        velTrStretch(imgA,imgB,imgC,type,direction,fraction);

        // Stop timer.
        ticks_stop = winrdtsc();
        counter_time += (int)(TICKS(ticks_stop) - TICKS(ticks_start));
        counter++;

        if (iplGetErrStatus() == IPL_StsBadArg)
        {
            MessageBox( "Input arguments are bad! "
                        "Application must be terminated!!!" );
            m_errStatus = 1;
        }
        else
        {
            if (iplGetErrStatus() < 0)
            {
                MessageBox( "Select some other image!" );
                m_errStatus = 1;
            }
        };
        iplSetErrStatus(IPL_StsOk);
    }

    iplDeallocate(imgA, IPL_IMAGE_HEADER);
    iplDeallocate(imgB, IPL_IMAGE_HEADER);
    iplDeallocate(imgC, IPL_IMAGE_HEADER);

    if ( counter == NFRAMES )
    {
        freq_info = cpuspeed(0);
        sprintf( buf, "%10.2f", (double)counter_time/NFRAMES/
                 freq_info.norm_freq);
        ((CEdit*)GetDlgItem(IDC_FPS))->SetWindowText(buf);
        counter_time=counter=0;
    }

    RECT     r;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    InvalidateRect(&r);
    UpdateWindow();
}

BEGIN_EVENTSINK_MAP(CTransDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CTransDlg)
	//}}AFX_EVENTSINK_MAP
    END_EVENTSINK_MAP()

void CTransDlg::OnRadio1()
{
	// TODO: Add your control notification handler code here

    type = 	VEL_PUSH;  // Type of transition: VEL_PUSH, VEL_COVER, VEL_CONSTRICT
    killing = 1;
    UpdateResult();
}

void CTransDlg::OnRadio2()
{
	// TODO: Add your control notification handler code here

    type = 	VEL_COVER;  // Type of transition: VEL_PUSH, VEL_COVER, VEL_CONSTRICT
    killing = 1;
	UpdateResult();
}

void CTransDlg::OnRadio3()
{
	// TODO: Add your control notification handler code here

    type = 	VEL_CONSTRICT;  // Type of transition: VEL_PUSH, VEL_COVER, VEL_CONSTRICT
    killing = 1;
	UpdateResult();
}

void CTransDlg::OnRadio4()
{
	// TODO: Add your control notification handler code here

    direction = VEL_FROM_LEFT; // Direction of stretch: VEL_FROM_LEFT,VEL_FROM_RIGHT,VEL_FROM_TOP,VEL_FROM_BOTTOM
    killing = 1;
	UpdateResult();
}

void CTransDlg::OnRadio5()
{
	// TODO: Add your control notification handler code here

    direction = VEL_FROM_RIGHT; // Direction of stretch: VEL_FROM_LEFT,VEL_FROM_RIGHT,VEL_FROM_TOP,VEL_FROM_BOTTOM
    killing = 1;
	UpdateResult();
}

void CTransDlg::OnRadio6()
{
	// TODO: Add your control notification handler code here

    direction = VEL_FROM_TOP; // Direction of stretch: VEL_FROM_LEFT,VEL_FROM_RIGHT,VEL_FROM_TOP,VEL_FROM_BOTTOM
    killing = 1;
	UpdateResult();
}

void CTransDlg::OnRadio7()
{
	// TODO: Add your control notification handler code here

    direction = VEL_FROM_BOTTOM; // Direction of stretch: VEL_FROM_LEFT,VEL_FROM_RIGHT,VEL_FROM_TOP,VEL_FROM_BOTTOM
    killing = 1;
	UpdateResult();
}

void CTransDlg::OnLeft()
{
    killing = 0;
    increment=-1;
    SetTimer(0,1,NULL);
}

void CTransDlg::OnRight()
{
    killing = 0;
    increment=1;
    SetTimer(0,1,NULL);
}

void CTransDlg::OnTimer(UINT nIDEvent)
{
    int     current_position;

    if ( killing )
    {
        KillTimer( nIDEvent );
        return;
    }

    current_position = ((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->GetPos();
    current_position+=increment;
    if ( current_position < 0 )
    {
        current_position = 0;
        increment = -increment;
    } else if ( current_position > SCALE )
    {
        current_position = (int) SCALE ;
        increment = -increment;
    } else
    {
        ((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetPos(current_position);
        UpdateResult();
    }


	CDialog::OnTimer(nIDEvent);
}
