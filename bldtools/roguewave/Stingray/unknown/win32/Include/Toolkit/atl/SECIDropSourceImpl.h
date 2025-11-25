// SECIDropSourceImpl.h: interface for the SECIDropSourceImpl class.
//
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SECIDROPSOURCEIMPL_H__D68D6921_546A_46D4_B471_248DC440B8B7__INCLUDED_)
#define AFX_SECIDROPSOURCEIMPL_H__D68D6921_546A_46D4_B471_248DC440B8B7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////
// AutoDuck tag block block for SECIDropSourceImpl 

//@doc SECIDropSourceImpl
//@mdata HWND      | SECIDropSourceImpl | m_hwndOwner | A window handle to the owner of this interface.

//@doc SECIDropSourceImpl
//@mdata LPITEMIDLIST    | SECIDropSourceImpl | m_pPidl | A copy of the PIDL the instance of this class is attached to.

//@doc SECIDropSourceImpl
//@mdata TPidlMgr*     | SECIDropSourceImpl | m_pPidlMgr | A PIDL manager to help manage the PIDL.


//@doc SECIDropSourceImpl
//@mfunc | SECIDropSourceImpl | SECIDropSourceImpl | Constructor. It creates a valid instance of PIDL manager class indicated in our template arguments. 
//Application can always assume the PIDL manager is valid.
//It also sets reference count to one and increases the lock count of _Module by one. In addition, the contructor
//will make a copy of the given PIDL and store the given owner window handle for later use. If application need 
//to access the IShellFolder in the namespace development, then application should derive from this class.
//@parm HWND | hwndOwner | A handle to the owner window. Inside the implementation of this class, applicaion should use
//this handle to popup message box or dialog box.
//@parm  LPCITEMIDLIST | pidl | The PIDL the instance of this class is attached to.
//@xref <c SECIDropSourceImpl>

// adinsert AutoDuck insertion point for SECIDropSourceImpl 

//@doc SECIDropSourceImpl 
//@class SECIDropSourceImpl 
//@comm This class is a thin wrapper class of IDropSource interface. It only implemented the
//methods in the IUnknown interface and the reference counting logic. It can only be used in 
//an ATL base project. Since its reference counting makes use of the lock count in CComModule
//class of ATL, i.e. a global CComModule instanace _Module. The template argument should be an PIDL
//management class derived from SECPidlMgr lt; T gt; template class. This implementation is majorly 
//targeted for namespace or shell extension. To use this class, you can derive from it and 
//provide sensible implementation for all the methods of IDropSource other than that of 
//IUnknown interface. The constructor need two arguments, a window handle 
//and a PIDL. The window handle is usually the owner window of this interface. The constructor will 
//save the window handle and make a copy of the PIDL.<nl>
//<nl>
//For a complete documentation of IDropSource, please refer to windows SDK or MSDN from Microsoft.
//@tcarg class | TPidlMgr | A SECPidlMgr dervied class
//@base public | IDropSource
template<typename TPidlMgr>
class SECIDropSourceImpl : public IDropSource  
{
protected:
	DWORD					m_nRefCount;
	//@cmember
	/* Window handle of the owner of this interface */
	HWND					m_hwndOwner;
	//@cmember
	/* PIDL of the item this interface attached to */
	LPITEMIDLIST			m_pPidl;
	//@cmember
	/* A pointer to PIDL manager */
	TPidlMgr*				m_pPidlMgr;

public:
	//@cmember
	/* Constructor */
	SECIDropSourceImpl(HWND hwndOwner, LPCITEMIDLIST pidl)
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
	virtual ~SECIDropSourceImpl()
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
		else if(IsEqualIID(riid, IID_IDropSource))
			*ppvObj = (IDropSource*)this;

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

	STDMETHOD(QueryContinueDrag)(BOOL fEscapePressed, DWORD grfKeyState)
	{
		return E_NOTIMPL;
	}
	STDMETHOD(GiveFeedback)(DWORD dwEffect)
	{
		return DRAGDROP_S_USEDEFAULTCURSORS;
	}
};

#endif // !defined(AFX_SECIDROPSOURCEIMPL_H__D68D6921_546A_46D4_B471_248DC440B8B7__INCLUDED_)
