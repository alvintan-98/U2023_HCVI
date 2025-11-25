// fbm_display.cpp : implementation file
//

#include "stdafx.h"
#include "read_bim.h"
#include "fbm_display.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// fbm_display dialog


fbm_display::fbm_display(CWnd* pParent /*=NULL*/)
	: CDialog(fbm_display::IDD, pParent)
{
	//{{AFX_DATA_INIT(fbm_display)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void fbm_display::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(fbm_display)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(fbm_display, CDialog)
	//{{AFX_MSG_MAP(fbm_display)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// fbm_display message handlers
