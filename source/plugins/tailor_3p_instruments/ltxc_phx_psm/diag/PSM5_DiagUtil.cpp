/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     PSM5_DiagUtil.cpp
/// \brief    Utility functions used by PSM5 checker.
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <set>
#include <fstream>
#include "dev/PinGroupFilter.h"                    // PinGroupFilter
#include "Unison.h"
#include "PSM5_DiagUtil.h"
#include "system/diag/SYSTEMDiag.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/phx_pd1/PD1Globals.h"
#include "core/corelib/caldata/CalFile.h"
#include "support_lib/gx_digital/cal_support/GX1CalApplicator.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace Core;
using namespace std;

// Find the PSM5 for each crate.  The key of the map is crate number (e.g. 0
// or 1), and the second is the testerBus slot number where the PSM5 is
// located in that crate.
std::map<int, int> & Psm5DiagUtil::psm5CageMap()
{
    static std::map<int,int> * instance = new std::map<int,int>();
    static bool initialized = false;
    if (!initialized) {
        Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
        Core::Resource psm5Rsrc("PSM5");
        for (int slot = 0; slot < 63; slot++)
        {
            StringS name = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot);
//            std::cout << "slot:" << slot << " name:" << name << std::endl;
        }
        for (Core::SlotRsrcIter sItr(psm5Rsrc); !sItr.atEnd(); ++sItr) {
            int psm5Slot = sItr.getSlotId();
            int cage = -1;
            xlator.systemSlot2physicalCageSlot(psm5Slot, cage);
            // Initialize the PSM5 cage map.  The key of the map is crate, and the
            // second is the testerBus slot number.
            (*instance)[cage] = psm5Slot;
        }  // for sItr
        initialized = true;
    }
    return *instance;
}

Psm5DiagUtil::Psm5DiagUtil()
{
}

//// Function description comments are in the header file.
//Core::Instrument *Psm5DiagUtil::getInstrumentForSlot(int slot)
//{
//    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
//    if (!instr) {
//        std::ostringstream detail;
//        detail << slot << ".";
//        COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find PSM5 Instrument object for slot ", detail.str());
//    }
//    return instr;
//}
//int Psm5DiagUtil::GetPsm5Slot(int slot)
//{
//    Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
//    int cage = -1;
//    xlator.systemSlot2physicalCageSlot(slot, cage);
//    // Switch controls for each IMA must be handled using the proper PSM5
//    // board (one PSM5 per IMA).
//    return psm5CageMap()[cage];
//}

void Psm5DiagUtil::GetPinMLFromIPinMLForPsm5Pin(
    const utl_IPinML & iPins,
    const Core::Resource & psm5SelectedRsrc,
    PinML & pins)
{
    Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        int slot = slotItr.getSlotId();
        int cage = -1;
        xlator.systemSlot2physicalCageSlot(slot, cage);
        // Switch controls for each IMA must be handled using the proper PSM5
        // board (one PSM5 per IMA).
        int psm5Slot = psm5CageMap()[cage];
        std::ostringstream buff;
        buff << "Slot" << psm5Slot;
        Core::Resource psm5SlotRsrc(buff.str());
#if 0
        std::cout << "psm5Slot: " << psm5Slot << std::endl;
        std::cout << "psm5SelectedRsrc: " << psm5SelectedRsrc << std::endl;
        std::cout << "psm5SlotRsrc: " << psm5SlotRsrc << std::endl;
#endif

        if (! psm5SelectedRsrc.hasIntersect(psm5SlotRsrc)) {
            // GX1/DPIN96/HDVI pins can be in both cages / crates
            // If this PSM5 slot was not selected by the SMC+ user, skip it.
            continue;
        }
        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
        int pgid = pinRec.GetPgid();
        pins += UTL_GetPinMLFromPgid(pgid);
        }
    }
}

////*************************************************************************
//// Check Finger board
////*************************************************************************
//bool Psm5DiagUtil::CheckFingerBoard(
//    const utl_IPinML& iPins,
//    std::string const & fbName,
//    std::string const & altFbName,
//    std::string const & partNum)
//{
//    bool status = true;
//
//    if (TesterBusIf::isSimMode()) {
//      return status;
//    }
//
//    // Get Slot of the board being tested
//    std::vector<int> vSlot;
//    //DCVAPI::DiagSupportAPI::GetTargetLocation(vSlot);
//    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
//    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
//        int slot = slotItr.getSlotId();
//        vSlot.push_back(slot);
//    }
//    if (vSlot.size() < 1) {
//        DCVAPI::DLOG::DLogFailMessage(0,0,0,"No slot found","");
//        return false;
//    }
//
//    LTXC::Core::TesterBus::UserSystemTranslator const &translator(
//        LTXC::Core::TesterBusIf().getUserSystemTranslator());
//    // Loop on all slots of the board being tested
//    for (int i=0; i<vSlot.size(); ++i) {
//        int iSlot = vSlot[i];
//        int module;
//        translator.systemSlot2physicalCageSlot(iSlot, module);
//
//        std::vector<std::string> fbNameList = { fbName, altFbName };
//        if (DCVAPI::DiagSupportAPI::rightFingerBoard(DCVAPI::DiagSupportAPI::getMainStreet(module), iSlot, fbNameList) == false) 
//        {
//            std::ostringstream buff;
//            buff << " " << fbName.c_str() << " or " << altFbName.c_str() << " PN " << partNum << ".";
//            DCVAPI::DLOG::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
//            "match what the test expects", buff.str().c_str());
//            status = false;
//        }
//    }
//    return status;
//}
void Psm5DiagUtil::GetValidPD2xPinML(
        const utl_IPinML & psm5iPins,
        const PinML & allPD2xPins,
        const std::set<int> & validSlots,
        PinML & validPD2xPins,
        bool skipPsm5Check,
        int cmdConfig)
{

    bool isPSM5Cage[2] = {false, false};
    double chPercent = (SEL_ALL_CH&cmdConfig) ? 1.0 : 0.9;

    utl_IPinML pd2xIPins = UTL_GetInternalPinML(allPD2xPins);

    //For PD2x in PSM5, channel 1 to 288 are used, other channels do not connect to anyting.
    PinGroupFilter filtGrpUsablePD2xPins(pd2xIPins, MAX_VI_CHANNELS_PER_BOARD_PD1, chPercent, 0);
    utl_IPinML iPinsUsablePD2xPins = filtGrpUsablePD2xPins.PinMLGroup();

    if (!skipPsm5Check) {
        const Core::Resource psm5Rsrc(psm5iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int cage = slot/FIRST_THCTL_SLOT;
            isPSM5Cage[cage] = true;
        }
    } else {
        isPSM5Cage[0] = isPSM5Cage[1] = true; // set to true to bypass the PSM5 check
    }

    //Get valid slot pins from the selected PSM5 cages.
    const Core::Resource rsrcUsablePD2xPins(iPinsUsablePD2xPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(rsrcUsablePD2xPins); !slotItr.atEnd(); ++slotItr) {
        int const slot(slotItr.getSlotId());
        int const cage = slot/FIRST_THCTL_SLOT;

        // If the skipPsm5Check flag is set to true, skip the checking for PSM5 on a cage.
        // If the validSlots set is empty, skip the checking for the valid slot.
        if (!isPSM5Cage[cage] || (!validSlots.empty() && !validSlots.count(slot)))
            continue;

        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
            utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
            int pgid = pinRec.GetPgid();
            validPD2xPins += UTL_GetPinMLFromPgid(pgid);
        }
    }
}

void Psm5DiagUtil::GetValidViPinML(
        const utl_IPinML & psm5IPins,
        const PinML & allViPins,
        UnusedViInstType unusedViInstType,
        const std::set<int> & validSlots,
        PinML & validViPins,
        bool skipPsm5Check)
{

    bool isPSM5Cage[2] = {false, false};

    if (!skipPsm5Check) {
        const Core::Resource psm5Rsrc(psm5IPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int cage = slot/FIRST_THCTL_SLOT;
            isPSM5Cage[cage] = true;
        }
    } else {
        isPSM5Cage[0] = isPSM5Cage[1] = true; // set to true to bypass the PSM5 check
    }

    utl_IPinML allViIPins(UTL_GetInternalPinML(allViPins));
    Core::Resource validViRsrc(allViIPins.GetFilteredTesterBusResource());
    switch (unusedViInstType) {
    case Vis16: {
        Core::Resource const vis16Rsrcs("VIS16");
        if (isPSM5Cage[0] && findSlot(vis16Rsrcs, unusedVis16SlotCage1)) {
            PinML const unusedVis16PinML(unusedVis16PinsCage1.c_str());
            Core::Resource const unusedVis16Rsrc(UTL_GetInternalPinML(unusedVis16PinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedVis16Rsrc;
        }
        if (isPSM5Cage[1] && findSlot(vis16Rsrcs, unusedVis16SlotCage2)) {
            PinML const unusedVis16PinML(unusedVis16PinsCage2.c_str());
            Core::Resource const unusedVis16Rsrc(UTL_GetInternalPinML(unusedVis16PinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedVis16Rsrc;
        }
        break;
    }
    case Vi1x: {
        Core::Resource const vi1xRsrcs("VI1");
        if (isPSM5Cage[0] && findSlot(vi1xRsrcs, unusedVi1xSlotCage1)) {
            PinML const unusedVi1xPinML(unusedVi1xPinsCage1.c_str());
            Core::Resource const unusedVi1xRsrc(UTL_GetInternalPinML(unusedVi1xPinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedVi1xRsrc;
        }
        if (isPSM5Cage[1] && findSlot(vi1xRsrcs, unusedVi1xSlotCage2)) {
            PinML const unusedVi1xPinML(unusedVi1xPinsCage2.c_str());
            Core::Resource const unusedVi1xRsrc(UTL_GetInternalPinML(unusedVi1xPinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedVi1xRsrc;
        }
        break;
    }
    case Hdvi: {
        Core::Resource const hdviRsrcs("HDVI");
        if (isPSM5Cage[0] && findSlot(hdviRsrcs, unusedHdviSlotCage1)) {
            PinML const unusedHdviPinML(unusedHdviPinsCage1.c_str());
            Core::Resource const unusedHdviRsrc(UTL_GetInternalPinML(unusedHdviPinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedHdviRsrc;
        }
        if (isPSM5Cage[1] && findSlot(hdviRsrcs, unusedHdviSlotCage2)) {
            PinML const unusedHdviPinML(unusedHdviPinsCage2.c_str());
            Core::Resource const unusedHdviRsrc(UTL_GetInternalPinML(unusedHdviPinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedHdviRsrc;
        }
        break;
    }
    case Pmvix: {
        Core::Resource const pmvixRsrcs("PMVIx");
        if (isPSM5Cage[0] && findSlot(pmvixRsrcs, unusedPmvixSlotCage1)) {
            PinML const unusedPmvixPinML(unusedPmvixPinsCage1.c_str());
            Core::Resource const unusedPmvixRsrc(UTL_GetInternalPinML(unusedPmvixPinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedPmvixRsrc;
        }
        if (isPSM5Cage[1] && findSlot(pmvixRsrcs, unusedPmvixSlotCage2)) {
            PinML const unusedPmvixPinML(unusedPmvixPinsCage2.c_str());
            Core::Resource const unusedPmvixRsrc(UTL_GetInternalPinML(unusedPmvixPinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedPmvixRsrc;
        }
        break;
    }
    case Hsi2x: {
        Core::Resource hsi2xRsrcs("HSI2x");
        PinML const unusedHsi2xPinML(unusedHsi2xPins.c_str());
        Core::Resource unusedHsi2xRsrc(UTL_GetInternalPinML(unusedHsi2xPinML).GetFilteredTesterBusResource());
        unusedHsi2xRsrc &= hsi2xRsrcs;
        validViRsrc -= unusedHsi2xRsrc;
        break;
    }
    case Mp1: {
        Core::Resource const mp1Rsrcs("MP1");
        if (isPSM5Cage[0] && findSlot(mp1Rsrcs, unusedMp1SlotCage1)) {
            PinML const unusedMp1PinML(unusedMp1PinsCage1.c_str());
            Core::Resource const unusedMp1Rsrc(UTL_GetInternalPinML(unusedMp1PinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedMp1Rsrc;
        }
        if (isPSM5Cage[1] && findSlot(mp1Rsrcs, unusedMp1SlotCage2)) {
            PinML const unusedMp1PinML(unusedMp1PinsCage2.c_str());
            Core::Resource const unusedMp1Rsrc(UTL_GetInternalPinML(unusedMp1PinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedMp1Rsrc;
        }
        break;
    }
    case Gx1: {
        Core::Resource gx1Rsrcs("GX1");
        Core::Resource const gx1_256Rsrcs("GX1_256");
        gx1Rsrcs += gx1_256Rsrcs;
        if (isPSM5Cage[0] && findSlot(gx1Rsrcs, unusedGx1SlotCage1)) {
            PinML const unusedGx1PinML(unusedGx1PinsCage1.c_str());
            Core::Resource const unusedGx1Rsrc(UTL_GetInternalPinML(unusedGx1PinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedGx1Rsrc;
        }
        if (isPSM5Cage[1] && findSlot(gx1Rsrcs, unusedGx1SlotCage2)) {
            PinML const unusedGx1PinML(unusedGx1PinsCage2.c_str());
            Core::Resource const unusedGx1Rsrc(UTL_GetInternalPinML(unusedGx1PinML).GetFilteredTesterBusResource());
            validViRsrc -= unusedGx1Rsrc;
        }
        break;
    }
    default:
        break;
    }

    // Get valid slot pins from the selected PSM5 cages.
    for (Core::SlotRsrcIter slotItr(validViRsrc); !slotItr.atEnd(); ++slotItr) {
        int const slot(slotItr.getSlotId());
        int const cage(slot/FIRST_THCTL_SLOT);

        // If the skipPsm5Check flag is set to true, skip the checking for PSM5 on a cage
        // If the validSlots set is empty, skip the checking for the valid slot.
        if (!isPSM5Cage[cage] || (!validSlots.empty() && !validSlots.count(slot)))
            continue;

        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
            utl_PinSRec const & pinRec(utl_PinSRec::Lookup(rItr.getResourceItem()));
            if (unusedViInstType == Vi1x) {
                std::string const pinName(UTL_GetPinName(pinRec));
                if (pinName.back() != 'A') // only use "_A" channels for VI1x
                    continue;
            }
            int const pgid(pinRec.GetPgid());
            validViPins += UTL_GetPinMLFromPgid(pgid);
        }
    }
}

void Psm5DiagUtil::GetValidOrderViPinML(
        const utl_IPinML & psm5IPins,
        const PinML & allViPins,
        UnusedViInstType unusedViInstType,
        const std::set<int> & validSlots,
        PinML & validViPins,
        PinML & validViPinsA,
        PinML & validViPinsB,
        bool skipPsm5Check)
{
    // only support HSI2x and MP1
    if (unusedViInstType != Psm5DiagUtil::Hsi2x && unusedViInstType != Psm5DiagUtil::Mp1) {
        std::cout << "Error: Only HSI2x and MP1 are supported in Psm5DiagUtil::GetValidOrderViPinML()" << std::endl;
        return;
    }
    int const numChans(unusedViInstType == Psm5DiagUtil::Hsi2x ? numHsi2xChans : numMp1Chans);

    // get all VI valid pins from all VI pins and PSM5 pins
    PinML viPins;
    Psm5DiagUtil::GetValidViPinML(psm5IPins, allViPins, unusedViInstType, validSlots, viPins, skipPsm5Check);
    utl_IPinML viIPins(UTL_GetInternalPinML(viPins));

    // order the VI valid pins by slot base the group A/B pin pairs specified
    // in viPinListA and viPinListB
    Core::Resource viRsrc(viIPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(viRsrc); !slotItr.atEnd(); ++slotItr) {
        Core::Resource const &slotRsrc(*slotItr);
        int const slot(slotItr.getSlotId());
        for (int idx(0); idx < numChans; ++idx) {
            // build A channel name (ex. Slot6_TX_1_P)
            std::stringstream pinNameA;
            pinNameA << "Slot" << slot << "_"
                << (unusedViInstType == Psm5DiagUtil::Hsi2x ? hsi2xPinListA[idx] : mp1PinListA[idx]);
            // build B channel name (ex. Slot6_TX_6_P)
            std::stringstream pinNameB;
            pinNameB << "Slot" << slot << "_"
                << (unusedViInstType == Psm5DiagUtil::Hsi2x ? hsi2xPinListB[idx] : mp1PinListB[idx]);
            utl_PinSRec pinRecA, pinRecB;
            if (findPinPair(slotRsrc, pinNameA.str(), pinNameB.str(), pinRecA, pinRecB)) {
                // if a pair of both A and B channels, add A pin to pin group A,
                // add B pin to pin group B, and add both to the overall pin group. 
                validViPinsA += UTL_GetPinMLFromPgid(pinRecA.GetPgid());
                validViPins  += UTL_GetPinMLFromPgid(pinRecA.GetPgid());
                validViPinsB += UTL_GetPinMLFromPgid(pinRecB.GetPgid());
                validViPins  += UTL_GetPinMLFromPgid(pinRecB.GetPgid());
            }
        }
    }
}

bool Psm5DiagUtil::findPinPair(
    Core::Resource const &slotRsrc,
    std::string const &pinNameA,
    std::string const &pinNameB,
    utl_PinSRec &pinRecA,
    utl_PinSRec &pinRecB)
{
    bool found(false);
    bool foundA(false);
    bool foundB(false);
    for (Core::RsrcItemIter rItr(slotRsrc); !rItr.atEnd(); ++rItr) {
        utl_PinSRec const & pinRec(utl_PinSRec::Lookup(rItr.getResourceItem()));
        std::string const pinName(UTL_GetPinName(pinRec));
        // only A channel or B channel can be found at a time
        if (pinName == pinNameA) { // A channel is found
            pinRecA = pinRec;
            foundA = true;
        } else if (pinName == pinNameB) { // B channel is found
            pinRecB = pinRec;
            foundB = true;
        }
        if (foundA && foundB) { // both A and B channels are found, done with seaching
            found = true;
            break;
        }
    }
    return found;
}

bool Psm5DiagUtil::findSlot(LTXC::Core::Resource const & rsrc, int slot)
{
    bool found(false);
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        if (slotItr.getSlotId() == slot) {
            found = true;
            break;
        }
    }
    return found;
}

void Psm5DiagUtil::GetValidSDUPinML(
        const utl_IPinML & psm5iPins,
        const PinML & allSDUPins,
        const std::set<int> & validSlots,
        PinML & validSDUPins,
        bool skipPsm5Check)
{

    bool isPSM5Cage[2] = {false, false};

    utl_IPinML sduIPins = UTL_GetInternalPinML(allSDUPins);

    if (!skipPsm5Check) {
        const Core::Resource psm5Rsrc(psm5iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int cage = slot/FIRST_THCTL_SLOT;
            isPSM5Cage[cage] = true;
        }
    } else {
        isPSM5Cage[0] = isPSM5Cage[1] = true; // set to true to bypass the PSM5 check
    }

    //Get valid slot pins from the selected PSM5 cages.
    const Core::Resource rsrcUsableSDUPins(sduIPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(rsrcUsableSDUPins); !slotItr.atEnd(); ++slotItr) {
        int const slot(slotItr.getSlotId());
        int const cage = slot/FIRST_THCTL_SLOT;

        // If the skipPsm5Check flag is set to true, skip the checking for PSM5 on a cage.
        // If the validSlots set is empty, skip the checking for the valid slot.
        if (!isPSM5Cage[cage] || (!validSlots.empty() && !validSlots.count(slot)))
            continue;

        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
            utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
            int pgid = pinRec.GetPgid();
            validSDUPins += UTL_GetPinMLFromPgid(pgid);
        }
    }
}

void Psm5DiagUtil::getSlotSet(std::string slotList, std::set<int> & slotSet)
{
    slotSet.clear(); // clear the previous slots in the set before parsing for new slots
    std::size_t start(0); // start a the begin of the slotList string
    std::string const del(","); // a delimiter
    std::size_t end(slotList.find(del)); // find the first slot in the slotList string
    while (end != std::string::npos) {
        // parse the slot number that end with a comma (ex. "2,")
        std::string const slotStr(slotList.substr(start, end - start));
        if (isdigit(slotStr.c_str()[0])) {
            int const slot(std::stoi(slotStr));
            slotSet.insert(slot);
        }
        // find the next slot after a comma
        start = end + del.size();
        end = slotList.find(del, start);
    }
    // parse the last slot number that end without a comma (ex. "12")
    std::string const slotStr(slotList.substr(start, end - start));
    if (isdigit(slotStr.c_str()[0])) {
        int const slot(std::stoi(slotStr));
        slotSet.insert(slot);
    }
}

void Psm5DiagUtil::getSlotVector(std::string slotList, std::vector<int> & slotVector)
{
    slotVector.clear(); // clear the previous slots in the vector before parsing for new slots
    std::size_t start(0); // start a the begin of the slotList string
    std::string const del(","); // a delimiter
    std::size_t end(slotList.find(del)); // find the first slot in the slotList string
    while (end != std::string::npos) {
        // parse the slot number that end with a comma (ex. "2,")
        std::string const slotStr(slotList.substr(start, end - start));
        if (isdigit(slotStr.c_str()[0])) {
            int const slot(std::stoi(slotStr));
            slotVector.push_back(slot);
        }
        // find the next slot after a comma
        start = end + del.size();
        end = slotList.find(del, start);
    }
    // parse the last slot number that end without a comma (ex. "12")
    std::string const slotStr(slotList.substr(start, end - start));
    if (isdigit(slotStr.c_str()[0])) {
        int const slot(std::stoi(slotStr));
        slotVector.push_back(slot);
    }
}

bool Psm5DiagUtil::getSduCbitPin(const utl_IPinML& iPinsSduCbit, int chan, PinML &pinUsableCbit)
{
    std::vector<int> usableCbitList;
    usableCbitList.push_back(chan);

    PinGroupFilter filtGrpUsableCbit(iPinsSduCbit, usableCbitList);
    utl_IPinML iPinUsableCbit(filtGrpUsableCbit.PinMLGroup());
    pinUsableCbit = UTL_GetPinMLFromPgid(iPinUsableCbit.GetPgid());
    return (pinUsableCbit.GetNumPins() > 0);
}

bool Psm5DiagUtil::getForceMeasPins(
    const utl_IPinML& iPins,
    int slot,
    int forceChan,
    int measChan,
    PinML &forcePin,
    PinML &measPin,
    PinML &bothPins)
{
    bool found(false);
    bool foundForce(false);
    bool foundMeas(false);
    Core::Resource allRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(allRsrc); !slotItr.atEnd() && !found; ++slotItr) {
        int const thisSlot(slotItr.getSlotId());
        if (thisSlot != slot)
            continue;
        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
            Core::Resource const &rsrc(*rItr);
            int const chan(rsrc.getInstrRelativeId()+1);
            if (chan == forceChan) { // found force pin
                utl_PinSRec const & pinRec(utl_PinSRec::Lookup(rItr.getResourceItem()));
                int const pgid(pinRec.GetPgid());
                forcePin += UTL_GetPinMLFromPgid(pgid);
                bothPins += UTL_GetPinMLFromPgid(pgid);
                foundForce = true;
            } else if (chan == measChan) { // found meas pin
                utl_PinSRec const & pinRec(utl_PinSRec::Lookup(rItr.getResourceItem()));
                int const pgid(pinRec.GetPgid());
                measPin += UTL_GetPinMLFromPgid(pgid);
                bothPins += UTL_GetPinMLFromPgid(pgid);
                foundMeas = true;
            }
            if (foundForce && foundMeas) { // found both force & meas pins
                found = true;
                break;
            }
        }
    }
    return found;
}

bool Psm5DiagUtil::getSlotSetByCage(
    const utl_IPinML& psm5IPins,
    const std::set<int> & slotSet,
    int cage,
    std::set<int> & slotSetByCage)
{
    bool found(false);
    bool isPSM5Cage[2] = {false, false};

    const Core::Resource psm5Rsrc(psm5IPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(psm5Rsrc); !slotItr.atEnd(); ++slotItr) {
        int const slot(slotItr.getSlotId());
        int const thisCage(slot/FIRST_THCTL_SLOT);
        isPSM5Cage[thisCage] = true;
    }

    for (std::set<int>::const_iterator slotItr(slotSet.cbegin()); slotItr != slotSet.cend(); ++slotItr) {
        int const slot(*slotItr);
        int const thisCage(slot/FIRST_THCTL_SLOT);
        if (thisCage == cage && isPSM5Cage[cage]) {
            slotSetByCage.insert(slot);
            found = true;
        }
    }
    return found;
}

bool Psm5DiagUtil::getSlotSetByCage(
    const utl_IPinML& iPins,
    int cage,
    std::set<int> & slotSetByCage)
{
    bool found(false);

    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int const slot(slotItr.getSlotId());
        int const thisCage(slot/FIRST_THCTL_SLOT);
        if (thisCage == cage) {
            slotSetByCage.insert(slot);
            found = true;
        }
    }
    return found;
}

bool Psm5DiagUtil::getSlotSetByCage(
    const std::set<int> & slotSet,
    int cage,
    std::set<int> & slotSetByCage)
{
    bool found(false);

    for (std::set<int>::const_iterator slotItr(slotSet.cbegin()); slotItr != slotSet.cend(); ++slotItr) {
        int const slot(*slotItr);
        int const thisCage(slot/FIRST_THCTL_SLOT);
        if (thisCage == cage) {
            slotSetByCage.insert(slot);
            found = true;
        }
    }
    return found;
}

bool Psm5DiagUtil::getGx1FixtureCalVal(const utl_IPinML& iPins, StringS filename, std::map <std::string,double> &diLengths)
{
    bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    if (isSim)
    {
        for (utl_IPinMLIter pIter = iPins.Begin(); !pIter.End(); ++ pIter)
        {
            UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
            const char *res_name = RM -> GetResourceName((*pIter).GetResource());
            diLengths[res_name] = 0.0;
        }
    }
    else
    {
        BoolS LoadFromFile(true);
        StringS CalibrationFile("PSM5GX1FixtureCalTdrMeas");

        // Load calfactors from PSM5 GX1 Fixture Measure Task
        char *calFiles = getenv("CALFILES");
        Core::CalData SavedLengths;
        StringS FilePath = UTLCalibration::GetCalFilePath();
        FilePath += CalibrationFile;
        FilePath += ".xml";

        std::stringstream FilePathSS;
        FilePathSS << FilePath;
        std::ifstream freqFile(FilePathSS.str());
        // Opening may fail, always check.
        if (!freqFile) { 
            std::cout << "*** Error *** Could not find/open Fixture Measure Calibration file " << CalibrationFile << ".xml." << std::endl;
            std::cout << "Please verify " << CalibrationFile << ".xml exists or run GX1 Fixture Measure task (DDIF No Loadboard)." << std::endl;
            return false;
        }

        SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));

        SavedLengths.load(); // load in factors
        const Core::CalData::Element &root(SavedLengths.root());
        const Core::CalData::Element &lengths(root["DIBLengths"]);
        utl_IPinMLIter pIter;
        FloatM1D Offs(pins.GetNumPins(), -100.0);
        UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
        string Buff;
        utl_IRWFloatM1DIter FD(Offs, pIter);
        for (pIter = iPins.Begin(); !pIter.End(); ++ pIter)
        {
            const char *res_name = RM -> GetResourceName((*pIter).GetResource());
            if (res_name != NULL) {
                if ((res_name[0] >= '0') && (res_name[0] <= '9')) {
                    Buff = "DP";
                    Buff += res_name;
                    res_name = Buff.c_str();
                }
                // Read from fixture measure/calibrate file and save into map
                if (lengths.find(res_name) != NULL) {
                    *FD = lengths[res_name].getD();
                    // Load from file; will re-write map values if they exist already
                    diLengths[res_name] = *FD;
                }
            }
        }
    }
    return true;
}
