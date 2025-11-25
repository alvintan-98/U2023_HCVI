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
 *  RF32 specialized MuxModule
 *    Handles the specialize power-up sequence.
 *
 */
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_BrickModule.h"

namespace LTXC
{
    namespace Xseries {

        class RF32_MuxModuleBoard : public Xseries::RF_BrickModuleV2 {
        public:
            RF32_MuxModuleBoard(Xseries::RF_ModuleSupportBoardV2&, const RF_BrickModule::NameSimId&, int);
            virtual ~RF32_MuxModuleBoard();
            void hwProbe(Core::HWContext&);
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);
            const Cosmos::TokenCodeSet &getMonitorIds() const;
            double readMonitor(Core::HWContext&, int monId) const;
            RF32_MuxModuleBoard(const RF32_MuxModuleBoard&)            = delete; // Disallow copies
            RF32_MuxModuleBoard &operator=(const RF32_MuxModuleBoard&) = delete; // Disallow assignment
        };
    }
}
