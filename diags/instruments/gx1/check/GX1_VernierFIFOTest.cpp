/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_VernierFIFOTest.cpp
// Purpose: To catch errors in the Vernier FIFO's which are untestable by the chip level scan test.
// History: 10/19/2015 Adel Sawaya  Rev. 1.0  Created
//
// High Level,  (Provided by Howard Maassen) 
// We run a simple pattern (defined by Tim's python script) with two time sets.   All pins are the same,  All timing markers are the same A or B settings.
// "A" time set has the tested Bit (or bits) low.  "B" time set has the tested bit (or bits) high.
// We Run the pattern 32 times with a different stop count each time.   At each stop count, we  check that all 8 verniers per channels contain the expected value either 1 or 0 on the tested bit (or bits). Since we can not read the verniers digitally we measure the vernier DAC instead after stopping with the ADC and translate it to a digital value.
// We compare it to a map of expected values, either 1 or 0 on the tested bit (or bits) . The expected map can be derived from Tim's python script log
// We repeat this for 8 different sets of A /B time values:   ( the lower 8 bits of the times sets are shown below in binary)
// Time Set A     Time Set B
// 00000000     1111111 ( Tim's python script used this first set of Time Set  values)
// 00000000     1100000
// 00000000     1010000
// 00000000     1001000
// 00000000     1000100
// 00000000     1000010
// 00000000     1000001  ( note: this one will only produce about a 2mV change )

// Note that this only checks LSB vernier bits.  The MSB bit is not readable by this method.   For now we assume any MSB errors  will also be visible on the LSB's 
// Details:
// 1. Spear training must be done as per normal power up.

// 2.  We start with a uncalibrated system. 
// a.  All HW time cal values must be set to zero (Span/ Fix_Span can optionally be calibrated but are not required)
// b. Voltage/Current calibration is not needed and is not used,   Cal be set to default or left at previous value. Levels are not used.
// c. Force ADC on all pins to uncalibrated MV mode
// 3. Create per pin, per vernier, per bit , ADC threshold calibration table
//      The sequence below is done in parallel on all pins but there are individual thresholds per pin.
// a. Force first A time set value on all 8 verniers by setting  PE.GLBL_CTRL field VERN_OVER and writing the value to TGOVER_DAT, TGOVER_IOE, TGOVER_STB0, TGOVER_STB1
// b. Point ADC to first Vernier (eg DRVH) and VDD_ANA by writing 0xE1E3 to PE.CHAN_BUS
// c. Trigger measurement with 8 samples (eg. PMU_ADC_CSR to 0xc07)
//      Wait for not busy,
// d. Read and store ADC value on all pins.
// e Repeat from b. for other 7 verniers.
// f. Force first B time  set value on all 8 verniers by setting  PE.GLBL_CTRL field VERN_OVER and writing the value to TGOVER_DAT, TGOVER_IOE, TGOVER_STB0, TGOVER_STB1
// g. repeat ADC measurements from b. to e. for all verniers.
// h. repeat from a. to g. for other 7 time set pairs.
// i. For each pin, vernier, timeset A/B pair, calculate average ADC reading of A and B timesets and store as threshold .
//      This is the value you will use to determine if a vernier bit is high or low.
// j. Turn PE.GLBL_CTRL field VERN_OVER field off.

// 4. Now  load Tim's short pattern and the first time set pair on all pins 
// a. Run pattern from beginning to first of 32 stop points.
// b. Read the voltage value on all pins, all 8 verniers as per 3, b. to 3. e. above.
// c. Compare the voltage readings to the pre-stored  threshold values for this A/B timeset pairs and determine 1/0.
// d. Compare to 1/0 pattern from the 1st stop point on Tim's python script log.  If the same, pass, else fail
// f.  Repeat running the pattern from the beginning to the 2nd stop point and compare the results as before, Continue doing this until you have checked all 32 stop points against Tim's predetermined 1/0 log fro that stop count

// 5. Repeat step 4 using other  7 time set pairs.   Although the voltage thresholds will be different, the 1/0 expected results are the same for each set of timeset pairs.

//////////////////////////////////////////////////////////////////////////

#include "GX1_VernierFIFOTest.h"   // class definition (must be first #include)
#include "utl_PinML.h"       // creation of a singleton IPinMLs.
#include "UnisonDlog.h"       // for UnisonDlog::  the latest logging interface in /vobs/diags 
            // See also genericDlog.h for DCV::GenericDlog; complete description of its ancestor
#include "GX1_Check_TestID_Registry.h"   // for Registry
#include "UDSDiagSupport.h"      // for DiagSupportLib::GetTaskParameter
            // and DiagSupportLib::GetTaskLimits
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
            // for Stinger diagnostic pattern loader API
            // for Core::Resource
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "../common/GX1_DiagUtil.h"

#include "support_lib/gx_digital/cal_support/GXModesCache.h" // for Timing Cal Applicator
#include <iostream>
#include <cmath> // for rint
#include <boost/lexical_cast.hpp>
#include "dcvFindLib.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace LTXC;
using namespace DCV;		// for DLOG
using namespace DCVAPI;	
using namespace UTL; // for PinML
using namespace PHX_GX1; 
using namespace GX1; 
//------------------------------------------------------------------------
// private namespace support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables 

  bool FixCal_DEBUG(true);	// Enables verbose mode
	int FixCal_VERBOSE(1);	

  // The StgPat runs at 400 MHz on a master clock of 50 MHz and has a period of 2.5 ns
#define STG_PAT_PERIOD	(double) ( 1.0 / 400.0e6 )
  // There are 256 fine steps == 2 to the 8th power
#define N_FINE_STEPS 	(int) (1 << 8)
  // Each has a value of 9.7656250 psecs
#define STB_LSB 		(double) (STG_PAT_PERIOD / N_FINE_STEPS)
#define DRIVE_EXPECTED 		(double) (10e-9)
#define SAMPLE_COUNT 		(int) (100)
#define MASK_NOISE_PCT 		(int) (5) 


  
} // END of namespace for private variables and support functions


LTXC::DCVAPI::DiagStatus GX1_VernierFIFOTest::Execute(const utl_IPinML& iPins)
{
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
  DiagSupportLib::GetCharParameter("Verbose", FixCal_VERBOSE);
  DiagSupportLib::GetCharParameter("Debug",FixCal_DEBUG);
  
  if (FixCal_DEBUG == false) { FixCal_VERBOSE = 0; }  // Shut off any verbosity if DEBUG is disabled.
  
  bool dLogPassed(true), anyFail(false);
  // true == PASS;  false == FAIL; accumulate this with &=
  // results of limit checking when logging.
  
  UnisonDlog::useRegistry(GX1_ck_Registry);
  UnisonDlog::DLogTestTitle("Vernier FIFO screen");
  // Must be the same as the Description in the registry. 
   
  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  

  using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
  int mode=1;
  gx1SuppRef.updateCal(iPins, mode); // make sure to load the Hi-speed cal table. 
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");

  
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT); 

  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::HWContext::ResourcePusher myPush(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
 
  GXModesCache *calCache(GXModesCache::instance());
  // Load default Drive and Compare Cal to HW. 
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_DRV, true);
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_STB, true);

	int			pin_count 	= iPins.GetNumPins();

  
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *segItr);
			reg.setResource(hwc.getResource());
      
      //a. Force first A time set value on all 8
      reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_VERN_OVR | PE::GLBL_CTRL_VERN_OVR_WE); 
    }

  std::map<int,  std::map<int, UTL::FloatS1D > > measA;
   UTL::FloatS1D measB;
   // DRVH.,DRVL.,IOEH.,IOEL.,STBHA.,STBHB.,STBLA.,STBLB.,,
   const int expPassFail[256][8] = {{1,1,1,1,1,1,1,1},  //  StopCount 30
                                    {1,1,1,1,1,1,1,1},  //  StopCount 31
                                    {1,1,1,1,1,1,1,1},  //  StopCount 32
                                    {0,1,0,1,0,1,0,1},  //  StopCount 33
                                    {0,1,0,1,0,0,0,0},  //  StopCount 34
                                    {0,1,0,1,0,0,0,0},  //  StopCount 35
                                    {0,1,0,1,0,0,0,0},  //  StopCount 36
                                    {0,1,0,1,0,0,0,0},  //  StopCount 37
                                    {0,1,0,1,0,0,0,0},  //  StopCount 38
                                    {0,1,0,1,0,0,0,0},  //  StopCount 39
                                    {0,1,0,1,0,0,0,0},  //  StopCount 40
                                    {0,1,0,1,0,0,0,0},  //  StopCount 41
                                    {0,1,0,1,0,0,0,0},  //  StopCount 42
                                    {0,1,0,1,0,0,0,0},  //  StopCount 43
                                    {0,1,0,1,0,0,0,0},  //  StopCount 44
                                    {0,1,0,1,0,0,0,0},  //  StopCount 45
                                    {0,1,0,1,0,0,0,0},  //  StopCount 46
                                    {0,1,0,1,0,0,0,0},  //  StopCount 47
                                    {0,1,0,1,0,0,0,0},  //  StopCount 48
                                    {0,0,0,0,0,0,0,0},  //  StopCount 49
                                    {0,0,0,0,0,0,0,0},  //  StopCount 50
                                    {0,0,0,0,0,0,0,0},  //  StopCount 51
                                    {0,0,0,0,0,0,0,0},  //  StopCount 52
                                    {0,0,0,0,0,0,0,0},  //  StopCount 53
                                    {0,0,0,0,0,0,0,0},  //  StopCount 54
                                    {0,0,0,0,0,0,0,0},  //  StopCount 55
                                    {0,0,0,0,0,0,0,0},  //  StopCount 56
                                    {0,0,0,0,0,0,0,0},  //  StopCount 57
                                    {0,0,0,0,0,0,0,0},  //  StopCount 58
                                    {0,0,0,0,0,0,0,0},  //  StopCount 59
                                    {0,0,0,0,0,0,0,0},  //  StopCount 60
                                    {0,0,0,0,0,0,0,0},  //  StopCount 61
                                    {0,0,0,0,0,0,0,0},  //  StopCount 62
                                    {0,0,0,0,0,0,0,0},  //  StopCount 63
                                    {0,0,0,0,0,0,0,0},  //  StopCount 64
                                    {1,0,1,0,1,0,1,0},  //  StopCount 65
                                    {1,0,1,0,1,1,1,1},  //  StopCount 66
                                    {1,0,1,0,1,1,1,1},  //  StopCount 67
                                    {1,0,1,0,1,1,1,1},  //  StopCount 68
                                    {1,0,1,0,1,1,1,1},  //  StopCount 69
                                    {1,0,1,0,1,1,1,1},  //  StopCount 70
                                    {1,0,1,0,1,1,1,1},  //  StopCount 71
                                    {1,0,1,0,1,1,1,1},  //  StopCount 72
                                    {1,0,1,0,1,1,1,1},  //  StopCount 73
                                    {1,0,1,0,1,1,1,1},  //  StopCount 74
                                    {1,0,1,0,1,1,1,1},  //  StopCount 75
                                    {1,0,1,0,1,1,1,1},  //  StopCount 76
                                    {1,0,1,0,1,1,1,1},  //  StopCount 77
                                    {1,0,1,0,1,1,1,1},  //  StopCount 78
                                    {1,0,1,0,1,1,1,1},  //  StopCount 79
                                    {1,0,1,0,1,1,1,1},  //  StopCount 80
                                    {1,1,1,1,1,1,1,1},  //  StopCount 81
                                    {1,1,1,1,1,1,1,1},  //  StopCount 82
                                    {1,1,1,1,1,1,1,1},  //  StopCount 83
                                    {1,1,1,1,1,1,1,1},  //  StopCount 84
                                    {1,1,1,1,1,1,1,1},  //  StopCount 85
                                    {1,1,1,1,1,1,1,1},  //  StopCount 86
                                    {1,1,1,1,1,1,1,1},  //  StopCount 87
                                    {1,1,1,1,1,1,1,1},  //  StopCount 88
                                    {1,1,1,1,1,1,1,1},  //  StopCount 89
                                    {1,1,1,1,1,1,1,1},  //  StopCount 90
                                    {1,1,1,1,1,1,1,1},  //  StopCount 91
                                    {1,1,1,1,1,1,1,1},  //  StopCount 92
                                    {1,1,1,1,1,1,1,1},  //  StopCount 93
                                    {1,1,1,1,1,1,1,1},  //  StopCount 94
                                    {1,1,1,1,1,1,1,1},  //  StopCount 95
                                    {1,1,1,1,1,1,1,1},  //  StopCount 96
                                    {0,1,0,1,0,1,0,1},  //  StopCount 97
                                    {0,1,0,1,0,0,0,0},  //  StopCount 98
                                    {0,1,0,1,0,0,0,0},  //  StopCount 99
                                    {0,1,0,1,0,0,0,0},  //  StopCount 100
                                    {0,1,0,1,0,0,0,0},  //  StopCount 101
                                    {0,1,0,1,0,0,0,0},  //  StopCount 102
                                    {0,1,0,1,0,0,0,0},  //  StopCount 103
                                    {0,1,0,1,0,0,0,0},  //  StopCount 104
                                    {0,1,0,1,0,0,0,0},  //  StopCount 105
                                    {0,1,0,1,0,0,0,0},  //  StopCount 106
                                    {0,1,0,1,0,0,0,0},  //  StopCount 107
                                    {0,1,0,1,0,0,0,0},  //  StopCount 108
                                    {0,1,0,1,0,0,0,0},  //  StopCount 109
                                    {0,1,0,1,0,0,0,0},  //  StopCount 110
                                    {0,1,0,1,0,0,0,0},  //  StopCount 111
                                    {0,1,0,1,0,0,0,0},  //  StopCount 112
                                    {0,0,0,0,0,0,0,0},  //  StopCount 113
                                    {0,0,0,0,0,0,0,0},  //  StopCount 114
                                    {0,0,0,0,0,0,0,0},  //  StopCount 115
                                    {0,0,0,0,0,0,0,0},  //  StopCount 116
                                    {0,0,0,0,0,0,0,0},  //  StopCount 117
                                    {0,0,0,0,0,0,0,0},  //  StopCount 118
                                    {0,0,0,0,0,0,0,0},  //  StopCount 119
                                    {0,0,0,0,0,0,0,0},  //  StopCount 120
                                    {0,0,0,0,0,0,0,0},  //  StopCount 121
                                    {0,0,0,0,0,0,0,0},  //  StopCount 122
                                    {0,0,0,0,0,0,0,0},  //  StopCount 123
                                    {0,0,0,0,0,0,0,0},  //  StopCount 124
                                    {0,0,0,0,0,0,0,0},  //  StopCount 125
                                    {0,0,0,0,0,0,0,0},  //  StopCount 126
                                    {0,0,0,0,0,0,0,0},  //  StopCount 127
                                    {0,0,0,0,0,0,0,0},  //  StopCount 128
                                    {1,0,1,0,1,0,1,0},  //  StopCount 129
                                    {1,0,1,0,1,1,1,1},  //  StopCount 130
                                    {1,0,1,0,1,1,1,1},  //  StopCount 131
                                    {1,0,1,0,1,1,1,1},  //  StopCount 132
                                    {1,0,1,0,1,1,1,1},  //  StopCount 133
                                    {1,0,1,0,1,1,1,1},  //  StopCount 134
                                    {1,0,1,0,1,1,1,1},  //  StopCount 135
                                    {1,0,1,0,1,1,1,1},  //  StopCount 136
                                    {1,0,1,0,1,1,1,1},  //  StopCount 137
                                    {1,0,1,0,1,1,1,1},  //  StopCount 138
                                    {1,0,1,0,1,1,1,1},  //  StopCount 139
                                    {1,0,1,0,1,1,1,1},  //  StopCount 140
                                    {1,0,1,0,1,1,1,1},  //  StopCount 141
                                    {1,0,1,0,1,1,1,1},  //  StopCount 142
                                    {1,0,1,0,1,1,1,1},  //  StopCount 143
                                    {1,0,1,0,1,1,1,1},  //  StopCount 144
                                    {1,1,1,1,1,1,1,1},  //  StopCount 145
                                    {1,1,1,1,1,1,1,1},  //  StopCount 146
                                    {1,1,1,1,1,1,1,1},  //  StopCount 147
                                    {1,1,1,1,1,1,1,1},  //  StopCount 148
                                    {1,1,1,1,1,1,1,1},  //  StopCount 149
                                    {1,1,1,1,1,1,1,1},  //  StopCount 150
                                    {1,1,1,1,1,1,1,1},  //  StopCount 151
                                    {1,1,1,1,1,1,1,1},  //  StopCount 152
                                    {1,1,1,1,1,1,1,1},  //  StopCount 153
                                    {1,1,1,1,1,1,1,1},  //  StopCount 154
                                    {1,1,1,1,1,1,1,1},  //  StopCount 155
                                    {1,1,1,1,1,1,1,1},  //  StopCount 156
                                    {1,1,1,1,1,1,1,1},  //  StopCount 157
                                    {1,1,1,1,1,1,1,1},  //  StopCount 158
                                    {1,1,1,1,1,1,1,1},  //  StopCount 159
                                    {1,1,1,1,1,1,1,1},  //  StopCount 160
                                    {0,1,0,1,0,1,0,1},  //  StopCount 161
                                    {0,1,0,1,0,0,0,0},  //  StopCount 162
                                    {0,1,0,1,0,0,0,0},  //  StopCount 163
                                    {0,1,0,1,0,0,0,0},  //  StopCount 164
                                    {0,1,0,1,0,0,0,0},  //  StopCount 165
                                    {0,1,0,1,0,0,0,0},  //  StopCount 166
                                    {0,1,0,1,0,0,0,0},  //  StopCount 167
                                    {0,1,0,1,0,0,0,0},  //  StopCount 168
                                    {0,1,0,1,0,0,0,0},  //  StopCount 169
                                    {0,1,0,1,0,0,0,0},  //  StopCount 170
                                    {0,1,0,1,0,0,0,0},  //  StopCount 171
                                    {0,1,0,1,0,0,0,0},  //  StopCount 172
                                    {0,1,0,1,0,0,0,0},  //  StopCount 173
                                    {0,1,0,1,0,0,0,0},  //  StopCount 174
                                    {0,1,0,1,0,0,0,0},  //  StopCount 175
                                    {0,1,0,1,0,0,0,0},  //  StopCount 176
                                    {0,0,0,0,0,0,0,0},  //  StopCount 177
                                    {0,0,0,0,0,0,0,0},  //  StopCount 178
                                    {0,0,0,0,0,0,0,0},  //  StopCount 179
                                    {0,0,0,0,0,0,0,0},  //  StopCount 180
                                    {0,0,0,0,0,0,0,0},  //  StopCount 181
                                    {0,0,0,0,0,0,0,0},  //  StopCount 182
                                    {0,0,0,0,0,0,0,0},  //  StopCount 183
                                    {0,0,0,0,0,0,0,0},  //  StopCount 184
                                    {0,0,0,0,0,0,0,0},  //  StopCount 185
                                    {0,0,0,0,0,0,0,0},  //  StopCount 186
                                    {0,0,0,0,0,0,0,0},  //  StopCount 187
                                    {0,0,0,0,0,0,0,0},  //  StopCount 188
                                    {0,0,0,0,0,0,0,0},  //  StopCount 189
                                    {0,0,0,0,0,0,0,0},  //  StopCount 190
                                    {0,0,0,0,0,0,0,0},  //  StopCount 191
                                    {0,0,0,0,0,0,0,0},  //  StopCount 192
                                    {1,0,1,0,1,0,1,0},  //  StopCount 193
                                    {1,0,1,0,1,1,1,1},  //  StopCount 194
                                    {1,0,1,0,1,1,1,1},  //  StopCount 195
                                    {1,0,1,0,1,1,1,1},  //  StopCount 196
                                    {1,0,1,0,1,1,1,1},  //  StopCount 197
                                    {1,0,1,0,1,1,1,1},  //  StopCount 198
                                    {1,0,1,0,1,1,1,1},  //  StopCount 199
                                    {1,0,1,0,1,1,1,1},  //  StopCount 200
                                    {1,0,1,0,1,1,1,1},  //  StopCount 201
                                    {1,0,1,0,1,1,1,1},  //  StopCount 202
                                    {1,0,1,0,1,1,1,1},  //  StopCount 203
                                    {1,0,1,0,1,1,1,1},  //  StopCount 204
                                    {1,0,1,0,1,1,1,1},  //  StopCount 205
                                    {1,0,1,0,1,1,1,1},  //  StopCount 206
                                    {1,0,1,0,1,1,1,1},  //  StopCount 207
                                    {1,0,1,0,1,1,1,1},  //  StopCount 208
                                    {1,1,1,1,1,1,1,1},  //  StopCount 209
                                    {1,1,1,1,1,1,1,1},  //  StopCount 210
                                    {1,1,1,1,1,1,1,1},  //  StopCount 211
                                    {1,1,1,1,1,1,1,1},  //  StopCount 212
                                    {1,1,1,1,1,1,1,1},  //  StopCount 213
                                    {1,1,1,1,1,1,1,1},  //  StopCount 214
                                    {1,1,1,1,1,1,1,1},  //  StopCount 215
                                    {1,1,1,1,1,1,1,1},  //  StopCount 216
                                    {1,1,1,1,1,1,1,1},  //  StopCount 217
                                    {1,1,1,1,1,1,1,1},  //  StopCount 218
                                    {1,1,1,1,1,1,1,1},  //  StopCount 219
                                    {1,1,1,1,1,1,1,1},  //  StopCount 220
                                    {1,1,1,1,1,1,1,1},  //  StopCount 221
                                    {1,1,1,1,1,1,1,1},  //  StopCount 222
                                    {1,1,1,1,1,1,1,1},  //  StopCount 223
                                    {1,1,1,1,1,1,1,1},  //  StopCount 224
                                    {0,1,0,1,0,1,0,1},  //  StopCount 225
                                    {0,1,0,1,0,0,0,0},  //  StopCount 226
                                    {0,1,0,1,0,0,0,0},  //  StopCount 227
                                    {0,1,0,1,0,0,0,0},  //  StopCount 228
                                    {0,1,0,1,0,0,0,0},  //  StopCount 229
                                    {0,1,0,1,0,0,0,0},  //  StopCount 230
                                    {0,1,0,1,0,0,0,0},  //  StopCount 231
                                    {0,1,0,1,0,0,0,0},  //  StopCount 232
                                    {0,1,0,1,0,0,0,0},  //  StopCount 233
                                    {0,1,0,1,0,0,0,0},  //  StopCount 234
                                    {0,1,0,1,0,0,0,0},  //  StopCount 235
                                    {0,1,0,1,0,0,0,0},  //  StopCount 236
                                    {0,1,0,1,0,0,0,0},  //  StopCount 237
                                    {0,1,0,1,0,0,0,0},  //  StopCount 238
                                    {0,1,0,1,0,0,0,0},  //  StopCount 239
                                    {0,1,0,1,0,0,0,0},  //  StopCount 240
                                    {0,0,0,0,0,0,0,0},  //  StopCount 241
                                    {0,0,0,0,0,0,0,0},  //  StopCount 242
                                    {0,0,0,0,0,0,0,0},  //  StopCount 243
                                    {0,0,0,0,0,0,0,0},  //  StopCount 244
                                    {0,0,0,0,0,0,0,0},  //  StopCount 245
                                    {0,0,0,0,0,0,0,0},  //  StopCount 246
                                    {0,0,0,0,0,0,0,0},  //  StopCount 247
                                    {0,0,0,0,0,0,0,0},  //  StopCount 248
                                    {0,0,0,0,0,0,0,0},  //  StopCount 249
                                    {0,0,0,0,0,0,0,0},  //  StopCount 250
                                    {0,0,0,0,0,0,0,0},  //  StopCount 251
                                    {0,0,0,0,0,0,0,0},  //  StopCount 252
                                    {0,0,0,0,0,0,0,0},  //  StopCount 253
                                    {0,0,0,0,0,0,0,0},  //  StopCount 254
                                    {0,0,0,0,0,0,0,0},  //  StopCount 255
                                    {0,0,0,0,0,0,0,0},  //  StopCount 256
                                    {1,0,1,0,1,0,1,0},  //  StopCount 257
                                    {1,0,1,0,1,1,1,1},  //  StopCount 258
                                    {1,0,1,0,1,1,1,1},  //  StopCount 259
                                    {1,0,1,0,1,1,1,1},  //  StopCount 260
                                    {1,0,1,0,1,1,1,1},  //  StopCount 261
                                    {1,0,1,0,1,1,1,1},  //  StopCount 262
                                    {1,0,1,0,1,1,1,1},  //  StopCount 263
                                    {1,0,1,0,1,1,1,1},  //  StopCount 264
                                    {1,0,1,0,1,1,1,1},  //  StopCount 265
                                    {1,0,1,0,1,1,1,1},  //  StopCount 266
                                    {1,0,1,0,1,1,1,1},  //  StopCount 267
                                    {1,0,1,0,1,1,1,1},  //  StopCount 268
                                    {1,0,1,0,1,1,1,1},  //  StopCount 269
                                    {1,0,1,0,1,1,1,1},  //  StopCount 270
                                    {1,0,1,0,1,1,1,1},  //  StopCount 271
                                    {1,0,1,0,1,1,1,1},  //  StopCount 272
                                    {1,1,1,1,1,1,1,1},  //  StopCount 273
                                    {1,1,1,1,1,1,1,1},  //  StopCount 274
                                    {1,1,1,1,1,1,1,1},  //  StopCount 275
                                    {1,1,1,1,1,1,1,1},  //  StopCount 276
                                    {1,1,1,1,1,1,1,1},  //  StopCount 277
                                    {1,1,1,1,1,1,1,1},  //  StopCount 278
                                    {1,1,1,1,1,1,1,1},  //  StopCount 279
                                    {1,1,1,1,1,1,1,1},  //  StopCount 280
                                    {1,1,1,1,1,1,1,1},  //  StopCount 281
                                    {1,1,1,1,1,1,1,1},  //  StopCount 282
                                    {1,1,1,1,1,1,1,1},  //  StopCount 283
                                    {1,1,1,1,1,1,1,1},  //  StopCount 284
                                    {1,1,1,1,1,1,1,1} };  //  StopCount 285
                                    

// MH_SEL=1 for DRVH		0xE1E3
// MH_SEL=2 for DRVL		0xE2E3
// MH_SEL=3 for IOEH		0xE3E3	
// MH_SEL=4 for IOEL		0xE4E3	
// MH_SEL=5 for STBHA		0xE5E3	
// MH_SEL=6 for STBHB		0xE6E3	
// MH_SEL=7 for STBLA		0xE7E3	
// MH_SEL=8 for STBLB		0xE8E3	
  unsigned int  valCHAN_BUS[]=  {	0xE1E3, 0xE2E3,	0xE3E3,	0xE4E3,	0xE5E3,	0xE6E3,	0xE7E3,	0xE8E3};
  string  strCHAN_BUS[]=  {	"DRVH", "DRVL", "IOEH", "IOEL",	"STBHA", "STBHB", "STBLA", "STBLB"};
  unsigned int   patVal[]=  {	0x00, 0x81, 0x82, 0x84, 0x88, 0x90, 0xa0, 0xc0, 0xff};
  string  strPat[]=  {	"pat_0x00", "pat_0x81", "pat_0x82", "pat_0x84", "pat_0x88", "pat_0x90", "pat_0xa0", "pat_0xc0", "pat_0xff"};
  // A and B tsets
  for (int patNum=0; patNum<9; patNum++) // 0x00, 0x81, 0x82, 0x84, 0x88, 0x90, 0xa0, 0xc0,0xff
    {
      int tsetpat(0);
     
      tsetpat=patVal[patNum];
      tsetpat = tsetpat | (tsetpat<<8);// 0x0000, 0x8181, 0x8282, 0x8484, 0x8888, 0x9090, 0xA0A0, 0xc0c0,0xffff
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          reg.setResource(hwc.getResource());
          
          reg.write(PE::TGOVR_DAT,  tsetpat );  
          reg.write(PE::TGOVR_IOE,  tsetpat );  
          reg.write(PE::TGOVR_STB0,  tsetpat );  
          reg.write(PE::TGOVR_STB1,  tsetpat );  
        }

      // loop on every verniers (total 8) connect the ADC and measure:
      for (int vernTsets = 0; vernTsets<8; ++vernTsets)
        {
          for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
            {
              Core::HWContext::ResourcePusher pushit(hwc, *segItr);
              reg.setResource(hwc.getResource());
              //b. Point ADC to first Vernier (eg DRVH) 
              reg.write(PE::CHAN_BUS, valCHAN_BUS[vernTsets]); 
            }

          measA[patNum][vernTsets].Resize(pin_count, 0);
          GX1DcvUtil::readADCVoltageMeasure(iPins, 8, measA[patNum][vernTsets], 0/*simVal*/, false/*false= don't use Cal*/);
          int index(0);
          for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++index) {
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            
            string logMsgStr="Intermidiate ADC Meas. patNum= "+ strPat[patNum] +
              ". vernTsets= "+ strCHAN_BUS[vernTsets];

            // dlogMsg +=logStr;
            double  measVal=measA[patNum][vernTsets][index];
              GenericDlog::DLog((patNum*20)+vernTsets, slot, chan, 
                                measVal,
                                -0.2, -1.0, 1.0, 
                                DCV::DLOG_SCALE_AUTO,
                                DCV::DLOG_UNIT_VOLT, logMsgStr.c_str());
          }

        }
    }// for (int patNum=0; patNum<9;
  #if 1
  for (int patNum=1; patNum<9; patNum++) // 0x00, 0x81, 0x82, 0x84, 0x88, 0x90, 0xa0, 0xc0,0xff
    {
      // loop on every verniers (total 8) connect the ADC and measure:
      for (int vernTsets = 0; vernTsets<8; ++vernTsets)
        {
          int index(0);
          for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++index) {
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();


            string logMsgStr="Delta DC test ADC Meas from 0. patNum= "+ strPat[patNum] +
              ". vernTsets= "+ strCHAN_BUS[vernTsets];

            double  measVal=measA[patNum][vernTsets][index] - measA[0][vernTsets][index];
              GenericDlog::DLog(10000+(patNum*20)+vernTsets, slot, chan, 
                                measVal,
                                -0.2, -1.0, -0.001, 
                                DCV::DLOG_SCALE_AUTO,
                                DCV::DLOG_UNIT_VOLT, logMsgStr.c_str());
          }
        }
    }// for (int patNum=0; patNum<9;
#endif

  //j. Turn PE.GLBL_CTRL field VERN_OVER field off.
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *segItr);
			reg.setResource(hwc.getResource());
      
      //a. Force first A time set value on all 8
      reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_VERN_OVR_WE); 
    }


  
  //////////////////////////////////////////////////////////////////////////////////
  //LOAD the pattern(s) on all the GX1 boards.
  //////////////////////////////////////////////////////////////////////////////////
  std::string fileName = GetPatternFilePath("gx1","GX1_VernierFIFOTest.xml");
  GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance());
 
  //Making sure that any pattern is stopped *and* unloaded..." << std::endl;
  loader->stop(hwc);
  loader->unloadPatterns(hwc);
  
  loader->load(fileName.c_str(), hwc); // load per instrument

   // loop on 8 patterns 
   for (int patNum=1; patNum<9; patNum++) // 0x00, 0x81, 0x82, 0x84, 0x88, 0x90, 0xa0, 0xc0,0xff
    {
      //  int patNum=8;
      
      // loop on 34 stop counts. stopCount=30 to 63
      for (int StopCnt=30; StopCnt < (256+30); StopCnt++)
          {
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
              {
                Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                reg.setResource(hwc.getResource());
                
                //a. Force first A time set value on all 8
                reg.write(STG::FCC_CSR, STG::FCC_CSR_ST_ON_CNT | STG::FCC_CSR_ST_WE); 
                reg.write(STG::FCC_SOC, StopCnt); 
                
              }
            
            if (!LTXC::Core::TesterBusIf().isSimMode()) 
              GX1DiagPatternLoader::instance()->start( strPat[patNum], hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);       
            
            // loop on every verniers (total 8) connect the ADC and measure:
            for (int vernTsets = 0; vernTsets<8; ++vernTsets)
              {
                for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
                  {
                    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                    reg.setResource(hwc.getResource());
                    //b. Point ADC to first Vernier (eg DRVH) 
                    reg.write(PE::CHAN_BUS, valCHAN_BUS[vernTsets]); 
                  }
                
                measB.Resize(pin_count, 0);
                GX1DcvUtil::readADCVoltageMeasure(iPins, 8, measB, 0/*simVal*/, false/*false= don't use Cal*/);
                string logMsgStr="Pattern Exec Intermediate ADC Meas. StopCount= " + boost::lexical_cast<std::string>(StopCnt) +
                  ". Patern = "+ strPat[patNum]+
                  ". vernTsets= "+ strCHAN_BUS[vernTsets];
                
                int index(0);
                for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++index) 
                  {
                    int slot = (*pinIter).GetBoardSlot();
                    int chan = (*pinIter).GetBoardChannel();
                    
                    // dlogMsg +=logStr;
                    double  measVal=measB[index];

                    double  diffValA=((measA[patNum][vernTsets][index] + measA[0][vernTsets][index])/2) - measVal ;                    
                    
                    string logMsgStr3="Compare to expected PassFail. StopCount= " + boost::lexical_cast<std::string>(StopCnt) +
                      ". Patern = "+ strPat[patNum]+
                      ". vernTsets= "+ strCHAN_BUS[vernTsets]+
                      ". measVal= "+ boost::lexical_cast<std::string>(measVal)+
                      ". (threshold - measVal)= "+ boost::lexical_cast<std::string>(diffValA);
                    
                    int rslt(0);//e 1= ADC value less than threshold,  0 = ADC Value > threshold.
                    if (measVal < (measA[patNum][vernTsets][index] + measA[0][vernTsets][index])/2)
                      rslt=1;
                    else
                      rslt=0;
                    
                    GenericDlog::DLog(40000+(StopCnt*20)+vernTsets, slot, chan, 
                                      rslt,
                                      expPassFail[StopCnt-30][vernTsets],expPassFail[StopCnt-30][vernTsets],expPassFail[StopCnt-30][vernTsets],  
                                      DCV::DLOG_SCALE_AUTO,
                                      DCV::DLOG_UNIT_INT, logMsgStr3.c_str());
                    
                  }
              }//for (int vernTsets = 0
            
          }//// loop on 34 stop
    }// for (int patNum=0; 
   
   if (anyFail==false){
     return DIAGSTATUS_PASS;
   } else {
     return DIAGSTATUS_FAIL;
   }
}

void GX1_VernierFIFOTest::TaskCleanup(const utl_IPinML& iPins){

  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  
 //Restore the PWR mode. toggle the driver so that it really updates and not just use saved caches.
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");

  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::HWContext::ResourcePusher myPush(hwc, rsrc);

  GXModesCache *calCache(GXModesCache::instance());
  calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false); //restore Cal
  GX1DiagPatternLoader::instance()->stop(hwc);// Unregister Events
	Core::Register &reg(hwc.getRegister());

  using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      reg.setResource(hwc.getResource());
      reg.write(STG::FCC_CSR, STG::FCC_CSR_ST_WE); 
      reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_VERN_OVR_WE); 
      
    }
  
}

