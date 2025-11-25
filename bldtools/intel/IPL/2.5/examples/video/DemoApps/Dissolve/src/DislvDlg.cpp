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

// DislvDlg.cpp : implementation file

#include "stdafx.h"
#include "Dislv.h"
#include "DislvDlg.h"
#include <math.h>
#include "vel.h"
#include "cpuinf32.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TICKS(ticks) (((__int64)(ticks).High<<32)+(ticks).Low)

const int   NFRAMES = 1;

const int    BPP   = 32;

// CAboutDlg dialog used for App About
class CAboutDlg : public CDialog
{
public:
    CAboutDlg();
    // Dialog Data
    //{{AFX_DATA(CAboutDlg)
    enum { IDD = IDD_ABOUTBOX };
    // NOTE: the ClassWizard will add data members here
    //}}AFX_DATA

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CAboutDlg)

  protected:
    virtual void DoDataExchange(CDataExchange* pDX);// DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation

protected:
    // Generated message map functions
    //{{AFX_MSG(CAboutDlg)
    //}}AFX_MSG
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
//{{AFX_MSG_MAP(CAboutDlg)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// CDislvDlg dialog
CDislvDlg::CDislvDlg(CWnd* pParent /*=NULL*/)
: CDialog(CDislvDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_bmpA  = m_bmpB = m_bmpC = 0;
}

void CDislvDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDislvDlg, CDialog)
    //{{AFX_MSG_MAP(CDislvDlg)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_WM_LBUTTONDBLCLK()
    ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
    ON_WM_HSCROLL()
    ON_WM_ERASEBKGND()
	ON_BN_CLICKED(IDC_LEFT, OnLeft)
	ON_BN_CLICKED(IDC_RIGHT, OnRight)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_DISSOLVE_ADD, OnKill)
	ON_BN_CLICKED(IDC_DISSOLVE_CROSS, OnKill)
	ON_BN_CLICKED(IDC_DISSOLVE_DITHER, OnKill)
	ON_BN_CLICKED(IDC_DISSOLVE_NON_ADD, OnKill)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


///////////////////////////////////////////////////////////////////////////
//                                                                       //
//                           Message Handlers                            //
//                                                                       //
///////////////////////////////////////////////////////////////////////////

// CDislvDlg message handlers
BOOL CDislvDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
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

    SetIcon(m_hIcon, TRUE);   // Set big icon
    SetIcon(m_hIcon, FALSE);  // Set small icon

	// Set monospaced font for IDC_FPS control.
    BOOL  rc;
    rc = MonospacedFont.CreatePointFont( 100, "FixedSys" );
    if ( rc )
    {
        GetDlgItem(IDC_FPS)->SetFont( &MonospacedFont );
    };

    DefaultSettings();
    return TRUE;
}

BOOL CDislvDlg::OnEraseBkgnd(CDC *dc)
{
    CRect r,r0;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    dc->GetClipBox(&r0);
    return ((r & r0) == r0) ? TRUE : CDialog::OnEraseBkgnd(dc);
}

BOOL CDislvDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    UpdateResult();
    return CDialog::OnCommand(wParam, lParam);
}

void CDislvDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

HCURSOR CDislvDlg::OnQueryDragIcon()
{
    return (HCURSOR) m_hIcon;
}

void CDislvDlg::OnDestroy()
{
    CDialog::OnDestroy();
    if (m_bmpA) DeleteObject(m_bmpA);
    if (m_bmpB) DeleteObject(m_bmpB);
    if (m_bmpC) DeleteObject(m_bmpC);
}

void CDislvDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    killing = 1;
    CDialog::OnLButtonDblClk(nFlags, point);
    if (IsIn(IDC_IMAGE_A,point))
        LoadBitmapFromFile(m_bmpA);
    else if (IsIn(IDC_IMAGE_B,point))
        LoadBitmapFromFile(m_bmpB);
    RecreateResult();
}

BOOL CDislvDlg::IsIn(int id,CPoint pt)
{
    CRect r;
    GetDlgItem(id)->GetWindowRect(&r);
    ScreenToClient(&r);
    return r.PtInRect(pt);
}

void CDislvDlg::OnDefaults()
{
    killing = 1;
    DefaultSettings();
    InvalidateRect(0);
}

void CDislvDlg::OnHScroll(UINT , UINT , CScrollBar* )
{

    killing = 1;
    UpdateResult();
}

void CDislvDlg::OnPaint()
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

void CDislvDlg::ShowImage(CDC* dc,int id, HBITMAP hBmp)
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

BOOL    CDislvDlg::CreateBitmapFromBIH(BITMAPINFOHEADER *bih,HBITMAP& hBmp)
{
    HBITMAP   hBmpTemp = CreateBitmap( bih->biWidth, bih->biHeight, BPP );
    IplImage *img      = Dib2Ipl( hBmpTemp );
    iplConvertFromDIB( bih, img );
    IPLStatus iplStatus = iplGetErrStatus();
    iplDeallocate( img, IPL_IMAGE_HEADER | IPL_IMAGE_ROI );
    if( iplStatus == IPL_StsOk )
    {
        DeleteObject(hBmp);
        hBmp = hBmpTemp;
    }
    else
    {
        DeleteObject(hBmpTemp);
    }
    return iplStatus == IPL_StsOk;
}

BOOL    CDislvDlg::LoadBitmapFromResource(LPCTSTR  lpResourceName,
                                          HBITMAP& hBmp)
{
    HINSTANCE        hInst = AfxGetResourceHandle();
    HRSRC            hResource;
    HANDLE           hResourceMem;
    BOOL             result = FALSE;
    char            *lpData;

    hResource = FindResource( hInst, lpResourceName, RT_BITMAP );

    if( hResource )
    {
        hResourceMem = LoadResource( hInst, hResource );
        if( hResourceMem )
        {
            lpData = (char*)LockResource( hResourceMem );
            if( lpData )
            {
                result = CreateBitmapFromBIH((BITMAPINFOHEADER*)lpData,hBmp);
            }
        }
    }
    return result;
}

BOOL    CDislvDlg::LoadBitmapFromFile(HBITMAP& hBmp)
{
    BOOL             result = FALSE;
    HANDLE           hFile, hFileMapping;
    OPENFILENAME     ofn;
    TCHAR            buffer[1024];
    char            *lpData;

    /******* Get file name from open dialog *******/
    memset(&ofn,0,sizeof(OPENFILENAME));
    memset(buffer,0,sizeof(buffer));
    ofn.lStructSize  = sizeof(OPENFILENAME);
    ofn.hwndOwner    = m_hWnd;
    ofn.lpstrFilter  = "Bitmaps (*.BMP,*DIB)\0*.BMP;*.DIB\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFile    = buffer;
    ofn.nMaxFile     = sizeof(buffer)/sizeof(TCHAR);
    ofn.Flags        = OFN_EXPLORER | OFN_FILEMUSTEXIST;

    if (!GetOpenFileName(&ofn)) return FALSE;
    /**********************************************/

    hFile = CreateFile(ofn.lpstrFile,GENERIC_READ,0,0,OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,0);

    if( hFile != INVALID_HANDLE_VALUE )
    {
        hFileMapping = CreateFileMapping(hFile, 0, PAGE_READONLY, 0, 0, 0);
        if( hFileMapping )
        {
            lpData = (char*)MapViewOfFile( hFileMapping, FILE_MAP_READ,0,0,0);
            if( lpData && lpData[0] == 'B' && lpData[1] == 'M')
            {
                result = CreateBitmapFromBIH((BITMAPINFOHEADER*)(lpData +
                                             sizeof(BITMAPFILEHEADER)), hBmp);
            }
            if( lpData ) UnmapViewOfFile( lpData );
            CloseHandle( hFileMapping );
        }
        CloseHandle( hFile );
    }
    return result;
}

HBITMAP CDislvDlg::CreateBitmap(int w,int h,WORD bpp)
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

void CDislvDlg::RecreateResult()
{
    if (!m_bmpA || !m_bmpB) return;
    DeleteObject(m_bmpC);

    BITMAP bmpA,bmpB;

    GetObject(m_bmpA,sizeof(BITMAP),&bmpA);
    GetObject(m_bmpB,sizeof(BITMAP),&bmpB);

    int w = max(bmpA.bmWidth,bmpB.bmWidth);
    int h = max(bmpA.bmHeight,bmpB.bmHeight);

    m_bmpC = CreateBitmap(w,h,BPP);

    UpdateResult();
    InvalidateRect(0);
}


IplImage* CDislvDlg::Dib2Ipl(HBITMAP hBmp)
{
    BITMAP bmp;
    ::GetObject(hBmp,sizeof(BITMAP),&bmp);

    int    nChannels = bmp.bmBitsPixel == 1 ? 1 : bmp.bmBitsPixel/8;
    int    depth     = bmp.bmBitsPixel == 1 ? IPL_DEPTH_1U : IPL_DEPTH_8U;

    IplImage  *img = iplCreateImageHeader(
        nChannels,      // number of channels
        0,              // # of alpha channel, 0-absent
        depth,          // bit depth of channel
        "RGB",          // color model
        "BGR",          // channel sequence
        IPL_DATA_ORDER_PIXEL,// data ordering,
        // by pixels or
        // by channels
        IPL_ORIGIN_BL,  // bitmap origin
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

void CDislvDlg::DefaultSettings()
{
    DeleteObject(m_bmpA);
    DeleteObject(m_bmpB);
    LoadBitmapFromResource(MAKEINTRESOURCE(IDB_BITMAP_A),m_bmpA);
    LoadBitmapFromResource(MAKEINTRESOURCE(IDB_BITMAP_B),m_bmpB);

    ((CSliderCtrl*)GetDlgItem(IDC_PERCENT))->SetRange(0,100);
    ((CSliderCtrl*)GetDlgItem(IDC_PERCENT))->SetPos(0);

    GetDlgItem(IDC_PERCENT_TEXT)->SetWindowText("Coverage:   0%");

    ((CButton*)GetDlgItem(IDC_DISSOLVE_ADD))->SetCheck(1);
    ((CButton*)GetDlgItem(IDC_DISSOLVE_CROSS))->SetCheck(0);
    ((CButton*)GetDlgItem(IDC_DISSOLVE_DITHER))->SetCheck(0);
    ((CButton*)GetDlgItem(IDC_DISSOLVE_NON_ADD))->SetCheck(0);


    RecreateResult();
}

void CDislvDlg::UpdateResult()
{
    if (!m_bmpA || !m_bmpB || !m_bmpC) return;

    static int  counter = 0;
    static unsigned  counter_time = 0;
    char        buf[256];
    struct TIME_STAMP   ticks_start;
    struct TIME_STAMP   ticks_stop;
    struct FREQ_INFO    freq_info;

    int      dissolveType =
        ((CButton*)GetDlgItem(IDC_DISSOLVE_ADD))->GetCheck()    ?
                                                      VEL_DISSOLVE_ADD    :
        ((CButton*)GetDlgItem(IDC_DISSOLVE_CROSS))->GetCheck()  ?
                                                      VEL_DISSOLVE_CROSS  :
        ((CButton*)GetDlgItem(IDC_DISSOLVE_DITHER))->GetCheck() ?
                                                      VEL_DISSOLVE_DITHER :
                                                      VEL_DISSOLVE_NON_ADD;

    int      percent  = ((CSliderCtrl*)GetDlgItem(IDC_PERCENT))->GetPos();
    float    fraction = (float)(percent*0.01);

    IplImage *imgA    = Dib2Ipl(m_bmpA);
    IplImage *imgB    = Dib2Ipl(m_bmpB);
    IplImage *imgC    = Dib2Ipl(m_bmpC);

    // Start timer.
    ticks_start = winrdtsc();

    velTrDissolve( imgA, imgB, imgC, fraction, dissolveType );

    // Stop timer.
    ticks_stop = winrdtsc();
    counter_time += (int)(TICKS(ticks_stop) - TICKS(ticks_start));
    counter++;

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
    };

    char s[30];
    sprintf( s, "Coverage: %3d%%",
             ((CSliderCtrl*)GetDlgItem(IDC_PERCENT))->GetPos());
    GetDlgItem(IDC_PERCENT_TEXT)->SetWindowText(s);

    RECT     r;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    InvalidateRect(&r);
    UpdateWindow();
}




void CDislvDlg::OnLeft()
{
    killing = 0;
    increment=-1;
    SetTimer(0,1,NULL);
}

void CDislvDlg::OnRight()
{
    killing = 0;
    increment=1;
    SetTimer(0,1,NULL);
}

void CDislvDlg::OnTimer(UINT nIDEvent)
{
    int     current_position;

    if ( killing )
    {
        KillTimer( nIDEvent );
        return;
    }

    current_position = ((CSliderCtrl*)GetDlgItem(IDC_PERCENT))->GetPos();
    current_position+=increment;
    if ( current_position < 0 )
    {
        current_position = 0;
        increment = -increment;
    } else if ( current_position > 100 )
    {
        current_position = 100 ;
        increment = -increment;
    } else
    {
        ((CSliderCtrl*)GetDlgItem(IDC_PERCENT))->SetPos(current_position);
        UpdateResult();
    }

	CDialog::OnTimer(nIDEvent);
}

void CDislvDlg::OnKill()
{
 	killing = 1;
}
