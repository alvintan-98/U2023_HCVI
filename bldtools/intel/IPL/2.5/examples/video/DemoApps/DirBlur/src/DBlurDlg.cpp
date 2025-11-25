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

// DBlurDlg.cpp : implementation file

#include "stdafx.h"
#include "DBlur.h"
#include "DBlurDlg.h"
#include <math.h>
#include "velDBlur.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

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

// CDBlurDlg dialog
CDBlurDlg::CDBlurDlg(CWnd* pParent /*=NULL*/)
: CDialog(CDBlurDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_bmpA  = m_bmpC = 0;
    m_plen  = 10;
}

void CDBlurDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDBlurDlg, CDialog)
    //{{AFX_MSG_MAP(CDBlurDlg)
    ON_WM_SYSCOMMAND()
    ON_WM_ERASEBKGND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_WM_LBUTTONDBLCLK()
    ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
    ON_WM_HSCROLL()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


///////////////////////////////////////////////////////////////////////////
//                                                                       //
//                           Message Handlers                            //
//                                                                       //
///////////////////////////////////////////////////////////////////////////

// CDBlurDlg message handlers
BOOL CDBlurDlg::OnInitDialog()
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

    DefaultSettings();
    return TRUE;
}


BOOL CDBlurDlg::OnEraseBkgnd(CDC *dc)
{
    CRect r,r0;
    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    dc->GetClipBox(&r0);
    return ((r & r0) == r0) ? TRUE : CDialog::OnEraseBkgnd(dc);
}


BOOL CDBlurDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    UpdateResult();
    return CDialog::OnCommand(wParam, lParam);
}


void CDBlurDlg::OnSysCommand(UINT nID, LPARAM lParam)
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


HCURSOR CDBlurDlg::OnQueryDragIcon()
{
    return (HCURSOR) m_hIcon;
}


void CDBlurDlg::OnDestroy()
{
    CDialog::OnDestroy();
    if (m_bmpA) DeleteObject(m_bmpA);
    if (m_bmpC) DeleteObject(m_bmpC);
}


void CDBlurDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    CDialog::OnLButtonDblClk(nFlags, point);
    if (IsIn(IDC_IMAGE_A,point))
        LoadBitmapFromFile(m_bmpA);
    RecreateResult();
}


BOOL CDBlurDlg::IsIn(int id,CPoint pt)
{
    CRect r;
    GetDlgItem(id)->GetWindowRect(&r);
    ScreenToClient(&r);
    return r.PtInRect(pt);
}


void CDBlurDlg::OnDefaults()
{
    DefaultSettings();
    InvalidateRect(0);
}


void CDBlurDlg::OnHScroll(UINT , UINT , CScrollBar* )
{
    UpdateResult();
}


void CDBlurDlg::OnPaint() 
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
        ShowImage(&dc,IDC_RESULT ,m_bmpC);
    }
}


////////////////////////////////////////////////////////////////////
//                                                                //
//                   Utility methods                              //
//                                                                //
////////////////////////////////////////////////////////////////////

void CDBlurDlg::ShowImage(CDC* dc,int id, HBITMAP hBmp)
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


BOOL    CDBlurDlg::CreateBitmapFromBIH(BITMAPINFOHEADER *bih,HBITMAP& hBmp)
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


BOOL    CDBlurDlg::LoadBitmapFromResource(LPCTSTR  lpResourceName,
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


BOOL    CDBlurDlg::LoadBitmapFromFile(HBITMAP& hBmp)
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
    ofn.hwndOwner     = m_hWnd;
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


HBITMAP CDBlurDlg::CreateBitmap(int w,int h,WORD bpp)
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


void CDBlurDlg::RecreateResult()
{
    if (!m_bmpA) return;
    DeleteObject(m_bmpC);
    
    BITMAP bmpA;
    
    GetObject(m_bmpA,sizeof(BITMAP),&bmpA);
    
    int w = bmpA.bmWidth;
    int h = bmpA.bmHeight;
    
    m_bmpC = CreateBitmap(w,h,BPP);
    
    UpdateResult();
    InvalidateRect(0);
}


IplImage* CDBlurDlg::Dib2Ipl(HBITMAP hBmp)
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

void CDBlurDlg::DefaultSettings()
{
    DeleteObject(m_bmpA);
    LoadBitmapFromResource(MAKEINTRESOURCE(IDB_BITMAP_A),m_bmpA);
    
    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER1))->SetRange(1,128);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER1))->SetTicFreq(8);
    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER1))->SetPos(16);

    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetRange(0,360);
    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetTicFreq(10);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetPos(0);

    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER3))->SetRange(0,100);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER3))->SetTicFreq(10);
    ((CSliderCtrl*)GetDlgItem(IDC_SLIDER3))->SetPos(50);

   
    RecreateResult();
}


void CDBlurDlg::UpdateResult()
{
    if (!m_bmpA || !m_bmpC) return;

velBlurParams par;
  
    // Get the parameters from dialog
    par.aperture     = ((CSliderCtrl*)GetDlgItem(IDC_SLIDER1))->GetPos();
    par.angle        = (double)((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->GetPos();
    par.displacement = (double)((CSliderCtrl*)GetDlgItem(IDC_SLIDER3))->GetPos()/100.;
    
    IplImage *imgA    = Dib2Ipl(m_bmpA);
    IplImage *imgC    = Dib2Ipl(m_bmpC);
    
    // You can use ROI for images
    //imgA->roi=iplCreateROI(0,10,10,80,80);
    //imgC->roi=iplCreateROI(0,20,20,60,60);

    velDirectBlur(imgA, imgC, &par);
    
    iplDeallocate(imgA, IPL_IMAGE_HEADER);
    iplDeallocate(imgC, IPL_IMAGE_HEADER);
    
    RECT     r;

    GetDlgItem(IDC_RESULT)->GetWindowRect(&r);
    ScreenToClient(&r);
    InvalidateRect(&r);

    UpdateWindow();
}
