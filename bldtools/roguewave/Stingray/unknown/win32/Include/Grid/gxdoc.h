// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Daniel Jebaraj
//

// gxdoc.h : header file
//

#ifndef _GX_DOC_H__
#define _GX_DOC_H__

//
// GridMFC Extension DLL
// initialize declaration context
//

#ifdef _GXDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif


// All documents that are used by workbook classes should be derived from CGXDocument. The actual serialization code should be 
// copied over to WorkBookSerialize. Change the existing Serialize handler to simply call the base class (or remove the handler
// itself) 
class CGXTabWndMgr;
class CGXDocument :public CDocument
{
	DECLARE_SERIAL(CGXDocument)

// constructors / destructor
	CGXDocument();
	~CGXDocument();

//overrides
	virtual void WorkBookSerialize(CArchive& ar);
	
	virtual void Serialize(CArchive& ar);
	
	virtual BOOL DoSave(LPCTSTR lpszPathName, BOOL bReplace = TRUE);

	virtual BOOL SaveModified(); // return TRUE if ok to continue
	
//access
	void SetPrimaryDocument(CGXDocument* pDoc) ;
	CGXDocument* GetPrimaryDocument() const;
	CGXTabWndMgr* GetTabManager();

protected:

	//data
	CGXDocument* m_pDocument;
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//
#endif //_GX_DOC_H__
