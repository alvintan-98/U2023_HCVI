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
//
//  Author:	      Steve Danielson
//  Description:  Version information for Comon libraries
//  Created:      06/24/98/

#ifndef __CMNVER_H__
#define __CMNVER_H__

/////////////////////////////////////////////////////////////////////////////
// Master version numbers
/////////////////////////////////////////////////////////////////////////////

#define _CMN_VER 0x0FFF

#ifdef _CMNDLL
#ifndef _SFLDLL
#define _SFLDLL
#endif
#endif

//
// Automatic library inclusion macros that use the #pragma/lib feature
//
// Define _CMNNOAUTOLIB when compiling CMN so that it does
// not try and link to itself.
//
#ifdef _CMNNOAUTOLIB
#ifndef _SFLNOAUTOLIB
#define _SFLNOAUTOLIB
#endif
#endif //_CMNNOAUTOLIB

#include <Foundation\SflVersion.h>

#endif // __CMNVER_H__
