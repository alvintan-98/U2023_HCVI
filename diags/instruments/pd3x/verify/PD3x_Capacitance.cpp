
/*************************************************************************\
 * (c) Copyright 2023, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_Capacitance.cpp
//
// Purpose:
//
// History:
//          08/09/2023 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Vrf_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "config/phx_pd3x/PD3xGlobals.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_Capacitance.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;

namespace {

    void getValidBoardRevPinML(const utl_IPinML& iPins, PinML& validTmuPins)
    {
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

        for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
            int slot = slotItr.getSlotId();
            if (LTXC::PD3x::RuntimeManager::Reference().getBoardRevision(slot) < 4)
                continue;            

            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
                utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
                int pgid = pinRec.GetPgid();
                validTmuPins += UTL_GetPinMLFromPgid(pgid);
            }
        }
    }

    double getAverage(std::vector<double>& samples, int avgNum, double badDataFactor = 1.0)
    {

        double resultAverage(1.23456789e15*badDataFactor);

        if (samples.empty())
            return resultAverage;

        resultAverage = 0.0;
        int sampleNum = 0;
        for (std::vector<double>::iterator it = samples.begin(); it != samples.end() && sampleNum < avgNum; ++it, ++sampleNum) {
            resultAverage += *it;
        }

        resultAverage /= avgNum;

        if (sampleNum < avgNum)
            resultAverage = 9.87654321e25*badDataFactor;

        return resultAverage;
    }

    void getValidTmuMeasPinML(const utl_IPinML& iPins, std::map<int,bool>& removeSlotChs, PinML& validTmuPins)
    {
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

        for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
            int slot = slotItr.getSlotId();
            if (removeSlotChs[slot])
                continue;
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
                utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
                int pgid = pinRec.GetPgid();
                validTmuPins += UTL_GetPinMLFromPgid(pgid);
            }
        }
    }

    void getNoTmuEventChs(const utl_IPinML& iPins, std::map<int,bool>& removeSlotChs, bool showData = false)
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

        const Core::Resource groupRsrc(hwc.getResource());
        Core::Register &reg(hwc.getRegister());

        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
            int const slot(segItr.getSlotId());
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
                int const chan(rItr.getInstrRelativeId());
                Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                reg.setResource(hwc.getResource());

                int valTsuSamp = reg.read(TM_TSU_MODE);
                valTsuSamp = (valTsuSamp & TM_TSU_MODE_ADR) >> TM_TSU_MODE_ADR_OFFSET;

                removeSlotChs[slot] = (valTsuSamp < 2);

                if (showData) { // show tmu events seen by comparators
                    std::cout << " Samples " << valTsuSamp << std::endl;

                    reg.write(TM_TSU_MODE, (0 << TM_TSU_MODE_ADR_OFFSET) | TM_TSU_MODE_ADR_WE);
                    int prevTimestampVal = 0;

                    for (int idx = 0; idx < valTsuSamp; ++idx) {

                        int valTsuMem = reg.read(TM_TSU_MEM);
                        int valTsuMode = reg.read(TM_TSU_MODE);

                        int timestampVal = ((valTsuMem & TM_TSU_MEM_DAT) >> TM_TSU_MEM_DAT_OFFSET);
                        std::cout << " Slot: " << slot 
                            << " Chan: " << chan+1
                            << " CompHighRise: " << ((valTsuMem & TM_TSU_MEM_CHR) >> TM_TSU_MEM_CHR_OFFSET)
                            << " CompHighFall: " << ((valTsuMem & TM_TSU_MEM_CHF) >> TM_TSU_MEM_CHF_OFFSET)
                            << " CompLowFall: " << ((valTsuMem & TM_TSU_MEM_CLF) >> TM_TSU_MEM_CLF_OFFSET)
                            << " CompLowRise: " << ((valTsuMem & TM_TSU_MEM_CLR) >> TM_TSU_MEM_CLR_OFFSET)
                            << " TimeStamp: " << timestampVal
                            << " DeltaTimeStamp: " << timestampVal-prevTimestampVal
                            << " TsuMode: " << std::hex << valTsuMode << std::dec
                            << std::endl;

                        prevTimestampVal = timestampVal;

                    }
                }
            }
        }
    }

}

bool PD3x_Capacitance::runtestResistanceMeasure(const utl_IPinML& iPins, std::map<int,std::map<int,double>> &chResSenseR)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    double setResLoadOfThisMIRange(4.0e-6);
    double mvResRangeVoltage(0.0);
    double miResRangeCurrent(0.0);
    int measVResSamples(1);
    int measIResSamples(1);
    double setFVResHigh(0.0);
    double setFVResLow(0.0);


    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SetResLoadOfThisMIRange", setResLoadOfThisMIRange);
    DiagSupportLib::GetCharParameter("MVResRangeVoltage", mvResRangeVoltage);
    DiagSupportLib::GetCharParameter("MIResRangeCurrent", miResRangeCurrent);
    DiagSupportLib::GetCharParameter("MeasVResSamples", measVResSamples);
    DiagSupportLib::GetCharParameter("MeasIResSamples", measIResSamples);
    DiagSupportLib::GetCharParameter("SetFVResHigh", setFVResHigh);
    DiagSupportLib::GetCharParameter("SetFVResLow", setFVResLow);


    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set PMUs and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
    VI.SetClampsI(pins, 2.0e-3);

    //23. Repeat steps 2 to 22 on all channels in each segment.
    for (int chIdx = 0; chIdx < PHX_PD3x::MAX_RESOURCES_PER_SEGMENT; chIdx+=2) {

        //22. Repeat steps 2 to 21 by switching even/odd channel role.
        for (int idxChRole = 0; idxChRole < 2; ++idxChRole) {
            //2. Select two channels (even and odd) on each segment of the board.
            PinGroupFilter filtGrpSegResCh(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT, (chIdx+idxChRole));
            utl_IPinML iPinsSegResCh = filtGrpSegResCh.PinMLGroup();
            PinML pinMLSegResCh(UTL_GetPinMLFromPgid(iPinsSegResCh.GetPgid()));

            PinGroupFilter filtGrpSegLoadCh(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT, (chIdx+1-idxChRole));
            utl_IPinML iPinsSegLoadCh = filtGrpSegLoadCh.PinMLGroup();
            PinML pinMLSegLoadCh(UTL_GetPinMLFromPgid(iPinsSegLoadCh.GetPgid()));

            PinML pinMLSegsCh = (idxChRole == 0) ? (pinMLSegResCh+pinMLSegLoadCh) : (pinMLSegLoadCh+pinMLSegResCh); //this will make channels datalog in order
            utl_IPinML iPinsSegsCh = UTL_GetInternalPinML(pinMLSegsCh);

            //Skip if odd or even pin is missing.
            if ((iPinsSegResCh.GetNumPins() <= 0) || (iPinsSegLoadCh.GetNumPins() <= 0))
                continue;

            std::map<int,std::map<int,double>> mvResVHigh; //indexed by slot and channel;
            std::map<int,std::map<int,double>> mvResVLow; //indexed by slot and channel;
            std::map<int,std::map<int,double>> miResI; //indexed by slot and channel;

            //3. Set odd channels for FV/MV 12.5V range and 4uA resistor path.
            VI.SetMeasureSamples(pinMLSegResCh, measVResSamples);
            VI.SetMeasureIRange(pinMLSegResCh, setResLoadOfThisMIRange);
            VI.SetMeasureVRange(pinMLSegResCh, mvResRangeVoltage);
            VI.SetMeasureDelay(pinMLSegResCh, 8.19e-6);

            //4. Set even channels for FV/MI 40uA range.
            VI.SetMeasureSamples(pinMLSegLoadCh, measIResSamples);
            VI.SetMeasureVRange(pinMLSegLoadCh, 12.0);
            VI.SetMeasureIRange(pinMLSegLoadCh, miResRangeCurrent);
            VI.SetMeasureDelay(pinMLSegLoadCh, 8.19e-6);

            VI.Connect(pinMLSegsCh, VI_TO_DUT, VI_MODE_LOCAL);

            //VI.StartMeasure() API call will overwrite DCV settings on the diags.
            //For that reason, the function is called once to force the channel into the chosen measure setting
            //so when the real measurement takes place it will not overwrite DCV settings.
            VI.StartMeasure(pinMLSegResCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.StartMeasure(pinMLSegLoadCh, VI_MEASURE_I, VI_MEASURE_AVERAGE);

            //5. On odd channels, disable the PMU current load circuit.
            PD3xDcvUtil::setPmuILenILAdjVrange(iPinsSegResCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);

            //6. On odd channels, connect the PMU Load-BP switch.
            //7. On odd channels, set FV feedback mode to FVbuffer.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsSegResCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x0, 0x1);

            //8. On odd channels, close K_PMU and K_ADC.
            PD3xDcvUtil::connectChannelSwitch(iPinsSegResCh, K_ADC | K_PMU, CONNECT);

            //9. Set odd channels to FV 8.0V.
            VI.ForceV(pinMLSegResCh, setFVResHigh);
            hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms

            //10. On odd channles, MV and save measurment as MVResVhigh.
            FloatM1D mvResVHighM1D(pinMLSegResCh.GetNumPins(), 1.0);

            VI.ClearMeasurements(pinMLSegResCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLSegResCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLSegResCh, mvResVHighM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter mvResVHighM1DIter(mvResVHighM1D, pinItr);

            for (pinItr = iPinsSegResCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                mvResVHigh[slot][chan] = *mvResVHighM1DIter;

                if (verbose & SUPPORT_INFO) {

                    if(isSim)
                        mvResVHigh[slot][chan] = setFVResHigh;

                    status &= GenericDlog::DLog(
                            /* testID   */ 1000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mvResVHigh[slot][chan],
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE Resistor Voltage High");

                }
            }

            //11. Set even channels to FV 0.0V from PMU.
            VI.ForceV(pinMLSegLoadCh, setFVResLow);

            //12. On even/odd channels, close EXT_FORCE switch.
            PD3xDcvUtil::setPmuExtSwitch(iPinsSegsCh, PMU_SEQUENTIAL, PMU_CON_EF);
            hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms

            //13. On odd channels, MV and save measurement as MVResVlow.
            FloatM1D mvResVLowM1D(pinMLSegResCh.GetNumPins(), 1.0);

            VI.ClearMeasurements(pinMLSegResCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLSegResCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLSegResCh, mvResVLowM1D, 0.0);

            utl_IRWFloatM1DIter mvResVLowM1DIter(mvResVLowM1D, pinItr);

            for (pinItr = iPinsSegResCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                mvResVLow[slot][chan] = *mvResVLowM1DIter;

                if (verbose & SUPPORT_INFO) {

                    if(isSim)
                        mvResVLow[slot][chan] = setFVResLow;

                    status &= GenericDlog::DLog(
                            /* testID   */ 2000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mvResVLow[slot][chan],
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE Resistor Voltage Low");

                }
            }

            //14. On even channels, MI and save measurment and MIResI.
            FloatM1D miResIM1D(pinMLSegLoadCh.GetNumPins(), 1.0);

            VI.ClearMeasurements(pinMLSegLoadCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLSegLoadCh, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLSegLoadCh, miResIM1D, 0.0);

            utl_IRWFloatM1DIter miResIM1DIter(miResIM1D, pinItr);

            for (pinItr = iPinsSegLoadCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                miResI[slot][chan/2] = *miResIM1DIter;

                if (verbose & SUPPORT_INFO) {

                    if(isSim)
                        miResI[slot][chan] = 0.0;

                    status &= GenericDlog::DLog(
                            /* testID   */ 3000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ miResI[slot][chan/2],
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_MICRO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ "VERBOSE Resistor Current");

                }
            }

            //15. Calculate odd channels sense resistor value (MVResVhigh-MVResVlow)/MIResI, save as ResSenseR.
            for (pinItr = iPinsSegResCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                chResSenseR[slot][chan] = fabs((mvResVHigh[slot][chan]-mvResVLow[slot][chan]) / miResI[slot][chan/2]);

                if (verbose & SUPPORT_INFO) {

                    if(isSim)
                        chResSenseR[slot][chan] = 250000.0;

                    status &= GenericDlog::DLog(
                            /* testID   */ 4000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ chResSenseR[slot][chan],
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_OHM,
                            /* comment  */ "VERBOSE Calculated Resistance");

                }
            }

            //16. Set odd channels to FV 0.0V from PMU.
            VI.ForceV(pinMLSegResCh, setFVResLow);

            //17. On even/odd channels, open EXT_FORCE switch.
            PD3xDcvUtil::setPmuExtSwitch(iPinsSegsCh, PMU_SEQUENTIAL, 0x0);

            //18. On odd channels, open K_PMU and K_ADC.
            PD3xDcvUtil::connectChannelSwitch(iPinsSegResCh, K_ADC | K_PMU, DISCONNECT);

            //19. On odd channels, set FV feedback mode to Dout.
            //20. On odd channels, disconnect the PMU Load-BP switch.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsSegResCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE, 0x2, 0x0);

            //21. On odd channels, enable the PMU current load circuit.
            PD3xDcvUtil::setPmuILenILAdjVrange(iPinsSegResCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x1, 0x0, 0x0);

            VI.Disconnect(pinMLSegsCh);
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


bool PD3x_Capacitance::runtestCapacitanceMeasure(const utl_IPinML& iPins, std::map<int,std::map<int,double>> &chResSenseR, std::map<int,std::map<int,double>> &chCalcCap)
{
    bool status(true);
    const char *pmuChsTraceCapAdjFactorpFCStr;
    bool isSim(TesterBusIf::isSimMode());
    bool isCapFactoryTest(false);
    int verbose(0);
    double setResLoadOfThisMIRange(4.0e-6);
    double mvCapRangeVoltage(0.0);
    int measVCapSamples(1);
    int measTMUSamples(1);
    double fvSignalHigh(0.0);
    int tmuInputSignalDelayUs(100);
    double tmuInputSignalHighPerc(0.0);
    double tmuInputSignalLowPerc(0.0);

    const int NUM_CHANNELS_PER_PMU_IC(8);

    double channelCapacitanceExpect(0.0);
    double channelCapacitanceLoLimit(0.0);
    double channelCapacitanceHiLimit(0.0);
    int channelCapacitanceDlogId(20000);

    DiagSupportLib::GetTaskParameter("PmuChsTraceCapAdjFactorpF", pmuChsTraceCapAdjFactorpFCStr, "0.0");

    DiagSupportLib::GetTaskParameter("IsCapFactoryTest", isCapFactoryTest, false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SetResLoadOfThisMIRange", setResLoadOfThisMIRange);
    DiagSupportLib::GetCharParameter("MVCapRangeVoltage", mvCapRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasVCapSamples", measVCapSamples);
    DiagSupportLib::GetCharParameter("MeasTMUSamples", measTMUSamples);
    DiagSupportLib::GetCharParameter("FVSignalHigh", fvSignalHigh);
    DiagSupportLib::GetCharParameter("TmuInputSignalDelayUs", tmuInputSignalDelayUs);
    DiagSupportLib::GetCharParameter("TmuInputSignalHighPerc", tmuInputSignalHighPerc);
    DiagSupportLib::GetCharParameter("TmuInputSignalLowPerc", tmuInputSignalLowPerc);

    DiagSupportLib::GetTaskLimits("ChannelCapacitance", channelCapacitanceExpect, channelCapacitanceLoLimit, channelCapacitanceHiLimit, 0.0, 0.0, 0.0);

    std::string pmuChsTraceCapAdjFactorpFStr = std::string(pmuChsTraceCapAdjFactorpFCStr);
    std::vector<double> pmuChsTraceCapAdjFactorpF;
    PD3xDcvUtil::getStr2DoubleVector(pmuChsTraceCapAdjFactorpFStr, pmuChsTraceCapAdjFactorpF);

    if (pmuChsTraceCapAdjFactorpF.size() != 8) //there must be 8 adjustment factors (one for each PMU IC channel); otherwise, something is wrong.
        GenericDlog::DLogFailMessage(-1, TR_NO_INT, 0,"Capacitance Adjustment Factor extraction error detected","");

    std::for_each(pmuChsTraceCapAdjFactorpF.begin(), pmuChsTraceCapAdjFactorpF.end(), [](double &val){val *= 1e-12;});

    std::vector<double> pmuChsTargetCapValuesFactorypF;
    if (isCapFactoryTest) {

        const char *pmuChsTargetCapValuesFactorypFCStr;

        DiagSupportLib::GetTaskParameter("PmuChsTargetCapValuesFactorypF", pmuChsTargetCapValuesFactorypFCStr, "0.0");

        std::string pmuChsTargetCapValuesFactorypFStr = std::string(pmuChsTargetCapValuesFactorypFCStr);
        PD3xDcvUtil::getStr2DoubleVector(pmuChsTargetCapValuesFactorypFStr, pmuChsTargetCapValuesFactorypF);

        if (pmuChsTargetCapValuesFactorypF.size() != 320) //there must be 320 target cap values (one for each channel); otherwise, something is wrong.
            GenericDlog::DLogFailMessage(-1, TR_NO_INT, 0,"Factory Capacitance Target Values extraction error detected","");

        std::for_each(pmuChsTargetCapValuesFactorypF.begin(), pmuChsTargetCapValuesFactorypF.end(), [](double &val){val *= 1e-12;});
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Set PMUs, TMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    TMU.Initialize(pins);
    //TMU.SetTimeout(4*tmuInputSignalDelayUs*1.0e-6);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //23. Repeat 1 to 22 for all channels.
    for (int chIdx = 0; chIdx < PHX_PD3x::MAX_CHANNELS_PER_BOARD; ++chIdx) {

        //1. Select a channel (test channel) on the board and set it to FV/MV mode with current path to 4uA.
        PinGroupFilter filtGrpTestCh(iPins, PHX_PD3x::MAX_CHANNELS_PER_BOARD, chIdx);
        utl_IPinML iPinsTestCh = filtGrpTestCh.PinMLGroup();
        PinML pinMLTestCh(UTL_GetPinMLFromPgid(iPinsTestCh.GetPgid()));

        //Skip if no pins.
        if (iPinsTestCh.GetNumPins() <= 0)
            continue;

        std::map<int,double> mvSignalHigh;
        std::map<int,double> mvSignalLow;
        std::map<int,double> pmuCapacitance;
        std::map<int,double> dutCapacitance;

        TMU.Connect(pinMLTestCh, TMU_DIGITAL_TO_DUT);

        VI.SetMeasureSamples(pinMLTestCh, measVCapSamples);
        VI.SetMeasureVRange(pinMLTestCh, mvCapRangeVoltage);
        VI.SetMeasureIRange(pinMLTestCh, setResLoadOfThisMIRange);
        VI.SetMeasureDelay(pinMLTestCh, 8.19e-6);

        VI.Connect(pinMLTestCh, VI_TO_DUT, VI_MODE_LOCAL);

        //VI.StartMeasure() API call will overwrite DCV settings on the diags.
        //For that reason, the function is called once to force the channel into the chosen measure setting
        //so when the real measurement takes place it will not overwrite DCV settings.
        VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        //2. Connect K_PMU and K_ADC.
        PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC | K_PMU, CONNECT);

        //3. Disable the PMU current load circuit.
        PD3xDcvUtil::setPmuILenILAdjVrange(iPinsTestCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);

        //4. Connect the PMU Load-BP switch.
        //5. Set FV feedback mode to FVbuffer.
        //6. Disconnect the PMU BP-Cap switch.
        PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE | PMU_BP_CAP_WE, 0x0, 0x1, 0x0);

        //7. Set FV to 3.0V and MV, save measurment as MVSignalHigh.
        VI.ForceV(pinMLTestCh, fvSignalHigh);
        hwc.usDelay().wait(reg.getTag(1000).get()); // wait

        FloatM1D mvSignalHighM1D(pinMLTestCh.GetNumPins(), 1.0);

        VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinMLTestCh, mvSignalHighM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter mvSignalHighM1DIter(mvSignalHighM1D, pinItr);

        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            mvSignalHigh[slot] = *mvSignalHighM1DIter;

            if (verbose & SUPPORT_INFO) {

                if(isSim)
                    mvSignalHigh[slot] = fvSignalHigh;

                status &= GenericDlog::DLog(
                        /* testID   */ 11000,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ mvSignalHigh[slot],
                        /* expected */ TR_NO_FLOAT,
                        /* loLim    */ TR_NO_FLOAT,
                        /* hiLim    */ TR_NO_FLOAT,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ "VERBOSE TMU Signal FV High");

            }
        }

        //8. Set PMU FV source to GND and MV, save measurment as MVSignalLow.
        PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x0);
        hwc.usDelay().wait(reg.getTag(1000).get());

        FloatM1D mvSignalLowM1D(pinMLTestCh.GetNumPins(), 1.0);

        VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinMLTestCh, mvSignalLowM1D, 0.0);

        utl_IRWFloatM1DIter mvSignalLowM1DIter(mvSignalLowM1D, pinItr);

        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            mvSignalLow[slot] = *mvSignalLowM1DIter;

            if (verbose & SUPPORT_INFO) {

                if(isSim)
                    mvSignalLow[slot] = 0.0;

                status &= GenericDlog::DLog(
                        /* testID   */ 12000,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ mvSignalLow[slot],
                        /* expected */ TR_NO_FLOAT,
                        /* loLim    */ TR_NO_FLOAT,
                        /* hiLim    */ TR_NO_FLOAT,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ "VERBOSE TMU Signal FV Low");

            }
        }

        //9. Set TMU to rise time measurment.
        TMU.SetTrigger(pinMLTestCh, pinMLTestCh, TMU_TRIGGER_ON_PIN);
        TMU.SetRiseTimeMeasure(pinMLTestCh, 1);

        //10. Disconnect K_PMU and K_ADC.
        PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC | K_PMU, DISCONNECT);

        //11. Set FV to GND and TMU Vol and Voh to 20% and 80% of MVSignalHigh-MVSignalLow with respect to MVSignalLow.
        FloatM1D tmuVohM1D(pinMLTestCh.GetNumPins(), 0.0);
        FloatM1D tmuVolM1D(pinMLTestCh.GetNumPins(), 0.0);

        utl_IRWFloatM1DIter tmuVohM1DIter(tmuVohM1D, pinItr);
        utl_IRWFloatM1DIter tmuVolM1DIter(tmuVolM1D, pinItr);

        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();

            *tmuVohM1DIter = (mvSignalHigh[slot]-mvSignalLow[slot])*tmuInputSignalHighPerc+mvSignalLow[slot];
            *tmuVolM1DIter = (mvSignalHigh[slot]-mvSignalLow[slot])*tmuInputSignalLowPerc+mvSignalLow[slot];
        }

        DIGITAL.SetVohVol(pinMLTestCh, tmuVohM1D, tmuVolM1D);

        for (int capPathIdx = 0; capPathIdx < 2; ++capPathIdx) { // 0: PMU Capacitance ; 1: DUT Capacitance
            //12. Run a square signal by switching the PMU FV source between FV and GND with 100uS delay in between FV change.
            //13. Capture 10 rise time measurments and get the average rise time.
            std::map<int,std::vector<double>> saveTMUMeas;

            double tmuInputSignalCyles = 2*measTMUSamples;
            for (int idx = 0; idx < tmuInputSignalCyles; ++idx) {

                TMU.Start(pinMLTestCh);

                for (int idx2 = 0; idx2 < 2; ++idx2) {

                    PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x1);
                    hwc.usDelay().wait(reg.getTag(tmuInputSignalDelayUs).get());

                    PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x0);
                    hwc.usDelay().wait(reg.getTag(tmuInputSignalDelayUs).get());
                }

                std::map<int,bool> removeSlotChs;
                PinML pinMLValidTmuPins;

                getNoTmuEventChs(iPinsTestCh, removeSlotChs, (verbose & 0x100));
                getValidTmuMeasPinML(iPinsTestCh, removeSlotChs, pinMLValidTmuPins);

                utl_IPinML iPinsValidTmuPins = UTL_GetInternalPinML(pinMLValidTmuPins);

                FloatM1D tmuMeasM1D(pinMLValidTmuPins.GetNumPins(), 0.0);
                try {
                    TMU.ReadMeasureAverage(pinMLValidTmuPins, tmuMeasM1D, 0.0);
                }
                catch (...) {
                    //Dont abort test and continue. Diag can handle the exception thrown by this API call.
                }
                utl_IPinMLIter pinItr2;

                utl_IRWFloatM1DIter tmuMeasM1DIter(tmuMeasM1D, pinItr2);

                for (pinItr2 = iPinsValidTmuPins.Begin(); !pinItr2.End(); ++pinItr2) {
                    int slot = (*pinItr2).GetBoardSlot();

                    double tmuMeas(*tmuMeasM1DIter);

                    if (fabs(tmuMeas) > 1.0) //measurment for this test are not expected to be more than 1sec, invalid measurment will show are greater than 1e6.
                        continue;

                    saveTMUMeas[slot].push_back(tmuMeas);
                }
            }

            //14. Calculate the Capacitance from the measured sense resistor ResSenseR value and the 20-80 Percent rise time( C = RiseTime/(ResSenseR*ln(80Perc/20Perc))), save as PMUCapacitance.
            //16. Calculate the Capacitance from the measured sense resistor ResSenseR value and the 20-80 Percent rise time( C = RiseTime/(ResSenseR*ln(V80Perc/V20Perc))), save as PMUDut.
            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                double tmuMeasAvg = getAverage(saveTMUMeas[slot], measTMUSamples, ((capPathIdx == 0) ? 1.0 : 2.0 ));

                double calcCapacitance = tmuMeasAvg/(chResSenseR[slot][chan]*log(tmuInputSignalHighPerc/tmuInputSignalLowPerc));

                if (capPathIdx == 0)
                    pmuCapacitance[slot] = calcCapacitance;
                else
                    dutCapacitance[slot] = calcCapacitance;

                if (verbose & SUPPORT_INFO) {

                    if(isSim) {
                        tmuMeasAvg = 10.0e-6;
                        pmuCapacitance[slot] = 30.0e-12;
                        dutCapacitance[slot] = 100.0e-12;
                    }

                    if (capPathIdx == 0) {
                        status &= GenericDlog::DLog(
                                /* testID   */ 13000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ tmuMeasAvg,
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ 200.0e-6,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_SEC,
                                /* comment  */ "VERBOSE TMU Signal Average Measurement for PMU Capacitance");

                        status &= GenericDlog::DLog(
                                /* testID   */ 14000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ pmuCapacitance[slot],
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ 500.0e-12,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_FARAD,
                                /* comment  */ "VERBOSE Calculated PMU Capacitance");
                    } else {
                        status &= GenericDlog::DLog(
                                /* testID   */ 15000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ tmuMeasAvg,
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ 200.0e-6,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_SEC,
                                /* comment  */ "VERBOSE TMU Signal Average Measurement for DUT Capacitance");

                        status &= GenericDlog::DLog(
                                /* testID   */ 16000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ dutCapacitance[slot],
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ 500.0e-12,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_FARAD,
                                /* comment  */ "VERBOSE Calculated DUT Capacitance");
                    }
                }
            }

            //15. Connect K_PMU and Repeat 2 to 14.
            if (capPathIdx == 0)
                PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_PMU, CONNECT);
        }

        //17. Calculate the Capacitance ( Capacitance = (PMUDut - PMUCapacitance)) and datalog (calculated capacitace will have adjustments based on known hardware characteristic of the channel).
        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            int pmuChan = chan%NUM_CHANNELS_PER_PMU_IC;

            double openDutCapacitance = dutCapacitance[slot]-pmuCapacitance[slot];

            //Formula from HW engineering to adjust PMUDut capactiance for error in measurement due to hardware setup limitations of this test (open and close K_PMU capactiance difference that cant be measured by DCV).
            double channelCapacitance = 0.5*(sqrt(openDutCapacitance)*sqrt(openDutCapacitance+4.0*12.0e-12)+openDutCapacitance)+pmuChsTraceCapAdjFactorpF[pmuChan];

            chCalcCap[slot][chan] = channelCapacitance;

            if(isSim)
                channelCapacitance = channelCapacitanceExpect;

            if (isCapFactoryTest) {

                if(isSim)
                    channelCapacitance = pmuChsTargetCapValuesFactorypF[chan];

                status &= GenericDlog::DLog(
                        /* testID   */ channelCapacitanceDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ channelCapacitance-pmuChsTargetCapValuesFactorypF[chan],
                        /* expected */ channelCapacitanceExpect,
                        /* loLim    */ channelCapacitanceLoLimit,
                        /* hiLim    */ channelCapacitanceHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DLOG_UNIT_FARAD,
                        /* comment  */ "Error from Expected Channel Capacitance");

            } else {

                status &= GenericDlog::DLog(
                        /* testID   */ channelCapacitanceDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ channelCapacitance,
                        /* expected */ channelCapacitanceExpect,
                        /* loLim    */ channelCapacitanceLoLimit,
                        /* hiLim    */ channelCapacitanceHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DLOG_UNIT_FARAD,
                        /* comment  */ "Channel Capacitance");

            }
        }

        //18. Disconnect K_PMU.
        PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_PMU, DISCONNECT);

        //19. Set PMU FV source to FV.
        PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x1);
        hwc.usDelay().wait(reg.getTag(1000).get());

        //20. Connect the PMU BP-Cap switch.
        //21. Set FV feedback mode to Dout.
        //22. Disconnect the PMU Load-BP switch.
        PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE | PMU_BP_CAP_WE, 0x2, 0x0, PMU_BP_CAP_SET);

        //24. Set PMUs, TMUs, and ADCs to Default state.
        VI.InitializeMeasure(pinMLTestCh);
        VI.Disconnect(pinMLTestCh);
        TMU.Disconnect(pinMLTestCh);
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


bool PD3x_Capacitance::runtestLoadBoardCapacitanceMeasure(const utl_IPinML& iPins, std::map<int,std::map<int,double>> &chResSenseR, std::map<int,std::map<int,double>> &chCalcCap)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    double setResLoadOfThisMIRange(4.0e-6);
    double mvCapRangeVoltage(0.0);
    int measVCapSamples(1);
    int measTMUSamples(1);
    double fvSignalHigh(0.0);
    int tmuInputSignalDelayUs(100);
    double tmuInputSignalHighPerc(0.0);
    double tmuInputSignalLowPerc(0.0);
    double capacitanceLimit(0.0);
    bool lbCapOnly(false);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SetResLoadOfThisMIRange", setResLoadOfThisMIRange);
    DiagSupportLib::GetCharParameter("MVCapRangeVoltage", mvCapRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasVCapSamples", measVCapSamples);
    DiagSupportLib::GetCharParameter("MeasTMUSamples", measTMUSamples);
    DiagSupportLib::GetCharParameter("FVSignalHigh", fvSignalHigh);
    DiagSupportLib::GetCharParameter("TmuInputSignalDelayUs", tmuInputSignalDelayUs);
    DiagSupportLib::GetCharParameter("TmuInputSignalHighPerc", tmuInputSignalHighPerc);
    DiagSupportLib::GetCharParameter("TmuInputSignalLowPerc", tmuInputSignalLowPerc);
    DiagSupportLib::GetCharParameter("CapacitanceLimit", capacitanceLimit);
    DiagSupportLib::GetCharParameter("LbCapOnly", lbCapOnly);

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Set PMUs, TMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    TMU.Initialize(pins);
    //TMU.SetTimeout(4*tmuInputSignalDelayUs*1.0e-6);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    std::map<int,std::map<int,double>> dutCapacitance;
    std::map<int,std::map<int,double>> dutLbCapacitance;

    //22. Repeat 2 to 19 for all channels.
    for (int capLbPathIdx = 0; capLbPathIdx < 2; ++capLbPathIdx) { // 0: DUT Capacitance ; 1: DUT with LB Capacitance

        //21. Dock loadboard to the board.
        if (capLbPathIdx == 1)
            ERR.ReportError(ERR_GENERIC_OK_DIALOG, "Install loadboard on PD3x instruments", UTL_VOID, NO_SITES, UTL_VOID);

        //20. Repeat 2 to 19 for all channels.
        for (int chIdx = 0; chIdx < PHX_PD3x::MAX_CHANNELS_PER_BOARD; ++chIdx) {

            //2. Select a channel (test channel) on the board and set it to FV/MV mode with current path to 4uA.
            PinGroupFilter filtGrpTestCh(iPins, PHX_PD3x::MAX_CHANNELS_PER_BOARD, chIdx);
            utl_IPinML iPinsTestCh = filtGrpTestCh.PinMLGroup();
            PinML pinMLTestCh(UTL_GetPinMLFromPgid(iPinsTestCh.GetPgid()));

            //Skip if no pins.
            if (iPinsTestCh.GetNumPins() <= 0)
                continue;

            std::map<int,double> mvSignalHigh;
            std::map<int,double> mvSignalLow;

            TMU.Connect(pinMLTestCh, TMU_DIGITAL_TO_DUT);

            VI.SetMeasureSamples(pinMLTestCh, measVCapSamples);
            VI.SetMeasureVRange(pinMLTestCh, mvCapRangeVoltage);
            VI.SetMeasureIRange(pinMLTestCh, setResLoadOfThisMIRange);
            VI.SetMeasureDelay(pinMLTestCh, 8.19e-6);

            VI.Connect(pinMLTestCh, VI_TO_DUT, VI_MODE_LOCAL);

            //VI.StartMeasure() API call will overwrite DCV settings on the diags.
            //For that reason, the function is called once to force the channel into the chosen measure setting
            //so when the real measurement takes place it will not overwrite DCV settings.
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);

            //3. Connect K_PMU and K_ADC.
            PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC | K_PMU, CONNECT);

            //4. Disable the PMU current load circuit.
            PD3xDcvUtil::setPmuILenILAdjVrange(iPinsTestCh, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);

            //5. Connect the PMU Load-BP switch.
            //6. Set FV feedback mode to FVbuffer.
            //7. Disconnect the PMU BP-Cap switch.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE | PMU_BP_CAP_WE, 0x0, 0x1, 0x0);

            //8. Set FV to 3.0V and MV, save measurment as MVSignalHigh.
            VI.ForceV(pinMLTestCh, fvSignalHigh);
            hwc.usDelay().wait(reg.getTag(1000).get()); // wait

            FloatM1D mvSignalHighM1D(pinMLTestCh.GetNumPins(), 1.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, mvSignalHighM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter mvSignalHighM1DIter(mvSignalHighM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                mvSignalHigh[slot] = *mvSignalHighM1DIter;

                if (verbose & SUPPORT_INFO) {

                    if(isSim)
                        mvSignalHigh[slot] = fvSignalHigh;

                    status &= GenericDlog::DLog(
                            /* testID   */ 21000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mvSignalHigh[slot],
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE TMU Signal FV High");

                }
            }

            //9. Set PMU FV source to GND and MV, save measurment as MVSignalLow.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x0);
            hwc.usDelay().wait(reg.getTag(1000).get());

            FloatM1D mvSignalLowM1D(pinMLTestCh.GetNumPins(), 1.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, mvSignalLowM1D, 0.0);

            utl_IRWFloatM1DIter mvSignalLowM1DIter(mvSignalLowM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                mvSignalLow[slot] = *mvSignalLowM1DIter;

                if (verbose & SUPPORT_INFO) {

                    if(isSim)
                        mvSignalLow[slot] = 0.0;

                    status &= GenericDlog::DLog(
                            /* testID   */ 22000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ mvSignalLow[slot],
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE TMU Signal FV Low");

                }
            }

            //10. Set TMU to rise time measurment.
            TMU.SetTrigger(pinMLTestCh, pinMLTestCh, TMU_TRIGGER_ON_PIN);
            TMU.SetRiseTimeMeasure(pinMLTestCh, 1);

            //11. Set FV to GND and TMU Vol and Voh to 20% and 80% of MVSignalHigh-MVSignalLow with respect to MVSignalLow.
            FloatM1D tmuVohM1D(pinMLTestCh.GetNumPins(), 0.0);
            FloatM1D tmuVolM1D(pinMLTestCh.GetNumPins(), 0.0);

            utl_IRWFloatM1DIter tmuVohM1DIter(tmuVohM1D, pinItr);
            utl_IRWFloatM1DIter tmuVolM1DIter(tmuVolM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();

                *tmuVohM1DIter = (mvSignalHigh[slot]-mvSignalLow[slot])*tmuInputSignalHighPerc+mvSignalLow[slot];
                *tmuVolM1DIter = (mvSignalHigh[slot]-mvSignalLow[slot])*tmuInputSignalLowPerc+mvSignalLow[slot];
            }

            DIGITAL.SetVohVol(pinMLTestCh, tmuVohM1D, tmuVolM1D);

            //12. Run a square signal by switching the PMU FV source between FV and GND with 100uS delay in between FV change.
            //13. Capture 10 rise time measurments and get the average rise time.
            std::map<int,std::vector<double>> saveTMUMeas;

            double tmuInputSignalCyles = 2*measTMUSamples;
            for (int idx = 0; idx < tmuInputSignalCyles; ++idx) {

                TMU.Start(pinMLTestCh);

                for (int idx2 = 0; idx2 < 2; ++idx2) {

                    PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x1);
                    hwc.usDelay().wait(reg.getTag(tmuInputSignalDelayUs).get());

                    PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x0);
                    hwc.usDelay().wait(reg.getTag(tmuInputSignalDelayUs).get());
                }

                std::map<int,bool> removeSlotChs;
                PinML pinMLValidTmuPins;

                getNoTmuEventChs(iPinsTestCh, removeSlotChs, (verbose & 0x200));
                getValidTmuMeasPinML(iPinsTestCh, removeSlotChs, pinMLValidTmuPins);

                utl_IPinML iPinsValidTmuPins = UTL_GetInternalPinML(pinMLValidTmuPins);

                FloatM1D tmuMeasM1D(pinMLValidTmuPins.GetNumPins(), 0.0);

                try {
                    TMU.ReadMeasureAverage(pinMLValidTmuPins, tmuMeasM1D, 0.0);
                }
                catch (...) {
                    //Dont abort test and continue. Diag can handle the exception thrown by this API call.
                }
                utl_IPinMLIter pinItr2;

                utl_IRWFloatM1DIter tmuMeasM1DIter(tmuMeasM1D, pinItr2);

                for (pinItr2 = iPinsValidTmuPins.Begin(); !pinItr2.End(); ++pinItr2) {
                    int slot = (*pinItr2).GetBoardSlot();

                    double tmuMeas(*tmuMeasM1DIter);

                    if (fabs(tmuMeas) > 1.0) //measurment for this test are not expected to be more than 1sec, invalid measurment will show are greater than 1e6.
                        continue;

                    saveTMUMeas[slot].push_back(tmuMeas);
                }
            }

            //14. Calculate the Capacitance from the measured sense resistor ResSenseR value and the 20-80 Percent rise time( C = RiseTime/(ResSenseR*ln(80Perc/20Perc))), save as dutCapacitance.
            //23. Calculate the Capacitance from the measured sense resistor ResSenseR value and the 20-80 Percent rise time( C = RiseTime/(ResSenseR*ln(V80Perc/V20Perc))), save as dutLbCapacitance.
            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                double tmuMeasAvg = getAverage(saveTMUMeas[slot], measTMUSamples, ((capLbPathIdx == 0) ? 5.0 : 10.0 ));

                double calcCapacitance = tmuMeasAvg/(chResSenseR[slot][chan]*log(tmuInputSignalHighPerc/tmuInputSignalLowPerc));

                if (capLbPathIdx == 0)
                    dutCapacitance[slot][chan] = calcCapacitance;
                else
                    dutLbCapacitance[slot][chan] = calcCapacitance;

                if (verbose & SUPPORT_INFO) {

                    if(isSim) {
                        tmuMeasAvg = 10.0e-6;
                        dutCapacitance[slot][chan] = 100.0e-12;
                        dutLbCapacitance[slot][chan] = 150.0e-12;
                    }

                    if (capLbPathIdx == 0) {
                        status &= GenericDlog::DLog(
                                /* testID   */ 23000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ tmuMeasAvg,
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ 200.0e-6,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_SEC,
                                /* comment  */ "VERBOSE TMU Signal Average Measurement for DUT Capacitance");

                        status &= GenericDlog::DLog(
                                /* testID   */ 24000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ dutCapacitance[slot][chan],
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ capacitanceLimit,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_FARAD,
                                /* comment  */ "VERBOSE Calculated DUT Capacitance");
                    } else {
                        status &= GenericDlog::DLog(
                                /* testID   */ 25000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ tmuMeasAvg,
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ 200.0e-6,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_SEC,
                                /* comment  */ "VERBOSE TMU Signal Average Measurement for DUT with LoadBoard Capacitance");

                        status &= GenericDlog::DLog(
                                /* testID   */ 26000,
                                /* slot     */ slot,
                                /* chan     */ chan+1,
                                /* value    */ dutLbCapacitance[slot][chan],
                                /* expected */ TR_NO_FLOAT,
                                /* loLim    */ TR_NO_FLOAT,
                                /* hiLim    */ capacitanceLimit,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_FARAD,
                                /* comment  */ "VERBOSE Calculated DUT with LoadBoard Capacitance");
                    }
                }
            }

            //24. Calculate the Loadboard Capacitance ( LB Capacitance = (dutLbCapacitance - dutCapacitance)) and datalog (calculated capacitace will have adjustments based on known hardware characteristic of the channel).
            for (pinItr = iPinsTestCh.Begin(); !pinItr.End() && capLbPathIdx == 1; ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                double lbCapacitance = dutLbCapacitance[slot][chan]-dutCapacitance[slot][chan];
                double chWithLbCapacitance = lbCapacitance+chCalcCap[slot][chan];

                if(isSim) {
                    lbCapacitance = 50.0e-12;
                    chWithLbCapacitance = 150.0e-12;
                }

                if (!lbCapOnly)
                    status &= GenericDlog::DLog(
                            /* testID   */ 30000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ chWithLbCapacitance,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ capacitanceLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DLOG_UNIT_FARAD,
                            /* comment  */ "Channel with Load Board Capacitance");

                status &= GenericDlog::DLog(
                        /* testID   */ 40000,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ lbCapacitance,
                        /* expected */ TR_NO_FLOAT,
                        /* loLim    */ TR_NO_FLOAT,
                        /* hiLim    */ capacitanceLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DLOG_UNIT_FARAD,
                        /* comment  */ "Load Board Capacitance");
            }

            //15. Set PMU FV source to FV.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_RTD_CPUD_FV_WE, 0x0, 0x0, 0x0, 0x1);
            hwc.usDelay().wait(reg.getTag(1000).get());

            //16. Connect the PMU BP-Cap switch.
            //17. Set FV feedback mode to Dout.
            //18. Disconnect the PMU Load-BP switch.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsTestCh, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE | PMU_BP_CAP_WE, 0x2, 0x0, PMU_BP_CAP_SET);

            //19. Set PMUs, TMUs, and ADCs to Default state.
            VI.InitializeMeasure(pinMLTestCh);
            VI.Disconnect(pinMLTestCh);
            TMU.Disconnect(pinMLTestCh);
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_Capacitance::Execute(const utl_IPinML& iPins)
{
    bool isCapLbMeasTask(false);
    bool lbCapOnly(false);
    DiagSupportLib::GetTaskParameter("IsCapLbMeasTask", isCapLbMeasTask, false);

    if (isCapLbMeasTask)
        DiagSupportLib::GetCharParameter("LbCapOnly", lbCapOnly);

    GenericDlog::useRegistry(PD3x_vrf_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    std::map<int,std::map<int,double>> chResSenseR;
    std::map<int,std::map<int,double>> chCalcCap;

    //1. Undock loadboard from the board.
    if (isCapLbMeasTask)
        ERR.ReportError(ERR_GENERIC_OK_DIALOG, "Remove loadboard from PD3x instruments", UTL_VOID, NO_SITES, UTL_VOID);

    PinML pinMLValidBoardRevPins;
    getValidBoardRevPinML(iPins, pinMLValidBoardRevPins);
    utl_IPinML iPinsValidBoardRevPins = UTL_GetInternalPinML(pinMLValidBoardRevPins);

    runtestResistanceMeasure(((!isCapLbMeasTask) ? iPinsValidBoardRevPins : iPins), chResSenseR);

    if (!lbCapOnly)
        runtestCapacitanceMeasure(iPinsValidBoardRevPins, chResSenseR, chCalcCap);

    if (isCapLbMeasTask)
        runtestLoadBoardCapacitanceMeasure(iPins, chResSenseR, chCalcCap);

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_Capacitance::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //The following clean up sequence covers standard test end and reset condition of both subtests.
    VI.SetClampsI(pins, 0.0e-3);
    VI.ForceV(pins, 0.0);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //19. Set PMU FV source to FV.
    //20. Connect the PMU BP-Cap switch.
    //21. Set FV feedback mode to Dout.
    //22. Disconnect the PMU Load-BP switch.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_SEQUENTIAL, PMU_SEL_FB_WE | PMU_LOAD_BP_WE | PMU_BP_CAP_WE | PMU_RTD_CPUD_FV_WE, 0x2, 0x0, PMU_BP_CAP_SET, 0x1);

    //Disable the PMU current load circuit. //Note: normally disconnect would disable Active Loads at disconnect call but will not do so if called a second time in a row wihout connect call preceding it.
    PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_SEQUENTIAL, PMU_IEN_WE, 0x0, 0x0, 0x0);

    VI.Disconnect(pins);
    VI.InitializeMeasure(pins);

    TMU.Disconnect(pins);
}

