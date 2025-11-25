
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
// Module: PSM5_PD2xPathResistance.cpp
//
// Purpose: Measures the resistance between connected boards.
//
// History:
//          08/06/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "config/phx_pd1/PD1Globals.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_PD2xPathResistance.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;


namespace {

    void getGroupSlotMap(std::map<int,int>& slotPairMap, std::vector<int> & slotsAGroup, std::vector<int> & slotsBGroup) {

        int maxSlotPairs = std::min(slotsAGroup.size(), slotsBGroup.size());

        for (int pairIdx = 0; pairIdx < maxSlotPairs; ++pairIdx) {
            slotPairMap[slotsBGroup[pairIdx]] = slotsAGroup[pairIdx];
            slotPairMap[slotsAGroup[pairIdx]] = slotsBGroup[pairIdx];
        }
    }

    void getGroupABPins(const utl_IPinML& iPins, std::vector<int> & slotsAGroup, PinML& groupAPins, PinML& groupBPins) {

        std::set<int> groupASlotsSet(slotsAGroup.begin(), slotsAGroup.end());

        const Core::Resource rsrcUsablePD2xPins(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(rsrcUsablePD2xPins); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            PinML slotPinML;

            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
                utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
                int pgid = pinRec.GetPgid();
                slotPinML += UTL_GetPinMLFromPgid(pgid);
            }

            if (groupASlotsSet.find(slot) != groupASlotsSet.end())
                groupAPins += slotPinML;
            else
                groupBPins += slotPinML;
        }
    }

    void getTestGroupABChs(int maxChsPerGroup, int groupNum, std::vector<int>& testGroupChsList) {

        int minGroupNum = 0;
        int maxGroupNum = ceil(80/maxChsPerGroup);
        int minGroupCh = (groupNum <= minGroupNum) ? 0 : ((groupNum)*maxChsPerGroup);
        int maxGroupCh = (groupNum >= maxGroupNum) ? 79 : ((groupNum+1)*maxChsPerGroup-1);

        for (int chIdx = 0; chIdx < MAX_VI_CHANNELS_PER_BOARD_PD1; ++chIdx) {

            int chIdxRel = chIdx%80;

            if ((chIdxRel < minGroupCh) || (chIdxRel > maxGroupCh))
                continue;

            testGroupChsList.push_back(chIdx);
        }
    }

}


bool PSM5_PD2xPathResistance::runtest(const utl_IPinML& iPins)
{
    double dummyVar(0.0);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    double mvRangeVoltage(0.0);
    int measSamples(1);
    double measDelay(0.0e-6);
    bool useLeakageDac(false);
    int channelsPerGroup(1);
    double groupABChsFVRange(0.0);
    double groupAChsFV(0.0);
    double groupBChsFV(0.0);

    std::map<int,int> groupABSlotPairs;

    double chMVExpect(0.0);
    double chMVLoLimit(0.0);
    double chMVHiLimit(0.0);
    int chMVDlogId(1000);

    double pathResistanceExpect(0.0);
    double pathResistanceLoLimit(0.0);
    double pathResistanceHiLimit(0.0);
    int pathResistanceDlogId(10000);

    double voltageDropRatioExpect(0.0);
    double voltageDropRatioLoLimit(0.0);
    double voltageDropRatioHiLimit(0.0);
    int voltageDropRatioDlogId(20000);


    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("UseLeakageDac", useLeakageDac);
    DiagSupportLib::GetCharParameter("ChannelsPerGroup", channelsPerGroup);
    DiagSupportLib::GetCharParameter("GroupABChsFVRange", groupABChsFVRange);
    DiagSupportLib::GetCharParameter("GroupAChsFV", groupAChsFV);
    DiagSupportLib::GetCharParameter("GroupBChsFV", groupBChsFV);


    DiagSupportLib::GetTaskLimits("ChannelMV", dummyVar, chMVLoLimit, chMVHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("PathResistance", pathResistanceExpect, pathResistanceLoLimit, pathResistanceHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("VoltageDropRatio", voltageDropRatioExpect, voltageDropRatioLoLimit, voltageDropRatioHiLimit, 0.0, 0.0, 0.0);

    const int channelsPerBuffer = 80;
    const int maxGroupNum = ceil(channelsPerBuffer/channelsPerGroup);
    const double idealResDacToDut = (useLeakageDac) ? 499009.5 : 1009.5;
    const double idealDacAtoBVoltage = groupAChsFV - groupBChsFV;
    getGroupSlotMap(groupABSlotPairs, groupASlots, groupBSlots);

    chMVExpect = (groupAChsFV - groupBChsFV)/2 + groupBChsFV;
    chMVLoLimit += chMVExpect;
    chMVHiLimit += chMVExpect;

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Set boards to default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //2. Set all channels to FV 0V at 10V range using Continuity DAC.
    VI.SetSource(pins, ((useLeakageDac) ? VI_SOURCE_LOAD_LEAKAGE : VI_SOURCE_LOAD_CONTINUITY));
    VI.ForceV(pins, 0.0, groupABChsFVRange);

    //3. Configure all channels to MV 10V range, 8.2us sampling interval, and 8 samples.
    VI.SetMeasureVRange(pins, mvRangeVoltage);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);

    //11. Repeat steps 5-10 for all channel groups.
    for (int groupIdx = 0; groupIdx < maxGroupNum; ++groupIdx) {

        //4. Groups all boards in pairs (A and B) and divide every group of 80 channels into 4 groups.
        std::vector<int> groupABChsList;
        PinML pinMLGroupAChs;
        PinML pinMLGroupBChs;
        std::map<int,std::map<int,double>> groupABChsMV; //indexed by slot and channel;

        getTestGroupABChs(channelsPerGroup, groupIdx, groupABChsList);

        PinGroupFilter filtGrpTestChs(iPins, groupABChsList);
        utl_IPinML iPinsTestChs = filtGrpTestChs.PinMLGroup();
        PinML pinMLTestChs(UTL_GetPinMLFromPgid(iPinsTestChs.GetPgid()));

        getGroupABPins(iPinsTestChs, groupASlots, pinMLGroupAChs, pinMLGroupBChs);

        utl_IPinML iPinsGroupAChs = UTL_GetInternalPinML(pinMLGroupAChs);

        //5. Connect groupA1 and groupB1 channels to DUT.
        VI.Connect(pinMLTestChs, VI_TO_DUT, VI_MODE_LOCAL);

        //6. Set groupA1 channels to FV 10V and groupB1 channels to FV 1V.
        VI.ForceV(pinMLGroupAChs, groupAChsFV, groupABChsFVRange);
        VI.ForceV(pinMLGroupBChs, groupBChsFV, groupABChsFVRange);

        //7. MV on selected channels.
        VI.ClearMeasurements(pinMLTestChs);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLTestChs, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        FloatM1D groupABChsMVM1D(pinMLTestChs.GetNumPins(), 0.0);
        VI.ReadMeasureAverage(pinMLTestChs, groupABChsMVM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter groupABChsMVM1DIter(groupABChsMVM1D, pinItr);

        for (pinItr = iPinsTestChs.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            int cage = slot/FIRST_THCTL_SLOT;

            groupABChsMV[slot][chan] = *groupABChsMVM1DIter;

            double chMV = *groupABChsMVM1DIter;

            if (isSim)
                chMV = chMVExpect;

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ chMVDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ chMV,
                    /* expected */ chMVExpect,
                    /* loLim    */ chMVLoLimit,
                    /* hiLim    */ chMVHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ "Measured voltage");

        }

        //8. Calculate the resistance between channel pairs and the ratio of the voltage drop from DAC to DUT of the selected channels ((10V-MV_A)/ (1V-MV_B)).
        for (pinItr = iPinsGroupAChs.Begin(); !pinItr.End(); ++pinItr) {
            int slotA = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            int cage = slotA/FIRST_THCTL_SLOT;

            int slotB = groupABSlotPairs[slotA];

            double chAMV = groupABChsMV[slotA][chan];
            double chBMV = groupABChsMV[slotB][chan];

            double chABVDiff = chAMV - chBMV;
            double chABVDiffRatio = chABVDiff/idealDacAtoBVoltage;

            double pathResistance = (2*idealResDacToDut*chABVDiffRatio)/(1.0-chABVDiffRatio);

            double voltageDropRatio = fabs((groupAChsFV-chAMV)/(groupBChsFV-chBMV));

            if(isSim) {
                pathResistance = pathResistanceExpect;
                voltageDropRatio = voltageDropRatioExpect;
            }

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ pathResistanceDlogId,
                    /* slot     */ slotA,
                    /* chan     */ chan+1,
                    /* value    */ pathResistance,
                    /* expected */ pathResistanceExpect,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ pathResistanceHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_OHM,
                    /* comment  */ "Measured path resistance");

            if (pathResistance < 0.0)
                GenericDlog::DLogFailMessage(slotA, chan+1, pathResistanceDlogId, "", "Resistance value is negative.");

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ voltageDropRatioDlogId,
                    /* slot     */ slotA,
                    /* chan     */ chan+1,
                    /* value    */ voltageDropRatio,
                    /* expected */ voltageDropRatioExpect,
                    /* loLim    */ voltageDropRatioLoLimit,
                    /* hiLim    */ voltageDropRatioHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_NONE,
                    /* comment  */ "Voltage drop ratio from DAC to DUT");

        }

        //9. Set groupA1 and groupB1 channels to FV 0V.
        VI.ForceV(pinMLTestChs, 0.0, groupABChsFVRange);

        //10. Disconnect groupA1 and groupB1 channels from DUT.
        VI.Disconnect(pinMLTestChs);
    }


    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[0]&statusPSM5Cage[1]);
}


LTXC::DCVAPI::DiagStatus PSM5_PD2xPathResistance::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    const char *groupASlotsList;
    DCVAPI::DiagSupportAPI::GetCharParameter("GroupASlotList", groupASlotsList);
    std::string const groupASlotsListBuff(groupASlotsList);
    Psm5DiagUtil::getSlotVector(groupASlotsListBuff, groupASlots);

    const char *groupBSlotsList;
    DCVAPI::DiagSupportAPI::GetCharParameter("GroupBSlotList", groupBSlotsList);
    std::string const groupBSlotsListBuff(groupBSlotsList);
    Psm5DiagUtil::getSlotVector(groupBSlotsListBuff, groupBSlots);

    PinML validPD2xPins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlots, validPD2xPins, skipPsm5Check);
    } else {
        const char *pinList;
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        pinListBuff = std::string(pinList);

        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotList", slotList);
        std::string const slotListBuff(slotList);
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);

        const PinML allPD2xPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);
    }
    
    if (validPD2xPins.GetNumPins() > 0) {
        utl_IPinML validPD2xIPins = UTL_GetInternalPinML(validPD2xPins);
        runtest(validPD2xIPins);   // pass the full pin list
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


void PSM5_PD2xPathResistance::TaskCleanup(const utl_IPinML& iPins)
{
    PinML allPD2xPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());

    PinML validPD2xPins;
    Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);

    //12. Set boards to default state.
    if (validPD2xPins.GetNumPins() > 0) {
        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_LEAKAGE);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.InitializeMeasure(validPD2xPins);
        VI.Disconnect(validPD2xPins);
    }
}

