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

// FlipDlg.cpp : implementation file

#include "stdafx.h"
#include "Flip.h"
#include "FlipDlg.h"
#include <math.h>
#include "vel.h"
#include "cpuinf32.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//----- for Timer
void CALLBACK EXPORT TimProc(
    HWND hWnd,      // handle of CWnd that called SetTimer
    UINT nMsg,      // WM_TIMER
    UINT nIDEvent,  // timer identification
    DWORD dwTime)   // system time
{
	::SendMessage(hWnd, WM_TIMER, 0, 0);
    // It prevents "Unreferenced formal parameter" warnings.
    nMsg     = 0;
    nIDEvent = 0;
    dwTime   = 0;
}
//----- end for Timer

#define TICKS(ticks) (((__int64)(ticks).High<<32)+(ticks).Low)

const int NFRAMES = 1;

const float  SCALE = 100.f;
const int    BPP   = 32;
COLORREF color;
float dStage;
IPLStatus Status = IPL_StsOk;

static
Lst TableInterpolate[] =
{
    { "Near neighbor",  IPL_INTER_NN       },
    { "Linear",         IPL_INTER_LINEAR   },
    { "Cubic",          IPL_INTER_CUBIC    },
    { 0,                IPL_INTER_NN       }
};

static
Lst TableDirection[] =
{
    { "From Origin",  VEL_FLIP_FROM_ORIGIN  },
    { "To Origin",    VEL_FLIP_TO_ORIGIN    },
    { "To Middle",    VEL_FLIP_TO_MIDDLE    },
    { "From Middle",  VEL_FLIP_FROM_MIDDLE  },
    { 0,              VEL_FLIP_FROM_ORIGIN  }
};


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

// CFlipOverDlg dialog
    CFlipOverDlg::CFlipOverDlg(CWnd* pParent /*=NULL*/)
        : CDialog(CFlipOverDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_bmpA  = m_bmpB = m_bmpC = 0;
}

void CFlipOverDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CFlipOverDlg, CDialog)
    //{{AFX_MSG_MAP(CFlipOverDlg)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_WM_LBUTTONDBLCLK()
    ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
    ON_WM_HSCROLL()
    ON_WM_ERASEBKGND()
	ON_BN_CLICKED(IDC_COLOR, OnColor)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_START, OnStart)
	ON_BN_CLICKED(IDC_END, OnEnd)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDC_HORIZONTAL, OnKill)
	ON_BN_CLICKED(IDC_VERTICAL, OnKill)
	ON_CBN_DROPDOWN(IDC_DIRECTION, OnKill)
	ON_CBN_DROPDOWN(IDC_INTERPOLATE, OnKill)
	//}}AFX_MSG_MAP
    END_MESSAGE_MAP()


///////////////////////////////////////////////////////////////////////////
//                                                                       //
//                           Message Handlers                            //
//                                                                       //
///////////////////////////////////////////////////////////////////////////

// CFlipOverDlg message handlers
    BOOL CFlipOverDlg::OnInitDialog()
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

BOOL CFlipOverDlg::OnEraseBkgnd(CDC *dc)
{
    CRect r,r0;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    dc->GetClipBox(&r0);
    return ((r & r0) == r0) ? TRUE : CDialog::OnEraseBkgnd(dc);
}

BOOL CFlipOverDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    UpdateResult();
    return CDialog::OnCommand(wParam, lParam);
}

void CFlipOverDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

HCURSOR CFlipOverDlg::OnQueryDragIcon()
{
    return (HCURSOR) m_hIcon;
}

void CFlipOverDlg::OnDestroy()
{
    CDialog::OnDestroy();
    if (m_bmpA) DeleteObject(m_bmpA);
    if (m_bmpB) DeleteObject(m_bmpB);
    if (m_bmpC) DeleteObject(m_bmpC);
    KillTimer(1);
}

void CFlipOverDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{

    dStage = 0;

    CDialog::OnLButtonDblClk(nFlags, point);
    if (IsIn(IDC_IMAGE_A,point))
        LoadBitmapFromFile(m_bmpA);
    else if (IsIn(IDC_IMAGE_B,point))
        LoadBitmapFromFile(m_bmpB);
    RecreateResult();
}

BOOL CFlipOverDlg::IsIn(int id,CPoint pt)
{
    CRect r;
    GetDlgItem(id)->GetWindowRect(&r);
    ScreenToClient(&r);
    return r.PtInRect(pt);
}

void CFlipOverDlg::OnDefaults()
{
    dStage = 0;
    DefaultSettings();
    InvalidateRect(0);
}

void CFlipOverDlg::OnHScroll(UINT /*nSBCode*/, UINT /*nPos*/, CScrollBar* /*pScrollBar*/)
{
    UpdateResult();
    RECT     r;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    InvalidateRect(&r);

    dStage = 0;

    return;
}

void CFlipOverDlg::OnPaint()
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

void CFlipOverDlg::ShowImage(CDC* dc,int id, HBITMAP hBmp)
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

BOOL    CFlipOverDlg::CreateBitmapFromBIH(BITMAPINFOHEADER *bih,HBITMAP& hBmp)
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

BOOL    CFlipOverDlg::LoadBitmapFromResource(LPCTSTR  lpResourceName,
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

BOOL    CFlipOverDlg::LoadBitmapFromFile(HBITMAP& hBmp)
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
        hFileMapping = CreateFileMapping( hFile, 0, PAGE_READONLY, 0, 0, 0 );
        if( hFileMapping )
        {
            lpData = (char*)MapViewOfFile( hFileMapping, FILE_MAP_READ, 0, 0, 0);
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

HBITMAP CFlipOverDlg::CreateBitmap(int w,int h,WORD bpp)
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

void CFlipOverDlg::RecreateResult()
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


IplImage* CFlipOverDlg::Dib2Ipl(HBITMAP hBmp)
{
    BITMAP bmp;
    ::GetObject(hBmp,sizeof(BITMAP),&bmp);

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

void CFlipOverDlg::DefaultSettings()
{
    DeleteObject(m_bmpA);
    DeleteObject(m_bmpB);
    LoadBitmapFromResource(MAKEINTRESOURCE(IDB_BITMAP_A),m_bmpA);
    LoadBitmapFromResource(MAKEINTRESOURCE(IDB_BITMAP_B),m_bmpB);

    ((CSliderCtrl*)GetDlgItem(IDC_PLATES))->SetRange(1,20);
    ((CSliderCtrl*)GetDlgItem(IDC_PLATES))->SetPos(6);

    ((CSliderCtrl*)GetDlgItem(IDC_ZOOM))->SetRange(0,(int)SCALE);
    ((CSliderCtrl*)GetDlgItem(IDC_ZOOM))->SetPos((int)SCALE/2);

    ((CSliderCtrl*)GetDlgItem(IDC_STAGE))->SetRange(0,(int)SCALE);
    ((CSliderCtrl*)GetDlgItem(IDC_STAGE))->SetPos((int)SCALE/4);

    ResetCombo(IDC_DIRECTION,   TableDirection);

    ResetCombo(IDC_INTERPOLATE, TableInterpolate);

    ( (CButton*)GetDlgItem(IDC_HORIZONTAL) )->SetCheck(1);
    ( (CButton*)GetDlgItem(IDC_VERTICAL) )->SetCheck(0);

    color = RGB(0, 0, 0);

    RecreateResult();
}

void CFlipOverDlg::UpdateResult()
{
    if (!m_bmpA || !m_bmpB || !m_bmpC) return;

    static int  counter = 0;
    static unsigned  counter_time = 0;
    char        buf[256];
    struct TIME_STAMP   ticks_start;
    struct TIME_STAMP   ticks_stop;
    struct FREQ_INFO    freq_info;

    ticks_start = winrdtsc();

    int      Plates = ( (CSliderCtrl*) GetDlgItem(IDC_PLATES) )->GetPos();
    float    Zoom   = ( (float)( (CSliderCtrl*) GetDlgItem(IDC_ZOOM)  )->GetPos() )/SCALE + 1;
    float    Stage  = ( (float)( (CSliderCtrl*) GetDlgItem(IDC_STAGE) )->GetPos() )/SCALE;
    int      Dir    = GetCombo(IDC_DIRECTION,   TableDirection);
    int      Inter  = GetCombo(IDC_INTERPOLATE, TableInterpolate);
    int      clr[3] = {
        (unsigned char)((color&0x00ff0000)>>16),
        (unsigned char)((color&0x0000ff00)>>8),
        (unsigned char)( color&0x000000ff)
    };
    IplImage *imgA    = Dib2Ipl(m_bmpA);
    IplImage *imgB    = Dib2Ipl(m_bmpB);
    IplImage *imgC    = Dib2Ipl(m_bmpC);

    // Start timer.
    ticks_start = winrdtsc();

    iplSetErrMode(IPL_ErrModeSilent);
    iplSetErrStatus(IPL_StsOk);
    if( ( (CButton*)GetDlgItem(IDC_HORIZONTAL) )->GetCheck() )
    {
        velTrHFlipOver( imgA, imgB, imgC,
                        Plates, Dir, Zoom,
                        clr, 4, Stage, Inter);
    }
    else
    {
        velTrVFlipOver( imgA, imgB, imgC,
                        Plates, Dir, Zoom,
                        clr, 4, Stage, Inter);
    };

    // Stop timer.
    ticks_stop = winrdtsc();
    counter_time += (int)(TICKS(ticks_stop) - TICKS(ticks_start));
    counter++;

    Status = iplGetErrStatus();
    if( Status != IPL_StsOk)
    {
        const char* text = iplErrorStr(Status);
        MessageBox(text, "Flip Over function error !", MB_ICONSTOP);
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


void CFlipOverDlg::ResetCombo(int nID, Lst * Table)
{
    int i;
    CComboBox * cb = 0;
    cb = (CComboBox *)( GetDlgItem( nID ) );
    cb->ResetContent();
    i = 0;
    while ( Table[ i ].str != 0 )
    {
        cb->AddString( Table[ i ].str );
        ++ i;
    }; // while
    cb->SetCurSel( 0 );
}

int CFlipOverDlg::GetCombo(int nID, Lst * Table)
{
    CString str;
    GetDlgItem( nID )->GetWindowText( str );
    return ( str_to_type( str , Table) );

}

int CFlipOverDlg::str_to_type(CString const & s, Lst * Table)
{
    int i = 0;
    while (  Table[ i ].str != 0 )
    {
        if ( s == Table[ i ].str )
        {
            return ( Table[ i ].type );
        }; // if
        ++ i;
    }; // while

    return Table[ 0 ].type;
}

void CFlipOverDlg::OnColor()
{
    CPaintDC dc(this);
    CColorDialog m_colordlg;

    m_colordlg.DoModal();
    color = m_colordlg.GetColor();

    UpdateResult	();
}

void CFlipOverDlg::OnTimer(UINT nIDEvent)
{
	float Stage;
	if(Status != IPL_StsOk)
	{
		return;
	}
	Stage = ((float)( (CSliderCtrl*) GetDlgItem(IDC_STAGE) )->GetPos())/SCALE;
	if(
		(dStage > 0)&&(Stage < 1) || (dStage < 0)&&(Stage > 0)
    )
	{
        Stage += dStage;
        ( (CSliderCtrl*) GetDlgItem(IDC_STAGE) )->SetPos( (int)(Stage * SCALE + 0.5) );
        UpdateResult();
	}
	else
	{
        dStage = -dStage;
	};// if - else


	CDialog::OnTimer(nIDEvent);
}

void CFlipOverDlg::OnStart()
{
    dStage = -0.01f;
}

void CFlipOverDlg::OnEnd()
{
    dStage =  0.01f;
}

int CFlipOverDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;

    SetTimer(1, 1, &TimProc);
	return 0;
}

void CFlipOverDlg::OnKill()
{
    dStage = 0;
}
