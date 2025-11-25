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
 *  ReddragonIF Module support board.
  
 *   Specialized from Generic XSeries MSB due to provide proper PA calibration and power up functionality
 *
*/

#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cTempDS1621.h"

#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"

#include "RD_BRICKPortModuleBoard.h"
#include "RD_BRICKMuxModuleBoard.h"



namespace LTXC
{
    namespace Xseries {

       // class BusSM;

        class RD_ModuleSupport : public Xseries::RF_ModuleSupportBoardV2 {

            RD_MuxModuleBoard  _mod0; // Mux B
            RD_PortModuleBoard _mod1; // Port Module 1
            RD_PortModuleBoard _mod2; // Port Module 2
            RD_MuxModuleBoard  _mod3; // LO Mux
            RD_PortModuleBoard _mod4; // Port Module 3
            RD_PortModuleBoard _mod5; // Port Module 4
            RD_MuxModuleBoard  _mod6; // Mux A

        public:
            RD_ModuleSupport(const Core::InstrumentInfo&, Core::RegisterBus&, const Xseries::RF_ModuleSupportBoard::ModuleIdTable&, BusSM*);
            virtual ~RD_ModuleSupport();

            void finalizeConstruction() override;

            void hwProbe(Core::HWContext&);
            void selfInit(Core::HWContext&);

            bool hasTemp(bool) const;
            double getTemp(Core::HWContext&,bool) const;
            const Cosmos::TokenCodeSet &getMonitorIds() const;
            double readMonitor(Core::HWContext&, int monId) const;

            Core::InstrumentHistory &instrHistory();
            Core::Eeprom            &calDataStore();

            const RD_PortModuleBoard &getMsbPortModule(int idx) const;
            const RD_MuxModuleBoard &getMsbMuxModule(int idx) const;
            const RF_BrickModuleV2 &getMsbModule (int idx) const;

            RF_BrickModuleV2 &getMsbModule (int idx);

            bool isAlive(Core::HWContext&, std::ostream *str=0) const;

            // Other support from baseclass methods from Xseries::RF_ModuleSupportBoard

            RD_ModuleSupport(const RD_ModuleSupport&) = delete;            // Disallow copies
            RD_ModuleSupport &operator=(const RD_ModuleSupport&) = delete; // Disallow assignment
        };

    }
}
