
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2024 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : FPVI_LbPresentOverride.cpp
// Created: 04/10/2024
// Description:
//              Load Board Present Override
// History:
//
///////////////////////////////////////////////////////////////////////////


#include "FPVI_LbPresentOverride.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h"
#include "SYSTEMDiag.h"
#include "../check/FPVI_Check_TestID_Registry.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "XDB/Phoenix/derived/registers/SDU.h"


using namespace LTXC;
using namespace LTXC::PHX_FPVI::SEG1::FPVI;
using namespace SDU::SEG1::SDU;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;


bool FPVI_LbPresentOverride::runtest(const utl_IPinML& iPins, bool lbPresentOverride)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    bool lbPresentStateChk(false);
    int verbose(0);
    std::map<int,bool> foundSDUSlot;

    int lbPresentStateDlogId = (lbPresentOverride) ? 1000 : 0; 
    int lbPresentStateExpect = (lbPresentOverride) ? 1 : 0;
    std::string lbPresentStateDlogMsg = (lbPresentOverride) ? "LB_PRESENT state ON" : "LB_PRESENT state OFF";

    //These settings works for DMDx and DxV
    const int segmentSDU(1);
    int setLBPresentSDU = LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_BP_LB_PRESENT_OVR | LB_CSR_DIAG_MODE_WE | LB_CSR_DIAG_MODE;
    int unsetLBPresentSDU = LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_DIAG_MODE_WE;

    DiagSupportLib::GetTaskParameter("LbPresentStateChk", lbPresentStateChk, false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int maxLogicalSlotsPerCage = translator.getMaxLogicalSlotsPerCage();

    PinGroupFilter filtGrpBy1(iPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());

    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int const cageNum((*cageItr).first);
        const utl_IPinML iPinsPerCage = ((*cageItr).second); // this contains all the pins for this cage

        int startSlot = cageNum*maxLogicalSlotsPerCage;
        int endSlot = (cageNum+1)*maxLogicalSlotsPerCage;
        int slotSDU(-1);

        for (int slotIdx = startSlot; slotIdx < endSlot; ++slotIdx)
        {
            Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotIdx);
            if (!instr)
                continue;

            std::string name = instr->getInstrName();
            if (name.find("SDU") != std::string::npos)
            {
                slotSDU = slotIdx;
                foundSDUSlot[cageNum] = true;

                if (lbPresentOverride)
                    UTL::UTL_SYSTEMDIAG::WriteRegister(LB_CSR, slotSDU, segmentSDU, setLBPresentSDU);
                else
                    UTL::UTL_SYSTEMDIAG::WriteRegister(LB_CSR, slotSDU, segmentSDU, unsetLBPresentSDU);
            }
        }

        if (slotSDU == -1)
            foundSDUSlot[cageNum] = false;

    }

    SlotIPinMLMap slotPinsGrpBySlotMap(filtGrpBy1.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;
        utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 

        int cageNum(-1);
        translator.systemSlot2physicalCageSlot(slot, cageNum);

        if (!foundSDUSlot[cageNum]) {
            GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0, "Unable to override LB_Present state; SDU not found in this instrument's cage.", "");
            continue;
        }

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        Core::HWContext::ResourcePusher slotPush(hwc, iPinsPerSlot.GetFilteredTesterBusResource());

        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(1));

        reg.write(BRD_CSR, BRD_CSR_LB_PRESENT_ERR);

        unsigned int regDat = reg.read(BRD_CSR);

        if (isSim)
            regDat = (lbPresentOverride) ? BRD_CSR_LB_PRESENT : 0;

        if (verbose & 0x1)
            std::cout << "BRD_CSR 0x" << std::hex << regDat << std::dec << std::endl;

        if (lbPresentStateChk) {

            status &= GenericDlog::DLog(
                    /* testID   */ lbPresentStateDlogId,
                    /* slot     */ slot,
                    /* chan     */ 0,
                    /* value    */ ((regDat & BRD_CSR_LB_PRESENT) ? 1 : 0),
                    /* expected */ lbPresentStateExpect,
                    /* loLim    */ lbPresentStateExpect,
                    /* hiLim    */ lbPresentStateExpect,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_INT,
                    /* comment  */ lbPresentStateDlogMsg.c_str());
        }
        else
            DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");  //For SMC+ status
    }

    return status;
}


LTXC::DCVAPI::DiagStatus FPVI_LbPresentOverride::Execute(const utl_IPinML& iPins)
{

    bool lbPresentStateChk(false);
    bool lbPresentOverride(false);
    int verbose(0);
    DiagSupportLib::GetTaskParameter("LbPresentStateChk", lbPresentStateChk, false);
    DiagSupportLib::GetTaskParameter("LbPresentOverride", lbPresentOverride, false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    DCV::GenericDlog::useRegistry(FPVI_ck_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (verbose & 0x8)
        Core::TesterBusIf().enableLog();

    if (lbPresentStateChk) {
        runtest(iPins, false);
        runtest(iPins, true);
    }
    else
        runtest(iPins, lbPresentOverride);

    if (verbose & 0x8)
        Core::TesterBusIf().disableLog();

    return DCVAPI::DIAGSTATUS_PASS;
}
