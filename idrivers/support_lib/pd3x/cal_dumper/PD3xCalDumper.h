#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, have no license to use or exploit this               *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "/vobs/lc-comp/cosmos/cosmlib/array/ArrayDefinitions.h"  // for ArrayOfDouble
#include <map>
#include "cosmlib/token/Token.h"
#include "cosmlib/bitmask/BitMask.h"
#include "testerbus/resource/Resource.h" // For ResourceItemList
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "cosmlib/numeric/EngValue.h"  // for Cosmos::SecondsValue

#include <iostream>

namespace LTXC {
    namespace Core
    {
        class Register;
        class HWContext;
    }
    // Temporary code: will move this to /vobs/lc-comp/cosmos/cosmlib/numeric/EngValue.h in U1909 
    namespace Cosmos {  
        //! This can be used for Ohms values.
        class OhmsValue : public BaseEngValue {
        public:
            //! Sets the unit to be "O".
            OhmsValue(double val = 0.0) : BaseEngValue(val, "o") {}
            //! Parses a voltage value. See BaseEngValue for parsing info.
            OhmsValue(const std::string &val, double dflt=0.0, unsigned int *offs=0):
            BaseEngValue(val,dflt,offs,"o") {}

        private:
        };
    }
    namespace PHX_PD3x {

        int const TAB(11);
        std::string const blankLine ("               ");
        std::string const dashLine  (" -----------------");
        std::string const dashLine2 (" ----------");
        std::string const dashLine3 (" --------------");
        
        //Rail parameter names
        std::string const rail_0 = "r0";
        std::string const rail_1 = "r1";

        // PD3xCalDumper and PD3xCalData are simply both part of the same name space:
        // LTXC::PHX_PD3x
        class PD3xCalDumper {

        public:
            // Default constuctor
            PD3xCalDumper(Core::Resource & rsrc, int adcId, int slotId);
            void dump(); // dump all channels on this ADC
            void dump(const Core::Resource & rsrc); // dump a specified channel resource
            void dump(const int chanNum); // dump a specified channel (a 1 base number)
            void dump(const std::string& railId); //dump a given rail on all slots
            void dump(const int chanNum, const std::string& railId); // dump a specified rail on a specified slot and channel

            void displayMasterDacHeader();
            void displayMasterDac();

            void displayMasterDacLSBHeader();
            void displayMasterDacLSB();

            void displayResistorHeader();
            void displayResistor();
            
            void displayChannelDacHeader();
            void displayChannelDac(const int channelSelect);
            
        private:
            PD3xCalDumper(const PD3xCalDumper&); // Disables the copy contructor
            PD3xCalDumper & operator=(const PD3xCalDumper&); // Disables the assignment operator

            const std::string getPadding(int chanNum);
            void printLine(
                std::string const & preStr,
                std::string const & perColStr,
                int numOfCol,
                std::string const & perColStr2 = "",
                int numOfCol2 = 0);
            void printHeader(std::string const& header);
            const int getRail(const std::string& rail);
            const std::string rail2String(const int rail);

            //void displayResistor(PD3xCalData const & calData);

            //ADC_CAL MV CMRR
            void displayMvCmrrHeader(const int rail);
            void displayMvCmrrSw(const int chanId, const int rail, PD3xCalData const & calData);
            void displayMvCmrrHw(const int chanId, const int rail, Core::Register & reg);
            
            //ADC_CAL MI
            void displayMiHeader();
            void displayMiSw(const int chanId, const int rail, PD3xCalData const & calData);
            void displayMiHw(const int chanId, const int rail, Core::Register & reg);
            
            //PMU helpers
            void pmuSwValue(const int index, const int rail, Cosmos::ConstArrayOfDouble const &Coeff, const bool voltage);
            void pmuHwValue(const int offset, const int rail, Core::Register & reg);
         
            //PE_CAL "FV", "Vref", "VclampHi", "VclampLo"
            void displayFvVrfVclmphVclmplHeader(); 
            void displayFvVrfVclmphVclmplSw(const int chanId, const int rail, PD3xCalData const & calData);
            void displayFvVrfVclmphVclmplHw(const int chanId, const int rail, Core::Register & reg);

            //PE_CAL "Isnk", "Isrc", "IClamp+", "Iclamp-"
            void displayIsnkIsrcIclmphIclmpLHeader(); 
            void displayIsnkIsrcIclmphIclmpLSw(const int chanId, const int rail, PD3xCalData const & calData);
            void displayIsnkIsrcIclmphIclmpLHw(const int chanId, const int rail, Core::Register & reg);

            //PE_CAL "IsnkSubRng", "IsrcSubRng", "IClamp+SubRng", "Iclamp-SubRng"
            void displayIsnkIsrcIclmphIclmpLSubRngHeader(); 
            void displayIsnkIsrcIclmphIclmpLSubRngSw(const int chanId, const int rail, PD3xCalData const & calData);
            void displayIsnkIsrcIclmphIclmpLSubRngHw(const int chanId, const int rail, Core::Register & reg);

            //PE_CAL  "Voh", "Vol"
            void displayVohVolHeader(); 
            void displayVohVolSw(const int chanId, const int rail, PD3xCalData const & calData);
            void displayVohVolHw(const int chanId, const int rail, Core::Register & reg);
                        
            // "Local" variables
            int adcId;
            int slotId;
            Core::Resource adcRsrc;
        };
    };
}

