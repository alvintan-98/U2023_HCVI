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

// Objective Toolkit Pro version


#ifndef __OTPRO_VERS_H
#define __OTPRO_VERS_H


#define _SEC_PRO_VER	0x0720 // Objective Toolkit Pro version 7.20

// If 16-bit, only OT standard 16-bit classes will be accessible
#ifndef WIN32
#pragma message("Warning! Objective Toolkit PRO does not support 16-bit platforms. Using only applicable OT standard files.")
#else

#if (_MFC_VER < 0x0420)

#pragma message("Warning! Objective Toolkit Pro is not supported for MFC version 4.1 or earlier.")
#pragma message("         Please contact Microsoft for upgrade information.")
#endif

#endif

#endif
