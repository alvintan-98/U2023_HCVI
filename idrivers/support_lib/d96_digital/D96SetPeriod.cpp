/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// DPIN96 Period Loader

#include "D96SetPeriod.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/MsyncEvents.h"
#include "support_lib/d96_digital/moonCounts.h"
#include "support_lib/phx_digital/phx_event_folder_manager.h"
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/DPIN96.h"
#include "CInstrumentManager.h"

//#define D96_DEBUG

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_DPIN96::SEG1::CPID;
//using namespace LTXC::PHX_DPIN96::DMD::DPIN96_BI; 


namespace {
#if defined(D96_DEBUG)
   int showDebug(1);
#else
   int showDebug(0);
#endif

	// Pattern startup latency of DPIN96 with respect to MP1, expressed in
	// units of 10 nsec clock cycles.  Postive numbers mean DPIN96 starts up
	// faster.
	// TODO:  Extend the design to accommodate multiple digital instruments.
	unsigned const MP1_TO_DPIN96_PRE_MOON_LATENCY = 17;
	unsigned const MP1_TO_DPIN96_POST_MOON_LATENCY = 0;

};

D96SetPeriod *D96SetPeriod::_instance(0);

D96SetPeriod *D96SetPeriod::instance()
{
  if (!_instance)
    _instance = new D96SetPeriod;
  return _instance;
}

D96SetPeriod::D96SetPeriod()
{
}

D96SetPeriod::~D96SetPeriod()
{
}

// Determine the count values to use for moon_ref50 counter.  The counter must
// roll over (carry out) at a rate no faster than 1.0 usec.
//
// This algorithm uses a lookup table for speed.  This is possible because
// there are only -- TDB -- unique periods allowed on DPIN96 digital from a
// system software perspective.
void D96SetPeriod::getMoonCounts(
	const double ref50_per, const unsigned int seq_per,
	int &ref50_moon_cnt,
	int &seq_moon_cnt,
	int &moon_period)        // in nanosec
{
	// Ref50_per is ignored for now.  It's assumed to always be 10 nsec (i.e.
	// 100 MHz).  In the future, it will actually vary according to the system
	// Ref Clock.
	int const index = 0;

	ref50_moon_cnt = d96MoonCounts[index].ref50MoonCount;
	// Dpin96 has no sequencer moon counter (AKA DDS moon counter), but the
	// function signature must conform to the base class.  So, return a zero
	// for the sequencer count value.
	seq_moon_cnt   = 0;
	moon_period    = d96MoonCounts[index].moonPeriod;
	if (showDebug) {
		std::cout << "Ref50 moon count = " << ref50_moon_cnt
		     << "  moon period = " << moon_period
				 << std::endl;
	}
}

// Load the Ref50 moon count into the CPId for each participating Dpin96
// board.
void D96SetPeriod::initForMoonAlign(Core::HWContext &hwc, int ref50_moon_cnt,
	int seq_moon_cnt, int moon_period)
{
	const unsigned int seg1 = 1;
	Core::Register &reg(hwc.getRegister());

	unsigned data = (MOON_CTL_CVAL_WE | ((ref50_moon_cnt-1) << MOON_CTL_CVAL_OFFSET));
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		{
			int slot = (*sItr).getSlotId();
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			if (instr) {
				Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
				reg.setRegisterBus(regBus);
				reg.write(MSYNC_DLY, 0);
				reg.write(MOON_CTL, data);
#if 1
				// TODO:  The following really belongs in the DD1096 config driver,
				// since it is static initialization, but that can't be done at this
				// time, because system software does not load the moon counter value
				// (MOON_CTL.CVAL) for multi-time domain test cases.
				// Program the CPId to delay the pattern start event until the end of
				// the next moon period.
				// Selection of PTR == 0 here depends on the code in DPinEvents.cpp
				// which associates PTR 0 with the pattern start opcode in this
				// register.
				reg.write(DIATRGDLY, (DIATRGDLY_PTR_WE | (0 << DIATRGDLY_PTR_OFFSET)));   // 0 == pat start
				reg.write(PAT_ST_CSR, PAT_ST_CSR_MOON_WE | (1 << PAT_ST_CSR_MOON_OFFSET)); // Select the Pat start aligned to the moon event

#endif
			}
			else {
				std::ostringstream detail;
				detail << slot << " file " << __FILE__ << " line " << __LINE__ << ".";
				COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find Instrument object for slot ", detail.str());
			}
		}
	}
}

void D96SetPeriod::msync(Core::HWContext &hwc)
{
	//using namespace PHX_DPIN96::SEG1::CPID;
	using namespace PHX_DPIN96::SEG0::CPID;
	const Cosmos::PooledString _psMoonAlign("MoonAlign");
	const unsigned int seg0 = 0;
	const unsigned int seg1 = 1;

	// Define HWContext and register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		if (showDebug)
		{
		// Push resource into the hardware context for access.
			int slot = (*sItr).getSlotId();
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			reg.setResource(hwc.getResource());
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			if (instr) {
				Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
				reg.setRegisterBus( regBus  );
				// Clear the previous Msync data before reading it.  Writing anything
				// to the DAT field should clear LAST.
				reg.write(EMSYNC_OP, ((0 << EMSYNC_OP_DAT_OFFSET) | EMSYNC_OP_DAT_WE));
				{
					int data = reg.read(EMSYNC_OP);
					data = (data & EMSYNC_OP_LAST) >> EMSYNC_OP_LAST_OFFSET;
					if (data == Phoenix::MSYNC_OP_DATA) {
						std::cout << "Received unexpected MSYNC event for slot " << slot << "!" << std::endl;
					}
				}
				int data = (Phoenix::MSYNC_OP_DATA << EMSYNC_OP_DAT_OFFSET) | EMSYNC_OP_DAT_WE;
				reg.write(EMSYNC_OP, data);
				if (showDebug) {
					std::cout << "Writing 0x" << std::hex << data << std::dec << " to slot " << slot
						<< " register EMSYNC_OP." << std::endl;
				}
			}  // if instr
			else {
				std::ostringstream detail;
				detail << slot << ".";
				COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find Instrument object for slot ", detail.str());
			}

		}  // showDebug
	}  // for sItr

	// Generate Msync using MSYNC_CSR.  This will broadcast the MSYNC event.
	// All boards with a moon counter (and enabled via MSYNC_EN
	// register bit) will respond to this.
	Core::TesterBus::ThreadInfo &tInfo(Core::TesterBusIf().getThreadInfo());
	//folderName is expected to be "UTLDigitalDefault";
	const char *folderName = PhxEventFolderMgr::Instance()->GetSysEvtFolderName();
	const Core::EventFolder *digEvents(tInfo.findEventFolder(folderName));
	if (digEvents) {
		hwc.usDelay().wait(); // Wait for all queued tag delays.
		// The following will result in a call to MP1Msync::doCpuAction()
		if (showDebug) {
			std::cout << "call to digEvents->getMessage(_psMoonAlign).generateEvent(hwc)" << std::endl;
		}
		digEvents->getMessage(_psMoonAlign).generateEvent(hwc);
		hwc.usDelay().wait(); // Wait for bus write.
	}
	else {
		std::cout << "findEventFolder(" << folderName << ") failed.  File "
			<< __FILE__ << " line " << __LINE__ << std::endl;
	}

	// See if the MSYNC event was received.
	if (showDebug) {
		using namespace PHX_DPIN96::SEG0::CPID;
		for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
			{
				int slot = (*sItr).getSlotId();
				Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
				if (instr) {
					Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
					reg.setRegisterBus( regBus  );
					int data = reg.read(EMSYNC_OP);
					if (((data & EMSYNC_OP_LAST) >> EMSYNC_OP_LAST_OFFSET) == Phoenix::MSYNC_OP_DATA) {
					    std::cout << "MSYNC event received properly in EMSYNC_OP_LAST for slot " << slot << " data = 0x"
								<< hex << data << dec <<std::endl;
					}
					else {
						std::cout << "EMSYNC_OP for slot " << slot << " was 0x" << hex << data
							<< dec << ", expected 0x" << hex << (Phoenix::MSYNC_OP_DATA << EMSYNC_OP_LAST_OFFSET)
							<< dec << std::endl;
					}
				}  // if instr
				else {
					std::ostringstream detail;
					detail << slot << ".";
					COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find Instrument object for slot ", detail.str());
				}
				// for global register access, break after first resource item.
				break;
			}  // for rItr
		}  // for sItr
	}  // showDebug
}


// Note that the instrument disables Msync upon receipt of the event.
void D96SetPeriod::enableMsync(Core::HWContext &hwc, DCV::msyncEnum msyncType, bool enable)
{
	Core::Register &reg(hwc.getRegister());
	const unsigned int seg0 = 0;
	const unsigned int seg1 = 1;
	using namespace PHX_DPIN96::SEG0::CPID;

	if (showDebug && (msyncType == DCV::moonMsync)) {
		// TODO:  enhance to show debug info for pat start Msync.
		for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
			int slot = (*sItr).getSlotId();
			// Push resource into the hardware context for access.
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			reg.setResource(hwc.getResource());
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			if (instr) {
				Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
				reg.setRegisterBus( regBus  );
				// Clear the previous Msync data before reading it.  Writing anything
				// to the DAT field should clear LAST.
				reg.write(EMSYNC_OP, ((0 << EMSYNC_OP_DAT_OFFSET) | EMSYNC_OP_DAT_WE));
				{
					int data = reg.read(EMSYNC_OP);
					data = (data & EMSYNC_OP_LAST) >> EMSYNC_OP_LAST_OFFSET;
					if (data == Phoenix::MSYNC_OP_DATA) {
						std::cout << "Received unexpected MSYNC event for slot " << slot << "!" << std::endl;
					}
				}
				int data = (Phoenix::MSYNC_OP_DATA << EMSYNC_OP_DAT_OFFSET) | EMSYNC_OP_DAT_WE;
				reg.write(EMSYNC_OP, data);
				if (showDebug) {
					std::cout << "Writing 0x" << std::hex << data << std::dec << " to slot " << slot
						<< " register EMSYNC_OP." << std::endl;
				}
			}  // if instr
			else {
				std::ostringstream detail;
				detail << slot << ".";
				COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find Instrument object for slot ", detail.str());
			}
		}  // for sItr
	}  // showDebug

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		if (instr) {
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
			reg.setRegisterBus( regBus  );
			unsigned int addr=0;
			unsigned int data=0;
			unsigned int mask=0;
			if (enable) {
				mask = 0xFFFFFFFF;
			}
			switch (msyncType) {
			case DCV::moonMsync:
				addr = MOON_CTL;
				data = (MOON_CTL_MSYNC_EN_WE | (mask & MOON_CTL_MSYNC_EN));
				break;
			case DCV::patStartMsync:
				addr = PAT_ST_MCNT;
				data = (PAT_ST_MCNT_MSYNC_EN_WE | (mask & PAT_ST_MCNT_MSYNC_EN));
				break;
			// No default, let the compiler warn of missing cases!
			};
			// Enable or Disable receipt of MSYNC (i.e.  enable re-syncing of the moon
			// counters) for the desired boards only, so concurrent test will work
			// properly.
			reg.write(addr, data);
			// force delay before msync is launched
			hwc.usDelay() |= reg.getTag(1).get();
		}
		else {
			std::ostringstream detail;
			detail << slot << ".";
			COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find Instrument object for slot ", detail.str());
		}
	}  // for sItr
	// This will wait for all segments at one time.  The delays were queued
	// within the slot loop above.
	hwc.usDelay().wait();
}


// Sets the fundamental (sequencer) period for the specified DPIN96 boards.
// Args:
//    numUI      - number of user intervals in one period
//    baseUI     - base user interval in seconds
//    hwc        - hwc containing affected resources (DPIN96 boards)
//    repDecRate - unused for Dpin96
// Return:
//    Sequencer clock period as integer, units of nanosecond
unsigned int D96SetPeriod::setClockPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned int repDecRate)
{
	// For DPIN96, the DUT period can vary on a per-vector
	// basis, and is unrelated to the moon period.  The DPIN96 sequencer (VMC)
	// runs at a fixed 100MHz rate, and the CPId moon counter is tied to that.
	// This function sets the default DUT period.

	// newPeriod is scaled in seconds.
	double newPeriod = baseUI * numUI;

	CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
	if (instrMgr) {
		CSCInstrumentType* instrType = instrMgr->getInstrumentTypePtr(csc::keInstrumentType_DPin96);
		if (instrType) {
			instrType->setPeriod(0 /*tsetNum*/, newPeriod);
		}
	}


  if (newPeriod < (10e-9) || newPeriod > (32767e-9)) {
    std::ostringstream detail;
    detail << "value=" << (newPeriod) << "ns out of range: [10ns..32767ns]";
    COSMOS_THROW(Cosmos::OutOfBounds, "DPIN96 Period Value out of range.", detail.str());
  }

	return newPeriod;
}

// Set the pattern start delay per instrument type.  LSB weight For DPIN96
// is 10 nsec.  This overrides the setting from the phx_dd1096 config driver.
void D96SetPeriod::setStartDelay(Core::HWContext &hwc, int delay)
{
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());
		if (showDebug) {
				cout << "set PAT_ST_LAT for slot " << sItr->getSlotId() << " = " << delay << endl;
		}
		reg.write(PAT_ST_LAT, delay);
	}
}


// Deprecated.
// Sets the fundamental period for the specified DPIN96 boards.
// Both setPeriod() and a pattern file sequence block can specify a period.
// Args:
//    numUI      - number of user intervals in one period
//    baseUI     - base user interval in seconds
//    hwc        - hwc containing affected resources (MP1 boards)
//    repDecRate - unused for Dpin96
void D96SetPeriod::setPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate)
{
	// TODO:  Delete this method here, and in the base class, once the full set
	// of DCV has been run as a regression test.
	COSMOS_THROW(Cosmos::OutOfBounds, "Call to obsolete function.", __PRETTY_FUNCTION__);
}

