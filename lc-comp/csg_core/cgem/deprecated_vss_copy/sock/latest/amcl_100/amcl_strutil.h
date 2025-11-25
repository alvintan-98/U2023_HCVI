#ifndef amcl_strutil_h_included
#define amcl_strutil_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_strutil.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/2/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    string utility functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           19/2/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include "amcl.h"

namespace amcl
{
namespace str
{
namespace util
{

AMCL_API void formatBufAsHex(const char* pBuf, size_t nBufLen, 
                             size_t nBytesPerRow, std::string& sHexBuf);

}; //namespace util
}; //namespace str
}; //namespace amcl

#endif // #ifndef amcl_strutil_h_included
