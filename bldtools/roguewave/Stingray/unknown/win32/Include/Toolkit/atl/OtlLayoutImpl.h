// OtlLayoutImpl.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLLAYOUTIMPL_H__
#define __OTLLAYOUTIMPL_H__

#ifndef __OTLBASE_H__
	#error otllayoutimpl.h requires otlbase.h to be included first
#endif

#include <Toolkit\atl\otllayoutplugin.h>

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

/////////////////////////////////////////////////////////////////////////////
// COtlLayoutImpl
// T = the base class layout algorithm, i.e. COtlRelativeNode

template < class T >
class ATL_NO_VTABLE COtlLayoutImpl : public T, public COtlLayoutPlugin
{
public:
	COtlLayoutImpl() {}
	~COtlLayoutImpl() {}
};




};	// namespace StingrayOTL

#endif // __OTLLAYOUTIMPL_H__
