#pragma once
/*************************************************************************\
* (c) Copyright 2010-2014 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/
/*! @file
 *
 *  XSeries HCOVI Board as a TesterBus::InstrumentModule
 *   This defines the registers for the XSeries HCOVI
 *    which is then use in the XSeries and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "testerbus/xdb/RegTypes.h"

#ifdef INSTALL_REGTABLE
#define defReg(regName,regAddr)	 \
  myRegs.add(new XDB::RegisterInfo(#regName, regAddr, 0, 0xffff))
#else
#define defReg(regName,regAddr)	 \
  const XDB::REG_ADDR_TYPE regName = regAddr
#endif

namespace LTXC {
  namespace XSeries_PECFX2 {
    namespace BIG {
      namespace FX2 {
   // Begin Module Big_Address
#ifdef INSTALL_REGTABLE
	void installRegTable(XDB::RegisterTable *tbl) {
	  XDB::RegisterTable &myRegs = tbl->addLevel("PEC_FX2");
#endif
	defReg(BOARD_ID, 0x0000);
	defReg(INVENTORY_EEPROM, 0x0001);
	defReg(INT_EN, 0x0002);
	defReg(INT_REQ, 0x0003);
	defReg(BI_FPGA_REV, 0x0008);
	defReg(BI_JTAG_PROM, 0x0009);
	defReg(BI_TEST, 0x000A);
	defReg(BOARD_CTRL, 0x000B);
	defReg(SYNCBUS_EN, 0x000C);
	defReg(SYNCBUS_RD, 0x000D);
	defReg(VIRT_SLOT, 0x000E);
	defReg(HUGE_RESET, 0x000F);
	defReg(REGCAP_INT_EN, 0x0022);
	defReg(REGCAP_INT_REQ, 0x0023);
	defReg(REGCAP_FPGA_REV, 0x0028);
	defReg(REGCAP_TEST, 0x002A);
	defReg(REGCAP_VIRT, 0x002E);
#ifdef INSTALL_REGTABLE
	return;
	}
#endif
      } // namespace FX2
#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        FX2::installRegTable(tbl);

        return;
      }
#endif // INSTALL_REGTABLE
    }
  }
}
