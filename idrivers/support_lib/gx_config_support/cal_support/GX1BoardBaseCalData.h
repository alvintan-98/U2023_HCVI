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

// The classes declared here provide access to the base calibration data
// for one GX1 board through the Unison XML infrastructure. This header file must remain
// as all inline methods. The bulk of the cal implementation is in the config driver,
// but the digital idriver code must reference this for mode based (focus) cal. The order
// of library loading precludes the digital idriver from being able to reference the config
// driver instrument library.

#include "config/phx_gx1/GX1Globals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

#define FULL_IRANGE_ENABLE		1

namespace LTXC {
namespace PHX_GX1 {

  const double _CalDataRevision (0.1);
  const double TimingCalSinglePointDefault(0.0);
  extern const double TimingCalFixtureTDRCoeffPairDefaultl[];
  extern const double TimingCalFixtureLVLCoeffPairDefaultl[];
  extern Cosmos::ConstArrayOfDouble TimingCalFixtureTDRCoeffPairDefault;
  extern Cosmos::ConstArrayOfDouble TimingCalFixtureLVLCoeffPairDefault;

  // 2 pairs of offset/gain coefficients per pin.
  extern const double TimingCalCoeffPairDefaultl[];
  extern const double TimingCalSpanCoeffPairDefaultl[];
  extern Cosmos::ConstArrayOfDouble TimingCalCoeffPairDefault;
  extern Cosmos::ConstArrayOfDouble TimingCalSpanCoeffPairDefault;
  extern const Core::CalData::Attribute aFmtPerPin;

  // The enum constants are used as array indexes.
  // Do not change their values.
  enum {DAC_F0 = 0, DAC_F1, DAC_F2, DAC_MAX};

# if (FULL_IRANGE_ENABLE)
  enum { // GX1 measure current ranges
    RANGEI_2_uA = 0,
    RANGEI_20_uA,
    RANGEI_200_uA,
    RANGEI_2_mA,
    RANGEI_50_mA,
    RANGEMI_MAX,
  };

  enum { // GX1 measure current ranges
    RANGEFI_200_uA = 0,
    RANGEFI_2_mA,
    RANGEFI_50_mA,
    RANGEFI_MAX,
  };
# else
  enum { // GX1 measure current ranges
    RANGEI_2_mA = 0,
    RANGEI_50_mA,
    RANGEMI_MAX,
  };

  enum { // GX1 measure current ranges
    RANGEFI_2_mA = 0,
    RANGEFI_50_mA,
    RANGEFI_MAX,
  };
# endif

  enum { // GX1 on board cal resistors
    RESISTOR_500K = 0,		// FI Range 0
    RESISTOR_125K,
    RESISTOR_32K,			// FI Range 1
    RESISTOR_8K,			// FI Range 2
    RESISTOR_2K,
    RESISTOR_500,			// FI Range 3
    RESISTOR_125,
    RESISTOR_33,			// FI Range 4
    RESISTOR_MAX,
  };

  // CWLEE enum {DELAY_FD = 0, DELAY_FEA, DELAY_MAX};

  class GX1BoardBaseCalData : public Core::InstrCal
  {
  public:
    // The value this returns needs to change with the revision of the structure.
    //  The XML nature of the data (eeprom and file) should isolate issues transparently
    //   however if revision mapping is needed at "load" time, the develper can create a
    //   Core::CalData::RevHandler for the associated cal element to provide translation.
    double getCalDataRevision() const { return _CalDataRevision; }

    // The base class defines just the timing part which is the subject of the mode based cal. The
    // rest of the cal is implemented in the config driver, using this as a base class
  GX1BoardBaseCalData(const Core::InstrumentInfo &Info): InstrCal(Info),
      timing(branchList()) {}; // All methods must be inline
    struct Timing : public Core::InstrCal::Branch {
    Timing(Core::InstrCal::Characterizer::List &parent):
      Core::InstrCal::Branch(parent, "Timing"),
	span           (branchList()),	// Application of span cal factors is a soft cal
	fixtureCal     (branchList()),	// FixtureCal values when no-loadBoard is installed 
	incidentRawSkew     (branchList()),	// Raw values for the incident edge. There are a total of 33 values per pin.
	fineDeskew     (branchList()),	// and so is everything else in GX1 Timing
	incidentRawSkewSS     (branchList()),	// Raw values for the incident edge. There are a total of 16 values per pin.
	fineDeskewSS     (branchList()),	// and so is everything else in GX1 TimingSS
	// Raw values for the timing by8 verify group.
	//These values are generated in the by8 timing verify (TCal loadBoard) to be used later on in Ota calculations during TimingVer (OddEven LoadBoard)
	by8PinGrpSkewVrf     (branchList()),
	by8PinGrpSkewVrfSS     (branchList()), //SuperSpeed
	deskewSlotOffset(branchList(), "DeskewSlotOffset", TimingCalSinglePointDefault) {};

      struct Span : public Core::InstrCal::Branch {
	Span(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing.Span"),
	  dh	(branchList(),	"DH",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl	(branchList(),	"DL",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  ioh	(branchList(),	"IOH",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  iol	(branchList(),	"IOL",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  st1a	(branchList(),	"ST1A",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  st0a	(branchList(),	"ST0A",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  st1b	(branchList(),	"ST1B",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  st0b	(branchList(),	"ST0B",	TimingCalSpanCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD) {};

	// Span per pin.
	// There are two pairs of offset/gain co-efficients per pin
	// stored as a full set of 4 co-efficients:
	// [0] [1] = offset and gain for the span adjustment of the LSBs of the variable de-skew adjust (bits 0~6); 
	// [2] [3] = offset and gain for the span adjustment of the MSB of the fixed de-skew adjust (bit 7).
	// Each pair of co-efficients has its own default
	Core::InstrCal::DArray dh;	// Drive Hi	- 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray dl;	// Drive Lo	- 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray ioh;	// IO Enable Hi	- 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray iol;	// IO Enable Lo	- 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray st1a;	// Expect Hi	- 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray st0a;	// Expect Lo	- 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray st1b;	// Expect Hi 2	- 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray st0b;	// Expect Lo 2	- 2 pairs of offset and gain coefficients
      };
      Span span;

      struct FixtureCal : public Core::InstrCal::Branch {       
	FixtureCal(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing.FixtureCal"),
	tdr      (branchList(), "TDR",  TimingCalFixtureTDRCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	lvl      (branchList(), "LVL",  TimingCalFixtureLVLCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD) {};
  
	Core::InstrCal::DArray tdr;	// TDR value when no loadBoard.(already divided by 2).        
 	Core::InstrCal::DArray lvl;	// comparator level @75%.        
     };
      FixtureCal fixtureCal;


      struct IncidentRawSkew : public Core::InstrCal::Branch {
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// 4 values {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV} per pin per drive edge mode for incident edge raw values for Drive alignment.
//
	IncidentRawSkew(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing.IncidentRawSkew"),
	  ss      (branchList(), "SS",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD), // super speed mode
	  dh      (branchList(), "DH",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl      (branchList(), "DL",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
          
	  dh2     (branchList(), "DH2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl2     (branchList(), "DL2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
          
	  dl_vtt  (branchList(), "DLvtt", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  vtt_dl  (branchList(), "VttDL", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
          
	  dh_vtt  (branchList(), "DHvtt", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  vtt_dh  (branchList(), "VttDH", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD){};


	Core::InstrCal::DArray ss;	// SuperSpeed mode Drive Hi.......... 1 delay value only
	Core::InstrCal::DArray dh;	// Normal Drive Hi.......... {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dl;	// Normal Drive Lo..........  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dh2;	// Clock Mode Drive Hi 2....  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dl2;	// Clock Mode Drive Lo 2.... {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV} 
	// IOE
	Core::InstrCal::DArray dl_vtt;	// IO Enable Lo	to Vtt...... {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray vtt_dl;	// Vtt to IO Enable Lo......  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dh_vtt;	// IO Enable Hi	to Vtt......  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray vtt_dh;	// Vtt to IO Enable Hi......  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}

      };
      IncidentRawSkew incidentRawSkew;

      struct IncidentRawSkewSS : public Core::InstrCal::Branch {
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// 4 values {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV} per pin per drive edge mode for incident edge raw values for Drive alignment.
//
	IncidentRawSkewSS(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing.IncidentRawSkewSS"),
	  ss      (branchList(), "SS",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD), // super speed mode
	  dh      (branchList(), "DH",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl      (branchList(), "DL",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
          
	  dh2     (branchList(), "DH2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl2     (branchList(), "DL2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
          
	  dl_vtt  (branchList(), "DLvtt", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  vtt_dl  (branchList(), "VttDL", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
          
	  dh_vtt  (branchList(), "DHvtt", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  vtt_dh  (branchList(), "VttDH", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD){};


	Core::InstrCal::DArray ss;	// SuperSpeed mode Drive Hi.......... 1 delay value only
	Core::InstrCal::DArray dh;	// Normal Drive Hi.......... {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dl;	// Normal Drive Lo..........  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dh2;	// Clock Mode Drive Hi 2....  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dl2;	// Clock Mode Drive Lo 2.... {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV} 
	// IOE
	Core::InstrCal::DArray dl_vtt;	// IO Enable Lo	to Vtt...... {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray vtt_dl;	// Vtt to IO Enable Lo......  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray dh_vtt;	// IO Enable Hi	to Vtt......  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}
	Core::InstrCal::DArray vtt_dh;	// Vtt to IO Enable Hi......  {3vSwing HS, 1.5SwingHS, 3vSwingHV, 1.5SwingHV}

      };
      IncidentRawSkewSS incidentRawSkewSS; // Superspeed


      // De-skew per pin, both Fine and Coarse.
      // For drive de-skew (including enable), there are is offset and gain for each of two modes:
      // 		hi-speed and hi-voltage
      // [0] [1] = offset and gain for de-skew for hi-speed mode (a two-point cal) 
      // [2] [3] = offset and gain for de-skew for hi-voltage mode (a two-point cal)
      //
      // The comparator is a single-point (offset) only calibration.
		
      struct FineDeskew : public Core::InstrCal::Branch {
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// 2 pairs of offset and gain for Fine Deskew per pin for drive and enable only.
// See comments in the .h file
      FineDeskew(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing.FineDeskew"),
	  dh      (branchList(), "DH",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl      (branchList(), "DL",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),

	  dh2     (branchList(), "DH2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl2     (branchList(), "DL2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),

	  dl_vtt  (branchList(), "DLvtt", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  vtt_dl  (branchList(), "VttDL", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),

	  eh      (branchList(), "EH",  TimingCalSinglePointDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  el      (branchList(), "EL",  TimingCalSinglePointDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  eh2     (branchList(), "EH2", TimingCalSinglePointDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  el2     (branchList(), "EL2", TimingCalSinglePointDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD) {};

	Core::InstrCal::DArray dh;	// Normal Drive Hi.......... 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray dl;	// Normal Drive Lo.......... 2 pairs of offset and gain coefficients

	Core::InstrCal::DArray dh2;	// Clock Mode Drive Hi 2.... 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray dl2;	// Clock Mode Drive Lo 2.... 2 pairs of offset and gain coefficients

	// IOE w/ termination
	Core::InstrCal::DArray dl_vtt;	// IO Enable Lo	to Vtt...... 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray vtt_dl;	// Vtt to IO Enable Lo...... 2 pairs of offset and gain coefficients 

	Core::InstrCal::Double eh;	// Expect Hi................ only a single point (an offset)
	Core::InstrCal::Double el;	// Expect Lo................ only a single point (an offset)
	Core::InstrCal::Double eh2;	// Expect Hi 2.............. only a single point (an offset)
	Core::InstrCal::Double el2;	// Expect Lo 2.............. only a single point (an offset)
      };
      FineDeskew fineDeskew;


      // De-skew per pin, both Fine and Coarse.
      // For drive de-skew (including enable), there are is offset and gain for each of two modes:
      // 		hi-speed and hi-voltage
      // [0] [1] = offset and gain for de-skew for hi-speed mode (a two-point cal) 
      // [2] [3] = offset and gain for de-skew for hi-voltage mode (a two-point cal)
      //
      // The comparator is a single-point (offset) only calibration.
		
      struct FineDeskewSS : public Core::InstrCal::Branch {
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// 2 pairs of offset and gain for Fine Deskew per pin for drive and enable only.
// See comments in the .h file
      FineDeskewSS(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing.FineDeskewSS"),
	  dh      (branchList(), "DH",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl      (branchList(), "DL",    TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),

	  dh2     (branchList(), "DH2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  dl2     (branchList(), "DL2",   TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),

	  dl_vtt  (branchList(), "DLvtt", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  vtt_dl  (branchList(), "VttDL", TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD) {};

	Core::InstrCal::DArray dh;	// Normal Drive Hi.......... 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray dl;	// Normal Drive Lo.......... 2 pairs of offset and gain coefficients

	Core::InstrCal::DArray dh2;	// Clock Mode Drive Hi 2.... 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray dl2;	// Clock Mode Drive Lo 2.... 2 pairs of offset and gain coefficients

	// IOE w/ termination
	Core::InstrCal::DArray dl_vtt;	// IO Enable Lo	to Vtt...... 2 pairs of offset and gain coefficients
	Core::InstrCal::DArray vtt_dl;	// Vtt to IO Enable Lo...... 2 pairs of offset and gain coefficients 

      };

      FineDeskewSS fineDeskewSS; // Superspeed

      struct By8PinGrpSkewVrf : public Core::InstrCal::Branch {       
	By8PinGrpSkewVrf  (Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing.By8PinGrpSkewVrf"),
	  cmpVrf      (branchList(), "CMPVRF",  TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	  drvVrf      (branchList(), "DRVVRF",  TimingCalCoeffPairDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD) {};
        
	Core::InstrCal::DArray cmpVrf;	//  Cmp raw value measured when By8Timing verify was run.       
	Core::InstrCal::DArray drvVrf;	//  Drv raw value measured when By8Timing verify was run.         
      };
      By8PinGrpSkewVrf by8PinGrpSkewVrf;
      By8PinGrpSkewVrf by8PinGrpSkewVrfSS; // Superspeed

      // Slot deskew handled by system definition.
      Core::InstrCal::SystemSlotValue deskewSlotOffset; // value for board.
    };

    // sub-class members are declared as public, so the cal program(s) can
    // refer to them by name.  Their member data is private, however, so data
    // integrity is maintained.
    Timing timing;			// Timing Cal

  private:
    // Disallow copies of any kind.
    GX1BoardBaseCalData(const GX1BoardBaseCalData&);
    GX1BoardBaseCalData &operator=(const GX1BoardBaseCalData&);
  };
}
}
