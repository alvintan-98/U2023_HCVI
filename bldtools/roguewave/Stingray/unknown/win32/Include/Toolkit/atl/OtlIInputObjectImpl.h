// OtlIInputObjectImpl.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLINPUTOBJECTIMPL_H__
#define __OTLINPUTOBJECTIMPL_H__

#ifndef __OTLBASE_H__
	#error otliinputobjectimpl.h requires otlbase.h to be included first
#endif

#include <shlobj.h>

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL 
{
/////////////////////////////////////////////////////////////////////////////
// OtlIInputObjectImpl<T>
//
// base class T must supply m_hWnd

template <class T>
class ATL_NO_VTABLE OtlIInputObjectImpl : public IInputObject
{
public:
	OtlIInputObjectImpl() : m_bHasFocus(0) {}
	BOOL m_bHasFocus;
public:
	// IUnknown
	STDMETHOD(QueryInterface)(REFIID riid, void** ppvObject) = 0;
	_ATL_DEBUG_ADDREF_RELEASE_IMPL(OtlIInputObjectImpl)

	// IInputObject
	STDMETHOD(UIActivateIO)(BOOL fActivate, LPMSG pMsg)
	{
		if(fActivate)
		{
			::SetFocus(static_cast<T*>(this)->m_hWnd);
		}
		return S_OK;
	}

	STDMETHOD(HasFocusIO)(void)
	{
		return  (m_bHasFocus) ? S_OK : S_FALSE;
	}

	STDMETHOD(TranslateAcceleratorIO)(LPMSG pMsg)
	{
		return S_FALSE;
	}

};

}; // namespace StingrayOTL 

#endif // __OTLINPUTOBJECTIMPL_H__
