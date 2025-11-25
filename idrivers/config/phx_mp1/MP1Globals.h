#pragma once
/****************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
namespace LTXC {
  int const MAX_CHANNELS_SECTION1(84);
  int const MAX_PORT_PER_BOARD_MP1(7);
  int const MAX_TX_PORT_PER_BOARD_MP1(9);   //1 FPGA -> PEIC TX port per PEIC + 1 more on PEICs 5 & 6
  int const MAX_ATX_PORT_PER_BOARD_MP1(7);  //1 FPGA -> PEIC  ATX port per PEIC
  int const MAX_RX_PORT_PER_BOARD_MP1(14);  //2 FPGA -> PEIC RX ports per PEIC
  int const MAX_CHANNELS_PER_BOARD_MP1(MAX_CHANNELS_SECTION1);
  int const MAX_RESOURCES_PER_BOARD_MP1(MAX_CHANNELS_PER_BOARD_MP1);
  int const MAX_CHANNELS_PER_PORT_MP1(MAX_CHANNELS_PER_BOARD_MP1 / MAX_PORT_PER_BOARD_MP1);

  // globals needed for MP1 resource groups
  char const *const UTL_PHX_HWTYPE_MP1 = "MP1";
  char const *const UTL_PHX_BOARD_NAME_MP1 = "PHX_MP1";
  char const *const UTL_PHX_DIGITAL_TYPE_MP1 = "MP";

  // Pattern startup latency of MP1 with respect to DPIN96, expressed in
  // units of 10 nsec clock cycles.  Postive numbers mean MP1 starts up
  // faster.
  // TODO:  extend the design to accommodate multiple digital instruments
  // (e.g. GX1), without centralizing knowledge of all instrument types in
  // one file.
  unsigned const MP1_TO_DPIN96_PRE_MOON_LATENCY = 9;
  // Approximate MP1 to DPIN96 startup delay, expressed in 1.220703125 psec LSBs.
  // Positive numbers will delay the MP1 pattern start, relative to DPIN96.
  unsigned const MP1_TO_DPIN96_POST_MOON_LATENCY = 913488; // 1115 nsec

	// START_EDGE_CREEP_FACTOR is the amount by which the first DUT edge moves
	// as MP1 period changes, in nansosec.  For example, at period = 1.875 nsec,
	// the DUT edge is 0 (relative to pattern start).  At period = 0.9375 nsec,
	// the DUT edge will be 193 nsec later.
	double const mp_START_EDGE_CREEP_FACTOR = 207.0;
	double const mp_RX_CREEP_FACTOR = 0.0;

  enum {
    portRev6AndOlderIdx,
    portRev7AndNewerIdx,
    numOfPortRevIdx,
  };
}
