// 
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved
// 
// This source code is only intended as a supplement to the
// Stingray Extension Class product.
// See the SEC help files for detailed information
// regarding using SEC classes.
// 
//  Author:			Rob Oliver
//  Description:	ot_advdockingwindows.h - Advanced docking windows component header
//  Created:		Tue Aug 27 14:08:25 1998
//
//

#ifndef __OTM_ADVDOCKINGWINDOWS_H__
#define  __OTM_ADVDOCKINGWINDOWS_H__

// ***********************************************************
// *
// *  OT needs 8 byte packing for structures
// *
// ***********************************************************

#if (_MFC_VER >= 0x0300)
// pshpack8.h saves the current #pragma pack value
#include "pshpack8.h"
#else
#pragma pack(8)
#endif

// ***********************************************************
// *
// *  OT optimized include file
// *
// ***********************************************************

#ifndef __SECOPT_H__
    #include "toolkit\secopt.h"
#endif

// ***********************************************************
// *
// *  Advanced docking windows
// *
// ***********************************************************

#ifdef OTPRO
	#ifdef OT_BLD_ADVDOCKWIN

		#ifndef __LAYOUT_MGR_HEADERS_
		#include "toolkit\Layout\LyoutAll.h"
		#endif

		#ifndef __ADV_DOCKING_HEADERS__
		#include "toolkit\Layout\Docking\DockAll.h"
		#endif

	#else
		#pragma message("Warning:  The advanced docking windows component was not included in the Objective Toolkit library.")
		#pragma message("          Add this component to the library using the BuildWizard and rebuild Objective Toolkit.")
	#endif

#else
	#pragma message("Warning:  OTPRO macro is not defined.")
#endif // OTPRO

// ***********************************************************
// *
// *  Restore default byte packing
// *
// ***********************************************************

#if (_MFC_VER >= 0x0300)
// poppack.h restores the original #pragma pack value
#include /* */ "poppack.h"
#else
// restore default packing value
#pragma pack()
#endif

#endif // __OTM_ADVDOCKINGWINDOWS_H__
