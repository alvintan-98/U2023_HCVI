// SECIPersistFolderImpl.h: interface for the SECIPersistFolderImpl class.
//
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SECIPERSISTFOLDERIMPL_H__B8E793A4_B850_49D4_88B3_C6330C8B93D5__INCLUDED_)
#define AFX_SECIPERSISTFOLDERIMPL_H__B8E793A4_B850_49D4_88B3_C6330C8B93D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////
// AutoDuck tag block block for SECIPersistFolderImpl 
// adinsert AutoDuck insertion point for SECIPersistFolderImpl 
//@topic SECIPersistFolderImpl  Class Overview |
//This class is a thin wrapper of IPersistFolder interface. It assumes that
//the template argument class will provide implementation for IUnknown and
//also implemented GetObjectCLSID. It is intended to be derived by ATL COM
//object.

//@doc SECIPersistFolderImpl 
//@class This class is a thin wrapper of IPersistFolder interface. It assumes that
//the template argument class will provide implementation for IUnknown and
//also implemented GetObjectCLSID. It is intended to be derived by ATL COM
//object. <nl>
//<nl>
//For a complete documentation of IPersistFolder, please refer to windows SDK or MSDN from Microsoft.
template<typename T>
class ATL_NO_VTABLE SECIPersistFolderImpl : public IPersistFolder 
{
public:

	STDMETHOD(QueryInterface)(REFIID riid, void** ppvObj) = 0;
	_ATL_DEBUG_ADDREF_RELEASE_IMPL(SECIPersistFolderImpl)

	STDMETHOD(GetClassID)(CLSID* pClsID)
	{
		*pClsID = T::GetObjectCLSID();
		return S_OK;
	}
	STDMETHOD(Initialize)(LPCITEMIDLIST pidl)
	{
		return S_OK;
	}
};

#endif // !defined(AFX_SECIPERSISTFOLDERIMPL_H__B8E793A4_B850_49D4_88B3_C6330C8B93D5__INCLUDED_)
