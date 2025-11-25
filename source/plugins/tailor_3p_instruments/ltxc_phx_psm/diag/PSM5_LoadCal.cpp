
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
// Module: PSM5_LoadCal.cpp
//
// Purpose: Load CalData for instruments specified in the PSM5.
//
// History:
//          08/09/2021 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/manager/ThreadInfo.h"
#include "core/instrument_generic/caldata/CalDataCharacterizer.h"
#include "genericDlog.h"
#include "PSM5_Dlog.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_LoadCal.h"
#include "PSM_TestID_Registry.h"
#include "dev/UTLDriverManager.h"                               // for UTL_DRIVER_MANAGER
#include "dev/UTLDriver.h"                                      // for UTL_DRIVER
#include <mutex>
#include "UnisonPlugin.h"
#include "boost/filesystem.hpp"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

namespace {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }
}

LTXC::DCVAPI::DiagStatus PSM5_LoadCal::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    // reference PSM5_Dlog to parse the DDIF Pogo Ring Pinout csv file once (the first call)
    PSM5_Dlog::Reference();

    bool skipPsm5Check(false);
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);

    bool dumpPogoPinout(false);
    DiagSupportLib::GetCharParameter("DumpPogoPinout", dumpPogoPinout);

    Core::Resource allValidViRsrc; // all resources from all instruments specified in PSM5

    // GX1 pins
    const char *gx1PinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("Gx1PinList", gx1PinList);
    // Due to a bug in GetCharParameter, must copy the string to a temp buffer
    // before calling GetCharParameter again.
    std::string const gx1PinListBuff(gx1PinList);
    Core::Resource gx1Rsrcs("GX1");
    gx1Rsrcs |= Core::Resource("GX1_256");
    if (gx1Rsrcs.any() && !gx1PinListBuff.empty()) { // check if GX1 is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("Gx1SlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const gx1Pins(gx1PinListBuff.c_str());
        PinML validGx1Pins;
        Psm5DiagUtil::GetValidViPinML(iPins, gx1Pins, Psm5DiagUtil::All, validSlots, validGx1Pins, skipPsm5Check);
        Core::Resource validGx1Rsrc(UTL_GetInternalPinML(validGx1Pins).GetFilteredTesterBusResource());
        validGx1Rsrc &= gx1Rsrcs;
        allValidViRsrc |= validGx1Rsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("GX1x", validSlots, 0, 191);
    }

    // MP1 pins
    const char *mp1PinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("Mp1PinList", mp1PinList);
    std::string const mp1PinListBuff(mp1PinList);
    Core::Resource const mp1Rsrcs("MP1");
    if (mp1Rsrcs.any() && !mp1PinListBuff.empty()) { // check if MP1 is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("Mp1SlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const mp1Pins(mp1PinListBuff.c_str());
        PinML validMp1Pins;
        Psm5DiagUtil::GetValidViPinML(iPins, mp1Pins, Psm5DiagUtil::All, validSlots, validMp1Pins, skipPsm5Check);
        Core::Resource validMp1Rsrc(UTL_GetInternalPinML(validMp1Pins).GetFilteredTesterBusResource());
        validMp1Rsrc &= mp1Rsrcs;
        allValidViRsrc |= validMp1Rsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("MP1x", validSlots, 0, 83);
    }

    // PD2x pins
    const char *pd2xPinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("Pd2xPinList", pd2xPinList);
    std::string const pd2xPinListBuff(pd2xPinList);
    Core::Resource const pd2xRsrcs("PD2");
    if (pd2xRsrcs.any() && !pd2xPinListBuff.empty()) { // check if PD2x is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("Pd2xSlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const pd2xPins(pd2xPinListBuff.c_str());
        PinML validPd2xPins;
        Psm5DiagUtil::GetValidViPinML(iPins, pd2xPins, Psm5DiagUtil::All, validSlots, validPd2xPins, skipPsm5Check);
        Core::Resource validPd2xRsrc(UTL_GetInternalPinML(validPd2xPins).GetFilteredTesterBusResource());
        validPd2xRsrc &= pd2xRsrcs;
        allValidViRsrc |= validPd2xRsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("PD2x", validSlots, 1, 320);
    }

    // VIS16 pins
    const char *vis16PinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("Vis16PinList", vis16PinList);
    std::string const vis16PinListBuff(vis16PinList);
    Core::Resource const vis16Rsrcs("VIS16");
    if (vis16Rsrcs.any() && !vis16PinListBuff.empty()) { // check if VIS16 is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("Vis16SlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const vis16Pins(vis16PinListBuff.c_str());
        PinML validVis16Pins;
        Psm5DiagUtil::GetValidViPinML(iPins, vis16Pins, Psm5DiagUtil::All, validSlots, validVis16Pins, skipPsm5Check);
        Core::Resource validVis16Rsrc(UTL_GetInternalPinML(validVis16Pins).GetFilteredTesterBusResource());
        validVis16Rsrc &= vis16Rsrcs;
        allValidViRsrc |= validVis16Rsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("VIS16", validSlots, 1, 16);
    }

    // VI1x pins
    const char *vi1xPinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("Vi1xPinList", vi1xPinList);
    std::string const vi1xPinListBuff(vi1xPinList);
    Core::Resource const vi1xRsrcs("VI1");
    if (vi1xRsrcs.any() && !vi1xPinListBuff.empty()) { // check if VI1x is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("Vi1xSlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const vi1xPins(vi1xPinListBuff.c_str());
        PinML validVi1xPins;
        Psm5DiagUtil::GetValidViPinML(iPins, vi1xPins, Psm5DiagUtil::All, validSlots, validVi1xPins, skipPsm5Check);
        Core::Resource validVi1xRsrc(UTL_GetInternalPinML(validVi1xPins).GetFilteredTesterBusResource());
        validVi1xRsrc &= vi1xRsrcs;
        allValidViRsrc |= validVi1xRsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("VI1x", validSlots, 1, 16);
    }

    // HDVI pins
    const char *hdviPinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("HdviPinList", hdviPinList);
    std::string const hdviPinListBuff(hdviPinList);
    Core::Resource const hdviRsrcs("HDVI");
    if (hdviRsrcs.any() && !hdviPinListBuff.empty()) { // check if HDVI is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("HdviSlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const hdviPins(hdviPinListBuff.c_str());
        PinML validHdviPins;
        Psm5DiagUtil::GetValidViPinML(iPins, hdviPins, Psm5DiagUtil::All, validSlots, validHdviPins, skipPsm5Check);
        Core::Resource validHdviRsrc(UTL_GetInternalPinML(validHdviPins).GetFilteredTesterBusResource());
        validHdviRsrc &= hdviRsrcs;
        allValidViRsrc |= validHdviRsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("HDVI", validSlots, 1, 72);
    }

    // PMVIx pins
    const char *pmvixPinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("PmvixPinList", pmvixPinList);
    std::string const pmvixPinListBuff(pmvixPinList);
    Core::Resource const pmvixRsrcs("PMVIx");
    if (pmvixRsrcs.any() && !pmvixPinListBuff.empty()) { // check if PMVIx is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("PmvixSlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const pmvixPins(pmvixPinListBuff.c_str());
        PinML validPmvixPins;
        Psm5DiagUtil::GetValidViPinML(iPins, pmvixPins, Psm5DiagUtil::All, validSlots, validPmvixPins, skipPsm5Check);
        Core::Resource validPmvixRsrc(UTL_GetInternalPinML(validPmvixPins).GetFilteredTesterBusResource());
        validPmvixRsrc &= pmvixRsrcs;
        allValidViRsrc |= validPmvixRsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("PMVIx", validSlots, 1, 72);
    }

    // HSI2x pins
    const char *hsi2xPinList;
    DCVAPI::DiagSupportAPI::GetCharParameter("Hsi2xPinList", hsi2xPinList);
    std::string const hsi2xPinListBuff(hsi2xPinList);
    Core::Resource hsi2xRsrcs("HSI2x");
    if (hsi2xRsrcs.any() && !hsi2xPinListBuff.empty()) { // check if HSI2x is in the system and parameter list
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("Hsi2xSlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PinML const hsi2xPins(hsi2xPinListBuff.c_str());
        PinML validHsi2xPins;
        Psm5DiagUtil::GetValidViPinML(iPins, hsi2xPins, Psm5DiagUtil::All, validSlots, validHsi2xPins, skipPsm5Check);
        Core::Resource validHsi2xRsrc(UTL_GetInternalPinML(validHsi2xPins).GetFilteredTesterBusResource());
        validHsi2xRsrc &= hsi2xRsrcs;
        allValidViRsrc |= validHsi2xRsrc;
        if (dumpPogoPinout)
            PSM5_Dlog::Reference().dump("HSI2x", validSlots, 1, 128);
    }

    Core::Resource sduCbitRsrcs("SDUCBIT");
    if (sduCbitRsrcs.any() && dumpPogoPinout) {
        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("SduSlotList", slotList);
        std::string const slotListBuff(slotList);
        std::set<int> validSlots;
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);
        PSM5_Dlog::Reference().dump("SDU", validSlots, 1, 128);
    }

    GenericDlog::useRegistry(PSM_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int verbose(0);
    int const dlogId(0);
    bool const isSim(TesterBusIf::isSimMode());

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    // Load CalData for all instruments specified in PSM5
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    bool isAnyCalLoaded(false);
    for (LTXC::Core::SlotRsrcIter slotItr(allValidViRsrc); !slotItr.atEnd(); ++slotItr) {
        int const slot(slotItr.getSlotId());
        int const cage(slot/FIRST_THCTL_SLOT);

        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr); //Populate hwc with slotItr contents
        // access the specific instrument CalData object through the base class pointer.
        std::lock_guard<std::recursive_mutex> lock(mtx());
        Core::InstrCal *calData(dynamic_cast<Core::InstrCal*>(Core::InstrCal::findCalTable(slotItr.getSlotId())));
        if (calData) {
            calData->writeDataToHw(hwc);
        }

        statusPSM5Cage[cage] &= DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  // for SMC+ status
        isAnyCalLoaded = true;
    }

    if (isAnyCalLoaded) {
        // Datalog PSM5 for status
        const Core::Resource psm5Rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int const cage(slot/FIRST_THCTL_SLOT);

            //For SMC+ status
            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slot, 0, 0, "", "");
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}
