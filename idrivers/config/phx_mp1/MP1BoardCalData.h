#pragma once
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one MP1 board through the Unison XML infrastructure

#include "config/phx_mp1/MP1Globals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#define MP1_APPEND_CALFILE_STRING "_CR100"

namespace LTXC {
namespace MP1 {
  enum RangeType {
    NO_RANGES = 0,
    PPMUI_RANGES,
    PPMUCV_REGIONS
  };
  // The enum constants are used as array indexes.
  // Do not change their values.
  enum {DAC_F0 = 0, DAC_F1, DAC_F2, DAC_MAX};
  enum { // MP1 ADC ranges.
    ADC_GAIN_V = 0,
    ADC_GAIN_I,
    ADC_GAIN_MAX
  };  
  enum { // MP1 force current ranges.  Measure ranges use the same enum, but are 20% higher
    RANGEI_4_uA = 0,
    RANGEI_40_uA,
    RANGEI_400_uA,
    RANGEI_4_mA,
    RANGEI_40_mA,
    RANGEI_MAX
  };
  enum CvRegion {
    CV_UPPER = 0,
    CV_LOWER,
    CV_REGION_MAX
  };
  enum {FREQ_533_MHz = 0, FREQ_640_MHz, FREQ_800_MHz, FREQ_1066_MHz, FREQ_MAX};
  enum {CK_VERN_CAL_ADJ = 0, CK_VERN_CAL_LSB, CK_VERN_CAL_MAX };
  enum {BITCELL_VERN0_UI = 0, BITCELL_VERN0_PARTIAL, BITCELL_VERN0_MAX};

  // This class contains a Cosmos::ArrayOfInt, and also an integer indicating
  // the number of coefficients present for the cal data item 
  class MP1ArrayOfInt {
    public:
      MP1ArrayOfInt() : _numCoeffs(0) {};
      ~MP1ArrayOfInt() {};
      void setNumCoefficients(unsigned const n) { _numCoeffs = n; }
      unsigned getNumCoefficients() { return _numCoeffs; }
      void setArray(Cosmos::ArrayOfInt a) { _array = a; }
      Cosmos::ArrayOfInt getArray() {return _array;};
      
    private:
      Cosmos::ArrayOfInt _array;
      unsigned _numCoeffs;
  };

  class MP1BoardCalData : public Core::InstrCal
  {
  public:
    // singleton.
    static MP1BoardCalData &reference(Core::InstrumentInfo const &, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);
    // Given a target MP1 frequency, find the two calibrated frequency points
    // that bracket the desired test frequency.
    void interpolate(double const targetFreq, int &freqIdx1, int &freqIdx2, double &delta_x) const;

    // The value this returns needs to change with the revision of the structure.
    // The XML nature of the data (eeprom and file) should isolate issues transparently
    //  however if revision mapping is needed at "load" time, the developer can create a
    //  Core::CalData::RevHandler for the associated cal element to provide translation.
    double getCalDataRevision() const;

    struct FactoryCal : public Core::InstrCal::Branch {
      FactoryCal(Core::InstrCal::Characterizer::List&);

      Core::InstrCal::IArray dacOverlap;
      Core::InstrCal::Double impedance;

      // This branch is factory cal only.
      //bool isFactoryCal() const { return true; }
    };

    struct ADCTransfer: public Core::InstrCal::Branch {
      ADCTransfer(Core::InstrCal::Characterizer::List&);

      Core::InstrCal::DArray adc;

      class Resistor : public Core::InstrCal::Double {
      public:
        Resistor(Core::InstrCal::Characterizer::List &parent);
        ~Resistor() {}

        const double &getDefault(int idx = 0) const;

      private: // Disallow copies of any kind.
        Resistor(const Resistor&);
        Resistor &operator=(const Resistor&);
      };
      Resistor resistor;
    };

    struct Ppmu : public Core::InstrCal::Branch {
      Ppmu(Core::InstrCal::Characterizer::List&);

      Core::InstrCal::DArray mv;
      Core::InstrCal::DArray fv;
      Core::InstrCal::DArray mi;
      Core::InstrCal::DArray fisrc;
      Core::InstrCal::DArray fisnk;
      Core::InstrCal::DArray cv;
      // These functions return the cal coefficients as integers, without
      // loading the data into hardware.
      MP1ArrayOfInt getMvCoefficients(Core::Resource &rsrc);
      MP1ArrayOfInt getFvCoefficients(Core::Resource &rsrc);
      MP1ArrayOfInt getMiCoefficients(Core::Resource &rsrc, int iRange);
      MP1ArrayOfInt getFisrcCoefficients(Core::Resource &rsrc, int iRange);
      MP1ArrayOfInt getFisnkCoefficients(Core::Resource &rsrc, int iRange);
      MP1ArrayOfInt getCvCoefficients(Core::Resource &rsrc);
    };

    struct Levels : public Core::InstrCal::Branch {
      Levels(Core::InstrCal::Characterizer::List&);

      Core::InstrCal::DArray dvh;
      Core::InstrCal::DArray dvl;
      Core::InstrCal::DArray cv;
      Core::InstrCal::DArray vtt;
      Core::InstrCal::DArray analogIn;
      // These functions return the cal coefficients as integers, without
      // loading the data into hardware.
      MP1ArrayOfInt getDvhCoefficients(Core::Resource &rsrc);
      MP1ArrayOfInt getDvlCoefficients(Core::Resource &rsrc);
      MP1ArrayOfInt getCvCoefficients(Core::Resource &rsrc);
      MP1ArrayOfInt getVttCoefficients(Core::Resource &rsrc);
    };

    struct Timing : public Core::InstrCal::Branch {
      Timing(Core::InstrCal::Characterizer::List&);

      struct ClockVernier : public Core::InstrCal::Branch {
        ClockVernier(Core::InstrCal::Characterizer::List&);

        Core::InstrCal::DArray tx;
        Core::InstrCal::DArray atx;
        Core::InstrCal::DArray rx;
        Core::InstrCal::DArray tref;
      };

      struct ClockDivOffset : public Core::InstrCal::Branch {
        ClockDivOffset(Core::InstrCal::Characterizer::List&);

        Core::InstrCal::Double tx;
        Core::InstrCal::Double atx;
        Core::InstrCal::Double rx;
      };

      struct Deskew : public Core::InstrCal::Branch {
        Deskew(Core::InstrCal::Characterizer::List&);

        Core::InstrCal::Double drive;
        Core::InstrCal::Double enable;
        Core::InstrCal::Double compare;
        Core::InstrCal::Double drivePort;
        Core::InstrCal::Double comparePort;
        Core::InstrCal::DArray driveLvlSwing;
        Core::InstrCal::Double rxT0OffsetCm;
      };

      struct BitCellVern0 : public Core::InstrCal::Branch {
        BitCellVern0(Core::InstrCal::Characterizer::List&);

        Core::InstrCal::DArray tx;
        Core::InstrCal::DArray atx;
        Core::InstrCal::DArray rx;
        void setTargetFrequency(double f);
      };

      struct BitCellPhaserMod : public Core::InstrCal::Branch {
        BitCellPhaserMod(Core::InstrCal::Characterizer::List&);

        Core::InstrCal::DArray tx;
        Core::InstrCal::DArray atx;
        Core::InstrCal::DArray rx;
        void setTargetFrequency(double f);
      };

      struct VernierSpan : public Core::InstrCal::Branch {
        VernierSpan(Core::InstrCal::Characterizer::List&);
        // Vernier span data are one per vernier one per channel (Drv, Ena,
        // Cmp), so 36 data per PE.
        // These cal data are not frequency dependent.

        Core::InstrCal::Double drive;
        Core::InstrCal::Double enable;
        Core::InstrCal::Double compare;
      };

      struct VernierSpanDac : public Core::InstrCal::Branch {
        VernierSpanDac(Core::InstrCal::Characterizer::List&);
        // Cal data for register PE_CEN_FN_DLY_DAC_CTL, one instance per PE,
        // and are integers.
        // These cal data are not frequency dependent.

        Core::InstrCal::Integer tMaxDac;
      };

      struct PipeStageAlign : public Core::InstrCal::Branch {
        PipeStageAlign(Core::InstrCal::Characterizer::List&);
        //Data is per-port and per-frequency

        Core::InstrCal::IArray txPhaseAlign;
        Core::InstrCal::IArray atxPhaseAlign;

        Core::InstrCal::IArray txDataAlign;
        Core::InstrCal::IArray atxDataAlign;

        // These data are per-port, but frequency-independent.
        Core::InstrCal::Integer txRxClkDlyOs;
        Core::InstrCal::Integer atxRxClkDlyOs;
      };

      struct FixtureCalCache : public Core::InstrCal::Branch {
	FixtureCalCache(Core::InstrCal::Characterizer::List&);

	//Data is per-port
	Core::InstrCal::Integer fixtureTxPortToPort;
	Core::InstrCal::Integer fixtureAtxPortToPort;
	Core::InstrCal::Integer fixtureRxPortToPort;

	//vars used in writeFixtureDataToHw
	unsigned int m_regAddr;
	unsigned int m_regMask;
	unsigned int m_regOffs;
	double       m_default;

	//Write all cached fixture cal data (TX, ATX, and RX) to HW - calls function below
	void writeFixtureDataToHw(Core::HWContext &hwc);

	//Write one section of cached fixture cal data (TX, ATX, or RX) to HW
	void writeFixtureDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element, bool isAtx = false);

	void getCurrentPort2PortSkew(MP1BoardCalData *myCal);
      };

      void setTargetFrequency(double f);

      ClockVernier clockVernier;
      ClockDivOffset clockDivOffset;
      Deskew deskew;
      BitCellVern0 bitCellVern0;
      BitCellPhaserMod bitCellPhaserMod;
      // Slot deskew and drive creep handled by system definition.
      Core::InstrCal::SystemSlotValue deskewSlotOffset; // value for board.
			// This is a minor bug that was found too late to fix (data type cannot
			// be changed without breaking existing cal files).  driveCreepFactor
			// should really be a Core::InstrCal::Integer or other simple data type.
			// As it is declared now, there will be random attributes in the cal
			// file (e.g.  slot, RefSlot) that should be ignored.
      Core::InstrCal::SystemSlotValue driveCreepFactor;
      VernierSpan     vernierSpan;
      VernierSpanDac  vernierSpanDac;
      PipeStageAlign     pipeStageAlign;
      FixtureCalCache    fixtureCalCache;
    };  // struct Timing

    // sub-class members are declared as public, so the cal program(s) can
    // refer to them by name.  Their member data is private, however, so data
    // integrity is maintained.
    FactoryCal factoryCal; // Factory Cal
    ADCTransfer adcTransfer; // ADC Tranfer Cal
    Ppmu ppmu; // PPMU Cal
    Levels levels; // Levels Cal
    Timing timing;// Timing Cal

  private:
    MP1BoardCalData(const Core::InstrumentInfo&);
    ~MP1BoardCalData();
		void readFpgaRevs(int slot, unsigned fpgaRevs[]) const;
		void saveFpgaRevs(unsigned const xpatRevHw, unsigned const mpatRevHw);


    // Disallow copies of any kind.
    MP1BoardCalData(const MP1BoardCalData&);
    MP1BoardCalData &operator=(const MP1BoardCalData&);
  };
  
  // The map(s) indicates whether the warning message has been printed for the
  // given MP1 slot.
  typedef std::map<int, bool> coeffWarningPrinted;
  
  class InitCoeffWarning 
  {
    public:
    static coeffWarningPrinted& x0();
    static coeffWarningPrinted& x1();
    static coeffWarningPrinted& x2();
    static coeffWarningPrinted& x3();
  };
}
}
