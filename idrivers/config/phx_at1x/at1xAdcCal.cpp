#include "at1xAdcCal.h"

#include <stdarg.h>

#include "testerbus/manager/TesterBusIf.h"
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"        // for RsrcItemIte

using namespace LTXC;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

namespace {
  int const WFMS_AVG_COUNT(8000);
  double const WFMS_BASE_LIMIT(2.0);
  double const OFFSET_LO_LIMIT(-14.49);
  double const OFFSET_HI_LIMIT(14.49);
  double const GAIN_LO_LIMIT(0.5);
  double const GAIN_HI_LIMIT(1.5);
  double const RESOLUTION(20e-9);
  double const INVALID_MEASURE(9999.0);
  double const TIMEOUT(1e6); // 1 sec
  int const MAX_TESTPOINTS(WFMS_INPUT_VOLTAGE_POINTS); // 9 test points
  double const testPoints[MAX_TESTPOINTS] =
    {0.0, 3.12582, 6.75078, 10.37574, 14.0007, 17.62566, 21.25062, 24.87558, 28.0};
};

AT1xAdcCal::AT1xAdcCal()
{
  dcvHwAccess = AT1x::AT1xDcvHwAccess::getInstance();
  dcvHwAccess->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
  isAdcTraining = false;
}

AT1xAdcCal *AT1xAdcCal::getInstance()
{
  static AT1xAdcCal *instance = 0;

  if (instance == 0) {
    instance = new AT1xAdcCal();
  }
  return instance;
}

AT1xAdcCal::~AT1xAdcCal()
{
  // Do not delete the singleton instance in the destructor (nor from anywhere
  // else).  As a singleton, it is not a significant memory leak.  More
  // importantly, I suspect that deleting it is not thread-safe.
}

////////////////////////////////////////////////////////////
// computeLinearRegression() 
//   Generic function for Simple linear regression.
// Commonly used to compute gain and offset, where
//   x_array = the input (expected) values
//   y_array = the output (measured) values
//
// 20131024 - Lew Mullen
//   Moved from LbSupport.cpp, converted to std::vector, added error checking
//
// Note from Lew:
// - Do not change the behavior without checking ALL places this function is used.
// - This may do the same thing as "gsl" when the number of coefficents is 2,
//   and could be converted.

bool AT1xAdcCal::computeLinearRegression(
  const std::vector<double> &x_array,
  const std::vector<double> &y_array,
  double &gain_result,
  double &offset_result)
{
  // set output size=2 and both elements to INFINITY
  gain_result = INFINITY;
  offset_result = INFINITY;

  size_t n(x_array.size());
  size_t num_y(y_array.size());
  if ((n < 2) || (num_y != n)) {
    std::cout << "Error in DCV::computeLinearRegression(): ";
    if (n < 2) {
      std::cout << "Minimum array size is 2";
    } else {
      std::cout << "Array sizes(" << n << " and " << num_y << ") must match";
    }
    std::cout << std::endl;
    return false;
  }

  double   sumX(0.0);                 // sum of x
  double   sumXX(0.0);                // sum of x**2
  double   sumXY(0.0);                // sum of x * y
  double   sumY(0.0);                 // sum of y

  for (size_t p = 0; p < n; p++) {
    double x = x_array[p];
    double y = y_array[p];
    sumX  += x; 
    sumXX += x * x;
    sumXY += x * y;
    sumY  += y;
  }

  gain_result = (n*sumXY - sumX*sumY) / (n*sumXX - sumX*sumX);
  offset_result = (sumY*sumXX - sumX*sumXY) / (n*sumXX - sumX*sumX);

  return std::isfinite(gain_result) && std::isfinite(offset_result);
} // end computeLinearRegression()

void AT1xAdcCal::calibrate(Core::HWContext & hwc)
{
  //Core::TesterBusIf().enableLog();

#if 0
  Cosmos::CpuTickTime sT1;
#endif

  //dcvHwAccess->displayAllRly(hwc, "calibrate: begin");
  dcvHwAccess->saveConnectState(hwc);

  dcvHwAccess->minimizeCrosstalkFromTdComparator(hwc);

  dcvHwAccess->disconnectAll(hwc);
  dcvHwAccess->SetVil(hwc, 0.0);
  dcvHwAccess->SetVil(hwc, 0.0);
  dcvHwAccess->SetDriveMode(hwc, AT1x_DIGITAL_DRV_MODE_LOW);
  
  Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());

  int const maxRsrcs(rsrc.getNumResourceItems());
  std::map <int, std::vector<AT1x::PinInfoStatusData>> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D[AT1x::ADC_SECTION0].assign(maxRsrcs, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION1].assign(maxRsrcs, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION2].assign(maxRsrcs, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION3].assign(maxRsrcs, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION4].assign(maxRsrcs, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION5].assign(maxRsrcs, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION6].assign(maxRsrcs, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION7].assign(maxRsrcs, PinInfoStatusData());

  int baseIdx(0);
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
    int const slot(slotItr.getSlotId());
    int const numPinsPerSlot((*slotItr).getNumResourceItems());
    Core::Resource const & perBoardFirstSegRsrc(perBoardFirstSegRsrcMap[slot]);
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    const unsigned int segment(2);  // THC FPGA is in bus seg 2
    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

    AT1x::AT1xCalData *calData(0);
    try { // catch the exception in case of bad calData reference and output the error message
      calData = &(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL));
    }
    catch (Cosmos::BaseException &exc) {
      calData = 0;
      std::cout<<std::endl
        <<"**** Warning: Failed to reference calData."<<std::endl
        <<" Instrument="<<instr->getInstrInfo().getName()
        <<" Slot="<<instr->getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();

   if (calData == 0)
     continue; // skip to the next slot if any exception in referencing calData

    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);

    // use default cal for MV
    calData->wfms.mv.writeDefaultsToHw(hwc);

    // S3. Need to wait for previously ADC training to be completed
    // Note: wait for BUSY bits (LIN_BUSY, WFMS_BUSY, SW_BUSY) did not work.
    // Experiment on DxV-4
    // 35.000 ms  - fail
    // 35.078 ms  - fail
    // 35.156 ms  - pass
    // 35.363 ms  - pass
    // 35.625 ms  - pass
    dcvHwAccess->waitForAdcTraining(hwc, TIMEOUT);

    // S1. Connect ch1 LIN to cal node for all channels no attenuator (ch1 HV_Term, ch1 HV_Term_500,
    //     HV_TERM_10NF) (wait 0.65ms before step 5).
    // S2. Connect all channel WFMS (wait 0.65ms before step 5).

    // connect the all channels of the segment from LIN to Central Cal
    dcvHwAccess->connectPhotoRly(hwc,
      CHSW_HV_TERM|CHSW_HV_TERM_500|CHSW_HV_TERM_10NF,
      CONNECT);

    for (int tpIdx = 0; tpIdx < MAX_TESTPOINTS; ++tpIdx) {
      double const testPoint(testPoints[tpIdx]);
      double const wfmsMvExpect(testPoint);
      double const wfmsMvLoLimit(wfmsMvExpect - WFMS_BASE_LIMIT);
      double const wfmsMvHiLimit(wfmsMvExpect + WFMS_BASE_LIMIT);
      bool const isNoAtten(fabs(testPoint) <= NO_ATTEN_FV_MAX);
      int const rangeIdx(testPoint >= 0.0 ? 0 : 1);

      // S4. Set cal'ed ch1 LIN Vlow=0V and Force Vlow (wait 1ms before step 5).
      // S6. Repeat steps 4 to 5 for other set points <8.5V
      // S8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
      dcvHwAccess->SetVil(hwc, testPoint);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

      dcvHwAccess->connectPhotoRly(hwc, CHSW_WFMS, CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

#if 0
      std::stringstream msg;
      msg << "MeasureVoltage: before measure"
        << (isNoAtten ? " with no atten" : " with atten")
        << (rangeIdx == 0 ? " and pos range" : " and neg range");
      dcvHwAccess->displayAllRly(hwc, msg.str());
#endif

      double const period(RESOLUTION * WFMS_AVG_COUNT);
      std::map<int, double> wfDataMap;
      dcvHwAccess->MeasureWaveform(
        hwc,
        0.0, // riseVol
        0.0, // riseVmid
        0.0, // riseVoh
        0.0, // fallVol
        0.0, // fallVmid
        0.0, // fallVoh
        period,
        RESOLUTION,
        INVALID_MEASURE,
        TIMEOUT,
        wfDataMap);

      int perSlotPinIdx(0);
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr, ++perSlotPinIdx) {
        int const chan(rItr.getInstrRelativeId());
        double wfmsAvgMeas(wfDataMap[chan]);
        if (TesterBusIf::isSimMode())
          wfmsAvgMeas = wfmsMvExpect;

        Cosmos::ConstArrayOfDouble const &inputVoltageCoeff(
          calData->wfmsInputVoltage.inputVoltage.getElement()[chan].getDArray());
        double thctlCalcMeas(inputVoltageCoeff[tpIdx]);
#if 0
        double const hwOffset(calData->wfmsHwOffset.hwOffset.getElement()[chan].getD(0));
        std::cout << "slot = " << slot
          << ", chan=" << (chan+1)
          << ", loLimit=" << wfmsMvLoLimit
          << ", meas=" << wfmsAvgMeas
          << ", expect=" << wfmsMvExpect
          << ", hiLimit=" << wfmsMvHiLimit
          << ", hwOffset=" << hwOffset
          << std::endl;
#endif
        bool logStatus(true);
        if (wfmsAvgMeas < wfmsMvLoLimit || wfmsAvgMeas > wfmsMvHiLimit) {
          std::cout << "Error: WFMS voltage measure (" << wfmsAvgMeas
            << "V) is out of limits (" << wfmsMvLoLimit
            << "V, " << wfmsMvHiLimit
            << "V) on slot=" << slot
            << ", chan=" << (chan+1)
            << std::endl;
          logStatus = false;
        }
        int const dataIdx(baseIdx + perSlotPinIdx);

        /* mapping tpIdx to testPoints and secIdx
           tpIdx  testPoints  secIdx
           -----  ----------  ----------------------
           0      tp1         0
           1      tp2         0, 1
           2      tp3            1, 2
           3      tp4               2, 3
           4      tp5                  3, 4
           5      tp6                     4, 5   
           6      tp7                        5, 6
           7      tp8                           6, 7
           8      tp9                              7
        */
        int secIdx(0);
        if (tpIdx == 0 || (tpIdx + 1) == MAX_TESTPOINTS) { // begin and end test points
          secIdx = (tpIdx == 0) ? tpIdx : (tpIdx - 1);
          pinInfoStatusData1D[secIdx][dataIdx].slot = slot;
          pinInfoStatusData1D[secIdx][dataIdx].chNum = chan;
          pinInfoStatusData1D[secIdx][dataIdx].expect1D.push_back(thctlCalcMeas - WFMS_ADDER);
          pinInfoStatusData1D[secIdx][dataIdx].meas1D.push_back(wfmsAvgMeas - WFMS_ADDER);
          pinInfoStatusData1D[secIdx][dataIdx].isPass &= logStatus; 
#if 0
          std::cout << "secIdx=" << secIdx
            << ", expect=" << (thctlCalcMeas - WFMS_ADDER)
            << ", meas=" << (wfmsAvgMeas - WFMS_ADDER)
            << ", isPass=" << logStatus
            << std::endl;
#endif
        } else { // other test points
          secIdx = tpIdx - 1;
          pinInfoStatusData1D[secIdx][dataIdx].slot = slot;
          pinInfoStatusData1D[secIdx][dataIdx].chNum = chan;
          pinInfoStatusData1D[secIdx][dataIdx].expect1D.push_back(thctlCalcMeas - WFMS_ADDER);
          pinInfoStatusData1D[secIdx][dataIdx].meas1D.push_back(wfmsAvgMeas - WFMS_ADDER);
          pinInfoStatusData1D[secIdx][dataIdx].isPass &= logStatus;
#if 0
          std::cout << "secIdx=" << secIdx
            << ", expect=" << (thctlCalcMeas - WFMS_ADDER)
            << ", meas=" << (wfmsAvgMeas - WFMS_ADDER)
            << ", isPass=" << logStatus
            << std::endl;
#endif
          secIdx = tpIdx;
          pinInfoStatusData1D[secIdx][dataIdx].slot = slot;
          pinInfoStatusData1D[secIdx][dataIdx].chNum = chan;
          pinInfoStatusData1D[secIdx][dataIdx].expect1D.push_back(thctlCalcMeas - WFMS_ADDER);
          pinInfoStatusData1D[secIdx][dataIdx].meas1D.push_back(wfmsAvgMeas - WFMS_ADDER);
          pinInfoStatusData1D[secIdx][dataIdx].isPass &= logStatus;
#if 0
          std::cout << "secIdx=" << secIdx
            << ", expect=" << (thctlCalcMeas - WFMS_ADDER)
            << ", meas=" << (wfmsAvgMeas - WFMS_ADDER)
            << ", isPass=" << logStatus
            << std::endl;
#endif
        }
      } // for (Core::RsrcItemIter rItr

      // Chk/Cal/Vrf:
      // Clean up:
      // S8. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF)
      //     (wait 0.65ms before step 10).

      // per channel and segment
      dcvHwAccess->connectPhotoRly(hwc, CHSW_WFMS, DISCONNECT);

      dcvHwAccess->SetVil(hwc, 0.0);
    } // for (int tpIdx = 0

    // Chk/Cal/Vrf:
    // Clean up:
    // S8. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF)
    //     (wait 0.65ms before step 10).
    dcvHwAccess->connectPhotoRly(hwc, CHSW_HV_TERM|CHSW_HV_TERM_500|CHSW_HV_TERM_10NF, DISCONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

    baseIdx += numPinsPerSlot;
  } //for (Core::SlotRsrcIter)
  
  dcvHwAccess->disconnectAll(hwc);

  std::set<int> calDataSlots;
  for (int secIdx(0); secIdx < AT1x::MAX_ADC_SECTIONS; ++secIdx) {
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D[secIdx].begin();
         it != pinInfoStatusData1D[secIdx].end(); ++it) {
#if 0
      std::cout << "slot=" << (*it).slot
        << ", chan=" << ((*it).chNum+1)
        << ", isPass=" << (*it).isPass
        << std::endl;
#endif
      if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
        AT1x::AT1xCalData *calData(0);
        try { // catch the exception in case of bad calData reference and output the error message
          calData = &(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
        }
        catch (Cosmos::BaseException &exc) {
          calData = 0;
          std::cout<<std::endl
            <<"**** Warning: Failed to reference calData."<<std::endl
            <<" Instrument="<<instr->getInstrInfo().getName()
            <<" Slot="<<instr->getInstrInfo().getSlotId()
            <<", error:"<<exc.getErrorData().getDetail()
            <<std::endl;
        }
        Cosmos::BaseException::clearException();

        double gain(1.0);
        double offset(0.0);
        // compute gain and offset using the linear regression
        if( !computeLinearRegression((*it).meas1D, (*it).expect1D, gain, offset) ) {
          std::cout << "Error: fail in computeLinearRegression" << std::endl;
          return;
        }

#if 0
        std::cout.precision(5);
        std::cout << "slot=" << (*it).slot
          << ", chan=" << ((*it).chNum+1)
          << ", secIdx=" << secIdx
          << ", isPass=" << (*it).isPass
          << ", offset=" << offset
          << ", gain=" << gain
          << std::endl;
#endif

        bool status(true);
        if (offset < OFFSET_LO_LIMIT || offset > OFFSET_HI_LIMIT) {
          std::cout << "Error: offset (" << offset
            << ") is out of limits (" << OFFSET_LO_LIMIT
            << ", " << OFFSET_HI_LIMIT
            << ")." << std::endl;
          status = false;
        }
        if (gain < GAIN_LO_LIMIT || gain > GAIN_HI_LIMIT) {
          std::cout << "Error: gain (" << gain
            << ") is out of limits (" << GAIN_LO_LIMIT
            << ", " << GAIN_HI_LIMIT
            << ")." << std::endl;
          status = false;
        }
        if (status && calData) {
          std::vector<double> coeffs1D;
          coeffs1D.push_back(offset);
          coeffs1D.push_back(gain);
          coeffs1D.push_back(0.0); // COEFF_C2 - not used
          coeffs1D.push_back(0.0); // COEFF_C3 - not used
          Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
          calData->wfms.mv.accessElement()[secIdx][(*it).chNum].setDArray(coeffs);
          calDataSlots.insert((*it).slot);
        }

#if 0
        if (calData) {
          Cosmos::ConstArrayOfDouble const &mvCoeff(calData->wfms.mv.getElement()[secIdx][(*it).chNum].getDArray());
          std::cout << "MV Cal: chan=" << ((*it).chNum+1) << ", mvOffset=" << mvCoeff[Core::InstrCal::COEFF_C0] << ", mvGain=" << mvCoeff[Core::InstrCal::COEFF_C1] << ", mvC2=" << mvCoeff[Core::InstrCal::COEFF_C2] << ", mvC3=" << mvCoeff[Core::InstrCal::COEFF_C3] << std::endl;
        }
#endif
      } // if (!(*it).meas1D.empty()
    } // for (std::vector
  } // for (int secIdx(0)

  // write new real cal to hardware
  for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
    AT1x::AT1xCalData *calData(0);
    try { // catch the exception in case of bad calData reference and output the error message
      calData = &(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    }
    catch (Cosmos::BaseException &exc) {
      calData = 0;
      std::cout<<std::endl
        <<"**** Warning: Failed to reference calData."<<std::endl
        <<" Instrument="<<instr->getInstrInfo().getName()
        <<" Slot="<<instr->getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();

    if (calData) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      LTXC::Core::Resource myRsrcsToTest(calData->wfms.mv.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      try { // catch the exception in case of bad calData from file and output the error message
        calData->wfms.mv.writeDataToHw(hwc);
      }
      catch (Cosmos::BaseException &exc) {
        std::cout<<std::endl
          <<"**** Warning: Failed writing calData to hardware."<<std::endl
          <<" Instrument="<<instr->getInstrInfo().getName()
          <<" Slot="<<instr->getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();
    }
  }

  dcvHwAccess->restoreConnectState(hwc);
  //dcvHwAccess->displayAllRly(hwc, "calibrate: end");

#if 0
  Cosmos::CpuTickTime eT1;
  double d1(eT1.time(sT1));
  std::cout << "AT1xAdcCal::calibrate(): time=" << d1 << std::endl;
  LTXC::Cosmos::ThreadTagger(LTXC::Cosmos::ThreadTagger::getProcessTagFile())
    << 1 << "AT1xAdcCal::calibrate(): time=" << d1  << std::endl;
#endif

  //Core::TesterBusIf().disableLog();
}
