#pragma once
/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one AT1x board through the Unison XML infrastructure

#include <cmath>
#include "config/phx_at1x/at1xGlobals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"  //AT1x register defs

namespace LTXC {
  double const ATTENUATED_DIVIDER(10.56);

  namespace AT1x {

    // The enum constants are used as array indexes.
    enum RangeType { // AT1x measure current ranges.
      RANGE_POS = 0,
      RANGE_NEG,
      MAX_RANGES
    };

    enum AdcSectionType {
      ADC_SECTION0 = 0,
      ADC_SECTION1,
      ADC_SECTION2,
      ADC_SECTION3,
      ADC_SECTION4,
      ADC_SECTION5,
      ADC_SECTION6,
      ADC_SECTION7,
      MAX_ADC_SECTIONS
    };

    int const WFMS_INPUT_VOLTAGE_POINTS(9);

    double const HW_WF_VCAL_OFFSET_VAL_LSB(1.77e-3);
    int const HW_WF_VCAL_OFFSET_VAL(0xFF);

    class AT1xCalData : public Core::InstrCal
    {
    public:
      // singleton.
      static AT1xCalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);

      // The value this returns needs to change with the revision of the structure.
      // The XML nature of the data (eeprom and file) should isolate issues transparently
      //  however if revision mapping is needed at "load" time, the developer can create a
      //  Core::CalData::RevHandler for the associated cal element to provide translation.
      double getCalDataRevision() const;

      // sub-class members are declared as public, so the cal program(s) can
      // refer to them by name.  Their member data is private, however, so data
      // integrity is maintained.


      struct Ppmu : public Core::InstrCal::Branch {
        Ppmu(Core::InstrCal::Characterizer::List&);
        Core::InstrCal::DArray mi;
        Core::InstrCal::DArray fv;
      };

      struct Cmr : public Core::InstrCal::Branch {
        Cmr(Core::InstrCal::Characterizer::List&);
        Core::InstrCal::DArray cmrr; // Common mode gain correction. nanoAmp/Volt
      };

      struct LinVTerm : public Core::InstrCal::Branch {
        LinVTerm(Core::InstrCal::Characterizer::List&);
        Core::InstrCal::DArray vterm;
      };

      struct WfmsHwOffset : public Core::InstrCal::Branch {
        WfmsHwOffset(Core::InstrCal::Characterizer::List&);
        Core::InstrCal::DArray hwOffset;
      };

      struct WfmsInputVoltage : public Core::InstrCal::Branch {
        WfmsInputVoltage(Core::InstrCal::Characterizer::List&);
        Core::InstrCal::DArray inputVoltage;
      };

      // keep this field for back compatibility with older release
      struct WfmsAdc : public Core::InstrCal::Branch {
        WfmsAdc(Core::InstrCal::Characterizer::List&);
        Core::InstrCal::DArray adc;
      };

      struct Wfms : public Core::InstrCal::Branch {
        Wfms(Core::InstrCal::Characterizer::List&);
        Core::InstrCal::DArray mv;
      };

      struct CentralCal : public Core::InstrCal::Branch {
        CentralCal(Core::InstrCal::Characterizer::List&);

        class Resistor : public Core::InstrCal::Double {
        public:
          Resistor(Core::InstrCal::Characterizer::List &parent);
          ~Resistor() {}
          
          const double getDefault() const;
          
        private: // Disallow copies of any kind.
          Resistor(Resistor const &) = delete;
          Resistor &operator=(Resistor const &) = delete;
        };
        
        Resistor resistor;
        Core::InstrCal::DArray attenuator;
        Core::InstrCal::DArray noAttenuator;
      }; 

      struct TimingCal : public Core::InstrCal::Branch {
        TimingCal(Core::InstrCal::Characterizer::List&);
        // per pin
        Core::InstrCal::DArray t_digp2dig;
        Core::InstrCal::DArray t_dig2ac;
        Core::InstrCal::DArray t_dig2wfms;
        Core::InstrCal::DArray t_p2ac;
        Core::InstrCal::DArray t_wfms2ac;
        Core::InstrCal::DArray t_ch2tref_tc;
        // per board
        Core::InstrCal::DArray t_trp2tref;
        Core::InstrCal::DArray t_wfms2fpga;
        Core::InstrCal::DArray t_tref2fpga;
      };

      struct PathResistance : public Core::InstrCal::Branch {
        PathResistance(Core::InstrCal::Characterizer::List&);
        // per pin
        Core::InstrCal::DArray r_dc2dut;
        Core::InstrCal::DArray r_dig2dut;
      };

      Ppmu ppmu;                 // PPMU Cal
      Cmr cmr;                   // Common mode gain correction. nanoAmp/Volt
      LinVTerm linVTerm;         // LIN Term & Driver Cal
      WfmsHwOffset wfmsHwOffset; // WFMS hardware offset used for MV pre-cal
      WfmsInputVoltage wfmsInputVoltage; // WFMS input voltage used for MV pre-cal
      WfmsAdc wfmsAdc;           // keep this field for backward compatibility
      Wfms wfms;           // WFMS: Waveform Measurement system
      CentralCal centralCal;     // central cal contains the attenuator and no attenuator  Vmeas
      TimingCal timingCal;
      PathResistance pathResistance;

      // each bit of useDefaults defines whether runtime should use the default cal values or the calibrated cal values (unset).
      // used for diags only
      // enum defines each bit (starting at 0)
      enum {AT1x_RESISTOR=0, AT1x_MI, AT1x_FV, AT1x_CMR, AT1x_ATTENUATOR};
      Cosmos::BitMask useDefaults; 

    private:
      AT1xCalData(const Core::InstrumentInfo&);
      ~AT1xCalData();

      // Disallow copies of any kind.
      AT1xCalData(AT1xCalData const &) = delete;
      AT1xCalData &operator=(AT1xCalData const &) = delete;
    };

    class AT1xCalDataUtil {
    public:
      unsigned int convertTwosComplement(double coeff, double lsb, unsigned int usedBits);
      void writeWfmsHwOffset(int chanId, unsigned int value, Core::Register & reg, unsigned int funcAddr, unsigned int funcData);
      void cleanUpWfmsHwOffset(Core::HWContext &hwc, Core::Resource &rsrc, unsigned int funcAddr, unsigned int funcData);
      unsigned int readWfmsHwOffset(int chanId, Core::HWContext & hwc, Core::Register & reg, unsigned int funcAddr, unsigned int funcData);

      virtual ~AT1xCalDataUtil();
      static AT1xCalDataUtil *getInstance();

    private:
      // Disallow copies, and allow only the getInstance member function to
      // create the singleton instance.
      AT1xCalDataUtil()  {};
      AT1xCalDataUtil(const AT1xCalDataUtil&);
      AT1xCalDataUtil & operator=(const AT1xCalDataUtil&);
    };
  }
}
