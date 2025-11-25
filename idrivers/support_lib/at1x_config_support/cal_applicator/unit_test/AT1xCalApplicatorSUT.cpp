/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "unit_test_plus_plus/Test.h"
#include "unit_test_plus_plus/TestList.h"
#include "unit_test_plus_plus/TestSuite.h"
#include "unit_test_plus_plus/TestMacros.h"
#include "unit_test_plus_plus/CheckMacros.h"
#include "unit_test/UTL_UnitTestSutMacros.h"
#include "support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h" // 1st include to assure can compile standalone.

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using namespace LTXC::PHX_AT1x;

TEST(DCVUpdate) {
  Core::HWContext hwc;
  Core::Resource rsrc("AT1x");
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  AT1xCalApplicatorMrg *calApplicatorMrg(AT1xCalApplicatorMrg::getInstance());
  CHECK(calApplicatorMrg != 0);
  std::cout << "dump all:" << std::endl;
  calApplicatorMrg->dump(3);

  Core::Resource rsrc1("Slot3.AT_1");
  Core::Resource rsrc2("Slot3.AT_2");
  const ResourceItem & rsrcItem1(rsrc1.getFirstResourceItem());
  const ResourceItem & rsrcItem2(rsrc2.getFirstResourceItem());
  calApplicatorMrg->setFixtureCalValue(rsrcItem1, 1e-9);
  calApplicatorMrg->setFixtureCalValue(rsrcItem2, 2e-9);
  calApplicatorMrg->update(hwc);
  std::cout << "dump on hwc:" << std::endl;
  calApplicatorMrg->dump(hwc, 3);
  std::cout << "dump on slot 3:" << std::endl;
  calApplicatorMrg->dump(3, 3);
  std::cout << "dump on slot 3 and chan 1:" << std::endl;
  calApplicatorMrg->dump(3, 1, 3);
  std::cout << "dump on slot 3 and chan 17:" << std::endl;
  calApplicatorMrg->dump(3, 17, 3);
  std::cout << "dump on slot 3 and chan 40:" << std::endl;
  calApplicatorMrg->dump(3, 40, 3);
  std::cout << "dump on slot 3 and chan 64:" << std::endl;
  calApplicatorMrg->dump(3, 64, 3);
}

SIMPLE_RUN_ALL();
//-----------------------------------------------------------------------------
