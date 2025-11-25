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
 *  RD specialized MSB
 *    Handles the specialize power-up / PA calibration sequence.
 *
 */
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_BrickModule.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "testerbus/xdb/RegTypes.h"

namespace LTXC
{
    namespace Xseries {

        class RD_ModuleSupport;
        class RD_PortModuleBoard : public Xseries::RF_BrickModuleV2 {
        public:
            RD_PortModuleBoard(Xseries::RF_ModuleSupportBoardV2&, const RF_BrickModule::NameSimId&, int);
            virtual ~RD_PortModuleBoard();
            void hwProbe(Core::HWContext&);
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);
            void calibratePA(Core::HWContext&, int, bool saveToFlash=true);
            const Cosmos::TokenCodeSet &getMonitorIds() const;
            double readMonitor(Core::HWContext&, int monId) const;
            RD_PortModuleBoard(const RD_PortModuleBoard&)            = delete; // Disallow copies
            RD_PortModuleBoard &operator=(const RD_PortModuleBoard&) = delete; // Disallow assignment
        };
    }
}
