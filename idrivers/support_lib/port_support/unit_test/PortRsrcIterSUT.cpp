/***************************************************************************
 *  Description: Unit test for the PortRsrcIter class
 *  Created: dlam, 01/22/14
 *
 ***************************************************************************/

#include <iostream>
#include <string>
#include "unit_test/LtxSutMacros.h"
#include "support_lib/port_support/PortRsrcIter.h"

TEST(PortRsrcIterTest)
{
  std::string const expRsrcNames[] = {
    "Slot3.MP1_PORT_0",
    "Slot3.MP1_PORT_1",
    "Slot3.MP1_PORT_2",
    "Slot3.MP1_PORT_3",
    "Slot3.MP1_PORT_4",
    "Slot3.MP1_PORT_5",
    "Slot3.MP1_PORT_6",
    "Slot33.MP1_PORT_0",
    "Slot33.MP1_PORT_1",
    "Slot33.MP1_PORT_2",
    "Slot33.MP1_PORT_3",
    "Slot33.MP1_PORT_4",
    "Slot33.MP1_PORT_5",
    "Slot33.MP1_PORT_6",
    "Slot51.MP1_PORT_0",
    "Slot51.MP1_PORT_1",
    "Slot51.MP1_PORT_2",
    "Slot51.MP1_PORT_3",
    "Slot51.MP1_PORT_4",
    "Slot51.MP1_PORT_5",
    "Slot51.MP1_PORT_6",
  };

  LTXC::Core::Resource rsrc("AllSystemResources");
  int idx(0);
  for (LTXC::PortRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr, ++idx) {
    LTXC::Core::Resource expRsrc(expRsrcNames[idx]);
    if (expRsrc != *rItr)
      std::cout << "FAIL: at index " << idx << ": expected " << expRsrc << " but is " << (*rItr) << std::endl;
    CHECK(expRsrc == *rItr);
  }
}

SIMPLE_RUN_ALL();
