/*
 * Copyright (c) 2011 LTX-Credence.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Class: StepBus2TesterBus
// Intercepts StepBus I/O, and redirect it to the TesterBus for the same slot.
// See comments in StepBus2TesterBus.h
//
// Notes:
//   * Variables named "addr1" refer to 1-based Stepbus registers (0,1,2..)
//   * Variables named "addr2" refer to 2-based hss addresses (0,2,4..)
//-----------------------------------------------------------------------------

#include "StepBus2TesterBus.h"          // this (must be the first include)
#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "testerbus/manager/InstrumentTable.h"    // for Core::InstrumentTable
#include "testerbus/manager/ThreadInfo.h"         // for Core::ThreadInfo
#include "instrument_generic/generic/InstrumentBusSM.h"    // for Core::InstrumentBusSM
#include "instrument_generic/generic/Instrument.h"         // for Core::Instrument
#include <map>                          // for std::map
#include <sys/types.h>                  // for pid_t getpid()
#include <unistd.h>                     // for sleep()

#define BOARD_ID                          0x0000 // Register
#define SSBA_SYNC                         0x0084
#define SSBA_DELAY                        0x0085

#define WARN_SLOTMAX1023_READ          0x00000001
#define WARN_SLOTMAX1023_WRITE         0x00000002
#define WARN_SLOTMAX1023_READBURST     0x00000004
#define WARN_SLOTMAX1023_WRITEBURST    0x00000008
#define WARN_SLOTMAX1023_WRITEBLOCK    0x00000010

#define WARN_NOTESTERBUS_READ         0x00000100
#define WARN_NOTESTERBUS_WRITE        0x00000200
#define WARN_NOTESTERBUS_READBURST    0x00000400
#define WARN_NOTESTERBUS_WRITEBURST   0x00000800
#define WARN_NOTESTERBUS_WRITEBLOCK   0x00001000
#define WARN_NOTESTERBUS_SSBIREAD     0x00002000
#define WARN_NOTESTERBUS_SSBIWRITE    0x00004000
#define WARN_NOTESTERBUS_WAITWITH     0x00008000
#define WARN_NULLBUS                  0x00010000

#define ENABLE_DEBUG_PRINTFS          0x01000000

#if 1
static int enableWarnings           = 0x0001001f;
#else
static int enableWarnings           = 0x0001ff1f; // for Lew: 0x00017f1f
#endif

using namespace LTXC;
using namespace LTXC::Core;

namespace /*static*/ {
	// This is the cache of valid TesterBus pointers.
	std::map<int, Core::RegisterBus*>  BigBuses;  // Max = 32 cages * 32 slots = 1024
	std::map<int, Core::RegisterBus*>  HugeBuses; // Max = 128 (first 4 cages)
	Core::RegisterBus                  *SsbiBus;
	Core::RegisterBus                  *DutBus;

	std::string                        sysTypeName; // "PHX", "DMD", "Xseries" ...
	std::set<int>                      unconfiguredSlots;

	// Temporary debug variables for Phoenix integration:

	bool alreadyCheckedEnv;

	bool firstSsbiRegister = true;

	int warningBreak() {
		// set breakpoint here to stop after every warning
		return 1;
	}

	int baseclassBreak() {
		// set breakpoint here to stop before every call to the base class
		return 1;
	}

};

// Looks up the instrument in the specific slot,
// and asks it for a the named RegisterBus, which is specific for this slot.
// Possible names are BigBus, HugeBus, SsbiBus, DutBus, ... TODO
//
// Most slots, such as AWGHSB, have only one bus, i.e. BigBus.
// Digital boards have both BigBus and HugeBus.
// On Xseries, slot 0 (the EX_TESTHEAD Instrument)
// has a BigBus, SsbiBus, and ... TODO ... but no HugeBus.
// 
// Possible return values are a valid RegisterBus,
// obtained from the instrument config object,
// a nullBus (for a PHX empty or unsupported slot),
// or NULL (for an unsupported instrument on Xseries).
//
// NULL causes the calling code to revert to the base class (StepBus2Io)

Core::RegisterBus *StepBus2TesterBus::getNamedBus(int slot, std::string busName)
{
	// setenv STEPBUS2TESTERBUS_WAIT to wait here,
	// which is before the first hardware read/write.
	char *waitHere = NULL;
	if (!alreadyCheckedEnv) {
		waitHere = getenv("STEPBUS2TESTERBUS_WAIT");
		alreadyCheckedEnv = true;
	}
	// Set waitHere to 0 to exit the loop
	while (waitHere) {
		printf("Waiting in Stepbus2TesterBus to attach debugger, PID = %d\n", getpid());
		sleep(5);
	}

	if (sysTypeName.empty()) {
		sysTypeName = Core::TesterBusIf().getSystemConfiguratorName();
	}

	const Core::TesterBus::InstrumentTable &instrTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	Core::Instrument *instr(instrTbl.getInstrument(slot));
	if (!instr) {
		if (sysTypeName == "PHX") {
			if (enableWarnings & WARN_NULLBUS) {
				std::cout << std::endl
					<< "Warning: Slot " << slot << " is unconfigured"
					<< ". Using NULL bus (= bit bucket)"
					<< " for " << busName << "register IO." << std::endl;
				warningBreak();
			}
			// PHX empty or unsupported slot
			Core::RegisterBus *nullBus = &Core::RegisterBus::getNullBus();
			return nullBus; // nullBus == bit bucket
		}
		// Xseries empty or unsupported slot
		unconfiguredSlots.insert(slot); // for debug messages
		return NULL;
	}

	Core::InstrumentBusSM &busSm(instr->getBus());
	const Core::InstrumentBusSM::RegBusTable &regBuses(busSm.getRegBuses());
	for (size_t busNum = 0; busNum < regBuses.size(); busNum++) {
		Core::RegisterBus *bus = regBuses[busNum];
		if (bus->getName(false) == busName) {
			return bus;
		}
	}

	if (sysTypeName == "PHX") {
		if (enableWarnings & WARN_NULLBUS) {
			std::cout << std::endl
				<< "Warning: No " << busName << " is configured for slot " << slot
				<< ". Using NULL bus (= bit bucket)"
				<< " for " << busName << "register IO." << std::endl;
			warningBreak();
		}
		// PHX missing RegisterBus
		Core::RegisterBus *nullBus = &Core::RegisterBus::getNullBus();
		return nullBus; // nullBus == bit bucket
	}
	// Xseries missing RegisterBus
	return NULL;

} // end getNamedBus()

// Returns a pointer to the bigBus for this slot.
// Caches the valid bus pointers.
Core::RegisterBus *StepBus2TesterBus::getBigBus(int slot)
{
	Core::RegisterBus *bigBus(0);
	
	std::map<int, Core::RegisterBus*>::iterator itr = BigBuses.find(slot);
	if (itr != BigBuses.end()) {
		// A bigBus pointer is in the cache.
		bigBus = (*itr).second;
		return bigBus;
	}

	// A bigBus pointer is not in the cache.
	// Do a one-time lookup, and save it in the cache.
	// The saved pointer could be a pointer to a valid bus,
	// a pointer to the NullBus (= bit bucket bus)
	// or NULL

	bigBus = getNamedBus(slot, "BigBus");
	BigBuses[slot] = bigBus;
	return bigBus;
}

// Returns a pointer to the ssbiBus; caches the pointer for next time.
// On Xseries, the ssbiBus is owned by EX_TESTHEAD Instrument object for slot 0.
// On Phoenix, the board in slot 0 (if any) will not have a bus named SsbiBus,
// therefore will use NullBus.
// 
Core::RegisterBus *StepBus2TesterBus::getSsbiBus()
{
	if (!firstSsbiRegister) {
		return SsbiBus;
	}
	firstSsbiRegister = false;
	int slot = 0;
	SsbiBus = getNamedBus(slot, "SsbiBus");
	return SsbiBus;
}


#if       INTERCEPT_HUGEBUS
// Returns a pointer to the hugeBus for this slot.
// Caches the valid bus pointers.
Core::RegisterBus *StepBus2TesterBus::getHugeBus(int slot)
{
	Core::RegisterBus *hugeBus = HugeBuses[slot];
	if (hugeBus) {
		return hugeBus;
	}
	hugeBus = getNamedBus(slot, "HugeBus");
	if (hugeBus) {
		HugeBuses[slot] = hugeBus;
		return hugeBus;
	}
	return NULL;
}
#endif /* INTERCEPT_HUGEBUS */


//#define	DEBUG_STEPBUS2TESTERBUS(stmt) /*nothing*/
#define	DEBUG_STEPBUS2TESTERBUS(stmt) if (enableWarnings & ENABLE_DEBUG_PRINTFS) stmt

ULONG StepBus2TesterBus::WriteRegister(const unsigned int addr1, const unsigned short data)
{
	unsigned int slot   = ((addr1 & 0xfffffe00) >> 9);
	unsigned int regNum =  (addr1 & 0x000001ff);
	if (slot >= 1024) {
		if (enableWarnings & WARN_SLOTMAX1023_WRITE) {
			printf("Warning in StepBus2TesterBus::WriteRegister(0x%04x, 0x%04x): slot %d "
				"exceeds max (1023)\n", regNum, data, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::WriteRegister(addr1, data);
	}

	Core::RegisterBus *bigBusPtr = getBigBus(slot);
	if (!bigBusPtr) {
		if ((enableWarnings & WARN_NOTESTERBUS_WRITE)
			&& !unconfiguredSlots.count(slot))
		{
			printf("Warning in StepBus2TesterBus::WriteRegister(%d, 0x%04x, 0x%04x): slot %d "
				"has no BigBus\n", slot, regNum, data, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::WriteRegister(addr1, data);
	}

	DEBUG_STEPBUS2TESTERBUS( printf("StepBus2TesterBus::BigBus[%3d].write(0x%04x, 0x%04x)\n", slot, regNum, data));
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*bigBusPtr);
	reg.write(regNum, data);
	return 0;
}

// BigBus : 16-bit read
ULONG StepBus2TesterBus::ReadRegister(const unsigned int addr1, unsigned short *data, BOOL doPreRead ) 
{
	unsigned int slot   = ((addr1 & 0xfffffe00) >> 9);
	unsigned int regNum =  (addr1 & 0x000001ff);
	if (slot >= 1024) {
		if (enableWarnings & WARN_SLOTMAX1023_READ) {
			printf("Warning in StepBus2TesterBus::ReadRegister(%d, 0x%04x, &data, %d): slot %d "
				"exceeds max (1023)\n", slot, regNum, doPreRead, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::ReadRegister(addr1, data, doPreRead);
	}

	Core::RegisterBus *bigBusPtr = getBigBus(slot);
	if (!bigBusPtr) {
		// ReadRegister() from an unconfigured or non-xseries slot.
		if ((enableWarnings & WARN_NOTESTERBUS_READ)
			&& !unconfiguredSlots.count(slot))
		{
			printf("Warning in StepBus2TesterBus::ReadRegister(%d, 0x%04x, &data, %d): slot %d "
				"has no BigBus\n", slot, regNum, doPreRead, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::ReadRegister(addr1, data, doPreRead);
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*bigBusPtr);
	unsigned int cage = ((addr1 & 0x0007c000) >> 14);
	if (doPreRead && (cage >= 4)) {
		*data = reg.read(regNum); // Only needed in the RF cages?  Why?
	}
	*data = reg.read(regNum);
	DEBUG_STEPBUS2TESTERBUS( printf("StepBus2TesterBus::BigBus[%3d].read(0x%04x) = 0x%04x\n", slot, regNum, *data));
	return 0;
}

// BigBus : 16-bit burst read

ULONG StepBus2TesterBus::ReadBurst(const unsigned int addr1, unsigned int numShort, unsigned short *data) 
{
	unsigned int slot   = ((addr1 & 0xfffffe00) >> 9);
	unsigned int regNum =  (addr1 & 0x000001ff);
	if (slot >= 1024) {
		if (enableWarnings & WARN_SLOTMAX1023_READBURST) {
			printf("Warning in StepBus2TesterBus::ReadBurst(%d, 0x%04x, %d, &data): slot %d "
				"exceeds max (1023)\n", slot, regNum, numShort, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::ReadBurst(addr1, numShort, data);
	}

	Core::RegisterBus *bigBusPtr = getBigBus(slot);
	if (!bigBusPtr) {
		// ReadBurst() from an unconfigured or non-xseries slot.
		if ((enableWarnings & WARN_NOTESTERBUS_READBURST)
			&& !unconfiguredSlots.count(slot))
		{
			printf("Warning in StepBus2TesterBus::ReadBurst(%d, 0x%04x, %d, &data): slot %d "
				"has no BigBus\n", slot, regNum, numShort, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::ReadBurst(addr1, numShort, data);
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*bigBusPtr);
	if ((size_t)data & 0x2) {
		// Odd short at the start (=odd pointer), 
		// Pre-read the first short to get int-alignment
		*data++ = reg.read(regNum);
		numShort--;
	}

	size_t num_ints = numShort / 2;
	if (num_ints) {
		// Wrap a Cosmos array around the buffer;
		// the DMA will write directly into the buffer.
		Cosmos::ArrayOfInt arr((int *) data, num_ints, false);
		reg.dmaRead(regNum, arr);
	}

	if (numShort & 1) {
		unsigned short oddShortAtEnd = reg.read(regNum);
		data[numShort-1] = oddShortAtEnd;
	}

	return 0;
}

////////////////////////////////////////////////////////////
// Constructor/Destructor
////////////////////////////////////////////////////////////

StepBus2TesterBus::StepBus2TesterBus()
{
	DEBUG_STEPBUS2TESTERBUS(printf("StepBus2TesterBus::StepBus2TesterBus\n"));
}

StepBus2TesterBus::~StepBus2TesterBus()
{
	DEBUG_STEPBUS2TESTERBUS(printf("StepBus2TesterBus::~StepBus2TesterBus\n"));
}

////////////////////////////////////////////////////////////
// Miscellaneous
////////////////////////////////////////////////////////////

// OemTesterPresent()
// Returns true based on the configurator decision (sim vs. real).
// Phoenix is an OEM tester.
//
BOOL StepBus2TesterBus::OemTesterPresent()
{
	bool sim = Core::TesterBusIf().isSimMode();
	return (!sim);
}; // end StepBus2TesterBus::OemTesterPresent()


BOOL StepBus2TesterBus::BusFault()
{
	baseclassBreak();
	return StiStepBus2::BusFault();
}


void StepBus2TesterBus::ClearPipeLine(UINT addr1)
{
	if (addr1 > 0x007ffff) {
		return;
	}
	unsigned int cage = ((addr1 & 0x0007c000) >> 14);
	if (cage >= 4) {
		// Only needed in the RF cages?  Why?
		unsigned short dummyData;
		ReadRegister(addr1, &dummyData);
	}
}

ULONG StepBus2TesterBus::WriteBlock (UINT addr1, UINT numShort, STEPREG *data, UINT inc)
{
	if (!numShort || !data)
	{
		// Nothing to do
		return 1;
	}

	unsigned int slot   = ((addr1 & 0xfffffe00) >> 9);
	unsigned int regNum =  (addr1 & 0x000001ff);
	if (slot >= 1024) {
		if (enableWarnings & WARN_SLOTMAX1023_WRITEBLOCK) {
			printf("Warning in StepBus2TesterBus::WriteBlock(%d, 0x%04x, %d, &data, %d): slot %d "
				"exceeds max (1023)\n", slot, regNum, numShort, inc, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::WriteBlock(addr1, numShort, data, inc);
	}

	Core::RegisterBus *bigBusPtr = getBigBus(slot);
	if (!bigBusPtr) {
		// WriteBlock() to an unconfigured or non-xseries slot.
		if ((enableWarnings & WARN_NOTESTERBUS_WRITEBLOCK)
			&& !unconfiguredSlots.count(slot))
		{
			printf("Warning in StepBus2TesterBus::WriteBlock(%d, 0x%04x, %d, &data): slot %d "
				"has no BigBus\n", slot, regNum, numShort, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::WriteBlock(addr1, numShort, data, inc);
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*bigBusPtr);
	while (numShort--)
	{
		// Can't use TesterBus->WriteBlock because it expects an array of int's,
		// and we have an array of short's.
		reg.write(regNum, *data);
		if (inc) {
			data++;
		}
	}
	return 0;

}; // end StepBus2TesterBus::WriteBlock()

ULONG StepBus2TesterBus::ReadBlock (UINT addr1, UINT numShort, STEPREG *data)
{
	if (!numShort || !data)
	{
		// Nothing to do
		return 1;
	}

	unsigned int slot   = ((addr1 & 0xfffffe00) >> 9);
	unsigned int regNum =  (addr1 & 0x000001ff);
	if (slot >= 1024) {
		if (enableWarnings & WARN_SLOTMAX1023_WRITEBLOCK) {
			printf("Warning in StepBus2TesterBus::ReadBlock(%d, 0x%04x, %d, &data): slot %d "
				"exceeds max (1023)\n", slot, regNum, numShort, slot);
			warningBreak();
		}
		baseclassBreak();
		StiStepBus2::ReadBlock(addr1, numShort, data);
		return 0;
	}

	Core::RegisterBus *bigBusPtr = getBigBus(slot);
	if (!bigBusPtr) {
		// ReadBlock() to an unconfigured or non-xseries slot.
		if ((enableWarnings & WARN_NOTESTERBUS_WRITEBLOCK)
			&& !unconfiguredSlots.count(slot))
		{
			printf("Warning in StepBus2TesterBus::ReadBlock(%d, 0x%04x, %d, &data): slot %d "
				"has no BigBus\n", slot, regNum, numShort, slot);
			warningBreak();
		}
		baseclassBreak();
		StiStepBus2::ReadBlock(addr1, numShort, data);
		return 0;
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*bigBusPtr);
	while (numShort--)
	{
		// Can't use TesterBus->ReadBlock because it expects an array of int's,
		// and we have an array of short's.
		*data++ = reg.read(regNum);
	}
	return 0;
}; // end StiStepBus2::ReadBlock()

// WaitWithBoxWrite()
// Writes to the Ssbi or Ssba delay register one or more times.
//
// This function is not called while a sequence is being recorded
// It is intended for use with HoldStepBusQueue().
// This function works on Xseries, but will not work on Phoenix
// because it does not have a slot parameter, to select which Xadapter,
// and because there are multiple StepBus'es (one per board).
// Phoenix makes the concept of a global wait (e.g. for SSBI) invalid.
// See the global function ::WaitWithSlotWrite() in StepBusIo.cpp

void StepBus2TesterBus::WaitWithBoxWrite (UINT uSec)
{
	UINT ssbaSlot = 1;
	Core::RegisterBus *bigBusPtr = getBigBus(ssbaSlot);
	if (sysTypeName == "PHX")
	{
		if (enableWarnings & WARN_NOTESTERBUS_WAITWITH) {
			printf("Warning in StepBus2TesterBus::WaitWithBoxWrite() does not work on DMDx\n");
			warningBreak();
		}
	}

	if (!bigBusPtr) {
		if (enableWarnings & WARN_NOTESTERBUS_WAITWITH) {
			printf("Warning in StepBus2TesterBus::WaitWithBoxWrite(uSec=%d): slot %d "
				"has no BigBus\n", uSec, ssbaSlot);
			warningBreak();
		}
		baseclassBreak();
		StiStepBus2::WaitWithBoxWrite(uSec);
		return ;
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*bigBusPtr);
	reg.write(SSBA_SYNC, 0);
	reg.write(SSBA_SYNC, 0);

	Core::RegisterBus *ssbiBusPtr = getSsbiBus();
	reg.setRegisterBus(*ssbiBusPtr);
	for (unsigned int j = 0; j < uSec; j++)
	{
		reg.write(SSBI_DELAY, 0);
	}
}

// WaitWithSlotWrite() replaces WaitWithBoxWrite() but requires a slot parameter,
// because every PhoenixAdapterX has its own StepBus.
// Algorithm for Phoenix:
//   Read a register to flush the FIFO on the Xadapter,
//   Use the CPU timer to do the wait.
//   Doesn't do any writes on PHX.
// Algorithm for Xseries:
//   Calls WaitWithBoxWrite(), which writes to a delay register
//   This works even if the FIFO is on hold.
//   Doesn't do any reads on Xseries.
//
// This function is not called while a sequence is being recorded,
// and Phoenix does not have "fifo hold".
// See the global function ::WaitWithSlotWrite() in StepBusIo.cpp
void StepBus2TesterBus::WaitWithSlotWrite(UINT uSec, UINT slot)
{
	Core::RegisterBus *bigBusPtr = getBigBus(slot);
	if (sysTypeName == "PHX")
	{
		// Phoenix: Read something (on the same board!) to flush the FIFO,
		// then do a CPU delay.
		// This establishes that the requested delay occurs
		// between the time that the previous read/write gets to the board,
		// and returning from this function.

		if (!bigBusPtr) {
			if (enableWarnings & WARN_NOTESTERBUS_WAITWITH) {
				printf("Warning in StepBus2TesterBus::WaitWithSlotWrite(uSec=%d, slot=%d): slot %d "
					"has no BigBus\n", uSec, slot, slot);
				warningBreak();
			}
			baseclassBreak();
			return StiStepBus2::WaitWithSlotWrite(uSec, slot);
		}

		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*bigBusPtr);
//		reg.read(BOARD_ID);
//		StiStepBus2::StiWait(uSec); // CPU delay
		reg.waitForTag(reg.getTag(uSec)); // HW delay on CPI in instrument
	}
	else // Must be a real Xseries tester with a real SBA/SSBA
	{
		// Xseries uses timed register writes (1 uSec each)
		// These can be sent directly or stored in the RealTimeQueue
		WaitWithBoxWrite(uSec);
	}
}; // end StepBus2TesterBus::WaitWithSlotWrite()

// SSBI registers are at 0x0000..0x01ff, 0x2000..0x21ff, 0x4000-0x41ff, and 0x6000-0x61ff
// which when added to 0x000F8000 is the equivalent of cage 31, slots 0, 8, 16, and 24
// (slots 992, 1000, 1008, and 1016)
// (The 0x000F8000 is hard-coded in StiStepBus2::WriteSsbiRegister)
//
// The register addresses used by the drivers are already multiples of 2,
// but this is not enforced here.
// (eg. SSBI_BD_PROM = 0x002, SSBI_RB_ADDR_L=0x6006, see StepBusIo.h)
//
ULONG StepBus2TesterBus::WriteSsbiRegister(UINT addr2, STEPREG data)
{
	// There is nothing to do on a Phx system. The SSBi does not even exist.
	Core::RegisterBus *ssbiBusPtr = getSsbiBus();
	if (sysTypeName == "PHX")
		return 0;

	int slot = 0;
	if (!ssbiBusPtr) {
		if (enableWarnings & WARN_NOTESTERBUS_SSBIWRITE) {
			printf("\nWarning in StepBus2TesterBus::WriteSsbiRegister(0x%04x, 0x%04x): "
				"slot %d has no SsbiBus\n", addr2, data, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::WriteSsbiRegister(addr2, data);
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*ssbiBusPtr);
	reg.write(addr2, data);
	return 0;
}

ULONG StepBus2TesterBus::ReadSsbiRegister(UINT addr2, STEPREG *data)
{
	// There is nothing to do on a Phx system. The SSBi does not even exist.
	Core::RegisterBus *ssbiBusPtr = getSsbiBus();
	if (sysTypeName == "PHX"){
		*data=0;
		return 0;
	}

	if (!ssbiBusPtr) {
		if (enableWarnings & WARN_NOTESTERBUS_SSBIREAD) {
			int slot = 0;
			printf("\nWarning in StepBus2TesterBus::ReadSsbiRegister(0x%04x, &data): "
				"slot %d has no SsbiBus\n", addr2, slot);
			warningBreak();
		}
		baseclassBreak();
		return StiStepBus2::ReadSsbiRegister(addr2, data);
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(*ssbiBusPtr);
	*data = reg.read(addr2);
	return 0;
}

ULONG StepBus2TesterBus::SequencerRegisterWrite (UINT offset, UINT data) {
	baseclassBreak();
	return StiStepBus2::SequencerRegisterWrite (offset, data); }

ULONG StepBus2TesterBus::SequencerRegisterRead (UINT offset, UINT *data) {
	baseclassBreak();
	return StiStepBus2::SequencerRegisterRead (offset, data); }

ULONG StepBus2TesterBus::SequencerRegisterWrite (UINT offset, STEPREG data) {
	baseclassBreak();
	return StiStepBus2::SequencerRegisterWrite (offset, data); }

ULONG StepBus2TesterBus::SequencerRegisterRead (UINT offset, STEPREG *data) {
	baseclassBreak();
	return StiStepBus2::SequencerRegisterRead (offset, data); }

ULONG StepBus2TesterBus::WaitForSequencer (int timeout) {
	baseclassBreak();
	return StiStepBus2::WaitForSequencer (timeout); }

BOOL StepBus2TesterBus::RealTimeQueueAvailable() {
	if (sysTypeName.empty()) {
		sysTypeName = Core::TesterBusIf().getSystemConfiguratorName();
	}
	if (sysTypeName == "PHX") {
		return FALSE;
	}
	baseclassBreak();
	return StiStepBus2::RealTimeQueueAvailable();
}

ULONG StepBus2TesterBus::HoldStepBusQueue (BOOL hold) {
	baseclassBreak();
	return StiStepBus2::HoldStepBusQueue (hold); }
