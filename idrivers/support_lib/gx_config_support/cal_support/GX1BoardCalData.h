#pragma once
/*************************************************************************\
* (c) Copyright 2012-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one GX1 board through the Unison XML infrastructure

#include "support_lib/gx_config_support/cal_support/GX1BoardBaseCalData.h"


namespace LTXC {
  namespace PHX_GX1 {

    // CWLEE enum {DELAY_FD = 0, DELAY_FEA, DELAY_MAX};

    class GX1BoardCalData : public GX1BoardBaseCalData
    {
    public:
      // singleton.
      static GX1BoardCalData &reference(const Core::InstrumentInfo&, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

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
	//Core::InstrCal::Double resistor;

	Cosmos::ConstArrayOfDouble const &getDefaultResistor() const;
      };

      struct Ppmu : public Core::InstrCal::Branch {
	Ppmu(Core::InstrCal::Characterizer::List&);

	Core::InstrCal::IArray fv;		// Force voltage
	Core::InstrCal::IArray fi;		// Force current
	Core::InstrCal::DArray mv;		// Measure voltage
	Core::InstrCal::DArray mi;		// Measure current
	Core::InstrCal::IArray cvh;		// Clamp voltage high
	Core::InstrCal::IArray cvl;		// Clamp voltage low
	Core::InstrCal::IArray ci;		// Clamp current
      };

      struct Levels : public Core::InstrCal::Branch {
	Levels(Core::InstrCal::Characterizer::List&);

	// HV: High voltage
	// HS: High Speed
	// SS: Super Speed
	Core::InstrCal::IArray dvhhv;     // Drive Hi (HV)
	Core::InstrCal::IArray dvlhv;     // Drive Lo (HV)
	Core::InstrCal::IArray vtthv;     // Drive VTT (HV)
	Core::InstrCal::IArray dvhhs;     // Drive Hi (HS)
	Core::InstrCal::IArray dvlhs;     // Drive Lo (HS)
	Core::InstrCal::IArray vtths;     // Drive VTT (HS)
	Core::InstrCal::IArray dvhss;     // Drive Hi (SS)
	Core::InstrCal::IArray dvlss;     // Drive Lo (SS)
	Core::InstrCal::IArray vttss;     // Drive VTT (SS)
	Core::InstrCal::IArray dvhssu;    // Drive Hi (SSU)
	Core::InstrCal::IArray dvlssu;    // Drive Lo (SSU)
	Core::InstrCal::IArray vttssu;    // Drive VTT (SSU)
	Core::InstrCal::IArray prerout;   // Pre-ROUT
	Core::InstrCal::IArray preroutss; // Pre-ROUT (SS)
	Core::InstrCal::IArray dimp;      // ROUT
	Core::InstrCal::IArray dimpss;    // ROUT (SS)
	Core::InstrCal::IArray rload;     // RLOAD
	Core::InstrCal::IArray rloadss;   // RLOAD (SS)
	Core::InstrCal::IArray cmph;      // Compare Hi
	Core::InstrCal::IArray cmpl;      // Compare Lo
	Core::InstrCal::IArray dacctl;    // DAC Control
      };

      struct PathRes : public Core::InstrCal::Double {
        PathRes(Core::InstrCal::Characterizer::List&);
        const double &getDefault(int idx = 0) const;
        // PathRes values are const, always up to date, so needUpdate always
        // returns 0 (false), and isValid returns true.
        const InstrCal::Characterizer *needsUpdate(int t) const {return 0;} ;
        virtual bool isValid() const {return true;} ;
      };

      // sub-class members are declared as public, so the cal program(s) can
      // refer to them by name.  Their member data is private, however, so data
      // integrity is maintained.
      ADCTransfer adcTransfer;// ADC Tranfer Cal
      Ppmu ppmu; 				// PPMU Cal
      Levels levels;			// Levels Cal
      PathRes pathRes;

    private:
      GX1BoardCalData(const Core::InstrumentInfo&);
      ~GX1BoardCalData();

      // Disallow copies of any kind.
      GX1BoardCalData(const GX1BoardCalData&);
      GX1BoardCalData &operator=(const GX1BoardCalData&);
    };
  }
}
