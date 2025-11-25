/*************************************************************************\
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#pragma once
#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include "vis72.h"

namespace VIS72
{
    namespace VI
    {
    }

    namespace CBIT
    {
    }

    namespace TMU_LB
    {
        const UTL::TMU_CONNECT_PATH CONNECT_PATH_DFLT           = UTL::TMU_DIRECT_TO_DUT;
        const UTL::TM_RESULT TEST_STATE_DFLT                    = UTL::TM_PASS;
        const UTL::TMU_TRIGGER_TYPE TRIGGER_TYPE_DFLT           = UTL::TMU_TRIGGER_IMMEDIATE;
        const UTL::TMU_EDGE_TYPE EDGE_TYPE_DFLT                 = UTL::TMU_RISING_EDGE;
        const UTL::TMU_DIGITIZE_MODE DIGITIZE_MODE_DFLT         = UTL::TMU_DIGITIZE_ABSOLUTE;
        const UTL::TMU_MEASURE_TYPE MEASURE_TYPE_DFLT           = UTL::TMU_MEASURE_RISE_TIME;
        const UTL::TMU_MEASURE_MODE MEASURE_MODE_DFLT           = UTL::TMU_MEASURE_VOLTAGE;
        const UTL::TMU_COMPARATOR START_COMPARATOR_DFLT         = UTL::TMU_CMP_LOW;
        const UTL::TMU_COMPARATOR STOP_COMPARATOR_DFLT          = UTL::TMU_CMP_HIGH;
        const UTL::TMU_EDGE_TYPE START_EDGE_DFLT                = UTL::TMU_RISING_EDGE;
        const UTL::TMU_EDGE_TYPE STOP_EDGE_DFLT                 = UTL::TMU_RISING_EDGE;
        const UTL::TMU_TRIGGER_MODE MEASURE_TRIGGER_MODE_DFLT   = UTL::TMU_TRIGGER_NOW;
        const UTL::TMU_MUX_MODE MUX_MODE_DFLT                   = UTL::TMU_NON_MUXED;
        const UTL::TMU_CMP_STATE CMP_VSTATE_DFLT                = UTL::TMU_CMP_STATE_LOW;
        const UTL::TMU_CMP_STATE CMP_ISTATE_DFLT                = UTL::TMU_CMP_STATE_LOW;
        const UTL::TMU_STATUS READ_STATUS_DFLT                  = UTL::TMU_STATUS_MEASURING;
        
        const int SEG1_CHANNEL_MAX = 39;
        const int SEG2_CHANNEL_MAX = VIS72::MAX_CHANNELS_PER_BOARD - 1;
    }
}
