/////////////////////////////////////////////////////////////////////////////
// Properties.h : SFL properties package
//
// Stingray Foundation Library
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
// 
// This source code is only intended as a supplement to the Stingray
// Foundation Library and related electronic documentation provided with
// the library. See these sources for detailed information regarding the
// product.
//

#pragma once


#if !defined(_SFL)
#define _SFL
#endif

#include <Foundation\SflCommon.h>

#if defined(_ATL)
#include <Foundation\Properties\PropIface.h>
#include <Foundation\Properties\Property.h>
#include <Foundation\Properties\Enumeration.h>
#include <Foundation\Properties\PropAccessor.h>
#include <Foundation\Properties\PropContainer.h>
#include <Foundation\Properties\PropEditorBase.h>
#endif

#if defined(_SFL_ATL_SUPPORT)
#include <Foundation\Properties\AxProperty.h>
#include <Foundation\Properties\AxPropContainer.h>
#endif // #if defined(_SFL_ATL_SUPPORT)
