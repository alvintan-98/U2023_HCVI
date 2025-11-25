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

// The classes declared here provide access to the calibration data
// for one PD board through the Unison XML infrastructure

#include "config/phx_pd3x/PD3xGlobals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
namespace PHX_PD3x {

    int const pmuCalRailModeOffset = 80; //addres offset for Mode2 pmu cal coefficients

    // Channel DAC Offset adjust is +/- 5.4% of the 32V PEIC voltage range.  Offset LSB is that
    // value divided by 2^16.  Gain LSB is 0.25 / 2^16, or 0.875 to 1.125.
    double const FV_DAC_LSB_arr[] = { ((32.0 * 0.108) / 65535), (0.25 / 65534.9) };
    double const FI_DAC_LSB_arr[] = { ((0.0054 * 0.108) / 65535), (0.25 / 65534.9) };
    int const maxChanDacRegCode = 65535;
    int const minChanDacRegCode = 0;
    double const maxChanDacRegGain = 1.125;
    double const minChanDacRegGain = 0.875;

    double const pmuFvM1DftlMtEvansC0 = 0.4; // -10% of vmid + 0.5
    double const pmuFvM1DftlMtEvansC1 = 1.09;
    double const pmuFvM2DftlMtEvansC0 = -0.8; // -10% of vmid + 0.5
    double const pmuFvM2DftlMtEvansC1 = 1.09;
    double const chanDacFv0DftlMtEvansC0 = -0.7;// this helps with 25V range negative FV since it struggles to reach -2V
    double const chanDacFv0DftlMtEvansC1 = 1.0;

    // The enum constants are used as array indexes.
    // Do not change their values.
    enum {
        // These ranges used for ADC
        ADC_VRANGE_12p5V = 0,    // -12.5 to +12.5V
        ADC_VRANGE_6p25V,        // 0 to +6.25V, for ADC only
        ADC_VRANGE_MAX_RAIL0     // Max enum val, for iterators
    };
    enum {
        ADC_VRANGE_LPV = 0,      // Low-precision (-2 to +25V)
        ADC_VRANGE_25V,          // 0 to 25V
        ADC_VRANGE_MAX_RAIL1
    };
    enum {
        // These ranges used for everything except ADC
        VRANGE_12p5V = 0,    // -12.5 to +12.5V
        VRANGE_25V,          // 0 to 25V
        VRANGE_MAX
    };
    enum {
        // Measure current range names are TBD
        MI_RANGE_4UA = 0,
        MI_RANGE_40UA,
        MI_RANGE_400UA,
        MI_RANGE_4MA,
        MI_RANGE_MAX
    };

    enum {
        // Resistor select
        RES_953K = 0,
        RES_200K,
        RES_47p5K,
        RES_10p2K,
        RES_2p37K,
        RES_499,
        RES_100,
        RES_200,
        RES_MAX
    };

    enum {
        MDAC_LSB_DAC_N = 0,
        MDAC_LSB_DAC_P,
        MDAC_LSB_DAC_MAX
    };

    enum PD3xPreCalBlocksID {
        // PreCal select
        PMU_FV,
        PMU_VOH,
        PMU_VOL,
    };

    class PD3xCalData : public Core::InstrCal
    {
    public:
        // singleton.
        static PD3xCalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);

        // The value this returns needs to change with the revision of the
        // structure.  The XML nature of the data (eeprom and file) should
        // isolate issues transparently in most cases, however if revision
        // mapping is needed at "load" time, the developer can create a
        // Core::CalData::RevHandler for the associated cal element to provide
        // translation.
        double getCalDataRevision() const;

        // Function to write software cal file data to hw for PMU precal purposes.
        void writePmuPreCalDatatoHw(Core::HWContext &hwc, Core::CalData::Element const &element, PD3xPreCalBlocksID calId);

        struct Adc : public Core::InstrCal::Branch {
            Adc(Core::InstrCal::Characterizer::List&);
            Core::InstrCal::DArray mvRail0;       // ADC Vmeas 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray mvRail1;       // ADC Vmeas 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray miRail0;       // ADC Imeas 4 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray miRail1;       // ADC Imeas 4 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray miCmrrRail0;   // ADC Imeas 4 ranges, C1
            Core::InstrCal::DArray miCmrrRail1;   // ADC Imeas 4 ranges, C1
            // reg = ADC_CAL, ptr = ADC_CAL_P, ena = ADC_CAL_MODE
            // 18-bit coefficients
            // MV0 Mode0  C0,C1,C2,C3
            // MV1 Mode0  C0,C1,C2,C3
            // MI IR0 Mode0  C0,C1,C2,C3
            // MI IR1 Mode0  C0,C1,C2,C3
            // MI IR2 Mode0  C0,C1,C2,C3
            // MI IR3 Mode0  C0,C1,C2,C3
            // MI CMRR IR0 Mode0   C1
            // MI CMRR IR1 Mode0   C1
            // MI CMRR IR2 Mode0   C1
            // MI CMRR IR3 Mode0   C1
            // Repeat the above 10 lines (28 words) for Mode1 (HV rail)
        };

        struct MDacLookUpTable : public Core::InstrCal::IArray {
            MDacLookUpTable(Core::InstrCal::Characterizer::List&);
            Cosmos::ConstArrayOfInt &getDefault(int idx = 0) const;
            // Lookup Table for 10-0 bits of Master Dacs
        };

        struct Dac : public Core::InstrCal::Branch {
            Dac(Core::InstrCal::Characterizer::List&);
            // 1 per 8 chans, 2 ranges, 5 integer values
            // PMU SPI register
            Core::InstrCal::IArray masterDac;
            // 1 per 8 chans, 2 ranges, 2 integer values
            Core::InstrCal::IArray masterDacLSB;
            // MDac firmware Lookup Table for 10-0 bits
            MDacLookUpTable        masterDacLUT;    
            // 5 coarse adjust DACs per channel
            Core::InstrCal::DArray chanDacFv0;       // 2 ranges, offset & gain
            Core::InstrCal::DArray chanDacFv1;       // 2 ranges, offset & gain
            Core::InstrCal::DArray chanDacIol;       // 2 ranges, offset & gain
            Core::InstrCal::DArray chanDacIoh;       // 2 ranges, offset & gain
            Core::InstrCal::DArray chanDacVol;       // 2 ranges, offset & gain, Mt Evans only
            Core::InstrCal::DArray chanDacVoh;       // 2 ranges, offset & gain, Mt Evans only
            // One DAC per board, software cal
            Core::InstrCal::DArray calDac;  // 2 ranges, C0,C1,C2,C3
        };

        struct Ppmu : public Core::InstrCal::Branch {
            Ppmu(Core::InstrCal::Characterizer::List&);

            // FV, VREF, FISRC, FISNK, VCLAMP, ICLAMP
            // are all located in PE_CAL register.
            Core::InstrCal::DArray fv;               // PPMU FV 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray vref;             // VREF for prog load 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray fisrc;            // FI source 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray fisnk;            // FI sink   2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray vClampH;          // 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray vClampL;          // 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray iClampSrc;        // 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray iClampSnk;        // 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray vol;              // Comparator VOL 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray voh;              // Comparator VOH 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray preCalVol;        // Comparator Pre-Cal VOL 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray preCalVoh;        // Comparator Pre-Cal VOH 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray fvCalMI;          // 2 ranges FV cal for MI Cal, C0,C1,C2,C3
            Core::InstrCal::DArray fisrcSubRng;      // FI source 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray fisnkSubRng;      // FI sink   2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray iClampSrcSubRng;  // 2 ranges, C0,C1,C2,C3
            Core::InstrCal::DArray iClampSnkSubRng;  // 2 ranges, C0,C1,C2,C3
        };

        struct Resistor : public Core::InstrCal::Double {
            Resistor(Core::InstrCal::Characterizer::List&);
            const double &getDefault(int idx = 0) const;
            // Software cal 8 resistors per board, scalar value
        };
        struct PathResistance : public Core::InstrCal::Double {
            PathResistance(Core::InstrCal::Characterizer::List&);
            // DUT path resistance per channel, 320 chan, scalar val, software
            // cal
            const double &getDefault(int idx = 0) const;
            // PathRes values are const, always up to date, so needUpdate always
            // returns 0 (false), and isValid returns true.
            const InstrCal::Characterizer *needsUpdate(int t) const {return 0;} ;
            virtual bool isValid() const {return true;} ;
        };

        // sub-class members are declared as public, so the cal program(s) can
        // refer to them by name.
        Adc             adc;
        Dac             dac;
        Ppmu            ppmu;
        Resistor        resistor;
        PathResistance  pathRes;

        enum {
            DFLT_ADC=0,
            DFLT_MASTER_DAC,
            DFLT_CHANNEL_DAC,
            DFLT_COMPARATOR,
            DFLT_LOADS,
            DFLT_PPMU,
            DFLT_RESISTOR,
        };
        // each bit of useDefaults defines whether runtime should use the
        // default cal values or the calibrated cal values (unset).  used for
        // diags only
        Cosmos::BitMask useDefaults;

    private:
        PD3xCalData(const Core::InstrumentInfo&);
        ~PD3xCalData();

        // Disallow copies of any kind.
        PD3xCalData(PD3xCalData const &);
        PD3xCalData &operator=(PD3xCalData const &);
    };
}
}
