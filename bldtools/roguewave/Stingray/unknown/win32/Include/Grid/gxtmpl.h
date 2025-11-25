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

// gxtmpl.h : header file
//

#ifndef _GX_TMPL_H__
#define _GX_TMPL_H__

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


struct CGXDocTemplateOp 
{

	static CDocument* CreateDocumentFile(CDocTemplate* pDocTemplate);

	static CDocument* CreateDocumentFile(CMultiDocTemplate* pDocTemplate);

	static CDocument* CreateDocumentFile(CSingleDocTemplate* pDocTemplate);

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

#endif
