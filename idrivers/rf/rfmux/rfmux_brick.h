#pragma once
/*************************************************************************\
 * (c) Copyright 2023, Cohu Inc.                                           *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"
#include "UTLRFCommon.h"
//#include "rf/diag/RFDiag.h"                 // UTL::RF_BRICK_MONITOR
#include "rfmux_config.h"

namespace RFMUX {

    class RFMUX_MODULE;
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class RFMUX_BRICK
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class RFMUX_BRICK: 	public LTXC::RFSystem::MsbBrick
    {
    public:
		RFMUX_BRICK(LTXC::Xseries::RF_ModuleSupportBoard&, int);
        ~RFMUX_BRICK();

        bool ProbeModules();

        // returns a pointer to the RFMUX module object
        RFMUX_MODULE* GetModule(UTL::RF_MODULE);

        // initialize brick
        void reset(LTXC::Core::HWContext&, bool full=false);
        
        // read brick FPGA revision
        int readRevision(LTXC::Core::HWContext&);
        
        // dumps the status of all modules
        void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");
        void finalizeConfig(); // detect all the modules

        // Baseclass support items;
        void initialize(LTXC::Core::HWContext&);
        void shutdown(LTXC::Core::HWContext&);
        
        int GetNumModules() { return _numModules; }; //returns number of valid installed modules (in slot 1-4 of brick)
        
    private:

        //UTL::RF_MODULE _modules[RFMUX_PORT_MODULES];   // mux module #
        int _numModules;
        
    };
}