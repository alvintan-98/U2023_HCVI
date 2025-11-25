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
//  Description:	ot_dockingviews.h - Docking views component header
//  Created:		Tue Aug 27 14:08:25 1998
//
//

#ifndef __OTM_DOCKINGVIEWS_H__
#define  __OTM_DOCKINGVIEWS_H__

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
// *  View Classes
// *
// ***********************************************************

#ifdef OTPRO

	#ifdef OT_BLD_DOCKWIN
		#include <toolkit\ot_dockingwindows.h>
	#endif

	#ifdef OT_BLD_DOCKVIEWS

		// Message filters
		#ifndef __SMSGFILT_H
		#include "toolkit\smsgfilt.h"
		#endif

		// WM_SYSCOMMANDEX
		#ifndef __SYSCMDEX_H
		#include "toolkit\syscmdex.h"
		#endif

		// Frame Bar
		#ifndef __SBARFRM_H__
		#include /* */ "toolkit\sbarfrm.h"
		#endif

		// Dockable frame
		#ifndef __SDOCKFRM_H__
		#include /* */ "toolkit\sdockfrm.h"
		#endif

		// Doc templates
		#ifndef __SDOCMULT_H__
		#include /* */ "toolkit\sdocmult.h"
		#endif
//		#ifndef __SDOCSNGL_H__
//		#include /* */ "sdocsngl.h"
//		#endif


	#else
		#pragma message("Warning:  The docking views component was not included in the Objective Toolkit library.")  
		#pragma message("          Add this component to the library using the BuildWizard and rebuild Objective Toolkit.")
	#endif // OT_BLD_DOCKVIEWS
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

#endif // __OTM_DOCKINGVIEWS_H__
