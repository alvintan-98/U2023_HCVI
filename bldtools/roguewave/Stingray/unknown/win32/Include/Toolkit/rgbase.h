// This is a part of the Objective Toolkit C++ Library.
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Author: Daniel Jebaraj
//
// rgbase.h

#ifndef __RG_BASE_H__
#define __RG_BASE_H__

#if _MSC_VER >= 1200

//
// Header include diagnostics
//
#if defined(WIN32) && defined(SEC_DBG_HEADER_DIAGNOSTICS)
	#pragma message ( __TIME__ ":  include " __FILE__ )
#endif

#include <foundation\stwarn.h>

#include <string>
#include <map>
#include <list>

#include <tchar.h>

#include <atlbase.h>
#include <regex>

#include <foundation\stwarnp.h>

#include "rgdefines.h"
#include "rgbsexcept.h"

#endif //#if _MSC_VER >= 1200

#endif //__RG_BASE_H__
