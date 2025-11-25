// *************************************************************************
//  (c) Copyright 2017 Xcerra Corporation, unpublished work.
//  This computer program includes Confidential, Proprietary Information
//  and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
//  reproduction is prohibited unless authorized in writing by an officer
//  of Ltx-Credence.  All Rights Reserved.
//
//  Module:  DutPowerCap.cpp
//
//  Purpose: Implementation of a CAP interface to querry an X-series tester
//           regarding the state of DUT power.
//
// *************************************************************************

#include "cap/worker/driver/CapDriverCapability.h"
#include "testerbus/manager/TesterBusIf.h"
#include "DutPowerCap.h"
#include <sstream>

#include "Sba/Sba.h"
#include "InitTester.h"  // for GetIDriverPointer
#include "UTLDriverManager.h" // for ProcessEvent

using namespace LTXC;
using namespace Cosmos;
using namespace DCV;
using namespace DUTPWR;
using namespace std;

//#define DEBUG_STANDALONE

namespace {

    Cosmos::CapImpl::CallbackToken tDutPowerState  ("DutPowerState",   "Return state of DUT power.");

    DutPowerCapFactory _DutPowerCapFactory;
}

DutPowerCapFactory::DutPowerCapFactory():
    CapFactory("DCV.DUTPWR")
{
    // Factories main responsibilty is to register the tokens at instantiation time.
    add(new Cosmos::CapDriverBCallback<DutPowerCapDriver,DutPowerCapFactory> (tDutPowerState, this, NULL, &DutPowerCapDriver::getDutPowerState));
}

DutPowerCapFactory::~DutPowerCapFactory() 
{
}

void DutPowerCapFactory::setVerbose(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	_verbose = val;

     std::cout<<"VerboseMode "<<(_verbose?"enabled":"disabled")<<std::endl;	
}

DutPowerCapDriver* DutPowerCapFactory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
    if (getVerbose())
	std::cout<<"DutPowerCapFactory::driverTokenHandler()"<<std::endl;

    DutPowerCapDriver *dvr = static_cast<DutPowerCapDriver*>(cxt.getDriver(this));
    if (!dvr)
    {
	dvr = new DutPowerCapDriver(*this);
	cxt.setDriver(this, dvr);
    }

    return dvr;
}

void DutPowerCapFactory::doInit (Cosmos::CapContext&) 
{
    if (getVerbose())
	std::cout << "DutPowerCapCapFactory::doInit()" << std::endl;
}

void DutPowerCapFactory::doReset(Cosmos::CapContext&) 
{
    if (getVerbose())
	std::cout << "DutPowerCapCapFactory::doReset()" << std::endl;
};

//////////////////////////////////////////////////////////////////////
DutPowerCapDriver::DutPowerCapDriver(DutPowerCapFactory &parent):  //, PersistentDb& pdb):
	CapDriver(parent)
{
}

DutPowerCapDriver::~DutPowerCapDriver()
{
}

void DutPowerCapDriver::getDutPowerState(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt) 
{
    if (getMyFactory().getVerbose())
        std::cout << "DutPowerCapDriver::getDutPowerState" << std::endl;

    bVal = false;
    if (Core::TesterBusIf().getSystemConfiguratorName().find("Xseries") != std::string::npos)
    {
        if (getMyFactory().getVerbose())
            std::cout << "DutPowerCapDriver::getDutPowerState Found tester " << Core::TesterBusIf().getSystemConfiguratorName() << std::endl;

        //  if (EVt_CONNECTED_TO_TESTER)
        {
            StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SSBA);
            if (sba)
            {
                bVal = !(sba->IsDutSiteOff());
                if (getMyFactory().getVerbose())
                    std::cout << "DutPowerCapDriver::getDutPowerState = " << (int)bVal << std::endl;
            }
        }
        if(bVal) {
            int dut_sts = DetectDutPowerCycle();
            //   0 = Dut Site or Testhead power is currently off.
            //   1 = No Interruption in power
            //  -1 = Power was off, but is on again.
            //  -2 = Bus fault ... (restart tester required)
            if (dut_sts == -1)
            {
                if (getMyFactory().getVerbose())
                    std::cout << "DutPowerCapDriver::getDutPowerState DutPower has been cycled" << std::endl;
                UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
                dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_POWER_CYCLED);
            }
        }
    }
    else
        bVal = true;
}

