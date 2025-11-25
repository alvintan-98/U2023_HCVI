//#pragma once
//-----------------------------------------------------------------------------------------------------
// JESDINTRegisters.h
//-----------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2020, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *   WDSP/D JESD Internal Registers
*/

#include "JESDINTRegisters.h"

// Addresses
unsigned const FPGA_JESD_SCRAMBLING = 0x00C;
unsigned const SYSREF_HANDLING = 0x010;
unsigned const FPGA_JESD_FRAMES = 0x020;
unsigned const FPGA_JESD_MULTIFRAMES = 0x024;
unsigned const FPGA_LANE_MASK = 0x028;
unsigned const FPGA_SUBCLASS_MODE = 0x02C;
unsigned const FPGA_JESD_RESET = 0x004;
unsigned const LINK_ERROR_STATUS = 0x01C;
unsigned const SYSREF_SYNC_STATUS = 0x038;
unsigned const DEBUG_STATUS = 0x03C;

// Phy JESD Addresses
unsigned const SET_COMMON = 0x20;
unsigned const SET_TRANSCEIVER = 0x24;
unsigned const COMMON_DRP_ADDR = 0x104;
unsigned const COMMON_DRP_DATA_WRITE = 0x108;
unsigned const COMMON_DRP_DATA_READ = 0x10C;
unsigned const XCVR_DRP_ADDR = 0x204;
unsigned const XCVR_DRP_DATA_WRITE = 0x208;
unsigned const XCVR_DRP_DATA_READ = 0x20C;
unsigned const QPLL_CTRL = 0x304;
unsigned const CPLL_CTRL = 0x408;
unsigned const QPLL_SELECT = 0x410;
unsigned const TX_TRANSCEIVER_CTRL = 0x504;


// Writen values
unsigned const INIT_FPGA_JESD_SCRAMBLING = 0x01;
unsigned const INIT_SYSREF_HANDLING = 0x01;
unsigned const INIT_FPGA_JESD_FRAMES = 0x01;
unsigned const INIT_FPGA_JESD_MULTIFRAMES = 0x1f;
unsigned const INIT_FPGA_LANE_MASK = 0xff;
unsigned const INIT_FPGA_SUBCLASS_MODE = 0x01;

