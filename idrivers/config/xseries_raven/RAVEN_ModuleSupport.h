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
 *  RAVEN Module support board.
  
 *   Specialized from Generic XSeries MSB to provide PA calibration and power up functionality
 *   Raven uses an RF32 Msb loaded with the Raven FRU 979-1773 partNumber.
 *     974-1773 / 912-1773 == Raven portModule part number.
 *
*/

#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cTempDS1621.h"

#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"

#include "RAVEN_PortModule.h"
#include "RAVEN_SrcMuxModule.h"
#include "RF32_MuxModule.h"

namespace LTXC
{
    namespace Xseries {

        class RAVEN_ModuleSupport : public Xseries::RF_ModuleSupportBoardV2 {

            RAVEN_PortModule    _mod1; // Port Module 1
            RAVEN_PortModule    _mod2; // Port Module 2
            RF32_MuxModuleBoard _mod3; // LO Mux is an RF32 (1258) mux module
            RAVEN_PortModule    _mod4; // Port Module 3
            RAVEN_PortModule    _mod5; // Port Module 4
            RAVEN_SrcMuxModule  _mod6; // Src Mux

        public:
            RAVEN_ModuleSupport(const Core::InstrumentInfo&, Core::RegisterBus&, const RF_ModuleSupportBoard::ModuleIdTable&, BusSM*);
            virtual ~RAVEN_ModuleSupport();

            void finalizeConstruction() override;

            void hwProbe(Core::HWContext&);
            void selfInit(Core::HWContext&);

            bool hasTemp(bool) const;
            double getTemp(Core::HWContext&,bool) const;
            const Cosmos::TokenCodeSet &getMonitorIds() const;
            double readMonitor(Core::HWContext&, int monId) const;

            Core::InstrumentHistory &instrHistory();
            Core::Eeprom            &calDataStore();

            const RAVEN_PortModule  &getMsbPortModule(int idx) const;
            const RF_BrickModuleV2   &getMsbMuxModule(int idx) const; // Src/Lo are different.
            const RF_BrickModuleV2      &getMsbModule(int idx) const;

            RF_BrickModuleV2 &getMsbModule (int idx);

            bool isAlive(Core::HWContext&, std::ostream *str=0) const;

            // Other support from baseclass methods from Xseries::RF_ModuleSupportBoard

            RAVEN_ModuleSupport(const RAVEN_ModuleSupport&) = delete;            // Disallow copies
            RAVEN_ModuleSupport &operator=(const RAVEN_ModuleSupport&) = delete; // Disallow assignment
        };

    }
}
