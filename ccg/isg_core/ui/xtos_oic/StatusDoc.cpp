// StatusDoc.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"

#include "StatusDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CStatusDoc

IMPLEMENT_DYNCREATE(CStatusDoc, CDocument)

BEGIN_MESSAGE_MAP(CStatusDoc, CDocument)
END_MESSAGE_MAP()


// CStatusDoc construction/destruction

CStatusDoc::CStatusDoc()
{
	// TODO: add one-time construction code here

}

CStatusDoc::~CStatusDoc()
{
}

BOOL CStatusDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



// CStatusDoc diagnostics

#ifdef _DEBUG
void CStatusDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CStatusDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CStatusDoc serialization

void CStatusDoc::Serialize(CArchive& ar)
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


// CStatusDoc commands
