
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PSM5_PD2xMVAccuracy.cpp
//
// Purpose: Checks the board measure voltage accuracy at DUT.
//
// History:
//          08/16/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "config/phx_pd1/PD1Globals.h"
#include "config/phx_sdu/SDUGlobals.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_PD2xMVAccuracy.h"
#include "PSM5_Dlog.h"
#include <math.h>

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

namespace {

    enum PSM5LbDACs {
        DAC_A            = 0x1,
        DAC_B            = 0x2,
        DAC_ALL          = DAC_A | DAC_B,
    };

    void configSDUSPI(const utl_IPinML& iPinsSDUSPI, double clkFreq, bool enableSPI) {

        SYSBusExtendedConfigInfoStruct configSDUSpi;
        configSDUSpi.ClockFrequency = clkFreq;
        configSDUSpi.SPIMode = SYS_SPI_CPOL0_CPHA1;
        configSDUSpi.SPIEnable = enableSPI;
        configSDUSpi.AddressLength = 1;

        utl_IPinMLIter pinItr;

        for (pinItr = iPinsSDUSPI.Begin(); !pinItr.End(); ++pinItr) {
            PinM pinMSDUSPI(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
            SYS.ConfigDUTBus(pinMSDUSPI, configSDUSpi);
        }
    }

    void initPSM5LbDac(const utl_IPinML& iPinsSDUSPI) {

        UnsignedS releaseCS(0);

        utl_IPinMLIter pinItr;

        for (pinItr = iPinsSDUSPI.Begin(); !pinItr.End(); ++pinItr) {
            PinM pinMSDUSPI(UTL_GetPinMFromPgid((*pinItr).GetPgid()));

            UnsignedS1D cmdData(3);

            //Set DACs data to 0V
            cmdData[0] = 0x4;
            cmdData[1] = 0x0;
            cmdData[2] = 0x0;
            SYS.WriteDUTBus(pinMSDUSPI, releaseCS, cmdData);

            //Update registera and output
            cmdData[0] = 0x5;
            SYS.WriteDUTBus(pinMSDUSPI, releaseCS, cmdData);
        }
    }

    void setLbDacFV(const utl_IPinML& iPinsSDUSPI, double valVoltage, int selDac, int readback = 0) {

        //UnsignedS holdCS(1);
        UnsignedS releaseCS(0);
        UnsignedM1D cmdData(3);
        const double lbDacRefV = 5.0;
        const double PSM5_LB_DAC_LSB = 20.0/65535;

        //DAC is set to 2's complement +/-10V range.
        int regValue = valVoltage/PSM5_LB_DAC_LSB; 

        if (regValue < -32768)
            regValue = -32768;
        else if (regValue > 32767)
            regValue = 32767;

        int selDacCode = 0x0;
        switch(selDac) {
            case DAC_A: selDacCode = 0x0; break;
            case DAC_B: selDacCode = 0x1; break;
            case DAC_ALL: selDacCode = 0x4; break;
            default: return;
        }

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPinsSDUSPI.GetFilteredTesterBusResource());

        const Core::Resource groupRsrc(hwc.getResource());
        Core::Register &reg(hwc.getRegister());

        utl_IPinMLIter pinItr;

        for (pinItr = iPinsSDUSPI.Begin(); !pinItr.End(); ++pinItr) {
            PinM pinMSDUSPI(UTL_GetPinMFromPgid((*pinItr).GetPgid()));

            UnsignedS1D cmdData(3);

            //Set DACs data to FV
            cmdData[0] = 0x10 | selDacCode;
            cmdData[1] = (regValue >> 8)&0xFF;
            cmdData[2] = (regValue >> 0)&0xFF;
            SYS.WriteDUTBus(pinMSDUSPI, releaseCS, cmdData);
            hwc.usDelay().wait(reg.getTag(5000).get()); // 5ms

            if (readback & HW_STATE_INFO) {
                UnsignedM1D readDataArr(3);
                UnsignedS1D cmdDataRd(3);
                cmdDataRd[0] = 0x90;
                cmdDataRd[1] = 0x0;
                cmdDataRd[2] = 0x0;

                //Send read register data command.
                SYS.WriteDUTBus(pinMSDUSPI, releaseCS, cmdDataRd);
                hwc.usDelay().wait(reg.getTag(5000).get()); // 5ms

                //Read data (driver will send the 0x000000 NOP command).
                SYS.ReadDUTBus(pinMSDUSPI, releaseCS, 3, readDataArr, cmdDataRd);
                hwc.usDelay().wait(reg.getTag(5000).get()); // 5ms
                std::cout << " Expected dataA is " << std::hex << regValue << " Read dataA is 0x" << readDataArr[0] << " 0x" << readDataArr[1] << " 0x" <<readDataArr[2] << std::dec << std::endl;

                //Send read register data command.
                cmdDataRd[0] = 0x91;
                SYS.WriteDUTBus(pinMSDUSPI, releaseCS, cmdDataRd);
                hwc.usDelay().wait(reg.getTag(5000).get()); // 5ms

                //Read data (driver will send the 0x000000 NOP command).
                SYS.ReadDUTBus(pinMSDUSPI, releaseCS, 3, readDataArr, cmdDataRd);
                hwc.usDelay().wait(reg.getTag(5000).get()); // 5ms
                std::cout << " Expected dataB is " << std::hex << regValue << " Read dataB is 0x" << readDataArr[0] << " 0x" << readDataArr[1] << " 0x" <<readDataArr[2] << std::dec << std::endl;  
            }

            //Update registera and output
            cmdData[0] = 0x5;
            SYS.WriteDUTBus(pinMSDUSPI, releaseCS, cmdData);
            hwc.usDelay().wait(reg.getTag(5000).get()); // 5ms

        }
    }

    double getMedian(std::vector<double>& samples) {

        double resultMedian(123456789.0e10);
        int midSampleNum(samples.size()/2);
        std::sort(samples.begin(), samples.end());

        if (samples.empty())
            return resultMedian;

        if (samples.size()%2 == 0)
            resultMedian = (samples[midSampleNum-1]+samples[midSampleNum])/2;
        else
            resultMedian = samples[midSampleNum];

        return resultMedian;
    }

}

bool PSM5_PD2xMVAccuracy::runtest(const utl_IPinML& iPinsPSM5, const utl_IPinML& iPinsPD2x, const utl_IPinML& iPinsSDUCBit, const utl_IPinML& iPinsSDUSPI, const utl_IPinML& iPinsSDUPowerSupply)
{
    double dummyVar(0.0);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    double mvRangeVoltage(0.0);
    int measSamples(1);
    double measDelay(0.0e-6);
    double tpMVAccLow(0.0);
    double tpMVAccHigh(0.0);
    int numTestPoints(1);

    double tpMVAccPercentLimit(0.0);
    double tpMVAccOffsetLimit(0.0);

    double tpMVAccAdjPercentLimit(0.0);
    double tpMVAccAdjOffsetLimit(0.0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("TpMVAccLow", tpMVAccLow);
    DiagSupportLib::GetCharParameter("TpMVAccHigh", tpMVAccHigh);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);

    DiagSupportLib::GetTaskLimits("TpMVAccPercentLimit", dummyVar, dummyVar, tpMVAccPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMVAccOffsetLimit", dummyVar, dummyVar, tpMVAccOffsetLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMVAccAdjPercentLimit", dummyVar, dummyVar, tpMVAccAdjPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpMVAccAdjOffsetLimit", dummyVar, dummyVar, tpMVAccAdjOffsetLimit, 0.0, 0.0, 0.0);

    std::map<int,std::map<int,std::map<int,double>>> tpMVAccMeas; // indexed by slot, channel, testpoint, and measurement
    std::map<int,std::map<int,std::map<int,bool>>> tpMVAccMeasStatus; // indexed by slot, channel, testpoint, and measurement

    std::vector<double> testPoints;

    double stepTp = (tpMVAccHigh - tpMVAccLow)/ (numTestPoints - 1);

    for (int idx = 0; idx < numTestPoints; ++idx) {
        double tp(tpMVAccLow + idx * stepTp);
        testPoints.push_back(tp);
    }

    PinML pinsSDUCBit(UTL_GetPinMLFromPgid(iPinsSDUCBit.GetPgid()));

    PinML pinsSDUSPI(UTL_GetPinMLFromPgid(iPinsSDUSPI.GetPgid()));

    PinML pinsSDUPowerSupply(UTL_GetPinMLFromPgid(iPinsSDUPowerSupply.GetPgid()));

    PinML pinsPD2x = UTL_GetPinMLFromPgid(iPinsPD2x.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPinsSDUPowerSupply.GetFilteredTesterBusResource());

    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    //1. Set boards and loadboard DACs to default state.
    VI.InitializeMeasure(pinsPD2x);
    VI.Disconnect(pinsPD2x);

    //2. Enable SDU power supplies R5V, P15V, and N15V and wait 100ms.
    SYS.EnableDUTPower(pinsSDUPowerSupply);
    hwc.usDelay().wait(reg.getTag(100000).get()); // 100ms

    CBIT.Open(pinsSDUCBit);

    configSDUSPI(iPinsSDUSPI, 1.5e6, true);

    initPSM5LbDac(iPinsSDUSPI);

    //11. Repeat 3-10 for all channel pairs on all slot pairs.
    for (int groupIdx = 0; groupIdx < 4; ++groupIdx) {

        std::stringstream groupSlotListPD2xStr;
        groupSlotListPD2xStr << "Group" << groupIdx << "SlotListPD2x";

        const char *groupSlotListPD2x;
        DCVAPI::DiagSupportAPI::GetCharParameter(groupSlotListPD2xStr.str().c_str(), groupSlotListPD2x);
        std::string groupSlotListPD2xBuff = std::string(groupSlotListPD2x);

        PinML groupSlotPinsPD2x;
        std::set<int> groupSlotsPD2x;

        Psm5DiagUtil::getSlotSet(groupSlotListPD2xBuff, groupSlotsPD2x);
        Psm5DiagUtil::GetValidPD2xPinML(iPinsPSM5, pinsPD2x, groupSlotsPD2x, groupSlotPinsPD2x, skipPsm5Check);
        utl_IPinML groupSlotIPinsPD2x = UTL_GetInternalPinML(groupSlotPinsPD2x);

        //3. Select a channel pair (1,81,161,241) from a slot pair.
        for (int chPairIdx = 0; chPairIdx < 4; ++chPairIdx) {

            int selCh = 80*chPairIdx;
            PinGroupFilter filtGrpUsablePD2xChs(groupSlotIPinsPD2x, MAX_VI_CHANNELS_PER_BOARD_PD1, selCh);
            utl_IPinML iPinsUsablePD2xChs = filtGrpUsablePD2xChs.PinMLGroup();
            PinML pinsUsablePD2xChs = UTL_GetPinMLFromPgid(iPinsUsablePD2xChs.GetPgid());

            if (pinsUsablePD2xChs.GetNumPins() <= 0)
                continue;

            //4. Configure channel pair to MV range, sampling interval, and samples.
            VI.SetMeasureVRange(pinsUsablePD2xChs, mvRangeVoltage);
            VI.SetMeasureSamples(pinsUsablePD2xChs, measSamples);
            VI.SetMeasureDelay(pinsUsablePD2xChs, measDelay);

            //5. Connect channel pair to DUT. 
            VI.Connect(pinsUsablePD2xChs, VI_TO_DUT, VI_MODE_VM);

            PinGroupFilter filtGrpUsableCBit(iPinsSDUCBit, MAX_CHANNELS_PER_BOARD_SDUCBIT, (groupIdx*8+chPairIdx*2));
            utl_IPinML iPinsUsableCBit = filtGrpUsableCBit.PinMLGroup();
            PinML pinMLUsableCBit(UTL_GetPinMLFromPgid(iPinsUsableCBit.GetPgid()));

            std::string nameDac("DAC A ");
            int dacDlogId(0);
            if ((selCh == 80) || (selCh == 240)) {
                nameDac = "DAC B ";
                dacDlogId = 1000;
            }

            //6. Connect DAC (A or B) to channel pair (DACA: 1 and 161; DACB: 81 and 241) on the board using SDU CBits on the loadboard switches. 
            CBIT.Close(pinMLUsableCBit);

            //9. Repeat 5-6 for all voltages.
            for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
                const double tp = testPoints[tpIdx];
                double tpMVAccExpect(tp);
                double tpMVAccLoLimit = tp - (fabs(tp)*tpMVAccPercentLimit + tpMVAccOffsetLimit);
                double tpMVAccHiLimit = tp + (fabs(tp)*tpMVAccPercentLimit + tpMVAccOffsetLimit);
                int tpMVAccDlogId = 10000*tpIdx + dacDlogId;

                char tpStr[80];
                sprintf(tpStr, "%g V", tp);
                std::stringstream tpMVAccDlogMsg;
                tpMVAccDlogMsg << "MV Accuracy " << nameDac << "@ " << tpStr;

                //7. FV with loadboard DACs.
                setLbDacFV(iPinsSDUSPI, tp, DAC_ALL, verbose);

                //8. MV on channel pair and datalog measurement. Save measurement and pass/fail status for each channel.
                VI.ClearMeasurements(pinsUsablePD2xChs);//Clear measurement buffer/fifo 
                VI.StartMeasure(pinsUsablePD2xChs, VI_MEASURE_V, VI_MEASURE_AVERAGE);

                FloatM1D tpMVAccM1D(pinsUsablePD2xChs.GetNumPins(), 0.0);
                VI.ReadMeasureAverage(pinsUsablePD2xChs, tpMVAccM1D, 0.0);

                utl_IPinMLIter pinItr;

                utl_IRWFloatM1DIter tpMVAccM1DIter(tpMVAccM1D, pinItr);

                for (pinItr = iPinsUsablePD2xChs.Begin(); !pinItr.End(); ++pinItr) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel();
                    int cage = slot/FIRST_THCTL_SLOT;
                    bool logStatus(true);

                    double tpMVAcc(*tpMVAccM1DIter);
                    tpMVAccMeas[slot][chan][tpIdx] = tpMVAcc;

                    if (isSim)
                        tpMVAcc = tpMVAccExpect;

                    logStatus &= PSM5_Dlog::Reference().DLog(
                            /* testID   */ tpMVAccDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ tpMVAcc,
                            /* expected */ tpMVAccExpect,
                            /* loLim    */ tpMVAccLoLimit,
                            /* hiLim    */ tpMVAccHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ tpMVAccDlogMsg.str().c_str());

                    statusPSM5Cage[cage] &= logStatus;
                    tpMVAccMeasStatus[slot][chan][tpIdx] = logStatus;
                }
            }

            //10. Disconnect channel pair from DUT.
            CBIT.Open(pinMLUsableCBit);
        }
    }


    PinGroupFilter filtGrpUsablePD2xChs(iPinsPD2x, 80, 0);
    utl_IPinML iPinsUsablePD2xChs = filtGrpUsablePD2xChs.PinMLGroup();
    PinML pinsUsablePD2xChs = UTL_GetPinMLFromPgid(iPinsUsablePD2xChs.GetPgid());

    //12. Find the median measurement for each DAC from channel measurement for each voltage value. Discard failing channels from the calculation.
    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {

        std::map<int,std::map<int,double>> tpMVAccMeasMed; //indexed by cage, DAC, accumulated measurements

        std::vector<double> allValidTpMeasDacA[2];
        std::vector<double> allValidTpMeasDacB[2];

        const double tp = testPoints[tpIdx];
        double tpMVAccAdjExpect(tp);
        double tpMVAccAdjLoLimit = tp - (fabs(tp)*tpMVAccAdjPercentLimit + tpMVAccAdjOffsetLimit);
        double tpMVAccAdjHiLimit = tp + (fabs(tp)*tpMVAccAdjPercentLimit + tpMVAccAdjOffsetLimit);
        int tpMVAccAdjDlogId = 10000*tpIdx + 5000;

        char tpStr[80];
        sprintf(tpStr, "%g V", tp);
        std::stringstream tpMVAccAdjDlogMsg;
        tpMVAccAdjDlogMsg << "MV Accuracy Error Adjusted " << "@ " << tpStr;

        utl_IPinMLIter pinItr;
        for (pinItr = iPinsUsablePD2xChs.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            int cage = slot/FIRST_THCTL_SLOT;

            if (!tpMVAccMeasStatus[slot][chan][tpIdx])
                continue;

            double chMeas = tpMVAccMeas[slot][chan][tpIdx];

            if ((chan == 80) || (chan == 240))
                allValidTpMeasDacB[cage].push_back(chMeas);
            else
                allValidTpMeasDacA[cage].push_back(chMeas);
        }

        const Core::Resource groupRsrc(iPinsPSM5.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            tpMVAccMeasMed[cage][DAC_A] = getMedian(allValidTpMeasDacA[cage]);
            tpMVAccMeasMed[cage][DAC_B] = getMedian(allValidTpMeasDacB[cage]);

            if (isSim) {
                tpMVAccMeasMed[cage][DAC_A] = tp;
                tpMVAccMeasMed[cage][DAC_B] = tp;
            }

            if (verbose & SUPPORT_INFO) {
                std::cout << "Cage: " << cage << " DAC: A " << " Samples Num: " << allValidTpMeasDacA[cage].size() << " Median: " << tpMVAccMeasMed[cage][DAC_A] << std::endl;
                std::cout << "Cage: " << cage << " DAC: B " << " Samples Num: " << allValidTpMeasDacB[cage].size() << " Median: " << tpMVAccMeasMed[cage][DAC_B] << std::endl;
            }

        }

        //13. Datalog each channel measurement adjusted by the expected voltage and the calculated median voltage measurement for the corresponding DAC.
        for (pinItr = iPinsUsablePD2xChs.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            int cage = slot/FIRST_THCTL_SLOT;
            int selDac = ((chan == 80) || (chan == 240)) ? DAC_B : DAC_A;

            double tpMVAccAdj = tpMVAccMeas[slot][chan][tpIdx] + (tp - tpMVAccMeasMed[cage][selDac]);

            if (isSim)
                tpMVAccAdj = tpMVAccAdjExpect;

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ tpMVAccAdjDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tpMVAccAdj,
                    /* expected */ tpMVAccAdjExpect,
                    /* loLim    */ tpMVAccAdjLoLimit,
                    /* hiLim    */ tpMVAccAdjHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ tpMVAccAdjDlogMsg.str().c_str());

        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[0]&statusPSM5Cage[1]);
}


LTXC::DCVAPI::DiagStatus PSM5_PD2xMVAccuracy::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    const char *pinListSDUCBit;
    const char *pinListSDUSPI;
    const char *pinListSDUPowerSupply;

    DCVAPI::DiagSupportAPI::GetCharParameter("PinListSDUCBit", pinListSDUCBit);
    pinListSDUCBitBuff = std::string(pinListSDUCBit);

    DCVAPI::DiagSupportAPI::GetCharParameter("PinListSDUSPI", pinListSDUSPI);
    pinListSDUSPIBuff = std::string(pinListSDUSPI);

    DCVAPI::DiagSupportAPI::GetCharParameter("PinListSDUPowerSupply", pinListSDUPowerSupply);
    pinListSDUPowerSupplyBuff = std::string(pinListSDUPowerSupply);

    const char *slotListSDU;
    DCVAPI::DiagSupportAPI::GetCharParameter("SlotListSDU", slotListSDU);
    std::string const slotListSDUBuff(slotListSDU);
    Psm5DiagUtil::getSlotSet(slotListSDUBuff, validSlotsSDU);

    PinML allSDUCBitPins(pinListSDUCBitBuff.c_str());
    PinML allSDUSPIPins(pinListSDUSPIBuff.c_str());
    PinML allSDUPowerSupply(pinListSDUPowerSupplyBuff.c_str());

    PinML validPD2xPins;
    PinML validSDUCBitPins;
    PinML validSDUSPIPins;
    PinML validSDUPowerSupplyPins;

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUCBitPins, validSlotsSDU, validSDUCBitPins, skipPsm5Check);

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUSPIPins, validSlotsSDU, validSDUSPIPins, skipPsm5Check);

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUPowerSupply, validSlotsSDU, validSDUPowerSupplyPins, skipPsm5Check);

    if (skipPsm5Check) {
        validSlotsPD2x.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlotsPD2x, validPD2xPins, skipPsm5Check);
    } else {
        const char *pinList;
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        pinListBuff = std::string(pinList);

        const char *slotListPD2x;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotListPD2x", slotListPD2x);
        std::string const slotListPD2xBuff(slotListPD2x);
        Psm5DiagUtil::getSlotSet(slotListPD2xBuff, validSlotsPD2x);

        const PinML allPD2xPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlotsPD2x, validPD2xPins, skipPsm5Check);
    }

    if (validPD2xPins.GetNumPins() > 0 && validSDUCBitPins.GetNumPins() > 0 && validSDUSPIPins.GetNumPins() > 0 && validSDUPowerSupplyPins.GetNumPins() > 0) {
        const utl_IPinML validPD2xIPins(UTL_GetInternalPinML(validPD2xPins));
        const utl_IPinML validSDUCBitIPins(UTL_GetInternalPinML(validSDUCBitPins));
        const utl_IPinML validSDUSPIIPins(UTL_GetInternalPinML(validSDUSPIPins));
        const utl_IPinML validSDUPowerSupplyPinsIPins(UTL_GetInternalPinML(validSDUPowerSupplyPins));

        runtest(iPins, validPD2xIPins, validSDUCBitIPins, validSDUSPIIPins, validSDUPowerSupplyPinsIPins);   // pass the full pin list
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    }

    if (!skipPsm5Check) {
        //Datalog PSM5 for status
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "", "");
        }
    }

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PSM5_PD2xMVAccuracy::TaskCleanup(const utl_IPinML& iPins)
{
    const PinML allPD2xPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    const PinML allSDUCBitPins(pinListSDUCBitBuff.c_str());
    const PinML allSDUSPIPins(pinListSDUSPIBuff.c_str());
    const PinML allSDUPowerSupply(pinListSDUPowerSupplyBuff.c_str());

    PinML validPD2xPins;
    PinML validSDUCBitPins;
    PinML validSDUSPIPins;
    PinML validSDUPowerSupplyPins;

    Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlotsPD2x, validPD2xPins, skipPsm5Check);

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUCBitPins, validSlotsSDU, validSDUCBitPins, skipPsm5Check);

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUSPIPins, validSlotsSDU, validSDUSPIPins, skipPsm5Check);

    Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUPowerSupply, validSlotsSDU, validSDUPowerSupplyPins, skipPsm5Check);

    utl_IPinML allSDUPowerSupplyPins = UTL_GetInternalPinML(allSDUPowerSupply);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, allSDUPowerSupplyPins.GetFilteredTesterBusResource());

    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    if (validPD2xPins.GetNumPins() > 0 && validSDUCBitPins.GetNumPins() > 0 && validSDUSPIPins.GetNumPins() > 0 && validSDUPowerSupplyPins.GetNumPins() > 0) {
        utl_IPinML validSDUSPIIPins = UTL_GetInternalPinML(validSDUSPIPins);

        //14. Set boards and loadboard DACs to default state
        VI.InitializeMeasure(validPD2xPins);
        VI.Disconnect(validPD2xPins);

        CBIT.Open(validSDUCBitPins);

        initPSM5LbDac(validSDUSPIIPins);

        configSDUSPI(validSDUSPIIPins, 1.5e6, false);

        //15. Disable SDU power supplies R5V, P15V, and N15V and wait 100ms.
        SYS.DisableDUTPower(validSDUPowerSupplyPins);
        hwc.usDelay().wait(reg.getTag(100000).get()); // 100ms
    }
}
