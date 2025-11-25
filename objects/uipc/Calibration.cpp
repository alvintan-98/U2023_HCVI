/**
 * Calibration.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "Calibration.h"
#include "Calibration.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<CALIBRATION_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<CalibrationServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<CALIBRATION_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Calibration(name.c_str());
        }

        CalibrationServantImpl::CalibrationServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
      
        EVO_Calibration * CalibrationServantImpl::GetCalibration()
        {
            EVO_Calibration * calibration = static_cast<EVO_Calibration*>(getBaseSymbol());
            if (!calibration)
                throw std::runtime_error("Invalid object");
            return calibration;
        }
    }
}
