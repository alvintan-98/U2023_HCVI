/*******************************************************************\
* (c) Copyright 2012-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
#pragma once
/*! @file
 *
 *  Example Register define table. 
 *   Hand / auto generate as needed.
 *
 *   Common defines usable by all code.
 * 
 *  InstallRegTable only to be performed by main Instrument module.
 *   Install RegisterTable provides system with registerNames for debug tools 
 *    and provides off-line simulator support of the registers across resources.
 *   Hydrant definition allows simulator to emulate memories also.
 *    (each instrument is provided upto 1 MByte simulation mem space. Consumed by usage)
 *   RW-Control allows simulator to emulate Write-enable field support.
 *
*/

#include "testerbus/xdb/RegTypes.h"

namespace VENDORX {
  namespace DMDX_INSTR_ABC {
	namespace MY_FPGA {
      // Definitions for SegBusIP provided Page0::FPGA_DIAG
      const LTXC::XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
	  const LTXC::XDB::REG_MASK_TYPE FPGA_DIAG_VAL = 0xffffffffL;
	  // Definitions for SegBusIP provided Page0::FPGA_REV
	  const LTXC::XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
	  const LTXC::XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
	  const LTXC::XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
	  const LTXC::XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
      // End Module CPI_SegRemote_Page0

      // MY_FPGA PAGE A/B main control registers
	  // Definitions for MAIN_STATUS
	  const LTXC::XDB::REG_ADDR_TYPE MAIN_STATUS = 0x200;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_OERR    = 0x00000001;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_ERR1    = 0x00000010;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_ERR2    = 0x00000020;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_ERR3    = 0x00000040;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_ERR4    = 0x00000080;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_STATA   = 0x00000100;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_STATB   = 0x00000200;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_STATC   = 0x00000400;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_STATD   = 0x00000800;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_BSY1    = 0x00001000;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_BSY2    = 0x00002000;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_BSY3    = 0x00004000;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_BSY4    = 0x00008000;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_BSY5    = 0x00010000;
	  const LTXC::XDB::REG_MASK_TYPE MAIN_STATUS_BSY6    = 0x00020000;

	  // Definitions for SEQ_CONTROL
	  const LTXC::XDB::REG_ADDR_TYPE SEQ_CONTROL = 0x2A0;
	  const LTXC::XDB::REG_MASK_TYPE SEQ_CONTROL_CNT     = 0x00000fff;
	  const LTXC::XDB::REG_MASK_TYPE SEQ_CONTROL_CNT_WE  = 0x00008000;
	  const LTXC::XDB::REG_MASK_TYPE SEQ_CONTROL_MODE    = 0x07ff0000;
	  const LTXC::XDB::REG_MASK_TYPE SEQ_CONTROL_MODE_WE = 0x80000000L;

	  // Definitions for SEQ_MEM hydrant (data + pointer register)
	  const LTXC::XDB::REG_ADDR_TYPE SEQ_MEM_P = 0x2B0;
	  const LTXC::XDB::REG_MASK_TYPE SEQ_MEM_P_ADR       = 0x00007fff;
	  const LTXC::XDB::REG_ADDR_TYPE SEQ_MEM   = 0x2B4;
	  const LTXC::XDB::REG_MASK_TYPE SEQ_MEM_DATA        = 0xffffffffL;

	  // Definitions for PIN_CTRL
	  const LTXC::XDB::REG_ADDR_TYPE PIN_CTRL = 0x3A0;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD1       = 0x00000007;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD1_WE    = 0x00000008;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD2       = 0x00000010;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD2_WE    = 0x00000020;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD3       = 0x000001c0;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD3_WE    = 0x00000200;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD4       = 0x0000f000;
	  const LTXC::XDB::REG_MASK_TYPE PIN_CTRL_FLD4_WE    = 0x00010000;

	  // Definitions for PIN_STATUS
	  const LTXC::XDB::REG_ADDR_TYPE PIN_STATUS = 0x3B0;
	  const LTXC::XDB::REG_MASK_TYPE PIN_STATUS_ADCBSY  = 0x00000001;
	  const LTXC::XDB::REG_MASK_TYPE PIN_STATUS_ALARM   = 0x00000002;
	  const LTXC::XDB::REG_MASK_TYPE PIN_STATUS_ASTAT   = 0x00000010;
	  const LTXC::XDB::REG_MASK_TYPE PIN_STATUS_ASTAT_N = 0x00000020;
	  const LTXC::XDB::REG_MASK_TYPE PIN_STATUS_LFAIL   = 0x00000040;
	  const LTXC::XDB::REG_MASK_TYPE PIN_STATUS_LFAIL_N = 0x00000080;

	  // Definitions for PIN_DATA
	  const LTXC::XDB::REG_ADDR_TYPE PIN_DATA = 0x3B4;
	  const LTXC::XDB::REG_MASK_TYPE PIN_DATA_VAL        = 0x003fffff;

	  // Definitions for ANASEQ_STATUS
	  const LTXC::XDB::REG_ADDR_TYPE ANASEQ_STATUS = 0x500;
	  const LTXC::XDB::REG_MASK_TYPE ANASEQ_STATUS_BUSY    = 0x00000001;
	  const LTXC::XDB::REG_MASK_TYPE ANASEQ_STATUS_ERR1    = 0x00000002;
	  const LTXC::XDB::REG_MASK_TYPE ANASEQ_STATUS_ERR2    = 0x00000004;
	  const LTXC::XDB::REG_MASK_TYPE ANASEQ_STATUS_ERR3    = 0x00000008;
	  const LTXC::XDB::REG_MASK_TYPE ANASEQ_STATUS_LFAIL   = 0x00000040;
	  const LTXC::XDB::REG_MASK_TYPE ANASEQ_STATUS_LFAIL_N = 0x00000080;

	  // Definitions for FRAME_DATA Hydrant (data + pointer reg)
	  const LTXC::XDB::REG_ADDR_TYPE FRAME_DATA = 0x508;
	  const LTXC::XDB::REG_MASK_TYPE FRAME_DATA_VAL        = 0x003fffff;
	  const LTXC::XDB::REG_ADDR_TYPE FRAME_DATA_P = 0x50C;
	  const LTXC::XDB::REG_MASK_TYPE FRAME_DATA_P_ADR      = 0x000000ff;

	  // Definitions for WAVE_DATA Hydrant (data + pointer reg)
	  const LTXC::XDB::REG_ADDR_TYPE WAVE_DATA = 0x5B8;
	  const LTXC::XDB::REG_MASK_TYPE WAVE_DATA_VAL        = 0x03ff7fff;
	  const LTXC::XDB::REG_ADDR_TYPE WAVE_DATA_P = 0x5BC;
	  const LTXC::XDB::REG_MASK_TYPE WAVE_DATA_P_ADR      = 0x00000fff;

	  // Definitions for MAGNITUDE
	  const LTXC::XDB::REG_ADDR_TYPE MAGNITUDE = 0x5E0;
	  const LTXC::XDB::REG_MASK_TYPE MAGNITUDE_VAL        = 0x003fffff;

	  // Definitions for ANARLY_CTRL
	  const LTXC::XDB::REG_ADDR_TYPE ANARLY_CTRL = 0x5FC;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY1     = 0x00000001;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY1_WE  = 0x00000002;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY2     = 0x00000004;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY2_WE  = 0x00000008;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY3     = 0x00000010;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY3_WE  = 0x00000020;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY4     = 0x00000040;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY4_WE  = 0x00000080;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY5     = 0x00000100;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY5_WE  = 0x00000200;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY6     = 0x00000400;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY6_WE  = 0x00000800;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY7     = 0x00001000;
	  const LTXC::XDB::REG_MASK_TYPE ANARLY_CTRL_RLY7_WE  = 0x00002000;

	  // Definitions for DUTRLY_CTRL
	  const LTXC::XDB::REG_ADDR_TYPE DUTRLY_CTRL = 0x1F00;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY1     = 0x00000001;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY1_WE  = 0x00000002;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY2     = 0x00000004;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY2_WE  = 0x00000008;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY3     = 0x00000010;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY3_WE  = 0x00000020;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY4     = 0x00000040;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY4_WE  = 0x00000080;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY5     = 0x00000100;
	  const LTXC::XDB::REG_MASK_TYPE DUTRLY_CTRL_RLY5_WE  = 0x00000200;

	  // Definitions for DUT_DHI
	  const LTXC::XDB::REG_ADDR_TYPE DUT_DHI = 0x1F04;
	  const LTXC::XDB::REG_MASK_TYPE DUT_DHI_VAL          = 0x00003fff;
	  // Definitions for DUT_DLO
	  const LTXC::XDB::REG_ADDR_TYPE DUT_DLO = 0x1F08;
	  const LTXC::XDB::REG_MASK_TYPE DUT_DLO_VAL          = 0x00003fff;
	  // Definitions for DUT_PMUPP VF
	  const LTXC::XDB::REG_ADDR_TYPE DUT_PMUPP_VF = 0x1F80;
	  const LTXC::XDB::REG_MASK_TYPE DUT_PMUPP_VF_VAL    = 0x00003fff;
	  const LTXC::XDB::REG_MASK_TYPE DUT_PMUPP_VF_RNG    = 0x00030000;
	  // Definitions for DUT_PMUPP ADC
	  const LTXC::XDB::REG_ADDR_TYPE DUT_PMUPP_ADC = 0x1F84;
	  const LTXC::XDB::REG_MASK_TYPE DUT_PMUPP_ADC_RSLT  = 0x0000ffff;
	  const LTXC::XDB::REG_MASK_TYPE DUT_PMUPP_ADC_KICK  = 0x00010000;
	  const LTXC::XDB::REG_MASK_TYPE DUT_PMUPP_ADC_SEL   = 0x000e0000;
	  const LTXC::XDB::REG_MASK_TYPE DUT_PMUPP_ADC_RNG   = 0x00700000;
	  const LTXC::XDB::REG_MASK_TYPE DUT_PMUPP_ADC_RS_WE = 0x00800000;

#ifdef INSTALL_REGTABLE
	  void	installRegTable(LTXC::XDB::RegisterTable *tbl) {
		  LTXC::XDB::RegisterTable &myRegs = tbl->addLevel("MY_FPGA_NAME");
		  myRegs.add(new LTXC::XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffffL));
		  myRegs.add(new LTXC::XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x00000000));
		  myRegs.add(new LTXC::XDB::RegisterInfo("MAIN_STATUS", MAIN_STATUS, 0, 0x000000f0),
					 new LTXC::XDB::RWBitControl("RC", MAIN_STATUS_ERR1, MAIN_STATUS_ERR1,
										   "RC", MAIN_STATUS_ERR2, MAIN_STATUS_ERR2,
										   "RC", MAIN_STATUS_ERR3, MAIN_STATUS_ERR3,
										   "RC", MAIN_STATUS_ERR4, MAIN_STATUS_ERR4, 0));
		  myRegs.add(new LTXC::XDB::RegisterInfo("SEQ_CONTROL", SEQ_CONTROL, 0, 0x07ff0fff),
					 new LTXC::XDB::RWBitControl("WE", SEQ_CONTROL_MODE_WE, SEQ_CONTROL_MODE,
										   "WE", SEQ_CONTROL_CNT_WE, SEQ_CONTROL_CNT, 0));
		  myRegs.add(new LTXC::XDB::RegisterInfo("SEQ_MEM", SEQ_MEM, 0, 0xffffffffL),
					 new LTXC::XDB::MemHydrant(32768,SEQ_MEM_P,SEQ_MEM_P_ADR));
		  myRegs.add(new LTXC::XDB::RegisterInfo("SEQ_MEM_P", SEQ_MEM_P, 0, 0x01ffffff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("PIN_CTRL", PIN_CTRL, "0-23", 0x0000f1d7));
		  myRegs.add(new LTXC::XDB::RegisterInfo("PIN_STATUS", PIN_STATUS, "0-23", 0x00000042),
					 new LTXC::XDB::RWBitControl("RC", PIN_STATUS_ALARM, PIN_STATUS_ALARM,
												 "RC", PIN_STATUS_LFAIL, PIN_STATUS_LFAIL, 0));
		  myRegs.add(new LTXC::XDB::RegisterInfo("PIN_DATA", PIN_DATA, "0-23", 0x003fffff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("ANASEQ_STATUS", ANASEQ_STATUS, "0,12", 0x0000004e),
					 new LTXC::XDB::RWBitControl("RC", ANASEQ_STATUS_ERR1, ANASEQ_STATUS_ERR1,
												 "RC", ANASEQ_STATUS_ERR2, ANASEQ_STATUS_ERR2,
												 "RC", ANASEQ_STATUS_ERR3, ANASEQ_STATUS_ERR3,
												 "RC", ANASEQ_STATUS_LFAIL, ANASEQ_STATUS_LFAIL, 0));
		  myRegs.add(new LTXC::XDB::RegisterInfo("FRAME_DATA", FRAME_DATA, "0,8,16", 0x003fffff),
					 new LTXC::XDB::MemHydrant(256,FRAME_DATA_P,FRAME_DATA_P_ADR));
		  myRegs.add(new LTXC::XDB::RegisterInfo("FRAME_DATA_P", FRAME_DATA_P, "0,8,16", 0x000000ff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("WAVE_DATA", WAVE_DATA, "0,4..20", 0x03fff7fff),
					 new LTXC::XDB::MemHydrant(4096,WAVE_DATA_P,WAVE_DATA_P_ADR));
		  myRegs.add(new LTXC::XDB::RegisterInfo("WAVE_DATA_P", WAVE_DATA_P, "0,4..20", 0x00000fff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("MAGNITUDE", MAGNITUDE, "0,2..22", 0x003fffff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("ANARLY_CTRL", ANARLY_CTRL, "0-23", 0x00001555),
					 new LTXC::XDB::RWBitControl("WE", ANARLY_CTRL_RLY1_WE, ANARLY_CTRL_RLY1,
										   "WE", ANARLY_CTRL_RLY2_WE, ANARLY_CTRL_RLY2,
										   "WE", ANARLY_CTRL_RLY3_WE, ANARLY_CTRL_RLY3,
										   "WE", ANARLY_CTRL_RLY4_WE, ANARLY_CTRL_RLY4,
										   "WE", ANARLY_CTRL_RLY5_WE, ANARLY_CTRL_RLY5,
										   "WE", ANARLY_CTRL_RLY6_WE, ANARLY_CTRL_RLY6,
										   "WE", ANARLY_CTRL_RLY7_WE, ANARLY_CTRL_RLY7, 0));

		  myRegs.add(new LTXC::XDB::RegisterInfo("DUTRLY_CTRL", DUTRLY_CTRL, "0-23", 0x00000155),
					 new LTXC::XDB::RWBitControl("WE", DUTRLY_CTRL_RLY1_WE, DUTRLY_CTRL_RLY1,
										   "WE", DUTRLY_CTRL_RLY2_WE, DUTRLY_CTRL_RLY2,
										   "WE", DUTRLY_CTRL_RLY3_WE, DUTRLY_CTRL_RLY3,
										   "WE", DUTRLY_CTRL_RLY4_WE, DUTRLY_CTRL_RLY4,
										   "WE", DUTRLY_CTRL_RLY5_WE, DUTRLY_CTRL_RLY5, 0));
		  myRegs.add(new LTXC::XDB::RegisterInfo("DUT_DHI", DUT_DHI, "0-23", 0x00003fff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("DUT_DLO", DUT_DLO, "0-23", 0x00003fff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("DUT_PMUPP_VF", DUT_PMUPP_VF, "0-23", 0x00033fff));
		  myRegs.add(new LTXC::XDB::RegisterInfo("DUT_PMUPP_ADC", DUT_PMUPP_ADC, "0-23", 0x007e0000));
		  return;
	  }
#endif // INSTALL_REGTABLE
	} // End MY_FPGA_NAME
  } // End INSTRUMENT_NAME
} // End VENDOR_NAME
