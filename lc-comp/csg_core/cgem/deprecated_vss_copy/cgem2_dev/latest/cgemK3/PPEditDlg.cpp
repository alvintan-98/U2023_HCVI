//-----------------------------------------------------------------------------
//
//  Workfile:       PPEditDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Program edit dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "PPEditDlg.h"
#include "K3PP.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(PPEditDlg, CDialog)
PPEditDlg::PPEditDlg(CWnd* pParent /*=NULL*/)
	: CDialog(PPEditDlg::IDD, pParent)
    , m_sPPID(_T(""))
    , m_sProject(_T(""))
    , m_sPrg(_T(""))
    , m_bNew(true)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);
    
    m_pDrv = pMainDlg->getGEM();
}

PPEditDlg::~PPEditDlg()
{
}

void PPEditDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_PPNAME, m_sPPID);
    DDV_MaxChars(pDX, m_sPPID, MAX_PPID);
    DDX_Text(pDX, IDC_EDIT_KALOS_PROJECT, m_sProject);
    DDX_LBString(pDX, IDC_LIST_PROGRAM, m_sPrg);
    DDX_Control(pDX, IDC_LIST_PROGRAM, m_wndPrg);
}


BEGIN_MESSAGE_MAP(PPEditDlg, CDialog)
    ON_BN_CLICKED(IDC_BUTTON_BROWSE, OnBnClickedButtonBrowse)
    ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()

BOOL PPEditDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    //m_bNew == true -> New Process Program
    //m_bNew == false -> Edit Process Program
    if (m_bNew)
    {
        SetWindowText("Create new Process Program");
    }
    else
    {
        CString sCaption;
        sCaption.Format("Edit Process Program: %s", m_sPPID);
        SetWindowText(sCaption);

        CWnd* pWnd = GetDlgItem(IDC_EDIT_PPNAME);
        pWnd->EnableWindow(FALSE);

        try
        {
            std::string sFileName;
            format(sFileName, "%s\\%s", m_pDrv->getPPDir(), m_sPPID);
            long lFileLen = File::getSize(sFileName.c_str());
            if (lFileLen)
            {
                File file(sFileName.c_str(), "rb");
                char* pBuf = new char[lFileLen + 1];
                file.read(pBuf, lFileLen, 1);
                pBuf[lFileLen] = '\0';

                K3PP pp(pBuf);
                m_sProject = pp.getProjectFile();
                CString sProgram = pp.getProgram();
                
                updatePrograms();
                m_wndPrg.SelectString(-1, sProgram);

                delete[] pBuf;
            }
            else
            {
                std::string sErrDesc;
                format(sErrDesc, "Unable to open Process Program file '%s'", 
                    m_sPPID);
                m_pDrv->onError("PPEDLG", sErrDesc.c_str());    
            }
        }
        catch(CGEMErr& GErr)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to open Process Program file '%s': %s", 
                m_sPPID, GErr.what());
            m_pDrv->onError("PPEDLG", sErrDesc.c_str());    
        }
    }

    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PPEditDlg::updatePrograms()
{
    char* pszSections = new char[MAX_KALOS_SECT];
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
        sMsg.Format("Error while reading the content of '%s'"
            " Process Program!", m_sPPID);
        AfxMessageBox(sMsg, MB_ICONERROR);
    }
    delete[] pszSections;
}

bool PPEditDlg::processKPJ(const char* pszFileName, char* pszSection)
{   
    bool bRet = false;
    if (pszSection)
    {
        char drive[4]; 
        char dir[_MAX_FNAME + 1];
        char fname[_MAX_FNAME + 1];
        char ext[_MAX_FNAME + 1];
        char full[_MAX_PATH + 1];

        _splitpath(pszFileName, drive, dir, fname, ext);
        if (strcmp(ext, ".kpj") == 0)
        {
            if( _fullpath( full, pszFileName, _MAX_PATH ) != NULL )
            {
                //  interpret kpj as an INI file
                if ((GetPrivateProfileSectionNames(pszSection, 
                    MAX_KALOS_SECT - 1, full)) != 0)
                {
                    bRet = true;
                }
            }
        }
    }
    return bRet;
}
void PPEditDlg::OnBnClickedButtonBrowse()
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

void PPEditDlg::OnBnClickedOk()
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
                AfxMessageBox("Please select a program"
                    " from the programs' list.");
            }
        }
        else
        {
            AfxMessageBox("Please select a valid project file.");
        }
    }
    else
    {
        AfxMessageBox("Please select a PPID.");
    }
}
