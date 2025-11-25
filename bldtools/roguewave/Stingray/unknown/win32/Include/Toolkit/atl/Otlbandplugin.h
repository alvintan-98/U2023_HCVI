// Otlbandplugin.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLBANDPLUGIN_H__
#define __OTLBANDPLUGIN_H__

#ifndef __OTLBASE_H__
	#error otlbandplugin.h requires otlbase.h to be included first
#endif

#include <atlwin.h>

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

#define CHAIN_OTL_BAND(theClass) CHAIN_MSG_MAP(COtlBandPlugin<theClass>)
/////////////////////////////////////////////////////////////////////////////
// OtlBandPlugin<T>
//
// assumes base class T has access to GetUnknown() and IInputObject* m_pInputObjectSite

template <class T>
class COtlBandPlugin : public CMessageMap
{
public:
	BEGIN_MSG_MAP(COtlBandPlugin)
		MESSAGE_HANDLER(WM_KILLFOCUS, OnKillFocus)
		MESSAGE_HANDLER(WM_SETFOCUS, OnSetFocus)
	END_MSG_MAP()

	LRESULT OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
	{
		NotifyFocusChange(FALSE);
		bHandled = FALSE;
		return 1;
	}

	LRESULT OnSetFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
	{
		NotifyFocusChange(TRUE);
		bHandled = FALSE;
		return 1;
	}

	virtual void NotifyFocusChange(BOOL bHasFocus)
	{
		T* pT = static_cast<T*>(this);
		pT->m_bHasFocus = bHasFocus;	// declared in OtlIInputObjectImpl
		if(pT->m_pInputObjectSite)		// declared in OtlIObjectWithSiteImpl
			pT->m_pInputObjectSite->OnFocusChangeIS(pT->GetUnknown(), bHasFocus);
	}

};

}; // namespace StingrayOTL

#endif // __OTLBANDPLUGIN_H__
