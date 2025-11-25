/////////////////////////////////////////////////////////////////////////////
// Controls.h : SFL controls implementation package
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

#include <Foundation\sflcommon.h>

#if defined(_SFL_ATL_SUPPORT)
#include <Foundation\Controls\atlcontrols.h>
#include <Foundation\Controls\StatusBars.h>
#include <Foundation\Controls\Toolbars.h>
#endif

#ifdef _SFL_MFC_SUPPORT
#include <Foundation\Controls\MFC\secbtns.h>
#include <Foundation\Controls\MFC\secwell.h>
#endif
