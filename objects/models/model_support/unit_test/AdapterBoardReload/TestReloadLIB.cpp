//-----------------------------------------------------------------------------
// TestReloadLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests the Core::ResourceItem to utl_PinSRec mechanism across adapterboard reloads.
//  Multiple adapterboards are defined with varios pin mappings.
//   Name / channel mapping between the TesterBus Core::ResourceItem and Unison utl_PinSRec are checked.
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <Device.hxx>
#include <TestProg.hxx>

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "testerbus/resource/RsrcItemIter.h"
#include <iomanip>

using namespace LTXC;
//-----------------------------------------------------------------------------
namespace {
    bool validName(const char *name) {
        return (name != 0) && (name[0] != 0);
    }

    bool printPinRefs(const PinML &pins, int numSites, int numTypes) {
        bool error(false);
        Loadboard* currLb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
        std::cout<<"\n***********************************************************"
                 <<"\n  Current Loadboard: "<<currLb->GetName()
                 <<std::endl;

        std::cout<<"Lookup by Rsrc:"<<std::endl;
        Core::Resource allPins("AllSystemResources");
        for (Core::RsrcItemIter rItr(allPins); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem &rItm(rItr.getResourceItem());
            const utl_PinSRec &srec(utl_PinSRec::Lookup(rItm));
            if (rItm.getName() != "unNamedRsrc") {
                bool failed(false);
                if (!validName(srec.GetPinName())) failed = true;
                else failed |= rItm.getName().find(srec.GetPinName()) == std::string::npos;
                if (failed) std::cout<<"****";
                std::cout<<" RsrcInfo Slot[rsrc]:"<<rItm.getSlotId()<<"["<<rItm.getInstrRelativeId()
                         <<"] "<<rItm.getName()
                         <<" == PinSRec: "<<srec.GetPinName()
                         <<" Pgid: "<<srec.GetPgid()
                         <<" Site: "<<srec.GetSite()
                         <<" Slot: "<<srec.GetBoardSlot()
                         <<" Chan: "<<srec.GetBoardChannel()
                         <<std::endl;
                error |= failed;
            }
        }

        std::cout<<"Lookup by IPinML:"<<std::endl;
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        for (Core::RsrcItemIter rItr(ipins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem &rItm(rItr.getResourceItem());
            const utl_PinSRec &srec(utl_PinSRec::Lookup(rItm));
            bool failed(false);
            if (!validName(srec.GetPinName())) failed = true;
            else failed |= rItm.getName().find(srec.GetPinName()) == std::string::npos;
            if (failed) std::cout<<"****";
            std::cout<<" RsrcInfo Slot[rsrc]:"<<rItm.getSlotId()<<"["<<rItm.getInstrRelativeId()
                     <<"] "<<rItm.getName()
                     <<" == PinSRec: "<<srec.GetPinName()
                     <<" Pgid: "<<srec.GetPgid()
                     <<" Site: "<<srec.GetSite()
                     <<" Slot: "<<srec.GetBoardSlot()
                     <<" Chan: "<<srec.GetBoardChannel()
                     <<std::endl;
            error |= failed;
        }
        return !error;
    }
}

TEST(PinMapping)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing AdapterBoard pinMapping         " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());
    CHECK(printPinRefs(pins,0,0));

    Loadboard* lb(0);
    lb = (Loadboard *)TR_FindSymbol("my_lb_1Site_MP1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(printPinRefs(pins, 1,1));
    }

    lb = (Loadboard *)TR_FindSymbol("my_lb_1Site_GX1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(printPinRefs(pins,1,1));
    }

    lb = (Loadboard *)TR_FindSymbol("my_lb_2Site_MP1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(printPinRefs(pins,2,1));
    }

    lb = (Loadboard *)TR_FindSymbol("my_lb_2Site_GX1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(printPinRefs(pins,2,1));
    }

    lb = (Loadboard *)TR_FindSymbol("my_lb_Mix2Site", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(printPinRefs(pins,2,2));
    }

    // Set back to default loadboard.
    lb = (Loadboard *)TR_FindSymbol("my_lb_Null", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(printPinRefs(pins,0,0));
    }
}
