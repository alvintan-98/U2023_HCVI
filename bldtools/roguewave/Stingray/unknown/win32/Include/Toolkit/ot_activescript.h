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
//  Description:	ot_activescript.h - Active script component header
//  Created:		Tue Aug 27 14:08:25 1998
//
//

#ifndef __OTM_ACTIVESCRIPT_H__
#define  __OTM_ACTIVESCRIPT_H__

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
// *  ActiveScript
// *
// ***********************************************************

#ifdef OTPRO
	#ifdef OT_BLD_ACTIVESCRIPT

		// pull in required docking window components if necessary
		#ifdef OT_BLD_DOCKWIN
			#include <toolkit\ot_dockingwindows.h>
		#endif

		// pull in active script/active host headers
		#ifndef __ACTIVEHOST_H
			#include "toolkit\ActvHost\ActvHost.h"
		#endif


	#else
		#pragma message("Warning:  The active script component was not included in the Objective Toolkit library.")
		#pragma message("          Add this component to the library using the BuildWizard and rebuild Objective Toolkit.")
	#endif	// OT_BLD_ACTIVESCRIPT 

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

#endif // __OTM_ACTIVESCRIPT_H__
