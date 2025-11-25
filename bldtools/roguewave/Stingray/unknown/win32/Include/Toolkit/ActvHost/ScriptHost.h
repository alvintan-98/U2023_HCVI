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


#include <afxtempl.h>
#include <ActivScp.h>

#ifndef _SCRIPTHOST_H
#define _SCRIPTHOST_H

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

///////////////////////////////////////////////////////////////////////
extern const CLSID CLSID_VBScript_local;

class SECAObjectDef
{	
public: 
		SECAObjectDef() { m_pPersist = NULL; m_dwStyle = WS_CHILD; }

		enum { psStream, psStorage };

		//control attributes needed for creation
		CString m_clsid;		//{...}
		CString m_name;			//name to appear in the script
		CRect   m_cont_rect;	//position in the conatiner window

		//persistant state ----------------------------------------+
		int				m_ptType;		
		COleStreamFile *m_pPersist;

		//style
		DWORD m_dwStyle;
};

///////////////////////////////////////////////////////////////////////
//@doc IActiveScriptErrorHandler 
//@mfunc HRESULT  | IActiveScriptErrorHandler | HandleError | Scripting error pure virtual callback
//@parm  IActiveScriptError | *perr | a pointer to the error
//@xref <c IActiveScriptError>
//@comm This function has no default implementation and must be overridden

//@doc IActiveScriptErrorHandler 
//@class Scripting Error handler interface
//@comm Base interface to receive Active Scripting runtime error notifications.
class IActiveScriptErrorHandler
{
public:
	//@cmember
	/* Scripting error pure virtual callback*/
	virtual HRESULT HandleError( IActiveScriptError *perr ) = 0;
};
//---------------------------------------------------------------------

//@doc SECScriptHostDoc 
//@class ActiveScript document class
//@BASE public | IActiveScriptSite
//@BASE public | IActiveScriptSiteWindow
//@comm MFC encapsulation of the IActiveScriptSite and IActiveScriptSiteWindow COM interfaces to hook scripting capability to your MFC application.

class SECAScriptHost	:	public IActiveScriptSite, 
						public IActiveScriptSiteWindow
{ 
public:

  //@access Construction/Initialization

  //@cmember
  /* Construction*/
  SECAScriptHost( IActiveScriptErrorHandler *phandler=NULL );
  virtual ~SECAScriptHost();

  // This overload is provided for convenience when using SECAScriptHost
  // directly in your app and you want to use VBScript or JScript

  //@access Operation

  //@cmember,menum
  /* ScriptLang - available scripting languages*/
  enum ScriptLang { 
	  VBScript,		//@@emem VBScript scripting language
	  JScript		//@@emem JavaScript scripting language
	};

  //@cmember
  /* Create the scripting engine of choice.*/
  virtual HRESULT CreateScriptEngine( CLSID clsidEngine );

  //@cmember
  /* Create the scripting engine of choice*/
  virtual HRESULT CreateScriptEngine(ScriptLang lang);

  //@cmember
  /* Destroy the current scripting engine*/
  virtual HRESULT DestroyScriptEngine();

  //@cmember
  /* Add a top-level OLE automation object to this script*/
  virtual HRESULT AddTopLevelItem(LPCOLESTR pstrItemName, LPDISPATCH lpDisp, CWnd *pItemWnd = NULL, DWORD dwItemFlags=SCRIPTITEM_ISVISIBLE | SCRIPTITEM_ISSOURCE );

  //@cmember
  /* Parse script in specified file*/
  virtual HRESULT ParseFile(TCHAR *pszFileName, 
					LPCOLESTR pstrItemName = NULL);

  //@cmember
  /* Parse script in specified buffer*/
  virtual HRESULT ParseBuffer( const TCHAR *pszBuffer, UINT sizeBuffer, 					
					   LPCOLESTR pstrItemName = NULL);

  //@cmember
  /* Set the current script state*/
  virtual HRESULT SetScriptState( SCRIPTSTATE  ss = SCRIPTSTATE_CONNECTED );

  //@cmember
  /* Get the current script state*/
  virtual HRESULT GetScriptState( SCRIPTSTATE *ss );

  //@cmember
  /* Set the host window for script execution*/
  virtual HRESULT SetHostWindow( HWND hWnd ) { m_hWnd = hWnd; return S_OK; }
  //@cmember
  /* Set the host window for script execution*/
  virtual HRESULT SetHostWindow( CWnd* pWnd);

  CTypedPtrMap<CMapStringToPtr, CString, IDispatch *> m_TopObjects;
  CTypedPtrMap<CMapStringToPtr, CString, CWnd	   *> m_ItemWnds;
  LPDISPATCH GetItemDispatch( LPCOLESTR pstrName ); //does not addref

  // *** IUnknown methods ***
  STDMETHOD(QueryInterface)(REFIID riid, void** ppvObj);
  STDMETHOD_(ULONG, AddRef)(void);
  STDMETHOD_(ULONG, Release)(void);

protected:

  // *** IActiveScriptSite methods ***
  STDMETHOD(GetLCID)(LCID *plcid);
  STDMETHOD(GetItemInfo)(LPCOLESTR pstrName, DWORD dwReturnMask, IUnknown **ppiunkItem, ITypeInfo **ppti);
  STDMETHOD(GetDocVersionString)(BSTR *pszVersion);
  STDMETHOD(RequestItems)(void);
  STDMETHOD(RequestTypeLibs)(void);
  STDMETHOD(OnScriptTerminate)(const VARIANT *pvarResult, const EXCEPINFO *pexcepinfo);
  STDMETHOD(OnStateChange)(SCRIPTSTATE ssScriptState);
  STDMETHOD(OnScriptError)(IActiveScriptError *pscripterror);
  STDMETHOD(OnEnterScript)(void);
  STDMETHOD(OnLeaveScript)(void);

  // *** IActiveScriptSiteWindow methods ***
  STDMETHOD(GetWindow)(HWND *phwnd);
  STDMETHOD(EnableModeless)(BOOL fEnable);

  IActiveScript				*m_ps;
  IActiveScriptParse		*m_psp;
  IActiveScriptErrorHandler *m_pErrHandler;

  CLSID         m_clsidEngine;
  HWND			m_hWnd;
  ULONG			m_cref;

  //parsing helpers
  static ULONG	s_srcOffset;
  static char  *s_pszError;
  friend void   SkipWhite( char **ppsz,  BOOL fSkipNewLines );
  friend int    FindToken( char *pszCur, char **ppszBeginArg, char **ppszNextLine, HRESULT *phr, char   **ppszError);
};

/////////////////////////////////////////////////////////////////////////////

HRESULT GetEventTypeInfo(IUnknown *pObject, ITypeInfo **pTypeInfo);

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////

HRESULT CheckTypeInfo(LPOLEOBJECT lpObject);

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

/////////////////////////////////////////////////////////////////////////////
#endif

