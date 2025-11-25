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
 *  RAVEN specialized SrcMuxModule
 *    Handles the specialize power-up sequence.
 *
 */
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_BrickModule.h"

namespace LTXC
{
    namespace Xseries {

        class RAVEN_SrcMuxModule : public Xseries::RF_BrickModuleV2 {
        public:
            RAVEN_SrcMuxModule(Xseries::RF_ModuleSupportBoardV2&, const RF_BrickModule::NameSimId&, int);
            virtual ~RAVEN_SrcMuxModule();
            void hwProbe(Core::HWContext&);
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);
            const Cosmos::TokenCodeSet &getMonitorIds() const;
            double readMonitor(Core::HWContext&, int monId) const;
            RAVEN_SrcMuxModule(const RAVEN_SrcMuxModule&)            = delete; // Disallow copies
            RAVEN_SrcMuxModule &operator=(const RAVEN_SrcMuxModule&) = delete; // Disallow assignment
        };
    }
}
