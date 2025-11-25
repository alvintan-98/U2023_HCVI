/////////////////////////////////////////////////////////////////////////////
// Patterns.h : SFL Design patterns implementation package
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

#include <Foundation\Patterns\Composite.h>
#include <Foundation\Patterns\Factory.h>
#include <Foundation\Patterns\Iterator.h>
#include <Foundation\Patterns\SubjectObserver.h>

#ifdef _SFL_MFC_SUPPORT
#include <Foundation\Patterns\MFC\Collect.h>
#include <Foundation\Patterns\MFC\FactoryP.h>
#include <Foundation\Patterns\MFC\Listen.h>
#include <Foundation\Patterns\MFC\PlugIn.h>
#endif
