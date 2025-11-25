#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one VI100 board through the Unison XML infrastructure

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
    namespace PHX_VI100 {
        // The enum constants are used as array indexes.
        enum {
            RES_1M = 0,
            RES_100K,
            RES_10K,
            RES_1K,
            RES_100,
            RES_10,
            RES_1,
            RES_0P5
        };
        
        enum {
            Outlet = 0,
            Inlet_Motherboard = 1,
            Inlet_Ridercard = 2,
            Power = 3,
            DutIO = 4
        };
        
        enum {
            MI_RANGE_500NA = 0,
            MI_RANGE_5UA,
            MI_RANGE_50UA,
            MI_RANGE_500UA,
            MI_RANGE_5MA,
            MI_RANGE_50MA,
            MI_RANGE_500MA
        };
        
        enum {
            MICmrr_RANGE_500NA = 0,
            MICmrr_RANGE_5UA,
            MICmrr_RANGE_50UA,
            MICmrr_RANGE_500UA,
            MICmrr_RANGE_5MA,
            MICmrr_RANGE_50MA,
            MICmrr_RANGE_500MA
        };
        
        enum {
            MV_RANGE_1P25V = 0,
            MV_RANGE_2P5V,
            MV_RANGE_5V,
            MV_RANGE_10V,
            MV_RANGE_25V,
            MV_RANGE_50V,
            MV_RANGE_100V,
        };
        
        enum {
            DiffMV_RANGE_3V = 0,
            DiffMV_RANGE_3VUni,
            DiffMV_RANGE_6V
        };
        
        enum {
            DiffMVCmrr_RANGE_3V = 0,
            DiffMVCmrr_RANGE_3VUni,
            DiffMVCmrr_RANGE_6V
        };
        
        enum {
            FI_RANGE_500NA = 0,
            FI_RANGE_5UA,
            FI_RANGE_50UA,
            FI_RANGE_500UA,
            FI_RANGE_5MA,
            FI_RANGE_50MA,
            FI_RANGE_500MA,
        };
        
        enum {
            FICmrr_RANGE_500NA = 0,
            FICmrr_RANGE_5UA,
            FICmrr_RANGE_50UA,
            FICmrr_RANGE_500UA,
            FICmrr_RANGE_5MA,
            FICmrr_RANGE_50MA,
            FICmrr_RANGE_500MA,
        };
        
        enum {
            FV_RANGE_2P5V = 0,
            FV_RNAGE_5V,
            FV_RANGE_10V,
            FV_RNAGE_25V,
            FV_RNAGE_50V,
            FV_RANGE_100V
        };
        
        const int MAX_MI_RANGES = 7;
        const int MAX_MICMRR_RANGES = 7;
        const int MAX_MV_RANGES = 7;
        const int MAX_DIFFMV_RANGES = 3;
        const int MAX_DIFFMVCMRR_RANGES = 3;
        const int MAX_FI_RANGES = 7;
        const int MAX_FICMRR_RANGES = 7;
        const int MAX_FV_RANGES = 6;
        const int MAX_RES = 8;
        const int MAX_VCLAMP_RANGES = 1;
        const int MAX_ICLAMP_RANGES = 7;
        const int MAX_ICLAMPCMRR_RANGES = 7;
        const int MAX_RAIL_RANGES = 1;
        const int MAX_TEMPERATURE = 5;
        const int MAX_CPINTEMPERATURE = 5;
        const int MAX_PA164TEMPERATURE = 32;
        const int MAX_FDACTEMPERATURE = 8;
        const int MAX_VICTEMPERATURE = 2;
        
        class VI100CalData : public Core::InstrCal
        {
        public:
            // singleton for System (DCV) Cal tables
            static VI100CalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);
            
            // singleton for Focus Cal tables
            static VI100CalData *referenceFocusCal(const std::string &context, Core::InstrumentInfo const &info);

            ~VI100CalData();            
    
            // The value this returns needs to change with the revision of the structure.
            // The XML nature of the data (eeprom and file) should isolate issues transparently
            //  however if revision mapping is needed at "load" time, the developer can create a
            //  Core::CalData::RevHandler for the associated cal element to provide translation.
            double getCalDataRevision() const;
            
            struct Adc : public Core::InstrCal::Branch {
                Adc(Core::InstrCal::Characterizer::List&);
                Core::InstrCal::DArray mi;
                Core::InstrCal::DArray miCmrrL;
                Core::InstrCal::DArray miCmrrH;
                Core::InstrCal::DArray mv;
                Core::InstrCal::DArray diffmv;
                Core::InstrCal::DArray diffmvCmrrL;
                Core::InstrCal::DArray diffmvCmrrH;
                Core::InstrCal::DArray miCmrrSlope;//used to calculate the CMRR and MI calfactors
            };
            
            struct Dac : public Core::InstrCal::Branch {
                Dac(Core::InstrCal::Characterizer::List&);
                Core::InstrCal::DArray fi;
                Core::InstrCal::DArray fiCmrrL;
                Core::InstrCal::DArray fiCmrrH;
                Core::InstrCal::DArray fv;
                Core::InstrCal::DArray vClampH;
                Core::InstrCal::DArray vClampL;
                Core::InstrCal::DArray iClampSrc;
                Core::InstrCal::DArray iClampSnk;
                Core::InstrCal::DArray iClampCmrrL;
                Core::InstrCal::DArray iClampCmrrH;
            };

            struct Temperature : public Core::InstrCal::Branch {
                Temperature(Core::InstrCal::Characterizer::List&);
                Core::InstrCal::DArray cpin;
                Core::InstrCal::DArray pa164;
                Core::InstrCal::DArray fdac;
                Core::InstrCal::DArray vic;
            };
            
            struct Rail : public Core::InstrCal::Branch {
                Rail(Core::InstrCal::Characterizer::List&);
                Core::InstrCal::DArray railPos;
                Core::InstrCal::DArray railNeg;
            };
            
            struct Resistor : public Core::InstrCal::DArray {
                Resistor(Core::InstrCal::Characterizer::List&);
                Cosmos::ConstArrayOfDouble &getDefault(int idx = 0) const;
            };
            struct Meter : public Core::InstrCal::Double {
                Meter(Core::InstrCal::Characterizer::List&);
                const double &getDefault(int idx = 0) const;
            };
            Adc         adc;
            Dac         dac;
            Rail        rail;
            Resistor    resistor;
            Meter       meter;
            Temperature temperature;
            
            // each bit of useDefaults defines whether runtime should use the
            // default cal values or the calibrated cal values (unset). used for
            // diags only
            Cosmos::BitMask useDefaults;
            
        private:
            VI100CalData(const Core::InstrumentInfo&);
            VI100CalData(const std::string& context, const Core::InstrumentInfo&);
            
            // Disallow copies of any kind.
            VI100CalData(VI100CalData const &) = delete;
            VI100CalData &operator=(VI100CalData const &) = delete;
        };
    }
}
