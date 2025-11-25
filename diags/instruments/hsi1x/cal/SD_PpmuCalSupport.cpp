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
// Module:  SD_PpmuCalSupport.cpp
//
// Purpose: support functions for HSI2x ppmu cal
//
// History:
//          20130111 -nbg-  Created.
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>

#include "SD_PpmuCalSupport.h"
#include "common/SD_PpmuTestSupport.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"

#include "libdiags/polyFitCal/polyFitCal.h"
#include "PinSupport.h"
#include "common/SD_PpmuUtil.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/UTLDriverManager.h"                               // for UTL_DRIVER_MANAGER
#include "dev/UTLDriver.h"                                      // for UTL_DRIVER
#include "genericDlog.h"
#include "common/SD1_DiagUtil.h"

using namespace LTXC;

namespace {

  bool corruptEepromCal() {
    static bool corrupt = !!::getenv("HSIX_CORRUPT_EEPROM_CAL");
    return corrupt;
  }

void checkCoefficients(
  Core::Resource &rsrc,
  std::string calName,
  Helios::PPMUArrayOfInt &iarray,
  bool isPMUcal) //PMU cal register is 16 bit while ADC cal register is 18 bit
{
  // Check coefficients for overflow.
  int const maxGain = ((isPMUcal) ? 65535 : 262143);
  int const minGain = 0;
  int const maxCoeff = ((isPMUcal) ? 32767 : 131071);   // C0, C2, C3
  int const minCoeff = ((isPMUcal) ? -32768 : -131072);
  Cosmos::ArrayOfInt const &intArray = iarray.getArray();
  unsigned const numCoeffs = iarray.getNumCoefficients();

  int const slot(rsrc.getSlotId());
  int const chan(rsrc.getInstrRelativeId());
  for (unsigned i(0); i < numCoeffs; ++i) {
    int const value(intArray[i]);

    if (i == 1) {
      // C1 is gain, must be a positive number.
      if ((value > maxGain) || (value < minGain)) {
        std::ostringstream msg;
        msg << "checkCoefficients: " 
            << calName << ": Math overflow converting coefficient C" << i
            << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
            << " for slot " << slot << ", chan " << chan;
        // 100% is the threshold between warning and datalog
        // failure for gain (C1).
        DCV::GenericDlog::DLogFailMessage(slot, chan, 998, msg.str().c_str(), "");
      }
    } else {  // C0, C2, C3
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
}

// Given a slot and channel number, return a testerbus resource name
// The string name can be used to obtain an actual testerbus resource.
std::string const getRsrcName(int slot, int chan)
{
  ostringstream buff;
  int pinPolarityNum = chan/64;// p or n
  int pinRelativeNum = chan%32+1;
  int pinTypeNum = (chan/32)%2;// tx or rx
  buff << "Slot" << slot << ((pinTypeNum == 0) ? ".TX_" : ".RX_") << pinRelativeNum << ((pinPolarityNum == 0) ? "_P" : "_N");

  return buff.str();
}

}; // namespace

namespace DCV {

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
int const COEFF_C0(Core::InstrCal::COEFF_C0);
int const COEFF_C1(Core::InstrCal::COEFF_C1);
int const COEFF_C2(Core::InstrCal::COEFF_C2);
int const COEFF_C3(Core::InstrCal::COEFF_C3);

typedef std::vector<LTXC::Helios::HSI2xCalData *> CalDataList;

PpmuCalfactorBase::PpmuCalfactorBase()
{
  slotFlag.assign(MAX_NUM_HSI2x, false);
}

PpmuCalfactorBaseMix::PpmuCalfactorBaseMix()
{
  slotFlag.assign(MAX_NUM_HSI2x, false);
}

PpmuMICalfactors::PpmuMICalfactors(int range)
{
  SetRange(range);
}

PpmuFICalfactors::PpmuFICalfactors(int range, int IsrcIsnkSelect = 0)
{
  SetRange(range);
  SetIsrcIsnkSelect(IsrcIsnkSelect);
}

PpmuCVCalfactors::PpmuCVCalfactors(int region)
{
  SetRegion(region);
}

PpmuCICalfactors::PpmuCICalfactors(int range)
{
  SetRange(range);
}
//----------------------------------------------------
//----------------------------------------------------

void PpmuMICalfactors::SetRange(int irange)
{
  range = irange;
}

void PpmuFICalfactors::SetRange(int irange)
{
  range = irange;
}

void PpmuFICalfactors::SetIsrcIsnkSelect(int IsrcIsnkSelect)
{
  isrcIsnkSelect = IsrcIsnkSelect;
}
void PpmuCVCalfactors::SetRegion(int cvRegion)
{
  region = 0;
}
void PpmuCICalfactors::SetRange(int irange)
{
  range = irange;
}

//----------------------------------------------------
//----------------------------------------------------
void PpmuMVCalfactors::PpmuInitCal(utl_IPinML iPins)
{
  PpmuInitCalfactors(iPins, PpmuMV_Cal);
}
void PpmuFVCalfactors::PpmuInitCal(utl_IPinML iPins)
{
  PpmuInitCalfactors(iPins, PpmuFV_Cal);
}
void PpmuMICalfactors::PpmuInitCal(utl_IPinML iPins)
{
  PpmuInitCalfactors(iPins, PpmuMI_Cal, range);
}
void PpmuFICalfactors::PpmuInitCal(utl_IPinML iPins)
{
  PpmuInitCalfactors(iPins, PpmuFI_Cal, range, isrcIsnkSelect);
}
void PpmuCVCalfactors::PpmuInitCal(utl_IPinML iPins)
{
  PpmuInitCalfactors(iPins, PpmuCV_Cal, region);
}
void PpmuCICalfactors::PpmuInitCal(utl_IPinML iPins)
{
}
void PpmuDacCalfactors::PpmuInitCal(utl_IPinML iPins)
{
  PpmuInitCalfactors(iPins, DAC_Cal);
}

//----------------------------------------------------   
//----------------------------------------------------
bool PpmuMVCalfactors::PpmuCalcAndStoreCal(bool clearCoeffsC2C3, bool useDefaultCal)
{
  std::vector<double> coeffs1D;
  std::vector<double> defaultCoeffs;
  CalDataList caldatas;
  //iterate through each pin stored in vector 
  for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
    if ((*it).isPass) { //if pin passed then calculate coefficients 
      defaultCoeffs.clear();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
      Helios::HSI2xCalData &caldata(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
      //get default gain/offset values
      if (useDefaultCal) {
        defaultCoeffs.push_back(caldata.factoryCal.mv.getDefault()[CALFACTOR_OFFSET_INDEX]);
        defaultCoeffs.push_back(caldata.factoryCal.mv.getDefault()[CALFACTOR_GAIN_INDEX]);
      } else {
        defaultCoeffs.push_back(caldata.factoryCal.mv.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
        defaultCoeffs.push_back(caldata.factoryCal.mv.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
      }
      //calculate 3rd order polynomial calfactors
      if(!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs, false)) {
        DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9999, "Error: calling CalculatePolyCoef", "");
        return false;
      }
      if (clearCoeffsC2C3) {
        if (coeffs1D.size() > COEFF_C2)
          coeffs1D[COEFF_C2] = 0.0;
        if (coeffs1D.size() > COEFF_C3)
          coeffs1D[COEFF_C3] = 0.0;
      }

      //store coefficients to SW cal struct
      Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
      caldata.factoryCal.mv.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
      if(slotFlag[(*it).slot] == false) {
        slotFlag[(*it).slot] = true;
        caldatas.push_back(&caldata);
      }

      // The cal data class knows how to convert floating-point coefficients to
      // 18-bit integers, as used by the HSI2x hardware.  The diag code knows how
      // to check for "bad" coefficients, and what to do when that happens.
      Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
      Helios::PPMUArrayOfInt intArray = caldata.factoryCal.getMvCoefficients(rsrc);
      checkCoefficients(rsrc, "PPMU MV", intArray, false);
    }
  }

  Core::HWContext hwc;
  //loop slots and load calstruct to hw
  for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
    Core::Resource const & rsrc((*itr)->factoryCal.mv.getManagedRsrcs());
    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    (*itr)->factoryCal.mv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
  }
  return true;
}

bool PpmuFVCalfactors::PpmuCalcAndStoreCal(bool clearCoeffsC2C3, bool useDefaultCal)
{
  std::vector<double> coeffs1D;
  std::vector<double> defaultCoeffs;
  CalDataList caldatas;
 
  //iterate through each pin stored in vector 
  for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
    if ((*it).isPass) { //if pin passed then calculate coefficients 
      defaultCoeffs.clear();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
      Helios::HSI2xCalData &caldata(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
      //get default gain/offset values
      if (useDefaultCal) {
        defaultCoeffs.push_back(caldata.factoryCal.fv.getDefault()[CALFACTOR_OFFSET_INDEX]);
        defaultCoeffs.push_back(caldata.factoryCal.fv.getDefault()[CALFACTOR_GAIN_INDEX]);
      } else {
        defaultCoeffs.push_back(caldata.factoryCal.fv.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
        defaultCoeffs.push_back(caldata.factoryCal.fv.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
      }

      if (clearCoeffsC2C3) {
        // use linear reqression to calculate offset and gain
        coeffs1D.push_back(0.0);//offset
        coeffs1D.push_back(1.0);//gain
        coeffs1D.push_back(0.0);//C2
        coeffs1D.push_back(0.0);//C3
        if (!ComputeLinearRegression((*it).meas1D, (*it).expect1D, coeffs1D[1], coeffs1D[0])) {
          DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9998, "Error: calling ComputeLinearRegression", "");
          return false;
        }
      } else {
        //calculate 3rd order polynomial calfactors
        if(!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs)) {
          DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9999, "Error: calling CalculatePolyCoef", "");
          return false;
        }
      }
          
      bool accLogStatus(true);
      bool logStatus(true);
      if (coeffs1D.size()  > COEFF_C0 && coeffDlogInfoVec.size() > COEFF_C0) {
        double const c0(coeffs1D[COEFF_C0]);
        CoeffDlogInfo const & c0Info(coeffDlogInfoVec[COEFF_C0]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c0Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c0,
          /* expected */ c0Info.expect,
          /* loLim    */ c0Info.loLimit,
          /* hiLim    */ c0Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_AMP,
          /* comment  */ c0Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (coeffs1D.size()  > COEFF_C1 && coeffDlogInfoVec.size() > COEFF_C1) {
        double const c1(coeffs1D[COEFF_C1]);
        CoeffDlogInfo const & c1Info(coeffDlogInfoVec[COEFF_C1]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c1Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c1,
          /* expected */ c1Info.expect,
          /* loLim    */ c1Info.loLimit,
          /* hiLim    */ c1Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ c1Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (!clearCoeffsC2C3) {
        if (coeffs1D.size()  > COEFF_C2 && coeffDlogInfoVec.size() > COEFF_C2) {
          double const c2(coeffs1D[COEFF_C2]); // 2nd order coefficient
          CoeffDlogInfo const & c2Info(coeffDlogInfoVec[COEFF_C2]);
          logStatus = GenericDlog::DLog(
            /* testID   */ c2Info.dlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c2,
            /* expected */ c2Info.expect,
            /* loLim    */ c2Info.loLimit,
            /* hiLim    */ c2Info.hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c2Info.dlogMsg.c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
        }

        if (coeffs1D.size()  > COEFF_C3 && coeffDlogInfoVec.size() > COEFF_C3) {
          double const c3(coeffs1D[COEFF_C3]); // 3rd order coefficient
          CoeffDlogInfo const & c3Info(coeffDlogInfoVec[COEFF_C3]);
          logStatus = GenericDlog::DLog(
            /* testID   */ c3Info.dlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c3,
            /* expected */ c3Info.expect,
            /* loLim    */ c3Info.loLimit,
            /* hiLim    */ c3Info.hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c3Info.dlogMsg.c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
        }
      }

      if (accLogStatus) {
        //store coefficients to SW cal struct
        Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        //store final calfactors in SW cal struct
        caldata.factoryCal.fv.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
        if (slotFlag[(*it).slot] == false) {
          slotFlag[(*it).slot] = true;
          caldatas.push_back(&caldata);
        }
      }

      // The cal data class knows how to convert floating-point coefficients to
      // 16-bit integers, as used by the HSI2x hardware.  The diag code knows how
      // to check for "bad" coefficients, and what to do when that happens.
      Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
      Helios::PPMUArrayOfInt intArray = caldata.factoryCal.getFvCoefficients(rsrc);
      checkCoefficients(rsrc, "PPMU FV", intArray, true);
    }
  }
  //loop slots and load calstruct to hw
  Core::HWContext hwc;
  for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
    Core::Resource const & rsrc((*itr)->factoryCal.fv.getManagedRsrcs());
    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    (*itr)->factoryCal.fv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
  }
  return true;
}

bool PpmuMICalfactors::PpmuCalcAndStoreCal(bool clearCoeffsC2C3, bool useDefaultCal)
{
  std::vector<double> coeffs1D;
  std::vector<double> defaultCoeffs;
  CalDataList caldatas;
  //iterate through each pin stored in vector 
  for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
    if ((*it).isPass) { //if pin passed then calculate coefficients 
      defaultCoeffs.clear();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
      Helios::HSI2xCalData &caldata(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
      //get default gain/offset values
      if (useDefaultCal) {
        defaultCoeffs.push_back(caldata.factoryCal.mi.getDefault()[CALFACTOR_OFFSET_INDEX]);
        defaultCoeffs.push_back(caldata.factoryCal.mi.getDefault()[CALFACTOR_GAIN_INDEX]);
      } else {
        defaultCoeffs.push_back(caldata.factoryCal.mi.getElement()[range][(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
        defaultCoeffs.push_back(caldata.factoryCal.mi.getElement()[range][(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
      }
      //calculate 3rd order polynomial calfactors
      if (useDefaultCal) {
        coeffs1D.push_back(0.0); //offset
        coeffs1D.push_back(1.0); //gain
        coeffs1D.push_back(0.0); //C2
        coeffs1D.push_back(0.0); //C3
        if (!ComputeLinearRegression((*it).meas1D, (*it).expect1D, coeffs1D[1], coeffs1D[0])) {
          DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9998, "Error: calling ComputeLinearRegression", "");
          return false;
        }
      } else {
        if (!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs, false))  {
          DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9999, "Error: calling CalculatePolyCoef", "");
          return false;
        }
      }
      if (clearCoeffsC2C3) {
        if (coeffs1D.size() > COEFF_C2)
          coeffs1D[COEFF_C2] = 0.0;
        if (coeffs1D.size() > COEFF_C3)
          coeffs1D[COEFF_C3] = 0.0;
      }

      bool accLogStatus(true);
      bool logStatus(true);
      if (coeffs1D.size()  > COEFF_C0 && coeffDlogInfoVec.size() > COEFF_C0) {
        double const c0(coeffs1D[COEFF_C0]);
        CoeffDlogInfo const & c0Info(coeffDlogInfoVec[COEFF_C0]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c0Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c0,
          /* expected */ c0Info.expect,
          /* loLim    */ c0Info.loLimit,
          /* hiLim    */ c0Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_AMP,
          /* comment  */ c0Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (coeffs1D.size()  > COEFF_C1 && coeffDlogInfoVec.size() > COEFF_C1) {
        double const c1(coeffs1D[COEFF_C1]);
        CoeffDlogInfo const & c1Info(coeffDlogInfoVec[COEFF_C1]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c1Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c1,
          /* expected */ c1Info.expect,
          /* loLim    */ c1Info.loLimit,
          /* hiLim    */ c1Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ c1Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (!clearCoeffsC2C3) {
        if (coeffs1D.size()  > COEFF_C2 && coeffDlogInfoVec.size() > COEFF_C2) {
          double const c2(coeffs1D[COEFF_C2]); // 2nd order coefficient
          CoeffDlogInfo const & c2Info(coeffDlogInfoVec[COEFF_C2]);
          logStatus = GenericDlog::DLog(
            /* testID   */ c2Info.dlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c2,
            /* expected */ c2Info.expect,
            /* loLim    */ c2Info.loLimit,
            /* hiLim    */ c2Info.hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c2Info.dlogMsg.c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
        }

        if (coeffs1D.size()  > COEFF_C3 && coeffDlogInfoVec.size() > COEFF_C3) {
          double const c3(coeffs1D[COEFF_C3]); // 3rd order coefficient
          CoeffDlogInfo const & c3Info(coeffDlogInfoVec[COEFF_C3]);
          logStatus = GenericDlog::DLog(
            /* testID   */ c3Info.dlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c3,
            /* expected */ c3Info.expect,
            /* loLim    */ c3Info.loLimit,
            /* hiLim    */ c3Info.hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c3Info.dlogMsg.c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
        }
      }

      if (accLogStatus) {
        //store coefficients to SW cal struct
        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        caldata.factoryCal.mi.accessElement()[range][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
        if (slotFlag[(*it).slot] == false) {
          slotFlag[(*it).slot] = true;
          caldatas.push_back(&caldata);
        }
      }
    }
  }
  //loop slots and load calstruct to hw
  Core::HWContext hwc;
  for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
    Core::Resource const & rsrc((*itr)->factoryCal.mi.getManagedRsrcs());
    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    (*itr)->factoryCal.mi.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
  }
  return true;
}  

bool PpmuFICalfactors::PpmuCalcAndStoreCal(bool clearCoeffsC2C3, bool useDefaultCal)
{
  std::vector<double> coeffs1D;
  std::vector<double> defaultCoeffs;
  CalDataList caldatas;
  //iterate through each pin stored in vector 
  for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
    if ((*it).isPass) { //if pin passed then calculate coefficients 
      defaultCoeffs.clear();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
      Helios::HSI2xCalData &caldata(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
      //get default gain/offset values
      if (isrcIsnkSelect == 0) {
        if (useDefaultCal) {
          defaultCoeffs.push_back(caldata.factoryCal.fisrc.getDefault()[CALFACTOR_OFFSET_INDEX]);
          defaultCoeffs.push_back(caldata.factoryCal.fisrc.getDefault()[CALFACTOR_GAIN_INDEX]);
        } else {
          defaultCoeffs.push_back(caldata.factoryCal.fisrc.getElement()[range][(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
          defaultCoeffs.push_back(caldata.factoryCal.fisrc.getElement()[range][(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
        }
      } else {
        if (useDefaultCal) {
          defaultCoeffs.push_back(caldata.factoryCal.fisnk.getDefault()[CALFACTOR_OFFSET_INDEX]);
          defaultCoeffs.push_back(caldata.factoryCal.fisnk.getDefault()[CALFACTOR_GAIN_INDEX]);
        } else {
          defaultCoeffs.push_back(caldata.factoryCal.fisnk.getElement()[range][(*it).chNum].getD(CALFACTOR_OFFSET_INDEX));
          defaultCoeffs.push_back(caldata.factoryCal.fisnk.getElement()[range][(*it).chNum].getD(CALFACTOR_GAIN_INDEX)); 
        }
      }
      
      if (clearCoeffsC2C3) {
        // use linear reqression to calculate offset and gain
        if (corruptEepromCal()) {
          // Keep this commented out code to reproduce the CalData EPROM corruction
          // To reproduce the corruption, uncomment this code and comment out the call
          // to ComputeLinearRegression without filling the C2 and C3 fields
          if (CalculateGainAndOffset((*it).expect1D, (*it).meas1D, coeffs1D)) {
            DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9999, "Error: calling CalculateGainAndOffset", "");
            return false;
          }
        } else {
          coeffs1D.push_back(0.0);//offset
          coeffs1D.push_back(1.0);//gain
          coeffs1D.push_back(0.0);//C2
          coeffs1D.push_back(0.0);//C3
          if (!ComputeLinearRegression((*it).meas1D, (*it).expect1D, coeffs1D[1], coeffs1D[0])) {
            DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9998, "Error: calling ComputeLinearRegression", "");
            return false;
          }
        }
      } else {
        // calculate 3rd order polynomial calfactors
        if (!CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D, defaultCoeffs)) {
          DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9999, "Error: calling CalculatePolyCoef", "");
          return false;
        }
      }
      if (clearCoeffsC2C3) {
        if (coeffs1D.size() > COEFF_C2)
          coeffs1D[COEFF_C2] = 0.0;
        if (coeffs1D.size() > COEFF_C3)
          coeffs1D[COEFF_C3] = 0.0;
      }

      bool accLogStatus(true);
      bool logStatus(true);
      if (coeffs1D.size()  > COEFF_C0 && coeffDlogInfoVec.size() > COEFF_C0) {
        double const c0(coeffs1D[COEFF_C0]);
        CoeffDlogInfo const & c0Info(coeffDlogInfoVec[COEFF_C0]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c0Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c0,
          /* expected */ c0Info.expect,
          /* loLim    */ c0Info.loLimit,
          /* hiLim    */ c0Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_AMP,
          /* comment  */ c0Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (coeffs1D.size()  > COEFF_C1 && coeffDlogInfoVec.size() > COEFF_C1) {
        double const c1(coeffs1D[COEFF_C1]);
        CoeffDlogInfo const & c1Info(coeffDlogInfoVec[COEFF_C1]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c1Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c1,
          /* expected */ c1Info.expect,
          /* loLim    */ c1Info.loLimit,
          /* hiLim    */ c1Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ c1Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (!clearCoeffsC2C3) {
        if (coeffs1D.size()  > COEFF_C2 && coeffDlogInfoVec.size() > COEFF_C2) {
          double const c2(coeffs1D[COEFF_C2]); // 2nd order coefficient
          CoeffDlogInfo const & c2Info(coeffDlogInfoVec[COEFF_C2]);
          logStatus = GenericDlog::DLog(
            /* testID   */ c2Info.dlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c2,
            /* expected */ c2Info.expect,
            /* loLim    */ c2Info.loLimit,
            /* hiLim    */ c2Info.hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c2Info.dlogMsg.c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
        }

        if (coeffs1D.size()  > COEFF_C3 && coeffDlogInfoVec.size() > COEFF_C3) {
          double const c3(coeffs1D[COEFF_C3]); // 3rd order coefficient
          CoeffDlogInfo const & c3Info(coeffDlogInfoVec[COEFF_C3]);
          logStatus = GenericDlog::DLog(
            /* testID   */ c3Info.dlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c3,
            /* expected */ c3Info.expect,
            /* loLim    */ c3Info.loLimit,
            /* hiLim    */ c3Info.hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c3Info.dlogMsg.c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
           /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
        }
      }

      if (accLogStatus) {
        //store coefficients to SW cal struct
        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
        Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
        if (isrcIsnkSelect == 0) {
          caldata.factoryCal.fisrc.accessElement()[range][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

          // The cal data class knows how to convert floating-point coefficients to
          // 16-bit integers, as used by the HSI2x hardware.  The diag code knows how
          // to check for "bad" coefficients, and what to do when that happens.
          Helios::PPMUArrayOfInt intArray = caldata.factoryCal.getFisrcCoefficients(rsrc, range);
          ostringstream buff;
          buff << "PPMU FIsrc range " << range ;
          checkCoefficients(rsrc, buff.str(), intArray, true);
        } else {
          caldata.factoryCal.fisnk.accessElement()[range][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

          Helios::PPMUArrayOfInt intArray = caldata.factoryCal.getFisnkCoefficients(rsrc, range); 
          ostringstream buff;
          buff << "PPMU FIsnk range " << range ;
          checkCoefficients(rsrc, buff.str(), intArray, true);
        }
        if(slotFlag[(*it).slot] == false) {
          slotFlag[(*it).slot] = true;
          caldatas.push_back(&caldata);
        }
      }
    }
  }
  //loop slots and load calstruct to hw
  Core::HWContext hwc;
  for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
    if(isrcIsnkSelect == 0) {
      Core::Resource const & rsrc((*itr)->factoryCal.fisrc.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      (*itr)->factoryCal.fisrc.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
    } else {
      Core::Resource const & rsrc((*itr)->factoryCal.fisnk.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      (*itr)->factoryCal.fisnk.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
    }
  }
  return true;
}

bool PpmuCVCalfactors::PpmuCalcAndStoreCal(bool clearCoeffsC2C3, bool useDefaultCal)
{
  std::vector<double> coeffs1D;
  coeffs1D.push_back(0.0);//offset
  coeffs1D.push_back(1.0);//gain
  coeffs1D.push_back(0.0);//C2
  coeffs1D.push_back(0.0);//C3
  CalDataList caldatas;
  //iterate through each pin stored in vector
  for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
    if ((*it).isPass) { //if pin passed then calculate coefficients
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
      Helios::HSI2xCalData &caldata(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
      if (!ComputeLinearRegression((*it).meas1D, (*it).expect1D, coeffs1D[1], coeffs1D[0])) {
        DCV::GenericDlog::DLogFailMessage((*it).slot, (*it).chNum+1, 9998, "Error: calling ComputeLinearRegression", "");
        return false; // two point calibration
      }
      Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
      //add default gain/offset values
      if (useDefaultCal) {
        coeffs[CALFACTOR_OFFSET_INDEX] += caldata.factoryCal.cv.getDefault()[CALFACTOR_OFFSET_INDEX];
        coeffs[CALFACTOR_GAIN_INDEX] *= caldata.factoryCal.cv.getDefault()[CALFACTOR_GAIN_INDEX];
      } else {
        coeffs[CALFACTOR_OFFSET_INDEX] += caldata.factoryCal.cv.getElement()[(*it).chNum].getD(CALFACTOR_OFFSET_INDEX);
        coeffs[CALFACTOR_GAIN_INDEX] *= caldata.factoryCal.cv.getElement()[(*it).chNum].getD(CALFACTOR_GAIN_INDEX);
      }

      bool accLogStatus(true);
      bool logStatus(true);
      if (coeffs1D.size()  > COEFF_C0 && coeffDlogInfoVec.size() > COEFF_C0) {
        double const c0(coeffs1D[COEFF_C0]);
        CoeffDlogInfo const & c0Info(coeffDlogInfoVec[COEFF_C0]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c0Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c0,
          /* expected */ c0Info.expect,
          /* loLim    */ c0Info.loLimit,
          /* hiLim    */ c0Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_AMP,
          /* comment  */ c0Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (coeffs1D.size()  > COEFF_C1 && coeffDlogInfoVec.size() > COEFF_C1) {
        double const c1(coeffs1D[COEFF_C1]);
        CoeffDlogInfo const & c1Info(coeffDlogInfoVec[COEFF_C1]);
        logStatus = GenericDlog::DLog(
          /* testID   */ c1Info.dlogId,
          /* slot     */ (*it).slot,
          /* chan     */ ((*it).chNum+1),
          /* value    */ c1,
          /* expected */ c1Info.expect,
          /* loLim    */ c1Info.loLimit,
          /* hiLim    */ c1Info.hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ c1Info.dlogMsg.c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        accLogStatus &= logStatus;
      }

      if (accLogStatus) {
        //store coefficients to SW cal struct
        caldata.factoryCal.cv.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel
      }

      // The cal data class knows how to convert floating-point coefficients to
      // 16-bit integers, as used by the HSI2x hardware.  The diag code knows how
      // to check for "bad" coefficients, and what to do when that happens.
      Core::Resource rsrc(getRsrcName((*it).slot, (*it).chNum));
      Helios::PPMUArrayOfInt intArray = caldata.factoryCal.getCvCoefficients(rsrc);
      checkCoefficients(rsrc, "PPMU CV", intArray, true);

      if (slotFlag[(*it).slot] == false) {
        slotFlag[(*it).slot] = true;
        caldatas.push_back(&caldata);
      }
    }
  }
  //loop slots and load calstruct to hw
  Core::HWContext hwc;
  for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
    Core::Resource const & rsrc((*itr)->factoryCal.cv.getManagedRsrcs());
    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    (*itr)->factoryCal.cv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
  }
  return true;
}

bool PpmuCICalfactors::PpmuCalcAndStoreCal(bool clearCoeffsC2C3, bool useDefaultCal)
{
  return true;
}

bool PpmuDacCalfactors::PpmuCalcAndStoreCal(bool clearCoeffsC2C3, bool useDefaultCal)
{
  CalDataList caldatas;
  double lsb(0.0);
  double vOverlap(0.0);
   
  //iterate through each pin stored in vector 
  for (std::vector<PinInfoStatusDataMix>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
    if ((*it).isPass) { //if pin passed then calculate coefficients 
      std::vector<int> numOverlapBitsVector;
      int const dataSize((*it).meas1D.size()); // total data size for this pin
      int const numSets(dataSize/PPMU_MAX_DAC/OVERLAP_DAC_SET_SIZE); // number of overlab data sets for this pin

      int dataIdx(0);
      for (int dacIdx = 0; dacIdx < PPMU_MAX_DAC; ++dacIdx) {
        int sumOfNumOverlapBits(0);
        for (int setIdx = 0; setIdx < numSets; ++setIdx) {
          // lsb = (meas2 - meas1) / (code2 - code1)
          lsb = ((*it).meas1D[dataIdx+1] - (*it).meas1D[dataIdx]) / ((*it).expect1D[dataIdx+1] - (*it).expect1D[dataIdx]);
          if (lsb < MIN_DAC_LSB_VAL)
            return false;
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
      Helios::HSI2xCalData &caldata(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

      caldata.factoryCal.dacOverlap.accessElement()[(*it).chNum].setIArray(overlapBits); //write calfactor to SW cal struct per channel
      if(slotFlag[(*it).slot] == false) {
        slotFlag[(*it).slot] = true;
        caldatas.push_back(&caldata);
      }
    }
  }
  //loop slots and load calstruct to hw
  Core::HWContext hwc;
  for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) {
    Core::Resource const & rsrc((*itr)->factoryCal.dacOverlap.getManagedRsrcs());
    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    (*itr)->factoryCal.dacOverlap.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
  }
  return true;
}

bool PpmuDacCalfactors::PpmuDacOverlapVerify()
{
  CalDataList caldatas;
  double lsb(0.0);
  double vOverlap(0.0);
   
  //iterate through each pin stored in vector 
  for (std::vector<PinInfoStatusDataMix>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
    if ((*it).isPass) { //if pin passed then calculate coefficients 
      std::vector<int> numOverlapBitsVector;
      int const dataSize((*it).meas1D.size()); // total data size for this pin
      int const numSets(dataSize/PPMU_MAX_DAC/OVERLAP_DAC_SET_SIZE); // number of overlab data sets for this pin
      int const channel((*it).chNum);
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
      Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo())); 
      int dacOverCalData[PPMU_MAX_DAC] = {
        calData.factoryCal.dacOverlap.getElement()[channel].getI(Helios::DAC_F0),
        calData.factoryCal.dacOverlap.getElement()[channel].getI(Helios::DAC_F1),
        calData.factoryCal.dacOverlap.getElement()[channel].getI(Helios::DAC_F2)};

      int dataIdx(0);
      for (int dacIdx = 0; dacIdx < PPMU_MAX_DAC; ++dacIdx) {
        int sumOfNumOverlapBits(0);
        int const dacOverCalVal(dacOverCalData[dacIdx]);
        for (int setIdx = 0; setIdx < numSets; ++setIdx) {
          // lsb = (meas2 - meas1) / (code2 - code1)
          lsb = ((*it).meas1D[dataIdx+1] - (*it).meas1D[dataIdx]) / ((*it).expect1D[dataIdx+1] - (*it).expect1D[dataIdx]);
          if (lsb < MIN_DAC_LSB_VAL)
            return false;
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

//----------------------------------------------------   
//--------- Calibration Structure Initialization -----

void PpmuInitCalfactors(utl_IPinML iPins, PPMU_CalSelect cal_select, int range, int select)
{
  Core::HWContext hwc;
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Cosmos::ArrayOfDouble valDefaultArr;
  Cosmos::ArrayOfInt valDefaultIntArr;

  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(*(slotItr.currInstrInfo())));
      
    Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
    switch (cal_select) {//write SW cal struct to HW(per slot)
    case DAC_Cal: {
      Core::Resource const & rsrc(calData.factoryCal.dacOverlap.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData.factoryCal.dacOverlap.writeDefaultsToHw(hwc, true);
      valDefaultIntArr = calData.factoryCal.dacOverlap.getDefault();
      for(int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++){
        int chUnused = UNUSED_CHANNELS[chIdx];
        calData.factoryCal.dacOverlap.accessElement()[chUnused].setIArray(valDefaultIntArr);
      }
      break;
    }
    case PpmuMV_Cal: {
      Core::Resource const & rsrc(calData.factoryCal.mv.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData.factoryCal.mv.writeDefaultsToHw(hwc, true);
      valDefaultArr = calData.factoryCal.mv.getDefault();
      for(int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++){
        int chUnused = UNUSED_CHANNELS[chIdx];
        calData.factoryCal.mv.accessElement()[chUnused].setDArray(valDefaultArr);
      }
      break;
    }
    case PpmuFV_Cal: {
      Core::Resource const & rsrc(calData.factoryCal.fv.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData.factoryCal.fv.writeDefaultsToHw(hwc, true);
      valDefaultArr = calData.factoryCal.fv.getDefault();
      for(int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++){
        int chUnused = UNUSED_CHANNELS[chIdx];
        calData.factoryCal.fv.accessElement()[chUnused].setDArray(valDefaultArr);
      }
      break;
    }
    case PpmuMI_Cal: {
      Core::Resource const & rsrc(calData.factoryCal.mi.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData.factoryCal.mi.writeDefaultsToHw(hwc, true);
      calData.factoryCal.mi.selectDefault(range);
      valDefaultArr = calData.factoryCal.mi.getDefault();
      for(int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++){
        int chUnused = UNUSED_CHANNELS[chIdx];
        calData.factoryCal.mi.accessElement()[range][chUnused].setDArray(valDefaultArr);
      }
      break;
    }
    case PpmuFI_Cal:
      if(select == 0) {
        Core::Resource const & rsrc(calData.factoryCal.fisrc.getManagedRsrcs());
        Core::HWContext::ResourcePusher pusher(hwc, rsrc);
        calData.factoryCal.fisrc.writeDefaultsToHw(hwc, true);
        calData.factoryCal.fisrc.selectDefault(range);
        valDefaultArr = calData.factoryCal.fisrc.getDefault();
        for(int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++){
          int chUnused = UNUSED_CHANNELS[chIdx];
          calData.factoryCal.fisrc.accessElement()[range][chUnused].setDArray(valDefaultArr);
        }
      } else {
        Core::Resource const & rsrc(calData.factoryCal.fisnk.getManagedRsrcs());
        Core::HWContext::ResourcePusher pusher(hwc, rsrc);
        calData.factoryCal.fisnk.writeDefaultsToHw(hwc, true);
        calData.factoryCal.fisnk.selectDefault(range);
        valDefaultArr = calData.factoryCal.fisnk.getDefault();
        for(int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++){
          int chUnused = UNUSED_CHANNELS[chIdx];
          calData.factoryCal.fisnk.accessElement()[range][chUnused].setDArray(valDefaultArr);
        }
      }

      // Mark the unused FI ranges as inactive to avoid false cal expired warnings.
      for (int rng = Helios::RANGEI_4_uA; rng <= Helios::RANGEI_400_uA; ++rng) {
        calData.factoryCal.fisrc.accessElement()[rng].markForUpdate(Core::CalData::Element::Inactive);
        calData.factoryCal.fisnk.accessElement()[rng].markForUpdate(Core::CalData::Element::Inactive);
      }
      break;
    case PpmuCV_Cal: {
      Core::Resource const & rsrc(calData.factoryCal.cv.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData.factoryCal.cv.writeDefaultsToHw(hwc, true);
      valDefaultArr = calData.factoryCal.cv.getDefault();
      for(int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++){
        int chUnused = UNUSED_CHANNELS[chIdx];
        calData.factoryCal.cv.accessElement()[chUnused].setDArray(valDefaultArr);
      }
      break;
    }
    case ADCTransfer_Cal:
      break;
    case Resistor_Cal:
      break;
    default:
      break;
      
    }//end switch
  } //slotItr
  // **************************** END Calibration Structure Initialization ***************************
}  //PpmuInitCalfactors

void PpmuInitCalfactors(utl_IPinML iPins, PPMU_CalSelect cal_select, int iRange)
{
  PpmuInitCalfactors(iPins, cal_select, iRange, -1);
}

void PpmuInitCalfactors(utl_IPinML iPins, PPMU_CalSelect cal_select)
{
  PpmuInitCalfactors(iPins, cal_select, -1, -1);
}

}; //end DCV namespace
