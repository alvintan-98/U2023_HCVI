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
 *  RF32 specialized PortModule
 *    Handles the specialize power-up sequence.
 *
 */
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_BrickModule.h"

namespace LTXC
{
    namespace Xseries {

        class RF32_PortModuleBoard : public Xseries::RF_BrickModuleV2 {
            int _modVar; // Module variation derived from Id Variation field.
        public:
            RF32_PortModuleBoard(Xseries::RF_ModuleSupportBoardV2&, const RF_BrickModule::NameSimId&, int);
            virtual ~RF32_PortModuleBoard();
            bool isVar30() const;
            void hwProbe(Core::HWContext&);
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);
            void calibratePA(Core::HWContext&, int, bool saveToFlash=true);
            const Cosmos::TokenCodeSet &getMonitorIds() const;
            double readMonitor(Core::HWContext&, int monId) const;
            RF32_PortModuleBoard(const RF32_PortModuleBoard&)            = delete; // Disallow copies
            RF32_PortModuleBoard &operator=(const RF32_PortModuleBoard&) = delete; // Disallow assignment
        };
    }
}
