// OtlIPersistStreamImpl.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLPERSISTSTREAM_H__
#define __OTLPERSISTSTREAM_H__

#ifndef __OTLBASE_H__
	#error otlipersiststreamimpl.h requires otlbase.h to be included first
#endif

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL 
{
/////////////////////////////////////////////////////////////////////////////
// OtlIPeristStreamImpl<T>
//
// default implementations for shell extensions
template <class T>
class ATL_NO_VTABLE OtlIPersistStreamImpl : public IPersistStream
{
public:
	// IUnknown
	STDMETHOD(QueryInterface)(REFIID riid, void** ppvObject) = 0;
	_ATL_DEBUG_ADDREF_RELEASE_IMPL(OtlIPersistStreamImpl)

	// IPersist
	STDMETHOD(GetClassID)(CLSID *pClassID)
	{
		*pClassID = T::GetObjectCLSID();
		return S_OK;
	}

	// IPersistStream
	STDMETHOD(IsDirty)()
	{
		return S_FALSE;
	}
	STDMETHOD(Load)(LPSTREAM pStm)
	{
		return S_OK;
	}
	STDMETHOD(Save)(LPSTREAM pStm, BOOL fClearDirty)
	{
		return S_OK;
	}
	STDMETHOD(GetSizeMax)(ULARGE_INTEGER FAR* /* pcbSize */)
	{
		return E_NOTIMPL;
	}

	
};

}; // namespace StingrayOTL 

#endif // __OTLPERSISTSTREAM_H__
