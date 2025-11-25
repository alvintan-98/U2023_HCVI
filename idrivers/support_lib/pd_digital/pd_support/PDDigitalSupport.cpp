/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : PDDigitalSupport.cpp
// Purpose: PD Digital Support methods.
// History: 08/23/2023 Gary Tellgren  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <mutex>
#include "PDDigitalSupport.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceManager.h"

using namespace LTXC;
using namespace PD;

namespace {
#ifdef UNUSED_CODE
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }
#endif
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PDDigitalSupport::
PDDigitalSupport() :
    PD3xTmuPRState(NULL),
    PD3xTmuPRConnectPath(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

PDDigitalSupport::
~PDDigitalSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

PDDigitalSupport &PDDigitalSupport::reference() {
  static PDDigitalSupport instance;
  return instance;
}


// ---------------------------------------------------------------------------

PD3x_TMU_PR_STATE::PD3x_TMU_PR_STATE(int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, 0)
{
    // Register itself to PDDigitialSupport for acess across drivers
    PD::PDDigitalSupport::reference().SetTmuPRState(this);
}

// ---------------------------------------------------------------------------

PD3x_TMU_PR_CONNECT_PATH::PD3x_TMU_PR_CONNECT_PATH(TMU_PR propertyId, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>(propertyId, (UTL_PROPERTY_DESCRIPTION) UTL_PROPERTY_CACHE_ONLY, maxChannels, UTL::TMU_DISCONNECTED)
{
    AddConstraint(TMU_DIGITAL_TO_DUT);
    AddConstraint(TMU_DISCONNECTED);

    if (propertyId == TMU_PR_CONNECT_PATH) {
        // Register itself to PDDigitialSupport for acess across drivers
        PD::PDDigitalSupport::reference().SetTmuPRConnectPath(this);
    }
}

void PD3x_TMU_PR_CONNECT_PATH::Read(const utl_IPinML& pins, TMUConnectPathM1D& value)
{
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "TMU.GetConnectPath() is not supported on PD3x");
}

// ---------------------------------------------------------------------------

PD3x_PR_CONNECT_PATH::PD3x_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels):
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxChannels, VI_DISCONNECTED)
{
    AddConstraint(VI_TO_DUT);
    AddConstraint(VI_DISCONNECTED);

    // Register itself to PDDigitialSupport for acess across drivers
    PD::PDDigitalSupport::reference().SetPRConnectPath(this);

}

PD3x_PR_HS_CONNECT_MODE::PD3x_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels):
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL)
{
    AddConstraint(VI_MODE_LOCAL);
    AddConstraint(VI_MODE_REMOTE); // not supported but no fault
    AddConstraint(VI_MODE_VM);

    // Register itself to PDDigitialSupport for acess across drivers
    PD::PDDigitalSupport::reference().SetPRConnectMode(this);
}

// ---------------------------------------------------------------------------

PD3x_TMU_PR_STATE *PDDigitalSupport::GetTmuPRState()
{
    return PD3xTmuPRState;
}

void PDDigitalSupport::SetTmuPRState(PD3x_TMU_PR_STATE *propPtr)
{
    PD3xTmuPRState = propPtr;
}

PD3x_TMU_PR_CONNECT_PATH *PDDigitalSupport::GetTmuPRConnectPath()
{
    return PD3xTmuPRConnectPath;
}

void PDDigitalSupport::SetTmuPRConnectPath(PD3x_TMU_PR_CONNECT_PATH *propPtr)
{
    PD3xTmuPRConnectPath = propPtr;
}

// ---------------------------------------------------------------------------

PD3x_PR_CONNECT_PATH* PDDigitalSupport::GetPRConnectPath() 
{
    return PD3xPRConnectPath;
}

void PDDigitalSupport::SetPRConnectPath(PD3x_PR_CONNECT_PATH* propPtr) 
{
    PD3xPRConnectPath = propPtr;
}

PD3x_PR_HS_CONNECT_MODE* PDDigitalSupport::GetPRConnectMode() 
{
    return PD3xPRConnectMode;
}

void PDDigitalSupport::SetPRConnectMode (PD3x_PR_HS_CONNECT_MODE* propPtr)
{
    PD3xPRConnectMode = propPtr;
}

// ---------------------------------------------------------------------------
