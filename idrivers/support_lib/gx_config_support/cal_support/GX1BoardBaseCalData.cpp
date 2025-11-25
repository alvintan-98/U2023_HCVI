/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the base calibration data
// for one GX1 board through the Unison XML infrastructure. This header file must remain
// as all inline methods. The bulk of the cal implementation is in the GX1 support driver,
// but the digital idriver code must reference this for mode based (focus) cal. The order
// of library loading precludes the digital idriver from being able to reference the config
// driver instrument library.

#include "GX1BoardBaseCalData.h"

using namespace LTXC;

namespace LTXC {
namespace PHX_GX1 {

const double TimingCalFixtureTDRCoeffPairDefaultl[Core::InstrCal::COEFF_MAX] = {5.0e-9, 0.0, 0.0, 0.0};
const double TimingCalFixtureLVLCoeffPairDefaultl[Core::InstrCal::COEFF_MAX] = {1.7, 0.0, 0.0, 0.0};
Cosmos::ConstArrayOfDouble TimingCalFixtureTDRCoeffPairDefault(TimingCalFixtureTDRCoeffPairDefaultl, Core::InstrCal::COEFF_MAX, false);
Cosmos::ConstArrayOfDouble TimingCalFixtureLVLCoeffPairDefault(TimingCalFixtureLVLCoeffPairDefaultl, Core::InstrCal::COEFF_MAX, false);

// 2 pairs of offset/gain coefficients per pin. */
const double TimingCalCoeffPairDefaultl[Core::InstrCal::COEFF_MAX] = {0.0, 0.0, 0.0, 0.0};
const double TimingCalSpanCoeffPairDefaultl[Core::InstrCal::COEFF_MAX] = {910.0, 1.0, 1250.0, 1.0};
Cosmos::ConstArrayOfDouble TimingCalCoeffPairDefault(TimingCalCoeffPairDefaultl, Core::InstrCal::COEFF_MAX, false);
Cosmos::ConstArrayOfDouble TimingCalSpanCoeffPairDefault(TimingCalSpanCoeffPairDefaultl, Core::InstrCal::COEFF_MAX, false);
const Core::CalData::Attribute aFmtPerPin   	(Core::InstrCal::getFormatAttrName(), "per pin");

};
};
