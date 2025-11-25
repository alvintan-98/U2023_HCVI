//-----------------------------------------------------------------------------
//
//  Workfile:       LogOptionsDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/4/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation file.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/4/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "fasim2.h"
#include "LogOptionsDlg.h"
#include "SessionLogDlg.h"

#include "fasimDef.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFasim2App theApp;

/////////////////////////////////////////////////////////////////////////////
// CLogOptionsDlg dialog


CLogOptionsDlg::CLogOptionsDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLogOptionsDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLogOptionsDlg)
	m_checkDI01 = FALSE;
	m_checkDI03 = FALSE;
	m_checkDI04 = FALSE;
	m_checkDI06 = FALSE;
	m_checkDI07 = FALSE;
	m_checkDI08 = FALSE;
	m_checkDI09 = FALSE;
	m_checkINFO = FALSE;
	m_checkPERR = FALSE;
	m_checkDate = FALSE;
	m_checkFrom = FALSE;
	m_checkTime = FALSE;
	m_checkType = FALSE;
	m_nLogMaxSize = 0;
	//}}AFX_DATA_INIT
    //m_CustomColors = NULL;

    m_pParent = pParent;    //SessionLogDlg;
}


void CLogOptionsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLogOptionsDlg)
	DDX_Check(pDX, IDC_CHECK_DI01, m_checkDI01);
	DDX_Check(pDX, IDC_CHECK_DI03, m_checkDI03);
	DDX_Check(pDX, IDC_CHECK_DI04, m_checkDI04);
	DDX_Check(pDX, IDC_CHECK_DI06, m_checkDI06);
	DDX_Check(pDX, IDC_CHECK_DI07, m_checkDI07);
	DDX_Check(pDX, IDC_CHECK_DI08, m_checkDI08);
	DDX_Check(pDX, IDC_CHECK_DI09, m_checkDI09);
	DDX_Check(pDX, IDC_CHECK_INFO, m_checkINFO);
	DDX_Check(pDX, IDC_CHECK_PERR, m_checkPERR);
	DDX_Check(pDX, IDC_CHECK_DATE, m_checkDate);
	DDX_Check(pDX, IDC_CHECK_FROM, m_checkFrom);
	DDX_Check(pDX, IDC_CHECK_TIME, m_checkTime);
	DDX_Check(pDX, IDC_CHECK_TYPE, m_checkType);
	DDX_Text(pDX, IDC_EDIT_LOG_MAX_SIZE, m_nLogMaxSize);
	DDV_MinMaxInt(pDX, m_nLogMaxSize, 64, 131072);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLogOptionsDlg, CDialog)
	//{{AFX_MSG_MAP(CLogOptionsDlg)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_STATIC_INFO_C, OnStaticInfoC)
    ON_WM_PAINT()
	ON_BN_CLICKED(IDC_STATIC_PERR_C, OnStaticPerrC)
	ON_BN_CLICKED(IDC_STATIC_BG_C, OnStaticBgC)
	ON_BN_CLICKED(IDC_STATIC_DI01_C, OnStaticDi01C)
	ON_BN_CLICKED(IDC_STATIC_DI03_C, OnStaticDi03C)
	ON_BN_CLICKED(IDC_STATIC_DI04_C, OnStaticDi04C)
	ON_BN_CLICKED(IDC_STATIC_DI06_C, OnStaticDi06C)
	ON_BN_CLICKED(IDC_STATIC_DI07_C, OnStaticDi07C)
	ON_BN_CLICKED(IDC_STATIC_DI08_C, OnStaticDi08C)
	ON_BN_CLICKED(IDC_STATIC_DI09_C, OnStaticDi09C)
	ON_BN_CLICKED(IDC_CHECK_DATE, OnCheckDate)
	ON_BN_CLICKED(IDC_CHECK_TIME, OnCheckTime)
	ON_BN_CLICKED(IDC_CHECK_FROM, OnCheckFrom)
	ON_BN_CLICKED(IDC_CHECK_TYPE, OnCheckType)
	ON_BN_CLICKED(IDC_CHECK_DI01, OnCheckDi01)
	ON_BN_CLICKED(IDC_CHECK_DI03, OnCheckDi03)
	ON_BN_CLICKED(IDC_CHECK_DI04, OnCheckDi04)
	ON_BN_CLICKED(IDC_CHECK_DI06, OnCheckDi06)
	ON_BN_CLICKED(IDC_CHECK_DI07, OnCheckDi07)
	ON_BN_CLICKED(IDC_CHECK_DI08, OnCheckDi08)
	ON_BN_CLICKED(IDC_CHECK_DI09, OnCheckDi09)
	ON_BN_CLICKED(IDC_CHECK_INFO, OnCheckInfo)
	ON_BN_CLICKED(IDC_CHECK_PERR, OnCheckPerr)
	ON_EN_UPDATE(IDC_EDIT_LOG_MAX_SIZE, OnUpdateEditLogMaxSize)
	ON_BN_CLICKED(IDC_STATIC_FONT, OnStaticFont)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLogOptionsDlg message handlers


BOOL CLogOptionsDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
    m_bIndex = false;
    m_nLogTypeStaticID = -1;
    
    m_uiLogFormChanged = LOG_FORMAT_NOT_CHANGED;
    m_CustomColors = NULL;

    SetDlgItemText(IDC_STATIC_FONT, 
        ((CSessionLogDlg*)m_pParent)->m_pCharFormat->szFaceName);
	//
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLogOptionsDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	DrawTick(&dc);
	// Do not call CDialog::OnPaint() for painting messages
}


HBRUSH CLogOptionsDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
    COLORREF rColor = 0;
    int iCtlID = pWnd->GetDlgCtrlID();
    switch (iCtlID)
    {
    case IDC_STATIC_BG_C:
        rColor = theApp.GetLogBgColor();
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_INFO_C:
        rColor = theApp.GetLogltColor(Info);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_PERR_C:
        rColor = theApp.GetLogltColor(PrgError);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_DI01_C:
        rColor = theApp.GetLogltColor(DiagL01);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_DI03_C:
        rColor = theApp.GetLogltColor(DiagL03);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_DI04_C:
        rColor = theApp.GetLogltColor(DiagL04);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_DI06_C:
        rColor = theApp.GetLogltColor(DiagL06);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_DI07_C:
        rColor = theApp.GetLogltColor(DiagL07);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_DI08_C:
        rColor = theApp.GetLogltColor(DiagL08);
        pDC->SetBkColor(rColor);
        break;
    case IDC_STATIC_DI09_C:
        rColor = theApp.GetLogltColor(DiagL09);
        pDC->SetBkColor(rColor);
        break;
    }
 	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}


void CLogOptionsDlg::OnStaticBgC() 
{
    m_CurColorBk = theApp.GetLogBgColor();
    m_nLogTypeStaticID = IDC_STATIC_BG_C;
    m_bIndex = true;
    if (SelectBgColor())
    {
        RedrawWindow();
    }
    
    m_bIndex = false;
    Invalidate();
}


void CLogOptionsDlg::OnStaticInfoC() 
{
    m_nLogTypeStaticID = IDC_STATIC_INFO_C;
    SelectLogltColor(Info);
}

void CLogOptionsDlg::OnStaticPerrC() 
{
    m_nLogTypeStaticID = IDC_STATIC_PERR_C;
    SelectLogltColor(PrgError);
}

void CLogOptionsDlg::OnStaticDi01C() 
{
    m_nLogTypeStaticID = IDC_STATIC_DI01_C;
    SelectLogltColor(DiagL01);
}

void CLogOptionsDlg::OnStaticDi03C() 
{
    m_nLogTypeStaticID = IDC_STATIC_DI03_C;
    SelectLogltColor(DiagL03);
}

void CLogOptionsDlg::OnStaticDi04C() 
{
    m_nLogTypeStaticID = IDC_STATIC_DI04_C;
    SelectLogltColor(DiagL04);
}

void CLogOptionsDlg::OnStaticDi06C() 
{
    m_nLogTypeStaticID = IDC_STATIC_DI06_C;
    SelectLogltColor(DiagL06);
}

void CLogOptionsDlg::OnStaticDi07C() 
{
    m_nLogTypeStaticID = IDC_STATIC_DI07_C;
    SelectLogltColor(DiagL07);
}

void CLogOptionsDlg::OnStaticDi08C() 
{
    m_nLogTypeStaticID = IDC_STATIC_DI08_C;
    SelectLogltColor(DiagL08);
}

void CLogOptionsDlg::OnStaticDi09C() 
{
    m_nLogTypeStaticID = IDC_STATIC_DI09_C;
    SelectLogltColor(DiagL09);
}


//////////////////////////////////////////////////////////////////////////

void CLogOptionsDlg::DrawTick(CPaintDC* pDC)
{
    if (!m_bIndex)
        return;

    int nWidth = 3;
    CPen    aPen;
    aPen.CreatePen(PS_SOLID, nWidth, m_CurColorBk);
    CPen* pOldPen = pDC->SelectObject(&aPen);

    CStatic* pStatic = (CStatic*)GetDlgItem(m_nLogTypeStaticID);
    CRect rectS;
    pStatic->GetWindowRect(rectS);
    ScreenToClient(rectS);

    CPoint  pointStart(rectS.right + 4, (rectS.top + rectS.bottom)/2);
    CPoint  pointNext(pointStart.x + nWidth, pointStart.y);
    CPoint  pointMiddle(rectS.right + 8, rectS.bottom - 4);
    CPoint  pointEnd(rectS.right + 12, rectS.top);

    pDC->MoveTo(pointStart);
    pDC->LineTo(pointNext);
    pDC->LineTo(pointMiddle);
    pDC->LineTo(pointEnd);

    pDC->SelectObject(pOldPen);
}


//Show color box and let user select color
BOOL CLogOptionsDlg::SelectBgColor()
{
	BOOL ret = FALSE;
	CColorDialog *dlg = new CColorDialog;

	if(dlg)
	{
		//Set flags, init color
		dlg->m_cc.Flags |= CC_RGBINIT | CC_FULLOPEN;
        COLORREF rColor = theApp.GetLogBgColor();
		dlg->m_cc.rgbResult = rColor;
	    if(m_CustomColors != NULL)
		    dlg->m_cc.lpCustColors = m_CustomColors;

		if(dlg->DoModal() == IDOK)
		{
			TRACE(_T("User selected color: 0x%06x\n"), dlg->GetColor());
			COLORREF rNewColor = dlg->GetColor();
            if(rNewColor != rColor)
			{
                m_CustomColors = &rNewColor;
                theApp.SetLogBgColor(rNewColor);
                m_uiLogFormChanged |= LOG_BGCOLOR;
				ret = TRUE;
			}
		}
	}

	delete dlg;
	return ret;
}


void CLogOptionsDlg::SelectLogltColor(LogType lt) 
{
    m_CurColorBk = theApp.GetLogltColor(lt);//Info);
    m_bIndex = true;
    if (SelectltColor(lt))
    {
        RedrawWindow();
    }
    
    m_bIndex = false;
    Invalidate();
}

//Show color box and let user select color
BOOL CLogOptionsDlg::SelectltColor(LogType lt)
{
	BOOL ret = FALSE;
	CColorDialog *dlg = new CColorDialog;

	if(dlg)
	{
		//Set flags, init color
		dlg->m_cc.Flags |= CC_RGBINIT | CC_FULLOPEN;
        COLORREF rColor = theApp.GetLogltColor(lt);
		dlg->m_cc.rgbResult = rColor;
	    if(m_CustomColors != NULL)
		    dlg->m_cc.lpCustColors = m_CustomColors;

		if(dlg->DoModal() == IDOK)
		{
			TRACE(_T("User selected color: %0x6x\n"), dlg->GetColor());
			COLORREF rNewColor = dlg->GetColor();
            if(rNewColor != rColor)
			{
                m_CustomColors = &rNewColor;
                theApp.SetLogltColor(lt, rNewColor);
                m_uiLogFormChanged |= LOG_FGCOLOR;
				ret = TRUE;
			}
		}
	}

	delete dlg;
	return ret;
}

void CLogOptionsDlg::OnCheckDate() 
{
	m_uiLogFormChanged |= LOG_PREFIX;
}

void CLogOptionsDlg::OnCheckTime() 
{
    m_uiLogFormChanged |= LOG_PREFIX;
}

void CLogOptionsDlg::OnCheckFrom() 
{
    m_uiLogFormChanged |= LOG_PREFIX;
}

void CLogOptionsDlg::OnCheckType() 
{
    m_uiLogFormChanged |= LOG_PREFIX;
}



void CLogOptionsDlg::OnUpdateEditLogMaxSize() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_UPDATE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
    m_uiLogFormChanged = LOG_COMMON_CFG;
}


void CLogOptionsDlg::OnStaticFont() 
{
    if (((CSessionLogDlg*)m_pParent)->SetLogCharFormat())
    {
        char szFaceName [LF_FACESIZE];
        strcpy(szFaceName, ((CSessionLogDlg*)m_pParent)->m_pCharFormat->szFaceName);
        SetDlgItemText(IDC_STATIC_FONT, szFaceName);
        //((CSessionLogDlg*)m_pParent)->m_pCharFormat->szFaceName);

        m_uiLogFormChanged = LOG_CHARFORMAT;
    }
}


void CLogOptionsDlg::OnCheckInfo() 
{
    m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckPerr() 
{
    m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckDi01() 
{
    m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckDi03() 
{
	m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckDi04() 
{
    m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckDi06() 
{
    m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckDi07() 
{
	m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckDi08() 
{
	m_uiLogFormChanged |= LOG_FILTER;
}

void CLogOptionsDlg::OnCheckDi09() 
{
	m_uiLogFormChanged |= LOG_FILTER;
}


