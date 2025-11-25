// fasim2Doc.cpp : implementation of the CFasim2Doc class
//

#include "stdafx.h"
#include "fasim2.h"

#include "fasim2Doc.h"
#include "MainFrm.h"

#include "strMisc.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFasim2Doc

IMPLEMENT_DYNCREATE(CFasim2Doc, CDocument)

BEGIN_MESSAGE_MAP(CFasim2Doc, CDocument)
	//{{AFX_MSG_MAP(CFasim2Doc)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFasim2Doc construction/destruction

CFasim2Doc::CFasim2Doc()
{
	// TODO: add one-time construction code here
	// determine default font for document

    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
    
    if ( ((CFasim2App*)AfxGetApp())->GetFlagNewEqDoc())
        m_pEqCfgData = pMainFrame->GetLastEqCfgData();
    else
        m_pEqCfgData = pMainFrame->CreateNewEquipment();
    
    m_bLoaded = false;
    m_pHostCfgItem = NULL;
    //m_pHostCfgItem is created in Serialize
}

CFasim2Doc::~CFasim2Doc()
{
    delete m_pEqCfgData;
    m_pEqCfgData = NULL;

    delete m_pHostCfgItem;
    m_pHostCfgItem = NULL;
}

BOOL CFasim2Doc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

    SetModifiedFlag(TRUE);
    CFasim2App* pApp = ((CFasim2App*)AfxGetApp());
    
    pApp->m_pOptions->SetModifiedFlag();
    
    // Add Equipment name to document title
    AddToTitle(m_pEqCfgData->GetEqName());

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CFasim2Doc serialization

void CFasim2Doc::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
	{
		// TODO: add storing code here
        //ar << 
        try
        {
            std::string sXMLContent;
            m_pHostCfgItem->getXMLAsString(sXMLContent);

            CFile* pFile = ar.GetFile();
            pFile->Write(sXMLContent.c_str(), sXMLContent.size());
        }
        catch(fah::FAHErr& Exc)
        {
            AfxMessageBox(Exc.what(), MB_OK | MB_ICONERROR);
        }
	}
	else
	{
        // TODO: add loading code here
        // ar >>
        m_bLoaded = true;
        
        CFile* pFile = ar.GetFile();
        CString szFilePath = pFile->GetFilePath();
        CString szFileName = pFile->GetFileName();
        szFileName.MakeUpper();

        if (szFileName.Find(".XML") >= 0)
        {
            bool bError = false;
            try
            {
                m_pHostCfgItem = new fah::HostCfgItem((LPCTSTR)szFilePath);
            }
            //catch(fah::FAHErr&)
            catch(fah::FAHErr Exc)
            {
                const char* pOrigin = Exc.what();
                AfxMessageBox(pOrigin, MB_OK | MB_ICONWARNING); //MB_ICONINFORMATION  
                bError = true;
                m_pEqCfgData->m_bCorrect = false;
            }
            if (!bError)
            {
                m_pEqCfgData->SetID( m_pHostCfgItem->getId() );
                m_pEqCfgData->SetNetAddress( m_pHostCfgItem->getNetAddress() );
                m_pEqCfgData->SetNetPort( m_pHostCfgItem->getNetPort() );
                m_pEqCfgData->SetSECSMsgBufferSize( m_pHostCfgItem->getSECSMsgBufferSize() );
                m_pEqCfgData->SetSECSMsgBufferCount( m_pHostCfgItem->getSECSMsgBufferCount() );
                m_pEqCfgData->SetT3Value( m_pHostCfgItem->getT3Value() );
                m_pEqCfgData->SetT5Value( m_pHostCfgItem->getT5Value() );
                m_pEqCfgData->SetT6Value( m_pHostCfgItem->getT6Value() );
                m_pEqCfgData->SetCAValue( m_pHostCfgItem->getCAValue() );

                m_pEqCfgData->SetEqName();
                m_pEqCfgData->m_bCorrect = true;
            }
        }
    }
}

//////////////////////////////////////////////////////////////////////////

// Create HostCfgItem object
fah::HostCfgItem* CFasim2Doc::CreateNewHostCfgItem()
{
    // Create HostCfgItem object
    fah::HostCfgParam aHostCfgParam;

    std::string strDeviceID;
    format(strDeviceID, "%u", m_pEqCfgData->GetID());
    aHostCfgParam.pszDeviceID = strDeviceID.c_str();

    std::string strNetAddress;
    format(strNetAddress, "%s", m_pEqCfgData->GetNetAddress());
    aHostCfgParam.pszNetAddress = strNetAddress.c_str();

    std::string strNetPort;
    format(strNetPort, "%u", m_pEqCfgData->GetNetPort());
    aHostCfgParam.pszNetPort = strNetPort.c_str();

    std::string strMsgBufSize;
    format(strMsgBufSize, "%u", m_pEqCfgData->GetSECSMsgBufferSize());
    aHostCfgParam.pszMsgBufSize = strMsgBufSize.c_str();

    std::string strMsgBufCount;
    format(strMsgBufCount, "%u", m_pEqCfgData->GetSECSMsgBufferCount());
    aHostCfgParam.pszMsgBufCount = strMsgBufCount.c_str();

    std::string strT3;
    format(strT3, "%u", m_pEqCfgData->GetT3Value());
    aHostCfgParam.pszT3 = strT3.c_str();

    std::string strT5;
    format(strT5, "%u", m_pEqCfgData->GetT5Value());
    aHostCfgParam.pszT5 = strT5.c_str();

    std::string strT6;
    format(strT6, "%u", m_pEqCfgData->GetT6Value());
    aHostCfgParam.pszT6 = strT6.c_str();

    std::string strCA;
    format(strCA, "%u", m_pEqCfgData->GetCAValue());
    aHostCfgParam.pszCA = strCA.c_str();

    fah::HostCfgItem* pHostCfgItem = new fah::HostCfgItem(aHostCfgParam);

    m_pHostCfgItem = pHostCfgItem;

    return pHostCfgItem;
}

/////////////////////////////////////////////////////////////////////////////
// CFasim2Doc diagnostics

#ifdef DEBUG
void CFasim2Doc::AssertValid() const
{
	CDocument::AssertValid();
}

void CFasim2Doc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

//////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CFasim2Doc commands

void CFasim2Doc::OnFileSaveAs() 
{
	// TODO: Add your command handler code here
    
    DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT;
    char szFilter[] = "XML Files (*.xml)|*.xml|"
                      "All Files (*.*)|*.*||";

   	CFileDialog	dlg(FALSE, "xml", "", dwFlags, szFilter);

    if (dlg.DoModal() == IDOK)
    {
        CString szFileName = dlg.GetFileName();
        CString szFileExt = dlg.GetFileExt();
        if (szFileExt.CompareNoCase("XML") == 0)
        {
            try
            {
                m_pHostCfgItem->saveAsXML((LPCTSTR)szFileName);
            }
            catch(fah::FAHErr&)
            {
                throw;
            }
        }
        else if (szFileExt.CompareNoCase("INI") == 0)
        {
            CString szPathName = dlg.GetPathName();
            m_pEqCfgData->WriteEquipmentData((LPCTSTR)szPathName);
        }
        else
        {
            CString szPathName = dlg.GetPathName();
            CFile binFile;
            binFile.Open(szPathName, CFile::modeCreate | CFile::modeWrite);
            CArchive ar(&binFile, CArchive::store);
            
            m_pEqCfgData->Serialize(ar);
        }

        SetModifiedFlag(FALSE);

        // set title
        CString szTitle;
        szTitle.Format(_T("%s  -  %s"),
                        (LPCTSTR)dlg.GetFileTitle(), m_pEqCfgData->GetEqName() );
        SetTitle(szTitle);
    }
}

//////////////////////////////////////////////////////////////////////////

// Add Equipment name to document title
void CFasim2Doc::AddToTitle(const char* pAdded)
{
    CString szTitle;
    szTitle.Format(_T("%s  -  %s"),
                (LPCTSTR)GetTitle(), pAdded);
    SetTitle(szTitle);
}


