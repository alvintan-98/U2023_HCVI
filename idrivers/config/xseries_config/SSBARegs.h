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
 *  XSeries SSBA Board as a TesterBus::InstrumentModule
 *   This defines the registers for the XSeries SSBA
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
  namespace XSeries_SSBA {
    namespace BIG {
      namespace SSBA {
   // Begin Module Big_Address
#ifdef INSTALL_REGTABLE
	void installRegTable(XDB::RegisterTable *tbl) {
	  XDB::RegisterTable &myRegs = tbl->addLevel("SSBA");
#endif
	  defReg(SBA_PART_NUMBER, 0x0079);
	  defReg(SSBI_PART_NUMBER, 0x00FE);
	  defReg(SSBA_PART_NUMBER, 0x00FF);
	  defReg(SBB_PART_NUMBER, 0x007A);
	  defReg(SBA_ID_REG, 0x0200);

// SSBI register symbols
	  defReg(SSBI_BD_ID, 0x0000);
	  defReg(SSBI_BD_PROM, 0x0002);
	  defReg(SSBI_BD_IRQEN, 0x0004);
	  defReg(SSBI_BD_IRQ, 0x0006);
	  defReg(SSBI_BD_BCNT_H, 0x0008);
	  defReg(SSBI_BD_BCNT_L, 0x000A);
	  defReg(SSBI_BD_CTRL, 0x0010);
	  defReg(SSBI_SYN_DIR, 0x0012);
	  defReg(SSBI_SYN_CTRL, 0x0014);
	  defReg(SSBI_SYN_DRV_SEL, 0x0016);
	  defReg(SSBI_SYN_TRG, 0x0018);
	  defReg(SSBI_SYN_TRG_DET, 0x001A);
	  defReg(SSBI_TIMER_H, 0x001C);
	  defReg(SSBI_TIMER_L, 0x001E);
	  defReg(SSBI_DELAY, 0x0020);
	  defReg(SSBI_SB2_RTO_ADDR, 0x0022);
	  defReg(SSBI_RTFIFO_BKOFF, 0x0028);
	  
	  defReg(SSBI_SEQ_CSR, 0x2000);
	  defReg(SSBI_SEQ_ABORT, 0x2002);
	  defReg(SSBI_SEQ_ADDR_H, 0x2004);
	  defReg(SSBI_SEQ_ADDR_L, 0x2006);
	  defReg(SSBI_SEQ_DATA_H, 0x2008);
	  defReg(SSBI_SEQ_DATA_L, 0x200A);
	  defReg(SSBI_SEQ_DATA_P, 0x200C);
	  
	  defReg(SSBI_CXE_PROM, 0x4000);
	  defReg(SSBI_CXE_RLY1, 0x4002);
	  defReg(SSBI_CXE_RLY2, 0x4004);

	  defReg(SSBI_RTFIFO_Q, 0x6000);
	  defReg(SSBI_RTFIFO_R, 0x6002);
	  defReg(SSBI_RB_ADDR_H, 0x6004);
	  defReg(SSBI_RB_ADDR_L, 0x6006);

#ifdef INSTALL_REGTABLE
	return;
	}
#endif
      } // namespace SSBA
#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        SSBA::installRegTable(tbl);

        return;
      }
#endif // INSTALL_REGTABLE
    }
  }
}
