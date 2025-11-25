// oicDoc.cpp : implementation of the CoicDoc class
//

#include "stdafx.h"
#include "oic.h"

#include "oicDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CoicDoc

IMPLEMENT_DYNCREATE(CoicDoc, CDocument)

BEGIN_MESSAGE_MAP(CoicDoc, CDocument)
END_MESSAGE_MAP()


// CoicDoc construction/destruction

CoicDoc::CoicDoc()
{
	// TODO: add one-time construction code here

}

CoicDoc::~CoicDoc()
{
}

BOOL CoicDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



// CoicDoc serialization

void CoicDoc::Serialize(CArchive& ar)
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


// CoicDoc diagnostics

#ifdef _DEBUG
void CoicDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CoicDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CoicDoc commands
