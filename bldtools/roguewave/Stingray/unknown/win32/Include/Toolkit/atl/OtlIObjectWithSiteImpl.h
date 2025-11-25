// OtlIObjectWithSiteImpl.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLOBJECTWITHSITE_H__
#define __OTLOBJECTWITHSITE_H__

#ifndef __OTLBASE_H__
	#error otliobjectwithsiteimpl.h requires otlbase.h to be included first
#endif

#include <shlobj.h>

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL 
{
/////////////////////////////////////////////////////////////////////////////
// OtlIObjectWithSiteImpl<T>
// for creating shell extension band objects,
// base class must implement a "Create" function, or derive from CWindowImpl

template <class T>
class ATL_NO_VTABLE OtlIObjectWithSiteImpl : public IObjectWithSiteImpl<T>
{
public:
	CComQIPtr<IInputObjectSite, &IID_IInputObjectSite> m_pInputObjectSite;
public:
	// IObjectWithSite
	STDMETHOD(SetSite)(IUnknown *pUnkSite)
	{

		HRESULT hr = IObjectWithSiteImpl<T>::SetSite(pUnkSite);
		if (FAILED(hr))
				return hr;
		//If punkSite is not NULL, a new site is being set.
		if(pUnkSite)
		{
			//Get the parent window.
			CComQIPtr<IOleWindow> spOleWindow(pUnkSite);
			HWND hwndParent = 0;
			spOleWindow->GetWindow(&hwndParent);
			if(!hwndParent)
				return E_FAIL;
			// create
			T* pBase = static_cast<T*>(this);
			if(!pBase->m_hWnd)
			{
				RECT rc;
				::GetClientRect(hwndParent, &rc);
				if(!pBase->Create(hwndParent, rc))
					return E_FAIL;
			}
			//Get and keep the IInputObjectSite pointer.
			m_pInputObjectSite = pUnkSite;
		}
		
		return S_OK;
	}

};

}; // namespace StingrayOTL

#endif // __OTLOBJECTWITHSITE_H__
