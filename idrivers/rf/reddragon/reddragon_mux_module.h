#pragma once
/*************************************************************************\
* (c) Copyright 2019-2023 Cohu Inc.                                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_mux_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "reddragon_module.h"
#include "rf/diag/RFDiag.h" // RF_MUX_MODE

namespace REDDRAGON
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class REDDRAGON_MUX_MODULE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class REDDRAGON_MUX_MODULE : public REDDRAGON_MODULE
	{
    public:
        REDDRAGON_MUX_MODULE(LTXC::Xseries::RF_BrickModule&, UTL::RF_MODULE);

        // Reset module to MAX DSA and all port output terminated to ground.
        void reset(LTXC::Core::HWContext&, bool full=true);

        // Resets port output terminated to 50ohm ground.
        void resetPort(LTXC::Core::HWContext&, const bool ports[]);
        void resetPort(LTXC::Core::HWContext&, UTL::RF_PORT port=UTL::RF_PORT_ALL);
			
        // setups both the input and output paths 
        void set(LTXC::Core::HWContext&, UTL::RF_MUX_MODE, const bool ports[], double dsa_in = RF_DSA_IGNORE, double dsa_out = RF_DSA_IGNORE, bool gain = false);
        void set(LTXC::Core::HWContext&, UTL::RF_MUX_MODE, double dsa_in, UTL::RF_PORT, double dsa_out, bool gain, bool split = true);

        // setups the input path & DSA or DSA only
        void setInput(LTXC::Core::HWContext&, UTL::RF_MUX_MODE, double inputDSA = RF_DSA_IGNORE);
        void setInputDSA(LTXC::Core::HWContext&, UTL::RF_MUX_MODE, double inputDSA = RF_DSA_IGNORE);
        double getInputDSA(UTL::RF_MUX_MODE mode);
			
        // setups the output path from 1 to all 4 ports & DSA or DSA only
        void setOutput(LTXC::Core::HWContext&, double dsa, const bool ports[], bool gain = false);
        void setOutput(LTXC::Core::HWContext&, double dsa, UTL::RF_PORT, bool gain = false);
        void setOutputDSA(LTXC::Core::HWContext&, double dsa, UTL::RF_PORT port = UTL::RF_PORT_ALL);
        double getOutputDSA(UTL::RF_PORT port);

        // ---------- DCV SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // flips an individual swicth
        void flipSwitch(LTXC::Core::HWContext&, UTL::RF_MUX_SWITCH switch_);

        // dump
        virtual void Dump();

        void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");
        
    private:
        // Mux module input control
        void setInputMode(LTXC::Core::Register&, UTL::RF_MUX_MODE mode);
        void setInputDSA(LTXC::Core::Register&, UTL::RF_MUX_MODE mode, double dsa);
        // Mux module output control
        void setOutputDSA(LTXC::Core::Register&, double dsa, UTL::RF_PORT port = UTL::RF_PORT_ALL);
        void resetPorts(LTXC::Core::Register&, const bool ports[]); // Opens output relay and maxes out associated DSA
        void setOutputGain(LTXC::Core::Register&, bool gain, const bool ports[]); // Enables output ports and selects gain type.

        // local cache			
        UTL::RF_MUX_MODE _inputMode;
        bool _gain[4];           // output gain selected.
        bool _terminated[4];     // Output terminated.
	};
}
