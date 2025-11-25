#pragma once
/*******************************************************************\
* (c) Copyright 2011-2012, LTX-Credence Corporation                *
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
/*! @file
 *
 *  Example Register define table. 
 *   Hand generate as needed.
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

namespace DeveloperXyz {
  namespace ExampleInstr_ABC {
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

	  // Definitions for DAC_VF
	  const LTXC::XDB::REG_ADDR_TYPE DAC_VF = 0x1F04;
	  const LTXC::XDB::REG_MASK_TYPE DAC_VF_VAL          = 0x00003fff;
	  const LTXC::XDB::REG_MASK_TYPE DAC_VF_RNG          = 0x00030000;
	  const LTXC::XDB::REG_MASK_TYPE DAC_VF_RNG_WE       = 0x00040000;
	  // Definitions for ADC_MEAS
	  const LTXC::XDB::REG_ADDR_TYPE ADC_MEAS = 0x1F84;
	  const LTXC::XDB::REG_MASK_TYPE ADC_MEAS_RSLT  = 0x0000ffff;
	  const LTXC::XDB::REG_MASK_TYPE ADC_MEAS_KICK  = 0x00010000;
	  const LTXC::XDB::REG_MASK_TYPE ADC_MEAS_SEL   = 0x000e0000;
	  const LTXC::XDB::REG_MASK_TYPE ADC_MEAS_RNG   = 0x00700000;
	  const LTXC::XDB::REG_MASK_TYPE ADC_MEAS_RS_WE = 0x00800000;

	} // End MY_FPGA_NAME
  } // End INSTRUMENT_NAME
} // End Developer_NAME
