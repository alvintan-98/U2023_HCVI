// PropOtherDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "cgemkalosDlg.h"
#include "PropOtherDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PropOtherDlg property page

IMPLEMENT_DYNCREATE(PropOtherDlg, CPropertyPage)

PropOtherDlg::PropOtherDlg() : CPropertyPage(PropOtherDlg::IDD)
{
	//{{AFX_DATA_INIT(PropOtherDlg)
	m_iUseSpool = -1;
	m_uiMaxSpoolTransmit = 0;
	m_bOverwriteSpool = FALSE;
	m_bWBitS6 = FALSE;
	m_bEvtAnnot = FALSE;
	m_bWBitS5 = FALSE;
	m_iDateTime12Byte = -1;
	//}}AFX_DATA_INIT

    cgemkalosDlg* pMainDlg = (cgemkalosDlg*)AfxGetApp()->GetMainWnd();
    m_pGem = &(pMainDlg->getGEM());

    memset(&m_OriginalData, 0, sizeof(m_OriginalData));
}

PropOtherDlg::~PropOtherDlg()
{
}

void PropOtherDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PropOtherDlg)
	DDX_Radio(pDX, IDC_RADIO_USE_SPOOL, m_iUseSpool);
	DDX_Text(pDX, IDC_EDIT_MAX_SPOOL_TRANSMIT, m_uiMaxSpoolTransmit);
	DDV_MinMaxUInt(pDX, m_uiMaxSpoolTransmit, 0, 65535);
	DDX_Check(pDX, IDC_CHECK_OVERWRITE_SPOOL, m_bOverwriteSpool);
	DDX_Check(pDX, IDC_CHECK_EVT_WBIT, m_bWBitS6);
	DDX_Check(pDX, IDC_CHECK_EVT_ANNOTATED, m_bEvtAnnot);
	DDX_Check(pDX, IDC_CHECK_ALARM_WBIT, m_bWBitS5);
	DDX_Radio(pDX, IDC_RADIO_DT12, m_iDateTime12Byte);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PropOtherDlg, CPropertyPage)
	//{{AFX_MSG_MAP(PropOtherDlg)
	ON_BN_CLICKED(IDC_RADIO_USE_SPOOL, OnRadioUseSpool)
	ON_BN_CLICKED(IDC_RADIO_DISABLE_SPOOL, OnRadioDisableSpool)
	ON_EN_CHANGE(IDC_EDIT_MAX_SPOOL_TRANSMIT, OnChangeEditMaxSpoolTransmit)
	ON_BN_CLICKED(IDC_CHECK_OVERWRITE_SPOOL, OnCheckOverwriteSpool)
	ON_BN_CLICKED(IDC_CHECK_EVT_WBIT, OnCheckEvtWbit)
	ON_BN_CLICKED(IDC_CHECK_EVT_ANNOTATED, OnCheckEvtAnnotated)
	ON_BN_CLICKED(IDC_CHECK_ALARM_WBIT, OnCheckAlarmWbit)
	ON_BN_CLICKED(IDC_RADIO_DT12, OnRadioDt12)
	ON_BN_CLICKED(IDC_RADIO_DT16, OnRadioDt16)
	ON_EN_CHANGE(IDC_EDIT_LOGFILE_SIZE, OnChangeEditLogfileSize)
	ON_BN_CLICKED(IDC_CHECK_LOGAPPEND, OnCheckLogappend)
	ON_BN_CLICKED(IDC_CHECK_LOG_TO_FILE, OnCheckLogToFile)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PropOtherDlg message handlers

BOOL PropOtherDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	initControls();
    
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void PropOtherDlg::initControls()
{
    try
    {
        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemConfigSpool", 
            &m_OriginalData.m_bConfigSpool);

        if (m_OriginalData.m_bConfigSpool)
        {
            m_iUseSpool = 0;
        }
        else
        {
            m_iUseSpool = 1;
        }

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemMaxSpoolTransmit", 
            &m_OriginalData.m_uiMaxSpoolTransmit);

        m_uiMaxSpoolTransmit = m_OriginalData.m_uiMaxSpoolTransmit;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemOverwriteSpool", 
            &m_OriginalData.m_bOverWriteSpool);

        m_bOverwriteSpool = m_OriginalData.m_bOverWriteSpool;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemWBitS6", 
            &m_OriginalData.m_bWBitS6);

        m_bWBitS6 = m_OriginalData.m_bWBitS6;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemReportType", 
            &m_OriginalData.m_bEvtAnnot);

        m_bEvtAnnot = m_OriginalData.m_bEvtAnnot;
        

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemWBitS5", 
            &m_OriginalData.m_bWBitS5);

        m_bWBitS5 = m_OriginalData.m_bWBitS5;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemDateTimeFormat", 
            &m_OriginalData.m_bDateTime12Byte);

        if (m_OriginalData.m_bDateTime12Byte == 0)
        {
            m_iDateTime12Byte = 0;
        }
        else
        {
            m_iDateTime12Byte = 1;
        }

        //---------------------------------------------------------------------
        m_pGem->getVarValue("LogFileSize", 
            &m_OriginalData.m_uiLogFileSize);
    
        //m_uiLogFileSize = m_OriginalData.m_uiLogFileSize;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("LogToFile", 
            &m_OriginalData.m_bLogToFile);
    
        //m_bLogToFile = m_OriginalData.m_bLogToFile;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("LogAppend", 
            &m_OriginalData.m_bLogAppend);
    
        //m_bLogAppend = m_OriginalData.m_bLogAppend;

        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& E) 
    {
        m_pGem->getLog()->add(PrgError, "PROPO", E.what());
    }
}

void PropOtherDlg::OnRadioUseSpool() 
{
	if(m_iUseSpool == 1)
    {
        m_UserData.m_bConfigSpool = TRUE;
        SetModified(TRUE);
    }
}

void PropOtherDlg::OnRadioDisableSpool() 
{
	if(m_iUseSpool == 0)
    {
        m_UserData.m_bConfigSpool = FALSE;
        SetModified(TRUE);
    }
}

void PropOtherDlg::OnChangeEditMaxSpoolTransmit() 
{
    SetModified(TRUE);	
}

void PropOtherDlg::OnCheckOverwriteSpool() 
{
    UpdateData(TRUE);
	
    m_UserData.m_bOverWriteSpool = m_bOverwriteSpool;
    SetModified(TRUE);	
}

void PropOtherDlg::OnCheckEvtWbit() 
{
    UpdateData(TRUE);

    m_UserData.m_bWBitS6 = m_bWBitS6;
    SetModified(TRUE);	
}

void PropOtherDlg::OnCheckEvtAnnotated() 
{
    UpdateData(TRUE);

    m_UserData.m_bEvtAnnot = m_bEvtAnnot;
    SetModified(TRUE);		
}

void PropOtherDlg::OnCheckAlarmWbit() 
{
    UpdateData(TRUE);

    m_UserData.m_bWBitS5 = m_bWBitS5;
    SetModified(TRUE);	
}

void PropOtherDlg::OnRadioDt12() 
{
    if(m_iDateTime12Byte == 1)
    {
        m_UserData.m_bDateTime12Byte = FALSE;
        SetModified(TRUE);
    }
}

void PropOtherDlg::OnRadioDt16() 
{
	if(m_iDateTime12Byte == 0)
    {
        m_UserData.m_bDateTime12Byte = TRUE;
        SetModified(TRUE);
    }
}

void PropOtherDlg::OnChangeEditLogfileSize() 
{
    SetModified(TRUE);
}

void PropOtherDlg::OnCheckLogappend() 
{
    UpdateData(TRUE);

	//m_UserData.m_bLogAppend = m_bLogAppend;
    SetModified(TRUE);	
}

void PropOtherDlg::OnCheckLogToFile() 
{
    UpdateData(TRUE);

    //m_UserData.m_bLogToFile = m_bLogToFile;
    SetModified(TRUE);	
}

BOOL PropOtherDlg::OnApply() 
{
    CWnd* pWin = GetParent();
	CWnd* pButton =  pWin->GetDlgItem(ID_APPLY_NOW);
    ASSERT(pButton);
    
    if (pButton->IsWindowEnabled())
	{
        UpdateData(TRUE);
		m_UserData.m_uiMaxSpoolTransmit = m_uiMaxSpoolTransmit;
        //m_UserData.m_uiLogFileSize = m_uiLogFileSize;

        try
        {
		    if (m_UserData.m_bConfigSpool != m_OriginalData.m_bConfigSpool)
		    {
                m_pGem->setVarValue("GemConfigSpool", &m_UserData.m_bConfigSpool);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'GemConfigSpool' variable to '%u'", 
                    m_UserData.m_bConfigSpool);

			    m_OriginalData.m_bConfigSpool = m_UserData.m_bConfigSpool;
		    }

            if (m_UserData.m_uiMaxSpoolTransmit != m_OriginalData.m_uiMaxSpoolTransmit)
		    {
                m_pGem->setVarValue("GemMaxSpoolTransmit", &m_UserData.m_uiMaxSpoolTransmit);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'GemMaxSpoolTransmit' variable to '%u'", 
                    m_UserData.m_uiMaxSpoolTransmit);

			    m_OriginalData.m_uiMaxSpoolTransmit = m_UserData.m_uiMaxSpoolTransmit;
		    }

            if (m_UserData.m_bOverWriteSpool != m_OriginalData.m_bOverWriteSpool)
		    {
                m_pGem->setVarValue("GemOverwriteSpool", &m_UserData.m_bOverWriteSpool);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'GemOverwriteSpool' variable to '%u'", 
                    m_UserData.m_bOverWriteSpool);

			    m_OriginalData.m_bOverWriteSpool = m_UserData.m_bOverWriteSpool;
		    }

            if (m_UserData.m_bWBitS6 != m_OriginalData.m_bWBitS6)
		    {
                m_pGem->setVarValue("GemWBitS6", &m_UserData.m_bWBitS6);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'GemWBitS6' variable to '%u'", 
                    m_UserData.m_bWBitS6);

			    m_OriginalData.m_bWBitS6 = m_UserData.m_bWBitS6;
		    }

            if (m_UserData.m_bEvtAnnot != m_OriginalData.m_bEvtAnnot)
		    {
                m_pGem->setVarValue("GemReportType", &m_UserData.m_bEvtAnnot);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'GemReportType' variable to '%u'", 
                    m_UserData.m_bEvtAnnot);

			    m_OriginalData.m_bEvtAnnot = m_UserData.m_bEvtAnnot;
		    }

            if (m_UserData.m_bWBitS5 != m_OriginalData.m_bWBitS5)
		    {
                m_pGem->setVarValue("GemWBitS5", &m_UserData.m_bWBitS5);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'GemWBitS5' variable to '%u'", 
                    m_UserData.m_bWBitS5);

			    m_OriginalData.m_bWBitS5 = m_UserData.m_bWBitS5;
		    }

            if (m_UserData.m_bDateTime12Byte != m_OriginalData.m_bDateTime12Byte)
		    {
                m_pGem->setVarValue("GemDateTimeFormat", &m_UserData.m_bDateTime12Byte);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'GemDateTimeFormat' variable to '%u'", 
                    m_UserData.m_bDateTime12Byte);

			    m_OriginalData.m_bDateTime12Byte = m_UserData.m_bDateTime12Byte;
		    }

            if (m_UserData.m_uiLogFileSize != m_OriginalData.m_uiLogFileSize)
		    {
                m_pGem->setVarValue("LogFileSize", &m_UserData.m_uiLogFileSize);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'LogFileSize' variable to '%u'", 
                    m_UserData.m_uiLogFileSize);

			    m_OriginalData.m_uiLogFileSize = m_UserData.m_uiLogFileSize;
		    }

            if (m_UserData.m_bLogToFile != m_OriginalData.m_bLogToFile)
		    {
                m_pGem->setVarValue("LogToFile", &m_UserData.m_bLogToFile);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'LogToFile' variable to '%u'", 
                    m_UserData.m_bLogToFile);

			    m_OriginalData.m_bLogToFile = m_UserData.m_bLogToFile;
		    }

            if (m_UserData.m_bLogAppend != m_OriginalData.m_bLogAppend)
		    {
                m_pGem->setVarValue("LogAppend", &m_UserData.m_bLogAppend);
                m_pGem->getLog()->add(DiagL03, "PROPO", 
                    "Operator changed 'LogAppend' variable to '%u'", 
                    m_UserData.m_bLogAppend);

			    m_OriginalData.m_bLogAppend = m_UserData.m_bLogAppend;
		    }
        }
        catch (CGEMErr& E) 
        {
            m_pGem->getLog()->add(PrgError, "PROPO", E.what());
        }
	}
	
	return CPropertyPage::OnApply();
}
