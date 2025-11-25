/*
 * @file RFMUX_MSBConfigHelper.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#pragma once
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC
{
    namespace Xseries
    {
        class MSBConfigHelper : public RF_ModuleSupportBoard::ConfigHelper
        {
        public:
            MSBConfigHelper(RF_ModuleSupportBoard &);
            ~MSBConfigHelper();
            void checkPower(Core::HWContext &);
            unsigned int readFpgaRev(Core::HWContext &);
            void addTestRegisters(Core::TestSupport::RegisterSet &);
            double readMonitor(Core::HWContext &hwc, int moduleId, int monitorId);
            void selfReset(Core::HWContext &);
        };
    }
}