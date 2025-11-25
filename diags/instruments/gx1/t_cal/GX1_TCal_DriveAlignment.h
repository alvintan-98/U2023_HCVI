#pragma once

/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"
#include "utl_PinML.h"                            // for utl_IPinML
#include "core/testerbus/hwaccess/HWContext.h"	  // for HWContext and Register

class DriveSearchStep;
enum PWR_MODE {SS=0, HS, HV, nPwrModes };			// SuperSpeed, Hi-Speed, Hi-Voltage

class GX1_TCal_DriveAlignment : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void CalibrateFingerBoard(const utl_IPinML& iPins,UTL::FloatM1D &vihReqM1D,UTL::FloatM1D &vilReqM1D, UTL::FloatM1D &vttReq);
	virtual void FindDDsOffset(const utl_IPinML& Pins, int &bestDDsOffset, int ChanToTest);
	virtual void CalibrateSkewInSuperSpeed(const utl_IPinML& Pins, UTL::FloatS1D& skewSS);
	virtual void ReCalibrateSkewInSuperSpeed(const utl_IPinML& Pins, UTL::FloatS1D& reSkewSS);
	virtual void CalibrateGrpSkew(const utl_IPinML& Pins, UTL::FloatS1D& skewGrp, bool isEdgePolLo, PWR_MODE pwrMode);
	virtual void setupChars(int ddsOffset);
	virtual void ProcessData(const utl_IPinML& Pins, int slot, UTL::FloatS1D& skewSS,UTL::FloatS1D&  reSkewSS,
				 UTL::FloatS1D& skewGrpRise, UTL::FloatS1D& skewGrpFall,
				 UTL::FloatS1D& skewGrpRiseHV, UTL::FloatS1D& skewGrpFallHV,
				 UTL::FloatS1D& skewGrpRiseSS, UTL::FloatS1D& skewGrpFallSS);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);

 	enum FBC_CAL_VAL_TYPE {HS_1_5V=0, HS_3_0V, nTypesFBC_CalValTypes}; 
 
private:
	bool m_isVrfMode;

  // the following vars are used when in Vrf mode
  struct DepaDataPerModePerPin{ // per mode per pin
  double driveEarliest; //  Earliest measurement of the transition
  double driveLatest; // Earliest measurement of the transition
  };
 // keep track of the Depa data per slot and Chan. This data will be used later on by the Compare task to print the OTA
  map<int, DepaDataPerModePerPin>  DepaDataMapPerModePerPin;

  struct DepaData{ // per slot
    double driveMean; //Drive Mean
    double driveEPA; //Drive EPA
    double driveEarliestMin; //  Minimum measurement of the transition
    double driveLatestMax; // Maximum measurement of the transition
    double driveEarliestMinChan; //  Minimum measurement of the transition
    double driveLatestMaxChan; // Maximum measurement of the transition

    double driveMean_HV; //Drive Mean HV
    double driveEPA_HV; //Drive EPA HV
    double driveEarliestMin_HV; //  chan Minimum measurement of the transition
    double driveLatestMax_HV; // Chan Maximum measurement of the transition
    double driveEarliestMin_HVChan; //  chan Minimum measurement of the transition
    double driveLatestMax_HVChan; // Chan Maximum measurement of the transition
  };
 // keep track of the Depa data (for normal drive, clock, Vtt)  per slot. This data will be used later on by the Compare task to print the OTA
  map<int, DepaData>  DepaDataMap;

 // keep track of the Depa data (for normal drive, clock, Vtt)  per Head. This data will be used later on by the Compare task to print the OTA
  DepaData  DepaDataMap_Head;

 // keep track of the Depa data (for normal drive and clock only) per Head. This data will be used later on by the Compare task to print the OTA
  DepaData  DepaDataMap_ClkNorm_Head;

  struct dataSkew{
    double meas;
    int chan;
    int num;
  };

	//Map to store the skew, indexed by slot number
	typedef std::map <int, dataSkew> SkewMap; 


//*************************************************************************
// GX1_TCal_PhaseAdjust()
//   - Adjusts the Drive markers on each board to align with the phase of DDSCLK.
//   - The adjustment is the same for every channel on the board.
//   - No result is returned.
//	 - Must be called exactly once before any call to GX1_TCal_DriveSearch()
//
// Parameters
//   - iPins        : pins to be searched
//   - HWC          : the hardware context whose content refers to ONLY those pins over which the pattern is to be burst
//   			  	  I.e., iPins is a subset (in fact, a slice) of HWC
// All const parameters plus HWC are inputs.
// result is the output.
// This routine MUST be called from the global setup in the Cal Task
// where iPins will reflects *all* the pins for the entire task.

bool GX1_TCal_PhaseAdjust(
		const utl_IPinML            &iPins, 
		      LTXC::Core::HWContext &HWC,
    UTL::FloatS2D	theFBC_CalVal, int fbcCalValType );

//*************************************************************************
// GX1_TCal_DriveSearch()
//   - Finds the hotzone of one given FB slice using binary search;
//     then gets the per-pin values using linear search.
//   - Replaces the prototype, HybridSearch(), in previous GX1 timing cal code.
//
// Parameters
//   - iPins        : pins to be searched
//   - HWC          : the hardware context whose content refers to ONLY those pins over which the pattern is to be burst
//   			  	  I.e., iPins is a subset (in fact, a slice) of HWC
//   - thePattern   : which pattern is to be burst 
//   - sliceIndex   : which FB slice of that pattern is burst
//   - edgePolarity : 1 == rising edge (EH, EH2)
//                    0 == falling edge (EL, EL2)
//   - result       : per-pin values
// All const parameters plus HWC are inputs.
// result is the output.

bool GX1_TCal_DriveSearch(
		const utl_IPinML            &iPins, 
		      LTXC::Core::HWContext &HWC,
		const std::string            thePattern, 
		const int                    sliceIndex, 
		const bool                   edgePolarity,
		const int                    theDriveMode,
		      UTL::FloatS1D         &result
		);
// NOTE_LEW - sliceIndex and edgePolarity can be switched here, disagreeing with the .cpp file
// and you won't see the error until load time!


//*************************************************************************
// GX1_TCal_CheckForTCalFBs()
//		Checks that all GX1s have a Timing Cal Finger Board
//		returns true if so
//
// Parameters
//   - theSlice     : pins to be searched
// All parameters are const inputs.

  ///bool GX1_TCal_CheckForTCalFBs(const utl_IPinML &theSlice);


//*************************************************************************
// GX1_TCal_SetupChars()
//	setup the linearStep param for the searches
//
// Parameters
//   - LinearSearch step    

void GX1_TCal_SetupChars(int lnStep, int addToStartStopLinearSearch, bool enableStepLog, bool enableSpreadLog, int ddsOffset);


  LTXC::DCVAPI::DiagStatus RunCompare(const utl_IPinML& iPins, int slot, UTL::FloatS1D& skewGrpRise );

#define VTT_LSB_EXACT		(double) 112.9e-6	// Volts; Do *not* use the XDB file.
#define VTT_OFFSET_EXACT	(double) 1.4		// Volts; must be added to the search results before returning

//*************************************************************************
// GX1_TCal_FB_Compare_Levels_Search()
//	Finds the hotzone per board using binary search across all comparators.
//	Then gets the per-node values using linear search.
//	The stimulus is a (calibrated) Vtt setting of the 16 instrument's channels
//	on each FB node.
//	The response is the resulting fail counter value on each node. 
//	The search is done across the Vtt 2 different ranges with 2 different
//	power modes for a total of 4 cases.
//
//	No pattern is required.  The DDSCLK alone (running at 12.5 MHz)
//	is used to trigger the FB's fail counters 4095 times.
//
// Parameters
//   - iPins     : in : pins to be searched
//   The hotzone is per board.
//   However, for levels, we could one for the entire test head, yes? TODO
//   I believe the drawback to this is if there's an error on one board in which case
//   we can skip that board but still do the others in the same run.
//
//   - FBC_Values :out: per-node Finger Board Comparator Levels,
//   				  4 for each of 12 FB nodes on each slot:
//   				[0] - High Speed, 1.5V swing 
//   				[1] - High Speed, 3.0V swing (used for phase adjustment) 
//   				[2] - High Voltage, 1.5V swing 
//   				[3] - High Voltage, 3.0V swing 
//   	The size of this S2D is [12 x nBoards] x [4].
//   	Every 16 channels gets the same set of 4 FBC levels offsets.
//   	Note: the range of the swing is always done starting at 0.0V.
//  
// 		- numOfPinsToGrpForParallel. This is the number of pins in a group that will run in parallel.
//           Valid numbers are: 192, 64, 48, 32, 16
//    -isVref, if it is in Vref mode
//    -enableSpreadLog, in debug mode.
//

bool GX1_TCal_FB_Compare_Levels_Search(
		const utl_IPinML		&iPins, 
		      UTL::FloatS2D		&FBC_Values,
    int           numOfPinsToGrpForParallel, 
    bool isVref,
    bool enableStepLog
		);

};

