#pragma once
/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  RF32 Module support board.
  
 *   Specialized from Generic XSeries MSB to provide PA calibration and power up functionality
 *
*/

#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cTempDS1621.h"

#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"

#include "RF32_PortModule.h"
#include "RF32_MuxModule.h"


namespace LTXC
{
    namespace Xseries {

        class RF32_ModuleSupport : public Xseries::RF_ModuleSupportBoardV2 {

            RF32_MuxModuleBoard  _mod0; // Mux B
            RF32_PortModuleBoard _mod1; // Port Module 1
            RF32_PortModuleBoard _mod2; // Port Module 2
            RF32_MuxModuleBoard  _mod3; // LO Mux
            RF32_PortModuleBoard _mod4; // Port Module 3
            RF32_PortModuleBoard _mod5; // Port Module 4
            RF32_MuxModuleBoard  _mod6; // Mux A

        public:
            RF32_ModuleSupport(const Core::InstrumentInfo&, Core::RegisterBus&, const RF_ModuleSupportBoard::ModuleIdTable&, BusSM*);
            virtual ~RF32_ModuleSupport();

            void finalizeConstruction() override;

            void hwProbe(Core::HWContext&);
            void selfInit(Core::HWContext&);

            bool hasTemp(bool) const;
            double getTemp(Core::HWContext&,bool) const;
            const Cosmos::TokenCodeSet &getMonitorIds() const;
            double readMonitor(Core::HWContext&, int monId) const;

            Core::InstrumentHistory &instrHistory();
            Core::Eeprom            &calDataStore();

            const RF32_PortModuleBoard &getMsbPortModule(int idx) const;
            const RF32_MuxModuleBoard &getMsbMuxModule(int idx) const;
            const RF_BrickModuleV2 &getMsbModule (int idx) const;

            RF_BrickModuleV2 &getMsbModule (int idx);

            bool isAlive(Core::HWContext&, std::ostream *str=0) const;

            // Other support from baseclass methods from Xseries::RF_ModuleSupportBoard

            RF32_ModuleSupport(const RF32_ModuleSupport&) = delete;            // Disallow copies
            RF32_ModuleSupport &operator=(const RF32_ModuleSupport&) = delete; // Disallow assignment
        };

    }
}
