#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////
//
//		DIGITAL DIAG DRIVER
//
///////////////////////////////////////////////////////

#include "../apps/DIGITAL.h"                                    // for UTL_DIGITAL


namespace UTL
{
  // struct to contain specific info for S2S diag
  struct DiagS2SInfoStruct
  {  
    
    DiagS2SInfoStruct():    startPt(0), stopPt(0), width(0), bestFind(0), vernierLsb(1){ }
    
    DiagS2SInfoStruct(FloatS strt, FloatS stp, FloatS w, FloatS bst, FloatS vrn):
      startPt(strt), stopPt(stp), width(w), bestFind(bst), vernierLsb(vrn){}
    
    FloatS startPt; 
    FloatS stopPt;                
    FloatS width;                
    FloatS bestFind; 
    FloatS vernierLsb;
  };
  
  // struct to contain specific info for S2S Calibration
  struct DiagS2SSaveCalInfoStruct
  {      
    DiagS2SSaveCalInfoStruct():
      slot(0), refSlot(0), offset(0),SlotsUsedToCal("0"){}
    
    DiagS2SSaveCalInfoStruct(int slot, int refSlot, double offset, std::string SlotsUsedToCal):
      slot(slot),refSlot(refSlot),offset(offset), SlotsUsedToCal (SlotsUsedToCal) {}
    
    int slot;  // the slot number that this slot was in when the S2SCal was performed.
    int refSlot; // the reference slot used when S2SCal was performed.
    double offset; // the offset value that this slot needs to apply to be aligned with other slots.
    std::string SlotsUsedToCal; // The group of slots used when the S2S was perfomed.
  };

	//	methods only; no data

	class UTL_DIGITALDIAG : public UTL_DIGITAL
	{
			static UTL_DIGITALDIAG *singleton;
		public:

			static UTL_DIGITALDIAG *instance();
			// Diag Period Loader
			// For compatibility with various digital instruments, period is
			// expressed as follows:
			//    numUI - number of User Intervals
			//    baseUI - length of UI, in seconds
			// Example:
			//    UTL_DIGITALDIAG::instance()->SetPeriod(160, 1.875E-09);
			//    For MP1, this results in a DUT period of 1.875 nsec.  For DPIN96,
			//    it results in a DUT period of 300 nsec.
			void SetPeriod(const UTL::PinML &pins, UnsignedM numUI, FloatM baseUI);

			// For use by diags (such as drive align) that need to set the moon
			// period without changing the DUT period.
			//    moonPeriod - moon period in seconds
			// No bounds checking is performed.
			void SetMoonPeriod(const UTL::PinML &pins, FloatM moonPeriod);

			// Differential pin mode.  Depending on the hardware type (instrument),
			// only certain pins can be configured as differential.  For example, on
			// MP1, only the last 2 pins on each PE can be differential.
			// Legal values for Mode are:
			// DIGITAL_DIFF_NONE
			// DIGITAL_DIFF_INPUT
			// DIGITAL_DIFF_OUTPUT
			// DIGITAL_DIFF_BIDIRECT
			void SetDifferentialMode(const PinML& Pins, const DigitalDiffModeM& Mode);
			
			// Slot-to-Slot cal
			void S2SInit      ( const UTL::PinML &pins); // per cage
			void S2SSetupForTest(const UTL::PinML &pins,  bool isCalMode); // per cage
      void S2SLoadPattern(const UTL::PinML &pins);
			BoolM1D S2SCheckCal ( const UTL::PinML &pins, const BoolM1D& SimulatedValue); // per slot
			DiagS2SInfoStruct  S2SSetupAndGetStartStopPt_Ref(const UTL::PinML &pins, const DiagS2SInfoStruct simVal); // per slot
			DiagS2SInfoStruct  S2SSetupAndGetStartStopPt(const UTL::PinML &pins, const DiagS2SInfoStruct simVal); // per slot
			void S2SSetupFinal_Ref(const UTL::PinML &pins); //per slot
			void S2SSetEdgeStart(const UTL::PinML &pins, unsigned int offset, unsigned int width);// per slot
			void S2SSetupPatternStart(const UTL::PinML &pins, unsigned int startAddr); //Per Cage
			void S2SPostSetupPatternStart(const UTL::PinML &pins, unsigned int startAddr); //Per Cage
			void S2SSetupPatternStop(const UTL::PinML &pins); //Per Cage
			void S2SPostSetupPatternStop(const UTL::PinML &pins); //Per Cage
			void S2SSaveCal(const UTL::PinML &pins, DiagS2SSaveCalInfoStruct CalVal); //per slot
			void S2SCleanUp   ( const UTL::PinML &pins); //per cage

			// Behaves just like the apps version of CalibrateFixture, except this
			// allows an absolute pathname for the cal file.  Relative pathnames
			// will not work reliably, because of the behavior of StringS
			// UTLCalibration::GetCalFilePath() .
			static TMResultM DcvCalibrateFixture(const PinML& Pins,
					const std::string &PathName, const std::string &FileName, const bool LoadFromFile);

	};
}

