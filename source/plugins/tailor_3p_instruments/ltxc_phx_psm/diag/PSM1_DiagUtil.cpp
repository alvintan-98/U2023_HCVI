/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     PSM1_DiagUtil.cpp
/// \brief    Utility functions used by PSM1 checker.
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <cstdlib>
#include "Unison.h"
#include "dev/PinSupport.h"
#include "PSM1_DiagUtil.h"
#include "UnisonDriver.h"
//#include "../adrivers/include/Psm1.h"             // adrivers
//#include "../config/Psm1Common.h"

#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace Core;
using namespace std;


// Find the PSM1 for each crate.  The key of the map is crate number (e.g. 0
// or 1), and the second is the testerBus slot number where the PSM1 is
// located in that crate.
std::map<int, int> & Psm1DiagUtil::psm1CageMap()
{
    static std::map<int,int> * instance = new std::map<int,int>();
    static bool initialized = false;
    if (!initialized) {
        Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
        Core::Resource psm1Rsrc("PSM1");
        if (psm1Rsrc.empty()) {// if no PSM1 try to find PSM7 or PSM8
            Core::Resource psm7Rsrc("PSM7");
            if (psm7Rsrc.empty()) {// if no PSM7 try to find PSM8
                Core::Resource psm8Rsrc("PSM8");
                for (Core::SlotRsrcIter sItr(psm8Rsrc); !sItr.atEnd(); ++sItr) {
                    int psm8Slot = sItr.getSlotId();
                    int cage = -1;
                    xlator.systemSlot2physicalCageSlot(psm8Slot, cage);
                    // Initialize the PSM cage map.  The key of the map is crate, and the
                    // second is the testerBus slot number.
                    (*instance)[cage] = psm8Slot;
                }  // for sItr
            }
            else { // PSM7
                for (Core::SlotRsrcIter sItr(psm7Rsrc); !sItr.atEnd(); ++sItr) {
                    int psm7Slot = sItr.getSlotId();
                    int cage = -1;
                    xlator.systemSlot2physicalCageSlot(psm7Slot, cage);
                    // Initialize the PSM cage map.  The key of the map is crate, and the
                    // second is the testerBus slot number.
                    (*instance)[cage] = psm7Slot;
                }  // for sItr
            }
        }
        else { // PSM1
            for (Core::SlotRsrcIter sItr(psm1Rsrc); !sItr.atEnd(); ++sItr) {
                int psm1Slot = sItr.getSlotId();
                int cage = -1;
                xlator.systemSlot2physicalCageSlot(psm1Slot, cage);
                // Initialize the PSM1 cage map.  The key of the map is crate, and the
                // second is the testerBus slot number.
                (*instance)[cage] = psm1Slot;
            }  // for sItr
        }

        initialized = true;
    }
    return *instance;
}

Psm1DiagUtil::Psm1DiagUtil()
{
}

// Function description comments are in the header file.
Core::Instrument *Psm1DiagUtil::getInstrumentForSlot(int slot)
{
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if (!instr) {
        std::ostringstream detail;
        detail << slot << ".";
        COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find PSM1 Instrument object for slot ", detail.str());
    }
    return instr;
}
int Psm1DiagUtil::GetPsm1Slot(int slot)
{
    Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
    int cage = -1;
    xlator.systemSlot2physicalCageSlot(slot, cage);
    // Switch controls for each IMA must be handled using the proper PSM1
    // board (one PSM1 per IMA).
    return psm1CageMap()[cage];
}

void Psm1DiagUtil::GetPinMLFromIPinMLForPsm1Pin(
    const utl_IPinML & iPins,
    const Core::Resource & psm1SelectedRsrc,
    PinML & pins)
{
    Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        int slot = slotItr.getSlotId();
        int cage = -1;
        xlator.systemSlot2physicalCageSlot(slot, cage);
        // Switch controls for each IMA must be handled using the proper PSM1
        // board (one PSM1 per IMA).
        int psm1Slot = psm1CageMap()[cage];
        std::ostringstream buff;
        buff << "Slot" << psm1Slot;
        Core::Resource psm1SlotRsrc(buff.str());
#if 0
        std::cout << "psm1Slot: " << psm1Slot << std::endl;
        std::cout << "psm1SelectedRsrc: " << psm1SelectedRsrc << std::endl;
        std::cout << "psm1SlotRsrc: " << psm1SlotRsrc << std::endl;
#endif

        if (! psm1SelectedRsrc.hasIntersect(psm1SlotRsrc)) {
            // GX1/DPIN96/HDVI pins can be in both cages / crates
            // If this PSM1 slot was not selected by the SMC+ user, skip it.
            continue;
        }
        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
	    utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
	    int pgid = pinRec.GetPgid();
	    pins += UTL_GetPinMLFromPgid(pgid);
        }
    }
}

//*************************************************************************
// Check Finger board
//*************************************************************************
bool Psm1DiagUtil::CheckFingerBoard(
    const utl_IPinML& iPins,
    std::string const & fbName,
    std::string const & altFbName,
    std::string const & partNum)
{
    bool status = true;

    if (TesterBusIf::isSimMode()) {
      return status;
    }

    // Get Slot of the board being tested
    std::vector<int> vSlot;
    //DCVAPI::DiagSupportAPI::GetTargetLocation(vSlot);
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        vSlot.push_back(slot);
    }
    if (vSlot.size() < 1) {
        DCVAPI::DLOG::DLogFailMessage(0,0,0,"No slot found","");
        return false;
    }

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(
        LTXC::Core::TesterBusIf().getUserSystemTranslator());
    // Loop on all slots of the board being tested
    for (int i=0; i<vSlot.size(); ++i) {
        int iSlot = vSlot[i];
        int module;
        translator.systemSlot2physicalCageSlot(iSlot, module);

        std::vector<std::string> fbNameList = { fbName, altFbName };
        if (DCVAPI::DiagSupportAPI::rightFingerBoard(DCVAPI::DiagSupportAPI::getMainStreet(module), iSlot, fbNameList) == false) 
        {
            std::ostringstream buff;
            buff << " " << fbName.c_str() << " or " << altFbName.c_str() << " PN " << partNum << ".";
            DCVAPI::DLOG::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
            "match what the test expects", buff.str().c_str());
            status = false;
        }
    }
    return status;
}

