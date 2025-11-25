#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////
//
//      TAILOR APPS DRIVER
//
///////////////////////////////////////////////////////
namespace UTL {
/** @file
@brief Defines the @ref TAILORAPIs "TAILOR.*", driver API calls. */
/** @defgroup TAILORAPIs TAILOR Instruments
@{
@ingroup Drivers
@par TAILOR APIs
These commands are used for all of the TAILOR instruments.

@anchor TAILORsupport
@par Supported Platforms and TAILOR Instruments

There are TAILOR APIs defined in the Unison language for use in the
Diamond<sub>X</sub> test system.
@} */

/** @brief Class for @ref TAILORAPIs "TAILOR.*" driver API calls */
class UTL_TAILOR
{
/** @addtogroup TAILORAPIs
@{
@ingroup Drivers
    This section includes routines to control tailor interanls.

    The Diamond<sub>X</sub> systems TODO
*/
/** @defgroup TAILOR_Commands TAILOR Commands
@{
@ingroup TAILORAPIs
*/
public:

/** @} */
/** @} */
}; // UTL_TAILOR

extern UTL_TAILOR TAILOR; /**< Instantiated class for @ref TAILORAPIs "TAILOR." driver APIs */

} // namespace UTL
