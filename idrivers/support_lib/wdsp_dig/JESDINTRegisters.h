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

#ifndef JESDINTREGISTERS_H
#define JESDINTREGISTERS_H

// Addresses
extern unsigned const FPGA_JESD_SCRAMBLING;
extern unsigned const SYSREF_HANDLING;
extern unsigned const FPGA_JESD_FRAMES;
extern unsigned const FPGA_JESD_MULTIFRAMES;
extern unsigned const FPGA_LANE_MASK;
extern unsigned const FPGA_SUBCLASS_MODE;
extern unsigned const FPGA_JESD_RESET;
extern unsigned const LINK_ERROR_STATUS;
extern unsigned const SYSREF_SYNC_STATUS;
extern unsigned const DEBUG_STATUS;

// Phy JESD Addresses
extern unsigned const SET_COMMON;
extern unsigned const SET_TRANSCEIVER;
extern unsigned const COMMON_DRP_ADDR;
extern unsigned const COMMON_DRP_DATA_WRITE;
extern unsigned const COMMON_DRP_DATA_READ;
extern unsigned const XCVR_DRP_ADDR;
extern unsigned const XCVR_DRP_DATA_WRITE;
extern unsigned const XCVR_DRP_DATA_READ;
extern unsigned const QPLL_CTRL;
extern unsigned const CPLL_CTRL;
extern unsigned const QPLL_SELECT;
extern unsigned const TX_TRANSCEIVER_CTRL;


// Writen values
extern unsigned const INIT_FPGA_JESD_SCRAMBLING;
extern unsigned const INIT_SYSREF_HANDLING;
extern unsigned const INIT_FPGA_JESD_FRAMES;
extern unsigned const INIT_FPGA_JESD_MULTIFRAMES;
extern unsigned const INIT_FPGA_LANE_MASK;
extern unsigned const INIT_FPGA_SUBCLASS_MODE;

#endif /* !JESDINTREGISTERS_H */
