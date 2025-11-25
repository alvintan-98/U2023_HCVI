#pragma once
/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

// .h is intentionally non self contained (see comment in .h)
// and requires #include "UnisonDriver.h" before it.

#include "UTLDriver.h"
#include "dev/UTLDriverSupport.h"

namespace VIS72_CBIT
{
    /** @class VIS72_CBIT_PR_OPEN_CLOSE
     *  @brief
    */
    class VIS72_CBIT_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
        VIS72_CBIT_PR_OPEN_CLOSE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
        virtual void Write(utl_IPinML const &pins, BoolM1D const &value);

    private:
        UTL_SERIALIZE_CRITERIA Criteria;

        enum CRITERIA_ID
        {
            CRITERIA_ID_OPEN_CLOSE
        };
    };
}
