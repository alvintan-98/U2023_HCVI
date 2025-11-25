// SECIEnumIDListImpl.h: interface for the SECIEnumIDListImpl class.
//
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SECIENUMIDLISTIMPL_H__8CF98155_7E75_4C09_AB71_5CC517A3A10A__INCLUDED_)
#define AFX_SECIENUMIDLISTIMPL_H__8CF98155_7E75_4C09_AB71_5CC517A3A10A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <foundation\stwarn.h>
#include <list>
#include <foundation\stwarnp.h>
using namespace std;

/////////////////////////////
// AutoDuck tag block block for SECIEnumIDListImpl 

//@doc SECIEnumIDListImpl
//@mdata TPidlMgr*       | SECIEnumIDListImpl | m_pPidlMgr | data member comment

//@doc SECIEnumIDListImpl
//@mdata list lt; LPITEMIDLIST gt;     | SECIEnumIDListImpl | m_idlList | data member comment

//@doc SECIEnumIDListImpl
//@mdata list lt; LPITEMIDLIST gt;::iterator  | SECIEnumIDListImpl | m_iterCurrent | data member comment

//@doc SECIEnumIDListImpl
//@mfunc BOOL | SECIEnumIDListImpl | CreateEnumIDList | Call this function to create the enumerate PIDL list. It is called
//inside the IShellFolder::EnumObjects method implementation.
//@rdesc BOOL If successful, return TRUE, otherwise return FALSE
//@parm LPCITEMIDLIST | pidl | The top PIDL of this folder
//@parm DWORD | dwFlags | Flag passed in the IShellFolder::EnumObjects method.
//@xref <c SECIEnumIDListImpl>

//@doc SECIEnumIDListImpl
//@mfunc void | SECIEnumIDListImpl | DeleteList | Delete all the PIDLs in the list.
//@rdesc void
//@xref <c SECIEnumIDListImpl>

//@doc SECIEnumIDListImpl
//@mfunc void | SECIEnumIDListImpl | AddToEnumList | Add a new pidl to the internal list of PIDL.
//@rdesc void
//@parm LPITEMIDLIST | pidl | The pidl to be added to the internal list of pidl
//@xref <c SECIEnumIDListImpl>

// adinsert AutoDuck insertion point for SECIEnumIDListImpl 
//@doc SECIEnumIDListImpl 
//@class SECIEnumIDListImpl 
//@comm This class is a wrapper of IEnumIDList interface. It also implemented
//the IUnknown interface and the reference counting logic. User of the
//class only need to override CreateEnumIDList function to create the
//PIDL list for a given PIDL. The template argument should be an PIDL
//management class derived from SECPidlMgr lt; T gt; template class. This 
//implementation is majorly targeted for namespace or shell extension. 
//To use this class, user should use AddToEnumList method to add a PIDL
//to the internal PIDL list. After a PIDL is added to the list, 
//this class becomes the owner of the PIDL. To clean the internal PIDL
//list, application should use DeleteList method. It will free all the
//memory used by the PIDLs in the list and then clear the list and reset
//the current iterator. <nl>
//<nl>
//In your overriding function CreateEnumIDList, you must initialize the
//m_iterCurrent to the begining of the enum ID list after you add element
//to the enum ID list, otherwise you will get an runtime error. <nl>
//<nl>
//For a complete documentation of IEnumIDList, please refer to windows SDK or MSDN from Microsoft.
//@tcarg class | TPidlMgr | A SECPidlMgr derived class
//@base public | IEnumIDList
template<typename TPidlMgr>
class SECIEnumIDListImpl : public IEnumIDList
{
protected:
	DWORD							m_nRefCount;

	//@cmember
	/* A pointer to PIDL manager */
	TPidlMgr*						m_pPidlMgr;
	//@cmember
	/* A list of PIDL */
	list<LPITEMIDLIST>				m_idlList;
	//@cmember
	/* A pointer to the current PIDL */
	list<LPITEMIDLIST>::iterator	m_iterCurrent;

public:
	SECIEnumIDListImpl() 
	{
		m_pPidlMgr = new TPidlMgr;
		if( m_pPidlMgr == NULL )
		{
			delete this;
			return;
		}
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

		m_iterCurrent = m_idlList.begin();
	}
	virtual ~SECIEnumIDListImpl()
	{
		DeleteList();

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

	//@cmember
	/* Override this function to create PIDL list */
	virtual BOOL CreateEnumIDList(LPCITEMIDLIST pidl, DWORD dwFlags)
	{
		return TRUE;
	}

public:
	//@cmember
	/* Delete the PIDL in the list */
	void DeleteList()
	{
		for(list<LPITEMIDLIST>::iterator it = m_idlList.begin(); it != m_idlList.end(); it++)
		{
			m_pPidlMgr->Delete(*it);
		}
		m_idlList.clear();
		m_iterCurrent = m_idlList.begin();
	}

	//@cmember
	/* Add a new PIDL to the PIDL list */
	void AddToEnumList(LPITEMIDLIST pidl)
	{
		if( pidl != NULL )
		{
			// Make sure this item is not already on the list
			for(list<LPITEMIDLIST>::iterator it = m_idlList.begin(); it != m_idlList.end(); it++)
			{
				if( *it == pidl ) // Already on the list;
					break;
			}
			m_idlList.push_back(pidl);
		}
	}

public:
	STDMETHOD(QueryInterface)(REFIID riid, void** ppvObj)
	{
		*ppvObj = NULL;

		//IUnknown
		if(IsEqualIID(riid, IID_IUnknown))
			*ppvObj = this;
		//IEnumIDList
		else if(IsEqualIID(riid, IID_IEnumIDList))
			*ppvObj = (IEnumIDList*)this;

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

	//IEnumIDList
	STDMETHOD (Next) (ULONG dwElements, LPITEMIDLIST* apidl, ULONG* pdwFetched)
	{
		if( dwElements > 1 && pdwFetched == NULL )
			return E_INVALIDARG;

		for(DWORD dwIndex = 0; dwIndex < dwElements; dwIndex++)
		{
			if( m_iterCurrent == m_idlList.end() )
				return S_FALSE;
			apidl[dwIndex] = m_pPidlMgr->Copy(*m_iterCurrent);
			m_iterCurrent++;
		}
		if( pdwFetched != NULL )
			*pdwFetched = dwIndex;
		return S_OK;
	}
	STDMETHOD (Skip) (ULONG dwSkips)
	{
		for(DWORD dwIndex = 0; dwIndex < dwSkips; dwIndex++)
		{
			if( m_iterCurrent == m_idlList.end() )
				return S_FALSE;
			m_iterCurrent++;
		}
		return S_OK;
	}
	STDMETHOD (Reset) ()
	{
		m_iterCurrent = m_idlList.begin();
		return S_OK;
	}
	STDMETHOD (Clone) (LPENUMIDLIST* ppEnum)
	{
		return E_NOTIMPL;
	}
};

#endif // !defined(AFX_SECIENUMIDLISTIMPL_H__8CF98155_7E75_4C09_AB71_5CC517A3A10A__INCLUDED_)
