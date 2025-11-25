// OtlUtil.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLUTIL_H__
#define __OTLUTIL_H__

#ifndef __OTLBASE_H__
	#error otlutil.h requires otlbase.h to be included first
#endif

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

/////////////////////////////////////////////////////////////////////////////
// Message box functions

	inline int OtlMessageBox(CComBSTR bstr, LPCTSTR lpCaption, UINT uType=MB_OK|MB_ICONEXCLAMATION )
	{
		USES_CONVERSION;
		return ::MessageBox(NULL, 
							OLE2T(bstr), 
							lpCaption ? lpCaption : _T(""), 
							uType);
	}
 
	inline int OtlMessageBox(CComBSTR bstr, UINT nIDCaption=0, UINT uType=MB_OK|MB_ICONEXCLAMATION )
	{
		TCHAR szCaption[_MAX_PATH];
		LPCTSTR pszCaption = NULL;
		if(nIDCaption)
		{
#if (_ATL_VER < 0x0700)
			int nLoaded = ::LoadString(_Module.GetResourceInstance(), nIDCaption, szCaption, _MAX_PATH);
#else
			int nLoaded = ::LoadString(_AtlBaseModule.GetResourceInstance(), nIDCaption, szCaption, _MAX_PATH);
#endif
			OTLASSERT(nLoaded);
			pszCaption = szCaption;
		}
		return OtlMessageBox(bstr, pszCaption, uType);
	}

	inline int OtlMessageBox(UINT nID, UINT nIDCaption=0, UINT uType=MB_OK|MB_ICONEXCLAMATION)
	{

#if _ATL_VER >= 0x0300
		CComBSTR bstr;
		if( bstr.LoadString(nID) )
			return OtlMessageBox(bstr, nIDCaption, uType);
#else
		if(nID)
		{
			TCHAR szText[_MAX_PATH];
#if (_ATL_VER < 0x0700)
			int nLoaded = ::LoadString(_Module.GetResourceInstance(), nID, szText, _MAX_PATH);
#else
			int nLoaded = ::LoadString(_AtlBaseModule.GetResourceInstance(), nID, szText, _MAX_PATH);
#endif
			OTLASSERT(nLoaded);
			CComBSTR bstr(szText);
			return OtlMessageBox(bstr, nIDCaption, uType);
		}
#endif
		return 0;
	}


};	// namespace StingrayOTL

#endif // __OTLUTIL_H__
