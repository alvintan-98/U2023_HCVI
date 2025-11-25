///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//

#ifndef __SECFLOATINGDOCTEMPLATE_H_
#define __SECFLOATINGDOCTEMPLATE_H_

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

//@doc SECAFloatDocTemplate 
//@class Document template for use with scriptable, dynamically created forms.
//@BASE public | CMultiDocTemplate
//@comm
// Use this class in conjunction with SECScriptHostDoc, SECScriptHostView, and
// SECADlgFrame to provide proper support for scriptable frame creation. The
// following code demonstrates typical usage (place in your CWinApp's InitInstance)
//
//	SECAFloatDocTemplate* pFloatDocTempl=
//		new SECAFloatDocTemplate(IDR_TOPLEVEL,		// use these resources for loaded/new frames
//								RUNTIME_CLASS(SECScriptHostDoc),
//								RUNTIME_CLASS(SECADlgFrame),      
//								RUNTIME_CLASS(SECScriptHostView));
//	AddDocTemplate(pFloatDocTempl);
//
// In addition, you can also exploit the SECScriptHostDoc::SetFormClass static method
// to provide a new form class (see SECAFormObj) to receive scriptable dispatch events.
// For example,
//
//	...
//	AddDocTemplate(pFloatDocTempl);
//  SECScriptHostDoc::SetFormClass(RUNTIME_CLASS(CMyCustomFormClass));
//
//@xref <c SECScriptHostDoc> <c SECADlgFrame> <c SECScriptHostView>
class SECAFloatDocTemplate : public CMultiDocTemplate
{
	DECLARE_DYNAMIC(SECAFloatDocTemplate);

public:
	//@cmember
	/* Construction*/
	SECAFloatDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass,CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass);
public:
	virtual CDocument* OpenDocumentFile(LPCTSTR lpszPathName, 
										BOOL bMakeVisible = TRUE);
	virtual Confidence MatchDocType(LPCTSTR lpszPathName,
									CDocument*& rpDocMatch);

	//@cmember
	/* Fetch the form dispatch matching the particular name.*/
	virtual LPDISPATCH GetFormByName(const CString &strFormName); 
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif 		// __SECFLOATINGDOCTEMPLATE_H_

