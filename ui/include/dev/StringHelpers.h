/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/** @file
    @brief String utilities */

#include <sstream>
#include <iomanip>

namespace LTXC 
{

/// Convert a number to string:
template <typename T> std::string tostring (T num)
{
     std::ostringstream ss;
     ss << std::fixed << num;
     return ss.str();
}

/// Convert the CRs in a string to &#10, which is what XML requires.
std::string ConvertCRtoXML (const std::string& text);
}
