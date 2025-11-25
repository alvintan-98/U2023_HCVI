/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_MasterDac.cpp
//
// Purpose: Calibrate the PEIC(PMU) Master DAC.
//
// History:
//          04/7/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "../cal/PD3x_Cal_TestID_Registry.h"
#include "../verify/PD3x_Vrf_TestID_Registry.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "PD3x_MasterDac.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


namespace {

    struct PinInfoStatusDataMeasInt {
        PinInfoStatusData statusData;
        std::vector<int> measInt1D;
    };

    void setFVReg(const utl_IPinML& iPins, const int regData, const int mode, bool useLUTCode, int usDelay = 5000)
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

        const Core::Resource groupRsrc(hwc.getResource());
        Core::Register &reg(hwc.getRegister());

        PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "setPmuCmdWrite, PE_BUSY");
        PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "setPmuCmdWrite, PMU_SPI_BUSY");

        int fvCmd = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_SEQUENTIAL, PMU_RAM, PMU_PERPIN, 0, 0x0); //write to PMU FV0 ch reg directly

        for (int idxPmuCh = 0; idxPmuCh < 8; ++idxPmuCh) {
            for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
                int const slot((*sItr).getSlotId());
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
                    int const chan(rItr.getInstrRelativeId());
                    int const chanPMU(chan%8);
                    int const numPMU(chan/8);

                    if (chanPMU != idxPmuCh)
                        continue;

                    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                    reg.setResource(hwc.getResource());

                    int valCmd = fvCmd | (chanPMU << PE_SPI_CMD_ADDR_OFFSET);
                    int valDat = (useLUTCode) ? (calData.dac.masterDacLUT.getElement()[mode][numPMU].getI(regData&0x7FF) | (regData&0xF800)) : regData;

                    //std::cout << "Slot = " << slot << " Chan = " << chan+1 << " valDat = " << std::hex << valDat << std::dec << " useLUT = " <<  useLUTCode << std::endl;

                    reg.write(PE_SPI_WDAT, valDat);
                    reg.write(PE_SPI_CMD, valCmd);
                }
            }
        }
        PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "PMU SPI per channel command");

        hwc.usDelay().wait(reg.getTag(usDelay).get()); //delay time for FV to settle
    }


    void getMSBCalCorFactor(const utl_IPinML& iPinsPmuCh, double fvLsb, int vRange, bool useLUTCode, bool isSim, int verbose, std::map<int,std::map<int,double>> &masterDacMsbCorFactor)
    {

        PinML pinMLPmuCh(UTL_GetPinMLFromPgid(iPinsPmuCh.GetPgid()));

        int masterDacUnCalLsbErrorBaseDlogId(5000000);

        std::map<int,std::map<int,std::map<int,int>>> masterDacMsbBitUncalError;

        int mDacHigherBitsCorThreshold1(30);
        int mDacHigherBitsCorThreshold2(80);

        DiagSupportLib::GetCharParameter("MDacHigherBitsCorThreshold1", mDacHigherBitsCorThreshold1);
        DiagSupportLib::GetCharParameter("MDacHigherBitsCorThreshold2", mDacHigherBitsCorThreshold2);

        std::string masterDacCodeBitBaseStr("MasterDacCodeBit");
        for (int dacBitIdx = 11; dacBitIdx <= 15; ++dacBitIdx) {
            std::stringstream dacCodeBitNumStr;
            std::string dacCodeBitStr(masterDacCodeBitBaseStr);
            int masterDacCodeBit(0.0);
            dacCodeBitNumStr << dacBitIdx;
            dacCodeBitStr += dacCodeBitNumStr.str();

            DiagSupportLib::GetCharParameter(dacCodeBitStr.c_str(), masterDacCodeBit);

            int masterDacUnCalLsbErrorDlogId = 10000 * dacBitIdx+masterDacUnCalLsbErrorBaseDlogId;
            std::stringstream masterDacLsbErrorDlogMsg;
            masterDacLsbErrorDlogMsg << "VERBOSE Master DAC Bit " << dacBitIdx << " Uncalibrated LSB Error";

            // Set FV0 to hex code [A](1<<DACbit# - 1) and MV.
            setFVReg(iPinsPmuCh, (masterDacCodeBit-1), vRange, useLUTCode, 10000);

            FloatM1D mvDacBitLowM1D(pinMLPmuCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLPmuCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLPmuCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLPmuCh, mvDacBitLowM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter mvDacBitLowM1DIter(mvDacBitLowM1D, pinItr);

            // Set FV0 to hex code [B](1<<DACbit#) and MV.
            setFVReg(iPinsPmuCh, masterDacCodeBit, vRange, useLUTCode, 10000);

            FloatM1D mvDacBitHighM1D(pinMLPmuCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLPmuCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLPmuCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLPmuCh, mvDacBitHighM1D, 0.0);

            utl_IRWFloatM1DIter mvDacBitHighM1DIter(mvDacBitHighM1D, pinItr);

            // Find the LSB Error Value (-1*(((MV[B]-MV[A])/NominalLSB) - 1) where NominalLSB=32V/((2^16)-1)=488.29uV (VRange3).
            for (pinItr = iPinsPmuCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                bool logStatus(true);

                double mvDacBitLow(*mvDacBitLowM1DIter);
                double mvDacBitHigh(*mvDacBitHighM1DIter);
                double mvDacBitDelta = mvDacBitHigh - mvDacBitLow;
                int dacBitUnCalLsbError = (round(mvDacBitDelta / fvLsb) - 1);

                masterDacMsbBitUncalError[slot][chan][dacBitIdx] = dacBitUnCalLsbError;

                if (verbose & SUPPORT_INFO) {

                    if (isSim)
                        dacBitUnCalLsbError = 0;

                    logStatus &= GenericDlog::DLog(
                            /* testID   */ masterDacUnCalLsbErrorDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ dacBitUnCalLsbError,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_NONE,
                            /* comment  */ masterDacLsbErrorDlogMsg.str().c_str());
                }
            }
        }

        utl_IPinMLIter pinItr;
        for (pinItr = iPinsPmuCh.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            bool logStatus(true);

            //Calcuated max error expected to be observed on bit 15.
            int masterDacMsbBitUncalAccError =
                8*masterDacMsbBitUncalError[slot][chan][11] +
                4*masterDacMsbBitUncalError[slot][chan][12] +
                2*masterDacMsbBitUncalError[slot][chan][13] +
                1*masterDacMsbBitUncalError[slot][chan][14] +
                1*masterDacMsbBitUncalError[slot][chan][15];

            masterDacMsbCorFactor[slot][chan] = 0.0;

            //Apply correction factor based on expected max error.
            if (masterDacMsbBitUncalAccError < -mDacHigherBitsCorThreshold1)
                masterDacMsbCorFactor[slot][chan] = -3*fvLsb;
            else if (masterDacMsbBitUncalAccError > mDacHigherBitsCorThreshold1)
                masterDacMsbCorFactor[slot][chan] = 3*fvLsb;

            if (masterDacMsbBitUncalAccError < -mDacHigherBitsCorThreshold2)
                masterDacMsbCorFactor[slot][chan] = -6*fvLsb;
            else if (masterDacMsbBitUncalAccError > mDacHigherBitsCorThreshold2)
                masterDacMsbCorFactor[slot][chan] = 6*fvLsb;

            if (verbose & SUPPORT_INFO) {

                if (isSim)
                    masterDacMsbBitUncalAccError = 0;

                logStatus &= GenericDlog::DLog(
                        /* testID   */ masterDacUnCalLsbErrorBaseDlogId+20000,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ masterDacMsbBitUncalAccError,
                        /* expected */ TR_NO_FLOAT,
                        /* loLim    */ TR_NO_FLOAT,
                        /* hiLim    */ TR_NO_FLOAT,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_NONE,
                        /* comment  */ "VERBOSE Master DAC Bit Uncalibrated Cumulative LSB Error");
            }
        }
    }

}


bool PD3x_MasterDac::runtestMDacLsb(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int verbose(0);
    double mvRangeVoltage(6.0);
    int pmuDacPNLsbMeasSamples(1);
    int pmuDacPNLsbStartVal(-64);
    int pmuDacPNLsbEndVal(63);

    int pmuDacPNLsbValExpect(0.0);
    int pmuDacPNLsbValLoLimit(0.0);
    int pmuDacPNLsbValHiLimit(0.0);
    int pmuDacPNLsbValDlogId(0);

    std::map<int,std::map<int,int>> masterDacLsbCal; // indexed by slot, channel, and code;

    std::map<int,std::map<int,std::map<int,double>>> masterDacLsbSaveCodeMeas; // indexed by slot, channel, code, and measurement;

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("PmuDacPNLsbMeasSamples", pmuDacPNLsbMeasSamples);
    DiagSupportLib::GetCharParameter("PmuDacPNLsbStartVal", pmuDacPNLsbStartVal);
    DiagSupportLib::GetCharParameter("PmuDacPNLsbEndVal", pmuDacPNLsbEndVal);

    DiagSupportLib::GetTaskLimits("MDacLsbLimits", pmuDacPNLsbValExpect, pmuDacPNLsbValLoLimit, pmuDacPNLsbValHiLimit, 0.0, 0.0, 0.0);

    std::vector<int> pmuDacPNChs;

    //Pmu channels 4 and 5 are used to get DAC P and DAC N monitor output voltage, respectively.
    for (int chIdx = 4; chIdx < MAX_RESOURCES_PER_BOARD; chIdx+=8) {
        pmuDacPNChs.push_back(chIdx);
        pmuDacPNChs.push_back((chIdx+1));
    }

    PinGroupFilter filtGrpPmuDacPN(iPins, pmuDacPNChs);
    utl_IPinML iPinPmuDacPN(filtGrpPmuDacPN.PinMLGroup());
    PinML pinPmuDacPN = UTL_GetPinMLFromPgid(iPinPmuDacPN.GetPgid());

    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds lower bits mv data for calculations
    pinInfoStatusData1D.assign(iPinPmuDacPN.GetNumPins(), PinInfoStatusData());

    int vRange = (pwrMode == 2) ? VRANGE_25V : VRANGE_12p5V;

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set PMUs and ADCs to Default state.
    VI.InitializeMeasure(pinPmuDacPN);
    VI.Disconnect(pinPmuDacPN);

    //2. Set MV to 128 Samples and Range (Mode1: +/-12.5V or Mode2: 0V to 25V) [to not use the MON-OE path].
    VI.SetMeasureSamples(pinPmuDacPN, pmuDacPNLsbMeasSamples);
    VI.SetMeasureVRange(pinPmuDacPN, mvRangeVoltage);
    VI.SetMeasureDelay(pinPmuDacPN, 8.19e-6);

    //3. Open K_PMU and K_ADC for all channels.
    VI.Connect(pinPmuDacPN, VI_TO_DUT, VI_MODE_VM);
    PD3xDcvUtil::connectChannelSwitch(iPinPmuDacPN, K_ADC | K_PMU, DISCONNECT);

    //4. Close MON-OE for all channel 4 and 5 PMU DAC-P/DAC-N channels.
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinPmuDacPN, PMU_SEQUENTIAL, PMU_MON_OE_WE, 0x1, 0x0, 0x0);

    //5. Set all DAC-P and DAC-N channels PMU mon input to Vpos to Diag, Vneg to GND, and Diag to Central Diag, scale gain 1 (MON-Scale 100b).
    PD3xDcvUtil::setPmuMonVoutSrc(iPinPmuDacPN, PMU_SEQUENTIAL, PMU_SEL_DIAG_WE | PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x3, 0x2, 0x0);

    //6. Set PMU DAC channels to mon shift to 0V (MON-Shift 1010b).
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinPmuDacPN, PMU_SEQUENTIAL, PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x0, PMU_MON_SHIFT_0V, 0x4);

    //7. Set DAC LSB Cal Enable bit in all PMUs.
    PD3xDcvUtil::setPmuDacLsbCalEna(iPinPmuDacPN, 0x1);


    //11. Repeat 8-10 for all code from negative full scale (0x20) to positive full scale (0x1F).
    for (int valIdx = pmuDacPNLsbStartVal; valIdx <= pmuDacPNLsbEndVal; ++valIdx) {

        //8. Set PMU DAC-P and DAC-N cal code to negative full scale (0x20) and wait 5ms for voltages to settle.
        PD3xDcvUtil::setPmuDacLsbCal(iPinPmuDacPN, PMU_DAC_LSB_CAL_N_WE | PMU_DAC_LSB_CAL_P_WE, valIdx, valIdx);
        hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms

        //9. MV with ADC on all 4 and 5 PMU channels.
        FloatM1D pmuDacPNMeasM1D(pinPmuDacPN.GetNumPins(), 0.0);

        VI.ClearMeasurements(pinPmuDacPN);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinPmuDacPN, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinPmuDacPN, pmuDacPNMeasM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter pmuDacPNMeasM1DIter(pmuDacPNMeasM1D, pinItr);

        //10. Save measurement per DAC-P/DAC-N and applied code.
        int pinIdx(0);
        for (pinItr = iPinPmuDacPN.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double pmuDacPNMeas(*pmuDacPNMeasM1DIter);

            if(isSim)
                pmuDacPNMeas = 0.0;

            if (verbose & SUPPORT_INFO) {

                std::stringstream pmuDacPNMeasDlogMsg;
                pmuDacPNMeasDlogMsg << "VERBOSE Monitor DAC P/N Output Voltage Code " << valIdx;

                status &= GenericDlog::DLog(
                        /* testID   */ pmuDacPNLsbValDlogId+chan,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ pmuDacPNMeas,
                        /* expected */ TR_NO_FLOAT,
                        /* loLim    */ TR_NO_FLOAT,
                        /* hiLim    */ TR_NO_FLOAT,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ pmuDacPNMeasDlogMsg.str().c_str());
            }

            int const dataIdx(pinIdx);
            pinInfoStatusData1D[dataIdx].slot = slot;
            pinInfoStatusData1D[dataIdx].chNum = chan;
            pinInfoStatusData1D[dataIdx].expect1D.push_back(valIdx);
            pinInfoStatusData1D[dataIdx].meas1D.push_back(pmuDacPNMeas);

            masterDacLsbSaveCodeMeas[slot][chan][valIdx] = pmuDacPNMeas;
        }
    }

    std::set<int> calDataSlots;
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
        int const slot((*it).slot);
        int const chan((*it).chNum);
        int const pmuNum(chan/8);
        int const dacSel = ((chan%8) == 4) ? MDAC_LSB_DAC_P : MDAC_LSB_DAC_N;
        bool logStatus(true);
        calDataSlots.insert(slot);

        //12. Find the DAC-P and DAC-N cal code closest to the midpoint between negative and positive full scale code voltage.
        if (!(*it).meas1D.empty()) {

            std::string pmuDacPNLsbValDlogMsg = (dacSel == MDAC_LSB_DAC_P) ? "DAC-P" : "DAC-N";
            pmuDacPNLsbValDlogMsg += " LSB Adjustement Value";
            int pmuDacSelDlogId = (dacSel == MDAC_LSB_DAC_P) ? 1000 : 2000;

            //Get the Master DAC actual LSB from Lower Bits measurements
            double pmuDacPNMaxMeas = *std::max_element(it->meas1D.begin(), it->meas1D.end());
            double pmuDacPNMinMeas = *std::min_element(it->meas1D.begin(), it->meas1D.end());

            double pmuDacPNMid = (pmuDacPNMaxMeas-pmuDacPNMinMeas)/2;

            ///double lowestAbsError(1.0e9);
            int lowestErrorCode(pmuDacPNLsbValLoLimit-1);
            double codeDiff(0.0);
            for (int valIdx = (pmuDacPNLsbStartVal+1); valIdx <= pmuDacPNLsbEndVal; ++valIdx) {

                double codeVoltage(masterDacLsbSaveCodeMeas[slot][chan][valIdx]);
                double codeVoltagePrev(masterDacLsbSaveCodeMeas[slot][chan][valIdx-1]);

                codeDiff += codeVoltage-codeVoltagePrev;
                double codeDiffAbs = fabs(codeDiff);
                ///double codeError = fabs(codeVoltage-pmuDacPNMid);

                if (/*codeError < lowestAbsError &&*/ codeDiffAbs > pmuDacPNMid) {
                    ///lowestAbsError = codeError;
                    lowestErrorCode = valIdx;
                    break;
                }
            }

            int pmuDacPNLsbVal(lowestErrorCode);

            if(isSim)
                pmuDacPNLsbVal = pmuDacPNLsbValExpect;

            logStatus &= GenericDlog::DLog(
                    /* testID   */ pmuDacPNLsbValDlogId+pmuDacSelDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ pmuDacPNLsbVal,
                    /* expected */ pmuDacPNLsbValExpect,
                    /* loLim    */ pmuDacPNLsbValLoLimit,
                    /* hiLim    */ pmuDacPNLsbValHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_NONE,
                    /* comment  */ pmuDacPNLsbValDlogMsg.c_str());


            status &= logStatus;

            //13. Write chosen cal code to DAC-P and DAC-N.
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            calData.dac.masterDacLSB.accessElement()[vRange][pmuNum].setI(pmuDacPNLsbVal, dacSel);
        }
    }

    // write new real cal to hardware
    for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
        PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

        {
            Core::Resource const & rsrc(calData.dac.masterDacLSB.getManagedRsrcs());
            Core::HWContext::ResourcePusher pusher(hwc, rsrc);
            calData.dac.masterDacLSB.writeDataToHw(hwc);
        }
    }

    //14. Clear DAC LSB Cal Enable bit in all PMUs.
    PD3xDcvUtil::setPmuDacLsbCalEna(iPinPmuDacPN, 0x0);

    //15. Set PMU all PMU channels to mon shift to default (2.5V MON-Shift 1111b).
    //16. Open MON-OE for all PMU channels.
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinPmuDacPN, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE, 0x0, PMU_MON_SHIFT_DEFAULT, 0x0);

    //17. Set all PMU channels mon input to Default.
    PD3xDcvUtil::setPmuMonVoutSrc(iPinPmuDacPN, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, PMU_SEL_VPOS_DEFAULT, PMU_SEL_VNEG_DEFAULT);

    //18. Set PMUs and ADCs to Default state.
    VI.InitializeMeasure(pinPmuDacPN);
    VI.Disconnect(pinPmuDacPN);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


bool PD3x_MasterDac::runtest(const utl_IPinML& iPins, int dcvMode)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    double mvRangeVoltage(0.0);
    int verbose(0);
    int mDacLowerBitsMeasSamples(1);
    int mDacHigherBitsMeasSamples(1);
    int mDacLowerBitsBaseDacCode(0x8000);
    int mDacLowerBitsSearchRange(256);


    std::map<int,std::map<int,int>> masterDacBitCal;

    std::map<int,std::map<int,std::map<int,double>>> masterDacLowerBitsSaveCodeMeas; // indexed by slot, channel, code, and measurement;

    std::map<int,std::map<int,double>> masterDacMsbCorFactor; // indexed by slot, channel, and value;

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MDacLowerBitsMeasSamples", mDacLowerBitsMeasSamples);
    DiagSupportLib::GetCharParameter("MDacLowerBitsBaseDacCode", mDacLowerBitsBaseDacCode);
    DiagSupportLib::GetCharParameter("MDacLowerBitsSearchRange", mDacLowerBitsSearchRange);
    DiagSupportLib::GetCharParameter("MDacHigherBitsMeasSamples", mDacHigherBitsMeasSamples);


    double mDacLowerBitsMaxErrorExpect(0.0);
    double mDacLowerBitsMaxErrorLoLimit(0.0);
    double mDacLowerBitsMaxErrorHiLimit(0.0);
    int mDacLowerBitsMaxErrorDlogId(4000);

    double mDacLowerBitsAvgLsbExpect(0.0);
    double mDacLowerBitsAvgLsbLoLimit(0.0);
    double mDacLowerBitsAvgLsbHiLimit(0.0);
    int mDacLowerBitsAvgLsbDlogId(5000);

    DiagSupportLib::GetTaskLimits("MDacLowerBitsMaxError", mDacLowerBitsMaxErrorExpect, mDacLowerBitsMaxErrorLoLimit, mDacLowerBitsMaxErrorHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MDacLowerBitsAvgLsb", mDacLowerBitsAvgLsbExpect, mDacLowerBitsAvgLsbLoLimit, mDacLowerBitsAvgLsbHiLimit, 0.0, 0.0, 0.0);

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PinGroupFilter filtGrpPmuCh(iPins, 8, 0); //get first channel of each PMU
    utl_IPinML iPinsPmuCh = filtGrpPmuCh.PinMLGroup();
    PinML pinMLPmuCh(UTL_GetPinMLFromPgid(iPinsPmuCh.GetPgid()));

    std::vector<PinInfoStatusDataMeasInt> pinInfo(iPinsPmuCh.GetNumPins());// holds all pin data

    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds lower bits mv data for linearity calculation
    pinInfoStatusData1D.assign(iPinsPmuCh.GetNumPins(), PinInfoStatusData());

    bool useLUTCode = (dcvMode == VERIFY);

    const double FV_RANGE_LSB = 32.0/((1 << 16)-1);

    const int mDacLowerBitsMinCode(0x0);
    const int mDacLowerBitsMaxCode(0x7FF);
    const int mDacLowerBitsMinMaxSearchRange(256);
    double vmidVal = (pwrMode == 1) ? 1.0 : 13.0; //programmed Vmid voltages at rail mode change
    const double fvMinVal(-16.0); //lowest value of FV without vmid offset

    int vRange = (pwrMode == 2) ? VRANGE_25V : VRANGE_12p5V;;

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Set PMU and ADC to default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //2. Set MV to 64 Samples and Range (Mode1: +/-12.5V or Mode2: 0V to 25V) [to not use the MON-OE path].
    VI.SetMeasureSamples(pinMLPmuCh, mDacLowerBitsMeasSamples);
    VI.SetMeasureVRange(pinMLPmuCh, mvRangeVoltage);
    VI.SetMeasureDelay(pinMLPmuCh, 8.19e-6);

    //4. Set PMU Cal Gain reg to 1.0 (0x7FFF) and Offset reg to 0V (0x7FFF) on all channels.
    //This is done by the rail mode change routines in the driver.

    //5. Set first channels of each PMU IC to FV and Vmid=(Mode1:1V[0x0] or Mode2:13V[0xC]).
    //This is done by the rail mode change routines in the driver.

    //6. Set PMU to FV mode and FeedBack DOUT.
    VI.ForceV(pinMLPmuCh, 0.0);

    //7. Set MI to 400 uA range.
    VI.SetMeasureIRange(pinMLPmuCh, 400.0e-6);

    //3. Close K_PMU and K_ADC.
    VI.Connect(pinMLPmuCh, VI_TO_DUT, VI_MODE_LOCAL);

    if (!(pwrMode == 2 && mvRangeVoltage < 0.0)) //do not run if mode2 LP MV (-2V) range
        PD3xDcvUtil::connectChannelSwitch(iPinsPmuCh, K_ADC | K_PMU, CONNECT);

    //Disable load current (current clamp).
    PD3xDcvUtil::setPmuILenILAdjVrange(iPinsPmuCh, PMU_PARALLEL, PMU_IEN_WE, 0x0, 0x0, 0x0);

    //Enable load bypass path for FV.
    PD3xDcvUtil::setPmuFBLoadBP(iPinsPmuCh, PMU_PARALLEL, PMU_LOAD_BP_WE, 0x0, 0x1);


    //Set initial code value to begin measuring.
    setFVReg(iPinsPmuCh, mDacLowerBitsBaseDacCode, vRange, useLUTCode, 100000);

    //Iterate through all codes from 0x0 to 0x7FF (bit 0 to 10).
    for (int codeIdx = mDacLowerBitsMinCode; codeIdx <= mDacLowerBitsMaxCode; ++codeIdx) {

        int finalDacLowerBitsCode = mDacLowerBitsBaseDacCode + codeIdx;

        std::stringstream mvDacLowerBitsDlogMsg;
        mvDacLowerBitsDlogMsg << "VERBOSE Master DAC Lower Bits Code 0x" << std::hex << finalDacLowerBitsCode << std::dec << " Voltage Error from Ideal";

        //Set hex code value at MDAC (FV) and measure.
        setFVReg(iPinsPmuCh, finalDacLowerBitsCode, vRange, useLUTCode, 1000);

        FloatM1D mvDacLowerBitsM1D(pinMLPmuCh.GetNumPins(), 0.0);

        VI.ClearMeasurements(pinMLPmuCh);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLPmuCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinMLPmuCh, mvDacLowerBitsM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter mvDacLowerBitsM1DIter(mvDacLowerBitsM1D, pinItr);

        int pinIdx(0);
        for (pinItr = iPinsPmuCh.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            bool logStatus(true);

            double mvDacLowerBits(*mvDacLowerBitsM1DIter);

            //The Error logged here assumes ideal FV LSB for 32V range and ideal Vmid and Vmin.
            if (verbose & SUPPORT_INFO) {

                double lowestVoltage(fvMinVal + vmidVal);
                double mvDacLowerBitsExpect(finalDacLowerBitsCode*FV_RANGE_LSB + lowestVoltage);

                if(isSim)
                    mvDacLowerBits = mvDacLowerBitsExpect;

                logStatus &= GenericDlog::DLog(
                        /* testID   */ 1000000+chan,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ mvDacLowerBitsExpect-mvDacLowerBits,
                        /* expected */ 0.0,
                        /* loLim    */ -2.0,
                        /* hiLim    */  2.0,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ mvDacLowerBitsDlogMsg.str().c_str());
            }

            int const dataIdx(pinIdx);
            pinInfoStatusData1D[dataIdx].slot = slot;
            pinInfoStatusData1D[dataIdx].chNum = chan;
            pinInfoStatusData1D[dataIdx].expect1D.push_back(codeIdx);
            pinInfoStatusData1D[dataIdx].meas1D.push_back(mvDacLowerBits);

            masterDacLowerBitsSaveCodeMeas[slot][chan][codeIdx] = mvDacLowerBits;

        }
    }

    int endLoop = 1;
    int startLoop = (dcvMode == CALIBRATE) ?  0 : endLoop;
    for (int loopIdx = startLoop; loopIdx <= endLoop; ++loopIdx) {
        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
            int const slot((*it).slot);
            int const chan((*it).chNum);
            int const pmuNum(chan/8);
            bool logStatus(true);


            if (!(*it).meas1D.empty()) {

                double masterDACMsbCorVal = (dcvMode == CALIBRATE) ? masterDacMsbCorFactor[slot][chan] : 0.0;

                //Get the Master DAC actual LSB from Lower Bits measurements
                double mDacLowerBitsMaxMeasVal = *std::max_element(it->meas1D.end()-mDacLowerBitsMinMaxSearchRange, it->meas1D.end());
                double mDacLowerBitsMinMeasVal = *std::min_element(it->meas1D.begin(), it->meas1D.begin()+mDacLowerBitsMinMaxSearchRange);

                double mDacPmuLSB = (mDacLowerBitsMaxMeasVal-mDacLowerBitsMinMeasVal+masterDACMsbCorVal)/mDacLowerBitsMaxCode;

                std::vector<double> allLowestErrors;
                std::vector<int> mDacLowerBitsLUTCodes;

                //Iterate through all measuremetns within set search range for the code closest to the expected voltage value for bit value.
                for (int codeIdx = mDacLowerBitsMinCode; codeIdx <= mDacLowerBitsMaxCode; ++codeIdx) {

                    double codeVoltageAdj = (codeIdx)*mDacPmuLSB + mDacLowerBitsMinMeasVal;

                    int buffVal(0);
                    buffVal = codeIdx - mDacLowerBitsSearchRange;
                    int minSearchCode = (buffVal < mDacLowerBitsMinCode) ? mDacLowerBitsMinCode : buffVal;

                    buffVal = codeIdx + mDacLowerBitsSearchRange;
                    int maxSearchCode = (buffVal > mDacLowerBitsMaxCode) ? mDacLowerBitsMaxCode : buffVal;

                    double lowestAbsError(1.0e9);
                    double codeErrorVal(0.0);
                    int lowestErrorCode(0);
                    for (int searchCodeIdx = minSearchCode; searchCodeIdx <= maxSearchCode; ++searchCodeIdx) {

                        double codeVoltage(masterDacLowerBitsSaveCodeMeas[slot][chan][searchCodeIdx]);
                        double codeError = fabs(codeVoltage-codeVoltageAdj);

                        if (codeError < lowestAbsError) {
                            lowestAbsError = codeError;
                            lowestErrorCode = searchCodeIdx;
                            codeErrorVal = codeVoltage-codeVoltageAdj;
                        }
                    }

                    allLowestErrors.push_back(lowestAbsError);
                    mDacLowerBitsLUTCodes.push_back(lowestErrorCode);

                    //The Error logged here uses an adjusted FV LSB from bits 0 to 10 min and max values and a measured lowest value possible.
                    if (verbose & SUPPORT_INFO) {

                        std::stringstream mvDacLowerBitsDlogMsg;
                        mvDacLowerBitsDlogMsg << "VERBOSE Master DAC Lower Bits Code 0x" << std::hex << codeIdx << std::dec << " Voltage Lowest Error from Adjusted Ideal";

                        std::stringstream mvDacLowerBitsDiffCodeDlogMsg;
                        mvDacLowerBitsDiffCodeDlogMsg << "VERBOSE Master DAC Lower Bits Code 0x" << std::hex << codeIdx << std::dec << " Difference from Ideal";

                        if(isSim)
                            codeErrorVal = 0.0;

                        status &= GenericDlog::DLog(
                                /* testID   */ 2000000+chan,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ codeErrorVal,
                                /* expected */ 0.0,
                                /* loLim    */ -0.010,
                                /* hiLim    */  0.010,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ mvDacLowerBitsDlogMsg.str().c_str());

                        status &= GenericDlog::DLog(
                                /* testID   */ 3000000+chan,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ lowestErrorCode-codeIdx,
                                /* expected */ 0,
                                /* loLim    */ -100,
                                /* hiLim    */  100,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_NONE,
                                /* comment  */ mvDacLowerBitsDiffCodeDlogMsg.str().c_str());
                    }

                }

                double mDacLowerBitsMaxError = *std::max_element(allLowestErrors.begin(), allLowestErrors.end());

                double mDacLowerBitsLsb(0.0);
                double mDacLowerBitsOffset(0.0);

                // compute gain and offset using the linear regression
                // Note: the measured and expected input parameter are inverted to get the correct calibration coefficients
                if (!ComputeLinearRegression((*it).expect1D, (*it).meas1D, mDacLowerBitsLsb, mDacLowerBitsOffset))
                    return false;

                if (loopIdx == endLoop) {
                    if(isSim) {
                        mDacLowerBitsLsb = mDacLowerBitsAvgLsbExpect;
                        mDacLowerBitsMaxError = mDacLowerBitsMaxErrorExpect;
                    }

                    logStatus &= GenericDlog::DLog(
                            /* testID   */ mDacLowerBitsAvgLsbDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mDacLowerBitsLsb,
                            /* expected */ mDacLowerBitsAvgLsbExpect,
                            /* loLim    */ mDacLowerBitsAvgLsbLoLimit,
                            /* hiLim    */ mDacLowerBitsAvgLsbHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "Master DAC Lower Bits Average LSB");


                    logStatus &= GenericDlog::DLog(
                            /* testID   */ mDacLowerBitsMaxErrorDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mDacLowerBitsMaxError,
                            /* expected */ mDacLowerBitsMaxErrorExpect,
                            /* loLim    */ mDacLowerBitsMaxErrorLoLimit,
                            /* hiLim    */ mDacLowerBitsMaxErrorHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "Master DAC Lower Bits Maximum Error");
                }

                status &= logStatus;

                if (dcvMode == CALIBRATE && logStatus) {
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                    Cosmos::ConstArrayOfInt mDacLowerBitsCalLUT(&mDacLowerBitsLUTCodes[0], mDacLowerBitsLUTCodes.size(), false); //take ownership of existing array.

                    calData.dac.masterDacLUT.accessElement()[vRange][pmuNum].setIArray(mDacLowerBitsCalLUT);
                }
            }
        }

        // Get Correction Factor for LUT to center MSB cal
        if (dcvMode == CALIBRATE && loopIdx == startLoop)
            getMSBCalCorFactor(iPinsPmuCh, FV_RANGE_LSB, vRange, true, isSim, verbose, masterDacMsbCorFactor);

    }

    VI.SetMeasureSamples(pinMLPmuCh, mDacHigherBitsMeasSamples);

    //14. Repeat 7 to 13 for all PMU ICs and DAC bit 11 to 15.
    std::string masterDacLimitBitBaseStr("MasterDacLimitBit");
    std::string masterDacCodeBitBaseStr("MasterDacCodeBit");
    for (int dacBitIdx = 11; dacBitIdx <= 15; ++dacBitIdx) {
        std::stringstream dacLimitBitNumStr;
        std::stringstream dacCodeBitNumStr;
        std::string dacLimitBitStr(masterDacLimitBitBaseStr);
        std::string dacCodeBitStr(masterDacCodeBitBaseStr);
        int masterDacBitExpect(0.0);
        int masterDacBitLoLimit(0.0);
        int masterDacBitHiLimit(0.0);
        int masterDacCodeBit(0.0);
        dacLimitBitNumStr << dacBitIdx;
        dacLimitBitStr += dacLimitBitNumStr.str();
        dacLimitBitStr += ((dacBitIdx == 15) && !isRev3orAbove && (dcvMode == VERIFY)) ? "Rev2" : "";
        dacCodeBitNumStr << dacBitIdx;
        dacCodeBitStr += dacCodeBitNumStr.str();

        DiagSupportLib::GetTaskLimits(dacLimitBitStr.c_str(), masterDacBitExpect, masterDacBitLoLimit, masterDacBitHiLimit, 0.0, 0.0, 0.0);
        DiagSupportLib::GetCharParameter(dacCodeBitStr.c_str(), masterDacCodeBit);


        int masterDacLsbErrorDlogId = 10000 * dacBitIdx;
        masterDacLsbErrorDlogId += ((dacBitIdx == 15) && !isRev3orAbove && (dcvMode == VERIFY)) ? 500 : 0;
        std::stringstream masterDacLsbErrorDlogMsg;
        masterDacLsbErrorDlogMsg << "Master DAC Bit " << dacBitIdx << " LSB Error";

        std::stringstream masterDacLsbCorDlogMsg;
        masterDacLsbCorDlogMsg << "Master DAC Bit " << dacBitIdx << " Total Adjustment";

        //8. Set the Dac Bit Cal to default. (Already done by cal data object writeDefaultsToHw routine.)

        //Loop each bit correction routine multiple times. Except for Verify
        const int minCorLoops = 0;
        int maxCorLoops = (dacBitIdx == 11) ? 1 : 5;
        maxCorLoops *= (dcvMode == VERIFY) ? 0 : 1;
        for (int corLoopIdx = minCorLoops; corLoopIdx <= maxCorLoops; ++corLoopIdx) {

            //9. Set FV0 to hex code [A](1<<DACbit# - 1) and MV.
            setFVReg(iPinsPmuCh, (masterDacCodeBit-1), vRange, true);

            FloatM1D mvDacBitLowM1D(pinMLPmuCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLPmuCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLPmuCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLPmuCh, mvDacBitLowM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter mvDacBitLowM1DIter(mvDacBitLowM1D, pinItr);

            //10. Set FV0 to hex code [B](1<<DACbit#) and MV.
            setFVReg(iPinsPmuCh, masterDacCodeBit, vRange, true);

            FloatM1D mvDacBitHighM1D(pinMLPmuCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLPmuCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLPmuCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLPmuCh, mvDacBitHighM1D, 0.0);

            utl_IRWFloatM1DIter mvDacBitHighM1DIter(mvDacBitHighM1D, pinItr);

            //11. Find the LSB Error Value (-1*(((MV[B]-MV[A])/NominalLSB) - 1) where NominalLSB=32V/((2^16)-1)=488.29uV (VRange3).
            //12. Datalog LSB Error Value.
            int pinIdx(0);
            for (pinItr = iPinsPmuCh.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                bool logStatus(true);

                if (corLoopIdx == minCorLoops)
                    masterDacBitCal[slot][chan] = 0; //initialize in the first loop

                double mvDacBitLow(*mvDacBitLowM1DIter);
                double mvDacBitHigh(*mvDacBitHighM1DIter);
                double mvDacBitDelta = mvDacBitHigh - mvDacBitLow;
                int dacBitLsbError = (round(mvDacBitDelta / FV_RANGE_LSB) - 1);

                //Do add correction on the last loop. This will show the final LSB error from the previous corrections.
                if ((corLoopIdx != maxCorLoops) && (abs(dacBitLsbError) > 1))
                    masterDacBitCal[slot][chan] -= dacBitLsbError;

                if (corLoopIdx == maxCorLoops) {

                    if(isSim) {
                        mvDacBitLow = 0;
                        mvDacBitHigh = FV_RANGE_LSB;
                        mvDacBitDelta = FV_RANGE_LSB;
                        dacBitLsbError = 0;
                    }

                    logStatus &= GenericDlog::DLog(
                            /* testID   */ masterDacLsbErrorDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ dacBitLsbError,
                            /* expected */ masterDacBitExpect,
                            /* loLim    */ masterDacBitLoLimit,
                            /* hiLim    */ masterDacBitHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_NONE,
                            /* comment  */ masterDacLsbErrorDlogMsg.str().c_str());

                    if (dcvMode == CALIBRATE) {
                        logStatus &= GenericDlog::DLog(
                                /* testID   */ masterDacLsbErrorDlogId+1000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ masterDacBitCal[slot][chan],
                                /* expected */ masterDacBitExpect,
                                /* loLim    */ masterDacBitLoLimit,
                                /* hiLim    */ masterDacBitHiLimit,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_NONE,
                                /* comment  */ masterDacLsbCorDlogMsg.str().c_str());
                    }

                    status &= logStatus;

                    int const dataIdx(pinIdx);
                    pinInfo[dataIdx].statusData.slot = slot;
                    pinInfo[dataIdx].statusData.chNum = chan;
                    pinInfo[dataIdx].measInt1D.push_back(masterDacBitCal[slot][chan]);
                    pinInfo[dataIdx].statusData.isPass &= logStatus;
                }

                if (verbose & SUPPORT_INFO) {

                    status &= GenericDlog::DLog(
                            /* testID   */ masterDacLsbErrorDlogId+4000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mvDacBitLow,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE Master DAC Bit Low Voltage");

                    status &= GenericDlog::DLog(
                            /* testID   */ masterDacLsbErrorDlogId+5000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mvDacBitHigh,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE Master DAC Bit High Voltage");

                    status &= GenericDlog::DLog(
                            /* testID   */ masterDacLsbErrorDlogId+6000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mvDacBitDelta,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE Master DAC Bit Diff. Voltage");

                    std::stringstream masterDacLSBErroLoopDlogMsg;
                    masterDacLSBErroLoopDlogMsg << "VERBOSE Loop" << corLoopIdx << " " << masterDacLsbErrorDlogMsg.str();
                    status &= GenericDlog::DLog(
                            /* testID   */ masterDacLsbErrorDlogId+7000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ dacBitLsbError,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_NONE,
                            /* comment  */ masterDacLSBErroLoopDlogMsg.str().c_str());
                }

            }

            if (dcvMode == CALIBRATE) {
                //13. Write the LSBErrorValue in the DACbit# Cal Register in Signed Magnitude Representation binary encoding.
                PD3xDcvUtil::setPmuDacBitCal(iPinsPmuCh, dacBitIdx, masterDacBitCal);
            }
        }
    }

    if (dcvMode == CALIBRATE) {

        std::set<int> calDataSlots;

        //iterate through each pin stored in vector 
        for (std::vector<PinInfoStatusDataMeasInt>::iterator it = pinInfo.begin(); it != pinInfo.end(); ++it) {
            int const slot((*it).statusData.slot);
            int const pmuNum((*it).statusData.chNum/8);

            calDataSlots.insert(slot);

            if (!(*it).measInt1D.empty() && (*it).statusData.isPass) {

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

                Cosmos::ConstArrayOfInt pmuDacBitCalLsb(&(*it).measInt1D[0], (*it).measInt1D.size(), false); //take ownership of existing array.

                calData.dac.masterDac.accessElement()[vRange][pmuNum].setIArray(pmuDacBitCalLsb);

            }
        }

        // write new real cal to hardware
        Core::HWContext hwc;
        for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            {
                Core::Resource const & rsrc(calData.dac.masterDac.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.masterDac.writeDataToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.dac.masterDacLUT.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.masterDacLUT.writeDataToHw(hwc);
            }
            //            {//TODO: remove later; needed to improve std because MT. Evans fv0 cal values are not standard default at the moment. Can be kept but might be redudant when standard defult returns 
            //                Core::Resource const & rsrc(calData.dac.chanDacFv0.getManagedRsrcs());
            //                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
            //                calData.dac.chanDacFv0.writeDataToHw(hwc);
            //            }
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_MasterDac::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    runMDacLSBTest = false;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
    DiagSupportLib::GetCharParameter("RunMDacLSBTest", runMDacLSBTest);

    DcvMode dcvMode((DcvMode)dcvModeInt);

    switch (dcvMode) {
        case CALIBRATE:
            GenericDlog::useRegistry(PD3x_cal_Registry);
            break;
        case VERIFY:
            GenericDlog::useRegistry(PD3x_vrf_Registry);
            break;
        default:
            break;
    }

    if (dcvMode == CALIBRATE) {
        Core::HWContext hwc;
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

            //masterDacLSB does not need write to default here becuase hw register values will get overwritten during the test.
            {
                Core::Resource const & rsrc(calData.dac.masterDac.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.masterDac.writeDefaultsToHw(hwc);
            }
            {
                Core::Resource const & rsrc(calData.dac.masterDacLUT.getManagedRsrcs());
                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                calData.dac.masterDacLUT.writeDefaultsToHw(hwc);
            }
            //            {//TODO: remove later; needed to improve std because MT. Evans fv0 cal values are not standard default at the moment. Can be kept but might be redudant when standard defult returns
            //                Core::Resource const & rsrc(calData.dac.chanDacFv0.getManagedRsrcs());
            //                Core::HWContext::ResourcePusher pusher(hwc, rsrc);
            //                calData.dac.chanDacFv0.writeDefaultsToHw(hwc);
            //            }
        }  // for SlotItr
    }

    IntM1D boardRev;
    isRev3orAbove = true;
    LTXC::PD3x::RuntimeManager::Reference().getBoardRevision(iPins, boardRev);
    isRev3orAbove = boardRev.AnyGreaterOrEqual(3);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if ((dcvModeInt == CALIBRATE) && runMDacLSBTest) {
        runtestMDacLsb(iPins);
    }

    runtest(iPins, dcvModeInt);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_MasterDac::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (runMDacLSBTest) {
        //14. Clear DAC LSB Cal Enable bit in all PMUs.
        PD3xDcvUtil::setPmuDacLsbCalEna(iPins, 0x0);

        //15. Set PMU all PMU channels to mon shift to default (2.5V MON-Shift 1111b).
        //16. Open MON-OE for all PMU channels.
        PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE, 0x0, PMU_MON_SHIFT_DEFAULT, 0x0);

        //17. Set all PMU channels mon input to Default.
        PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, PMU_SEL_VPOS_DEFAULT, PMU_SEL_VNEG_DEFAULT);
    }

    //Disable load bypass path for FV.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_LOAD_BP_WE, 0x0, 0x0);

    //15. Return Vmid to nominal value (may not be what we set in this diag).
    //16. Open K_PMU and K_ADC.
    //17. Set PMU and ADC to default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);
}
