// PPEditDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemasl.h"
#include "cgemaslDlg.h"
#include "PPEditDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PPEditDlg dialog


PPEditDlg::PPEditDlg(CWnd* pParent /*=NULL*/)
	: CDialog(PPEditDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(PPEditDlg)
	m_sProject = _T("");
	m_sPPID = _T("");
	m_sPrg = _T("");
	//}}AFX_DATA_INIT

    m_bMode = true;
}


void PPEditDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PPEditDlg)
	DDX_Control(pDX, IDC_LIST_PROGRAM, m_wndPrg);
	DDX_Text(pDX, IDC_EDIT_ASL_PROJECT, m_sProject);
	DDX_Text(pDX, IDC_EDIT_PPNAME, m_sPPID);
	DDX_LBString(pDX, IDC_LIST_PROGRAM, m_sPrg);
	//}}AFX_DATA_MAP
}

void PPEditDlg::setEditorMode(bool bNew)
{
    //true - new process program, 
    //false - edit existing process program
    m_bMode = bNew;
}

BEGIN_MESSAGE_MAP(PPEditDlg, CDialog)
	//{{AFX_MSG_MAP(PPEditDlg)
	ON_BN_CLICKED(IDC_BUTTON_BROWSE, OnButtonBrowse)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PPEditDlg message handlers

BOOL PPEditDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	//m_bMode == true -> New Process Program
	//m_bMode == false -> Edit Process Program
	if (m_bMode)
	{
        SetWindowText("Create new Process Program");
    }
    else
    {
        CString sCaption;
        sCaption.Format("Edit %s Process Program", m_sPPID);

        SetWindowText(sCaption);

        cgemaslDlg* pMainDlg = (cgemaslDlg*)AfxGetApp()->GetMainWnd();
        EquipCntl& equipCntl = pMainDlg->getGEM(); 

        CWnd* pWnd = GetDlgItem(IDC_EDIT_PPNAME);
		pWnd->EnableWindow(FALSE);
		
        CFile ppFile;
        CFileException e;
       
		if(ppFile.Open((CString)equipCntl.getPPDir() + "/" + m_sPPID,	
            CFile::modeReadWrite, &e))
		{
			DWORD dwLength = (DWORD)ppFile.GetLength();

			CString strFileContent;
			CString strPrgSelection;
			CString strFileName;

			ppFile.Read(strFileContent.GetBufferSetLength(dwLength), 
                dwLength);
			int pos = strFileContent.Find(";",0);

			strFileName = strFileContent.Left(pos);
			strPrgSelection = strFileContent.Mid(pos+1);

			m_sProject = strFileName;
            
            updateLimitsets();
            m_wndPrg.SelectString(-1, strPrgSelection);
		}
        else
        {
            equipCntl.getLog()->add(PrgError, "PPEDLG", 
                "Unable to open process program file '%s'", m_sPPID);
        }
	}
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void PPEditDlg::OnOK() 
{
    UpdateData(TRUE);

    if (!m_sPPID.IsEmpty())
    {
        if (!m_sProject.IsEmpty())
        {
            if(!m_sPrg.IsEmpty())
            {
                CDialog::OnOK();
            }
            else
            {
                AfxMessageBox("Please select a valid limitset name from the list.");
            }
        }
        else
        {
            AfxMessageBox("Please select a valid ASL project file file.");
        }
    }
    else
    {
        AfxMessageBox("Please select a valid PPID.");
    }
}

void PPEditDlg::OnButtonBrowse() 
{
    UpdateData(TRUE);
	CFile file;
	CFileException excp;

	CString strFolderPath;

	char szFilter[] = "ASL Project Files (*.prg)|*.prg|All Files(*.*)|*.*|";

	CFileDialog dlg(TRUE,"prg","" ,
					OFN_EXPLORER | 
					OFN_HIDEREADONLY, szFilter);
	
	if (dlg.DoModal()==IDOK)
    {
        m_sProject = dlg.GetPathName();
        if(!m_sProject.IsEmpty())
        {
            updateLimitsets();
        }
    }
	UpdateData(FALSE);		
}

void PPEditDlg::updateLimitsets()
{
	std::list<std::string> lstLimits;

	if (processPRG(m_sProject.GetBuffer(m_sProject.GetLength() + 1), 
        lstLimits))
    {
		m_wndPrg.ResetContent();
		
		std::list<std::string>::iterator iter;
		for (iter = lstLimits.begin(); iter != lstLimits.end(); ++iter)
		{
			m_wndPrg.AddString((*iter).c_str());
		}	
    }
    else
    {
        CString sMsg;
        sMsg.Format("Error while reading the content of '%s' process program", m_sPPID);

        AfxMessageBox(sMsg);
    }
}



bool PPEditDlg::processPRG(const char* pszFileName, 
						   std::list<std::string>& lstLimits)
{   
    bool bRet = false;

	cgemaslDlg* pMainDlg = (cgemaslDlg*)AfxGetApp()->GetMainWnd();
    EquipCntl& equipCntl = pMainDlg->getGEM(); 

	RC2Asl* pRC2Asl = (RC2Asl*)equipCntl.getRC2();
		
	if(pRC2Asl->getASLCtrl()->IsProgramValid(pszFileName))
    {
        for (int i = 0; i < pRC2Asl->getASLCtrl()->m_pStrArray->GetSize(); ++i)
        {
            CString sCurrentLimitSet = pRC2Asl->getASLCtrl()->m_pStrArray->GetAt(i);
            lstLimits.push_back((const char*)sCurrentLimitSet);
        }
		
		bRet = true;
    }
    
	return bRet;
}
