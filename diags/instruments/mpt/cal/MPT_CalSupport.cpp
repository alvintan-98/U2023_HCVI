/*************************************************************************\
* (c) Copyright 2013-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
// Module:  MptPpmuCalSupport.cpp
//
// Purpose: support functions for MPT ppmu cal
//
// History:
//          20130111 -nbg-  Created.
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>

#include "cal/MPT_CalSupport.h"
#include "../common/MptPpmuTestSupport.h"
#include "UnisonDiagnosticDrivers.h"
#include "support_lib/port_support/PortRsrcIter.h"

#include "libdiags/polyFitCal/polyFitCal.h"
#include "utl_PinML.h"               // for utl_IPinML
#include "../common/MPTDiagUtil.h"
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h" 

using namespace LTXC;

namespace {

void checkCoefficients(Core::Resource &rsrc,
  std::string calName,
	MP1::MP1ArrayOfInt &iarray)
{
     // Check coefficients for overflow.
     unsigned const maxGain = 65535;
     unsigned const minGain = 0;
     int const maxCoeff =  32767;   // C0, C2, C3
     int const minCoeff = -32768;
     Cosmos::ArrayOfInt const &intArray = iarray.getArray();
     unsigned const numCoeffs = iarray.getNumCoefficients();

     {
       int slot = rsrc.getSlotId();
       {
         int chan = rsrc.getInstrRelativeId();
         for (unsigned i=0; i < numCoeffs; ++i) {
           int value = intArray[i];
           if (i == 1) {
                // C1 is gain, must be a positive number.
                if ((value > maxGain) || (value < minGain)) {
                    std::ostringstream msg;
                    msg << "checkCoefficients: " 
                        << calName << ": Math overflow converting coefficient C" << i
                        << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                        << " for slot " << slot << ", chan " << chan;
                    // 100% is the threshold between warning and datalog
                    // failure for offset and gain (C0 and C1).
                    if ((value > maxGain) || (value < 0))
                      DCV::GenericDlog::DLogFailMessage(slot, chan, 998, msg.str().c_str(), "");
                }
           }
           else {  // C0, C2, C3
                if ((value > maxCoeff) || (value < minCoeff)) {
                    std::ostringstream msg;
                    msg << "checkCoefficients: " 
                        << calName << ": Math overflow converting coefficient C" << i
                        << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                        << " for slot " << slot << ", chan " << chan;
                    int maxexpr = maxCoeff;
                    int minexpr = minCoeff ;
										// 100% is the threshold between warning and datalog
										// failure for offset and gain (C0 and C1).  150% is the
										// fail threshold for C2 and C3.
										if (i >= 2) {
											// Temporary expressions are used here, because the
											// minexpr produced a very strange number when it was
											// all lumped into a single expr in the if stmt.
											maxexpr = static_cast<double>(maxCoeff)*1.5;
											minexpr = static_cast<double>(minCoeff)*1.5;
										}
                    if ((value > maxexpr) || (value < minexpr))
                      DCV::GenericDlog::DLogFailMessage(slot, chan, 999, msg.str().c_str(), "");
                    else
                      DCV::GenericDlog::DLogTestMessage(1, msg.str().c_str());
                }
           }
         }  // for i
       }  // for rItr
     }  // for sItr
}

  // Given a slot and channel number, return a testerbus resource name of the
  // form "Slot17.DP_1_D0".  The string name can be used to obtain an actual
  // testerbus resource.
  std::string const getRsrcName(int slot, int chan)
  {
    std::string const chanStr[] = {
      "D0", "D1", "D2", "D3", "D4", "D5", "D6", "D7", "D8", "D9", "CP", "CN"};
    ostringstream buff;
    unsigned const portNum = (chan) / 12;  // 0 - 6
    buff << "Slot" << slot << ".DP_" << portNum << "_"
      << chanStr[(chan) % 12];

    return buff.str();
  }
}

namespace DCV{

const int CALFACTOR_OFFSET_INDEX = 0;
const int CALFACTOR_GAIN_INDEX = 1;
const int MIN_NUM_OVERLAP_BITS = 0;
const int MAX_NUM_OVERLAP_BITS = 40;
const int MIN_NUM_OVERLAP_BITS_VRF = -2;
const int MAX_NUM_OVERLAP_BITS_VRF = 2;
const int OVERLAP_DAC_SET_SIZE = 3; // each set of overlap dac data is 3 points
const double MIN_DAC_LSB_VAL = 0.000001;

// Define test ID numbers here (for non-autoincrement cases).
const int testID_OverlapBits      = 9000;
const int testID_OverlapBitsCal   = 9100;
const int testID_OverlapBitsMeas  = 9150;
const int testID_OverlapBitsLimit = 9200;
int const EXPECT_OVERLAP_BITS = ((MAX_NUM_OVERLAP_BITS - MIN_NUM_OVERLAP_BITS)/2) + MIN_NUM_OVERLAP_BITS;
int const EXPECT_OVERLAP_BITS_VRF = 0;

// Coefficients (C2 and C3)
int const COEFF_C0 = 0;
int const COEFF_C1 = 1;
int const COEFF_C2 = 2;
int const COEFF_C3 = 3;

typedef std::vector<LTXC::MP1::MP1BoardCalData *> CalDataList;

MptCalfactorBase::MptCalfactorBase(){
   slotFlag.assign(MAX_NUM_MP1, false);
}
MptCalfactorBaseMix::MptCalfactorBaseMix(){
   slotFlag.assign(MAX_NUM_MP1, false);
}
MptADCTransferCalfactors::MptADCTransferCalfactors(int adcRange){
   SetRange(adcRange);
}
MptPpmuMICalfactors::MptPpmuMICalfactors(int range){
   SetRange(range);
}
MptPpmuFICalfactors::MptPpmuFICalfactors(int range, int IsrcIsnkSelect = 0){
   SetRange(range);
   SetIsrcIsnkSelect(IsrcIsnkSelect);

   // Mark the unused FI ranges as inactive to avoid false cal expired
   // warnings.
   Core::Resource rsrc("MP1");
   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(sItr.getSlotId()));
     if (instr) {
       int previousCalMode =
       MP1::MP1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::PREVIOUS_CALMODE).getCalMode();
       MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
       for (int rng = MP1::RANGEI_4_uA; rng <= MP1::RANGEI_400_uA; ++rng) {
         caldata.ppmu.fisrc.accessElement()[rng].markForUpdate(Core::CalData::Element::Inactive);
         caldata.ppmu.fisnk.accessElement()[rng].markForUpdate(Core::CalData::Element::Inactive);
       }
       {
         // Restore previous calMode.
         MP1::MP1BoardCalData &caldataRestore(MP1::MP1BoardCalData::reference(instr->getInstrInfo(), previousCalMode));
         (void) caldataRestore;  // suppress compiler warnings about unused variables.
       }
     }
     else {
       std::stringstream detail;
       detail << "Slot = " << sItr.getSlotId() << ", file = " << __FILE__ << ", line = " << __LINE__;
       COSMOS_THROW(Cosmos::RuntimeError,
           "Core::Instrument object not found", detail.str());
     }
   }
}
MptPpmuCVCalfactors::MptPpmuCVCalfactors(int region){
   SetRegion(region);
}
MptPpmuCICalfactors::MptPpmuCICalfactors(int range){
   SetRange(range);
}
//----------------------------------------------------
//----------------------------------------------------

void 
MptADCTransferCalfactors::SetRange(int adcRange){
   range = adcRange;
}
void 
MptPpmuMICalfactors::SetRange(int irange){
   range = irange;
}
void 
MptPpmuFICalfactors::SetRange(int irange){
   range = irange;
}
void 
MptPpmuFICalfactors::SetIsrcIsnkSelect(int IsrcIsnkSelect){
   isrcIsnkSelect = IsrcIsnkSelect;
}
void
MptPpmuCVCalfactors::SetRegion(int cvRegion){
   region = cvRegion;
}
void 
MptPpmuCICalfactors::SetRange(int irange){
   range = irange;
}

//----------------------------------------------------
//----------------------------------------------------
void
MptPpmuMVCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_PpmuMV_Cal);
}
void
MptPpmuFVCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_PpmuFV_Cal);
}
void
MptPpmuMICalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_PpmuMI_Cal, range);
}
void
MptPpmuFICalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_PpmuFI_Cal, range, isrcIsnkSelect);
}
void
MptPpmuCVCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_PpmuCV_Cal, region);
}
void
MptPpmuCICalfactors::MptInitCal(utl_IPinML iPins){
}
void
MptDacCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_DAC_Cal);
}
void
MptBandGapCalfactors::MptInitCal(utl_IPinML iPins){
}
//Levels Cal 
void
MptLevelsVIHCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_LevelsVIH_Cal);
}
void
MptLevelsVILCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_LevelsVIL_Cal);
}
void
MptLevelsVTTCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_LevelsVTT_Cal);
}
void
MptLevelsANINCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_LevelsANIN_Cal);
}
void
MptLevelsCVCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_LevelsCV_Cal);
}
void
MptADCTransferCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_ADCTransfer_Cal, range);
}
void
MptResistorCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_Resistor_Cal);
}
void
MptImpedanceCalfactors::MptInitCal(utl_IPinML iPins){
   MptInitCalfactors(iPins, MPT_OutImp_Cal);
}

//----------------------------------------------------   
//----------------------------------------------------
bool
MptPpmuMVCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 defaultCoeffs.push_back(caldata.ppmu.mv.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.ppmu.mv.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs, false) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }

	 // The cal data class knows how to convert floating-point coefficients to
	 // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
	 // to check for "bad" coefficients, and what to do when that happens.
	 Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
	 //Cosmos::ArrayOfInt intArray = caldata.ppmu.getMvCoefficients(rsrc);
	 MP1::MP1ArrayOfInt intArray = caldata.ppmu.getMvCoefficients(rsrc);
	 checkCoefficients(rsrc, "PPMU MV", intArray);

	 //store coefficients to SW cal struct
	 Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 caldata.ppmu.mv.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.mv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      (*itr)->ppmu.mv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}
bool
MptPpmuFVCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
 
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 defaultCoeffs.push_back(caldata.ppmu.fv.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.ppmu.fv.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }
          
	 // The cal data class knows how to convert floating-point coefficients to
	 // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
	 // to check for "bad" coefficients, and what to do when that happens.
	 Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
	 MP1::MP1ArrayOfInt intArray = caldata.ppmu.getFvCoefficients(rsrc);
	 checkCoefficients(rsrc, "PPMU FV", intArray );

	 //store coefficients to SW cal struct
	 Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 //store final calfactors in SW cal struct
	 caldata.ppmu.fv.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.fv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      (*itr)->ppmu.fv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}
bool
MptPpmuMICalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 defaultCoeffs.push_back(caldata.ppmu.mi.getElement()[range][(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.ppmu.mi.getElement()[range][(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs, false) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }
	 // The cal data class knows how to convert floating-point coefficients to
	 // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
	 // to check for "bad" coefficients, and what to do when that happens.
	 for (int iRange = 0; iRange < MP1::RANGEI_MAX; ++iRange) {
		 Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
		 MP1::MP1ArrayOfInt intArray = caldata.ppmu.getMiCoefficients(rsrc, iRange);
		 ostringstream buff;
		 buff << "PPMU MI range " << iRange ;
		 checkCoefficients(rsrc, buff.str(), intArray );
	 }

	 //store coefficients to SW cal struct
	 Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 caldata.ppmu.mi.accessElement()[range][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.mi.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      (*itr)->ppmu.mi.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}	
bool
MptPpmuFICalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 if(isrcIsnkSelect == 0){
	 defaultCoeffs.push_back(caldata.ppmu.fisrc.getElement()[range][(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.ppmu.fisrc.getElement()[range][(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 }else{
	 defaultCoeffs.push_back(caldata.ppmu.fisnk.getElement()[range][(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.ppmu.fisnk.getElement()[range][(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 }
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }
	 //store coefficients to SW cal struct
	 Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
   Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
	 if(isrcIsnkSelect == 0) {
	    caldata.ppmu.fisrc.accessElement()[range][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

			// The cal data class knows how to convert floating-point coefficients to
			// 16-bit integers, as used by the MP1 hardware.  The diag code knows how
			// to check for "bad" coefficients, and what to do when that happens.
			for (int iRange = 0; iRange < MP1::RANGEI_MAX; ++iRange) {
				MP1::MP1ArrayOfInt intArray = caldata.ppmu.getFisrcCoefficients(rsrc, iRange);
				ostringstream buff;
				buff << "PPMU FIsrc range " << iRange ;
				checkCoefficients(rsrc, buff.str(), intArray );
			}
	 }
	 else {
	    caldata.ppmu.fisnk.accessElement()[range][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

			for (int iRange = 0; iRange < MP1::RANGEI_MAX; ++iRange) {
				MP1::MP1ArrayOfInt intArray = caldata.ppmu.getFisnkCoefficients(rsrc, iRange); 
				ostringstream buff;
				buff << "PPMU FIsnk range " << iRange ;
				checkCoefficients(rsrc, buff.str(), intArray );
			}

   }
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     if(isrcIsnkSelect == 0){
	LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.fisrc.getManagedRsrcs()); 
	LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
	(*itr)->ppmu.fisrc.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
     } else {
	LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.fisnk.getManagedRsrcs()); 
	LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
	(*itr)->ppmu.fisnk.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
     }
   }
   return true;
}	
bool
MptPpmuCVCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   CalDataList caldatas;
   //iterate through each pin stored in vector
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
         MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
         if (CalculateGainAndOffset((*it).meas1D, (*it).expect1D, coeffs1D) ) return false; // two point calibration
         Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
         //add default gain/offset values
         coeffs[CALFACTOR_OFFSET_INDEX] += caldata.ppmu.cv.getElement()[region][(*it).chNum].getD(CALFACTOR_OFFSET_INDEX);
         coeffs[CALFACTOR_GAIN_INDEX] *= caldata.ppmu.cv.getElement()[region][(*it).chNum].getD(CALFACTOR_GAIN_INDEX);

         // The cal data class knows how to convert floating-point coefficients to
         // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
         // to check for "bad" coefficients, and what to do when that happens.
         Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
         MP1::MP1ArrayOfInt intArray = caldata.ppmu.getCvCoefficients(rsrc);
         checkCoefficients(rsrc, "PPMU CV", intArray );

         //store coefficients to SW cal struct
         caldata.ppmu.cv.accessElement()[region][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

         if(slotFlag[(*it).slot] == false) {
            slotFlag[(*it).slot] = true;
            caldatas.push_back(&caldata);
         }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.cv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.cv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}
bool
MptPpmuCICalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   return true;
}
bool
MptDacCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   CalDataList caldatas;
   double lsb(0.0);
   double vOverlap(0.0);
   
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusDataMix>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 std::vector<int> numOverlapBitsVector;
         int const dataSize((*it).meas1D.size()); // total data size for this pin
         int const numSets(dataSize/MPT_MAX_DAC/OVERLAP_DAC_SET_SIZE); // number of overlab data sets for this pin

         int dataIdx(0);
         for (int dacIdx = 0; dacIdx < MPT_MAX_DAC; ++dacIdx) {
            int sumOfNumOverlapBits(0);
	    for(int setIdx = 0; setIdx < numSets; ++setIdx){
               // lsb = (meas2 - meas1) / (code2 - code1)
	       lsb = ((*it).meas1D[dataIdx+1] - (*it).meas1D[dataIdx]) / ((*it).expect1D[dataIdx+1] - (*it).expect1D[dataIdx]);
	       if(lsb < MIN_DAC_LSB_VAL) return false;
               // vOverlap = meas2 - meas3
	       vOverlap = (*it).meas1D[dataIdx+1] - (*it).meas1D[dataIdx+2];
               int const numOverlapBits(vOverlap / lsb);
	       sumOfNumOverlapBits += numOverlapBits;
               dataIdx += OVERLAP_DAC_SET_SIZE; // increment to the next set
	    }
            // calculate the average of the numOverlapBits and round up the nearest integer
            int const avgOfNumOverlapBits(sumOfNumOverlapBits / numSets + 0.5);
	    DCV::GenericDlog::DLog(
				   testID_OverlapBits,    //testINumber
				   (*it).slot,            //slot
				   (*it).chNum,           //channel
				   avgOfNumOverlapBits,   //value
				   EXPECT_OVERLAP_BITS,   //expected
				   MIN_NUM_OVERLAP_BITS,  //loLimit
				   MAX_NUM_OVERLAP_BITS,  //hiLimit
				   DCV::DLOG_SCALE_NONE,  //displayScaling
				   DCV::DLOG_UNIT_INT,    //baseUnit
				   "Num Overlap Bits"     //comment
				   );
            numOverlapBitsVector.push_back(avgOfNumOverlapBits);
         }

	 //store coefficients to SW cal struct
	 Cosmos::ConstArrayOfInt overlapBits(&numOverlapBitsVector[0], numOverlapBitsVector.size(), false); //take ownership of existing array.
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));

	 caldata.factoryCal.dacOverlap.accessElement()[(*it).chNum].setIArray(overlapBits); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->factoryCal.dacOverlap.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->factoryCal.dacOverlap.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}

bool
MptDacCalfactors::MptDacOverlapVerify(){
   CalDataList caldatas;
   double lsb(0.0);
   double vOverlap(0.0);
   
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusDataMix>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 std::vector<int> numOverlapBitsVector;
         int const dataSize((*it).meas1D.size()); // total data size for this pin
         int const numSets(dataSize/MPT_MAX_DAC/OVERLAP_DAC_SET_SIZE); // number of overlab data sets for this pin
         int const channel((*it).chNum);
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
         MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo())); 
         int dacOverCalData[MPT_MAX_DAC] = {
           calData.factoryCal.dacOverlap.getElement()[channel].getI(MP1::DAC_F0),
           calData.factoryCal.dacOverlap.getElement()[channel].getI(MP1::DAC_F1),
           calData.factoryCal.dacOverlap.getElement()[channel].getI(MP1::DAC_F2)};

         int dataIdx(0);
         for (int dacIdx = 0; dacIdx < MPT_MAX_DAC; ++dacIdx) {
            int sumOfNumOverlapBits(0);
            int const dacOverCalVal(dacOverCalData[dacIdx]);
	    for(int setIdx = 0; setIdx < numSets; ++setIdx){
               // lsb = (meas2 - meas1) / (code2 - code1)
	       lsb = ((*it).meas1D[dataIdx+1] - (*it).meas1D[dataIdx]) / ((*it).expect1D[dataIdx+1] - (*it).expect1D[dataIdx]);
	       if(lsb < MIN_DAC_LSB_VAL) return false;
               // vOverlap = meas2 - meas3
	       vOverlap = (*it).meas1D[dataIdx+1] - (*it).meas1D[dataIdx+2];
               int const numOverlapBits(vOverlap / lsb);
	       sumOfNumOverlapBits += numOverlapBits;
               dataIdx += OVERLAP_DAC_SET_SIZE; // increment to the next set
	    }
            // calculate the average of the numOverlapBits and round up the nearest integer
            int const avgOfNumOverlapBits(sumOfNumOverlapBits / numSets + 0.5);
	    DCV::GenericDlog::DLog(
				   testID_OverlapBitsCal,               //testINumber
				   (*it).slot,                          //slot
				   (*it).chNum,                         //channel
				   dacOverCalVal,                       //value
				   EXPECT_OVERLAP_BITS,                 //expected
				   MIN_NUM_OVERLAP_BITS,                //loLimit
				   MAX_NUM_OVERLAP_BITS,                //hiLimit
				   DCV::DLOG_SCALE_NONE,                //displayScaling
				   DCV::DLOG_UNIT_INT,                  //baseUnit
				   "Cal File Num Overlap Bits"          //comment
				   );
	    DCV::GenericDlog::DLog(
				   testID_OverlapBitsMeas,              //testINumber
				   (*it).slot,                          //slot
				   (*it).chNum,                         //channel
				   avgOfNumOverlapBits,                 //value
				   EXPECT_OVERLAP_BITS,                 //expected
				   MIN_NUM_OVERLAP_BITS,                //loLimit
				   MAX_NUM_OVERLAP_BITS,                //hiLimit
				   DCV::DLOG_SCALE_NONE,                //displayScaling
				   DCV::DLOG_UNIT_INT,                  //baseUnit
				   "Measured Num Overlap Bits"          //comment
				   );
	    DCV::GenericDlog::DLog(
				   testID_OverlapBitsLimit,              //testINumber
				   (*it).slot,                          //slot
				   (*it).chNum,                         //channel
				   (dacOverCalVal-avgOfNumOverlapBits), //value
				   EXPECT_OVERLAP_BITS_VRF,             //expected
				   MIN_NUM_OVERLAP_BITS_VRF,            //loLimit
				   MAX_NUM_OVERLAP_BITS_VRF,            //hiLimit
				   DCV::DLOG_SCALE_NONE,                //displayScaling
				   DCV::DLOG_UNIT_INT,                  //baseUnit
				   "Verified Num Overlap Bits"          //comment
				   );
         }
      }
   }
   return true;
}

bool
MptBandGapCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   return true;
}

//----------------------levels cal ------------------------------------------------

// VIH
bool
MptLevelsVIHCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 defaultCoeffs.push_back(caldata.levels.dvh.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.levels.dvh.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }
	 //store coefficients to SW cal struct

	 // The cal data class knows how to convert floating-point coefficients to
	 // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
	 // to check for "bad" coefficients, and what to do when that happens.
	 Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
	 MP1::MP1ArrayOfInt intArray = caldata.levels.getDvhCoefficients(rsrc);
	 checkCoefficients(rsrc, "Levels DVH", intArray );

	 Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 caldata.levels.dvh.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvh.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvh.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}

//VIL

bool
MptLevelsVILCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 defaultCoeffs.push_back(caldata.levels.dvl.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.levels.dvl.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }

	 // The cal data class knows how to convert floating-point coefficients to
	 // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
	 // to check for "bad" coefficients, and what to do when that happens.
	 Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
	 MP1::MP1ArrayOfInt intArray = caldata.levels.getDvlCoefficients(rsrc);
	 checkCoefficients(rsrc, "Levels DVL", intArray );

	 //store coefficients to SW cal struct
	 Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 caldata.levels.dvl.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvl.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvl.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}

// VTT

bool
MptLevelsVTTCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 defaultCoeffs.push_back(caldata.levels.vtt.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.levels.vtt.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }
	 //store coefficients to SW cal struct

	 // The cal data class knows how to convert floating-point coefficients to
	 // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
	 // to check for "bad" coefficients, and what to do when that happens.
	 Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
	 MP1::MP1ArrayOfInt intArray = caldata.levels.getVttCoefficients(rsrc);
	 checkCoefficients(rsrc, "Levels VTT", intArray );

	 Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 caldata.levels.vtt.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.vtt.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.vtt.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}

//ANIN
//////////////////////////////////////
bool
MptLevelsANINCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   CalDataList caldatas;


   //iterate through each pin stored in vector
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
      if ((*it).isPass) { //if pin passed then calculate coefficients 
         if (CalculateGainAndOffset((*it).expect1D, (*it).meas1D, coeffs1D)) // two point calibration
            return false;

         //store coefficients to SW cal struct
         Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
         Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
         MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
         caldata.levels.analogIn.accessElement().setDArray(coeffs); //write calfactor to SW cal struct per channel
         if(slotFlag[(*it).slot] == false) {
            slotFlag[(*it).slot] = true;
            caldatas.push_back(&caldata);
         }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.analogIn.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.analogIn.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return true;
}

////////////////////////////

bool
MptLevelsCVCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   std::vector<double> coeffs1D;
   std::vector<double> defaultCoeffs;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 defaultCoeffs.clear();
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //get default gain/offset values
	 defaultCoeffs.push_back(caldata.levels.cv.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
	 defaultCoeffs.push_back(caldata.levels.cv.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
	 //calculate 3rd order polynomial calfactors
 	 if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs, true) )  return false;
         if (clearCoeffs_C2_C3) {
            if (coeffs1D.size() > COEFF_C2)
               coeffs1D[COEFF_C2] = 0.0;
            if (coeffs1D.size() > COEFF_C3)
               coeffs1D[COEFF_C3] = 0.0;
         }
	 //store coefficients to SW cal struct

	 // The cal data class knows how to convert floating-point coefficients to
	 // 16-bit integers, as used by the MP1 hardware.  The diag code knows how
	 // to check for "bad" coefficients, and what to do when that happens.
	 Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
	 MP1::MP1ArrayOfInt intArray = caldata.levels.getCvCoefficients(rsrc);
	 checkCoefficients(rsrc, "Levels CV", intArray );

	 Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 caldata.levels.cv.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.cv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.cv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return true;
}

bool
MptADCTransferCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{//range(V vs I ADC gainfactor)
   std::vector<double> coeffs1D;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 if (CalculateGainAndOffset((*it).expect1D,(*it).meas1D, coeffs1D) ) return false; // two point calibration
	 //store coefficients to SW cal struct
	 Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 int portNum = (*it).chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	 coeffs[CALFACTOR_OFFSET_INDEX] += caldata.adcTransfer.adc.getElement()[range][portNum].getD(CALFACTOR_OFFSET_INDEX);
         coeffs[CALFACTOR_GAIN_INDEX] *= caldata.adcTransfer.adc.getElement()[range][portNum].getD(CALFACTOR_GAIN_INDEX);
	 caldata.adcTransfer.adc.accessElement()[range][portNum].setDArray(coeffs);
	 if(slotFlag[(*it).slot] == false) {
	    slotFlag[(*it).slot] = true;
	    caldatas.push_back(&caldata);
	 }
      }
   }
   //this is a SW cal and does not get written to HW
   return true;
}
bool
MptResistorCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   CalDataList caldatas;
   int calResIdx = 0;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass & ((*it).meas1D.size() == TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX) ){ //if pin passed and contains all resistor values then store
	 for(calResIdx = TornadoDcvUtil::CAL_RESISTOR_MIN_INDEX; calResIdx < TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX; calResIdx++){
	    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	    MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	    
	    Cosmos::ConstArrayOfDouble coeffs(&(*it).meas1D[0], (*it).meas1D.size(), false); 
	    caldata.adcTransfer.resistor.accessElement()[calResIdx].setD((*it).meas1D[calResIdx]);
	    
	    if(slotFlag[(*it).slot] == false) {
	       slotFlag[(*it).slot] = true;
	       caldatas.push_back(&caldata);
	    }
	 }
      }
   }
   return true;
}
bool MptImpedanceCalfactors::MptCalcAndStoreCal(bool clearCoeffs_C2_C3)
{
   for (std::vector<PinInfoStatusDataMix>::iterator  it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
      if ((*it).isPass){ //if pin passed then calculate coefficients 
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 caldata.factoryCal.impedance.accessElement()[(*it).chNum].setD((double)((*it).expect1D[0])); //write calfactor to SW cal struct per channel
	      }
   }
	  return true;
}
//----------------------------------------------------   
//--------- Calibration Structure Initialization -----

void
MptInitCalfactors(utl_IPinML iPins, MPT_CalSelect cal_select, int range, int select)
{

   double valDefault = 0;
   unsigned int valDefaultI = 0x0;
   Cosmos::ArrayOfDouble valDefaultArr;
   Cosmos::ArrayOfDouble driveDefaultArray;
   Cosmos::ArrayOfDouble driveSkewDefaultArray;
   Cosmos::ArrayOfDouble enableDefaultArray;
   Cosmos::ArrayOfDouble compareDefaultArray;
   Cosmos::ArrayOfInt valDefaultIntArr;
   Core::HWContext hwc;
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   bool gotDefault = false;

   for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
      MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(slotItr.currInstrInfo())));
      
      bool adcDone[LTXC::MAX_PORT_PER_BOARD_MP1] = {false};
      bool aninDone = false;
      bool resDone = false;

      if(!gotDefault){
	 switch (cal_select) { //get default calfactors
	 case MPT_DAC_Cal:
	     valDefaultIntArr = calData.factoryCal.dacOverlap.getDefault();
	     break;
	 case MPT_PpmuMV_Cal:
	    valDefaultArr = calData.ppmu.mv.getDefault(); //get default calfactor value
	    break;
	 case MPT_PpmuFV_Cal:
	    valDefaultArr = calData.ppmu.fv.getDefault(); //get default calfactor value
	    break;
	 case MPT_PpmuMI_Cal:
	    calData.ppmu.mi.selectDefault(range);
	    valDefaultArr = calData.ppmu.mi.getDefault(); //get default calfactor value
	    break;
	 case MPT_PpmuFI_Cal:
	    if(select == 0){
	       calData.ppmu.fisrc.selectDefault(range);
	       valDefaultArr = calData.ppmu.fisrc.getDefault(); //get default calfactor value
	    }else{
	       calData.ppmu.fisnk.selectDefault(range);
	       valDefaultArr = calData.ppmu.fisnk.getDefault(); //get default calfactor value
	    }
	    break;
	 case MPT_PpmuCV_Cal:
	    calData.ppmu.cv.selectDefault(range);
	    valDefaultArr = calData.ppmu.cv.getDefault(); //get default calfactor value
	    break;
	 case MPT_VernierSpan_Cal:
	     //__FIX_ME__ is default the same for all pin verniers??
	     valDefault = calData.timing.vernierSpan.drive.getDefault();
//	     valDefault = calData.timing.vernierSpan.enable.getDefault();
//	     valDefault = calData.timing.vernierSpan.compare.getDefault();
	     valDefaultI = calData.timing.vernierSpanDac.tMaxDac.getDefault();
	     break;
	 case MPT_ClkVern_Cal:
	     //__FIX_ME__ is default the same for all clock verniers??
	     valDefaultArr = calData.timing.clockVernier.tx.getDefault();
	     break;
	 case MPT_ClockDivider_Cal:
	     //__FIX_ME__ is default the same for all clock verniers??
	     valDefault = calData.timing.clockDivOffset.tx.getDefault();
	     break;
	 case MPT_BitCellTxVern0_533MHz_Cal:
	 case MPT_BitCellTxVern0_640MHz_Cal:
	 case MPT_BitCellTxVern0_800MHz_Cal:
	 case MPT_BitCellTxVern0_1066MHz_Cal:
	     valDefaultArr = calData.timing.bitCellVern0.tx.getDefault();
	     break;
	 case MPT_BitCellRxVern0_533MHz_Cal:
	 case MPT_BitCellRxVern0_640MHz_Cal:
	 case MPT_BitCellRxVern0_800MHz_Cal:
	 case MPT_BitCellRxVern0_1066MHz_Cal:
	     valDefaultArr = calData.timing.bitCellVern0.rx.getDefault();
	     break;
	 case MPT_BitCellTxPhaserMod_533MHz_Cal:
	 case MPT_BitCellTxPhaserMod_640MHz_Cal:
	 case MPT_BitCellTxPhaserMod_800MHz_Cal:
	 case MPT_BitCellTxPhaserMod_1066MHz_Cal:
	     valDefaultArr = calData.timing.bitCellPhaserMod.tx.getDefault();
	     break;
	 case MPT_BitCellRxPhaserMod_533MHz_Cal:
	 case MPT_BitCellRxPhaserMod_640MHz_Cal:
	 case MPT_BitCellRxPhaserMod_800MHz_Cal:
	 case MPT_BitCellRxPhaserMod_1066MHz_Cal:
	     valDefaultArr = calData.timing.bitCellPhaserMod.rx.getDefault();
	     break;
	 case MPT_DrivePinDeskew_Cal:
	     driveSkewDefaultArray = calData.timing.deskew.driveLvlSwing.getDefault();
	     valDefault = calData.timing.deskew.drive.getDefault();
	     break;
	 case MPT_DrivePortDeskew_Cal:
	     valDefault = calData.timing.deskew.drivePort.getDefault();
	     break;
	 case MPT_EnablePinDeskew_Cal:
	     valDefault = calData.timing.deskew.enable.getDefault();
	     break;
	 case MPT_ComparePinDeskew_Cal:
	     valDefault = calData.timing.deskew.compare.getDefault();
	     break;
	 case MPT_ComparePortDeskew_Cal:
	     valDefault = calData.timing.deskew.comparePort.getDefault();
	     break;
	 case MPT_LevelsVIH_Cal:
	    valDefaultArr = calData.levels.dvh.getDefault(); //get default calfactor value
	    break;
	 case MPT_LevelsVIL_Cal:
	    valDefaultArr = calData.levels.dvl.getDefault(); //get default calfactor value
	    break;
	 case MPT_LevelsVTT_Cal:
	    valDefaultArr = calData.levels.vtt.getDefault(); //get default calfactor value
	    break;
	 case MPT_LevelsANIN_Cal:
	    valDefaultArr = calData.levels.analogIn.getDefault(); //get default calfactor value
	    break;
	 case MPT_LevelsCV_Cal:
	    valDefaultArr = calData.levels.cv.getDefault(); //get default calfactor value
	    break;
	 case MPT_ADCTransfer_Cal:
	    calData.adcTransfer.adc.selectDefault(range);
	    valDefaultArr = calData.adcTransfer.adc.getDefault(); //get default calfactor value
	    break;
	 case MPT_Resistor_Cal:
	    break;
	 case MPT_OutImp_Cal:
	    valDefault = calData.factoryCal.impedance.getDefault();
	    break;
	 case MPT_Pipeline_533MHz_Cal:
	 case MPT_Pipeline_640MHz_Cal:
	 case MPT_Pipeline_800MHz_Cal:
	 case MPT_Pipeline_1066MHz_Cal:
	     valDefaultIntArr = calData.timing.pipeStageAlign.txPhaseAlign.getDefault();
	    break;
	 case MPT_DriveCreep_Cal:
	    valDefault = calData.timing.driveCreepFactor.getDefault();
	    break;
	 default:
	    break;
	 }  //switch(cal_select)
	 gotDefault = true;
      }
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
         int channel = rItr.getInstrRelativeId();
	 int portNum = channel/LTXC::MAX_CHANNELS_PER_PORT_MP1;
   int DrivePort = (portNum * 2) ;// for drivePort
         switch (cal_select) { //per pin
         case MPT_DAC_Cal:
            calData.factoryCal.dacOverlap.accessElement()[channel].setIArray(valDefaultIntArr); //write default calfactor to SW cal struct per channel
            break;
         case MPT_PpmuMV_Cal:
            calData.ppmu.mv.accessElement()[channel].setDArray(valDefaultArr); //write default calfactor to SW cal struct per channel
            break;
         case MPT_PpmuFV_Cal:
            calData.ppmu.fv.accessElement()[channel].setDArray(valDefaultArr); //write default calfactor to SW cal struct per channel
            break;
         case MPT_PpmuMI_Cal:
            calData.ppmu.mi.accessElement()[range][channel].setDArray(valDefaultArr); //write to struct
            break;
         case MPT_PpmuFI_Cal:
	    if(select == 0)
	       calData.ppmu.fisrc.accessElement()[range][channel].setDArray(valDefaultArr); //write to struct
	    else
	       calData.ppmu.fisnk.accessElement()[range][channel].setDArray(valDefaultArr); //write to struct
            break;
         case MPT_PpmuCV_Cal:
            calData.ppmu.cv.accessElement()[range][channel].setDArray(valDefaultArr); //write to struct
            break;
//levels cal
	 case MPT_LevelsVIH_Cal:
	    calData.levels.dvh.accessElement()[channel].setDArray(valDefaultArr); //write to struct
	    break;

	 case MPT_LevelsVIL_Cal:
	    calData.levels.dvl.accessElement()[channel].setDArray(valDefaultArr); //write to struct	    
	    break;

	 case MPT_LevelsVTT_Cal:
	    calData.levels.vtt.accessElement()[channel].setDArray(valDefaultArr); //write to struct
	    break;

	 case MPT_LevelsANIN_Cal:
	    if(!aninDone) {
	       calData.levels.analogIn.accessElement().setDArray(valDefaultArr); //write to struct    
	       aninDone = true;
	    }
	    break;

	 case MPT_LevelsCV_Cal:
	    calData.levels.cv.accessElement()[channel].setDArray(valDefaultArr); //write to struct  
	    break;

	 case MPT_Comparator_Cal:
	    calData.levels.cv.accessElement()[channel].setDArray(valDefaultArr); //write to struct
	    break;

	 case MPT_ADCTransfer_Cal:
	    if(!adcDone[portNum]) {
	       calData.adcTransfer.adc.accessElement()[range][portNum].setDArray(valDefaultArr); //write to struct
	       adcDone[portNum] = true;
	    }
	    break;
 	 case MPT_Resistor_Cal: //5 resistors per slot
	    if(!resDone) {
	       int calResIdx = 0;
	       for(calResIdx = TornadoDcvUtil::CAL_RESISTOR_MIN_INDEX; calResIdx < TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX; calResIdx++){
	         calData.adcTransfer.resistor.accessElement()[calResIdx].setD(calData.adcTransfer.resistor.getDefault(calResIdx));//write to struct
	       }
	       resDone = true;
	    }
 	    break;
	 case MPT_OutImp_Cal:
            calData.factoryCal.impedance.accessElement()[channel].setD(valDefaultI); //write default calfactor to SW cal struct per channel
	    break;
//levels end

	 case MPT_VernierSpan_Cal:
	     // TODO:  Handle default for drive, enable, and compare individually??
	     calData.timing.vernierSpan.drive.accessElement()[channel].setD(valDefault);
	     calData.timing.vernierSpan.enable.accessElement()[channel].setD(valDefault);
	     calData.timing.vernierSpan.compare.accessElement()[channel].setD(valDefault);
	     calData.timing.vernierSpanDac.tMaxDac.accessElement()[portNum].setI(valDefaultI);
	     break;
	 case MPT_DrivePinDeskew_Cal:
	     calData.timing.deskew.driveLvlSwing.accessElement()[channel].setDArray(driveSkewDefaultArray);
	     calData.timing.deskew.drive.accessElement()[channel].setD(valDefault);
	     break;
	 case MPT_DrivePortDeskew_Cal:
	     //Both TX and ATX
	     calData.timing.deskew.drivePort.accessElement()[DrivePort].setD(valDefault);
	     calData.timing.deskew.drivePort.accessElement()[DrivePort+1].setD(valDefault);
	     break;
	 case MPT_EnablePinDeskew_Cal:
	     calData.timing.deskew.enable.accessElement()[channel].setD(valDefault);
	     break;
	 case MPT_ComparePinDeskew_Cal:
	     calData.timing.deskew.compare.accessElement()[channel].setD(valDefault);
	     break;
	 case MPT_ComparePortDeskew_Cal:
	     calData.timing.deskew.comparePort.accessElement()[portNum].setD(valDefault);
	     break;
	 case MPT_DriveCreep_Cal:
	     calData.timing.driveCreepFactor.accessElement().setD(valDefault);
	    break;
	 default:
	     break;
         }//end switch    
      } //end for(rItr)

      switch (cal_select) {
      case MPT_ClkVern_Cal:
      case MPT_ClockDivider_Cal:
	  {
	      //TREF is per board
	      calData.timing.clockVernier.tref.accessElement().setDArray(calData.timing.clockVernier.tref.getDefault()); //write to struct

	      for (PortRsrcIter pItr(*slotItr); !pItr.atEnd(); ++pItr) {
		  int portNum = pItr.getInstrRelativeId();
		  //__FIX_ME__ is default the same for all clock verniers??
		  if (cal_select == MPT_ClkVern_Cal)
		  {
		      calData.timing.clockVernier.tx.accessElement()[portNum].setDArray(valDefaultArr); //write to struct
		      calData.timing.clockVernier.atx.accessElement()[portNum].setDArray(valDefaultArr); //write to struct
		      calData.timing.clockVernier.rx.accessElement()[portNum].setDArray(valDefaultArr); //write to struct
		  }
		  else
		  {
		      calData.timing.clockDivOffset.tx.accessElement()[portNum].setDArray(valDefaultArr); //write to struct
		      calData.timing.clockDivOffset.atx.accessElement()[portNum].setDArray(valDefaultArr); //write to struct
		      calData.timing.clockDivOffset.rx.accessElement()[portNum].setDArray(valDefaultArr); //write to struct
		  }
	      } //end for(pItr)
	  }
	  break;
      case MPT_BitCellTxVern0_533MHz_Cal:
      case MPT_BitCellTxVern0_640MHz_Cal:
      case MPT_BitCellTxVern0_800MHz_Cal:
      case MPT_BitCellTxVern0_1066MHz_Cal:
      case MPT_BitCellTxPhaserMod_533MHz_Cal:
      case MPT_BitCellTxPhaserMod_640MHz_Cal:
      case MPT_BitCellTxPhaserMod_800MHz_Cal:
      case MPT_BitCellTxPhaserMod_1066MHz_Cal:
      case MPT_Pipeline_533MHz_Cal:
      case MPT_Pipeline_640MHz_Cal:
      case MPT_Pipeline_800MHz_Cal:
      case MPT_Pipeline_1066MHz_Cal:
	  //__FIX_ME__ is default the same for all frequencies??
	  {
	      //PhaserMod for TX is pins 0, 12, 24, 36, 48, 60, 69, 72, 81
	      //FPGA port                0   1   2   3   4   5   6   7   8
	      for (PortRsrcIter pItr(*slotItr); !pItr.atEnd(); ++pItr) {
		  Core::Resource tmpRsrc(*pItr);
		  int tmpChan = tmpRsrc.getFirstResourceItem().getInstrRelativeId();
		  int fpgaPortNum = tmpChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
		  if (fpgaPortNum == 6)
		      fpgaPortNum++;  //Special for port 6
		  switch (cal_select)
		  {
		  case MPT_BitCellTxVern0_533MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_533_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_640MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_640_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_800MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_800_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_1066MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_1066_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_533MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_533_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_640MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_640_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_800MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_800_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_1066MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_1066_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_Pipeline_533MHz_Cal:
		      calData.timing.pipeStageAlign.txPhaseAlign.accessElement()[MP1::FREQ_533_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.txDataAlign.accessElement()[MP1::FREQ_533_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  case MPT_Pipeline_640MHz_Cal:
		      calData.timing.pipeStageAlign.txPhaseAlign.accessElement()[MP1::FREQ_640_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.txDataAlign.accessElement()[MP1::FREQ_640_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  case MPT_Pipeline_800MHz_Cal:
		      calData.timing.pipeStageAlign.txPhaseAlign.accessElement()[MP1::FREQ_800_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.txDataAlign.accessElement()[MP1::FREQ_800_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  case MPT_Pipeline_1066MHz_Cal:
		      calData.timing.pipeStageAlign.txPhaseAlign.accessElement()[MP1::FREQ_1066_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.txDataAlign.accessElement()[MP1::FREQ_1066_MHz][fpgaPortNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  }
	      }  //port loop

	      //Loop over all ports updating the 'special' pin set 69 & 81 for TX
	      Core::Resource tmpTxRsrcGrp(*slotItr);
	      Core::Resource specialClockRsrcs("MP1_CLOCK_SPECIAL");
	      tmpTxRsrcGrp &= specialClockRsrcs;
	      for (PortRsrcIter pItr(tmpTxRsrcGrp); !pItr.atEnd(); ++pItr) {
		  Core::Resource tmpRsrc(*pItr);
		  int tmpChan = tmpRsrc.getInstrRelativeId();
		  int fpgaPortNum = pItr.getInstrRelativeId();

		  if ((fpgaPortNum == 5) && (tmpChan > 60))
		      fpgaPortNum = 6;  //Special for port 5
		  if ((fpgaPortNum == 6) && (tmpChan > 72))
		      fpgaPortNum = 8;  //Special for port 6

    		  switch (cal_select)
		  {
		  case MPT_BitCellTxVern0_533MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_533_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_640MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_640_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_800MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_800_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_1066MHz_Cal:
		      calData.timing.bitCellVern0.tx.accessElement()[MP1::FREQ_1066_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_533MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_533_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_640MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_640_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_800MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_800_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_1066MHz_Cal:
		      calData.timing.bitCellPhaserMod.tx.accessElement()[MP1::FREQ_1066_MHz][fpgaPortNum].setDArray(valDefaultArr); //write to struct
		      break;
		  }
	      }  //port loop

	      //PhaserMod for ATX is pins 10, 22, 34, 46, 58, 70, 82
	      //FPGA port                  0   1   2   3   4   5   6
	      for (PortRsrcIter pItr(*slotItr); !pItr.atEnd(); ++pItr) {
		  Core::Resource tmpRsrc(*pItr);
		  int tmpChan = tmpRsrc.getFirstResourceItem().getInstrRelativeId();
		  int portNum = tmpChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

    		  switch (cal_select)
		  {
		  case MPT_BitCellTxVern0_533MHz_Cal:
		      calData.timing.bitCellVern0.atx.accessElement()[MP1::FREQ_533_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_640MHz_Cal:
		      calData.timing.bitCellVern0.atx.accessElement()[MP1::FREQ_640_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_800MHz_Cal:
		      calData.timing.bitCellVern0.atx.accessElement()[MP1::FREQ_800_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxVern0_1066MHz_Cal:
		      calData.timing.bitCellVern0.atx.accessElement()[MP1::FREQ_1066_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_533MHz_Cal:
		      calData.timing.bitCellPhaserMod.atx.accessElement()[MP1::FREQ_533_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_640MHz_Cal:
		      calData.timing.bitCellPhaserMod.atx.accessElement()[MP1::FREQ_640_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_800MHz_Cal:
		      calData.timing.bitCellPhaserMod.atx.accessElement()[MP1::FREQ_800_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellTxPhaserMod_1066MHz_Cal:
		      calData.timing.bitCellPhaserMod.atx.accessElement()[MP1::FREQ_1066_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_Pipeline_533MHz_Cal:
		      calData.timing.pipeStageAlign.atxPhaseAlign.accessElement()[MP1::FREQ_533_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.atxDataAlign.accessElement()[MP1::FREQ_533_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  case MPT_Pipeline_640MHz_Cal:
		      calData.timing.pipeStageAlign.atxPhaseAlign.accessElement()[MP1::FREQ_640_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.atxDataAlign.accessElement()[MP1::FREQ_640_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  case MPT_Pipeline_800MHz_Cal:
		      calData.timing.pipeStageAlign.atxPhaseAlign.accessElement()[MP1::FREQ_800_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.atxDataAlign.accessElement()[MP1::FREQ_800_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  case MPT_Pipeline_1066MHz_Cal:
		      calData.timing.pipeStageAlign.atxPhaseAlign.accessElement()[MP1::FREQ_1066_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      calData.timing.pipeStageAlign.atxDataAlign.accessElement()[MP1::FREQ_1066_MHz][portNum].setIArray(valDefaultIntArr); //write to struct
		      break;
		  }
	      }  //port loop
	  }
	  break;
      case MPT_BitCellRxVern0_533MHz_Cal:
      case MPT_BitCellRxVern0_640MHz_Cal:
      case MPT_BitCellRxVern0_800MHz_Cal:
      case MPT_BitCellRxVern0_1066MHz_Cal:
      case MPT_BitCellRxPhaserMod_533MHz_Cal:
      case MPT_BitCellRxPhaserMod_640MHz_Cal:
      case MPT_BitCellRxPhaserMod_800MHz_Cal:
      case MPT_BitCellRxPhaserMod_1066MHz_Cal:
	  {
	      //PhaserMod for RX is pins  0, 10, 12, 22, 24, 34, 36, 46, 48, 58, 60, 72, 82
	      //FPGA port                 0,  1,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13
	      for (PortRsrcIter pItr(*slotItr); !pItr.atEnd(); ++pItr) {
		  Core::Resource tmpRsrc(*pItr);
		  int tmpChan = tmpRsrc.getFirstResourceItem().getInstrRelativeId();
		  int portNum = (tmpChan / LTXC::MAX_CHANNELS_PER_PORT_MP1) * 2;

     		  switch (cal_select)
		  {
		  case MPT_BitCellRxVern0_533MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_533_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxVern0_640MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_640_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxVern0_800MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_800_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxVern0_1066MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_1066_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_533MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_533_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_640MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_640_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_800MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_800_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_1066MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_1066_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
 		  }
	      }  //port loop

	      //Loop over all ports updating the differential clock pin pairs (10,11), (22,23), etc.
	      Core::Resource tmpRxRsrcGrp(*slotItr);
	      Core::Resource clockRsrcs("MP1_CLOCK");
	      tmpRxRsrcGrp &= clockRsrcs;
	      for (PortRsrcIter pItr(tmpRxRsrcGrp); !pItr.atEnd(); ++pItr) {
		  Core::Resource tmpRsrc(*pItr);
		  int tmpChan = tmpRsrc.getFirstResourceItem().getInstrRelativeId();
		  int portNum = ((tmpChan / LTXC::MAX_CHANNELS_PER_PORT_MP1) * 2) + 1;

     		  switch (cal_select)
		  {
		  case MPT_BitCellRxVern0_533MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_533_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxVern0_640MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_640_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxVern0_800MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_800_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxVern0_1066MHz_Cal:
		      calData.timing.bitCellVern0.rx.accessElement()[MP1::FREQ_1066_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_533MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_533_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_640MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_640_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_800MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_800_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
		  case MPT_BitCellRxPhaserMod_1066MHz_Cal:
			  calData.timing.bitCellPhaserMod.rx.accessElement()[MP1::FREQ_1066_MHz][portNum].setDArray(valDefaultArr); //write to struct
		      break;
 		  }
	      }  //port loop
	  }
	  break;
      default:
	     break;
      }//end switch

      Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
      switch (cal_select) {//write SW cal struct to HW(per slot)
      case MPT_DAC_Cal:
	  calData.factoryCal.dacOverlap.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels of rsrc in hwc.
	  break;
      case MPT_PpmuMV_Cal:
	  calData.ppmu.mv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels of rsrc in hwc.
	  break;
      case MPT_PpmuFV_Cal:
	  calData.ppmu.fv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels of rsrc in hwc.
	  break;
      case MPT_PpmuMI_Cal:
	  calData.ppmu.mi.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels of rsrc in hwc.
	  break;
      case MPT_PpmuFI_Cal:
	 if(select == 0)
	  calData.ppmu.fisrc.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels of rsrc in hwc.
	 else
	  calData.ppmu.fisnk.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels of rsrc in hwc.
	  break;
      case MPT_PpmuCV_Cal:
          calData.ppmu.cv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels of rsrc in hwc.
          break;
      case MPT_VernierSpan_Cal:
	  calData.timing.vernierSpan.drive.writeDataToHw(hwc);
	  calData.timing.vernierSpan.enable.writeDataToHw(hwc);
	  calData.timing.vernierSpan.compare.writeDataToHw(hwc);
	  calData.timing.vernierSpanDac.tMaxDac.writeDataToHw(hwc);
	  break;
      case MPT_ClkVern_Cal:
	  calData.timing.clockVernier.writeDataToHw(hwc);  // write all subelements: tx, atx, rx
	  break;
      case MPT_ClockDivider_Cal:
	  calData.timing.clockDivOffset.writeDataToHw(hwc);  // write all subelements: tx, atx, rx
	  break;
      case MPT_BitCellTxVern0_533MHz_Cal:
      case MPT_BitCellTxVern0_640MHz_Cal:
      case MPT_BitCellTxVern0_800MHz_Cal:
      case MPT_BitCellTxVern0_1066MHz_Cal:
	  calData.timing.bitCellVern0.tx.writeDataToHw(hwc);
	  calData.timing.bitCellVern0.atx.writeDataToHw(hwc);
	  break;
      case MPT_BitCellRxVern0_533MHz_Cal:
      case MPT_BitCellRxVern0_640MHz_Cal:
      case MPT_BitCellRxVern0_800MHz_Cal:
      case MPT_BitCellRxVern0_1066MHz_Cal:
	  calData.timing.bitCellVern0.rx.writeDataToHw(hwc);
	  break;
      case MPT_BitCellTxPhaserMod_533MHz_Cal:
      case MPT_BitCellTxPhaserMod_640MHz_Cal:
      case MPT_BitCellTxPhaserMod_800MHz_Cal:
      case MPT_BitCellTxPhaserMod_1066MHz_Cal:
	  calData.timing.bitCellPhaserMod.tx.writeDataToHw(hwc);
	  break;
      case MPT_BitCellRxPhaserMod_533MHz_Cal:
      case MPT_BitCellRxPhaserMod_640MHz_Cal:
      case MPT_BitCellRxPhaserMod_800MHz_Cal:
      case MPT_BitCellRxPhaserMod_1066MHz_Cal:
	  calData.timing.bitCellPhaserMod.rx.writeDataToHw(hwc);
	  break;
      case MPT_DrivePinDeskew_Cal:
	  calData.timing.deskew.driveLvlSwing.writeDataToHw(hwc);
	  calData.timing.deskew.drive.writeDataToHw(hwc);
	  break;
      case MPT_DrivePortDeskew_Cal:
	  calData.timing.deskew.drivePort.writeDataToHw(hwc);
	  break;
      case MPT_EnablePinDeskew_Cal:
	  calData.timing.deskew.enable.writeDataToHw(hwc);
	  break;
      case MPT_ComparePinDeskew_Cal:
	  calData.timing.deskew.compare.writeDataToHw(hwc);
	  break;
      case MPT_ComparePortDeskew_Cal:
	  calData.timing.deskew.comparePort.writeDataToHw(hwc);
	  break;
      case MPT_LevelsVIH_Cal:
	  calData.levels.dvh.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
	  break;
      case MPT_LevelsVIL_Cal:
	  calData.levels.dvl.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
	  break;
      case MPT_LevelsVTT_Cal:
	  calData.levels.vtt.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
	  break;
      case MPT_LevelsANIN_Cal:
	  calData.levels.analogIn.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
	  break;
      case MPT_Comparator_Cal:
	  calData.levels.cv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
	  break;
      case MPT_LevelsCV_Cal:
	  calData.levels.cv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
	  break;
      case MPT_ADCTransfer_Cal:
	  break;
      case MPT_Resistor_Cal:
	  break;
      case MPT_OutImp_Cal:
	 calData.factoryCal.impedance.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
      break;

				//levels end
      }//end switch

   } //slotItr
   // **************************** END Calibration Structure Initialization *****************************
}  //MptInitCalfactors
void MptInitCalfactors(utl_IPinML iPins, MPT_CalSelect cal_select, int iRange){
   MptInitCalfactors(iPins, cal_select, iRange, -1);
}
void MptInitCalfactors(utl_IPinML iPins, MPT_CalSelect cal_select){
   MptInitCalfactors(iPins, cal_select, -1, -1);
}

bool
CalculateBandgapTempAdj(PinInfoStatusDataMix &it, double &tcAdjVal){
   int numElements = 8;
   unsigned int tcAdjCode = 0x0;
   const double tcAdjLsb = 2.5e-6;

   CalDataList caldatas;
   double bg1_v1_err = 0.0, bg1_v2_err = 0.0, bg1_avg_err = 0.0;
   double bg2_v1_err = 0.0, bg2_v2_err = 0.0, bg2_avg_err = 0.0;
   double gain = 1.0, offset = 0.0;

   //check for size = 8 elements
   if ((it).meas1D.size() != numElements) return false;

   //Calculate BG-TC-Adj code 1 average error(movement)
   bg1_v1_err = (it).meas1D[4] - (it).meas1D[0];
   bg1_v2_err = (it).meas1D[5] - (it).meas1D[1];
   bg1_avg_err = (bg1_v1_err + bg1_v2_err) / 2.0;
   
   //Calculate BG-TC-Adj code 2 average error(movement)
   bg2_v1_err = (it).meas1D[6] - (it).meas1D[2];
   bg2_v2_err = (it).meas1D[7] - (it).meas1D[3];
   bg2_avg_err = (bg2_v1_err + bg2_v2_err) / 2.0;
   
   //Calculate BG-TC-Adj Code to average error linear transfer function
   gain = (bg2_avg_err - bg1_avg_err) / ((it).expect1D[1] - (it).expect1D[0]);
   offset = bg1_avg_err - (gain * (it).expect1D[0]);
   
   //Calculate BG-TC-Adj code that results in 0mV
   tcAdjCode = (int) (-offset / gain);

   tcAdjVal = (tcAdjCode / tcAdjLsb);
   return true;
}

}//end DCV namespace
