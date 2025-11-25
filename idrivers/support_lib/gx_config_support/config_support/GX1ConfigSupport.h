#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  GX1 Config Support methods.  These are implemented as ITA-CAP interfaces.
 *  For the Phoenix architecture a PllSync Support ITA area has been created.
 *   ITA = Interface to Tester Abstraction.
 *    This is registered as the capArea: hw.Phoenix.PllSync
 *      This supports the invoke token:  PllReset
 *
 *   Usage:
 *    CapArea::Pointer myCap = CapArea::rootArea(""); // Get local process Cap Area.
 *    x.setS  ("TesterBus.Resource", "<rsrcName>") // Select Resources needing reset
 *    x.invoke("hw.Phoenix.PllSync.PllReset"); //  This will iterate through all selected resources performing a Pll Reset.
 *
*/
/*
 * History:
 *   20150422 Niraj Rangwala
*/

#include "config/infrastructures/PhxInfrastruc/itaconnect/PllSyncSupport.h"

namespace LTXC {
    namespace PHX_GX1 {

        // This class contains methods which are needed by Config driver as well as other support driver.
        class GX1ConfigSupport : public Phoenix::ItaConnect::PllSyncSupport::Factory {
            class GxPllSyncItaDvr : public Phoenix::ItaConnect::PllSyncSupport {
            public:
				GxPllSyncItaDvr(GX1ConfigSupport&);
				~GxPllSyncItaDvr(); 
				GxPllSyncItaDvr(const GxPllSyncItaDvr&) = delete; // No copies
                GxPllSyncItaDvr &operator=(const GxPllSyncItaDvr&) = delete; // No assignment

				void invokePllReset(const Cosmos::Token&, Core::ItaContext&);
                void getPllCheck(const Cosmos::Token&, bool &check, Core::ItaContext &cxt);
            };

            GxPllSyncItaDvr *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*);
            ~GX1ConfigSupport();

        public:
            GX1ConfigSupport(Core::InstrumentTypeInfo&); // Create one per type.
            GX1ConfigSupport(const GX1ConfigSupport&) = delete; // No copies
            GX1ConfigSupport &operator=(const GX1ConfigSupport&) = delete; // No assignment

            static void ResetExtPllUnlock(Core::HWContext &hwc);
        }; // class GX1ConfigSupport

    }; // end namespace PHX_GX1
}; // end namespace LTXC
