// PPEditDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "cgemkalosDlg.h"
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
	DDX_Text(pDX, IDC_EDIT_KALOS_PROJECT, m_sProject);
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

        cgemkalosDlg* pMainDlg = (cgemkalosDlg*)AfxGetApp()->GetMainWnd();
        EquipCntl& equipCntl = pMainDlg->getGEM(); 

        CWnd* pWnd = GetDlgItem(IDC_EDIT_PPNAME);
		pWnd->EnableWindow(FALSE);
		
        CFile ppFile;
        CFileException e;
       
		if(ppFile.Open((CString)equipCntl.getPPDir() + "/" + m_sPPID,	
            CFile::modeReadWrite, &e))
		{
			DWORD dwLength = ppFile.GetLength();

			CString strFileContent;
			CString strPrgSelection;
			CString strFileName;

			ppFile.Read(strFileContent.GetBufferSetLength(dwLength), 
                dwLength);
			int pos = strFileContent.Find(";",0);

			strFileName = strFileContent.Left(pos);
			strPrgSelection = strFileContent.Mid(pos+1);

			m_sProject = strFileName;
            
            updatePrograms();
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
                AfxMessageBox("Please select a valid program from the programs' list.");
            }
        }
        else
        {
            AfxMessageBox("Please select a valid project file.");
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

	char szFilter[] = "Kalos Project Files (*.kpj)|*.kpj|All Files(*.*)|*.*|";

	CFileDialog dlg(TRUE,"kpj","" ,
					OFN_EXPLORER | 
					OFN_HIDEREADONLY, szFilter);
	
	if (dlg.DoModal()==IDOK)
    {
        m_sProject = dlg.GetPathName();
        if(!m_sProject.IsEmpty())
        {
            updatePrograms();
        }
    }
	UpdateData(FALSE);		
}

void PPEditDlg::updatePrograms()
{
	char* pszSections = new char[MAX_KPJ_SECTION_STR_LEN];
	if (processKPJ(m_sProject.GetBuffer(m_sProject.GetLength() + 1), 
        pszSections))
    {
		m_wndPrg.ResetContent();
		char* pszToken = pszSections;
		while (*pszToken != '\0')
		{
			m_wndPrg.AddString(pszToken);
			pszToken += strlen(pszToken) + 1;	
		}
    }
    else
    {
        CString sMsg;
        sMsg.Format("Error while reading the content of '%s' process program", m_sPPID);

        AfxMessageBox(sMsg);
    }
    delete[] pszSections;
}



bool PPEditDlg::processKPJ(const char* pszFileName, char* pszSection)
{   
    bool bRet = false;
    if (pszSection)
    {
    
	    char drive[4]; 
        char dir[_MAX_FNAME];
        char fname[_MAX_FNAME];
        char ext[_MAX_FNAME];
        char full[_MAX_PATH];

	    _splitpath(pszFileName, drive, dir, fname, ext);
	    if (strcmp(ext, ".kpj") == 0)
	    {
            if( _fullpath( full, pszFileName, _MAX_PATH ) != NULL )
	        {
	            //  interpret kpj as an INI file
	            if ((GetPrivateProfileSectionNames(pszSection, 
                        MAX_KPJ_SECTION_STR_LEN - 1, full)) != 0)
	            {
		            bRet = true;
	            }
            }
        }
    }
	return bRet;
}
