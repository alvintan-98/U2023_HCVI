/**
 * Calibration.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/CalibrationInterface.h"
#include "client_lib/Common.h"

class EVO_Calibration;

namespace LTXC
{
    namespace ObjectAccess
    {
        class CalibrationServantImpl : virtual public LTXC::ObjectAccess::CalibrationServant, virtual public ObjectServantImpl
        {
        public:
            CalibrationServantImpl(BaseSymbol * ptr);
            virtual ~CalibrationServantImpl() {}

            EVO_Calibration * GetCalibration();
        };
    }
}
