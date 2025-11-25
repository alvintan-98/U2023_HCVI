#pragma once
/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"
#include "UTLRFCommon.h"
#include "rf/diag/RFDiag.h"                 // UTL::RF_BRICK_MONITOR

namespace REDDRAGON {

    class REDDRAGON_MODULE;
    class REDDRAGON_MUX_MODULE;
    class REDDRAGON_PORT_MODULE;
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class REDDRAGON_RFBRICK renamed
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class REDDRAGON_RFBRICK: 	public LTXC::RFSystem::MsbBrick
    {
    public:
		REDDRAGON_RFBRICK(LTXC::Xseries::RF_ModuleSupportBoard&, int);
        ~REDDRAGON_RFBRICK();

        bool ProbeModules();

        // returns a pointer to the module object by module # (RF_MODULE_1..RF_MODULE_8)
        REDDRAGON_MODULE* GetModule(UTL::RF_MODULE);

        // returns a pointer to the mux module object by module # (RF_MODULE_1..RF_MODULE_3)
        REDDRAGON_MUX_MODULE *GetMuxModule(UTL::RF_MODULE);

        // returns a pointer to the mux module object
        REDDRAGON_MUX_MODULE* GetLOMuxModule();

        // returns a pointer to the port module object
        REDDRAGON_PORT_MODULE* GetPortModule(UTL::RF_MODULE);

        // initialize brick
        void reset(LTXC::Core::HWContext&, bool full=false);

        // Control of the IF path to the DSP / Monitor.
        void setPortIFPath(LTXC::Core::HWContext&, UTL::RF_MODULE, UTL::RF_MSB_FILTER, double dsa, bool useDig);
        void connectIFOutput(LTXC::Core::HWContext&, UTL::RF_MODULE, UTL::RF_IF_OUTPUT);
        void setIFFilter(LTXC::Core::HWContext&, UTL::RF_MODULE, UTL::RF_MSB_FILTER);
        void setIFDSA(LTXC::Core::HWContext&, UTL::RF_MODULE, double dsa);

        UTL::RF_MSB_FILTER GetIFFilter(UTL::RF_MODULE module) const;
        int GetDigSwitchState(UTL::RF_MODULE) const;
        double GetIFDSA(UTL::RF_MODULE module) const;

        // dumps the status of all modules
        void Dump();
        void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

        // Baseclass support items;
        void initialize(LTXC::Core::HWContext&);
        void shutdown(LTXC::Core::HWContext&);

    private:
        // HW Programming setion.
        void setIFFilter(LTXC::Core::Register&, UTL::RF_MODULE, UTL::RF_MSB_FILTER);
        void connectIFOutput(LTXC::Core::Register&, UTL::RF_MODULE, UTL::RF_IF_OUTPUT);
        void setIFDSA(LTXC::Core::Register&, UTL::RF_MODULE, double dsa);
        double getIFDSA(UTL::RF_MODULE);


        std::map<UTL::RF_MODULE, UTL::RF_MSB_FILTER> _filter;
        std::map<UTL::RF_MODULE, int> _digSwitchState;
        std::map<UTL::RF_MODULE, double> _dsaValue;

        enum { MAX_MUX_MODULES = 4, MAX_PORT_MODULES = 4 };
        UTL::RF_MODULE _mux_modules[MAX_MUX_MODULES];   // mux module #
        UTL::RF_MODULE _port_modules[MAX_PORT_MODULES]; // port module #
        UTL::RF_MODULE _lo_mux_module;               // lo mux module #

        bool _monitor;
    };
}
