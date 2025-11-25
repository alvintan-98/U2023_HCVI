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
    @brief QColor conversion helpers.
    @ingroup GUI */

#include <string>
#include <QtGui/QColor>

namespace LTXC { namespace QT {

/// Convert QColor to text ("red, green, blue, alpha").
std::string GetStringFromColor (const QColor& color);

/// Convert text ("red, green, blue, alpha") to QColor. Return true on success.
bool GetColorFromString (const std::string& str, QColor& color);

}}
