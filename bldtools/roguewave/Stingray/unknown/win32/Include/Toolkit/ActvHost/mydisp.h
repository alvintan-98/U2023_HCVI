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

#ifndef __MYDISP_H_
#define __MYDISP_H_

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

class FAR SECADispatch : public IDispatch
{
public:
    /* IUnknown methods */
    STDMETHOD(QueryInterface)(THIS_ REFIID riid, LPVOID FAR* ppvObj);
    STDMETHOD_(ULONG, AddRef)(THIS);
    STDMETHOD_(ULONG, Release)(THIS);

    /* IDispatch methods */
    STDMETHOD(GetTypeInfoCount)(THIS_ UINT FAR* pctinfo);

    STDMETHOD(GetTypeInfo)(
      THIS_
      UINT itinfo,
      LCID lcid,
      ITypeInfo FAR* FAR* pptinfo);

    STDMETHOD(GetIDsOfNames)(
      THIS_
      REFIID riid,
      OLECHAR FAR* FAR* rgszNames,
      UINT cNames,
      LCID lcid,
      DISPID FAR* rgdispid);

    STDMETHOD(Invoke)(
      THIS_
      DISPID dispidMember,
      REFIID riid,
      LCID lcid,
      WORD wFlags,
      DISPPARAMS FAR* pdispparams,
      VARIANT FAR* pvarResult,
      EXCEPINFO FAR* pexcepinfo,
      UINT FAR* puArgErr);
      
      SECADispatch();
      virtual ~SECADispatch();
      
    /* SECADispatch methods */
    STDMETHOD(LoadTypeInfo)(REFCLSID clsid);
    STDMETHOD_(void, RaiseException)(int nID);
    STDMETHOD_(REFCLSID, GetInterfaceID)() PURE;
      
private:
    LPTYPEINFO m_ptinfo;         // Type information of interface.
    ULONG m_cRef;                // Reference count.
    EXCEPINFO m_excepinfo;       // Information to raise an exception on error.
    BOOL m_bRaiseException;      // Properties and methods use this to signal an exception to be raised.

#ifdef _DEBUG 
public:
    TCHAR m_szClassName[100]; 
#endif  
};  

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __MYDISP_H_
