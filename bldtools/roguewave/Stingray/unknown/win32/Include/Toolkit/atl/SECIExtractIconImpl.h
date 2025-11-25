// SECIExtractIconImpl.h: interface for the SECIExtractIconImpl class.
//
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SECIEXTRACTICONIMPL_H__4B3535F2_E46C_4DAE_8707_321EB0D1D9F3__INCLUDED_)
#define AFX_SECIEXTRACTICONIMPL_H__4B3535F2_E46C_4DAE_8707_321EB0D1D9F3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////
// AutoDuck tag block block for SECIExtractIconImpl 

//@doc SECIExtractIconImpl
//@mdata HWND      | SECIExtractIconImpl | m_hwndOwner | A window handle to the owner of this interface.

//@doc SECIExtractIconImpl
//@mdata LPITEMIDLIST    | SECIExtractIconImpl | m_pPidl | A copy of the PIDL the instance of this class is attached to.

//@doc SECIExtractIconImpl
//@mdata TPidlMgr*     | SECIExtractIconImpl | m_pPidlMgr | A PIDL manager to help manage the PIDL.

//SECIExtractIconImpl<class TPidlMgr>
//@mfunc | SECIExtractIconImpl | SECIExtractIconImpl | Constructor. It creates a valid instance of PIDL manager class indicated in our template arguments. 
//Application can always assume the PIDL manager is valid.
//It also sets reference count to one and increases the lock count of _Module by one. In addition, the contructor
//will make a copy of the given PIDL and store the given owner window handle for later use. If application need 
//to access the IShellFolder in the namespace development, then application should derive from this class.
//@parm HWND | hwndOwner | A handle to the owner window. Inside the implementation of this class, applicaion should use
//this handle to popup message box or dialog box.
//@parm  LPCITEMIDLIST | pidl | The PIDL the instance of this class is attached to.
//@xref <c SECIExtractIconImpl>

// adinsert AutoDuck insertion point for SECIExtractIconImpl 

//@doc SECIExtractIconImpl 
//@class SECExtractIconImpl 
//@comm This class is a thin wrapper class of IExtractIcon interface. It only implemented the
//methods in the IUnknown interface and the reference counting logic. It can only be used in 
//an ATL base project. Since its reference counting makes use of the lock count in CComModule
//class of ATL, i.e. a global CComModule instanace _Module. The template argument should be an PIDL
//management class derived from SECPidlMgr lt; T gt; template class. This implementation is majorly 
//targeted for namespace or shell extension. Even though this class can be used without 
//deriviation, the default implementation in general will not suit user's need. So To use this class, 
//you need to derive from it and provide sensible implementation for all the methods of IExtractIcon
//other than that of IUnknown interface. The constructor need two arguments, a window handle 
//and a PIDL. The window handle is usually the owner window of this interface. The constructor will 
//save the window handle and make a copy of the PIDL. <nl>
//<nl>
//For a complete documentation of IExtractIcon, please refer to windows SDK or MSDN from Microsoft.
//@tcarg class | TPidlMgr | A SECPidlMgr derived class
//@base public | IExtractIcon
template<typename TPidlMgr>
class SECIExtractIconImpl : public IExtractIcon
{
protected:
	DWORD					m_nRefCount;
	//@cmember
	/* A window handle of owner window of this interface */
	HWND					m_hwndOwner;
	//@cmember
	/* The pidl of the item asking for icon */
	LPITEMIDLIST			m_pPidl;
	//@cmember
	/* A pointer to PIDL manager */
	TPidlMgr*				m_pPidlMgr;

public:
	//@cmember
	/* Constructor */
	SECIExtractIconImpl(HWND hwndOwner, LPCITEMIDLIST pidl)
	{
		m_pPidlMgr = new TPidlMgr;
		if( m_pPidlMgr == NULL )
		{
			delete this;
			return;
		}
		m_pPidl = m_pPidlMgr->Copy(pidl);
		m_hwndOwner = hwndOwner;

		m_nRefCount = 1;

#if (_ATL_VER < 0x0700)
		_Module.Lock();
		_Module.m_nLockCnt++;
		_Module.Unlock();
#else
		_pAtlModule->Lock();
		_pAtlModule->m_nLockCnt++;
		_pAtlModule->Unlock();
#endif
	}
	virtual ~SECIExtractIconImpl()
	{
		if( m_pPidl != NULL )
			m_pPidlMgr->Delete(m_pPidl);
		if( m_pPidlMgr != NULL )
			delete m_pPidlMgr;

#if (_ATL_VER < 0x0700)
		_Module.Lock();
		_Module.m_nLockCnt--;
		_Module.Unlock();
#else
		_pAtlModule->Lock();
		_pAtlModule->m_nLockCnt--;
		_pAtlModule->Unlock();
#endif
	}
	STDMETHOD(QueryInterface)(REFIID riid, void** ppvObj)
	{
		*ppvObj = NULL;

		//IUnknown
		if(IsEqualIID(riid, IID_IUnknown))
			*ppvObj = this;
		else if(IsEqualIID(riid, IID_IExtractIcon))
			*ppvObj = (IExtractIcon*)this;

		if(*ppvObj)
		{
		   (*(LPUNKNOWN*)ppvObj)->AddRef();
		   return S_OK;
		}
		return E_NOINTERFACE;
	}

	STDMETHOD_ (DWORD, AddRef)()
	{
	   m_nRefCount++;

	   return m_nRefCount;
	}
	STDMETHOD_ (DWORD, Release)()
	{
	   m_nRefCount--;
	   if( 0 == m_nRefCount )
	   {
		   delete this;
		   return 0;
	   }
	   return m_nRefCount;
	}

	//IExtractIcon
	STDMETHOD(GetIconLocation)(UINT uFlags, LPTSTR szIconFile, UINT cchMax,
								int* piIndex, UINT* pwFlags)
	{
		*pwFlags = GIL_NOTFILENAME;

		return NOERROR;
	}


	STDMETHOD (Extract)(LPCTSTR pszFile, UINT nIconIndex,
                        HICON* phiconLarge, HICON* phiconSmall, UINT nIconSize)
	{
		// Here we return two default icon
		*phiconLarge = LoadIcon(NULL, MAKEINTRESOURCE(IDI_WINLOGO));
		*phiconSmall = LoadIcon(NULL, MAKEINTRESOURCE(IDI_WINLOGO));

		//If we didn't extract icon here, we would have to return S_FALSE.
		return NOERROR;
	}
};

#endif // !defined(AFX_SECIEXTRACTICONIMPL_H__4B3535F2_E46C_4DAE_8707_321EB0D1D9F3__INCLUDED_)
