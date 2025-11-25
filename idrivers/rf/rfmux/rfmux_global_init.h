/*
 * @file rfmux_global_init.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          05/23/2023           Created.
 *
 */

#pragma once
#include "dev/UTLRFSetupManager.h"
#include "rfmux_source_api.h"

namespace RFMUX
{
    extern UTL_RFMUX_PR_SOURCE_SETUP* RFMUXSourceSetup;

    class GlobalInit 
    { 
    public:
	    UTL_RF_SETUP_MANAGER *setupMgr;

        static const GlobalInit &get() {
            static GlobalInit* self (new GlobalInit()); // Compiler assures one time thread-safe instantiation
            return *self;
        }

    private:
        GlobalInit() : setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager()){}
        ~GlobalInit() {}
    };
}
