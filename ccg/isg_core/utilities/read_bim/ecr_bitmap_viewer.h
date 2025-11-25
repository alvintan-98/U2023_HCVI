#if !defined(AFX_ECR_BITMAP_VIEWER_H__6E48D6E4_C799_4ECA_B558_FCDF36401FFA__INCLUDED_)
#define AFX_ECR_BITMAP_VIEWER_H__6E48D6E4_C799_4ECA_B558_FCDF36401FFA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ecr_bitmap_viewer.h : header file
//
// This is the only class and file that uses GDI+
// so keep seperate from all other code, this way
// the DEBUG_NEW macro works for this other code.
//
// What to include for GDI+?
#include <gdiplus.h>				// Base include
using namespace Gdiplus;			// The "umbella"
#pragma comment(lib, "gdiplus.lib")	// The GDI+ binary



/////////////////////////////////////////////////////////////////////////////
// ecr_bitmap_viewer dialog

class ecr_bitmap_viewer : public CDialog
{
// Construction
public:
	ecr_bitmap_viewer(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(ecr_bitmap_viewer)
	enum { IDD = IDD_DIALOG1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(ecr_bitmap_viewer)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	bool showEcr(const char *title, int wordWidth, int wordHeight, int bitsPerWord, int colorBits, void *bmpData);

protected:
	ULONG_PTR m_gdiplusToken;

	BITMAPINFO * m_ecrBmapInfo;
    Bitmap* m_pMemBitmap;
	Image* m_BmpThumbnail;
	CachedBitmap* m_pCachedBitmap;
	Bitmap *tmp_bm;

	bool m_quickZoom;
	Rect m_Zview;
	Rect *m_QuickView;
	double m_aspectRatio;
	bool m_changingSize;


	// Generated message map functions
	//{{AFX_MSG(ecr_bitmap_viewer)
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg int OnWindowPosChanging(LPWINDOWPOS lpWindowPos);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ECR_BITMAP_VIEWER_H__6E48D6E4_C799_4ECA_B558_FCDF36401FFA__INCLUDED_)
