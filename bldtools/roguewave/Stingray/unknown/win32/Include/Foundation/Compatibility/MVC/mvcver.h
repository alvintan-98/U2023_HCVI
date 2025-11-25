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
//  Description:  Version information for MVC libraries
//  Created:      06/24/98/

#ifndef __MVCVER_H__
#define __MVCVER_H__

/////////////////////////////////////////////////////////////////////////////
// Master version numbers
/////////////////////////////////////////////////////////////////////////////

#define _MVC_VER 0x0FFF

#ifdef _MVCDLL
#ifndef _SFLDLL
#define _SFLDLL
#endif
#endif

#ifndef _MVCNOAUTOLIB

#include "Foundation\SflVersion.h"

#endif //_MVCNOAUTOLIB


#endif // __MVCVER_H__
