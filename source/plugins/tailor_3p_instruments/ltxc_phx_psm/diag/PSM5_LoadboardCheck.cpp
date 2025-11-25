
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
// Module: PSM5_LoadboardCheck.cpp
//
// Purpose: Check for Loadboard presence.
//
// History:
//          08/09/2021   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "PSM5_LoadboardCheck.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"                                         // For utl_IPinML, FloatS1D
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h" // Loadboard Instrument type.
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"              //for MainStreet access.
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"                // for utl_IPinML, etc.
#include "genericDlog.h"
#include "PSM_TestID_Registry.h"
#include "DcvApiDiagSupport.h"
#include "PSM5_DiagUtil.h"

using namespace LTXC;
//using namespace DCV;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::DCVAPI;

namespace {
    Core::Instrument *curLB = NULL;

}

// PromptUserToInstallLB - Prompts user to install loadboard and gets user response
// returns true if user intalls LB and presses "Done", otherwise returns false for "Cancel". 
//---------------------------------------------------------------------------------------------------------
void PSM5_LoadboardCheck::PromptUserToInstallLB(const bool checkDocked)
{

    if (checkDocked)
        ERR.ReportError(ERR_GENERIC_OK_DIALOG, "Please install checkerboard loadboard", UTL_VOID, NO_SITES, UTL_VOID);
    else
        ERR.ReportError(ERR_GENERIC_OK_DIALOG, "Please remove checkerboard loadboard", UTL_VOID, NO_SITES, UTL_VOID);

}


LTXC::DCVAPI::DiagStatus PSM5_LoadboardCheck::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int test_id = 0;
    bool expectPSM5 = false;
    bool skipLoadboardCheck = false;
    bool checkDocked = false;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    DiagSupportLib::GetTaskParameter("ExpectPSM5", expectPSM5, true);
    DCVAPI::DiagSupportAPI::GetCharParameter("SkipLoadboardCheck", skipLoadboardCheck);
    DCVAPI::DiagSupportAPI::GetCharParameter("CheckDocked", checkDocked);

    bool isSim = TesterBusIf::isSimMode();

    Core::Resource handlerRsrc("LoadBoardHandler");

    if (expectPSM5) {
        if ((!skipLoadboardCheck) && (!isSim))
        {
            if (handlerRsrc.empty())
            {
                std::cout << "No LoadBoardHandler found" << std::endl;
                return DCVAPI::DIAGSTATUS_FAIL;
            }

            PromptUserToInstallLB(checkDocked);
        }

        for (LTXC::Core::SlotRsrcIter slotItr(handlerRsrc); !slotItr.atEnd(); ++slotItr)
        {
            DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
        }
    }

    if (!expectPSM5 && !skipLoadboardCheck) {

        bool isPSM5Cage[2] = {false, false};
        //Get valid cages from the selected slots.
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int cage = slot/FIRST_THCTL_SLOT;
            isPSM5Cage[cage] = true;
        }

        const std::string expectLBname("PHX_DDIF_NATIVE_VALIDATION_LB");

        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        for (LTXC::Core::SlotRsrcIter slotItr(handlerRsrc); !slotItr.atEnd(); ++slotItr)
        {
            bool status(true);
            std::stringstream failDlogMsg;
            int cage(-1);
            CommonSys::LoadBoard *lb(dynamic_cast<CommonSys::LoadBoard*> (&slotItr.getInstrument()));
            CommonSys::LoadBoard::HwInterface &lbrdIf (lb->getHwInterface());

            translator.systemSlot2physicalCageSlot(lbrdIf.getProvider().getSlotId(), cage);
            if (!isPSM5Cage[cage]) //if not slot selected for this cage then skip check
                continue;

            // Redetect, in case the loadboard(s) were changed recently
            Core::Instrument *inst(&lbrdIf.getHandler());
            CommonSys::LoadBoardHandler *handler(dynamic_cast<CommonSys::LoadBoardHandler*>(inst));
            Core::HWContext::ResourcePusher HandlerPusher(hwc, handlerRsrc);
            handler->initialize(hwc);

            Core::HWContext::ResourcePusher LoadboardPusher(hwc, *slotItr);
            if (lbrdIf.isLbrdPresent(hwc)) {
                if (!checkDocked) {
                    failDlogMsg << "Loadboard detected on cage " << cage << std::endl;
                    DCV::GenericDlog::DLogFailMessage((*slotItr).getSlotId(), 0, 0, failDlogMsg.str().c_str(),"");
                    PromptUserToInstallLB(checkDocked);
                    continue;
                }
            } else {
                if (!checkDocked || isSim) {
                    DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
                    continue;
                } else {
                    failDlogMsg << "No loadboard detected on cage " << cage << std::endl;
                    DCV::GenericDlog::DLogFailMessage((*slotItr).getSlotId(), 0, 0, failDlogMsg.str().c_str(),"");
                    PromptUserToInstallLB(checkDocked);
                    continue;
                }
            }
            CommonSys::LoadBoard *lbrd(dynamic_cast<CommonSys::LoadBoard*> (&slotItr.getInstrument()));

            std::stringstream lbID;
            lbID << lbrd->getId();
            status &= lbID.str().find(expectLBname) != std::string::npos;

            failDlogMsg << "Found the wrong loadboard on cage " << cage
                << " Detected: " <<  lbID.str()
                << " Expected: " << expectLBname;

            if (status) {
                DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
            } else {
                DCV::GenericDlog::DLogFailMessage((*slotItr).getSlotId(), 0, 0, failDlogMsg.str().c_str(),"");
                PromptUserToInstallLB(checkDocked);
            }
        }
    }

    return DCVAPI::DIAGSTATUS_PASS;
}


