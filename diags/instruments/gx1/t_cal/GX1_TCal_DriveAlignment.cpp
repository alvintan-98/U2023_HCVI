/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_TCal_DriveAlignment.cpp
// Purpose: GX1 Timing Calibration for Drive Alignment
// History: 04/25/2013 Sam Kirk  Rev. 1.0  Created
//
// References:
// [REF1] "Stinger DCV Timing Calibration SDS", Sam Kirk, v1.1 
// \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\Design Specifications\Stinger_DCV_Timing_Cal_Sfw_Design_Spec.docm
// [REF2] TCAL_task_summary.xlsx, Jeffrey Currin, Ben Brown
// [REF3] "Stinger Gross Hardware Skew Estimates and Trace-Length Measurements", v0.3 
// \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\WorkSheets\Hardware_Skew.xlsx
// [REF4] StgPat v0.26
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_TCal_DriveAlignment.h"			// class definition (must be first #include)
#include "libdiags/DcvUtils/DcvUtils.h"			// RegWrite(), RegRead(), RegWriteVector()
//#include "GX1_TCal_DriveBurstTimingSearch.h"	// for GX1_DriveSearch, a real generic search app just for Drive Alignment Cal
#include "UnisonDlog.h"							// for UnisonDlog::
#include "GX1_TCal_TestID_Registry.h"			// for GX1_TCal_Registry
#include "UDSDiagSupport.h"						// for DiagSupportLib::GetTaskParameter
												// and DiagSupportLib::GetTaskLimits
#include "GX1_TCal_Support.h"					// GX1 TCal support library
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
												// for Stinger diagnostic pattern loader API
												// for Core::Resource
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"		// GX1 Cal File Handler, aka Instrument CalData Facility

#include <iomanip>								// for std::setfill(); Note: no ".h"
#include <string>								// for std::string
#include <iostream>								// for std::cout
#include <sstream>								// for std::stringstream
#include <math.h>								// for round() and definition of NAN; isnan
//#include "GX1_TCal_FB_Compare_Levels_Cal.h"		// for calibrating the FB comparator levels
												// when using FBC_CAL_AUTO
#include "digital/diag/DIGITAL.h"  // for  UTL_DIGITALDIAG::instance()->SetMoonPeriod
#include "PatternFinder.h"

#include "dev/UTLPropertyManager.h"                             // for UTL_PROPERTY_MANAGER
#include "config/phx_lbrd_mainstreet/GX1_TcalFB.h"	// for the GX1_TcalFB::setTermCount() and stopCounters()
#include "../common/GX1_DiagUtil.h"  //for GX1DcvUtil
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"


using namespace LTXC;
using namespace DCV;		// for pattern_loader/GX1DiagPatternLoader.h:
using namespace DCV::GX1;	// for private support functions
using namespace DCVAPI;		// for PinGroupFilter

using namespace UTL;
using namespace Core;		// for WaitForTaggedDelay and CheckForTaggedTO in GX1_TCal_Support.h 
using namespace PHX_GX1;

using LTXC::Cosmos::MicroSecDelay;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables and support functions

//------------------------------------------------------------------------
// private namespace Support variables
//------------------------------------------------------------------------
#if 0
//                                                       1 1 1 1 1 1
//                                   0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
  const double fudgeFactorPerPin[] ={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //0..15
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //16..31
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //32..47
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //48..63
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //64..79
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //80..95
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //96..111
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //112..127
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //128..143
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //144..159
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //160..175
                                     0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};        //176..191
#endif
                                      
//                                                       1 1 1 1 1 1
//                                   0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
  const double fudgeFactorPerPin[] ={0,3,-29,-12,-17,6,3,48,5,-6,-61,-52,-34,10,44,95,                //0..15
                                     -48,-45,105,72,35,-7,-59,-53,57,68,59,36,-18,-35,-80,-87,        //16..31
                                     -28,-16,-8,43,33,59,-54,-30,12,70,8,50,-88,-36,-18,1,            //32..47
                                     -32,-50,-60,-40,126,53,9,-5,-77,-98,49,53,67,38,-15,-18,         //48..63
                                     75,48,-16,-31,-73,-56,26,27,-11,-23,-74,-50,24,38,45,51,         //64..79
                                     -4,23,-17,22,-44,-22,4,38,9,14,-76,-66,-28,7,39,102,             //80..95
                                     -46,-61,115,72,49,-11,-54,-64,70,44,68,35,-8,-33,-93,-83,        //96..111
                                     -5,-17,17,19,25,80,-58,-61,-74,-30,-22,20,21,78,-5,13,           //112..127
                                     -7,-14,-84,-2,20,65,11,11,-75,-51,-34,24,23,60,10,44,            //128..143
                                     58,24,6,-23,-55,-75,40,24,2,-9,-72,-36,4,19,41,51,               //144..159
                                     15,16,-19,-3,-30,-16,-4,42,2,-2,-65,-50,-33,-2,55,95,            //160..175
                                     -30,-43,113,85,17,-13,-62,-68,79,85,58,44,-27,-39,-105,-95};     //176..191


const double fudgeFactorDH_HS_avg[]={-2,-13,16,11,-2,-22,8,5,49,30,-29,-30,-14,1,4,-11,29,-9,7,-10,-23,-27,25,8,-7,-1,14,-3,-16,-16,37,-8,-14,-7,3,-14,35,5,-8,-1,4,-18,76,29,2,-56,-30,-8,30,21,45,5,-32,-11,-25,-33,12,11,3,-9,2,-15,11,-16,-2,-15,7,-3,28,6,-4,-17,33,5,62,12,-22,-62,-15,-13,6,-25,50,-12,-18,-2,-9,10,29,19,1,-34,-7,-21,10,4,10,27,-9,-19,-35,-16,33,10,-17,-4,-8,-10,-4,-25,43,24,-23,4,1,41,64,-11,-44,-31,30,-17,11,15,43,-41,-23,-20,80,-9,17,-15,-25,-36,-23,12,1,-20,1,-23,4,-7,45,0,39,-3,-8,-22,18,5,-27,-2,-1,-15,60,2,9,-39,-4,-11,-12,-2,35,31,-25,-13,-3,-9,62,11,-3,-32,-6,3,-26,-8,3,-15,9,-34,0,-1,6,31,1,-33,-6,-23,6,-7,40,21};
const double fudgeFactorDL_HS_avg[]={-14,-5,1,20,14,-13,-26,22,42,66,-12,-30,3,-21,-26,-22,7,-19,17,6,-24,-29,-3,47,17,-42,18,7,-5,-14,16,3,-32,11,-40,12,32,-5,5,18,-1,-44,61,43,17,-69,-21,13,31,5,70,5,-45,-5,-16,-43,3,49,-18,-10,14,-16,-23,0,26,-12,-23,9,17,1,8,-26,50,-10,52,15,-13,-55,-26,-13,-31,-19,31,33,11,-11,-34,21,-5,2,28,-60,27,-43,31,18,-2,33,-18,-18,-26,-25,46,11,-6,-10,-12,2,-13,-35,45,29,-42,31,2,69,74,-21,-69,-43,24,-16,-9,35,80,-61,-37,-17,98,-1,1,-11,-46,-50,-22,31,10,-17,-2,-11,6,-27,63,-20,33,19,-16,-24,4,9,-22,-4,-33,-1,49,8,29,-47,-11,5,0,4,28,12,-1,-24,7,-26,56,15,-18,-26,17,0,-42,-3,11,8,-20,9,-5,-4,-11,13,13,-26,10,-35,35,-30,44,-12};
const double fudgeFactorDH_HV_avg[]={-8,-8,27,8,1,-21,6,-5,71,48,-28,-48,-25,7,-11,-13,24,4,10,-7,-15,-18,16,-13,2,-9,13,4,-11,-16,21,-4,-24,-5,-3,-14,34,7,-4,10,11,-17,74,30,-10,-52,-28,-10,29,43,59,14,-46,-9,-42,-49,31,19,-8,-8,12,-16,1,-30,-8,2,3,-14,26,8,-3,-14,21,5,52,16,-25,-48,-12,-8,9,-26,50,-3,0,-11,-11,-8,21,25,-7,-33,0,-13,6,0,16,29,-14,-23,-42,-20,46,7,-34,-10,6,-4,-9,-25,46,30,-30,16,8,52,73,16,-62,-75,22,-12,12,15,41,-40,-18,-20,99,-28,20,-17,-40,-50,-32,48,11,-23,-4,-29,-2,-20,48,19,28,8,-14,-32,23,19,-31,-2,-4,-10,55,-9,0,-28,1,-6,-9,-7,34,29,-19,-5,-7,-15,64,25,-17,-37,-8,5,-20,-12,13,-16,13,-26,-3,-10,7,22,-6,-20,4,-13,17,-13,25,5};
const double fudgeFactorDL_HV_avg[]={-7,8,3,30,16,-32,-42,24,74,81,-28,-42,13,-28,-47,-22,29,1,-1,0,-22,-24,-14,30,9,-46,10,12,-10,-3,26,1,-26,14,-28,13,38,-6,-17,10,21,-22,72,55,-2,-72,-45,-5,38,29,81,18,-53,-8,-47,-57,21,70,-20,-4,-6,-24,-26,-10,36,-4,-2,18,14,-7,-14,-41,44,-19,53,13,-11,-51,-19,-11,-12,-11,39,63,-23,-20,-50,13,4,35,22,-47,23,-53,11,6,8,60,-37,-14,-30,-18,33,-2,-22,-14,-19,12,8,-21,29,27,-21,33,7,79,74,-17,-92,-63,27,1,-6,33,103,-80,-59,-19,155,-49,5,-3,-60,-56,-63,71,22,-21,1,-1,-3,-30,58,-27,34,17,-18,-9,20,0,-34,-10,-22,-27,49,10,41,-34,-10,-5,9,-10,47,31,-2,-21,-24,-30,58,18,-21,-32,9,7,-37,-3,38,13,-17,12,-22,-26,-8,9,12,-35,24,-16,31,-35,34,-16};


  const double fudgeFactorBy8DH_HS_avg[]={-11,-5,-11,22,17,-11,-9,10,12,-9,17,-4,-6,22,2,2,16,5,26,6,21,2,14,1};
  const double fudgeFactorBy8DL_HS_avg[]={-74,-30,-18,35,28,-2,-41,-51,6,-11,18,-8,-33,-17,-28,-40,37,32,12,9,12,4,4,-2};
  const double fudgeFactorBy8DH_HV_avg[]={-68,-41,4,10,10,-13,-51,-41,25,-6,14,-21,-35,-29,-51,-55,27,46,41,24,32,16,19,-5};
  const double fudgeFactorBy8DL_HV_avg[]={-149,-131,-65,-50,-46,-58,-130,-111,-24,-74,-57,-97,-137,-106,-113,-93,-21,40,-1,-6,-13,-46,-64,-94};


  //Rev4 Cal corrections

  //                                                         1 1 1 1 1 1
  //                                     0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
  const double fudgeFactorPerPinRevD[] ={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //0..15
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //16..31
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //32..47
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //48..63
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //64..79
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //80..95
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //96..111
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //112..127
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //128..143
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //144..159
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,        //160..175
                                         0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};        //176..191

const double fudgeFactorDH_HS_avgRevD[]={-24,-24,-15,-7,-2,9,29,33,44,25,-69,-82,-25,-3,25,86,-31,-51,132,75,17,-23,-47,-70,85,46,79,50,-18,-49,-86,-108,-22,0,-15,30,62,45,-64,-35,37,56,71,61,-104,-97,-42,19,7,-20,-11,-15,93,35,-29,-59,-82,-63,43,61,95,36,-24,-66,106,46,-44,-60,-44,-66,32,28,4,-26,-10,-29,13,-14,18,42,-10,4,42,21,-43,-29,1,15,56,56,-86,-80,-32,-3,28,60,-49,-63,123,76,15,-33,-33,-35,70,58,77,37,-21,-72,-51,-95,-42,-18,22,62,99,81,-100,-103,-63,-34,-6,45,59,29,-29,1,50,-57,-43,-1,25,27,-28,27,-50,-57,-29,25,-5,27,48,40,107,40,-17,-38,-39,-82,39,-10,-4,-18,-18,-43,1,-11,45,46,-19,-9,8,-4,-29,-8,24,37,31,8,-68,-75,-17,26,26,70,-28,-70,123,94,19,-48,-32,-58,98,76,68,33,-16,-37,-122,-101,26,70,-28,-70,123,94,19,-48,-32,-58,98,76,68,33,-16,-37,-122,-101};  

const double fudgeFactorDL_HS_avgRevD[]={-29,-40,-28,11,7,12,10,56,38,18,-53,-84,-34,5,52,58,-47,-41,135,73,46,-43,-56,-65,98,43,77,44,-22,-60,-76,-106,-38,-10,14,7,66,42,-67,-16,32,60,106,79,-120,-95,-80,18,-4,-48,-24,-41,100,58,3,-44,-60,-57,53,47,52,22,-13,-44,95,18,-31,-65,-52,-34,41,27,19,-31,-4,-47,-5,-1,6,63,-19,19,28,13,-64,-6,4,26,24,33,-75,-80,-44,16,10,116,-26,-68,133,54,6,-22,-46,-32,51,58,73,25,-23,-57,-65,-61,-41,-16,39,37,72,78,-83,-88,-53,-57,13,30,60,57,-14,-37,59,-75,-23,6,31,34,-17,-15,-35,-67,-10,7,21,4,55,24,101,17,-20,-33,-46,-55,21,16,-35,-13,1,-80,37,-13,44,58,-7,-6,9,1,-4,-28,-9,45,37,7,-62,-88,-15,20,10,91,-30,-44,127,62,13,-30,-28,-71,77,81,72,17,-9,-49,-120,-72,10,91,-30,-44,127,62,13,-30,-28,-71,77,81,72,17,-9,-49,-120,-72};

const double fudgeFactorDH_HV_avgRevD[]={-9,-40,-12,1,11,24,13,12,72,55,-76,-100,-22,-15,26,60,-24,-61,126,77,42,-40,-49,-70,99,45,78,48,-1,-45,-96,-127,-21,16,-20,28,52,50,-65,-41,38,71,80,74,-106,-101,-48,-9,20,-12,6,3,85,21,-40,-83,-69,-43,27,43,107,34,-44,-57,102,60,-49,-68,-42,-68,29,35,16,-17,-25,-24,-4,-31,35,49,-6,18,45,21,-46,-34,0,1,64,46,-89,-79,-22,2,21,58,-40,-46,106,71,21,-31,-32,-49,69,61,86,43,-27,-73,-53,-105,-25,-8,39,73,120,81,-145,-135,-52,-32,-14,48,73,50,-50,-23,113,-72,-32,-3,-13,-3,-42,54,-45,-41,-31,19,-5,12,57,34,112,57,-23,-41,-30,-117,46,-4,7,-16,-26,-47,14,-8,31,44,-17,2,12,8,-12,-4,18,-7,29,18,-60,-71,-24,26,30,52,-32,-43,126,69,19,-55,-40,-45,90,71,73,22,-3,-36,-106,-111,30,52,-32,-43,126,69,19,-55,-40,-45,90,71,73,22,-3,-36,-106,-111};      


const double fudgeFactorDL_HV_avgRevD[]={-29,-15,-25,14,8,11,13,23,49,10,-46,-88,-49,2,53,70,-44,-40,125,89,35,-33,-68,-64,110,32,81,41,-25,-53,-79,-109,-30,-5,20,9,73,28,-77,-19,28,51,98,72,-115,-84,-74,26,11,-46,-13,-38,99,38,-14,-36,-92,-76,64,67,77,27,-20,-48,106,33,-28,-68,-70,-41,46,21,9,-37,-14,-52,6,0,9,80,-17,23,33,4,-60,-7,-1,23,45,46,-86,-81,-37,8,3,101,-21,-53,137,39,8,-17,-56,-38,67,67,79,25,-32,-65,-70,-69,-51,-14,37,46,72,79,-79,-91,-57,-47,9,25,56,71,-6,-51,90,-97,-30,7,-6,38,-1,0,-20,-64,-24,5,19,16,47,20,104,30,-19,-41,-48,-64,33,7,-33,-6,-1,-81,34,-16,44,58,-10,-4,6,-13,7,-17,-5,37,42,3,-61,-76,-19,17,10,83,-38,-51,146,63,13,-36,-22,-75,74,98,74,20,-8,-56,-135,-68,10,83,-38,-51,146,63,13,-36,-22,-75,74,98,74,20,-8,-56,-135,-68};    


  //                                                                1 1 1 1 1 1 1 1 1 2 2 2 2
  //                                          0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
  const double fudgeFactorBy8DH_HS_avgRevD[]={-14,10,14,67,49,39,28,38,46,22,50,38,20,41,34,23,32,25,54,47,53,37,19,34};
  const double fudgeFactorBy8DL_HS_avgRevD[]={35,49,44,91,77,62,63,85,70,44,72,47,21,67,77,96,50,27,75,51,65,54,36,40};
  const double fudgeFactorBy8DH_HV_avgRevD[]={-63,-47,1,38,23,13,-18,-21,36,6,20,-4,-24,-6,-27,-40,26,36,44,36,47,29,10,18};
  const double fudgeFactorBy8DL_HV_avgRevD[]={-2,31,24,68,58,46,30,48,45,22,56,23,-4,39,62,64,33,25,51,30,41,33,22,22};

  // Electrical Length from average driver 8 pin group to Tcal comparators, normalized across all 24 8 pin groups.
  const double fudgeFactorBy8_avgRevD[]={7,10,23,13,7,10,16,12,9,18,7,10,23,13,13,0,0,13,9,18,7,10,23,13};

	Core::HWContext	&HWC(Core::TesterBusIf().getThreadInfo().getHWContext());

	std::string   thePattern;

	// Pin lists in the external format for working with DIGITAL drivers
  PinML  allTCalPins;

	FloatS1D	offsetResults;
		// raw skew search results from the generic search app expressed as a timing marker offsets

	// These are the default values in case there's no XML file (as when running under OpTool
	// rather than SMC+). They are much looser than the XML which reflects the estimates given
	// by hardware engineering.  See REF3.
	// Normally, we run under SMC+ and there is an XML file, so these values are over-written (below).
	// Time unit is nsecs and is properly scaled by the logger which uses these values.

	double EXPECTED_skew;  // nsecs
	double LO_skew;
	double HI_skew;

	double EXPECTED_offset;
	double LO_offset;
	double HI_offset;

	double EXPECTED_gain;
	double LO_gain;
	double HI_gain;

	std::string errMsg;

#define TEST_ID_ERROR			10000	// Errors - not limit check failures;
										//		always followed by an immediate cessation of this task with return DIAGSTATUS_FAIL

#define LSB 		(double) (5.0e-9 / 512) 
#define adjLSB 		LSB // for now The ClkRef50 is 50Mhz
#define FIXTURE_CAL_OFFSET (double) (16.0e-9) //for fixture cal budget.


  // write delays to the pins total of 1 coarse and 2 fines (Dh and Dlo for both fine and coarse.
  void NormalizeAndLoadToHW(const utl_IPinML& iPins, FloatS1D& skewSS){
    using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.

    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    // Get the resources for the PinML.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
    Core::HWContext::ResourcePusher myPush(hwc, rsrc);
    Register &reg(hwc.getRegister());

    //cout <<"\n Normalize and load to the Verniers "<<endl;

      //Normalize
    int chIndx=0;
    const	int nSlices( 192 );
    double slowestPinVal(-9999);
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr, ++chIndx){
      if (slowestPinVal < skewSS[chIndx])
        slowestPinVal= skewSS[chIndx]; // biggest delay is the slowest value.
    }
    chIndx=0;

    // for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr, ++chIndx){

      int chNum   = rItr.getInstrRelativeId();

      // subtract the current pin from the slowest pin. This will be the delay this pin needs to align with the slowest pin.
      double thisPinSkew= slowestPinVal - skewSS[chIndx];
      double hwVal =thisPinSkew   / adjLSB;
      hwVal +=(adjLSB/2.0); //add half LSB to round it
      int CoarseDelayValue=hwVal/512;
      int FineDelayValue = hwVal - (CoarseDelayValue*512);

      reg.setResource(*rItr); 
      reg.write(STG::TG_DRVDAT_T0, CoarseDelayValue); 
      reg.write(PE::TGCAL_DAT1, FineDelayValue);
      reg.write(PE::TGCAL_DAT0, FineDelayValue);
    }
    // GenericDlog::DLogPassMessage(slot, 0, TEST_ID_ERROR+9939, " After Writing All the skew to HW for this Spear", "");

  }
  // write delays to the pins total of 1 coarse and 2 fines (Dh and Dlo for both fine and coarse.
  //Renormalize after groupCal
  void NormalizeAndLoadToHWPerPin(const utl_IPinML& iPins, FloatS1D& skewSS, FloatS1D& reSkewSS){
    using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.

    //cout <<" \n Normalize and load to the Verniers Including Remeas PerPin:"<<endl;
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    // Get the resources for the PinML.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
    Core::HWContext::ResourcePusher myPush(hwc, rsrc);
    Register &reg(hwc.getRegister());
 
      //Normalize
    int chIndx=0;
    const	int nSlices( 192 );
    double slowestPinVal(-9999);
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr, ++chIndx){
      double combinedSkew= skewSS[chIndx] + reSkewSS[chIndx];
      // cout << " chIndx="<<chIndx <<" combinedSkew= "<<combinedSkew<<"  skewSS[chIndx]= "<< skewSS[chIndx]<<" reSkewSS[chIndx] = "<< reSkewSS[chIndx];
      if (slowestPinVal < combinedSkew)
        slowestPinVal= combinedSkew; // biggest delay is the slowest value.
    }
    chIndx=0;

    //  cout<<endl;
    // cout <<" slowestPinVal= "<<slowestPinVal<<endl;

    // for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr, ++chIndx){

      int chNum   = rItr.getInstrRelativeId();

      // subtract the current pin from the slowest pin. This will be the delay this pin needs to align with the slowest pin.
      double thisPinSkew= slowestPinVal - (skewSS[chIndx]+reSkewSS[chIndx]);

      double hwVal =thisPinSkew   / adjLSB;

      hwVal +=(adjLSB/2.0); //add half LSB to round it

      int CoarseDelayValue=hwVal/512;
      int FineDelayValue = hwVal - (CoarseDelayValue*512);

      reg.setResource(*rItr); 
      reg.write(STG::TG_DRVDAT_T0, CoarseDelayValue); 
      reg.write(PE::TGCAL_DAT1, FineDelayValue);
      reg.write(PE::TGCAL_DAT0, FineDelayValue);
    }
    //  cout<<endl;
    // GenericDlog::DLogPassMessage(slot, 0, TEST_ID_ERROR+9939, " After Writing All the skew to HW for this Spear", "");
  }

  //////////////////////////////////////////////////////////////////////////////////
  // Find out what do we need to program VIH to get the correct vih requested value (same for vil).
  // Force Driver output Low.   Use MV (no PMU) to Measure actual VIL (on a per pin basis)
  // Force Driver Output High.  Use MV (no PMU) to Measure actual VIH (on a per pin basis)
  //
  //////////////////////////////////////////////////////////////////////////////////

bool measDriveLevel(const utl_IPinML& iPins,  FloatM1D& vihLvl, FloatM1D& vilLvl,
                     FloatM1D  vihReqM1D, FloatM1D  vilReqM1D, FloatM1D  vttReqM1D){
  ///double dVihReq, double dVilReq, double dVttReq
 
  bool dLogPassed(true), anyFail(false);
  vihLvl.Resize(iPins.GetNumPins(), 0);
  vilLvl.Resize(iPins.GetNumPins(), 0);
  //FloatM1D vttLvl(iPins.GetNumPins(), dVttReq);

  // First, create the partition map.  Each partition is 16 wide.
  PinGroupFilter filtGrpByNode(iPins, GX1_N_CHANS_PER_FBNODE); //0,16,32,..
  PartitionIPinMLMap partitionPinGrpByNodeMap(filtGrpByNode.PartitionPinMLGroupMap());
 
  std::ostringstream logMsg;
  logMsg << "get VIH at "<<  vihReqM1D<< " and VIL at "<< vilReqM1D<< " and vttReqM1D at "<< vttReqM1D <<" at high Bias:";
  
  GenericDlog::DLogSubtitle(logMsg.str().c_str());
  
  PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  
	double EXPECTED_LevelVIH, LO_LevelVIH=0.0, HI_LevelVIH=0.5;
	double EXPECTED_LevelVIL, LO_LevelVIL=-0.1, HI_LevelVIL=0.1;
	bool enableStepLog=false;
  DiagSupportLib::GetTaskLimits("LevelVIHLimit",
                                EXPECTED_LevelVIH, LO_LevelVIH, HI_LevelVIH, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LevelVILLimit",
                                EXPECTED_LevelVIL, LO_LevelVIL, HI_LevelVIL, 0.0, 0.0, 0.0);
	DiagSupportLib::GetCharParameter("enableStepLog", enableStepLog);


  //  cout << "LO_LevelVIH = "<<LO_LevelVIH<< " HI_LevelVIH = "<<HI_LevelVIH
  //     << " LO_LevelVIL = "<<LO_LevelVIL<< " HI_LevelVIL = "<<HI_LevelVIL<< " enableStepLog = "<<enableStepLog<<endl;

	DIGITAL.SetVref(allTCalPins, vttReqM1D);
  DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);
  
  //DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_HIGH);
  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_OFF);
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);
  GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();
  
  // Force 0.0 current
  FloatM1D forceI(iPins.GetNumPins(), 0.0);
  FloatM1D rangeI(iPins.GetNumPins(), 20.0e-6);
  VI.ForceI(allTCalPins, forceI, rangeI);
  VI.Gate(allTCalPins, VI_GATE_ON);
  
  //  double lvlArr[]={dVihReq, dVilReq};
  string lvlArrString[]={" VIH ", " VIL "};
  int testId[]={100, 1000};
 
  double ROut(50.0); // 50 ohms nominal
  double Rc(2.0); // 2 ohms nominal
 
  FloatM1D pmu_meas(iPins.GetNumPins(),0.0);
  // double LVLFactor = 11.4e-3; //11.4mV
  // double LVLFactorVIH= 1.0e-3;
  //  double LVLFactorVIL= -1.0e-3;
  
  //This will run in parallel on all nodes (one slice per node will be measured in parallel).
  const	int nSlices( 16 );
  
  for (int lvlPoint=0; lvlPoint<2; lvlPoint++){ // measure VIH and then VIL

    double EXPECTED_Limit = (lvlPoint==0) ? EXPECTED_LevelVIH : EXPECTED_LevelVIL;
    double HI_Limit = (lvlPoint==0) ? HI_LevelVIH : HI_LevelVIL;
    double LO_Limit = (lvlPoint==0) ? LO_LevelVIH : LO_LevelVIL;
    for (int theSliceIdx = 0; theSliceIdx < nSlices; ++theSliceIdx) {

      PinGroupFilter filtGrpBySlice(iPins, nSlices, theSliceIdx);
      utl_IPinML     theSlicePerSlot(filtGrpBySlice.PinMLGroup());
      PinML theSlicePerSlotPinM = UTL_GetPinMLFromPgid(theSlicePerSlot.GetPgid());      
      if (theSlicePerSlot.GetNumPins()==0){
        continue;
      }

      FloatM1D vLvl(theSlicePerSlotPinM.GetNumPins(), 0); // This will contain the average ppmu measurements per node.
      FloatM1D AvgPmuMeasPerSliceReq(theSlicePerSlotPinM.GetNumPins(), 0); // This will contain the average ppmu measurements requested per node. 4.75/16=296.875mV
      FloatM1D AvgPmuMeasPerSlice(theSlicePerSlotPinM.GetNumPins(),  0); // This will contain the average ppmu measurements per node.
      FloatM1D v_adjM1D(theSlicePerSlotPinM.GetNumPins(),  0);

      int aSliceIdx=0;
      for (utl_IPinMLIter pinSlcIter (theSlicePerSlot.Begin()); !pinSlcIter.End(); ++pinSlcIter, ++aSliceIdx) {
        // Initialize the slice and its index
        int pin_index = theSliceIdx + (nSlices*aSliceIdx); 

         double lvlReqPerPin=(lvlPoint==0) ? vihReqM1D[SITE_1][pin_index] : vilReqM1D[SITE_1][pin_index];
        double vCalTarget = (lvlReqPerPin-vttReqM1D[SITE_1][pin_index])/16 + vttReqM1D[SITE_1][pin_index];
        
        double vCalTarget_I = (lvlReqPerPin-vttReqM1D[SITE_1][pin_index]) /(ROut+Rc+(ROut/15)+(Rc/15)); // in amps
        double v_adj = (vCalTarget_I/15)*Rc;

        vLvl[SITE_1][aSliceIdx]= lvlReqPerPin;
        AvgPmuMeasPerSliceReq[SITE_1][aSliceIdx]=vCalTarget;
        AvgPmuMeasPerSlice[SITE_1][aSliceIdx]= vCalTarget -  v_adj;
        v_adjM1D[SITE_1][aSliceIdx]=  v_adj;
      
        if (enableStepLog)
          cout <<lvlArrString[ lvlPoint]<<" lvlReqPerPin = " <<lvlReqPerPin<<" vCalTarget = " <<vCalTarget<<"  vCalTarget_I= " <<vCalTarget_I
               <<" v_adj = " << v_adj<<endl;
      }
      
      // Measure 3 times. Each time change the level by the error measured so that we measure the given voltage
      for (int trial=0; trial<3; trial++){ 
        FloatM1D vErr =   AvgPmuMeasPerSliceReq - ( AvgPmuMeasPerSlice + v_adjM1D );
        
        vLvl += (vErr*16);  
        if (enableStepLog)
          cout<<"  vLvl ="<<vLvl << " vErr= "<<vErr<<" v_adjM1D  ="<< v_adjM1D<<"  AvgPmuMeasPerSliceReq ="<<AvgPmuMeasPerSliceReq
              <<"  AvgPmuMeasPerSlice ="<< AvgPmuMeasPerSlice<<endl;

        if (lvlPoint==0){
          DIGITAL.SetVih(theSlicePerSlotPinM, vLvl); 
          DIGITAL.SetDriveMode(theSlicePerSlotPinM, DIGITAL_DRV_MODE_HIGH);
        }
        else{
          DIGITAL.SetVil(theSlicePerSlotPinM, vLvl); 
          DIGITAL.SetDriveMode(theSlicePerSlotPinM, DIGITAL_DRV_MODE_LOW);
        }
        
        dcv_util->selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT,
                                      PpmuToAdc, DRV_ML_DGS); 
        
        // Cofirm the ADC & level are not busy (1200uS)
        int status = dcv_util->checkLevAdcBusy(iPins);
        if (status == false){
          DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0,
                                            "ADC is busy, measurements are not trustable.", "");
        }
        LTXC::Cosmos::MicroSecDelay::wait(500);
        
        FloatS timeout(0.1);
        VI.SetTimeout(timeout);
        static const int	SAMPLE_COUNT 			= 100;
        VI.SetMeasureSamples(allTCalPins, SAMPLE_COUNT);
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        
        VI.StartMeasure(allTCalPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        
        VI.ReadMeasureAverage(allTCalPins, pmu_meas, AvgPmuMeasPerSliceReq);
     
        aSliceIdx=0;
        for (utl_IPinMLIter pinSlcIter (theSlicePerSlot.Begin()); !pinSlcIter.End(); ++pinSlcIter, ++aSliceIdx) {
          int slotSlice = (*pinSlcIter).GetBoardSlot();
          int chanSlice = (*pinSlcIter).GetBoardChannel();
          int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinSlcIter);
          // And fetch that partition:
          utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
          double sumMeasVal=0.0;
          int pin_index = (aSliceIdx*nSlices);
          int numOfMeas=0;
          for (utl_IPinMLIter pinIter(thatPartIPinML.Begin()); !pinIter.End(); ++pinIter, ++pin_index){
            int			slot = pinIter->GetBoardSlot();
            int			chan = pinIter->GetBoardChannel();
            double measVal=pmu_meas[SITE_1][pin_index];

            if (chan!=chanSlice){ // don't want the meas from the drive pin that we are measuring.
              sumMeasVal +=measVal;
              ++numOfMeas;
            }

            if (enableStepLog){
              string dlogMsg= "Intermidiate Meas ";
              dlogMsg +=lvlArrString[lvlPoint];
              dLogPassed = GenericDlog::DLog(testId[lvlPoint]-5, slot, chan, 
                                             measVal,
                                             EXPECTED_Limit ,LO_Limit, HI_Limit, 
                                             DCV::DLOG_SCALE_AUTO,
                                             DCV::DLOG_UNIT_VOLT, dlogMsg.c_str());
            }
            
            if (!dLogPassed)
              anyFail=true;
          }
          AvgPmuMeasPerSlice[SITE_1][aSliceIdx]=(sumMeasVal/numOfMeas);
          if (enableStepLog)
            cout << "AvgPmuMeasPerSlice slotSlice = "<<slotSlice<< " chanSlice = "<<chanSlice
                 << " aSliceIdx = "<<aSliceIdx << " pin_index = "<< pin_index<< " sumMeasVal = "<< sumMeasVal
                 << " AvgPmuMeasPerSlice[aSliceIdx] = " << AvgPmuMeasPerSlice[aSliceIdx]<<endl;
          
        }
      }//for (int try=0; try<3

      aSliceIdx=0;
      for (utl_IPinMLIter pinSlcIter (theSlicePerSlot.Begin()); !pinSlcIter.End(); ++pinSlcIter, ++aSliceIdx) {
        int slotSlice = (*pinSlcIter).GetBoardSlot();
        int chanSlice = (*pinSlcIter).GetBoardChannel();
        double measVal=0;
        int chIndx = theSliceIdx + (nSlices*aSliceIdx);
        if (lvlPoint==0){
         measVal=  vihLvl[SITE_1][chIndx]=vLvl[SITE_1][aSliceIdx];
         if (enableStepLog)
           cout << "Vih slotSlice = "<<slotSlice<< " chanSlice = "<<chanSlice<< " aSliceIdx = "<< aSliceIdx
                << " chIndx = "<< chIndx << " vihLvl[SITE_1][chIndx] = "<< vihLvl[SITE_1][chIndx]<<endl;
         
        }
        else{
         measVal= vilLvl[SITE_1][chIndx]=vLvl[SITE_1][aSliceIdx];
         if (enableStepLog)
           cout << "Vil slotSlice = "<<slotSlice<< " chanSlice = "<<chanSlice<< " aSliceIdx = "<< aSliceIdx
                << " chIndx = "<< chIndx << " vihLvl[SITE_1][chIndx] = "<< vihLvl[SITE_1][chIndx] <<endl;
        }

        dLogPassed = GenericDlog::DLog(testId[lvlPoint], slotSlice, chanSlice, 
                                       measVal,
                                       EXPECTED_Limit ,LO_Limit, HI_Limit, 
                                       DCV::DLOG_SCALE_AUTO,
                                       DCV::DLOG_UNIT_VOLT, lvlArrString[lvlPoint].c_str());
        if (!dLogPassed)
          anyFail=true;
      }

      DIGITAL.SetDriveMode(theSlicePerSlotPinM, DIGITAL_DRV_MODE_OFF);

    }//for (theSliceIdx = 0;
  }//for (int lvlPoint=0;
  
  // Deselect ADC measure target
  dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, NO_CONNECTION,
                                DriverToAdc, NO_CONNECTION);  
  return anyFail;
}

  void _myitoa(char *buf, unsigned int val) { // Need fastest possible conversion
    unsigned int i(val), cnt;
    for (cnt = 1;i / 10;cnt++,i /= 10);
    buf[cnt--] = '\0';
    for (;val / 10;cnt--,val /= 10) {
      buf[cnt] = (val % 10) + '0';
    }
    buf[cnt] = val + '0';
  }
  
  double _vilShift=0.0;
  double _vihShift=0.0;
  double _vttShift=0.0;

	bool DRV_ALIGN_PASSES[GX1_MAX_N_BRDS][GX1_N_CHANS_PER_BRD];
		// Each channel gets its own pass/fail flag.

  // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
  void setupPowerMode(const utl_IPinML& iPins, const PinML& PinML, double vihReq, double vilReq, double vttReq, PWR_MODE pwrMode){
    GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
    
    int mode= (pwrMode == SS) ? 2: 1;
    gx1SuppRef.updateCal(iPins, mode);
    DIGITAL.SetInstrumentMode(PinML, "GX1:PWRMODE:HIVOLTAGE");
    DIGITAL.SetInstrumentMode(PinML, "GX1:PWRMODE:HISPEED");
    if (pwrMode == SS){
      using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
      DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:FASTEDGE");
      gx1SuppRef.setSuperSpeedMode(iPins);
    }
    else if (pwrMode == HV)
      DIGITAL.SetInstrumentMode(PinML, "GX1:PWRMODE:HIVOLTAGE");


    DIGITAL.SetVih(PinML, vihReq); 
    DIGITAL.SetVil(PinML, vilReq); 
    DIGITAL.SetVref(PinML, vttReq);
  }

}	// END of namespace for private variables and support functions


void GX1_TCal_DriveAlignment::setupChars(int ddsOffset)
{
  int linStep=1, addToSrtStpLinearSrch=0;
  bool enableStepLog=false, enableSpreadLog=false;
  double  maskNoisePct=0.0;
  DiagSupportLib::GetCharParameter("linearStepSize", linStep);
  DiagSupportLib::GetCharParameter("enableStepLog", enableStepLog);
  DiagSupportLib::GetCharParameter("addToStartStopLinearSearch", addToSrtStpLinearSrch);
  DiagSupportLib::GetCharParameter("enableSpreadLog", enableSpreadLog);
  DiagSupportLib::GetCharParameter("maskNoisePct", maskNoisePct);
  GX1_TCal_SetupChars( linStep,addToSrtStpLinearSrch,enableStepLog, enableSpreadLog, ddsOffset);
	GX1_TCalSupport_SetupChars( enableStepLog, maskNoisePct);
}



//get the Vtt shift value and adjust the new VIH, VIL,and VTT value
void GX1_TCal_DriveAlignment::CalibrateFingerBoard(const utl_IPinML& iPins,
                                                   FloatM1D  &vihReqM1D, FloatM1D  &vilReqM1D, FloatM1D  &vttReqM1D)
{
  bool enableStepLog=false;
	int numOfPinsToGrpForParallel(GX1_N_CHANS_PER_BRD);
	DiagSupportLib::GetCharParameter("numOfPinsToGrpForParallel", numOfPinsToGrpForParallel);
  DiagSupportLib::GetCharParameter("enableStepLog", enableStepLog);

  std::ostringstream logMsg;
  logMsg << " Calibrate the FingerBoard DAC to Vtt at 1.5V: ";
  GenericDlog::DLogSubtitle(logMsg.str().c_str());

	FloatS2D FBC_AUTO_CAL_VALS;
  const Core::Resource rsrc1(iPins.GetFilteredTesterBusResource());
  SlotRsrcIter slotItr(rsrc1);
  HWContext::ResourcePusher pushit(HWC,*slotItr );
  int slot   = slotItr.getSlotId();

  if (!LTXC::Core::TesterBusIf().isSimMode()){
    GX1_TcalFB::instance(slot)->setTermCount(HWC, 4095); //init to the right slot, stops the counter and set the term count
  }

  bool  Error = GX1_TCal_FB_Compare_Levels_Search(iPins, FBC_AUTO_CAL_VALS, numOfPinsToGrpForParallel, m_isVrfMode, enableStepLog);

  if (!LTXC::Core::TesterBusIf().isSimMode()) {
    GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.
     GX1_TcalFB::instance(slot)->setTermCount(HWC, TERM_COUNT);//init to the right slot, stops the counter and set the term count
 }

  int slotIdx(0);
  int pin_indx=0;
    
    //  iterate over all 12 nodes (16 wide) in this slot.
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter){
      int chan = (*pinIter).GetBoardChannel();
      int iNode = (chan/16) + (12*slotIdx);// there are 12 nodes per slot and max of 40 slots 
      // Get the index of the parition from the partition map
      // by calling the helper routine in GX1_TCal_Support.cpp:
      ///  int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
      // And fetch that partition:for (
      vihReqM1D[SITE_1][pin_indx]+= FBC_AUTO_CAL_VALS[HS_3_0V][iNode]; 
      vilReqM1D[SITE_1][pin_indx]+= FBC_AUTO_CAL_VALS[HS_3_0V][iNode]; 
      vttReqM1D[SITE_1][pin_indx]+= FBC_AUTO_CAL_VALS[HS_3_0V][iNode]; 

      // cout <<" Chan  = " <<chan<<" iNode = " <<iNode<<"  vttReqM1D[chan]= " <<vttReqM1D[chan]<<endl;

      pin_indx++;
    }
    PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    //PinML iPinsML = UTL_GetPinMLFromPgid(iPins.GetPgid());       
    DIGITAL.SetVref(allTCalPins, vttReqM1D);	 
}

// Find a DDS offset where the DDS is less noisy. We determine that by looking at the spread between earliest and latest on the worst Channel 144.
// if Channel 144 is not selected just use the first selected pin.
void GX1_TCal_DriveAlignment::FindDDsOffset(const utl_IPinML& iPins, int & bestDDsOffset, int ChanToTest)
{
  // UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  // drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false); // to be able to call the driver with higher levels in HS mode.
  
  std::ostringstream logMsg;
  logMsg << " Find a DDS Phase region with least noise: ";
  
  GenericDlog::DLogSubtitle(logMsg.str().c_str());
  
  int linStep=1, addToSrtStpLinearSrch=0;
  bool enableStepLog=false, enableSpreadLog=false;
  double  maskNoisePct=0.0;
  DiagSupportLib::GetCharParameter("linearStepSize", linStep);
  DiagSupportLib::GetCharParameter("enableStepLog", enableStepLog);
  DiagSupportLib::GetCharParameter("addToStartStopLinearSearch", addToSrtStpLinearSrch);
  DiagSupportLib::GetCharParameter("enableSpreadLog", enableSpreadLog);
  DiagSupportLib::GetCharParameter("maskNoisePct", maskNoisePct);
  GX1_TCalSupport_SetupChars( enableStepLog, maskNoisePct);
  const Core::Resource rsrc1(iPins.GetFilteredTesterBusResource());
  SlotRsrcIter slotItr(rsrc1);
  HWContext::ResourcePusher pushit(HWC,rsrc1 );
  int slot   = slotItr.getSlotId();
  
  if (!LTXC::Core::TesterBusIf().isSimMode()){
    //  GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.
    GX1_TcalFB::instance(slot)->setTermCount(HWC, TERM_COUNT); //init to the right slot, stops the counter and set the term count
  }
  
	// Load the pattern file and get it parsed.
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(HWC, rsrc); //TODO: Do we need this?
  allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  
  FloatS2D FBC_AUTO_CAL_VALS;
  FBC_AUTO_CAL_VALS.Resize(nTypesFBC_CalValTypes, (12*40), 0);
  // GX1_TCal_setComparatorLevel(iPins, 1.5);
  //GX1_TCal_setComparatorLevel(iPins, 0.14844); //296.88/2
  
  // Load only the default cal values for Drive Alignment.	
  // with the default power mode and levels.
  // Essentially, we have zeroed out the DRV cal values in the registers
  // so that we can now determine their [new] values via the calibration herein.
	// Set the pin drivers so that the I/O is under pattern control.
  //	DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_PATTERN);	
  

  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);	
  
  DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_PATTERN);	
  //  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_OFF);	
  // Set pin driver mode for normal mode
  using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers  
  DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    
  int firstChan=0;
  int ChanTocheck=0; 
  bool firstTime(true);
  //find out if ChanToTest is selected from SMC+. if not, use the first channel to check for noise.
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter){
    int chan = (*pinIter).GetBoardChannel();  
    if (firstTime){
      firstChan = chan;
      firstTime=false;
    }
    if (chan==ChanToTest){
      ChanTocheck=ChanToTest;
      break;
    }
  }
  if (ChanTocheck!=ChanToTest)
    ChanTocheck= firstChan;
  // Get the raw measurement skew test limits from the .xml file limitName).
  DiagSupportLib::GetTaskLimits("DH normal raw skew",
                                EXPECTED_skew, LO_skew, HI_skew, 0.0, 0.0, 0.0);

  std::ostringstream dLogOMsg; 
  m_isVrfMode=true; //force Drive search to collect the earliest and latest

  map<int, double>  spreadData; // int= . Value of latest-earliest
  int stepSize = (512*4);
  int idx=0;
  
  // Get the spread delta for the different ddsOffset
  for (int ddsOffset=0; ddsOffset<N_DDSCLK_FINE_STEPS; ddsOffset+=stepSize, idx++){
       
    GX1DiagPatternLoader::instance()->stop(HWC); //TODO: Do we need this?
    std::string tempFilePath = DCV::GetPatternFilePath("gx1","GX1_TCal_DriveAlignment_Patterns.xml");
    GX1DiagPatternLoader::instance()->load(tempFilePath.c_str(), HWC);
    MicroSecDelay::wait(100);

    PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
    UTL_DIGITALDIAG::instance()->SetMoonPeriod(pins_Ml, 1.0e-6); // set moon period to 1 uSec and issue an Msync.
    
    dLogOMsg.str("");  // Reset the output stream to the data log.
		dLogOMsg << "\t Find DDS Phase with least noise : "  << " DDSOffset = "<<ddsOffset<< " in nS = "<< ddsOffset *(4.8831105*2.5) <<" pSec"<< std::endl;
    GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); 
    
    GX1_TCal_SetupChars( linStep,addToSrtStpLinearSrch,enableStepLog, enableSpreadLog, ddsOffset);
    	  
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter){
      int chan = (*pinIter).GetBoardChannel();
      if (chan==ChanTocheck){
        // PinML thisPinML = UTL_GetPinMLFromPgid((*pinIter).GetPgid());
        //just toggle the power mode so that the driver really set the right mode
        
        //  DIGITAL.SetDriveMode(thisPinML, DIGITAL_DRV_MODE_PATTERN);	
        PinGroupFilter filtGrpBySlice(iPins, GX1_N_CHANS_PER_BRD /*192*/, chan );
        utl_IPinML     theSlicePerSlot(filtGrpBySlice.PinMLGroup());
        GX1_TCal_PhaseAdjust(iPins, HWC,FBC_AUTO_CAL_VALS, HS_3_0V);
        
        thePattern = "DL_H";

        GX1_TCal_DriveSearch(theSlicePerSlot, HWC, thePattern, 0,
                             /* edgePolarity */   false, 0, offsetResults);

        GenericDlog::DLog( 20, slot, chan, offsetResults[0],
                          EXPECTED_skew, LO_skew, HI_skew, 
                          DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                          " Raw DH normal HS. Finding DDS noise." );
        
        int slotAndChan = (slot <<16) + chan;
        double transValEarliest = DepaDataMapPerModePerPin[slotAndChan].driveEarliest ; // earliest transition Value
        double transValLatest = DepaDataMapPerModePerPin[slotAndChan].driveLatest ; // latest transition Value        
        spreadData[idx]=transValLatest - transValEarliest;
        break;
      }// if (chan==164)
    }
    GX1DiagPatternLoader::instance()->stop(HWC);
    GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
  }
  // find the smallest mean out of 3 consecutive measurements
  int totalNumOfSteps = idx+1;
  double minMean=99999999.99, maxMean=-99999999.99;
  for (int i=0; i<totalNumOfSteps; i++ ){
    
    int left= i;
    int center=(i+1) % totalNumOfSteps;
    int right= (i+2)%totalNumOfSteps;
    double mean = ( spreadData[left]+spreadData[center]+spreadData[right])/3;
    dLogOMsg.str("");  // Reset the output stream to the data log.
		dLogOMsg << "\t Find DDS with less noise region : "  <<"index = "<<i<<" left= "<<left<<" center= "<<center<<" right= "<<right<< " mean ="<<mean<< std::endl;
    GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str()); 
    
    if (mean < minMean){
      minMean=mean;
      bestDDsOffset = center * stepSize;
    }
    
    if (mean > maxMean){
      maxMean=mean;
    }

  }
  dLogOMsg.str("");  // Reset the output stream to the data log.
  dLogOMsg << " Min Mean Spread measurement:  maxMean ="<<maxMean<< " bestDDsOffset ="<<bestDDsOffset << std::endl;
  // GenericDlog::DLogTestMessage(0, dLogOMsg.str().c_str());
 
	double expMeanSpreadLimit = 0, minMeanSpreadLimit=0, maxMeanSpreadLimit=100.0e-12; // limits for the mean spread.
  DiagSupportLib::GetTaskLimits("meanSpread",
                                expMeanSpreadLimit, minMeanSpreadLimit, maxMeanSpreadLimit, 0.0, 0.0, 0.0);

  GenericDlog::DLog(50 , slot, 0, minMean,
                                expMeanSpreadLimit, TR_NO_FLOAT, maxMeanSpreadLimit, 
                                 DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                 dLogOMsg.str().c_str());
  
  if (!LTXC::Core::TesterBusIf().isSimMode()) 
    GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.

}

void GX1_TCal_DriveAlignment::CalibrateSkewInSuperSpeed(const utl_IPinML& iPins, FloatS1D& skewSS)
{

  skewSS.Resize(iPins.GetNumPins(), 0.0);

  std::ostringstream logMsg;
  logMsg<< " CalibrateSkewInSuperSpeed: ";
  GenericDlog::DLogSubtitle(logMsg.str().c_str());


  const Core::Resource rsrc1(iPins.GetFilteredTesterBusResource());
  SlotRsrcIter slotItr(rsrc1);
  HWContext::ResourcePusher pushit(HWC,rsrc1 );
  int slot   = slotItr.getSlotId();
    
	// Load the pattern file and get it parsed.
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(HWC, rsrc); //TODO: Do we need this?
  allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 
  
  // FloatS2D FBC_AUTO_CAL_VALS;
  // FBC_AUTO_CAL_VALS.Resize(nTypesFBC_CalValTypes, (12*40), 0);
  // GX1_TCal_setComparatorLevel(iPins, 0.14844); //296.88/2
   
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);	
  
  DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_PATTERN);
  //DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_LOW);
  // Set pin driver mode for normal mode
  using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers  
  DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    
      
  // Get the raw measurement skew test limits from the .xml file limitName).
  DiagSupportLib::GetTaskLimits("DH normal raw skew",
                                EXPECTED_skew, LO_skew, HI_skew, 0.0, 0.0, 0.0);

  std::ostringstream dLogOMsg; 

  map<int, double>  spreadData; // int= . Value of latest-earliest
  int stepSize = 1024;
  int idx=0;
         
  DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_LOW );//turnoff the pins. Keep the level away from the Comparator	
  
  // constant number of slices 192. Since we will do this in parallel.
  //It is available to change to 0..16 (will be 12 at a time), 0..32(will be 6 at a time),..
  //  const	int nSlices( numOfPinsToGrpForParallel );
  const	int nSlices( 192 );
  // First, create the partition map.  Each partition is 16 wide.
  PinGroupFilter filtGrpByNode(iPins, GX1_N_CHANS_PER_FBNODE); //0,16,32,..
  PartitionIPinMLMap partitionPinGrpByNodeMap(filtGrpByNode.PartitionPinMLGroupMap());
  int idxx_(0); // keep track of only active pins
  for (int theSliceIdx = 0; theSliceIdx < nSlices; ++theSliceIdx) {
    
    // Initialize the slice and its index
    PinGroupFilter filtGrpBySlice(iPins, nSlices, theSliceIdx);
    utl_IPinML     theSlicePerSlot(filtGrpBySlice.PinMLGroup());
    PinML theSlicePerSlotPinM = UTL_GetPinMLFromPgid(theSlicePerSlot.GetPgid());    
    //  DIGITAL.SetDriveMode(theSlicePerSlotPinM, DIGITAL_DRV_MODE_PATTERN);	

    int widthOf1Slice = theSlicePerSlot.GetNumPins();
    if (widthOf1Slice==0)
      continue; // skip if no pins selected
    thePattern = "DL_H";

    int overrideTheSliceIdx = theSliceIdx%GX1_N_CHANS_PER_FBNODE;    

    //Trun on this pin group 
    // Get the index of the parition from the partition map
    // by calling the helper routine in GX1_TCal_Support.cpp:
    if ((theSliceIdx%16)==0){ //Only need to turn on the pins for the first time per node
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        DIGITAL.SetDriveMode(thatPartIPinM, DIGITAL_DRV_MODE_PATTERN);	
      }
    }

    GX1_TCal_DriveSearch(theSlicePerSlot, HWC, thePattern, overrideTheSliceIdx,
                         /* edgePolarity */   false, 0, offsetResults);

    // turnOff this grp of pins by setting the drive to off low
    // Get the index of the parition from the partition map
    // by calling the helper routine in GX1_TCal_Support.cpp:
    if ((theSliceIdx%16)==15){ //Turn Off the VIH for the last pin tested in the node
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        DIGITAL.SetDriveMode(thatPartIPinM,DIGITAL_DRV_MODE_LOW );//turnoff the pins. Keep the level away from the Comparator	
      }
    }
    int aSliceIdx=0;
    for (utl_IPinMLIter pinSlcIter (theSlicePerSlot.Begin()); !pinSlcIter.End(); ++pinSlcIter, ++aSliceIdx) {
      int slotSlice = (*pinSlcIter).GetBoardSlot();
      int chanSlice = (*pinSlcIter).GetBoardChannel();
      // int chIndx = theSliceIdx + (nSlices*aSliceIdx);
      skewSS[idxx_]=offsetResults[aSliceIdx];
      GenericDlog::DLog( 200, slotSlice, chanSlice, offsetResults[aSliceIdx],
                         EXPECTED_skew, LO_skew, HI_skew, 
                         DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                         " Raw DH SuperSpeed." );
    }
    idxx_++;
    // DIGITAL.SetDriveMode(theSlicePerSlotPinM, DIGITAL_DRV_MODE_OFF);
  }
  // GX1DiagPatternLoader::instance()->stop(HWC);
  // GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
  
  // GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.
  
}
void GX1_TCal_DriveAlignment::ReCalibrateSkewInSuperSpeed(const utl_IPinML& iPins, FloatS1D& reSkewSS)
{
  reSkewSS.Resize(iPins.GetNumPins(), 0.0);

  std::ostringstream logMsg;
  logMsg<< " ReCalibrateSkewInSuperSpeed: ";
  GenericDlog::DLogSubtitle(logMsg.str().c_str());


  const Core::Resource rsrc1(iPins.GetFilteredTesterBusResource());
  SlotRsrcIter slotItr(rsrc1);
  HWContext::ResourcePusher pushit(HWC,rsrc1 );
  int slot   = slotItr.getSlotId();
    
	// Load the pattern file and get it parsed.
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(HWC, rsrc); //TODO: Do we need this?
  allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 
    
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);	
  
  DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_PATTERN);
  //DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_LOW);
  // Set pin driver mode for normal mode
  using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers  
  DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    
      
  // Get the raw measurement skew test limits from the .xml file limitName).
  DiagSupportLib::GetTaskLimits("DH normal raw skew",
                                EXPECTED_skew, LO_skew, HI_skew, 0.0, 0.0, 0.0);

  std::ostringstream dLogOMsg; 

  map<int, double>  spreadData; // int= . Value of latest-earliest
  int stepSize = 1024;
  int idx=0;
           
  DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_LOW );//turnoff the pins. Keep the level away from the Comparator	
  
  // constant number of slices 192. Since we will do this in parallel.
  //It is available to change to 0..16 (will be 12 at a time), 0..32(will be 6 at a time),..
  //  const	int nSlices( numOfPinsToGrpForParallel );
  const	int nSlices( 192 );
  // First, create the partition map.  Each partition is 16 wide.
  PinGroupFilter filtGrpByNode(iPins, GX1_N_CHANS_PER_FBNODE); //0,16,32,..
  PartitionIPinMLMap partitionPinGrpByNodeMap(filtGrpByNode.PartitionPinMLGroupMap());
  
  int idxx_(0); // keep track of only active pins
  for (int theSliceIdx = 0; theSliceIdx < nSlices; ++theSliceIdx) {
    
    // Initialize the slice and its index
    PinGroupFilter filtGrpBySlice(iPins, nSlices, theSliceIdx);
    utl_IPinML     theSlicePerSlot(filtGrpBySlice.PinMLGroup());
    PinML theSlicePerSlotPinM = UTL_GetPinMLFromPgid(theSlicePerSlot.GetPgid());    
    //  DIGITAL.SetDriveMode(theSlicePerSlotPinM, DIGITAL_DRV_MODE_PATTERN);	

    int widthOf1Slice = theSlicePerSlot.GetNumPins();
    if (widthOf1Slice==0)
      continue; // skip if no pins selected
  
    thePattern = "DL_H";

    int overrideTheSliceIdx = theSliceIdx%GX1_N_CHANS_PER_FBNODE;    

    //Trun on this pin group 
    // Get the index of the parition from the partition map
    // by calling the helper routine in GX1_TCal_Support.cpp:
    if ((theSliceIdx%16)==0){ //Only need to turn on the pins for the first time per node
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        DIGITAL.SetDriveMode(thatPartIPinM, DIGITAL_DRV_MODE_PATTERN);	
      }
    }

    GX1_TCal_DriveSearch(theSlicePerSlot, HWC, thePattern, overrideTheSliceIdx,
                         /* edgePolarity */   false, 0, offsetResults);

    // turnOff this grp of pins by setting the drive to off low
    // Get the index of the parition from the partition map
    // by calling the helper routine in GX1_TCal_Support.cpp:
    if ((theSliceIdx%16)==15){ //Turn Off the VIH for the last pin tested in the node
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        DIGITAL.SetDriveMode(thatPartIPinM,DIGITAL_DRV_MODE_LOW );//turnoff the pins. Keep the level away from the Comparator	
      }
    }

    int aSliceIdx=0;
    for (utl_IPinMLIter pinSlcIter (theSlicePerSlot.Begin()); !pinSlcIter.End(); ++pinSlcIter, ++aSliceIdx) {
      int slotSlice = (*pinSlcIter).GetBoardSlot();
      int chanSlice = (*pinSlcIter).GetBoardChannel();
      //int chIndx = theSliceIdx + (nSlices*aSliceIdx);
      reSkewSS[idxx_]=offsetResults[aSliceIdx];
       bool	dLogPassed = GenericDlog::DLog( 300, slotSlice, chanSlice, offsetResults[aSliceIdx],
                         EXPECTED_skew, LO_skew, HI_skew, 
                         DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                         " ReMeas Raw DH SuperSpeed." );

       DRV_ALIGN_PASSES[slot][chanSlice] &= dLogPassed; // Note the pass/fail status for future reference

    }
    idxx_++;
  }
  
}
void storeby8VrfData(const utl_IPinML& iPins, int slot, FloatS1D& skewGrpRise, FloatS1D& skewGrpFall, 
		     FloatS1D& skewGrpRiseHV, FloatS1D& skewGrpFallHV,FloatS1D& skewGrpRiseSS, FloatS1D& skewGrpFallSS  )
{
  std::ostringstream logMsg;
  logMsg<< " Storing the By8 Vrf Data: ";
  GenericDlog::DLogSubtitle(logMsg.str().c_str());

  // Get the cal data ready for the current slot
  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
  GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
  
  int chIndx(0);
  // This will be the pin to pin skew.
  double fastestCh(9999); // smallest number
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++chIndx) {
    int chNum= (*pinIter).GetBoardChannel();
    calData.timing.by8PinGrpSkewVrf.drvVrf.accessElement()[chNum].setD(skewGrpRise[chIndx & 0xfff8],   0); // Rise
    calData.timing.by8PinGrpSkewVrf.drvVrf.accessElement()[chNum].setD(skewGrpFall[chIndx & 0xfff8],   1); // Fall
    calData.timing.by8PinGrpSkewVrf.drvVrf.accessElement()[chNum].setD(skewGrpRiseHV[chIndx & 0xfff8], 2); // HV Rise
    calData.timing.by8PinGrpSkewVrf.drvVrf.accessElement()[chNum].setD(skewGrpFallHV[chIndx & 0xfff8], 3); // HV Fall
    calData.timing.by8PinGrpSkewVrfSS.drvVrf.accessElement()[chNum].setD(skewGrpRiseSS[chIndx & 0xfff8], 0); // HV Rise
    calData.timing.by8PinGrpSkewVrfSS.drvVrf.accessElement()[chNum].setD(skewGrpFallSS[chIndx & 0xfff8], 1); // HV Fall
  }
}


void GX1_TCal_DriveAlignment::ProcessData(const utl_IPinML& iPins, int slot,  FloatS1D& skewSS,
                                          FloatS1D& reSkewSS, FloatS1D& skewGrpRise, FloatS1D& skewGrpFall,
					  FloatS1D& skewGrpRiseHV, FloatS1D& skewGrpFallHV,
					  FloatS1D& skewGrpRiseSS, FloatS1D& skewGrpFallSS)
{
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
  std::ostringstream logMsg;
  logMsg<< " Calculating the Values and updating the Gain and Offset: ";
  GenericDlog::DLogSubtitle(logMsg.str().c_str());


	enum DRV_MODE { DH=0, DL, DH2,DL2, DL_VTT,VTT_DL,DH_VTT,VTT_DH, nDrvModes }; // Normal, Clock Mode, Terminated, Tristated
  bool    skipDriveMode[]={ false, false, false, false,   false,   false ,   true  ,   true  }; // hi-speed lo swing
  //  bool    skipDriveMode[]={ false, false, true,   true,  true ,   true ,   true  ,    true }; // hi-speed lo swing
	string DRV_MODE_Str []= { "DH",  "DL",  "DH2", "DL2", "DL_VTT", "VTT_DL", "DH_VTT", "VTT_DH"}; // superSpeed Hi swing

   bool skipPwrMode[]={ false, false, false}; // Super-Speed, Hi-Speed, Hi-Voltage
  string PWR_MODE_Str[]={"Fast-Edge","High-Speed","High-Voltage"};

	enum POINT { hiV=0, loV, nPoints};	// this is the swing
  string POINT_Str[]={ "hiV", "loV"};

	enum POLARITY {RISE = 0, FALL, nPolarities};		// The polarities of the edge: rising and falling

  // Get the cal data ready for the current slot
  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
  GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
  
  FloatS1D IncidentSS(iPins.GetNumPins(), 0.0);
  // loop on every pin and get the SSIncident edge from the cal file
  int chIndx(0);
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++chIndx) {
    int chNum= (*pinIter).GetBoardChannel();
    //calData.timing.incidentRawSkew.ss.accessElement()[chNum].setD(measVal,      0); 
    char buf[8];
    _myitoa(buf,chNum);
    Cosmos::Token chanToken(buf);
    Cosmos::ArrayOfDouble valSSFromFile = calData.timing.incidentRawSkew.ss.getElement()[chanToken].getDArray();
    IncidentSS [chIndx] = valSSFromFile[0];
  }

  FloatS1D chSkewRise(iPins.GetNumPins(), 0.0);
  FloatS1D chSkewFall(iPins.GetNumPins(), 0.0);
  FloatS1D chSkewRiseHV(iPins.GetNumPins(), 0.0);
  FloatS1D chSkewFallHV(iPins.GetNumPins(), 0.0);
  FloatS1D chSkewRiseSS(iPins.GetNumPins(), 0.0);
  FloatS1D chSkewFallSS(iPins.GetNumPins(), 0.0);
  chIndx=0;
  // This will be the pin to pin skew.
  double fastestCh(9999); // smallest number
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++chIndx) {
    int chNum= (*pinIter).GetBoardChannel();
    int slot= (*pinIter).GetBoardSlot();
    if (gx1SuppRef.isLessThanRevD(slot)){
    chSkewRise[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpRise[chIndx & 0xfff8] + (fudgeFactorPerPin[chNum] * 1.0e-12) + (fudgeFactorDH_HS_avg[chNum]* 1.0e-12); 
    chSkewFall[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpFall[chIndx & 0xfff8] + (fudgeFactorPerPin[chNum] * 1.0e-12) + (fudgeFactorDL_HS_avg[chNum] * 1.0e-12);
    chSkewRiseHV[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpRiseHV[chIndx & 0xfff8] + (fudgeFactorPerPin[chNum] * 1.0e-12) + (fudgeFactorDH_HV_avg[chNum]* 1.0e-12);
    chSkewFallHV[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpFallHV[chIndx & 0xfff8] + (fudgeFactorPerPin[chNum] * 1.0e-12) + (fudgeFactorDL_HV_avg[chNum] * 1.0e-12); 
    chSkewRiseSS[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpRiseSS[chIndx & 0xfff8] + (fudgeFactorPerPin[chNum] * 1.0e-12) + (fudgeFactorDH_HS_avg[chNum]* 1.0e-12);
    chSkewFallSS[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpFallSS[chIndx & 0xfff8] + (fudgeFactorPerPin[chNum] * 1.0e-12) + (fudgeFactorDL_HS_avg[chNum] * 1.0e-12); 
    }
    else{
      chSkewRise[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpRise[chIndx & 0xfff8] + (fudgeFactorPerPinRevD[chNum] * 1.0e-12) + (fudgeFactorDH_HS_avgRevD[chNum]* 1.0e-12); 
      chSkewFall[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpFall[chIndx & 0xfff8] + (fudgeFactorPerPinRevD[chNum] * 1.0e-12) + (fudgeFactorDL_HS_avgRevD[chNum] * 1.0e-12);
      chSkewRiseHV[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpRiseHV[chIndx & 0xfff8] + (fudgeFactorPerPinRevD[chNum] * 1.0e-12) + (fudgeFactorDH_HV_avgRevD[chNum]* 1.0e-12);
      chSkewFallHV[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpFallHV[chIndx & 0xfff8] + (fudgeFactorPerPinRevD[chNum] * 1.0e-12) + (fudgeFactorDL_HV_avgRevD[chNum] * 1.0e-12); 
      chSkewRiseSS[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpRiseSS[chIndx & 0xfff8] + (fudgeFactorPerPinRevD[chNum] * 1.0e-12) + (fudgeFactorDH_HS_avgRevD[chNum]* 1.0e-12);
      chSkewFallSS[chIndx] =  skewSS[chIndx] + reSkewSS[chIndx] + skewGrpFallSS[chIndx & 0xfff8] + (fudgeFactorPerPinRevD[chNum] * 1.0e-12) + (fudgeFactorDL_HS_avgRevD[chNum] * 1.0e-12); 

    }
    //cout <<" chNum= "<<chNum <<" chSkewRise[chIndx]= "<<chSkewRise[chIndx] <<endl;
    //cout <<" chNum= "<<chNum <<" chSkewFall[chIndx]= "<<chSkewFall[chIndx] <<endl;
  }

  double hiSwing(0.0), loSwing(0.0);
  double minDly (9999), maxDly(-9999);

  FloatS2D gain((+nDrvModes*nPwrModes), iPins.GetNumPins(), 0.0),offset((+nDrvModes*nPwrModes), iPins.GetNumPins(), 0.0);
  int calMode(0);
  for( int drvMode=0; drvMode < nDrvModes ; drvMode++){
    for( int pwrMode=0; pwrMode < nPwrModes ; pwrMode++){
      
      calMode= pwrMode + (drvMode*nPwrModes);
      
      if (skipDriveMode[drvMode]) // skip unwanted test types
        continue;
      if (skipPwrMode[pwrMode]) // skip unwanted test types
        continue;
       
      int pwrIdx = pwrMode-1;
      if (pwrMode==SS)
	pwrIdx=pwrMode;
      int element= 2*pwrIdx; // + hiV;
      
      chIndx=0;
      for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++chIndx) {
        int chNum= (*pinIter).GetBoardChannel();
        char buf[8];
        _myitoa(buf,chNum);
        Cosmos::Token chanToken(buf);
      
        Cosmos::ArrayOfDouble valIncFromFile, valIncFromFile2;
        double hiSwingVal2(0.0), loSwingVal2(0.0);
        double AddRFOff(0.0) ,AddRFOff2(0.0); // adding rise to fall offset
        switch (drvMode) {
        case DH: 
	  if (pwrMode==SS){
	    valIncFromFile = calData.timing.incidentRawSkewSS.dh.getElement()[chanToken].getDArray();
	    AddRFOff =  chSkewRiseSS[chIndx]; 
	  }
	  else{ 
          valIncFromFile = calData.timing.incidentRawSkew.dh.getElement()[chanToken].getDArray();
          AddRFOff = ((PWR_MODE)pwrMode==HS)? chSkewRise[chIndx] : chSkewRiseHV[chIndx]; 
	  }
          break;
        case DL:
 	  if (pwrMode==SS){
	    valIncFromFile = calData.timing.incidentRawSkewSS.dl.getElement()[chanToken].getDArray();
	    AddRFOff = chSkewFallSS[chIndx]; 
	  }
	  else{ 
          valIncFromFile = calData.timing.incidentRawSkew.dl.getElement()[chanToken].getDArray();
          AddRFOff = ((PWR_MODE)pwrMode==HS) ? chSkewFall[chIndx] : chSkewFallHV[chIndx]; 
	  }
          break;
        case DH2:
 	  if (pwrMode==SS){
	    valIncFromFile = calData.timing.incidentRawSkewSS.dh2.getElement()[chanToken].getDArray();
	    AddRFOff = chSkewRiseSS[chIndx]; 
	  }
	  else{ 
          valIncFromFile = calData.timing.incidentRawSkew.dh2.getElement()[chanToken].getDArray();
          AddRFOff = ((PWR_MODE)pwrMode==HS)? chSkewRise[chIndx] : chSkewRiseHV[chIndx]; 
	  }
          break;
        case DL2: 
 	  if (pwrMode==SS){
	    valIncFromFile = calData.timing.incidentRawSkewSS.dl2.getElement()[chanToken].getDArray();
	    AddRFOff = chSkewFallSS[chIndx]; 
	  }
	  else{ 
          valIncFromFile = calData.timing.incidentRawSkew.dl2.getElement()[chanToken].getDArray();
          AddRFOff = ((PWR_MODE)pwrMode==HS) ? chSkewFall[chIndx] : chSkewFallHV[chIndx]; 
	  }
          break;
        case DL_VTT:
        case DH_VTT: 
  	  if (pwrMode==SS){
	    valIncFromFile = calData.timing.incidentRawSkewSS.dl_vtt.getElement()[chanToken].getDArray();
	    valIncFromFile2 = calData.timing.incidentRawSkewSS.dh_vtt.getElement()[chanToken].getDArray();
	    AddRFOff = chSkewRiseSS[chIndx];
	    AddRFOff2 = chSkewFallSS[chIndx];

	  }
	  else{ 
          valIncFromFile = calData.timing.incidentRawSkew.dl_vtt.getElement()[chanToken].getDArray();
          valIncFromFile2 = calData.timing.incidentRawSkew.dh_vtt.getElement()[chanToken].getDArray();
          AddRFOff = ((PWR_MODE)pwrMode==HS)? chSkewRise[chIndx] : chSkewRiseHV[chIndx];
          AddRFOff2 = ((PWR_MODE)pwrMode==HS) ? chSkewFall[chIndx] : chSkewFallHV[chIndx];
          }
         break;
        case VTT_DL:
        case VTT_DH: 
  	  if (pwrMode==SS){
	    valIncFromFile = calData.timing.incidentRawSkewSS.vtt_dl.getElement()[chanToken].getDArray();
	    valIncFromFile2 = calData.timing.incidentRawSkewSS.vtt_dh.getElement()[chanToken].getDArray();
	    AddRFOff = chSkewFallSS[chIndx];
	    AddRFOff2 = chSkewRiseSS[chIndx];
	  }
	  else{ 
          valIncFromFile = calData.timing.incidentRawSkew.vtt_dl.getElement()[chanToken].getDArray();
          valIncFromFile2 = calData.timing.incidentRawSkew.vtt_dh.getElement()[chanToken].getDArray();
          AddRFOff = ((PWR_MODE)pwrMode==HS) ? chSkewFall[chIndx] : chSkewFallHV[chIndx];
          AddRFOff2 = ((PWR_MODE)pwrMode==HS)? chSkewRise[chIndx] : chSkewRiseHV[chIndx];
	  }
          break;
        }
        
        double hiSwingVal = (valIncFromFile[element+hiV] - IncidentSS [chIndx]) + AddRFOff;
        double loSwingVal = (valIncFromFile[element+loV] - IncidentSS [chIndx]) + AddRFOff;
        
        //Average the DL_VTT and DH_VTT. Same thing with the VTT_DL and VTT_DH
        if ( (drvMode ==DL_VTT) || (drvMode ==DH_VTT) || ( drvMode==VTT_DL) || (drvMode ==VTT_DH) ){
          double hiSwingVal2 = (valIncFromFile2[element+hiV] - IncidentSS [chIndx]) +  AddRFOff2;
          double loSwingVal2 = (valIncFromFile2[element+loV] - IncidentSS [chIndx]) +  AddRFOff2;
          hiSwingVal= (hiSwingVal + hiSwingVal2)/2;
          loSwingVal= (loSwingVal + loSwingVal2)/2;
        }
        double diffHiLo_Lvl = ((PWR_MODE)pwrMode==SS) ? 1.4 : 1.5 ;

        gain[calMode][chIndx]= (loSwingVal - hiSwingVal) / (-diffHiLo_Lvl); // Gain = (MeasA - MeasB) / (lvl1 - lvl2)
        offset[calMode][chIndx] =  loSwingVal - (gain[calMode][chIndx] * diffHiLo_Lvl); // offset = MeasA - (Gain * lvl1)
        
        double delayAt0Swng( (gain[calMode][chIndx] * 0.0) + offset[calMode][chIndx] );
        double delayAt6pt7Swng( (gain[calMode][chIndx] * 6.7) + offset[calMode][chIndx] );
        
        if (maxDly < delayAt6pt7Swng)
          maxDly=delayAt6pt7Swng;
        if (minDly > delayAt0Swng)
          minDly=delayAt0Swng;
#if 0
        cout <<" chNum= "<<chNum <<" calMode= "<<calMode<<" hiSwingVal= "<<hiSwingVal<<" loSwingVal= "<<loSwingVal
             <<" delayAt6pt7Swng= "<<delayAt6pt7Swng<<" delayAt0Swng= "<<delayAt0Swng
             <<" maxDly= "<<maxDly<<" chSkew [chIndx]= "<<chSkewSS [chIndx]
             <<" valIncFromFile[element+hiV] = "<<valIncFromFile[element+hiV]<<" valIncFromFile[element+loV] = "<<valIncFromFile[element+loV]<<endl;
#endif
          
          } // for (utl_IPinMLIter pinIter (iPins.Begin());
      //Now normalize the offset coefficient and store it along with its corresponding gain into the cal container.
    }//for( int pwrMode=0;
  }//for( int drvMode=0;
  
  maxDly += FIXTURE_CAL_OFFSET; // Add in a constant for fixture cal budget.
  //cout <<" maxDly= "<<maxDly<<endl;



	// The gain co-efficient, the preliminary offset coefficient and the max delay per board are now done.

	// PART_3 - Now normalize the offset coefficient and store it along with its corresponding gain into the cal container.

  chIndx=0;
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++chIndx) {
    int chNum= (*pinIter).GetBoardChannel();
    
    int calMode(0);
    for( int drvMode=0; drvMode < nDrvModes ; drvMode++){
      for( int pwrMode=0; pwrMode < nPwrModes; pwrMode++){
        
        calMode= pwrMode + (drvMode*nPwrModes);
        
        if (skipDriveMode[drvMode]) // skip unwanted test types
          continue;
        if (skipPwrMode[pwrMode]) // skip unwanted test types
          continue;
        
        //loop on every pin and get point0 and point1 from the incident edge.
        // then do the following:
        // loSwing = (IncidentLoSwing -IncidentSS) + chSkewNorm
        // hiSwing = (IncidentHiSwing -IncidentSS) + chSkewNorm
                
        double theGain, theOffset;
        theOffset = maxDly - offset[calMode][chIndx];
					// Should be postive.
				theGain = -1.0 * gain[calMode][chIndx];

				DiagSupportLib::GetTaskLimits("DH normal final offset",
                                      EXPECTED_offset, LO_offset, HI_offset, 0.0, 0.0, 0.0);
        
				DiagSupportLib::GetTaskLimits("DH normal final gain",
                                      EXPECTED_gain, LO_gain, HI_gain, 0.0, 0.0, 0.0);
        
				// And log the final (adjusted) offset

        std::ostringstream logMsg;
        logMsg << DRV_MODE_Str[drvMode]<<" "<< PWR_MODE_Str[pwrMode] <<" "<<" final offset (substract from max delay @6.7V)";


        bool	dLogPassed = GenericDlog::DLog(4000 + (calMode*10)+((skewGrpRise==0)?0:20000), 
                                             slot, chNum, theOffset,
                                             EXPECTED_offset, LO_offset, HI_offset, 
                                             DLOG_SCALE_NANO,  DLOG_UNIT_SEC,
                                             logMsg.str().c_str());
				DRV_ALIGN_PASSES[slot][chNum] &= dLogPassed; 
        
				// Log the gain.
        std::ostringstream logMsg1;
        logMsg1 << DRV_MODE_Str[drvMode]<<" "<< PWR_MODE_Str[pwrMode] <<" "<<" final gain/volt (x -1.0)";
        
        
				dLogPassed = GenericDlog::DLog(10000 + (calMode*10)+((skewGrpRise==0)?0:20000), 
                                       slot, chNum, theGain,
                                       EXPECTED_gain, LO_gain, HI_gain, 
                                       DLOG_SCALE_NANO,  DLOG_UNIT_SEC,
                                       // The gain here is really usecs/volt. However, the logger is not
                                       // sophisticated and does not allow a dimensional unit with a denominator.
                                       logMsg1.str().c_str());

				DRV_ALIGN_PASSES[slot][chNum] &= dLogPassed; 
        
				// Now save them to the cal container, but only if the pass/fail flag is true.

        Cosmos::ArrayOfDouble valIncFromFile;
        double hiSwingVal2(0.0), loSwingVal2(0.0);
				if (DRV_ALIGN_PASSES[slot][chNum]) {

          switch (drvMode) {
          case DH: 
   	  if (pwrMode==SS){
	    calData.timing.fineDeskewSS.dh.accessElement()[chNum].setD(theGain,      1);
            calData.timing.fineDeskewSS.dh.accessElement()[chNum].setD(theOffset,    0);
	  }
	  else{
	    calData.timing.fineDeskew.dh.accessElement()[chNum].setD(theGain,      2*(pwrMode-1) + 1);
            calData.timing.fineDeskew.dh.accessElement()[chNum].setD(theOffset,    2* (pwrMode-1));
	  }
            break;
          case DL:
   	  if (pwrMode==SS){
            calData.timing.fineDeskewSS.dl.accessElement()[chNum].setD(theGain,      1 ); 
            calData.timing.fineDeskewSS.dl.accessElement()[chNum].setD(theOffset,    0);
	  }
	  else{
            calData.timing.fineDeskew.dl.accessElement()[chNum].setD(theGain,      2*(pwrMode-1) + 1 ); 
            calData.timing.fineDeskew.dl.accessElement()[chNum].setD(theOffset,    2*(pwrMode-1));
 	  }
           break;
          case DH2:
    	  if (pwrMode==SS){
	    calData.timing.fineDeskewSS.dh2.accessElement()[chNum].setD(theGain,     1 ); 
            calData.timing.fineDeskewSS.dh2.accessElement()[chNum].setD(theOffset,   0);
	  }
	  else{
	    calData.timing.fineDeskew.dh2.accessElement()[chNum].setD(theGain,     2*(pwrMode-1) + 1 ); 
            calData.timing.fineDeskew.dh2.accessElement()[chNum].setD(theOffset,   2*(pwrMode-1));
	  }
            break;
          case DL2: 
   	  if (pwrMode==SS){
            calData.timing.fineDeskewSS.dl2.accessElement()[chNum].setD(theGain,     1 ); 
            calData.timing.fineDeskewSS.dl2.accessElement()[chNum].setD(theOffset,   0);
	  }
	  else{
            calData.timing.fineDeskew.dl2.accessElement()[chNum].setD(theGain,     2*(pwrMode-1) + 1 ); 
            calData.timing.fineDeskew.dl2.accessElement()[chNum].setD(theOffset,   2*(pwrMode-1));
 	  }
           break;
          case DL_VTT:
          case DH_VTT: 
    	  if (pwrMode==SS){
	    calData.timing.fineDeskewSS.dl_vtt.accessElement()[chNum].setD(theGain,   1); 
            calData.timing.fineDeskewSS.dl_vtt.accessElement()[chNum].setD(theOffset, 0);
	  }
	  else{
	    calData.timing.fineDeskew.dl_vtt.accessElement()[chNum].setD(theGain,  2*(pwrMode-1) + 1 ); 
            calData.timing.fineDeskew.dl_vtt.accessElement()[chNum].setD(theOffset,2*(pwrMode-1));
	  }
            break;
          case VTT_DL:
          case VTT_DH: 
    	  if (pwrMode==SS){
	    calData.timing.fineDeskewSS.vtt_dl.accessElement()[chNum].setD(theGain,   1 ); 
            calData.timing.fineDeskewSS.vtt_dl.accessElement()[chNum].setD(theOffset, 0);
	  }
	  else{
	    calData.timing.fineDeskew.vtt_dl.accessElement()[chNum].setD(theGain,  2*(pwrMode-1) + 1 ); 
	    calData.timing.fineDeskew.vtt_dl.accessElement()[chNum].setD(theOffset,2*(pwrMode-1));
	  }
            break;
          }// switch (drvMode) {
        } // if (DRV_ALIGN_PASSES[   
      }//for( int pwrMode=0;
    }//for( int drvMode=0;
    for (int cnt=0; cnt<4; cnt++){
      calData.timing.by8PinGrpSkewVrf.cmpVrf.accessElement()[chNum].setD(0.0, cnt); // default the b8Vrf Val to 0. 
      calData.timing.by8PinGrpSkewVrf.drvVrf.accessElement()[chNum].setD(0.0, cnt ); // default the b8Vrf Val to 0. 
      calData.timing.by8PinGrpSkewVrfSS.drvVrf.accessElement()[chNum].setD(0.0, cnt ); // default the b8VrfSS Val to 0. 
    }  
  } // for (utl_IPinMLIter pinIter (iPins.Begin());
}


void GX1_TCal_DriveAlignment::CalibrateGrpSkew(const utl_IPinML& iPins, FloatS1D& skewGrp, bool isEdgePolLo, PWR_MODE pwrMode)
{
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
  skewGrp.Resize(iPins.GetNumPins(), 0.0);

  std::ostringstream logMsg;
  if (m_isVrfMode)
    logMsg<< " VerifyGrpSkew: ";
  else
    logMsg<< " CalibrateGrpSkew: ";

  logMsg<< ((pwrMode==HS)? "HS." : (pwrMode==HV)? "HV." : "SS." );

  logMsg<< ((isEdgePolLo)? " Fall." : " Rise.");
   
  int testId(2000);
  testId += ((pwrMode==HS)? 10 :  (pwrMode==HV)? 20 : 30);
  testId += ((isEdgePolLo)? 200 : 100);

  GenericDlog::DLogSubtitle(logMsg.str().c_str());

  const Core::Resource rsrc1(iPins.GetFilteredTesterBusResource());
  SlotRsrcIter slotItr(rsrc1);
  HWContext::ResourcePusher pushit(HWC,rsrc1 );
  int slot   = slotItr.getSlotId();
 
	// Load the pattern file and get it parsed.
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(HWC, rsrc); //TODO: Do we need this?
  allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 
  
  DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);	
  
  // Set pin driver mode for normal mode
  using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers  
  DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
    
  //  EXPECTED_skew=10e-9, LO_skew=65e-9, HI_skew=90e-9; 
  // Get the raw measurement skew test limits from the .xml file limitName).
  DiagSupportLib::GetTaskLimits("DH normal raw skew",
                                EXPECTED_skew, LO_skew, HI_skew, 0.0, 0.0, 0.0);
        
  DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_LOW );//turnoff the pins. Keep the level away from the Comparator	

  // setup all pins to be in SuperSpeed mode.
  // Then in the slice loop below will set the driving pins to be in HiSpeed mode keeping the terminating pins in Superspeed
  // bool isModeSS(true);
  // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
  setupPowerMode(iPins, allTCalPins, 3.0, 0.0, 1.5, SS);

  
  // constant number of slices 192. Since we will not do this in parallel.
  //It is available to change to 0..16 (will be 12 at a time), 0..32(will be 6 at a time),..
  //  const	int nSlices( numOfPinsToGrpForParallel );
  const	int nSlices( 192 );
  // First, create the partition map.  Each partition is 16 wide.
   PinGroupFilter filtGrpBySpear(iPins, GX1_N_CHANS_PER_SPEAR); //0,8,16,24,32,..
    PartitionIPinMLMap partitionPinGrpBySpearMap(filtGrpBySpear.PartitionPinMLGroupMap());
   PinGroupFilter filtGrpByNode(iPins, GX1_N_CHANS_PER_FBNODE); //0,16,32,..
   PartitionIPinMLMap partitionPinGrpByNodeMap(filtGrpByNode.PartitionPinMLGroupMap());
  double minSkew=999999.0, maxSkew=-999999.0;
  int minSkewCh=0, maxSkewCh=0;
  int idxx_Grp8_(0); // keep track of only active pins

  //Iterate in 8 group steps. 8pins should be driving and the next should be terminating
  for (int theSliceIdx = 0; theSliceIdx < nSlices; theSliceIdx+=8) {
    
    // Initialize the slice and its index
    PinGroupFilter filtGrpBySlice(iPins, nSlices, theSliceIdx);
    utl_IPinML     theSlicePerSlot(filtGrpBySlice.PinMLGroup());
    PinML theSlicePerSlotPinM = UTL_GetPinMLFromPgid(theSlicePerSlot.GetPgid());
    //  DIGITAL.SetDriveMode(theSlicePerSlotPinM, DIGITAL_DRV_MODE_PATTERN);	

    int widthOf1Slice = theSlicePerSlot.GetNumPins();
    if (widthOf1Slice==0)
      continue; // skip if no pins selected
  
    thePattern = ((isEdgePolLo)? "DH_L_Grp" : "DL_H_Grp");

    int overrideTheSliceIdx = theSliceIdx%GX1_N_CHANS_PER_FBNODE;    

    //Trun on this pin group 
    // Get the index of the parition from the partition map
    // by calling the helper routine in GX1_TCal_Support.cpp:
    if ((theSliceIdx%16)==0){ //Only need to turn on the pins for the first time per node
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
        // string str="set Drive Mode to Pattern";
        //printPins(thatPartIPinML, str);
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        DIGITAL.SetDriveMode(thatPartIPinM, DIGITAL_DRV_MODE_PATTERN);
      }
    }

    if ((theSliceIdx%8)==0){  // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpBySpearMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpBySpearMap[iPart];
        // string str="set Drive pins to the right PowerMode in "+ logMsg.str();
        //printPins(thatPartIPinML, str);
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
        setupPowerMode(thatPartIPinML, thatPartIPinM, 3.0, 0.0, 1.5, pwrMode);
      }
    }

    GX1_TCal_DriveSearch(theSlicePerSlot, HWC, thePattern, overrideTheSliceIdx,
                         /* edgePolarity */  isEdgePolLo, 0, offsetResults);

    int aSliceIdx=0;
    for (utl_IPinMLIter pinSlcIter (theSlicePerSlot.Begin()); !pinSlcIter.End(); ++pinSlcIter, ++aSliceIdx) {
      int slotSlice = (*pinSlcIter).GetBoardSlot();
      int chanSlice = (*pinSlcIter).GetBoardChannel();
      //int chIndx = theSliceIdx ;

      if (gx1SuppRef.isLessThanRevD(slotSlice)){
      if (pwrMode==HV){
        if (isEdgePolLo)
          offsetResults[aSliceIdx] += (fudgeFactorBy8DL_HV_avg[chanSlice/8] * 1.0e-12);
        else
          offsetResults[aSliceIdx] += (fudgeFactorBy8DH_HV_avg[chanSlice/8] * 1.0e-12);   
      }
	else{ // apply the same fudge factor for HS to SS as well
        if (isEdgePolLo)
         offsetResults[aSliceIdx]  += (fudgeFactorBy8DL_HS_avg[chanSlice/8] * 1.0e-12);
        else
         offsetResults[aSliceIdx]  += (fudgeFactorBy8DH_HS_avg[chanSlice/8] * 1.0e-12);
      }
      }
      else{
        if (pwrMode==HV){
          if (isEdgePolLo)
            offsetResults[aSliceIdx] += (fudgeFactorBy8DL_HV_avgRevD[chanSlice/8] * 1.0e-12);
          else
            offsetResults[aSliceIdx] += (fudgeFactorBy8DH_HV_avgRevD[chanSlice/8] * 1.0e-12);   
        }
        else{ // apply the same fudge factor for HS to SS as well
          if (isEdgePolLo)
            offsetResults[aSliceIdx]  += (fudgeFactorBy8DL_HS_avgRevD[chanSlice/8] * 1.0e-12);
          else
            offsetResults[aSliceIdx]  += (fudgeFactorBy8DH_HS_avgRevD[chanSlice/8] * 1.0e-12);
        }

        offsetResults[aSliceIdx]  += (fudgeFactorBy8_avgRevD[chanSlice/8] * 1.0e-12);
      }

      skewGrp[idxx_Grp8_]=offsetResults[aSliceIdx];
        
      std::string limitName = thePattern + ((pwrMode==HS)? " HS." : (pwrMode==HV)? " HV.": " SS.");
      bool status = GenericDlog::DLog( testId, slotSlice, chanSlice, offsetResults[aSliceIdx],
                         EXPECTED_skew, LO_skew, HI_skew,
                         DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                         limitName.c_str() );
      if (status){
        if (minSkew > offsetResults[aSliceIdx]){
          minSkew = offsetResults[aSliceIdx];
          minSkewCh= chanSlice;
        }
        if (maxSkew < offsetResults[aSliceIdx]){
          maxSkew=offsetResults[aSliceIdx];
          maxSkewCh=chanSlice;
        }
      }
    }
    idxx_Grp8_+=8;

     // turnOff this grp of pins by setting the drive to off low
    // Get the index of the parition from the partition map
    // by calling the helper routine in GX1_TCal_Support.cpp:
    if ((theSliceIdx%16)==8){ //Turn Off the VIH for the last pin tested in the node
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpByNodeMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpByNodeMap[iPart];
        //string str="set Drive Mode to Low";
        // printPins(thatPartIPinML, str);
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        DIGITAL.SetDriveMode(thatPartIPinM,DIGITAL_DRV_MODE_LOW );//turnoff the pins. Keep the level away from the Comparator	
      }
    } 

    if ((theSliceIdx%8)==0){ //Turn Off the VIH for the last pin tested in the node
      for (utl_IPinMLIter pinIter (theSlicePerSlot.Begin()); !pinIter.End(); ++pinIter){
        int iPart = getPartitionPins(partitionPinGrpBySpearMap, pinIter);
        // And fetch that partition:
        utl_IPinML thatPartIPinML = partitionPinGrpBySpearMap[iPart];
        //string str="set Drive Mode to Low";
        // printPins(thatPartIPinML, str);
        PinML thatPartIPinM = UTL_GetPinMLFromPgid(thatPartIPinML.GetPgid());
        // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
        setupPowerMode(thatPartIPinML, thatPartIPinM, 3.0, 0.0, 1.5, SS);

      }
    }
  }
  	if (m_isVrfMode){
      double expDeltaSkewLimit = 100.0e-12, minDeltaSkewLimit=0.0, maxDeltaSkewLimit=200.0e-12; // limits for the delta skew within a mode for Verify mode.
      DiagSupportLib::GetTaskLimits("pin2Pin delta skew per Mode", expDeltaSkewLimit, minDeltaSkewLimit, maxDeltaSkewLimit, 0, 0, 0);
					double deltaSkew = maxSkew - minSkew;
          std::ostringstream logMsgVrf3;
          logMsgVrf3 <<" Delta mean skew for All passing Group MinChan="<<minSkewCh<<", MaxChan="<<maxSkewCh<<". ";
					GenericDlog::DLog(
								testId+1000, slot, 0, deltaSkew,
								expDeltaSkewLimit, TR_NO_FLOAT, maxDeltaSkewLimit, 
								DLOG_SCALE_NANO, DLOG_UNIT_SEC,
								logMsgVrf3.str().c_str()); 
   }
}

// execute the diag one slot at a time
LTXC::DCVAPI::DiagStatus GX1_TCal_DriveAlignment::Execute(const utl_IPinML& iPinsInit)
{
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
  LTXC::DCVAPI::DiagStatus status = DIAGSTATUS_PASS;
  bool Error(false);
  UnisonDlog::useRegistry(GX1_TCal_Registry);
  m_isVrfMode = false;
  // Get task parameters
  DiagSupportLib::GetCharParameter("isVrfMode", m_isVrfMode);
  
  if (m_isVrfMode)
    UnisonDlog::DLogTestTitle("TVrf: By-8 pin group Timing Accuracy Vrf"); 
  else
    UnisonDlog::DLogTestTitle("TCal: Drive Alignment Cal"); 

  bool firstTime(true);
 
  UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false); // to be able to call the driver with higher levels in HS mode.
  
  PinGroupFilter filtGrpBy1Init(iPinsInit, 1); 
  SlotIPinMLMap slotPinGrpBy1MapInit(filtGrpBy1Init.SlotPinMLGroupMap());
  
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1MapInit.begin(); slotItr!= slotPinGrpBy1MapInit.end(); slotItr++ ){
    utl_IPinML thisSlotPins = (*slotItr).second;
    int slot=(*slotItr).first;

    if (firstTime){ // wait one time 300mSec for the finger board fpga to load.
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      Core::Instrument *curLB = DiagSupportAPI::getMainStreet(module);
      CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(curLB));
      if (!mainStreet) 
        break;

      Core::HWContext	&hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
      Core::HWContext::ResourcePusher push(hwc, mainStreet->getInstrInfo().getRsrcId()); // push the resource to the Hwc 
      hwc.usDelay().wait(hwc.getRegister().getTag(300000).get()); // 300ms
      firstTime=false;

    }

    if (!LTXC::Core::TesterBusIf().isSimMode()) 
      Error = GX1_TCal_CheckForTCalFBs(thisSlotPins, true);
    else 
      Error=false;// Make it pass in sim to continue with the test.
    
    if (Error){
      errMsg = "GX1 FB init Error. Skipping slot";
      GenericDlog::DLogFailMessage(slot, 0, TEST_ID_ERROR, "ERROR ", errMsg.c_str());
      status=DIAGSTATUS_FAIL;
    } 
    else{

      allTCalPins = UTL_GetPinMLFromPgid(thisSlotPins.GetPgid());
      const Core::Resource rsrc(thisSlotPins.GetFilteredTesterBusResource());
      // Get the resources for the PinML.
      Core::HWContext::ResourcePusher myPush(HWC, rsrc); 

      // Set all channels to Pass (true)
      for (int brd=0; brd < GX1_MAX_N_BRDS; ++brd) {
        for (int chan=0; chan < GX1_N_CHANS_PER_BRD; ++chan) {
          DRV_ALIGN_PASSES[brd][chan] = true;
        }
      }
      
      PinML thisSlotPinML = UTL_GetPinMLFromPgid(thisSlotPins.GetPgid());         
      VI.Disconnect(thisSlotPinML);
      //  Change the Spear PWRCTL BIAS field from 0b01 to 0b11 ( leave SLEW field at 0b11) on all the pins   
      // Convert thatPartIPinML to a PinML for the device drivers' consumption:
      // Load levels to Super speed
      //	mode    = 0 : default
      //	        = 1 : High speed
      //	        = 2 : Super speed
      if (!m_isVrfMode){
        int mode=2;
        gx1SuppRef.updateCal(thisSlotPins, mode);
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
        using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:FASTEDGE");

        gx1SuppRef.setSuperSpeedMode(thisSlotPins);
      }
      else{
        int mode=1;
        gx1SuppRef.updateCal(thisSlotPins, mode);
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
      }
      
      DIGITAL.SetVoh(thisSlotPinML, 3.0); // So that the Comparator stays silent
      DIGITAL.SetVol(thisSlotPinML, 3.0); // So that the Comparator stays silent
            
      FloatM1D vihLvl,  vilLvl, vttLvl;
      //double vihReq=4.75, vilReq=0.0, vttReq=0.0;
      //double fbLvl = (4.75 /16)/2; //296.88/2 = 0.14844
      // double vihReq=1.9, vilReq=1.1, vttReq=1.50;
      double vihReq=2.25, vilReq=0.75, vttReq=1.50;
      double fbLvl = 1.5; //296.88/2 = 0.14844

      if (m_isVrfMode){
        vihReq=3.0;
        vilReq=0.0;
      }
      
      FloatM1D vihReqM1D(thisSlotPinML.GetNumPins(),vihReq);
      FloatM1D vilReqM1D(thisSlotPinML.GetNumPins(),vilReq);
      FloatM1D vttReqM1D(thisSlotPinML.GetNumPins(),vttReq);
      
      if (!LTXC::Core::TesterBusIf().isSimMode()){
        //  GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.
        GX1_TcalFB::instance(slot)->setTermCount(HWC, TERM_COUNT); //init to the right slot, stops the counter and set the term count
        GX1_TCal_setComparatorLevel(thisSlotPins, fbLvl);
      }
      
      DIGITAL.SetVih(thisSlotPinML, vihReqM1D); 
      DIGITAL.SetVil(thisSlotPinML, vilReqM1D); 
      DIGITAL.SetVref(thisSlotPinML, vttReqM1D);
      DIGITAL.SetLoadMode(thisSlotPinML, DIGITAL_LD_MODE_VTT);
      DIGITAL.Connect(thisSlotPinML, DIGITAL_DCL_TO_DUT);

      if (m_isVrfMode)// don't load default in Vrf mode. We want to load the real calibration
        GX1_LoadTimingCal(thisSlotPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, false); // Load real Cal except for S2S
      else
        GX1_LoadTimingCal(thisSlotPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_DRV, true, false);
      
      CalibrateFingerBoard(thisSlotPins, vihReqM1D,vilReqM1D, vttReqM1D); // calibrate Vtt at 1.5v

      DIGITAL.SetVih(thisSlotPinML, vihReqM1D); 
      DIGITAL.SetVil(thisSlotPinML, vilReqM1D); 
      DIGITAL.SetVref(thisSlotPinML, vttReqM1D);

      int ddsOffset=0, ChanToTest=144; 
       
      if (!m_isVrfMode){ // cal only
        measDriveLevel(thisSlotPins,vihLvl,vilLvl,vihReqM1D,vilReqM1D,vttReqM1D);
        FindDDsOffset(thisSlotPins, ddsOffset, ChanToTest);
      }

      DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_PATTERN);	
      
      DiagSupportLib::GetCharParameter("isVrfMode", m_isVrfMode);
      
      setupChars(ddsOffset);
      
      GX1DiagPatternLoader::instance()->stop(HWC); //TODO: Do we need this?
      std::string tempFilePath = DCV::GetPatternFilePath("gx1","GX1_TCal_DriveAlignment_Patterns.xml");
      GX1DiagPatternLoader::instance()->load(tempFilePath.c_str(), HWC);
      MicroSecDelay::wait(100);
      UTL_DIGITALDIAG::instance()->SetMoonPeriod(allTCalPins, 1.0e-6); // set moon period to 1 uSec and issue an Msync.
      
      if (!LTXC::Core::TesterBusIf().isSimMode()){
        //  GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.
        GX1_TcalFB::instance(slot)->setTermCount(HWC, TERM_COUNT); //init to the right slot, stops the counter and set the term count
      }
      
      FloatS2D FBC_AUTO_CAL_VALS;
      FBC_AUTO_CAL_VALS.Resize(nTypesFBC_CalValTypes, (12*40), 0);
      GX1_TCal_PhaseAdjust(thisSlotPins, HWC,FBC_AUTO_CAL_VALS, HS_3_0V);
      
      FloatS1D skewSS; // skew measured at super speed
      FloatS1D reSkewSS; // skew measured at super speed

      if (!m_isVrfMode){ // cal only
        
        CalibrateSkewInSuperSpeed(thisSlotPins, skewSS);   
        NormalizeAndLoadToHW(thisSlotPins, skewSS);
        ReCalibrateSkewInSuperSpeed(thisSlotPins, reSkewSS);   
        NormalizeAndLoadToHWPerPin(thisSlotPins, skewSS, reSkewSS);      
      }

      FloatS1D skewGrpRise(thisSlotPins.GetNumPins(), 0.0); // Grp skew measured 
      FloatS1D skewGrpFall(thisSlotPins.GetNumPins(), 0.0); // Grp skew measured 
      FloatS1D skewGrpRiseHV(thisSlotPins.GetNumPins(), 0.0); // Grp skew measured 
      FloatS1D skewGrpFallHV(thisSlotPins.GetNumPins(), 0.0); // Grp skew measured 
      FloatS1D skewGrpRiseSS(thisSlotPins.GetNumPins(), 0.0); // Grp skew measured 
      FloatS1D skewGrpFallSS(thisSlotPins.GetNumPins(), 0.0); // Grp skew measured 

      //run group skew in HS mode
      if (!m_isVrfMode){

        // process the data and save to cal structure using 0 offset for the group.
        ProcessData(thisSlotPins, slot, skewSS, reSkewSS, skewGrpRise, skewGrpFall, skewGrpRiseHV, skewGrpFallHV, skewGrpRiseSS, skewGrpFallSS); 

        vihReq=3.0;
        vilReq=0.0;
        vttReq=1.50;
        //bool isModeSS(false);

        // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
        setupPowerMode(thisSlotPins, thisSlotPinML, vihReq, vilReq, vttReq, HS);

        FloatM1D vihReqM1D_Grp(thisSlotPinML.GetNumPins(),vihReq);
        FloatM1D vilReqM1D_Grp(thisSlotPinML.GetNumPins(),vilReq);
        FloatM1D vttReqM1D_Grp(thisSlotPinML.GetNumPins(),vttReq);


        //now load real calibration using the above levels.
        GX1_LoadTimingCal(thisSlotPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, false); // Load real Cal except for S2S

        // DIGITAL.SetLoadMode(thisSlotPinML, DIGITAL_LD_MODE_VTT);
        //  DIGITAL.Connect(thisSlotPinML, DIGITAL_DCL_TO_DUT);
        CalibrateFingerBoard(thisSlotPins, vihReqM1D_Grp,vilReqM1D_Grp, vttReqM1D_Grp); // calibrate Vtt at 1.5v
        
        DIGITAL.SetVih(thisSlotPinML, vihReqM1D_Grp); 
        DIGITAL.SetVil(thisSlotPinML, vilReqM1D_Grp); 
        DIGITAL.SetVref(thisSlotPinML, vttReqM1D_Grp);

        GX1DiagPatternLoader::instance()->stop(HWC); //TODO: Do we need this?
        std::string tempFilePath = DCV::GetPatternFilePath("gx1","GX1_TCal_DriveAlignment_Patterns.xml");
        GX1DiagPatternLoader::instance()->load(tempFilePath.c_str(), HWC);
        MicroSecDelay::wait(100);
        UTL_DIGITALDIAG::instance()->SetMoonPeriod(allTCalPins, 1.0e-6); // set moon period to 1 uSec and issue an Msync.
        
        if (!LTXC::Core::TesterBusIf().isSimMode()){
          //  GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.
          GX1_TcalFB::instance(slot)->setTermCount(HWC, TERM_COUNT); //init to the right slot, stops the counter and set the term count
        }
        
        DIGITAL.SetLoadMode(thisSlotPinML, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetDriveMode(thisSlotPinML, DIGITAL_DRV_MODE_PATTERN);	
        
        FloatS2D FBC_AUTO_CAL_VALS;
        FBC_AUTO_CAL_VALS.Resize(nTypesFBC_CalValTypes, (12*40), 0);
        GX1_TCal_PhaseAdjust(thisSlotPins, HWC,FBC_AUTO_CAL_VALS, HS_3_0V); 
      }
      
      // Do Group skew in HS mode. 
      // FloatS1D skewGrpRise, skewGrpFall; // Grp skew measured 
      CalibrateGrpSkew(thisSlotPins, skewGrpRise, false /*false==rising*/, HS);
      CalibrateGrpSkew(thisSlotPins, skewGrpFall, true /*true==falling*/, HS);

      ///////////////////////////////////////////////////////////////////////////////////
      // Do Group skew in HV mode. 
      ///////////////////////////////////////////////////////////////////////////////////

       //now load real calibration using the above levels.
      vihReq=3.0;
      vilReq=0.0;
      vttReq=1.50; 
      // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
      setupPowerMode(thisSlotPins, thisSlotPinML, vihReq, vilReq, vttReq, HV);
      GX1_LoadTimingCal(thisSlotPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, false); // Load real Cal except for S2S

      CalibrateGrpSkew(thisSlotPins, skewGrpRiseHV, false /*false==rising*/, HV);
      CalibrateGrpSkew(thisSlotPins, skewGrpFallHV, true /*true==falling*/, HV);
      

     ///////////////////////////////////////////////////////////////////////////////////
      // Do Group skew in SS mode. 
      ///////////////////////////////////////////////////////////////////////////////////

       //now load real calibration using the above levels.
      /// vihReq=2.60;
      ///vilReq=0.0;
      ///vttReq=1.50; 
      // load the right power mode cal and set the pin to be in that mode and right Vih, Vil, Vtt
      setupPowerMode(thisSlotPins, thisSlotPinML, vihReq, vilReq, vttReq, SS);
      GX1_LoadTimingCal(thisSlotPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, false); // Load real Cal except for S2S

      CalibrateGrpSkew(thisSlotPins, skewGrpRiseSS, false /*false==rising*/, SS);
      CalibrateGrpSkew(thisSlotPins, skewGrpFallSS, true /*true==falling*/, SS);
      
      if (m_isVrfMode)
        //store the by8 verify data. The data will be used in the calculation of EPA in the timingVerify of the Even/Odd loadBoard.
        storeby8VrfData(thisSlotPins, slot, skewGrpRise, skewGrpFall, skewGrpRiseHV, skewGrpFallHV, skewGrpRiseSS, skewGrpFallSS); 
      else
        ProcessData(thisSlotPins, slot, skewSS, reSkewSS, skewGrpRise, skewGrpFall, skewGrpRiseHV, skewGrpFallHV, skewGrpRiseSS, skewGrpFallSS); // process the data and save to cal structure.
      
      const Core::Resource rsrc1(thisSlotPins.GetFilteredTesterBusResource());
      HWContext::ResourcePusher pushit(HWC,rsrc1 );
      GX1DiagPatternLoader::instance()->stop(HWC);
      GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
      GX1_TcalFB::instance(slot)->stopCounters(HWC);// stops the counters and disable/disconnect the I2C.


      if (m_isVrfMode) {
        bool disableCompare=false;
        DiagSupportLib::GetCharParameter("DisableCompare", disableCompare);
        if (!disableCompare){          
          LTXC::DCVAPI::DiagStatus stat=  RunCompare( thisSlotPins, slot, skewGrpRise);
          if (stat==DIAGSTATUS_FAIL)
            status =DIAGSTATUS_FAIL;
        }
        else
          cout << " Skipping Compare Vrf"<<endl;
      }

    }    

    if (!LTXC::Core::TesterBusIf().isSimMode()) 
      Error = GX1_TCal_CheckForTCalFBs(thisSlotPins, false);
    else 
      Error=false;// Make it pass in sim to continue with the test.
    
    if (Error){
      errMsg = "GX1 FB init Error. Cannot turn off";
      GenericDlog::DLogFailMessage(slot, 0, TEST_ID_ERROR, "ERROR ", errMsg.c_str());
      status=DIAGSTATUS_FAIL;
    }
  }
  
  drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true); // renable the constraints
  
  return status;
}

void GX1_TCal_DriveAlignment::TaskCleanup(const utl_IPinML& iPins){
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());

  //restore levels to high speed.
  //	mode    = 0 : default
  //	        = 1 : High speed
  //	        = 2 : Super speed
  int mode=1;
  gx1SuppRef.updateCal(iPins, mode);
  allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
  
  UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true); // Restore Property Validation
}



/*** NOTES @EOF ***************** NOTES @EOF ****************** NOTES @EOF ***


*/
