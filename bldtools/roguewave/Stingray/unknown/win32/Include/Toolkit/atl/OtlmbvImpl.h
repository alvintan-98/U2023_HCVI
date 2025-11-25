// OtlmbvImpl.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLMBVIMP_H__
#define __OTLMBVIMP_H__

#ifndef __OTLBASE_H__
	#error otlmbvimpl.h requires otlbase.h to be included first
#endif

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

#define OTL_SIZEOF_BSTR(bstrVal) (4+(static_cast<BSTR>(bstrVal) ? SysStringByteLen(bstrVal) : 0)+2)


/////////////////////////////////////////////////////////////////////////////
// OtlIMarshalByValueImpl - for Intel platforms ( no byte swapping )

template <class T>
class ATL_NO_VTABLE OtlIMarshalByValueImpl : public IMarshal
{
public:
    // IUnknown
    STDMETHOD(QueryInterface)(REFIID riid, void ** ppvObject) = 0;
    _ATL_DEBUG_ADDREF_RELEASE_IMPL(OtlIMarshalByValueImpl)

	// IMarshal
	STDMETHOD(GetUnmarshalClass)( REFIID riid, void * pv,
								  DWORD dwDestContext, void * pvDestContext, 
								  DWORD mshlflags, CLSID * pCid )
	{
		ATLTRACE(_T("OtlIMarshalByValueImpl::GetUnMarshalClass\n"));
        T* p = static_cast<T*>(this);
        *pCid = p->GetObjectCLSID();
        return S_OK;
	}

	STDMETHOD(GetMarshalSizeMax)( REFIID riid, void *pv, 
								  DWORD dwDestContext, void * pvDestContext, 
								  DWORD mshlflags, ULONG * pSize )
	{
		ATLTRACE(_T("OtlIMarshalByValueImpl::GetMarshalSizeMax\n"));
		ULARGE_INTEGER objSize;
		T* p = static_cast<T*>(this);
		HRESULT hr = p->GetSizeMax( &objSize );
		if (SUCCEEDED(hr))
			*pSize = objSize.LowPart;
		return hr;
	}

	STDMETHOD(MarshalInterface)(  IStream *pStm, REFIID riid,
								  void *pv, DWORD dwDestContext, 
								  void *pvDestContext, DWORD mshlflags)
	{
		ATLTRACE(_T("OtlIMarshalByValueImpl::MarshalInterface\n"));
        T* p = static_cast<T*>(this);
		HRESULT hr = p->Save( pStm, FALSE );
		return hr;
	}

	STDMETHOD(UnmarshalInterface)(IStream * pStm, REFIID riid, void ** ppv )
	{
		ATLTRACE(_T("OtlIMarshalByValueImpl::UnmarshalInterface\n"));
		T* p = static_cast<T*>(this);
        HRESULT hr = p->Load(pStm);
        if (FAILED(hr))
			return hr;
        hr = p->QueryInterface(riid,ppv);
		return hr;
	}

	STDMETHOD(ReleaseMarshalData)( IStream * pStm )
	{
		ATLTRACE(_T("OtlIMarshalByValueImpl::ReleaseMarshalData\n"));
		return S_OK;
	}

	STDMETHOD(DisconnectObject)(  DWORD dwReserved )
	{
		ATLTRACE(_T("OtlIMarshalByValueImpl::DisconnectObject\n"));
		return S_OK;
	}

};

};	// namespace StingrayOTL

#endif // __OTLMBVIMP_H__
