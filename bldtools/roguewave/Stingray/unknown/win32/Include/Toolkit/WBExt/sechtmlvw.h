/////////////////////////////////////////////////////////////////////////////
// SECHtmlVw.h : Utility Functions while working with the DHTML and WebBrowser control
//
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
// Authors:      Praveen Ramesh
// Description:  Declaration of WebBrowser Extension Utility Classes

#ifndef _SEC_HTML_VIEW
#define _SEC_HTML_VIEW

#include <afxhtml.h>

#include <mshtmhst.h>

#include <mshtml.h>

// Make sure to compile this file with platform SDK.
#if _WIN32_IE < 0x0500
#pragma message("Warning: It appears that you are not linking to the latest Platform SDK. This is required for the latest XML DOM interfaces. Errors may result.")
#endif //_WIN32_IE < 0x0500

// The following 2 defines are missing in some versions of the Platform SDK and are declared here to help compile.

// NOTE: If multiple definitions of DBFILETIME are present, then you are using an older version of the SDK.
// Please upgrade to the April 2000 or a later version of the MS Platform SDK.
#pragma message("###########\r\nInformation: If you receive Error(s) C2065: DBFILETIME : undeclared identifier,\r\nremove the comments surrounding the code found in sechtmlvw.h!\r\n###########")
/*
typedef struct  tagDBFILETIME
    {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
    }	DBFILETIME;

#define	DBTYPE_DBFILETIME	137 
*/

#ifndef DISPID_DATASOURCE
#undef AFX_DATA
#define AFX_DATA AFX_DATA_IMPORT

#if (_MFC_VER < 0x0700)
	#include <transact.h>
	#include <..\src\occimpl.h>
#else
	#include <ocdb.h>
	#include <..\src\mfc\occimpl.h>	
	#include <afxocc.h>
#endif

#undef AFX_DATA
#define AFX_DATA AFX_DATA_EXPORT
#endif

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


class CDocHostUIHandler : public IDocHostUIHandler
{
public:
	CDocHostUIHandler(CDocHostUIHandler* pRedirect = NULL):m_pRedirect(pRedirect){};

	virtual STDMETHODIMP ShowContextMenu(DWORD,POINT*,IUnknown*,IDispatch*);
    virtual STDMETHODIMP GetHostInfo(DOCHOSTUIINFO*);
    virtual STDMETHODIMP ShowUI(DWORD,
                            IOleInPlaceActiveObject*,
                            IOleCommandTarget*,
                            IOleInPlaceFrame*,
                            IOleInPlaceUIWindow*);
    virtual STDMETHODIMP HideUI();
    virtual STDMETHODIMP UpdateUI();
    virtual STDMETHODIMP EnableModeless(INT);
    virtual STDMETHODIMP OnDocWindowActivate(INT);
    virtual STDMETHODIMP OnFrameWindowActivate(INT);
    virtual STDMETHODIMP ResizeBorder(LPCRECT,IOleInPlaceUIWindow*,INT);
    virtual STDMETHODIMP TranslateAccelerator(LPMSG,const GUID*,DWORD);
    virtual STDMETHODIMP GetOptionKeyPath(LPOLESTR*,DWORD);
    virtual STDMETHODIMP GetDropTarget(IDropTarget*,IDropTarget**);
    virtual STDMETHODIMP GetExternal(IDispatch**);
    virtual STDMETHODIMP TranslateUrl(DWORD,OLECHAR*,OLECHAR**);
    virtual STDMETHODIMP FilterDataObject(IDataObject*,IDataObject**);

	CDocHostUIHandler *m_pRedirect;
};

class SECOleControlSite : public COleControlSite
{
public:
	SECOleControlSite(COleControlContainer *pCnt = NULL, CDocHostUIHandler *pDestImp = NULL):COleControlSite(pCnt) {m_xDocHostUIHandler.m_pRedirect = pDestImp;}

protected:

DECLARE_INTERFACE_MAP();
BEGIN_INTERFACE_PART(DocHostUIHandler, CDocHostUIHandler)

// IDocHostUIHandler implementation in CDocHostUIHandler

END_INTERFACE_PART(DocHostUIHandler)

};


class SECOccManager : public COccManager
{
public:
	SECOleControlSite *m_pOleControlSite;
	CDocHostUIHandler *m_pDestImp;

	SECOccManager(CDocHostUIHandler *pDestImp = NULL) { m_pOleControlSite = NULL; m_pDestImp = pDestImp;}

	COleControlSite* CreateSite(COleControlContainer* pCtrlCont)
	{
		m_pOleControlSite = new SECOleControlSite(pCtrlCont, m_pDestImp);
		return m_pOleControlSite;
	};
};

//@doc SECHTMLView 
//@class SECHTMLView derives from the MFC CHtmlView and provides you default virtual handlers 
// for IDocHostUIHandler which you just have to override in your derived class if necessary.
// Use this class in conjunction with the Utility functions provided in WBUtilFuncs.h for a 
// powerful and easy way to automate the Web Browser control in your MFC applications.
// See the WBExtSample in the \SAMPLES\TOOLKIT\PRO\WBEXTSAMPLE directory for code samples
// on the usage of this class and how to set up event handlers for specific HTML elements using the
// EventSink available in the default IOleControlSite implementation.
//@base public | CHtmlView
//@base public | CDocHostUIHandler
class SECHTMLView : public CHtmlView, public CDocHostUIHandler
{
protected:
	SECHTMLView(){m_pROccManager = new SECOccManager(this);};
	~SECHTMLView(){if(m_pROccManager)delete m_pROccManager;};
	DECLARE_DYNCREATE(SECHTMLView);

public:

	// Dummy implementation for IUnknown inherited via CDocHostUIHandler
	// This should never be called
	STDMETHOD_(ULONG, AddRef)(){return 0;}; 
	STDMETHOD_(ULONG, Release)(){return 0;}; 
	STDMETHOD(QueryInterface)(REFIID iid, LPVOID* ppvObj){return NULL;}; 

	virtual void OnDocumentComplete(LPCTSTR lpszURL);

	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
	const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext);

#if( _MFC_VER >= 0x0700 )
	virtual BOOL CreateControlSite( COleControlContainer* pContainer, COleControlSite** ppSite, UINT nID, 
									REFCLSID clsid);
#endif

	SECOccManager* m_pROccManager;

};


//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif	//__SEC_IEUTILFUNCS_H


