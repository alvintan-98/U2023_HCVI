#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one HCVI board through the Unison XML infrastructure

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
    namespace PHX_HCVI {
        // The enum constants are used as array indexes.
        enum {
            MI_RANGE_5UA = 0,
            MI_RANGE_50UA,
            MI_RANGE_500UA,
            MI_RANGE_5MA,
            MI_RANGE_50MA,
            MI_RANGE_500MA,
            MI_RANGE_5A,
            MI_RANGE_30A,
            MAX_MI_RANGES
        };
                
        enum {
            MV_RANGE_0P1V = 0,
            MV_RANGE_1V,
            MV_RANGE_2P5V,
            MV_RANGE_5V,
            MV_RANGE_10V,
            MV_RANGE_25V,
            MV_RANGE_60V,
            MAX_MV_RANGES
        };
                
        enum {
            FI_RANGE_5UA = 0,
            FI_RANGE_50UA,
            FI_RANGE_500UA,
            FI_RANGE_5MA,
            FI_RANGE_50MA,
            FI_RANGE_500MA,
            FI_RANGE_5A,
            FI_RANGE_30A,
            MAX_FI_RANGES
        };
        
        enum {
            FV_RANGE_2P5V = 0,
            FV_RANGE_5V,
            FV_RANGE_10V,
            FV_RANGE_25V,
            FV_RANGE_60V,
            MAX_FV_RANGES
        };

        enum {
            RES_100K = 0,
            RES_10K,
            RES_1K,
            RES_100,
            RES_10,
            RES_1,
            RES_0P1,
            RES_0P0167,
            MAX_RES
        };

        enum {
            POS_RAIL = 0,
            NEG_RAIL,
            MAX_RAILS
        };
        
        const int MAX_CPINTEMPERATURE = 4;
        
        class HCVICalData : public Core::InstrCal
        {
        public:
            // singleton for System (DCV) Cal tables
            static HCVICalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);
            
            ~HCVICalData();            
    
            // The value this returns needs to change with the revision of the structure.
            // The XML nature of the data (eeprom and file) should isolate issues transparently
            //  however if revision mapping is needed at "load" time, the developer can create a
            //  Core::CalData::RevHandler for the associated cal element to provide translation.
            double getCalDataRevision() const;
            
            struct Adc : public Core::InstrCal::Branch {
                Adc(Core::InstrCal::Characterizer::List&);
                Core::InstrCal::DArray mi;
                Core::InstrCal::DArray mv;
            };
            
            struct Dac : public Core::InstrCal::Branch {
                Dac(Core::InstrCal::Characterizer::List&);
                Core::InstrCal::DArray fi;
                Core::InstrCal::DArray fv;
            };

            struct Resistor : public Core::InstrCal::Double {
                Resistor(Core::InstrCal::Characterizer::List&);
                const double &getDefault(int idx = 0) const;
            };

            struct Temperature : public Core::InstrCal::Branch {
                Temperature(Core::InstrCal::Characterizer::List&);
                Core::InstrCal::DArray cpin;
            };

            Adc      adc;
            Dac      dac;
            Resistor resistor;
            Core::InstrCal::DArray rail;
            Temperature temperature;         

            // each bit of useDefaults defines whether runtime should use the
            // default cal values or the calibrated cal values (unset). used for
            // diags only.
            // MI and MV are hardware cals not applied in the idriver. Caller
            // will call writeDefaultsToHw() for those modes.
            enum {HCVI_FV=0, HCVI_FI, HCVI_RAILS};
            Cosmos::BitMask useDefaults;

        private:
            HCVICalData(const Core::InstrumentInfo&);
            HCVICalData(const std::string& context, const Core::InstrumentInfo&);

            // Disallow copies of any kind.
            HCVICalData(HCVICalData const &) = delete;
            HCVICalData &operator=(HCVICalData const &) = delete;
        };
    }
}

