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
// and requires prior necessary inclusions.

#include "UnisonDriver.h"
#include "pmvi_cbit.h"
#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"
#include "testerbus/resource/Resource.h"

using namespace VIS72_CBIT;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

VIS72_CBIT_PR_OPEN_CLOSE::VIS72_CBIT_PR_OPEN_CLOSE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false)
{
    Criteria.AddBool(CRITERIA_ID_OPEN_CLOSE, UTL_CRITERION_SCALAR, this);
}

void VIS72_CBIT_PR_OPEN_CLOSE::Write(utl_IPinML const &pins, BoolM1D const &value)
{
    LTXC::Core::HWContext& hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());
    LTXC::Core::Resource filtetedPins = pins.GetFilteredTesterBusResource();
    static const LTXC::Core::ResourceId &sharedABResId(LTXC::Core::ResourceManager::Reference().getResourceId(LTXC::Cosmos::NameToken("SharedAdapterBoardResources")));

    if ((value.GetDataConfig() == SV_SCALAR_S) && (filtetedPins.hasIntersect(sharedABResId) == false)) {
        bool isOpenOrClose = value.GetScalarValue();
        for (LTXC::Core::SegmentRsrcIter segItr(filtetedPins); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(SWITCH_CONTROL, ((isOpenOrClose) ? SWITCH_CONTROL_CBIT : 0) | SWITCH_CONTROL_CBIT_WE);
            // std::cout << "    rsrc: " << *segItr << ", (isOpenOrClose): " << (isOpenOrClose) << std::endl;
        }
        // Update the property cache
        SetCache(pins, value);
    }
    else {
        utl_IPinMLIter pinIter;
        utl_IRBoolM1DIter valueIter(value, pinIter);
        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
            reg.setResource(pinIter->GetTesterBusResourceItem());
            reg.write(SWITCH_CONTROL, ((*valueIter) ? SWITCH_CONTROL_CBIT : 0) | SWITCH_CONTROL_CBIT_WE);
            // std::cout << "    -new- rsrc: " << pinIter->GetTesterBusResourceItem() << ", (*valueIter): " << (*valueIter) << std::endl;
            // Update the property cache
            SetCache(pinIter->GetInstance(), (*valueIter));
        }
    }
}
