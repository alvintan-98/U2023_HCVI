#pragma once

/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"
#include "testerbus/xdb/RegTypes.h"      // XDB

namespace {
	const int FIRST_THCTL_SLOT(30);
}
class UcstDiagUtil
{
public:
	UcstDiagUtil();
	~UcstDiagUtil() {};

	// Find the UCST for each crate.  The key of the map is crate number (e.g. 0
	// or 1), and the second is the testerBus slot number where the UCST is
	// located in that crate.
	static std::map<int, int> & ucstCageMap();

	// Given a GX1 instrument slot (the key), this map shows which bit to set in
	// FRC_ST_CTRL, FRC_HV_CTRL, EVNT_CTRL_EN, etc, in order to control the UCST
	// resource for that GX1 slot.  GX1 slot is the key, register bit offset is
	// the second.
	static std::map<int, int> & gx1SlotToUcstBitfield();


	// Given a GX1 channel (0-191), this function returns the address of the
	// proper HV_mode register.  There are 12 such registers (HV_MODE_0 -
	// HV_MODE_11), each controlling 8 channels.
	// Args
	//   chan - GX1 channel (0-191)
	static LTXC::XDB::REG_ADDR_TYPE selectHvReg(unsigned chan);

	// Issue a Reset to all UCST channel FPGAs.  This should restore all switches
	// to their normal state (ST switch closed, HV switch open).  The caller
	// must be aware that this function calls setRegisterBus, and the caller may
	// need to restore it.
	// Args:
	//   ucstIpins - UCST board(s) to test / reset
	static void resetUcstChannels(const utl_IPinML& ucstIpins);

	// Look up the testerbus Instrument object for the requested slot.
	static LTXC::Core::Instrument *getInstrumentForSlot(int slot);

	// Look up the testerbus RegisterBus object for the requested slot.  Segment
	// 1 is implied (all the interesting stuff for diags is in seg1).
	static LTXC::Core::RegisterBus &getRegbusForSlot(int slot);

	// Find the first installed GX1 slot.
	// Conver GX1 slot offset to physiacl slot number of the cage.
	static unsigned convertSlotIdxToSlotOffset(unsigned index);

	// Write to a register in the proper UCST-C FPGA.  The proper FPGA is
	// selected based on GX1 slot offset.  The caller must be aware that this
	// function calls setRegisterBus, and the caller may need to restore it.
	// Args:
	//   ucstRsrc	- UCST single pin to test
	//   slot_index - the GX1 slot offset on UCST.
	//   chan		- channel number of corresponding GX1
	//   addr		- register address (AKA function)
	//   data		- register value
	static void writeUcstCReg(LTXC::Core::Resource const & ucstRsrc,
		unsigned slot_offset, unsigned chan, unsigned regAddr, unsigned data);

	// Read from a register in the proper UCST-C FPGA.  The proper FPGA is
	// selected based on GX1 slot offset.  The caller must be aware that this
	// function calls setRegisterBus, and the caller may need to restore it.
	// Args:
	//   ucstRsrc	- UCST single pin to test
	//   slot_index - the GX1 slot offset on UCST.
	//   chan		- channel number of corresponding GX1
	//   addr		- register address (AKA function)
	// Returns:
	static unsigned readUcstCReg(LTXC::Core::Resource const & ucstRsrc,
		unsigned slot_offset, unsigned chan, unsigned regAddr);

	// Given a tester slot number, return a value indicating whether the
	// instrument in that slot is a UCST Prototype (eval) board with HV pin
	// electronics for a single GX1 board.  The determination is based on board
	// part number in ID EEPROM.  You can call this function for any tester
	// slot, but it is really intended only for UCST slots (i.e. slot 18 or 50).
	// Args:
	//   slot - tester slot
	// Returns:
	//   true == is a UCST prototype board, false == is something else
	static bool isProtoBoard(int slot);

private:

};
