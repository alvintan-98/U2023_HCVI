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
  namespace XSeries_HCOVI {
    namespace BIG {
      namespace HCOVI {
   // Begin Module Big_Address
#ifdef INSTALL_REGTABLE
	void installRegTable(XDB::RegisterTable *tbl) {
	  XDB::RegisterTable &myRegs = tbl->addLevel("HCOVI");
#endif
	defReg(BOARD_ID, 0x0000);
	defReg(INVENTORY_EEPROM, 0x0001);
	defReg(HCOVI_SYNCBUS_CONTROL, 0x0008);
	defReg(HCOVI_CONTROL_STATUS, 0x0009);
	defReg(CLAMP_ALARM_REGISTER, 0x000A);
	defReg(AVERAGE_DELAY, 0x000B);
	defReg(AVERAGE_NUMBER, 0x000C);
	defReg(SAMPLE_COUNT, 0x000D);
	defReg(MUX_CONTROL_REGISTER, 0x000E);
	defReg(TEMPERATURE_ALARMS, 0x000F);
	defReg(HV_DATAFIFO, 0x0020);
	defReg(HV_ADC_DIAGNOSTICS, 0x0021);
	defReg(RELAY_FORCE, 0x0048);
	defReg(RELAY_SENSE, 0x0049);
	defReg(RELAY_ANALOG, 0x004A);
	defReg(RELAY_CALIBRATION , 0x004B);
	defReg(RELAY_DIFF, 0x004C);
	defReg(RELAY_CBITS, 0x004D);
	defReg(RELAY_ISENSE_ANALOG, 0x004E);
	defReg(RELAY_ISHARE_SLAVE, 0x0050);
	defReg(RELAY_ISHARE_EXT, 0x0051);
	defReg(CPU_GATE_ON, 0x0052);
	defReg(CPU_GATE_OFF, 0x0053);
	defReg(RANGE_BASE, 0x0060);
	defReg(FORCE_DAC_BASE, 0x0068);
	defReg(COMPENSATION_BASE , 0x0070);
	defReg(CLAMP_DAC_BASE, 0x0080);
#ifdef INSTALL_REGTABLE
	return;
	}
#endif
      } // namespace HCOVI
#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        HCOVI::installRegTable(tbl);

        return;
      }
#endif // INSTALL_REGTABLE
    }
  }
}
