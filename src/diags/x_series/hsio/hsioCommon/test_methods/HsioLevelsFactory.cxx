//
//  Module : HsioLevelsFactory.cxx
//  Purpose: Source file for HsioLevelsFactory
//
// 20110709 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "HsioLevelsFactory.hxx"

namespace hsiolevels
{
    HsioLevelsFactory::HsioLevelsFactory()
    {
        // register common classes for checker calibration and verification
        reg<HsioLevelsVih>("HsioLevelsVih");
        reg<HsioLevelsVih1V5>("HsioLevelsVih1V5");
        reg<HsioLevelsVswing>("HsioLevelsVswing");
        reg<HsioLevelsVshiftPos>("HsioLevelsVshiftPos");
        reg<HsioLevelsVshiftNeg>("HsioLevelsVshiftNeg");
        reg<HsioLevelsVterm>("HsioLevelsVterm");
        reg<HsioLevelsVoda>("HsioLevelsVoda");
    }
} //end namespace hsiolevels
