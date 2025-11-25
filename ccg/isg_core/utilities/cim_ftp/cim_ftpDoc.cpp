// cim_ftpDoc.cpp : implementation of the CCim_ftpDoc class
//

#include "stdafx.h"
#include "cim_ftp.h"

#include "cim_ftpDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpDoc

IMPLEMENT_DYNCREATE(CCim_ftpDoc, CDocument)

BEGIN_MESSAGE_MAP(CCim_ftpDoc, CDocument)
	//{{AFX_MSG_MAP(CCim_ftpDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpDoc construction/destruction

CCim_ftpDoc::CCim_ftpDoc()
{
	// TODO: add one-time construction code here

}

CCim_ftpDoc::~CCim_ftpDoc()
{
}

BOOL CCim_ftpDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CCim_ftpDoc serialization

void CCim_ftpDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpDoc diagnostics

#ifdef _DEBUG
void CCim_ftpDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CCim_ftpDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpDoc commands
