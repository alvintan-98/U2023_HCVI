////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2017
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:     Anthony Thongkham
// Module:     AT1xCalApplicatorLIB.cpp
//
// Description:
//      Unit test for testing AT1x Cal Applicator API.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>
#include "dev/UnisonDriver.h"
#include "support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h" // 1st include to assure can compile standalone.

using namespace LTXC;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
//----------------------------------------------------------------------------
class TestMsg 
{
public:
  TestMsg(std::string msg) : _msg(msg) {
    std::cout << "-----------------------------" << std::endl;
    std::cout << "Entering TEST(" << _msg << ")" << std::endl;
  }

  ~TestMsg() {
    std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
  }
private:
  const std::string  _msg;
};

//----------------------------------------------------------------------------
UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

};

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  TestMsg tm("ExtendedValidation");
  PinML pins("AllPins");
  StringS pinName = pins[0].GetName();
  char const IUname[] = "";
  char const drivername[] = "digital";
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes((const char *)pinName, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);

}

//----------------------------------------------------------------------------
TEST(TestGetDutValues)
{
  TestMsg tm("TestGetDutValues");
  PinML pins("AllPins");

  utl_IPinML iPins(UTL_GetInternalPinML(pins));
  iPins.DisableInvalidPins();
  AT1xCalApplicatorMrg *calApplicatorMrg(AT1xCalApplicatorMrg::getInstance());
  calApplicatorMrg->dump(3);
  
  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
    utl_PinSRec const & pinRec(*pinItr);
    int const slot(pinRec.GetBoardSlot());
    int const chan(pinRec.GetBoardChannel() + 1);
    std::cout << "chan=" << chan << std::endl;
    calApplicatorMrg->dump(slot, chan, 3);
    if (chan == 1 || chan == 2) {
      CHECK_CLOSE(-5.5e-9, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
      CHECK_CLOSE((-5.5e-9 - 5.5e-9)/2.0, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
      if (chan == 1) {
        CHECK_CLOSE(-2.9e-9, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
        CHECK_CLOSE(1.3e-9, calApplicatorMrg->getT_DUT2digP(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(1.3e-9, calApplicatorMrg->getT_tmu2DUT(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(3.7e-9, calApplicatorMrg->getT_tmu2TreP(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(0.926, calApplicatorMrg->getDCPathResistance(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(1.563, calApplicatorMrg->getDigitalPathResistance(pinRec.GetTesterBusResourceItem()), 1e-15);
      } else {
        CHECK_CLOSE(-3.3e-9, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
        CHECK_CLOSE(1.1e-9, calApplicatorMrg->getT_DUT2digP(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(1.1e-9, calApplicatorMrg->getT_tmu2DUT(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(3.9e-9, calApplicatorMrg->getT_tmu2TreP(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(0.824, calApplicatorMrg->getDCPathResistance(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(1.538, calApplicatorMrg->getDigitalPathResistance(pinRec.GetTesterBusResourceItem()), 1e-15);
      }
      CHECK_CLOSE((-2.9e-9 - 3.3e-9)/2.0, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
      
    } else {
      CHECK_CLOSE(-5.5e-9, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
      CHECK_CLOSE((-5.5e-9 - 5.5e-9)/2.0, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
      CHECK_CLOSE(-3.3e-9, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
      CHECK_CLOSE((-3.3e-9 - 3.3e-9)/2.0, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
      CHECK_CLOSE(1.1e-9, calApplicatorMrg->getT_DUT2digP(pinRec.GetTesterBusResourceItem()), 1e-15);
      CHECK_CLOSE(1.1e-9, calApplicatorMrg->getT_tmu2DUT(pinRec.GetTesterBusResourceItem()), 1e-15);
      CHECK_CLOSE(3.9e-9, calApplicatorMrg->getT_tmu2TreP(pinRec.GetTesterBusResourceItem()), 1e-15);
    }
  }

  // update from fixture cal
  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
    utl_PinSRec const & pinRec(*pinItr);
    int const chan(pinRec.GetBoardChannel() + 1);
    if (chan == 1)
      calApplicatorMrg->setFixtureCalValue(pinRec.GetTesterBusResourceItem(), 1.3e-9);
    else
      calApplicatorMrg->setFixtureCalValue(pinRec.GetTesterBusResourceItem(), 1e-9);
  }
  calApplicatorMrg->dump(3);

  Core::HWContext hwc;
  Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
  calApplicatorMrg->update(hwc);

  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
    utl_PinSRec const & pinRec(*pinItr);
    int const slot(pinRec.GetBoardSlot());
    int const chan(pinRec.GetBoardChannel() + 1);
    calApplicatorMrg->dump(slot, chan, 3);
    if (chan == 1 || chan == 2) {
      if (chan == 1) {
        CHECK_CLOSE(-6.8e-9, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
        CHECK_CLOSE(-1.6e-9, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
        CHECK_CLOSE(2.6e-9, calApplicatorMrg->getT_DUT2digP(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(2.6e-9, calApplicatorMrg->getT_tmu2DUT(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(3.7e-9, calApplicatorMrg->getT_tmu2TreP(pinRec.GetTesterBusResourceItem()), 1e-15);
      } else {
        CHECK_CLOSE(-6.5e-9, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
        CHECK_CLOSE(-2.3e-9, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
        CHECK_CLOSE(2.1e-9, calApplicatorMrg->getT_DUT2digP(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(2.1e-9, calApplicatorMrg->getT_tmu2DUT(pinRec.GetTesterBusResourceItem()), 1e-15);
        CHECK_CLOSE(3.9e-9, calApplicatorMrg->getT_tmu2TreP(pinRec.GetTesterBusResourceItem()), 1e-15);
      } 
      CHECK_CLOSE((-6.8e-9 - 6.5e-9)/2.0, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
      CHECK_CLOSE((-1.6e-9 - 2.3e-9)/2.0, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
    } else {
      CHECK_CLOSE(-6.5e-9, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
      CHECK_CLOSE((-6.5e-9 - 6.5e-9)/2.0, calApplicatorMrg->getT_DUTdrv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
      CHECK_CLOSE(-2.3e-9, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), false), 1e-15);
      CHECK_CLOSE((-2.3e-9 - 2.3e-9)/2.0, calApplicatorMrg->getT_DUTrcv(pinRec.GetTesterBusResourceItem(), true), 1e-15);
      CHECK_CLOSE(2.1e-9, calApplicatorMrg->getT_DUT2digP(pinRec.GetTesterBusResourceItem()), 1e-15);
      CHECK_CLOSE(2.1e-9, calApplicatorMrg->getT_tmu2DUT(pinRec.GetTesterBusResourceItem()), 1e-15);
      CHECK_CLOSE(3.9e-9, calApplicatorMrg->getT_tmu2TreP(pinRec.GetTesterBusResourceItem()), 1e-15);
    }
  }
}
