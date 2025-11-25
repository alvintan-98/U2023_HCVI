// ecr_bitmap_viewer.cpp : implementation file
//

#include "stdafx.h"
#include "read_bim.h"
#include "ecr_bitmap_viewer.h"

#ifdef _DEBUG
//#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// ecr_bitmap_viewer dialog

ecr_bitmap_viewer ecrDlg;


ecr_bitmap_viewer::ecr_bitmap_viewer(CWnd* pParent /*=NULL*/)
	: CDialog(ecr_bitmap_viewer::IDD, pParent)
{
	//{{AFX_DATA_INIT(ecr_bitmap_viewer)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_quickZoom = false;
	m_pCachedBitmap = NULL;
	m_pMemBitmap = NULL;

	m_aspectRatio = 1.0;
	m_changingSize = false;

	int nColors = 2;

//	RGBQUAD _rgb_[2] =  { (ARGB)Color::Red, (ARGB)Color::Green };
//	unsigned int _rgb_[2] =  { (ARGB)Color::Red, (ARGB)Color::Green };
	unsigned int _rgb_[2] =  { (ARGB)Color::Green, (ARGB)Color::Red };



	int cSize = sizeof(RGBQUAD) * nColors;
	int pSize = sizeof(BITMAPINFOHEADER) + cSize;
	m_ecrBmapInfo = (BITMAPINFO *) new BYTE[pSize];

	memset(m_ecrBmapInfo, 0, pSize); // zero everything out first.

	m_ecrBmapInfo->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	m_ecrBmapInfo->bmiHeader.biWidth = 1;   // Width of bitmap in pixels
	m_ecrBmapInfo->bmiHeader.biHeight = 1;  // Height of bitmap in pixels
	m_ecrBmapInfo->bmiHeader.biPlanes = 1;  // Always 1
	m_ecrBmapInfo->bmiHeader.biBitCount = 1; // Default monochrome, may update in future for multi-stack
	m_ecrBmapInfo->bmiHeader.biCompression = BI_RGB; // Uncompressed format
	m_ecrBmapInfo->bmiHeader.biSizeImage = 0; // Will be set later.
//	m_ecrBmapInfo->bmiHeader.biXPelsPerMeter = 72;
//	m_ecrBmapInfo->bmiHeader.biYPelsPerMeter = 72;
	m_ecrBmapInfo->bmiHeader.biClrUsed = 0;
	m_ecrBmapInfo->bmiHeader.biClrImportant = 0;

	memcpy(m_ecrBmapInfo->bmiColors, _rgb_, cSize);


}


void ecr_bitmap_viewer::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ecr_bitmap_viewer)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(ecr_bitmap_viewer, CDialog)
	//{{AFX_MSG_MAP(ecr_bitmap_viewer)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
#if 0
	ON_WM_WINDOWPOSCHANGING()
#endif
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

bool ecr_bitmap_viewer::showEcr(const char *title, int wordWidth, int wordHeight, int bitsPerWord, int colorBits, void *bmpData)
{

	int Xaspect = wordWidth;
	int Yaspect = (wordHeight < 0 ? -wordHeight : wordHeight);
	m_aspectRatio = Xaspect/Yaspect; 
	
	m_ecrBmapInfo->bmiHeader.biSizeImage = ((Xaspect*Yaspect*bitsPerWord*colorBits)/8);
	m_ecrBmapInfo->bmiHeader.biHeight = wordHeight;
	m_ecrBmapInfo->bmiHeader.biWidth  = (wordWidth*bitsPerWord);


	// Create the bitmap and cached bitmap.
	if (m_pMemBitmap) {
		delete m_pMemBitmap;
		m_pMemBitmap = NULL;
	}

	if (m_BmpThumbnail) { // This is what will be really displayed in cache.
		delete m_BmpThumbnail;
		m_BmpThumbnail = NULL;
	}

	if (m_pCachedBitmap) {
		delete m_pCachedBitmap;
		m_pCachedBitmap = NULL;
	}

	m_pMemBitmap = Bitmap::FromBITMAPINFO(m_ecrBmapInfo, bmpData);

	// For resize window, dont go over 768 so as to work on most monitors.
	while (Yaspect > 768) { Yaspect >>= 1; Xaspect >>= 1; }
	while (Xaspect > 1024) { Yaspect >>= 1; Xaspect >>= 1; }

	// Bring it back up to a valid value again.
	while ((Yaspect <= (768/2)) && (Xaspect <= 512)) { Yaspect <<= 1; Xaspect <<= 1; }

	
	m_BmpThumbnail = m_pMemBitmap->GetThumbnailImage(Xaspect, Yaspect, NULL, NULL);


	RECT r1, r2;
	GetWindowRect( &r1 );
	GetClientRect( &r2 );
	int hBorder = (r1.bottom - r1.top) - r2.bottom;
	int vBorder = (r1.right - r1.left) - r2.right;
	r1.right = r1.left + vBorder + Xaspect -1;
	r1.bottom = r1.top + hBorder + Yaspect -1;


	SetWindowText(title);
	MoveWindow(&r1, TRUE); // Generate WM_PAINT message

	Invalidate();


//	UpdateData(FALSE);
//	RedrawWindow();

	return true;
}

/////////////////////////////////////////////////////////////////////////////
// ecr_bitmap_viewer message handlers

void ecr_bitmap_viewer::OnPaint() 
{
	if ( ! m_pMemBitmap ) return; // Other areas will set this up.

	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
//	Graphics g(dc.GetSafeHdc());
	Graphics g(dc.m_hDC);

#if 1
	if (!m_quickZoom) {
#if 1
		g.DrawImage(m_BmpThumbnail,  0, 0, m_BmpThumbnail->GetWidth(), m_BmpThumbnail->GetHeight());
#else
		if (!m_pCachedBitmap) { // Create it now for future use.
			if (!tmp_bm) g.DrawImage(m_BmpThumbnail,  0, 0, m_BmpThumbnail->GetWidth(), m_BmpThumbnail->GetHeight());
			else {
				tmp_bm = new Bitmap(m_BmpThumbnail->GetWidth(), m_BmpThumbnail->GetHeight(), &g);
				m_pCachedBitmap = new CachedBitmap(tmp_bm, &g);
				delete tmp_bm; // Finished with the translator.
			}
		}
		else g.DrawCachedBitmap(m_pCachedBitmap, 0, 0); // Does not zoom to box...
#endif
	}
#else
	RECT r;
	GetClientRect(&r);
	Rect rr(0, 0, r.right, r.bottom);
	m_QuickView = rr.Clone();


	if (!m_quickZoom) {
		if (g.DrawImage(m_pMemBitmap, *m_QuickView) != Ok) {
			if (pThumbnail) {
				g.DrawImage(pThumbnail,  0, 0, pThumbnail->GetWidth(), pThumbnail->GetHeight());
				delete pThumbnail;
			}
		}
	}
//	if (!m_quickZoom) g.DrawImage(m_pMemBitmap, *m_QuickView, 0, 0, (r.right/8), (r.bottom/8), UnitPixel);
#endif
	else g.DrawImage(m_pMemBitmap, *m_QuickView, 0, 0, 32, 16, UnitPixel);
}


BOOL ecr_bitmap_viewer::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
#if 0
    Rect rect;
	GetClientRect(&rect);

//	ScreenToClient(rect);

	int offset = 5;
//	Rect rr((rect.left + offset), (rect.top + (3*offset)), (rect.Width() - (2 * offset)), (rect.Height() - (4 * offset)));
	Rect rr(rect.left, rect.top, rect.Width(), rect.Height());
	m_QuickView = rr.Clone();
#endif

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

/////////////////////////////////////////////////////////////
// Public functions.
/////////////////////////////////////////////////////////////

void create_ecr_viewer(void)
{
	ecrDlg.Create(IDD_DIALOG1);
}

bool displayEcr(const char *title, int wordWidth, int wordHeight, int bitsPerWord, int colorBits, void *bmpData)
{
	return ecrDlg.showEcr(title, wordWidth, wordHeight, bitsPerWord, colorBits, bmpData);
}

int ecr_bitmap_viewer::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
   	// Initialize GDI+
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);

	return 0;
}

void ecr_bitmap_viewer::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
    // release off-screen bitmap and graphics

    if ( m_pMemBitmap ) delete m_pMemBitmap;

    if ( m_pCachedBitmap ) delete m_pCachedBitmap;

    // release GDI+
  	Gdiplus::GdiplusShutdown(m_gdiplusToken);	
}

int ecr_bitmap_viewer::OnWindowPosChanging(LPWINDOWPOS lpWindowPos) 
{
//	CDialog::OnWindowPosChanging(lpWindowPos);
//	m_aspectRatio = Xaspect/Yaspect; 

	if (lpWindowPos->cy > 0) {
		static int lastXsize = 0, lastYsize = 0;

		lpWindowPos->cx &= 0xFFFE;
		if ((lpWindowPos->cx != lastXsize) || (lpWindowPos->cy != lastYsize)) {

			if (lpWindowPos->cx == lastXsize) lpWindowPos->cx = (int)(lpWindowPos->cy * m_aspectRatio);
			lpWindowPos->cx &= 0xFFFE;
			lpWindowPos->cy = (int)(lpWindowPos->cx /m_aspectRatio);
			lastXsize = lpWindowPos->cx;
			lastYsize = lpWindowPos->cy;

			Invalidate();
		}
	}

	return 0;
}

