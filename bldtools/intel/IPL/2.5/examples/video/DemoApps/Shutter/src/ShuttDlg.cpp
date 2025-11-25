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

// ShuttDlg.cpp : implementation file

#include <math.h>
#include "stdafx.h"
#include "Shutt.h"
#include "ShuttDlg.h"
#include "vel.h"
#include "LoadImg.h"
#include "cpuinf32.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define ZOOM_BRUSH_COLOR RGB( 128 , 128, 128 )
#define TICKS(ticks) (((__int64)(ticks).High<<32)+(ticks).Low)

const int   SCALE = 100;
const int   MAX_NBANDS = 21;
const int   NFRAMES = 1;

// CAboutDlg dialog used for App About
class CAboutDlg : public CDialog
{
public:
    CAboutDlg();
    enum { IDD = IDD_ABOUTBOX };
protected:
    virtual void DoDataExchange(CDataExchange* pDX);// DDX/DDV support
protected:
    DECLARE_MESSAGE_MAP();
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

// CShuttDlg dialog
    CShuttDlg::CShuttDlg(CWnd* pParent /*=NULL*/)
        : CDialog(CShuttDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_bmpA  = m_bmpB = m_bmpC = 0;
    zooming  = FALSE;
    zoomWnd  = NULL;
}

void CShuttDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CShuttDlg, CDialog)
//{{AFX_MSG_MAP(CShuttDlg)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_WM_LBUTTONDBLCLK()
    ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
    ON_WM_HSCROLL()
    ON_WM_ERASEBKGND()
    ON_LBN_SELCHANGE(IDC_DIRECTION, OnSelchange)
    ON_BN_CLICKED(IDC_OPEN, OnOpen)
    ON_WM_TIMER()
    ON_BN_CLICKED(IDC_CLOSE, OnClose)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
    ON_LBN_SELCHANGE(IDC_INTERPOLATE, OnSelchange)
    ON_LBN_SELCHANGE(IDC_TYPE, OnSelchange)
	//}}AFX_MSG_MAP
    END_MESSAGE_MAP()


// CShuttDlg message handlers
BOOL CShuttDlg::OnInitDialog()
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

    SetIcon(m_hIcon, TRUE);                 // Set big icon
    SetIcon(m_hIcon, FALSE);                // Set small icon

    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Bands (Hor)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Bands (Vert)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Bands turn (Hor)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Bands turn (Vert)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Crush (Hor)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Crush (Vert)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Shift (Hor)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Shift (Vert)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Turn (Hor)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Turn (Vert)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Perspective turn (Hor)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Perspective turn (Vert)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Counter bands (Hor)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->InsertString(-1,"Counter bands (Vert)");
    ((CListBox *)GetDlgItem(IDC_TYPE))->SetCurSel(0);

    ((CListBox *)GetDlgItem(IDC_DIRECTION))->InsertString(-1,"From origin");
    ((CListBox *)GetDlgItem(IDC_DIRECTION))->InsertString(-1,"To origin");
    ((CListBox *)GetDlgItem(IDC_DIRECTION))->InsertString(-1,"To middle");
    ((CListBox *)GetDlgItem(IDC_DIRECTION))->InsertString(-1,"From middle");
    ((CListBox *)GetDlgItem(IDC_DIRECTION))->SetCurSel(0);

    ((CListBox *)GetDlgItem(IDC_INTERPOLATE))->InsertString(-1,"Nearest neighbor");
    ((CListBox *)GetDlgItem(IDC_INTERPOLATE))->InsertString(-1,"Linear");
    ((CListBox *)GetDlgItem(IDC_INTERPOLATE))->InsertString(-1,"Cubic");
    ((CListBox *)GetDlgItem(IDC_INTERPOLATE))->SetCurSel(0);

    ((CSliderCtrl*)GetDlgItem(IDC_COVERAGE))->SetRange(0,(int)SCALE,TRUE);
    ((CSliderCtrl*)GetDlgItem(IDC_COVERAGE))->SetPos((int)SCALE/2);

    ((CSliderCtrl*)GetDlgItem(IDC_NBANDS))->SetRange(1,MAX_NBANDS,TRUE);
    ((CSliderCtrl*)GetDlgItem(IDC_NBANDS))->SetPos((int)MAX_NBANDS/2+1);

    ((CEdit*)GetDlgItem(IDC_FPS))->SetWindowText("");

	// Set monospaced font for IDC_FPS control.
    BOOL  rc;
    rc = MonospacedFont.CreatePointFont( 100, "FixedSys" );
    if ( rc )
    {
        GetDlgItem(IDC_FPS)->SetFont( &MonospacedFont );
    };

    DefaultBitmaps();
    OnSelchange();

    return TRUE;
}

void CShuttDlg::DefaultBitmaps()
{
    if (m_bmpA) ::DeleteObject(m_bmpA);
    if (m_bmpB) ::DeleteObject(m_bmpB);
    CBitmap bmp;
    CDC     srcDC,dstDC;
    BITMAP bi;

    srcDC.CreateCompatibleDC(0);
    dstDC.CreateCompatibleDC(0);

    bmp.LoadBitmap(IDB_BITMAP_A);
    bmp.GetObject(sizeof(BITMAP),&bi);
    CBitmap *oldSrc = srcDC.SelectObject(&bmp),
        *oldDst;

    m_bmpA = Create24Bitmap(bi.bmWidth,bi.bmHeight);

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

    m_bmpB = Create24Bitmap(bi.bmWidth,bi.bmHeight);

    if (m_bmpB)
    {
        oldDst = dstDC.SelectObject(CBitmap::FromHandle(m_bmpB));
        dstDC.BitBlt(0,0,bi.bmWidth,bi.bmHeight,&srcDC,0,0,SRCCOPY);
        dstDC.SelectObject(oldDst);
    }

    RecreateResult();
}

void CShuttDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CShuttDlg::OnPaint()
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
        ShowImage(&dc,IDC_RESULT, m_bmpC);

    }
}

HCURSOR CShuttDlg::OnQueryDragIcon()
{
    return (HCURSOR) m_hIcon;
}

void CShuttDlg::OnDestroy()
{
    CDialog::OnDestroy();
    if (m_bmpA) DeleteObject(m_bmpA);
    if (m_bmpB) DeleteObject(m_bmpB);
    if (m_bmpC) DeleteObject(m_bmpC);
}

void CShuttDlg::ShowImage(CDC* dc,int id, HBITMAP hBmp)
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

void CShuttDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    CDialog::OnLButtonDblClk(nFlags, point);
    killing = 1;
    if (IsIn(IDC_IMAGE_A,point))
    {
        if ( LoadImageFromFile(m_hWnd, m_bmpA) )
        {
            InvalidateRect(0);
        }
    }
    else if (IsIn(IDC_IMAGE_B,point))
    {
        if ( LoadImageFromFile(m_hWnd, m_bmpB) )
        {
            InvalidateRect(0);
        }
    }

    RecreateResult();
    OnSelchange();
    InvalidateRect(0);
}

BOOL CShuttDlg::IsIn(int id,CPoint pt)
{
    CRect r;
    GetDlgItem(id)->GetWindowRect(&r);
    ScreenToClient(&r);
    return r.PtInRect(pt);
}

HBITMAP CShuttDlg::Create24Bitmap(int w,int h)
{
    HDC         hDC = ::CreateCompatibleDC(0);
    BITMAPINFO  bmi;
    HBITMAP     hBmp;

    memset(&bmi,0,sizeof(BITMAPINFO));
    bmi.bmiHeader.biSize     = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth    = w;
    bmi.bmiHeader.biHeight   = h;
    bmi.bmiHeader.biPlanes   = 1;
    bmi.bmiHeader.biBitCount = 24;

    hBmp = ::CreateDIBSection(hDC,&bmi,DIB_RGB_COLORS,0,0,0);
    ::DeleteDC(hDC);
    return hBmp;
}


HBITMAP CShuttDlg::Create1Bitmap(int w,int h)
{
    HDC         hDC = ::CreateCompatibleDC(0);
    BYTE        tmp[sizeof(BITMAPINFO)+4];
    BITMAPINFO *bmi = (BITMAPINFO*)tmp;
    HBITMAP     hBmp;

    memset(bmi,0,sizeof(BITMAPINFO));
    bmi->bmiHeader.biSize     = sizeof(BITMAPINFOHEADER);
    bmi->bmiHeader.biWidth    = w;
    bmi->bmiHeader.biHeight   = h;
    bmi->bmiHeader.biPlanes   = 1;
    bmi->bmiHeader.biBitCount = 1;

    ((long*)&(bmi->bmiColors))[0] = 0;
    ((long*)&(bmi->bmiColors))[1] =-1;

    hBmp = ::CreateDIBSection(hDC,bmi,DIB_RGB_COLORS,0,0,0);
    ::DeleteDC(hDC);
    return hBmp;
}


void CShuttDlg::RecreateResult()
{
    if (!m_bmpA || !m_bmpB) return;
    if (m_bmpC) ::DeleteObject(m_bmpC);

    BITMAP bmpA,bmpB;

    ::GetObject(m_bmpA,sizeof(BITMAP),&bmpA);
    ::GetObject(m_bmpB,sizeof(BITMAP),&bmpB);

    m_bmpC = Create24Bitmap(max(bmpA.bmWidth,bmpB.bmWidth),
                            max(bmpA.bmHeight,bmpB.bmHeight));

    if ( zoomWnd)
    {
        zoomWnd->ChangeResult( m_bmpC );
    }

}

void CShuttDlg::OnDefaults()
{
    // Load default bitmaps
    DefaultBitmaps();

        // Set controls to default position
    ((CListBox *)GetDlgItem(IDC_TYPE))->SetCurSel(0);
    ((CListBox *)GetDlgItem(IDC_DIRECTION))->SetCurSel(0);
    ((CListBox *)GetDlgItem(IDC_INTERPOLATE))->SetCurSel(0);
    ((CSliderCtrl*)GetDlgItem(IDC_COVERAGE))->SetPos((int)SCALE/2);
    ((CSliderCtrl*)GetDlgItem(IDC_NBANDS))->SetPos((int)MAX_NBANDS/2+1);
    killing = 1;

    // Redraw all
    OnSelchange();
    InvalidateRect(0);
}

void CShuttDlg::OnHScroll(UINT , UINT , CScrollBar* )
{
    OnSelchange();
    killing = 1;

    return;
}


void CShuttDlg::CreateResult(CDC* dc)
{
    int   effect_num;
    int   nbands;
    float coverage;
    int   interpolate;
    int   direction;

    if ( !m_bmpC ) return;

    static int          counter = 0;
    static unsigned     counter_time = 0;
    char                buf[256];
    struct TIME_STAMP   ticks_start;
    struct TIME_STAMP   ticks_stop;
    struct FREQ_INFO    freq_info;

    IplImage *imgA    = Dib2Ipl(m_bmpA);
    IplImage *imgB    = Dib2Ipl(m_bmpB);
    IplImage *imgC    = Dib2Ipl(m_bmpC);

    effect_num = ((CListBox *)GetDlgItem(IDC_TYPE))->GetCurSel();
    direction = ((CListBox *)GetDlgItem(IDC_DIRECTION))->GetCurSel();
    interpolate = ((CListBox *)GetDlgItem(IDC_INTERPOLATE))->GetCurSel();
    coverage = ((float)((CSliderCtrl*)GetDlgItem(IDC_COVERAGE))->GetPos())/
        SCALE;
    nbands = ((CSliderCtrl*)GetDlgItem(IDC_NBANDS))->GetPos();

    // Start timer.
    ticks_start = winrdtsc();

    velTrShutter(imgA,imgB,imgC,effect_num,nbands,coverage,interpolate,
                 direction);

    // Stop timer.
    ticks_stop = winrdtsc();
    counter_time += (int)(TICKS(ticks_stop) - TICKS(ticks_start));
    counter++;

    if ( zoomWnd)
    {
        zoomWnd->Invalidate( 0 );
    }

    if ( zooming ) {
        CRect zoom_rect( zoom_start, zoom_end );
        CBrush zoom_brush ( ZOOM_BRUSH_COLOR );
        dc->FrameRect ( &zoom_rect, &zoom_brush );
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

    RECT r;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    InvalidateRect(&r);
    UpdateWindow();
}

IplImage* CShuttDlg::Dib2Ipl(HBITMAP hBmp)
{
    BITMAP bmp;
    ::GetObject(hBmp,sizeof(BITMAP),&bmp);

    int    nChannels = bmp.bmBitsPixel == 1 ? 1 : bmp.bmBitsPixel/8;
    int    depth     = bmp.bmBitsPixel == 1 ? IPL_DEPTH_1U : IPL_DEPTH_8U;

    IplImage  *img =
        iplCreateImageHeader(nChannels,    // number of channels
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
                             bmp.bmWidth,   // height and
                             bmp.bmHeight,    // width in pixels
                             0,              // ROI, 0 - entire image
                             0,              // MASK ROI, 0 - entire image
                             0,              // image ID - reserved
                             0);             // tile info.

    img->imageData=img->imageDataOrigin = (char*)(bmp.bmBits);
    return img;
}

BOOL CShuttDlg::OnEraseBkgnd(CDC *dc)
{
    CRect r,r0;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    dc->GetClipBox(&r0);
    return ((r & r0) == r0) ? TRUE : CDialog::OnEraseBkgnd(dc);
}

void CShuttDlg::OnSelchange()
{
    CPaintDC dc(this);
    killing = 1;
    CreateResult(&dc);
}

void CShuttDlg::OnOpen()
{
    killing = 0;
    increment=-1;
    SetTimer(0,1,NULL);
}

void CShuttDlg::OnClose()
{
    killing = 0;
    increment=1;
    SetTimer(0,1,NULL);
}

void CShuttDlg::OnTimer(UINT nIDEvent)
{
    int     current_position;

    if ( killing )
    {
        KillTimer( nIDEvent );
        return;
    }

    current_position = ((CSliderCtrl*)GetDlgItem(IDC_COVERAGE))->GetPos();
    current_position+=increment;
    if ( current_position < 0 )
    {
        current_position = 0;
        increment = -increment;
    } else if ( current_position > SCALE )
    {
        current_position = SCALE ;
        increment = -increment;
    } else
    {
        ((CSliderCtrl*)GetDlgItem(IDC_COVERAGE))->SetPos(current_position);
        CPaintDC dc(this);
        CreateResult(&dc);
    }


    CDialog::OnTimer(nIDEvent);
}

void CShuttDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (IsIn(IDC_RESULT,point)) {
        zooming = TRUE;
        zoom_start = zoom_end = point;
    }

	CDialog::OnLButtonDown(nFlags, point);
}

void CShuttDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    if ( zooming ) {
        if (IsIn(IDC_RESULT,point)) {
            zoom_end = point;
        } else {
            zoom_end = zoom_start;
        }
        RECT     r;
        GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
        ScreenToClient(&r);
        InvalidateRect(&r);
    }
    CDialog::OnMouseMove(nFlags, point);
}

void CShuttDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    if ( IsIn(IDC_COVERAGE,point )) {
        killing = 1;
    }
    if ( zooming ) {
        zooming = FALSE;

        CRect   r;
        GetDlgItem(IDC_RESULT)->GetWindowRect(&r);

        ScreenToClient(&r);

        zoom_start -= r.TopLeft();
        zoom_end   -= r.TopLeft();

        InvalidateRect(&r);

        if (IsIn(IDC_RESULT,point)) {
            if ( zoom_start != zoom_end ) {
                if ( zoomWnd ) {
                    delete zoomWnd;
                }

                BITMAP bmp;
                ::GetObject(m_bmpC,sizeof(BITMAP),&bmp);

                zoom_start.x = zoom_start.x * bmp.bmWidth/(r.right-r.left);
                zoom_end.x   = zoom_end.x   * bmp.bmWidth/(r.right-r.left);
                zoom_start.y = zoom_start.y * bmp.bmHeight/(r.bottom-r.top);
                zoom_end.y   = zoom_end.y   * bmp.bmHeight/(r.bottom-r.top);

                zoomWnd = new CZoomWnd( zoom_start, zoom_end, m_bmpC);
                zoomWnd->Create(IDD_ZOOM);
                zoomWnd->SetWindowPos(&wndTop, 0, 0,
                                      (zoom_end.x-zoom_start.x) * ZOOMSIZE,
                                      (zoom_end.y-zoom_start.y) * ZOOMSIZE,
                                      SWP_NOMOVE);
                zoomWnd->Invalidate( TRUE );
                zoomWnd->UpdateWindow();
                zoomWnd->ShowWindow( SW_RESTORE );
            }
        }
    }

	CDialog::OnLButtonUp(nFlags, point);
}

void CShuttDlg::OnStop()
{
	killing = 1;
}

// End of file.



