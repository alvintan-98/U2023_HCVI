/*************************************************************************\
* (c) Copyright 2013-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// MP1 Period Loader

#include "MP1SetPeriod.h"
#include <tuple>
#include <cmath>
#include <iomanip>
#include "config/infrastructures/PhxInfrastruc/eventbus/MsyncEvents.h"
#include "config/phx_mp1/MP1Events.h"
#include "dev/UTL_ModelSupport.h"   // for GetActivePeriodRatio
#include "support_lib/mp_digital/diag/patternLoader/moonCounts.h"
#include "support_lib/phx_digital/phx_event_folder_manager.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "config/phx_mp1/MP1BoardCalData.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "support_lib/mp_digital/helpers/portIterators.h"
#include "primitives.h"
#include "dcvFindLib.h"

//#define MP1_DEBUG
//#define MP1_SHOW_EXEC_TIME

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
#if defined(MP1_DEBUG)
   int showDebug(1);
#else
   int showDebug(0);
#endif
   int showDebug4(1);

#if defined(MP1_SHOW_EXEC_TIME)
   int showExecTime(1);
#else
   int showExecTime(0);
#endif

	enum txOrRx { rxShift, txShift };

  // Here are selected Register bit field definitions for the DDS.  The DDS
  // device is the AD9956.  Data sheet available from Analog Devices.  Since
  // the DDS is accessed only via the FPGA, the DDS register definitions do
  // not appear directly in the XDB bit charts.
  unsigned int const DDS_INST_CFR1 = (0x00 << DDS_INST_INST_OFFSET); // DDS Control Function Register 1
  unsigned int const DDS_INST_CFR2 = (0x01 << DDS_INST_INST_OFFSET); // DDS Control Function Register 2
  unsigned int const DDS_INST_PCR0 = (0x06 << DDS_INST_INST_OFFSET); // DDS Profile Control  Register 0
  // DDS CFR2 bit field definitions.
  // RF divider configuration:
  XDB::REG_MASK_TYPE const DDS_DATA_L_CFR2_RF_DIV(0x3);
  unsigned int const DDS_DATA_L_CFR2_RF_DIV_OFFSET(21);
  unsigned int const DDS_DATA_L_CFR2_RF_DIV_RESET(0);
  //unsigned int const DDS_DATA_L_CFR2_RF_DIV_BY_1(0x0);
  //unsigned int const DDS_DATA_L_CFR2_RF_DIV_BY_2(0x1);
  unsigned int const DDS_DATA_L_CFR2_RF_DIV_BY_4(0x2);
  unsigned int const DDS_DATA_L_CFR2_RF_DIV_BY_8(0x3);

  // DDS_INST instruction register masks
  unsigned int const DDS_INST_RW_CTRL_R = DDS_INST_RW_CTRL;
  unsigned int const DDS_INST_RW_CTRL_W = 0;

	// LSB weight of DDS phase offset word, expressed in pico seconds.
	double const POW_LSB = (80000.0 / 16384.0);  // approx 4.88 psec
	// LSB weight of DDS freq tuning word, expressed in pico seconds.
	// This is the smallest period resolution that the MP1 board must support.
	// The DDS has much more resolution, but our system does not support that.
	// FTW bits 0-30 must be set to zero.
	double const FTW_LSB = (POW_LSB / 4.0);  // approx 1.22 psec
	unsigned int const initialPhaseDelay = 0x1FFF;  // 50% of range
	double const PSEC = 1.0E-12;   // 1 picosecond
	double const NSEC = 1.0E-09;   // 1 nanosecond

	// LMK01000 register definitions (these do not appear in the XDB bit charts).
	unsigned int const LMK01000_CLKOUT_MUX_OFFSET = 17;
	unsigned int const LMK01000_CLKOUT_MUX = 0x60000;
	unsigned int const LMK01000_CLKOUT_EN_OFFSET = 16;
	unsigned int const LMK01000_CLKOUT_EN = 0x10000;
	unsigned int const LMK01000_CLKOUT_DIV_OFFSET = 8;
	unsigned int const LMK01000_CLKOUT_DIV = 0xFF00;

	// TODO:  Use a single cache for DDS_DATA_U and DDS_DATA_L.  Separate caches
	// for FTW and POW is confusing.
	bool periodCacheValid = false;
	unsigned long long cachedPeriod = 0;

	unsigned int const MAX_SLOTS=1024;
	unsigned int DDS_DATA_U_cache[MAX_SLOTS];
	bool DDS_DATA_U_cacheInitialized[MAX_SLOTS];

	// Map key is testerbus resource numnber.  Second is a value indicating
	// whether a deferred one-UI shift (or multiple-UI shift) must be done, and
	// if so, in which direction.
	std::map<unsigned, int> oneUiShiftFlag;
	std::map<unsigned, int> rxShiftFlag;
	std::map<unsigned, int> rxClockWrap;

	// Store the per-port offsets used for the RX pipe align search.  They are
	// calculated before the search, and applied to PE_RX_BIT_SHIFT after the
	// search.  Map key is the testerbus resource num.  Value (second) is the
	// offset.
	std::map<unsigned, int> rxSearchStartOffset;

	double const MAX_UI_PERIOD = 1.8750e-9;
	double const MIN_UI_PERIOD = 0.9375e-9;

	int funcLevel=0;  // for use with class FuncTracer
};

class FuncTracer {
	public:
		FuncTracer(const char *funcName) {
			if (showDebug) {
				for (int i=0; i < funcLevel; ++i) {
					// print 2 spaces indent for each level of function call.
					cout << "  ";
				}
				std::cout << funcName << std::endl;
				// This modifies the global funcLevel, not a class member!
				++funcLevel;
			}
		}
		~FuncTracer() {
			if (showDebug) {
				--funcLevel;
			}
		}
};

MP1SetPeriod *MP1SetPeriod::instance()
{
	if ((TR_DEBUG_PROD(TIMING_CAL, BIT_1, FALSE))) {
		showDebug = 1;
	}
	else {
		showDebug = 0;
	}
	if ((TR_DEBUG_PROD(TIMING_CAL, BIT_2, FALSE))) {
		showDebug4 = 1;
	}
	else {
		showDebug4 = 0;
	}

  static MP1SetPeriod *_instance = new MP1SetPeriod;

  return _instance;
}

MP1SetPeriod::MP1SetPeriod() :
	  _isCalProg (false)
	, _isRxPipeAlign (false)
	, _isTxPipeAlign (false)
	, _isChecking2Ui (false)
	, _is40_ChanMode (false)
{
}

MP1SetPeriod::~MP1SetPeriod()
{
}

// Convert (normalize) an arbitrary period from the caller into one of the
// ~~ 192 "exact" period values that the MP1 software will support.
// Args:
//    period in nanosec
// Return:
//    a "legal" period, expressed in units of 1/10 femto second, or 1E-16.
unsigned int MP1SetPeriod::roundPeriod(
		double const seqPeriod    // in nanosec
		)
{
	// Account for non-standard RefClk settings (anything other than 50.0 MHz).
	double trueSeqPeriod = seqPeriod / UTLTestProgSupport::GetActivePeriodRatio();
	// Seq period is provided by the caller in nanoseconds, and converted here to
	// an integer value expressed in 1/10 femtoseconds, or 1E-16.
	int const iSeqPeriod = round(trueSeqPeriod * 10000000.0);
	int const basePeriod = mp1MoonCounts[0].period;   // 7.5 nsec expressed as integer
	int const periodDelta = mp1MoonCounts[1].period - mp1MoonCounts[0].period;   // 39062.5 femtosec, as integer
	int const index = (iSeqPeriod + (periodDelta >> 1) - basePeriod) / periodDelta;

	if (showDebug) {
		if ((index < 0) || (index >= numMoonPeriods)) {
			std::ostringstream detail;
			detail << " iSeqPeriod = " << iSeqPeriod
				<< " basePeriod = " << basePeriod
				<< " periodDelta = " << periodDelta
				<< " array index = " << index
				<< ".";
			COSMOS_THROW(Cosmos::OutOfBounds,
				"Error:  Integer period calculation failed.", detail.str());
		}
	}

	// Lookup period value and convert to nanosec
	unsigned newPeriod = mp1MoonCounts[index].period;
	return newPeriod;
}

// Get the frequency tuning word (FTW) associated with the caller-specified
// period.
// Args:
//    integer period (units 1E-16 seconds), as returned by roundPeriod.
// Return:
//    integer FTW, LSB = ~~ 5.684E-22 seconds.
unsigned long long MP1SetPeriod::getFTW(
		unsigned int const iSeqPeriod)
{
	int const basePeriod = mp1MoonCounts[0].period;   // 7.5 nsec expressed as integer
	int const periodDelta = mp1MoonCounts[1].period - mp1MoonCounts[0].period;   // 39062.5 femtosec, as integer
	int const index = (iSeqPeriod + (periodDelta >> 1) - basePeriod) / periodDelta;

	if (1) {
		if ((index < 0) || (index >= numMoonPeriods)) {
			std::ostringstream detail;
			detail << " iSeqPeriod = " << iSeqPeriod
				<< " basePeriod = " << basePeriod
				<< " periodDelta = " << periodDelta
				<< " array index = " << index
				<< ".";
			COSMOS_THROW(Cosmos::OutOfBounds,
				"Error:  Integer period calculation failed.", detail.str());
		}
	}

	// Lookup FTW value
	unsigned long long ftw = mp1MoonCounts[index].FTW;
	return ftw;
}

// Determine the count values to use for moon_ref50 and moon_ddsm counters.
// The counters must roll over (carry out) at a rate no faster than 1.0 usec,
// and both count values must be a common (integer) multiple of each other.
// Both count values must be even numbers.

// This algorithm uses a lookup table for speed.  This is possible because
// there are only ~~ 192 unique periods allowed on MP1 digital from a system
// software perspective.
void MP1SetPeriod::getMoonCounts(
		double const ref50_per,  // in nanosec
		unsigned int iSeqPer,    // in units of 1E-16 seconds (1/10 femtosec)
		int &ref50_moon_cnt,
		int &seq_moon_cnt,
		int &moon_period)        // in nanosec
{
	// Ref50_per is ignored for now.  It's assumed to always be 10 nsec (i.e.
	// 100 MHz).  In the future, it will actually vary according to the system
	// Ref Clock.
	int const basePeriod = mp1MoonCounts[0].period;   // 7.5 nsec expressed as integer
	int const periodDelta = mp1MoonCounts[1].period - mp1MoonCounts[0].period;   // 39062.5 femtosec, as integer
	int const index = (iSeqPer + (periodDelta >> 1) - basePeriod) / periodDelta;

	if (showDebug) {
		if ((index < 0) || (index >= numMoonPeriods)) {
			std::ostringstream detail;
			detail << " iSeqPer = " << iSeqPer
				<< " basePeriod = " << basePeriod
				<< " periodDelta = " << periodDelta
				<< " array index = " << index
				<< ".";
			COSMOS_THROW(Cosmos::OutOfBounds,
				"Error:  Integer period calculation failed.", detail.str());
		}
	}

	seq_moon_cnt   = mp1MoonCounts[index].seqMoonCount;
	ref50_moon_cnt = mp1MoonCounts[index].ref50MoonCount;
	moon_period    = mp1MoonCounts[index].moonPeriod;
	if (showDebug) {
		std::cout << "Ref50 moon count = " << ref50_moon_cnt
		     << "  Seq moon count = " << seq_moon_cnt
		     << "  moon period = " << moon_period
				 << std::endl;
	}
}


void MP1SetPeriod::msync(Core::HWContext &hwc)
{
	using namespace PHX_MP1::SEG1::PAT;
	using namespace PHX_MP1::SEG0::CPIN;
	const Cosmos::PooledString _psMoonAlign("MoonAlign");
	const unsigned int seg0 = 0;
	const unsigned int seg1 = 1;

	// Define HWContext and register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());

	// Generate Msync using MSYNC_CSR.  This will broadcast the MSYNC event.
	// All boards with a moon counter (and enabled via TGEN_MOON_REF50_CNT
	// register bit) will respond to this.

	hwc.usDelay().wait(); // Wait for all queued tag delays.
	// The following will result in a call to MP1Msync::doCpuAction()
	if (showDebug) {
		std::cout << "call to digEvents->getMessage(_psMoonAlign).generateEvent(hwc)" << std::endl;
	}
	const Core::EventFolder *digEvents = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
	digEvents->getMessage(_psMoonAlign).generateEvent(hwc);
	hwc.usDelay().wait(); // Wait for bus write.
	PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
	digEvents = 0;

	// See if the MSYNC event was received.
	if (showDebug) {
		using namespace PHX_MP1::SEG0::CPIN;
		for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
			{
				int slot = (*sItr).getSlotId();
				Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
				if (instr) {
					Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
					reg.setRegisterBus( regBus  );
					int data = reg.read(EMSYNC_OP);
					if (((data & EMSYNC_OP_LAST) >> EMSYNC_OP_LAST_OFFSET) == Phoenix::MSYNC_OP_DATA) {
					    std::cout << "MSYNC event received properly in EMSYNC_OP_LAST for slot " << slot << " data = 0x"
								<< std::hex << data << std::dec <<std::endl;
					}
					else {
						std::cout << "EMSYNC_OP for slot " << slot << " was 0x" << std::hex << data
							<< std::dec << ", expected 0x" << std::hex << (Phoenix::MSYNC_OP_DATA << EMSYNC_OP_LAST_OFFSET)
							<< std::dec << std::endl;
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

// Check to see if the Moon Alignment flip-flop is in the right state; i.e.
// are the clocks in the expected phase relationship, before beginning moon
// alignment.  For coarse alignment, the flip-flop should be 1 (high) before
// alignment begins, indicating that the sequencer clock edge "leads" the
// ref50 clock.
// Args:
//   hwc - hardware context is expected to contain a single MP1 board.
// Returns true for ready (FF = 1), false for not ready.
bool MP1SetPeriod::checkMoonCtlMaskStatus(Core::HWContext &hwc)
{
		Core::SlotRsrcIter sItr(hwc.getResource());
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*sItr);

		unsigned data = (reg.read(TGEN_CTL) & TGEN_CTL_MOON_CTL_MSK) >> TGEN_CTL_MOON_CTL_MSK_OFFSET;

		// The tag has either arrived (isSet), or a timeout has occurred (isClear).
		return static_cast<bool>(data);
}

// Check to see if the Moon Alignment phase adjustment loop has completed.
// This is done by asking the status poller to read the PH_ADJ_LOOP_STAT bit
// in the TGEN_CTL register.
// Returns true for busy, false for not busy (alignment complete).
bool MP1SetPeriod::checkTgenBusyStatus(Core::Register &reg, Core::RegisterBus* regBus)
{
	// Iterate by segment (status items are defined for each register bus /
	// segment).
		if (! (*regBus).statusItemExists("TGEN_CTL_PH_ADJ_LOOP_STAT")) {
			// Only MPAT / XPAT segments will have the TGEN_CTL_PH_ADJ_LOOP_STAT status item.
			COSMOS_THROW(Cosmos::OutOfBounds, "TGEN_CTL_PH_ADJ_LOOP_STAT status item expected but not found.", "");
		}
		// Refer to a status item (i.e. object) that looks at the status bit in the
		// CSR.  ADC_BUSY is defined in TornadoBoardSection.cpp (config driver).
		Core::HwStatus::ItemPtr statusItem = (*regBus).getStatusItem("TGEN_CTL_PH_ADJ_LOOP_STAT");

		// Define a tag associated with the CSR bits of interest.  This will be
		// an event tag, where the event is "all bits clear".  The tag mechanism
		// will wait up to 'timeout' usec for the bits to clear.  This will work
		// in regular execution, or in a sequence.
		unsigned int timeout = 1000; // in microseconds
		Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
		tag->append(Core::HwStatus::Event(statusItem, Core::HwStatus::IsClear), timeout);
		// This will wait for each tag (i.e. each slot) sequentially.  I'm not
		// sure how to wait for all slots in parallel.
		reg.waitForTag(tag);

		// The tag has either arrived (isClear), or a timeout has occurred (isSet).
		return statusItem->isSet();
}

// Do the pipe stage alignment only if
//   1) valid calibration data exist for the specified board, and
//   2) the calling code is not part of timing calibration.
//   3) an alignment is not already in progress.
// (1) is required to avoid wasting time finding pipe align values that will
// not work.  (2) is to avoid circular dependencies (or possibly, infinite
// recursion), because pipe alignment depends on certain parts of timing cal,
// and timing cal also calls setPeriod.
// (3) Avoids the situation where a diag pattern with a timing block is
// loaded, then the pattern loader calls rxPipeAlign, which loads a pattern,
// which then calls pipe align again, and infinite recursion would result.
//
// The "valid" cal data test relies on the InstrCal object's concept of
// 'IsValid'.  For details on that, see isValid() in
// /vobs/lc-comp/core/instrument_generic/caldata/CalDataCharacterizer.h
bool MP1SetPeriod::doPipeAlign(Core::HWContext &hwc)
{
	bool isValid = true;
	bool isTcal  = true;
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
			int slot = (*sItr).getSlotId();
			Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
			MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
				LTXC::Core::InstrCal::PREVIOUS_CALMODE));
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);

			isValid &= calData.timing.bitCellVern0.isValid();
			isTcal  &= isCalibrationProgram();
	}  // for sItr

	return (isValid && (!isTcal) && (!isRxPipeAlignment())
 	        && (!isTxPipeAlignment()) && (!isChecking2Ui()));
}

// This checks all of the status bits defined in the CLOCK_STATUS status
// poller item; see MP1Module.cpp for the definition of which bits are
// included.  In normal operation, all of the status bits should be locked.
// The caller should indicate (in a comment) which specific status bit(s) it
// is interested in.
void MP1SetPeriod::pollClockStatus(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		reg.setResource(sItr.getFirstResourceItem());
		int timeout=1000;
		while (timeout > 0) {
			Core::HwStatus::ItemPtr clock_status(reg.getStatusItem("CLOCK_STATUS"));
			if (clock_status->isSet()) {
				// If all of the clock status (lock) bits are set, break out of while loop
				break;
			}
			Cosmos::MicroSecDelay::wait(100);
			--timeout;
		}
		if (timeout == 0) {
			std::ostringstream detail;
			detail << (*sItr).getSlotId() << ".";
			COSMOS_THROW(Cosmos::OutOfBounds, "Timeout waiting for CLOCK_STATUS item for slot",
				detail.str());
		}
	}  // for sItr
}

// Set the TX clock divide by 16 mode.  This allows use of un-aligned TX
// phasers while aligning the RX path.
void MP1SetPeriod::setTxClockDivider(Core::HWContext &hwc, unsigned rate)
{
	unsigned const seg1 = 1;
	// Per the LMK01000 data sheet, programmed value = 1/2 desired divider ratio.
	rate = rate / 2;
	if (rate > 511) {
		std::ostringstream detail;
		detail << rate << ".";
		COSMOS_THROW(Cosmos::OutOfBounds, "Illegal clock divider ratio:  ", detail.str());
	}
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		if (instr) {
			// Set current registerbus for non-resource (global) registers.
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
			reg.setRegisterBus(regBus);
			// Write to LMK clock divider.  Set MUX=1 and DIV="rate" for R2 (TX clock).
			// See LMK01000 data sheet for details.
			unsigned int data(0);
			if (rate < 1) {
				// Turn off clock divider (1:1 ratio).
				data |= (0 << LMK01000_CLKOUT_MUX_OFFSET) ;
			}
			else {
				// Turn on clock divider with the specified divider ratio.
				data |= (1 << LMK01000_CLKOUT_MUX_OFFSET) | (rate << LMK01000_CLKOUT_DIV_OFFSET);
			}
			// Enable always, whether dividing or not.
			data |= (1 << LMK01000_CLKOUT_EN_OFFSET);
			unsigned addr = (2 << RATE_CLKDIV_ADR_OFFSET);  // left bank TX clock
			reg.write(RATE_CLKDIV, (data | addr));
			if (rate >= 1) {
				reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);
			}
			if (!hwc.isSimMode()){
				// Looking for SEQCLK_LOCK
				pollClockStatus(hwc);
			}
			hwc.usDelay() |= reg.getTag(10*2).get();
			if (showDebug) {
				std::cout << "Set RATE_CLKDIV for slot " << slot << " to 0x"
					<< std::hex << (data|addr) << std::dec << std::endl;
			}
			addr = (1 << RATE_CLKDIV_ADR_OFFSET);  // right bank TX clock
			reg.write(RATE_CLKDIV, (data | addr));
			// Re-sync the LMK device after changing clock divider, per the data sheet.
			if (rate >= 1) {
				reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);
			}
			if (!hwc.isSimMode()){
				// Looking for SEQCLK_LOCK
				pollClockStatus(hwc);
			}
			hwc.usDelay() |= reg.getTag(10*2).get();
			if (showDebug) {
				std::cout << "Set RATE_CLKDIV for slot " << slot << " to 0x"
					<< std::hex << (data|addr) << std::dec << std::endl;
			}
		}
	}  // for sItr
	hwc.usDelay().wait();  // wait for delay to complete

	return;
}

// Save the contents of TX_T0_OFFSET_PE prior to RX pipe alignment, and restore
// previous values after TX alignment.
// Args:
//   hwc         - current testerbus hardware context
void MP1SetPeriod::TxT0_OffsetPe::save(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	txT0_OffsetPeData.clear();
	Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		for (Core::RsrcItemIter pItr(*sItr); !pItr.atEnd(); ++pItr) {
			reg.setResource(*pItr);
			unsigned data = reg.read(TX_T0_OFFSET_PE);
			int const rNum = (*pItr).getFirstResourceItem().getRsrcNum();
			txT0_OffsetPeData[rNum] = data;
		}  // for pItr
	}  // for sItr
}

// restore expects the SAME HARDWARE CONTEXT that was passed to save.  Slot
// and channel locations are not explicitly saved.  If the hwc does not match,
// the result will be chaos.  See save() for additional comments.
void MP1SetPeriod::TxT0_OffsetPe::restore(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
  for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		for (Core::RsrcItemIter pItr(*sItr); !pItr.atEnd(); ++pItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *pItr);
			Core::Register &reg(hwc.getRegister());
			reg.setResource(hwc.getResource());
			int const rNum = (*pItr).getFirstResourceItem().getRsrcNum();
			if (txT0_OffsetPeData.find(rNum) == txT0_OffsetPeData.end()) {
				std::ostringstream detail;
				detail << __func__ << " slot " << pItr.getSlotId()
					<< " chan " << pItr.getInstrRelativeId()
					<< " resourceNum " << rNum;
				COSMOS_THROW(Cosmos::OutOfBounds,
					"ERROR:  restore resource mismatch: ", detail.str());
			}

			unsigned data = (txT0_OffsetPeData[rNum] << TX_T0_OFFSET_PE_VAL_OFFSET) & TX_T0_OFFSET_PE_VAL;
			if (showDebug) {
				int slot = (*pItr).getSlotId();
				int chan = (*pItr).getInstrRelativeId();
				cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan;
				cout << std::hex;
				cout << " Restore TX_T0_OFFSET_PE = " << data;
				cout << std::dec << endl;
			}
			reg.write(TX_T0_OFFSET_PE,  data);
		}  // for pItr
	}  // for sItr
}


// This nested class is part of MP1SetPeriod, and not part of MP1BoardCalData,
// because the hardware access methods should be called only as part of
// SetPeriod, not as part of regular cal data loading.
// Args:
//   hwc - current testerbus hardware context.  The caller must iterate to a
//   single slot / segment before calling.
void MP1SetPeriod::RxT0_OffsetCm::writeDefaultsToHw(Core::HWContext &hwc)
{
	if (showDebug) {
		std::cout << __PRETTY_FUNCTION__ << std::endl;
	}

	static unsigned int regValue(RxT0_OffsetCmDefault & RX_T0_OFFSET_CM_VAL);

	Core::Register &reg(hwc.getRegister());
	{
		// RX_T0_OFFSET_CM is one per board.  TODO:  use setRegisterBus here.
		Core::Resource r(hwc.getResource());
		Core::HWContext::ResourcePusher pushit(hwc, r);
		reg.setResource(r);
		reg.write(RX_T0_OFFSET_CM, regValue);
	}
}

// Save the contents of ST_LAT_DLY prior to RX pipe alignment, and restore
// previous values after TX alignment.  This register is one per board.
// Args:
//   hwc         - current testerbus hardware context
void MP1SetPeriod::StartLatDelay::save(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	StartLatDelayData.clear();
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());
		unsigned data = reg.read(ST_LAT_DLY);
		int const resourceNum = (*sItr).getFirstResourceItem().getRsrcNum();
		StartLatDelayData[resourceNum] = (data);
	}  // for sItr
}

// restore() expects the SAME HARDWARE CONTEXT that was passed to save().
// Slot and channel locations are not explicitly saved.  If the hwc does not
// match, the result will be chaos.  See save() for additional comments.
void MP1SetPeriod::StartLatDelay::restore(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());
		int const rNum = (*sItr).getFirstResourceItem().getRsrcNum();
		if (StartLatDelayData.find(rNum) == StartLatDelayData.end()) {
			std::ostringstream detail;
			detail << __func__ << " slot " << sItr.getSlotId()
				<< " resourceNum " << rNum;
			COSMOS_THROW(Cosmos::OutOfBounds,
				"ERROR:  restore resource mismatch: ", detail.str());
		}

		unsigned data = (StartLatDelayData[rNum] << ST_LAT_DLY_VAL_OFFSET) & ST_LAT_DLY_VAL;
		if (showDebug) {
			int slot = (*sItr).getSlotId();
			cout << std::hex;
			cout << "Slot " << setw(2) << slot;
			cout << " Restore ST_LAT_DLY = " << data;
			cout << std::dec << endl;
		}
		reg.write(ST_LAT_DLY,  data);
	}  // for sItr
}

// Write default values (i.e. clear) to hardware for ST_LAT_DLY.
void MP1SetPeriod::StartLatDelay::writeDefaultsToHw(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	unsigned i=0;
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());

		unsigned data = startLatDelayDefault;
		if (showDebug) {
			int slot = (*sItr).getSlotId();
			cout << std::hex;
			cout << "Slot " << setw(2) << slot;
			cout << " write ST_LAT_DLY = " << data;
			cout << std::dec << endl;
		}
		reg.write(ST_LAT_DLY,  data);
		++i;
	}  // for sItr
}

// This nested class is part of MP1SetPeriod, and not part of MP1BoardCalData,
// because the hardware access methods should be called only as part of
// SetPeriod, not as part of regular cal data loading.  The default values
// differ from those for ordinary cal usage.
void MP1SetPeriod::TxPort2PortDeskew::writeDefaultsToHw(Core::HWContext &hwc)
{
	if (showDebug) {
		std::cout << __PRETTY_FUNCTION__ << std::endl;
	}

	static unsigned int regValue((TxPort2PortDeskewDefault & TX_PORT2PORT_DESKEW_VAL) << TX_PORT2PORT_DESKEW_VAL_OFFSET);

	Core::Register &reg(hwc.getRegister());
	// This iterator will visit 2 pins (69 and 81) which are not defined for
	// TX_PORT2PORT_DESKEW, but it's a no-op.
	for (MP1::MP1GroupRsrcIter r(hwc.getResource(), MP1::txIter); !r.atEnd(); ++r)
	{
			Core::HWContext::ResourcePusher pushit(hwc, (*r));
			reg.setResource((*r));
			reg.write(TX_PORT2PORT_DESKEW, regValue);
	}
}




// Enable / Disable the KAP bank in IOset memory.  IO Set 511 (which is in the
// KAP bank) is reserved for use by pipe stage alignment.  The pipe alignment
// pattern file specifies IO set 511, but diag pattern loader does not set the
// override bit in IOS_MAP_P.  That's done here.
// Args:
//   hwc    - current testerbus hardware context
//   enable - true == enable, false == disable
void MP1SetPeriod::enableKapIosBank(Core::HWContext &hwc, bool enable)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			Core::Register &reg(hwc.getRegister());
			reg.setResource(*sItr);
			unsigned bit = 0;
			if (enable) {
				bit = 1;
			}
			unsigned const data = IOS_MAP_P_KAP_IOS_BANK_EN_WE |
				(bit << IOS_MAP_P_KAP_IOS_BANK_EN_OFFSET);
			reg.write(IOS_MAP_P, data);
	}  // for sItr

	return;
}

// Save the contents of RX_T0_OFFSET_PE prior to RX pipe alignment, and restore
// previous values after TX alignment.
// Args:
//   hwc         - current testerbus hardware context
void MP1SetPeriod::RxT0_OffsetPe::save(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	rxT0_OffsetPeData.clear();
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		// PortRsrcIter is appropriate here:  RX_T0_OFFSET_PE is one per PEIC.
		for (PortRsrcIter pItr(*sItr); !pItr.atEnd(); ++pItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *pItr);
			Core::Register &reg(hwc.getRegister());
			reg.setResource(hwc.getResource());
			unsigned data = reg.read(RX_T0_OFFSET_PE);
			int const rNum = (*pItr).getFirstResourceItem().getRsrcNum();
			rxT0_OffsetPeData[rNum] = (data);
		}  // for pItr
	}  // for sItr
}

// restore expects the SAME HARDWARE CONTEXT that was passed to save.  Slot
// and channel locations are not explicitly saved.  If the hwc does not match,
// the result will be chaos.  See save() for additional comments.
void MP1SetPeriod::RxT0_OffsetPe::restore(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		// PortRsrcIter is appropriate here:  RX_T0_OFFSET_PE is one per PEIC.
		for (PortRsrcIter pItr(*sItr); !pItr.atEnd(); ++pItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *pItr);
			Core::Register &reg(hwc.getRegister());
			reg.setResource(hwc.getResource());
			int const rNum = (*pItr).getFirstResourceItem().getRsrcNum();
			if (rxT0_OffsetPeData.find(rNum) == rxT0_OffsetPeData.end()) {
				std::ostringstream detail;
				detail << __func__ << " slot " << pItr.getSlotId()
					<< " chan " << pItr.getInstrRelativeId()
					<< " resourceNum " << rNum;
				COSMOS_THROW(Cosmos::OutOfBounds,
					"ERROR:  restore resource mismatch: ", detail.str());
			}

			unsigned data = (rxT0_OffsetPeData[rNum] << RX_T0_OFFSET_PE_VAL_OFFSET) & RX_T0_OFFSET_PE_VAL;
			if (showDebug) {
				int slot = (*pItr).getSlotId();
				int chan = pItr.getInstrRelativeId();
				cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan;
				cout << std::hex;
				cout << " Restore RX_T0_OFFSET_PE = " << data;
				cout << std::dec << endl;
			}
			reg.write(RX_T0_OFFSET_PE,  data);
		}  // for pItr
	}  // for sItr
}

// Write default values (i.e. clear) to hardware for RX_T0_OFFSET_PE.
void MP1SetPeriod::RxT0_OffsetPe::writeDefaultsToHw(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	unsigned i=0;
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		// PortRsrcIter is appropriate here:  RX_T0_OFFSET_PE is one per PEIC.
		for (PortRsrcIter pItr(*sItr); !pItr.atEnd(); ++pItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *pItr);
			Core::Register &reg(hwc.getRegister());
			reg.setResource(hwc.getResource());

			unsigned data = RxT0_OffsetDefault;
			if (showDebug) {
				int slot = (*pItr).getSlotId();
				int chan = pItr.getInstrRelativeId();
				cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan;
				cout << std::hex;
				cout << " write RX_T0_OFFSET_PE = " << data;
				cout << std::dec << endl;
			}
			reg.write(RX_T0_OFFSET_PE,  data);
			++i;
		}  // for pItr
	}  // for sItr
}


// Read the current RX_T0_OFFSET_PE value, and add that value to the data
// align cal value from Pipe Stage calibration.  Write the result to
// TX_T0_OFFSET_PE.
// Args:
//   hwc    - current testerbus hardware context
//   freq   - cal values are interpolated based on DUT data frequency (1/period)
void MP1SetPeriod::LoadTxT0_OffsetPe(Core::HWContext &hwc,
	double freq)
{
	Core::Register &reg(hwc.getRegister());

	int freqIdx1=0, freqIdx2=0;
	double const TX_TO_OFFSET_LSB = FTW_LSB * PSEC;
	double const period = 1.0/freq;

	// Iterate over all selected pins
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));

		// Compensate the value in TX_T0_OFFSET_PE with the value from
		// RX_T0_OFFSET_CM (per board) and RX_T0_OFFSET_PE per port.  The RX_T0_OFFSET_CM 
		// value itself is adjusted for period (to maintain alignment with other
		// digital instruments).  RX_T0_OFFSET_CM is used in Compare align to set
		// the starting point for the search.
		reg.setResource(*sItr);
		int creepCal = static_cast<int>(calData.timing.driveCreepFactor.getElement().getD());
//		cout << "MP1SetPeriod::LoadTxT0_OffsetPe TX CREEP FACTOR = " << creepCal << endl;

		int rxT0_OffsetVal_CM = (reg.read(RX_T0_OFFSET_CM) & RX_T0_OFFSET_CM_VAL) >> RX_T0_OFFSET_CM_VAL_OFFSET;
		int rxT0_OffsetVal_CM_cal = (static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.rxT0OffsetCm.getElement().getD())) & RX_T0_OFFSET_CM_VAL);

                int txCreepDiff = (creepCal - mp_START_EDGE_CREEP_FACTOR);
		int rxCreep(mp_RX_CREEP_FACTOR - txCreepDiff);
//		cout << "MP1SetPeriod::LoadTxT0_OffsetPe RX CREEP FACTOR = " << rxCreep << endl;

		rxT0_OffsetVal_CM_cal += (rxCreep * (MAX_UI_PERIOD - period)) / (FTW_LSB * PSEC);
		rxT0_OffsetVal_CM -= rxT0_OffsetVal_CM_cal;

		// MP1GroupRsrcIter is not quite correct here:  it iterates over 2 ports
		// that are not defined for TX_T0_OFFSET_PE (69, 81).
		// TODO:  Define another port iterator class in support_lib/mp_digital/helpers.
		for (MP1::MP1GroupRsrcIter rItr(*sItr, MP1::txIter); !rItr.atEnd(); ++rItr) {
			int const chan = (*rItr).getInstrRelativeId();
			int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
			if ((chan == 69) || (chan == 81))
				continue;

			// Get the Data Align cal value from the cal data object.  Choose the two
			// calibrated frequencies that bracket the desired test frequency.
			int data1(0), data2(0);
			int freqIdx1(0), freqIdx2(0);
			double delta_x(0.0);
			int modChan = chan % MAX_CHANNELS_PER_PORT_MP1;
			calData.interpolate(freq, freqIdx1, freqIdx2, delta_x);

			if (modChan == 0) {
				data1 = (calData.timing.pipeStageAlign.txDataAlign.getElement()[freqIdx1][portNum].getI() & TX_T0_OFFSET_PE_VAL);
				data2 = (calData.timing.pipeStageAlign.txDataAlign.getElement()[freqIdx2][portNum].getI() & TX_T0_OFFSET_PE_VAL);
			}
			else if (modChan == 10) {
				data1 = (calData.timing.pipeStageAlign.atxDataAlign.getElement()[freqIdx1][portNum].getI() & TX_T0_OFFSET_PE_VAL);
				data2 = (calData.timing.pipeStageAlign.atxDataAlign.getElement()[freqIdx2][portNum].getI() & TX_T0_OFFSET_PE_VAL);
			}
			else {
				// we don't handle channels other than 0 and 10 (per port)
				continue;
			}
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(*rItr);  //Set reg to current resource
			int const resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
			oneUiShiftFlag[resourceNum] = 0;

			int rxT0_OffsetVal = (reg.read(RX_T0_OFFSET_PE) & RX_T0_OFFSET_PE_VAL) >> RX_T0_OFFSET_PE_VAL_OFFSET;

			// Interpolate between calibrated frequencies.
			int data = (rint((delta_x * (data2 - data1))) + data1);
			// Add 40% UI delay at the target frequency.  This moves the clock from
			// the cal point (which is the edge of the transition region found) to
			// the approximate center of the region.
			data += ((1.0/freq) / (TX_TO_OFFSET_LSB)) * 0.4;

			if (data < 0) {
				std::ostringstream detail;
				detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
				COSMOS_THROW(Cosmos::OutOfBounds,
					"ERROR:  Cal data interpolation failed: ", detail.str());
			}
			// If the RX Clock invert bit is set, add an additional 1/2 UI to the data
			// align cal value.
			unsigned const halfUiMode = (reg.read(PE_RX_PHASE_SHIFT) & PE_RX_PHASE_SHIFT_HALFUI) >> PE_RX_PHASE_SHIFT_HALFUI_OFFSET;
			double const ui = getUi(reg);
			if (halfUiMode) {
				data += rint((0.5 * ui) / (TX_TO_OFFSET_LSB));
			}
			unsigned txT0_OffsetPeVal = 0;
			txT0_OffsetPeVal += rxT0_OffsetVal;
			txT0_OffsetPeVal += rxT0_OffsetVal_CM;
			txT0_OffsetPeVal += data;

			// Adjust for fixture cal values
		  int tx_p2p_deskew_cal = 0;
			int rx_p2p_deskew_cal = 0;
			int drvPortNum = portNum * 2;
			if (modChan == 0) {
					tx_p2p_deskew_cal = static_cast<int>(calData.timing.deskew.drivePort.getElement()[drvPortNum].getD());     // tx
					rx_p2p_deskew_cal = static_cast<int>(calData.timing.deskew.comparePort.getElement()[portNum].getD());       // rx
			}
			else if (modChan == 10) {
					tx_p2p_deskew_cal = static_cast<int>(calData.timing.deskew.drivePort.getElement()[drvPortNum + 1].getD()); // atx
					rx_p2p_deskew_cal = static_cast<int>(calData.timing.deskew.comparePort.getElement()[portNum].getD());       // rx
			}
			else {
					// we don't handle channels other than 0 and 10 (per port)
					std::ostringstream detail;
					detail << __PRETTY_FUNCTION__ << " slot " << (*rItr).getSlotId() << " chan " << chan;
					COSMOS_THROW(Cosmos::OutOfBounds,
											 "ERROR:  Requested cal data for unexpected channel: ", detail.str());
			}

			int tx_p2p_deskew_value = (reg.read(TX_PORT2PORT_DESKEW) & TX_PORT2PORT_DESKEW_VAL) >> TX_PORT2PORT_DESKEW_VAL_OFFSET;
			int rx_p2p_deskew_value = (reg.read(RX_PORT2PORT_DESKEW) & RX_PORT2PORT_DESKEW_VAL) >> RX_PORT2PORT_DESKEW_VAL_OFFSET;
			int fix_cal_adjust = ((tx_p2p_deskew_cal - tx_p2p_deskew_value) + (rx_p2p_deskew_value - rx_p2p_deskew_cal));
			if (showDebug) {
				cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan 
						 << " fixture cal adjust for TX_T0_OFFSET_PE = " << fix_cal_adjust << endl;
			}
			txT0_OffsetPeVal += fix_cal_adjust;

			// If the sum exceeds the range of TX_T0_OFFSET_PE, reduce the value by
			// multiples of 1 UI, until it is within range, and save a count for later
			// compensation.
			unsigned const TX_T0_OFFSET_PE_MAXVAL = 8191;   // 10 nsec - 1 lsb
			if (txT0_OffsetPeVal > TX_T0_OFFSET_PE_MAXVAL) {
				txT0_OffsetPeVal -= rint(ui / (FTW_LSB * PSEC));
				oneUiShiftFlag[resourceNum] += 1;
				if (showDebug) {
					cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan 
							 << " decrement TX_T0_OFFSET_PE value by 1 UI. " << endl;
				}

			}
			reg.write(TX_T0_OFFSET_PE, txT0_OffsetPeVal);

			if (showDebug) {
				cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan 
						 << " write TX_T0_OFFSET_PE to value " << setw(4) << dec
						 << txT0_OffsetPeVal << endl;
			}

		}  // rItr loop
	}  // sItr loop
}

// Read the current RX_T0_OFFSET_PE value, and add that value to the data
// align cal value from Pipe Stage calibration.  Write the result to
// TX_T0_OFFSET_PE.
// Args:
//   hwc    - current testerbus hardware context
//   freq   - cal values are interpolated based on DUT data frequency (1/period)
void MP1SetPeriod::LoadTxT0_OffsetPeFor2UiSlip(Core::HWContext &hwc,
	double freq)
{
	LoadTxT0_OffsetPe(hwc, freq);
}

// Args:
//   hwc     - current testerbus hardware context
//   freq    - cal values are chosen based on DUT data frequency (1/period)
//   caldata - reference to the cal data structure.
void MP1SetPeriod::TxClockDivOs::writeAlignDataToHw(Core::HWContext &hwc,
	double freq, MP1::MP1BoardCalData const &calData)
{
  Core::Register &reg(hwc.getRegister());
	// Iterate over all selected pins for current board
	// This is not quite the right iterator:  TX_CLK_DIV_OS does not have port
	// pins 69 and 81.
	// TODO:  derive a NestedRsrcIter class for TX_CLK_DIV_OS and
	// TX_T0_OFFSET_PE.
	for (MP1::MP1GroupRsrcIter rsrcItr(hwc.getResource(), MP1::txIter); !rsrcItr.atEnd(); ++rsrcItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *rsrcItr);
		reg.setResource(*rsrcItr);  //Set reg to current resource
		int chan = (*rsrcItr).getInstrRelativeId();
		int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
		if ((chan == 69) || (chan == 81))
			continue;

		// Choose the two calibrated frequencies that bracket the desired test
		// frequency.
		int data1(0), data2(0);
		int freqIdx1=0, freqIdx2=0;
		double delta_x;
		calData.interpolate(freq, freqIdx1, freqIdx2, delta_x);

		if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0) {
			// The MP1BoardCalData class calls the element txPhaseAlign.  It is
			// called TX Clock Align pretty much everywhere else.
			data1 = (static_cast<int>(calData.timing.pipeStageAlign. txPhaseAlign.getElement()[freqIdx1][portNum].getD()) & TX_CLK_DIV_OS_VAL);
			data2 = (static_cast<int>(calData.timing.pipeStageAlign. txPhaseAlign.getElement()[freqIdx2][portNum].getD()) & TX_CLK_DIV_OS_VAL);
		}
		else if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10) {
			data1 = (static_cast<int>(calData.timing.pipeStageAlign.atxPhaseAlign.getElement()[freqIdx1][portNum].getD()) & TX_CLK_DIV_OS_VAL);
			data2 = (static_cast<int>(calData.timing.pipeStageAlign.atxPhaseAlign.getElement()[freqIdx2][portNum].getD()) & TX_CLK_DIV_OS_VAL);
		}
		else {
			// don't program channels other than 0 and 10 (per port)
			// Should not get here if using MP1GroupRsrcIter 
			continue;
		}

		int divOsDat = 0;
		// Because TX clock is divided during RX alignment (i.e. clock divider is
		// now in the path), subtract an amount to compensate for the delay of the
		// clock divider, which is obtained during clock divider cal.
		if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0)
		    divOsDat = (static_cast<int>(calData.timing.clockDivOffset.tx.getElement()[portNum].getD()) & TX_CLK_DIV_OS_VAL);
		else
		    divOsDat = (static_cast<int>(calData.timing.clockDivOffset.atx.getElement()[portNum].getD()) & TX_CLK_DIV_OS_VAL);

		// Interpolate between calibrated frequencies, and adjust for (ordinary)
		// clock divider offset.
		int data = (rint((delta_x * (data2 - data1))) + data1) - divOsDat;
		if (data < 0) {
			data = 0;
		}
		reg.write(TX_CLK_DIV_OS, data);
		if (showDebug) {
			int slot = (*rsrcItr).getSlotId();
			std::cout << "  wr TX_CLK_DIV_OS slot " << setw(2) << slot << " chan " << setw(2) << chan << " delta_x @ " << delta_x
				  << " data = " << data << std::endl;
		}
	}  //rsrc loop
}

// Write default data (zero) to the TX_CLK_DIV_OS register.
// Args:
//   hwc     - current testerbus hardware context
//   freq    - cal values are chosen based on DUT data frequency (1/period)
//   caldata - reference to the cal data structure.
void MP1SetPeriod::TxClockDivOs::writeDefaultsToHw(Core::HWContext &hwc)
{
  Core::Register &reg(hwc.getRegister());
	// Iterate over all selected pins for current board
	// This is not quite the right iterator:  TX_CLK_DIV_OS does not have port
	// pins 69 and 81.
	// TODO:  derive a NestedRsrcIter class for TX_CLK_DIV_OS and
	// TX_T0_OFFSET_PE.
	for (MP1::MP1GroupRsrcIter rsrcItr(hwc.getResource(), MP1::txIter); !rsrcItr.atEnd(); ++rsrcItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *rsrcItr);
		int const chan = (*rsrcItr).getInstrRelativeId();
		if ((chan == 69) || (chan == 81))
			continue;
		reg.setResource(*rsrcItr);  //Set reg to current resource

		int const data = 0;
		reg.write(TX_CLK_DIV_OS, data);
		if (showDebug) {
			int slot = (*rsrcItr).getSlotId();
			int chan = (*rsrcItr).getInstrRelativeId();
			std::cout << "  wr TX_CLK_DIV_OS slot " << setw(2) << slot << " chan " << setw(2) << chan
				  << " data = " << data << std::endl;
		}
	}  //rsrc loop
}

// Get the TX_CLK_DIV_OS value from pipe phase calibration.  Interpolate it
// for the target frequency, scale it for the actual bit weight measured
// during calibration, and return it to the caller.  Do not program hardware
// at this time.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
//   freq    - cal values are chosen based on DUT data frequency (1/period)
//   caldata - reference to the cal data structure.
// Returns:
//   Clock vernier offset value, scaled to 1.22 psec LSB
int MP1SetPeriod::getTxClkDlyOsAtCalTime(Core::HWContext &hwc,
	double freq, MP1::MP1BoardCalData const &calData)
{
	Core::Register &reg(hwc.getRegister());
	// Iterate over a single pin
	Core::RsrcItemIter rItr(hwc.getResource());
	Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	reg.setResource(*rItr);  //Set reg to current resource
	int const slot = (*rItr).getSlotId();
	int       chan = (*rItr).getInstrRelativeId();
	int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	// SPR 170356:  channels 69 and 81 are special for PE_TX_BIT_SHIFT, but
	// not for TX_CLK_DLY_OS.  Map those channels to the correct "ordinary" tx
	// port.
	if (chan == 69)
		chan = 60;
	if (chan == 81)
		chan = 72;

	// Choose the two calibrated frequencies that bracket the desired test
	// frequency.
	int data1(0), data2(0);
	int freqIdx1=0, freqIdx2=0;
	double delta_x;
	calData.interpolate(freq, freqIdx1, freqIdx2, delta_x);

	if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0) {
		// The MP1BoardCalData class calls the element txPhaseAlign.  It is
		// called TX Clock Align pretty much everywhere else.
		data1 = (static_cast<int>(calData.timing.pipeStageAlign. txPhaseAlign.getElement()[freqIdx1][portNum].getD()));
		data2 = (static_cast<int>(calData.timing.pipeStageAlign. txPhaseAlign.getElement()[freqIdx2][portNum].getD()));
	}
	else if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10) {
		data1 = (static_cast<int>(calData.timing.pipeStageAlign.atxPhaseAlign.getElement()[freqIdx1][portNum].getD()));
		data2 = (static_cast<int>(calData.timing.pipeStageAlign.atxPhaseAlign.getElement()[freqIdx2][portNum].getD()));
	}
	else {
		// we don't handle channels other than 0 and 10 (per port)
		std::ostringstream detail;
		detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
		COSMOS_THROW(Cosmos::OutOfBounds,
			"ERROR:  Requested cal data for unexpected channel: ", detail.str());
	}

	// Interpolate between calibrated frequencies.
	int data = (rint((delta_x * (data2 - data1))) + data1);
	// Scale for actual LSB bit weight measured during calibration.
	double bitWeight=0.0;
	if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0)
		bitWeight = (static_cast<double>(calData.timing.clockVernier. tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
	else
		bitWeight = (static_cast<double>(calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));

	// Convert the TX_CLK_DIV_OS data from sequencer period to 1.22 psec ticks.
	// Then adjust for actual scaling of the clock divider.
	double floatData = 4 * (data * bitWeight / (POW_LSB * PSEC));
	if (floatData < 0) {
		std::ostringstream detail;
		detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
		COSMOS_THROW(Cosmos::OutOfBounds,
			"ERROR:  saved TX_CLK_DLY_OS value < 0: ", detail.str());
	}
	data = rint(floatData);

	if (showDebug) {
		cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan 
		     << " cal time TX_CLK_DLY_OS value = " << setw(8) << data
			   << endl;
	}
	return data;
}

// Get the RX_CLK_DLY_OS value from pipe phase calibration (not
// frequency-dependent).  Do not program hardware at this time.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
//   caldata - reference to the cal data structure.
// Returns:
//   RX_CLK_DLY_OS from cal file, LSB = ~~ 1.22 psec
int MP1SetPeriod::getRxClkDlyOsAtCalTime(Core::HWContext &hwc,
	MP1::MP1BoardCalData const &calData)
{
	Core::Register &reg(hwc.getRegister());
	// Iterate over the one selected pin
	Core::RsrcItemIter rItr(hwc.getResource());
	Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	reg.setResource(*rItr);  //Set reg to current resource
	int const slot = (*rItr).getSlotId();
	int       chan = (*rItr).getInstrRelativeId();
	int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	// SPR 170356:  channels 69 and 81 are special for PE_TX_BIT_SHIFT, but
	// not for RX_CLK_DLY_OS.  Map those channels to the correct "ordinary" rx
	// port.
	if (chan == 69)
		chan = 60;
	if (chan == 81)
		chan = 72;

	// There is only one RX_CLK_DLY_OS per PE.  Both channels 0 and 10 (port
	// relative) can use the same cal value.
	int data = 0;
	if (((chan % MAX_CHANNELS_PER_PORT_MP1) == 0) || ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10)) {
		data = (static_cast<int>(calData.timing.pipeStageAlign.txRxClkDlyOs.getElement()[portNum].getD()));
	}
	else {
		// we don't handle channels other than 0 and 10 (per port)
		std::ostringstream detail;
		detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
		COSMOS_THROW(Cosmos::OutOfBounds,
			"ERROR:  Unexpected channel requested: ", detail.str());
	}

	// Scale for actual LSB bit weight measured during calibration.
	double bitWeight=0.0;
	bitWeight = (static_cast<double>(calData.timing.clockVernier.rx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));

	// Convert the TX_CLK_DIV_OS data from sequencer period to 1.22 psec ticks.
	// Then adjust for actual scaling of the clock divider.
	double floatData = 4 * (data * bitWeight / (POW_LSB * PSEC));
	if (floatData < 0) {
		std::ostringstream detail;
		detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
		COSMOS_THROW(Cosmos::OutOfBounds,
			"ERROR:  saved RX_CLK_DLY_OS value < 0: ", detail.str());
	}
	data = rint(floatData);

	if (showDebug) {
		cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
		     << " Saved RX_CLK_DLY_OS data = " << setw(8) << data << endl;
	}
	return data;
}

// Get the current TX_CLK_DLY_OS from hardware, and adjust it for the
// calibrated bit-weight.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
// Returns:
//   TX_CLK_DLY_OS value, LSB = ~~ 1.22 psec
int MP1SetPeriod::getTxClkDlyOs(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData)
{
	Core::Register &reg(hwc.getRegister());
	// Iterate over the one selected pin
	Core::RsrcItemIter rItr(hwc.getResource());
	Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	reg.setResource(*rItr);  //Set reg to current resource
	int const slot = (*rItr).getSlotId();
	int       chan = (*rItr).getInstrRelativeId();
	int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	// SPR 170356:  channels 69 and 81 are special for PE_TX_BIT_SHIFT, but
	// not for TX_CLK_DLY_OS.  Map those channels to the correct "ordinary" tx
	// port.
	if (chan == 69)
		chan = 60;
	if (chan == 81)
		chan = 72;

	int data = (reg.read(TX_CLK_DLY_OS) & TX_CLK_DLY_OS_ACT) >> TX_CLK_DLY_OS_ACT_OFFSET;

	// Scale for actual LSB bit weight measured during calibration.
	double bitWeight=0.0;
	if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0)
		bitWeight = (static_cast<double>(calData.timing.clockVernier. tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
	else if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10)
		bitWeight = (static_cast<double>(calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
	else {
		// we don't handle channels other than 0 and 10 (per port)
		std::ostringstream detail;
		detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
		COSMOS_THROW(Cosmos::OutOfBounds,
			"ERROR:  Unexpected channel requested: ", detail.str());
	}

	// Convert the TX_CLK_DIV_OS data from sequencer period to 1.22 psec.  Then
	// adjust for actual scaling of the clock divider.
	double floatData = 4 * (data * bitWeight / (POW_LSB * PSEC));
	data = rint(floatData);
	if (showDebug) {
		cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
		     << " Current TX_CLK_DLY_OS data, adjusted for bit weight = " << setw(8) << data
			   << endl;
	}
	return data;
}

// Get the current RX_CLK_DLY_OS from hardware, and adjust it for the
// calibrated bit-weight.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
// Returns:
//   RX_CLK_DLY_OS value, LSB = ~~ 1.22 psec
int MP1SetPeriod::getRxClkDlyOs(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData)
{
  Core::Register &reg(hwc.getRegister());
	// Iterate over all selected pins for current board
	Core::RsrcItemIter rItr(hwc.getResource());
	Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	reg.setResource(*rItr);  //Set reg to current resource
	int const slot = (*rItr).getSlotId();
	int       chan = (*rItr).getInstrRelativeId();
	int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	// SPR 170356:  channels 69 and 81 are special for PE_TX_BIT_SHIFT, but
	// not for RX_CLK_DLY_OS.  Map those channels to the correct "ordinary" rx
	// port.
	if (chan == 69)
		chan = 60;
	if (chan == 81)
		chan = 72;

	// There is only one RX_CLK_DLY_OS per PE.  Both channels 0 and 10 (port
	// relative) can use the same cal value.
	int data = (reg.read(RX_CLK_DLY_OS) & RX_CLK_DLY_OS_ACT) >> RX_CLK_DLY_OS_ACT_OFFSET;

	// Scale for actual LSB bit weight measured during calibration.
	double bitWeight=0.0;
	bitWeight = (static_cast<double>(calData.timing.clockVernier.rx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));

	// Convert to 1.22 psec LSB scaling, as used in TX_T0_OFFSET_PE.  Then
	// adjust for actual scaling of the clock divider.
	double floatData = 4 * (data * bitWeight / (POW_LSB * PSEC));
	data = rint(floatData);
	if (showDebug) {
		cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
		     << " Current RX_CLK_DLY_OS data, adjusted for bit weight = " << setw(8) << data
				 << endl;
	}
	return data;
}

// Load RXCK/TXCK cal values for the given frequency into TX_CLK_DIV_OS. 
// Args:
//   hwc   - current testerbus hardware context
//   freq  - cal values are chosen based on DUT data frequency (1/period)
//   action - load zeroes, regular cal data, or Rx/Tx clock data into hardware.
void MP1SetPeriod::LoadTxClkDivOs(Core::HWContext &hwc,
	double const freq, MP1::loadAction action)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*sItr);

		switch (action) {
		case MP1::clearCalData:
			// Not the same defaults as MP1BoardCalData:  we need to put zeroes in
			// the register.
			_txClockDivOs.writeDefaultsToHw(hwc);
			break;
		case MP1::loadRxTxClockAlign:
			_txClockDivOs.writeAlignDataToHw(hwc, freq, calData);
			break;
		case MP1::restoreTxClkDivOs:
			calData.timing.clockDivOffset. tx.writeDataToHw(hwc);
			calData.timing.clockDivOffset.atx.writeDataToHw(hwc);
			break;
		};
	}  // for sItr
	return;
}


// Load RXCK/TXCK cal values for the given frequency into TX_PORT2PORT_DESKEW. 
// Args:
//   hwc   - current testerbus hardware context
//   freq  - cal values are chosen based on DUT data frequency (1/period)
//   action - load zeroes, regular cal data, or Rx/Tx clock data into hardware.
void MP1SetPeriod::LoadTxPort2PortDeskew(Core::HWContext &hwc,
	double const freq, MP1::loadAction action)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*sItr);

		switch (action) {
		case MP1::clearCalData:
		  _txPort2PortDeskew.writeDefaultsToHw(hwc);
			break;
		case MP1::loadRxTxClockAlign:
			COSMOS_THROW(Cosmos::OutOfBounds, "Should not be here, MP1SetPeriod::LoadTxPort2PortDeskew, case MP1::loadRxTxClockAlign", "");
			break;
		case MP1::restoreTxPort2Port:
			calData.timing.deskew.drivePort.writeDataToHw(hwc);
			break;
			};
	}  // for sItr
	return;
}

// Load / restore the STARTUP_DLY register and also TO_OFFSET_CM (both have a
// similar effect on timing).  This register is one instance per board, and
// does not vary with frequency.
// Args:
//   hwc   - current testerbus hardware context
//   action - load zeroes (clear), or regular cal data.
void MP1SetPeriod::LoadStartupDelay(Core::HWContext &hwc, MP1::loadAction action)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*sItr);

		switch (action) {
		case MP1::clearCalData:
			calData.timing.deskewSlotOffset.writeDefaultsToHw(hwc);
			break;
		case MP1::restoreStartupDelay:
			calData.timing.deskewSlotOffset.writeDataToHw(hwc);
			break;
		};
	}  // for sItr
	return;
}



// Load the RX_PORT2PORT_DESKEW register with zeroes.  This register is one
// instance per PE, and does not vary with frequency.
// Args:
//   hwc     - current testerbus hardware context
void MP1SetPeriod::RxPort2PortDeskew::writeDefaultsToHw(Core::HWContext &hwc)
{
  Core::Register &reg(hwc.getRegister());
	{
		Core::Resource r(hwc.getResource());
		{
			Core::HWContext::ResourcePusher pushit(hwc, r);
			reg.setResource(r);  //Set reg to current resource
			reg.write(RX_PORT2PORT_DESKEW, RxPort2PortDeskewDefault);
			if (showDebug) {
				std::cout << "  wr RX_PORT2PORT_DESKEW channels " << r
						<< " data = " << RxPort2PortDeskewDefault << std::endl;
			}
		}
	}
}


// Load / restore the RX_PORT2PORT_DESKEW register.  This register is one instance per
// port, and does not vary with frequency.
// Args:
//   hwc   - current testerbus hardware context
//   action - load zeroes (clear), or regular cal data.
void MP1SetPeriod::LoadRxPort2PortDeskew(Core::HWContext &hwc, MP1::loadAction action)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*sItr);

		switch (action) {
		case MP1::clearCalData:
			// The default value in MP1BoardCalData is 0x800, and we need zero.
			// Therefore, call a local Hdw programmer.
			_rxPort2PortDeskew.writeDefaultsToHw(hwc);
			break;
		case MP1::restoreRxPort2Port:
			calData.timing.deskew.comparePort.writeDataToHw(hwc);
			break;
		};
	}  // for sItr
	return;
}

// Load / restore the RX_T0_OFFSET_CM register.  This register is one instance per
// port, and does not vary with frequency.
// Args:
//   hwc   - current testerbus hardware context
//   action - load zeroes (clear), or regular cal data.
void MP1SetPeriod::LoadRxT0offsetCm(Core::HWContext &hwc, MP1::loadAction action)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*sItr);

		switch (action) {
		case MP1::clearCalData:
			_rxT0_OffsetCm.writeDefaultsToHw(hwc);
			break;
		case MP1::restoreRxT0offsetCm:
			calData.timing.deskew.rxT0OffsetCm.writeDataToHw(hwc);
			break;
		};
	}  // for sItr
	return;
}

// Setup the TX Clock loopback path, as shown in figure 1 of
// http://pdeng.ltxc.com/projects/mpt/Phase3_design/Software_Engineering/DCV/Pipe_Stage_Align.docx
// Args:
//   hwc         - current testerbus hardware context
//   loopClosed  - true==close the TX clock loop, false==normal PE operation
void MP1SetPeriod::SetupTxClkLoopback(Core::HWContext &hwc, bool loopClosed)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());
		// Enable DCL to DUT, and changing of pin modes & states.  This is
		// needed for writes to PE_CH_DA_PATH_CTL and PE_CH_EN_PATH_CTL to
		// take effect immediately.
		reg.write(PE_DRV_CTL, (PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON));

		if (loopClosed) {
			// Set up the TX clock loopback.

			// comparator path 
			unsigned int data = 0;
			data |= PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE     | (1 << PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_OFFSET);  // T_CK input
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_OFFSET);  // Diag_CK input
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE     | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_OFFSET);   // CA_Dig_Diag input
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE      | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET);    // CA_Diag input
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_WE           | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET );  // FD vern bypass
			data |= PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE       | (0 << PE_CH_CMP_PATH_CTL_SEL_FEA_CA_OFFSET );  // FEA vern bypass
			data |= PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE       | (0 << PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET );  // real-time data path
			data |= PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE   | (1 << PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET);  // Synch path
			data |= PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE | (0 << PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_OFFSET);  // Latched CA
			data |= PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE      | (0 << PE_CH_CMP_PATH_CTL_TOGGLE_MODE_OFFSET);  // no toggle

			reg.write(PE_CH_CMP_PATH_CTL, data);
		}
		else {
			// Restore normal compare channel path.
			unsigned int data = 0;
			data |= PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE      | (0 << PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_OFFSET);  // Diag-Comp-CK
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE  | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_OFFSET);  // SP-CA input
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE       | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET);    // CA_Diag input
			// Re-enable FD and FEA verniers (this is the board power-up condition).
			data |= PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE       | (0 << PE_CH_CMP_PATH_CTL_SEL_FEA_CA_OFFSET );  // FEA vern bypassed
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_WE           | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET );  // FD vern enabled
			data |= PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE       | (0 << PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET );  // real-time data path
			data |= PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE   | (1 << PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET);  // Synch path
			reg.write(PE_CH_CMP_PATH_CTL, data);
		}
	}  // for sItr
}

namespace {
	// Containters shared by savePinState and restorePinState.
	// Key is testerbus resource num, second is register data
	std::map<int, unsigned int> dataPathMap;
	std::map<int, unsigned int> cmpPathMap;
}

// Save the state of all selected pins before setting up the TX or RX loopback
// path.  The registers to be saved are 
//   PE_CH_DA_PATH_CTL 
//   PE_CH_CMP_PATH_CTL 
// Args:
//   hwc         - current testerbus hardware context
void MP1SetPeriod::savePinState(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	dataPathMap.clear();
	cmpPathMap.clear();
	for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());
		int const rNum = (*rItr).getFirstResourceItem().getRsrcNum();
		unsigned dataPathCtl = reg.read(PE_CH_DA_PATH_CTL);
		unsigned cmpPathCtl  = reg.read(PE_CH_CMP_PATH_CTL);
		dataPathMap[rNum] = (dataPathCtl);
		cmpPathMap[rNum]  = (cmpPathCtl);
	}  // for rItr
}

// restorePinState expects the SAME HARDWARE CONTEXT that was passed to
// savePinState.  Slot and channel locations are not explicitly saved.  If the
// hwc does not match, the result will be chaos.
// See savePinState() for additional comments.
void MP1SetPeriod::restorePinState(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());

		int const rNum = (*rItr).getFirstResourceItem().getRsrcNum();
		if (dataPathMap.find(rNum) == dataPathMap.end()) {
			std::ostringstream detail;
			detail << __func__ << " slot " << rItr.getSlotId()
				<< " chan " << rItr.getInstrRelativeId()
				<< " resourceNum " << rNum;
			COSMOS_THROW(Cosmos::OutOfBounds,
				"ERROR:  dataPathMap resource mismatch: ", detail.str());
		}
		if (cmpPathMap.find(rNum) == cmpPathMap.end()) {
			std::ostringstream detail;
			detail << __func__ << " slot " << rItr.getSlotId()
				<< " chan " << rItr.getInstrRelativeId()
				<< " resourceNum " << rNum;
			COSMOS_THROW(Cosmos::OutOfBounds,
				"ERROR:  cmpPathMap resource mismatch: ", detail.str());
		}

		// Before writing data to hardware, set ALL the write-enable bits.  If the
		// saved register data are correct, this will restore all register bits to
		// their original state.  XDB bit mask names are not used here to avoid
		// unnecessary clutter.  If I were using anything less than "all ones," I
		// would certainly use the symbolic names instead.
		unsigned dataPathCtl = dataPathMap[rNum] | 0xFFFF0000;
		unsigned cmpPathCtl  = cmpPathMap[rNum]  | 0xFFFF0000;
		if (showDebug) {
			int slot = (*rItr).getSlotId();
			int chan = (*rItr).getInstrRelativeId();
			cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan;
			cout << std::hex;
			cout << " Restore DA  = " << dataPathCtl;
			cout <<         " CMP = " << cmpPathCtl;
			cout << std::dec << endl;
		}

		reg.write(PE_CH_DA_PATH_CTL,  dataPathCtl);
		reg.write(PE_CH_CMP_PATH_CTL, cmpPathCtl);
	}  // for rItr
}


namespace {
	// Containters shared by saveRepRate and restoreRepRate.
	// Key is testerbus resource num, second is register data
	std::map<int, unsigned int> repRateMap;
}

// Save the programmed replication / decimation rate for each selected
// segment, and then set rep rate to 1.  Pipe alignment won't work right with
// rep rate other than 1.
// Args:
//   hwc         - current testerbus hardware context
void MP1SetPeriod::saveRepRate(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	repRateMap.clear();
	for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());
		int const rNum = (*sItr).getFirstResourceItem().getRsrcNum();
		unsigned data = reg.read(REPDEC_RATE);
		repRateMap[rNum] = (data);
		reg.write(REPDEC_RATE, ((1 << REPDEC_RATE_SEL_OFFSET) & REPDEC_RATE_SEL));
	}  // for sItr
}

// restoreRepRate expects the SAME HARDWARE CONTEXT that was passed to
// saveRepRate.  Slot and channel locations are not explicitly saved.  If the
// hwc does not match, the result will be chaos.
// See saveRepRate() for additional comments.
void MP1SetPeriod::restoreRepRate(Core::HWContext &hwc)
{
	if (showDebug) {
		cout << __PRETTY_FUNCTION__ << endl;
	}
	for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());
		int const rNum = (*sItr).getFirstResourceItem().getRsrcNum();
		if (repRateMap.find(rNum) == repRateMap.end()) {
			std::ostringstream detail;
			detail << __func__ << " slot " << sItr.getSlotId()
				<< " resourceNum " << rNum;
			COSMOS_THROW(Cosmos::OutOfBounds,
				"ERROR:  repRateMap resource mismatch: ", detail.str());
		}

		// Before writing data to hardware, set ALL the write-enable bits.  If the
		// saved register data are correct, this will restore all register bits to
		// their original state.  XDB bit mask names are not used here to avoid
		// unnecessary clutter.  If I were using anything less than "all ones," I
		// would certainly use the symbolic names instead.
		unsigned data = repRateMap[rNum] & REPDEC_RATE_SEL;
		if (showDebug) {
			int slot = (*sItr).getSlotId();
			int chan = (*sItr).getInstrRelativeId();
			cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan;
			cout << std::hex;
			cout << " Restore REPDEC_RATE  = 0x" << data;
			cout << std::dec << endl;
		}

		reg.write(REPDEC_RATE,  data);
	}  // for sItr
}

// Disable the 1/2 UI RX phase shift.  Pipe alignment does not need it, but
// some diags may enable it, and then forget to disable it during cleanup.
void MP1SetPeriod::disableRxPhaseShift(Core::HWContext &hwc)
{
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

	// Write the same value to all instances of this register.
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);    
    reg.setResource(*sItr);
		reg.write(PE_RX_PHASE_SHIFT,  (0 << PE_RX_PHASE_SHIFT_HALFUI_WE_OFFSET) & PE_RX_PHASE_SHIFT_HALFUI);
	}  // for rItr
}



// Setup the TX Data loopback path, as shown in figure 2 of
// http://pdeng.ltxc.com/projects/mpt/Phase3_design/Software_Engineering/DCV/Pipe_Stage_Align.docx
// Args:
//   hwc         - current testerbus hardware context
//   loopClosed  - true==close the TX data loop, false==normal PE operation
void MP1SetPeriod::SetupTxDataLoopback(Core::HWContext &hwc, bool loopClosed)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(hwc.getResource());
		// Enable DCL to DUT, and changing of pin modes & states.  This is
		// needed for writes to PE_CH_DA_PATH_CTL and PE_CH_EN_PATH_CTL to
		// take effect immediately.
		reg.write(PE_DRV_CTL, (PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON));

		if (loopClosed) {
			// Set up the TX data loopback.
			unsigned int data = 0;

			// comparator path 
			data |= PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE      | (0 << PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_OFFSET);  // loopback data source
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE       | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET);    // CA_Diag input
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE      | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_OFFSET);  // loopback data src
			data |= PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE   | (1 << PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET);  // Synch path
			data |= PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE | (0 << PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_OFFSET);  // Latched CA
			data |= PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE      | (0 << PE_CH_CMP_PATH_CTL_TOGGLE_MODE_OFFSET);  // no toggle
			data |= PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE       | (0 << PE_CH_CMP_PATH_CTL_SEL_FEA_CA_OFFSET );  // FEA vern bypass
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_WE           | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET );      // FD vern bypass
			reg.write(PE_CH_CMP_PATH_CTL, data);

			// data path 
			data = 0;
			data |= PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE       | (0 << PE_CH_DA_PATH_CTL_SEL_FEA_DA_OFFSET);  // FEA vern bypass
			data |= PE_CH_DA_PATH_CTL_SEL_FD_DA_WE        | (0 << PE_CH_DA_PATH_CTL_SEL_FD_DA_OFFSET);  // FD vern bypass
			data |= PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     | (0 << PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_OFFSET);  // data
			data |= PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       | (1 << PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET);  // data
			reg.write(PE_CH_DA_PATH_CTL, data);

			// Leave FD and FEA vernier selection unchanged for both drive and compare
			// verniers.  Pipe alignment should work with either path.
			// Leave Enable path unchanged, enable only affects data to the DUT pin,
			// not the loopback path.
		}
		else {
			// Restore normal compare channel path.
			unsigned int data = 0;

			// The following bit fields are not explicitly restored, since they do
			// not affect the normal comparator path:
			// PE_CH_CMP_PATH_CTL_SEL_PE_DIAG

			// These bit fields are not restored, because the path is the same for
			// both loopback and normal operation.
			// PE_CH_CMP_PATH_CTL_SEL_ALT_CA
			// PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT

			data |= PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE       | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET);    // RT-CA input
			data |= PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE   | (1 << PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET);  // Synch path
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE      | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_OFFSET);  // diag comparator data src
			// Re-enable FEA vernier (this is the board power-up condition).  Leave FD
			// vernier selection unchanged, since it was not changed when connecting
			// the loopback.
			data |= PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE       | (0 << PE_CH_CMP_PATH_CTL_SEL_FEA_CA_OFFSET );  // FEA vern bypassed
			data |= PE_CH_CMP_PATH_CTL_SEL_CA_WE           | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET );      // FD vern enabled
			reg.write(PE_CH_CMP_PATH_CTL, data);

			// data path 
			data = 0;
			// The following bit fields are not explicitly restored, since they do
			// not affect the normal drive path:
			// PE_CH_DA_PATH_CTL_SEL_PE_BP_FB
			// PE_CH_DA_PATH_CTL_SEL_PAT_DA
			data |= PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE        | (1 << PE_CH_DA_PATH_CTL_SEL_FEA_DA_OFFSET);  // FEA vern enabled
			data |= PE_CH_DA_PATH_CTL_SEL_FD_DA_WE         | (1 << PE_CH_DA_PATH_CTL_SEL_FD_DA_OFFSET);  // FD vern enabled
			reg.write(PE_CH_DA_PATH_CTL, data);
		}
	}  // for sItr
}

// Set the RX bit shift for the specified ports (in this case, that means FPGA
// ports).
// Args:
//  hwc    - Hardware context (MP1 boards to be updated)
//  txRx   - Choose TX or RX bit shift, using txOrRx enum values (above).
//  value  - the given value is written to all specified ports
void MP1SetPeriod::setTxRxBitShift(Core::HWContext &hwc, int txRx, int value)
{
  Core::Resource rsrc(hwc.getResource());
  Core::Register  &reg(hwc.getRegister());
	// Define registers and channels (resources) to manipulate.
	unsigned regAddr = PE_RX_BIT_SHIFT;
	std::string regName("PE_RX_BIT_SHIFT");
	unsigned mask    = PE_RX_BIT_SHIFT_VAL;
	unsigned offset  = PE_RX_BIT_SHIFT_VAL_OFFSET;
	if (txRx == txShift) {
		regAddr = PE_TX_BIT_SHIFT;
		regName = "PE_TX_BIT_SHIFT";
		mask    = PE_TX_BIT_SHIFT_VAL;
		offset  = PE_TX_BIT_SHIFT_VAL_OFFSET;
	}

	// Program one representative pin for each FPGA port.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		int chan = (*rItr).getInstrRelativeId();
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(*rItr);
		reg.write(regAddr,
			((value & mask) << offset));
		hwc.usDelay() |= reg.getTag(1).get();   // 1 usec delay
		if (showDebug) {
			int slot = rItr.getSlotId();
			std::cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan << " wr reg=" << regName << "  data= 0x"
				<< std::hex << value << std::dec << std::endl;
		}
	}  // for rItr
	hwc.usDelay().wait();  // wait for all ports (writes) to complete
}

// Increment the RX or TX bit shift for the specified ports (in this case, that
// means FPGA ports).
// Returns true if any ports were incremented, false if no increments were
// done.
// Args:
//  hwc    - Hardware context (MP1 boards to be updated)
//  txRx   - Choose TX or RX bit shift, using txOrRx enum values (above).
//  values - Container with fail counts for each port (size
//           must match # of ports). 
bool MP1SetPeriod::incrementTxRxBitShift(Core::HWContext &hwc,
	int txRx, std::vector<int> values)
{
	bool incremented=false;
	Core::Resource rsrc(hwc.getResource());
	Core::Register  &reg(hwc.getRegister());
	// Define registers and channels (resources) to manipulate.
	unsigned regAddr = PE_RX_BIT_SHIFT;
	std::string regName("PE_RX_BIT_SHIFT");
	unsigned mask    = PE_RX_BIT_SHIFT_VAL;
	unsigned offset  = PE_RX_BIT_SHIFT_VAL_OFFSET;
	if (txRx == txShift) {
		regAddr = PE_TX_BIT_SHIFT;
		regName = "PE_TX_BIT_SHIFT";
		mask    = PE_TX_BIT_SHIFT_VAL;
		offset  = PE_TX_BIT_SHIFT_VAL_OFFSET;
	}
	if (values.size() != rsrc.getNumResourceItems()) {
		std::cout << "Warning: size of fail counts " << values.size() 
			<< " container does not == # of ports " << rsrc.getNumResourceItems() << std::endl;
	}

  // Check one representative pin fail counter for each FPGA port.
	int i=0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		int chan = (*rItr).getInstrRelativeId();

		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(*rItr);
		// Increment only if 'value' (fail count) for this port is non-zero.  Zero
		// means this port is already aligned.
		if (i >= values.size())
			COSMOS_THROW(Cosmos::OutOfBounds, "TX/RX values array overrun", __func__);
		if (values[i] > 0) {
			unsigned data = (reg.read(regAddr) & mask) >> offset;
			++data;
			reg.write(regAddr, (data << offset));
			hwc.usDelay() |= reg.getTag(1).get();   // 1 usec delay
			incremented = true;
			if (showDebug) {
				int slot = rItr.getSlotId();
				std::cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan
					<< " wr reg=" << regName << "  data= 0x"
					<< std::hex << data << std::dec << std::endl;
			}
		}
		++i;
	}  // for rItr
	hwc.usDelay().wait();  // wait for all ports (writes) to complete
	return incremented;
}

namespace {
	// Covnert DUT pin number to memory channel, per Fig 22 in the MPAT Func
	// Spec.  Return a "-1" if a negative diff pin is requested, to indicate a
	// DUT pin with no memory behind it.
	int memoryChannel(int ch)
	{
		static int memchans[84] = {
			0,1,2,3,4,5,6,7,8,-1,9,-1,             // port 0
			10,11,12,13,14,15,16,17,18,-1,19,-1,
			20,21,22,23,24,25,26,27,28,-1,29,-1,
			30,31,32,33,34,35,36,37,38,-1,39,-1,
			40,41,42,43,44,45,46,47,48,-1,49,-1,
			50,51,52,53,54,55,56,57,58,59,60,-1,   // port 6
			61,62,63,64,65,66,67,68,69,70,71,-1,
		};
		return memchans[ch];
	}
};

// Check Global Fail Counter
// Returns a container with one element for each port visited:
// if a tested port has fail count == 0, that container element will be zero
// (meaning that port is aligned).  A non-zero fail count means that port is
// not aligned.  The size of the container returned will vary, depending on
// whether this is checking TX (16 FPGA ports per board, including ATX) or RX
// (14) pins.
//  Args:
//  hwc      - Hardware context (MP1 boards to be checked)
//  txRx     - Choose TX or RX bit shift, using txOrRx enum values (above).
//  simvalue - Fail count to be returned in sim.
std::vector<int> MP1SetPeriod::CheckPinFailCnt(Core::HWContext &hwc, int txRx, int simValue)
{
	std::vector<int> failCounts;
	failCounts.clear();

  Core::Resource rsrc(hwc.getResource());
  Core::Register  &reg(hwc.getRegister());
	// Define registers and channels (resources) to manipulate.

  // Check one representative pin fail counter for each FPGA port.  
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		int chan = (*rItr).getInstrRelativeId();
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(*rItr);
		int slot = rItr.getSlotId();
		// PFC_FAIL_CNT is a per-pin register.  Read one channel per port.
		int rdData = reg.read(PFC_FAIL_CNT);
		if ((Core::TesterBusIf().isSimMode())) {
			rdData = simValue;
		}
		failCounts.push_back(rdData);
		if (showDebug) {
			std::cout << __func__ << " Slot " << setw(2) << slot << " chan " << setw(2) << chan
				<< " memchan " << setw(2) << memoryChannel(chan)
				<< " reg=PFC_FAIL_CNT  data= " << rdData << std::endl;
		}
	}

  return failCounts;
}


// Enable / Disable per-pin fail counters.
// Args
//   hwc    - current testerbus hardware context
//   enable - true == enable, false == disable
void MP1SetPeriod::enableFailCounters(Core::HWContext &hwc, bool enable, std::map<unsigned, int> &savedPinState, std::map<unsigned, int> &savedCgenInputFiltCsr)
{
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);    
		reg.setResource(*rItr);

		unsigned bit=0;
		if (enable) {
			bit=1;
			int const resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
			savedPinState[resourceNum] = (reg.read(PIN_STATE) & PIN_STATE_CMP_EN) >> PIN_STATE_CMP_EN_OFFSET;
			savedCgenInputFiltCsr[resourceNum] = reg.read(CGEN_INPUT_FILT_CSR);

			// Enable pin fail counters for all pins in segment.
			reg.write(PIN_STATE, (PIN_STATE_CMP_EN_WE | (bit << PIN_STATE_CMP_EN_OFFSET)));
		}
		else {
			int const resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
			unsigned data = (savedPinState[resourceNum] << PIN_STATE_CMP_EN_OFFSET) | PIN_STATE_CMP_EN_WE;
			reg.write(PIN_STATE, data);
			data = (savedCgenInputFiltCsr[resourceNum] | CGEN_INPUT_FILT_CSR_QUAL_WE | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE);
			reg.write(CGEN_INPUT_FILT_CSR, data);
		}
	}

  return;
}

// Setup capture memory to capture all cycles (data, not fails),
// and to use default pin / channel packing.
// This code adapted from MPT_PatternSupport.cpp
// Args
//   hwc - current testerbus hardware context
//   startAddr - starting location in capture memory
//   length    - number of entries (cycles) to dump
void MP1SetPeriod::setupCaptureMemory(Core::HWContext &hwc,
	unsigned const capStartAddr, unsigned const length)
{
  unsigned const captureType = 1;   // corresponds with reg CLC_PTR bit 29 (DATA_MD)
  // TODO:  Clear capture memory ?

  //----------------------------------------------------
  // Sequencer setup
  //----------------------------------------------------
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);    
    reg.setResource(*sItr);

    reg.write(CSC_DATA_PTR, capStartAddr);
    reg.write(CGEN_DATA_LEN, length);  // limit how many vectors to capture

    //Clear BUSY bit in CSC_CSR
    //reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);

    //Setup triggers/arms to trig always for DC, not FC
    if (captureType == 1) {
      reg.write(CGEN_INPUT_FILT_CSR,
                CGEN_INPUT_FILT_CSR_QUAL_WE                |
                0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
                1 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC always
                CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
                2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
                1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

    //Setup triggers/arms to trig always for FC, not DC
    } else {
      reg.write(CGEN_INPUT_FILT_CSR,
                CGEN_INPUT_FILT_CSR_QUAL_WE                |
                1 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // FC always
                0 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // disable DC
                CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
                2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
                1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always
    }
  }

  return;
}

// Display capture memory contents, for debug purposes.
// This code adapted from MPT_PatternSupport.cpp
// It assumes capture is set up to capture all cycles (data),
// and all channels mapped 1:1 (packed 0-71 in capture memory).
// Args
//   hwc - current testerbus hardware context
//   startAddr - starting location in capture memory
//   length    - number of entries (cycles) to dump
//   txRx      - selects whether to format the per-port output for TX or Rx
//               ports (pins 69 and 81 are TX, 68 and 80 are RX)
void MP1SetPeriod::dumpCaptureMemory(Core::HWContext &hwc,
	unsigned const startAddr,
	unsigned const length,
	int txRx)
{
  char dlogMsg[256];
	Core::Register &reg(hwc.getRegister());
  unsigned const DataCapture = 1;   // corresponds with reg CLC_PTR bit 29 (DATA_MD)
  unsigned const verbose = 1;
  unsigned const wordn = 2;   // use default 72-bit capture memory packing

  if (startAddr > CLC_PTR_ADR) {
    snprintf(dlogMsg, sizeof(dlogMsg), "dumpCaptureMemory() "
            ": startAddr = 0x%x, max = 0x%x", startAddr, CLC_PTR_ADR);        
		COSMOS_THROW(Cosmos::OutOfBounds, "", dlogMsg);
  }

	for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
	{
		int slot = (*sItr).getSlotId();
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(*sItr);

		// Write the start address
		unsigned data = ((startAddr & CLC_PTR_ADR) << CLC_PTR_ADR_OFFSET) |
										((DataCapture) << CLC_PTR_DATA_MD_OFFSET) ;
		reg.write(CLC_PTR, data);
		snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: reg=0x%04x, wrData=0x%08x",
						slot, CLC_PTR, startAddr & CLC_PTR_ADR);
		std::cout <<  "Capture memory start address " << dlogMsg << std::endl;

		// Read memory data
		std::vector<int> vectAddr(length, 0);
		std::vector<int> cycleCnt(length, 0);
		std::vector<int> pinData0(length, 0);
		std::vector<int> pinData1(length, 0);
		std::vector<int> pinData2(length, 0);
		std::vector<int> pinData3(length, 0);

		// The number of words to read from capture memory varies depending on the
		// setup of DCM_MAP_P.WORDN.
		// 1 word for 32 bit map
		if (wordn == 0) {
			for (int i=0; i<length; i++)
			{
				vectAddr.push_back(reg.read(CLC_DAT_0)); //Vector addr
				cycleCnt.push_back(reg.read(CLC_DAT_0)); //Cycle count
				pinData0.push_back(reg.read(CLC_DAT_0)); //Vector ch31-0
			}
		}
		// 2 word for 64 bit map
		else if (wordn == 1) {
			for (int i=0; i<length; i++)
			{
				vectAddr.push_back(reg.read(CLC_DAT_0)); //Vector addr
				cycleCnt.push_back(reg.read(CLC_DAT_0)); //Cycle count
				pinData0.push_back(reg.read(CLC_DAT_0)); //Vector ch31-0
				pinData1.push_back(reg.read(CLC_DAT_0)); //Vector ch63-32
			}
		}
		// 3 word for 96 bit map
		else if (wordn == 2) {
			for (int i=0; i<length; i++)
			{
				vectAddr.push_back(reg.read(CLC_DAT_0)); //Vector addr
				cycleCnt.push_back(reg.read(CLC_DAT_0)); //Cycle count
				pinData0.push_back(reg.read(CLC_DAT_0)); //Vector ch31-0
				pinData1.push_back(reg.read(CLC_DAT_0)); //Vector ch63-32
				pinData2.push_back(reg.read(CLC_DAT_0)); //Vector ch71-64
			}
		}
		// 4 word for 128 bit map
		else if (wordn == 3) {
			for (int i=0; i<length; i++)
			{
				vectAddr.push_back(reg.read(CLC_DAT_0)); //Vector addr
				cycleCnt.push_back(reg.read(CLC_DAT_0)); //Cycle count
				pinData0.push_back(reg.read(CLC_DAT_0)); //Vector ch31-0
				pinData1.push_back(reg.read(CLC_DAT_0)); //Vector ch63-32
				pinData2.push_back(reg.read(CLC_DAT_0)); //Vector ch71-64
				pinData3.push_back(reg.read(CLC_DAT_0)); //Vector ch127-72      
			}
		}

		// Print vector address and cycle count
		// The channel numbers in the headers are DUT pin channel numbers.
		if (verbose) {
				printf  ("\n==================================================================================================\n");
				printf(  "SLOT %d: XPAT (CLC_DAT_0)\n", slot);
				if (txRx == txShift) {
				  printf(  "                                                                     1 1 2 2 3 3 4 4 5 6 6 7 7 8 8\n");
				  printf(  "    Vect Address, Cycle Count,     Data0,      Data1,     Data2    0 0 2 2 4 4 6 6 8 8 0 9 0 2 1 2\n");
				}
				else {  // RX
				  printf(  "                                                                     1 1 2 2 3 3 4 4 5 6 6 7 8  \n");
				  printf(  "    Vect Address, Cycle Count,     Data0,      Data1,     Data2    0 0 2 2 4 4 6 6 8 8 0 8 2 0  \n");
				}
				printf  (  "==================================================================================================\n");

				for (int i=0; i<length; i++)
				{
					printf(" %-3d:  0x%08x, 0x%08x, 0x%08x, 0x%08x, "
								 "0x%08x", i, vectAddr[i], cycleCnt[i], 
								 pinData0[i], pinData1[i], pinData2[i]);
					// Also print the port-representative pins (including 69 and 81),
					// separated by spaces.  It's the same data as already printed, but
					// easier to read.
					if (txRx == txShift) {
						printf("  %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
							// The shift counts below are based on memory channel numbers
							// (0-71) and TX ports.
							((pinData0[i] >>  0) & 0x1),
							((pinData0[i] >>  9) & 0x1),
							((pinData0[i] >> 10) & 0x1),
							((pinData0[i] >> 19) & 0x1),
							((pinData0[i] >> 20) & 0x1),
							((pinData0[i] >> 29) & 0x1),
							((pinData0[i] >> 30) & 0x1),
							((pinData1[i] >> (39-32)) & 0x1),
							((pinData1[i] >> (40-32)) & 0x1),
							((pinData1[i] >> (49-32)) & 0x1),
							((pinData1[i] >> (50-32)) & 0x1),
							((pinData1[i] >> (59-32)) & 0x1),
							((pinData1[i] >> (60-32)) & 0x1),
							((pinData1[i] >> (61-32)) & 0x1),
							((pinData2[i] >> (70-64)) & 0x1),
							((pinData2[i] >> (71-64)) & 0x1)
						);
					}
					else {   // RX
						printf("  %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
							// The shift counts below are based on memory channel numbers
							// (0-71) and RX ports.
							((pinData0[i] >>  0) & 0x1),
							((pinData0[i] >>  9) & 0x1),
							((pinData0[i] >> 10) & 0x1),
							((pinData0[i] >> 19) & 0x1),
							((pinData0[i] >> 20) & 0x1),
							((pinData0[i] >> 29) & 0x1),
							((pinData0[i] >> 30) & 0x1),
							((pinData1[i] >> (39-32)) & 0x1),
							((pinData1[i] >> (40-32)) & 0x1),
							((pinData1[i] >> (49-32)) & 0x1),
							((pinData1[i] >> (50-32)) & 0x1),
							((pinData1[i] >> (58-32)) & 0x1),
							((pinData1[i] >> (61-32)) & 0x1),
							((pinData2[i] >> (69-64)) & 0x1)
						);
					}
				}
		}

		// deallocate the array
	}  // for sItr

  return ;
}

// Display last 8 UI of received data per port.
// This code adapted from MPT_PatternSupport.cpp
// It assumes capture is set up to capture all cycles (data),
// and all channels mapped 1:1 (packed 0-71 in capture memory).
// Args
//   hwc - current testerbus hardware context
//   startAddr - starting location in capture memory
//   length    - number of entries (cycles) to dump
void MP1SetPeriod::dumpRxRb(Core::HWContext &hwc)
{
  char dlogMsg[256];
	Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc(hwc.getResource());
	unsigned const symmetricData[] = { 0x0f, 0x87, 0xc3, 0xe1, 0xf0, 0x78, 0x3c, 0x1e };
	unsigned const NUM_DATA = sizeof(symmetricData) / sizeof(symmetricData[0]);

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int slot = (*rItr).getSlotId();
		int chan = (*rItr).getInstrRelativeId();
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(*rItr);
		unsigned data = (reg.read(PE_RX_RB) & PE_RX_RB_RX) >> PE_RX_RB_RX_OFFSET;

		if (showDebug) {
			cout << "PE_RX_RB slot " << setw(2) << slot
				<< " chan " << setw(2) << chan << " = bin " ;
				// Show as binary integer, oldest cycle first, latest cycle last.
				for (int i=0; i<8; ++i) {
					cout << ((data >> i) & 1);
				}
				cout << endl;
		}

		// If the readback data on any port is 0 (i.e. 8 UI of all zero
		// data), then throw a specific exception indicating that.  This code
		// cannot detect a flat-line condition during TX pipe alignment, because
		// that pattern does not run continuously.
		if ((data == 0) && ((Core::TesterBusIf().isSimMode() == false))) {
			std::ostringstream detail;
			detail << " slot " << slot << " chan " << chan;
#if 0
			cout <<
				"Error:  Flat-line data condition detected on" << detail.str() << endl;
#else
			COSMOS_THROW(DCV::FlatLineException,
				"Error:  Flat-line data condition detected on", detail.str());
#endif
		}
		int i=0;
		for (i=0; i<NUM_DATA; ) {
			if (data == symmetricData[i])
				break;
				++i;
		}
		if (i == NUM_DATA) {
			std::ostringstream detail;
			detail << " slot " << slot << " chan " << chan;
#if defined(DEBUG)
			// PE_RX_RB register exhibits glitches in the data starting with MPAT
			// 1.6.64, frequently enough that we can no longer treat non-symmetric
			// data as an exception condition.  Even without the exception, RX pipe
			// alignment will eventually fail in the case of truly non-symmetric
			// data, so technically, there is no vulnerability.
			cout << 
				"Error:  Non-symmetric data detected on " << detail.str() << endl;
#endif
		}
	}  // for rItr
  return ;
}

void MP1SetPeriod::dumpRxBitShift(Core::HWContext &hwc)
{
	std::cout << "All ports PE_RX_BIT_SHIFT:" << std::endl;
	Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc(hwc.getResource());

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		int slot = rItr.getSlotId();
		int chan = (*rItr).getInstrRelativeId();
		// Channels 0 and 10 (port relative) are used to represent each FPGA
		// port.  PE_RX_BIT_SHIFT has one instance per FPGA port.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(*rItr);
		unsigned data = reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL;
		std::cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan
			<< " rd reg=PE_RX_BIT_SHIFT  data=0x"
			<< std::hex << data << std::dec << std::endl;
	}  // for rItr
}

// Prior to running the RX bit shift search, adjust TX_CLK_DIV_OS to account
// for the difference between user timing and pipe alignment timing (the PE
// loopback path).
void MP1SetPeriod::setTxT0OffsetPeForRxPipeAlign(Core::HWContext &hwc,
	double const freq)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc(hwc.getResource());

	// Channels 0 and 10 (port relative) are used to represent each FPGA
	// port.
	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		int const slot = sItr.getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		// This is not quite the right iterator:  TX_CLK_DIV_OS does not have port
		// pins 69 and 81, but it shouldn't hurt to iterate on them.
		// TODO:  derive a NestedRsrcIter class for TX_CLK_DIV_OS and
		// TX_T0_OFFSET_PE.
		for (MP1::MP1GroupRsrcIter rItr(*sItr, MP1::txIter); !rItr.atEnd(); ++rItr) {
			int       chan = (*rItr).getInstrRelativeId();
			int const resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
			int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
			if ((chan == 69) || (chan == 81))
				continue;
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(*rItr);
			rxShiftFlag[resourceNum] = 0;
			rxClockWrap[resourceNum] = 0;

			// The TX_CLK_DLY_OS setting at cal time is saved in the cal file as
			// txPhase and atxPhase.  RX_CLK_DLY_OS is the RX clock setting at cal
			// time, and is also saved in the cal file.  Subtract these two quantities
			// to determine the TX-to-RX clock relationship that existed at the time
			// of pipe stage calibration.  This value can be positive or negative.
			int txClkDlyOsAtCalTime = getTxClkDlyOsAtCalTime(hwc, freq, calData);
			int rxClkDlyOsAtCalTime = getRxClkDlyOsAtCalTime(hwc, calData);
			int ClockRelationshipAtPipeCal = txClkDlyOsAtCalTime - rxClkDlyOsAtCalTime;

			// Now determine the current TX-to-RX clock relationship.
			double const ui = getUi(reg);
			int txClkDlyOsAct = getTxClkDlyOs(hwc, calData);
			int rxClkDlyOsAct = getRxClkDlyOs(hwc, calData);
			// If the current RX clock setting is within TBD ticks (at 1.22 psec
			// each) of the current UI, then we treat it as an implied wrap of the
			// RX side of the timing engine:  implied in the sense that we must
			// treat it as a wrap, to keep in sync with the phaser math behavior.
			if (((ui / (FTW_LSB * PSEC)) - 15) < rxClkDlyOsAct) {
				rxClockWrap[resourceNum] = 1;
			}

			int targetTxClkDly = rxClkDlyOsAct + ClockRelationshipAtPipeCal;
			int txAdjustment = (targetTxClkDly - txClkDlyOsAct) ;

			// Compensate for frequency walk, i.e. the change in TX to RX clock
			// relationship due to change of period.  937.5 is the interval between
			// min and max period (in psec).  FTW_LSB is the bit weight of
			// TX_T0_OFFSET_PE, and 0.4 is the measured constant describing the
			// frequency walk.
			if (txAdjustment < 0) {
				// If result is negative, add 1 UI .
				txAdjustment += ui / (FTW_LSB * PSEC);
				rxShiftFlag[resourceNum] += 1;
				if (showDebug) {
					cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
							 << " Add 1 UI to txAdjustment: " << (ui / (FTW_LSB * PSEC))
							 << endl;
				}
			}

			if (showDebug) {
				cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
						 << " (targetTxClkDly - txClkDlyOsAct) = " << txAdjustment
						 << endl;
			}

			// Re-scale the txAdjustment for the bit weight of TX_CLK_DIV_OS, and
			// then write the data to that register.  No need to save and restore
			// the value.
			double bitWeight=0.0;
			// Scale for actual LSB bit weight measured during calibration.
			if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0)
				bitWeight = (static_cast<double>(calData.timing.clockVernier. tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
			else if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10)
				bitWeight = (static_cast<double>(calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
			else if (chan == 69)
				// SPR 170356:  channels 69 and 81 are special for
				// PE_TX_BIT_SHIFT, but not for RX_CLK_DLY_OS.  Map those
				// channels to the correct "ordinary" rx port.
				chan = 60;
			else if (chan == 81)
				chan = 72;
			else {
				// we don't handle channels other than 0 and 10 (per port)
				std::ostringstream detail;
				detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
				COSMOS_THROW(Cosmos::OutOfBounds,
					"ERROR:  Unexpected channel requested: ", detail.str());
			}
			bitWeight = ((POW_LSB*PSEC) / bitWeight);
			int data = rint(((txAdjustment/4.0) * bitWeight));
			data = (data & TX_CLK_DIV_OS_VAL) << TX_CLK_DIV_OS_VAL_OFFSET;
			reg.write(TX_CLK_DIV_OS, data);
			if (showDebug)
				cout << "TX_CLK_DIV_OS after adjustment = " << data << endl; 

		}  // for rItr
	}  // for sItr
}

// This function determines where to start the search for each port; i.e.
// where to set PE_RX_BIT_SHIFT before running the pattern.
void MP1SetPeriod::calculateSearchStartOffset(Core::HWContext &hwc, double const freq)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc(hwc.getResource());

	// Channels 0 and 10 (port relative) are used to represent each FPGA
	// port.  PE_RX_BIT_SHIFT has one instance per FPGA port.
	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		int const slot = sItr.getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
			LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		unsigned p=0;
		for (MP1::MP1GroupRsrcIter rItr(*sItr, MP1::rxIter); !rItr.atEnd(); ++rItr) {
			int const slot = rItr.getSlotId();
			int const chan = (*rItr).getInstrRelativeId();
			int const resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
			int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(*rItr);
			if (showDebug)
				cout << "calculateSearchStartOffset for slot " << slot
					<< " chan " << chan << " resource " << (*rItr) << endl;

			// Read PE_RX_BIT_SHIFT.  Calculate the difference between the actual bit
			// shift value and the programmed bit shift value.  The actual is normally
			// expected to be >= the programmed value.
			unsigned data = reg.read(PE_RX_BIT_SHIFT);
			unsigned const peRxBitShiftActual     = (data & PE_RX_BIT_SHIFT_ACT) >> PE_RX_BIT_SHIFT_ACT_OFFSET;
			unsigned const peRxBitShiftProgrammed = (data & PE_RX_BIT_SHIFT_VAL) >> PE_RX_BIT_SHIFT_VAL_OFFSET;
			int const actualMinusProgrammed       = (peRxBitShiftActual - peRxBitShiftProgrammed);
			if (showDebug) {
				cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
						 << " PE_RX_BIT_SHIFT_ACT = " << setw(2) << peRxBitShiftActual
						 << " PE_RX_BIT_SHIFT_VAL = " << setw(2) << peRxBitShiftProgrammed
						 << " diff = " << setw(2) << actualMinusProgrammed
						 << endl;
			}

			// Read PE_RX_PHASE.  If the programmed phaser setting is greater than the
			// actual (all timing registers applied) phaser setting, then the phaser
			// has "wrapped" around through zero, and PE_RX_BIT_SHIFT must be changed
			// to compensate.
			// Phase settings are calculated as ratios for this determination
			// (0 <= x <= 1), and the actual phaser setting is also adjusted for the
			// calibrated phaser bit weight.
			data = reg.read(PE_RX_PHASE);
			unsigned const rxPhaseActual     = (data & PE_RX_PHASE_ACT) >> PE_RX_PHASE_ACT_OFFSET;
			unsigned const rxPhaseProgrammed = (data & PE_RX_PHASE_VAL) >> PE_RX_PHASE_VAL_OFFSET;
			unsigned const rxPhaseWrap       = (data & PE_RX_PHASE_CARRY) >> PE_RX_PHASE_CARRY_OFFSET;  // MPAT 1.5.54 and newer
			if ((rxPhaseWrap) && (rxClockWrap[resourceNum])) {
				// clear the implied RX clock wrap flag from above
				rxClockWrap[resourceNum] = 0;
			}
			else if ((rxPhaseWrap == 0) && (rxClockWrap[resourceNum])) {
				if (rxPhaseActual > rxPhaseProgrammed)
					rxClockWrap[resourceNum] = 0;
			}

			// Determine PE_RX_BIT_SHIFT difference value from the cal file, and interpolate for
			// the target frequency.
			data = (reg.read(RX_PE_PHASE_ADJ) & RX_PE_PHASE_ADJ_VAL) >> RX_PE_PHASE_ADJ_VAL_OFFSET;
			double actualPhaserBitWeight = data / 4.0;


			if (showDebug) {
				cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
						 << " PE_RX_PHASE_ACT = " << setw(2) << rxPhaseActual
						 << " PE_RX_PHASE_VAL = " << setw(2) << rxPhaseProgrammed
						 << " bit weight = " << setw(5) << actualPhaserBitWeight
						 << " diff = " << setw(2) << actualMinusProgrammed
						 << endl;
			}

			int oneUiShift = 0;
			{
				oneUiShift -= rxPhaseWrap;
				oneUiShift -= rxClockWrap[resourceNum];
				if (showDebug && (oneUiShift < 0)) {
					cout << setw(2) << " slot " << slot << " chan " << setw(2) << chan
							 << " Subtract " << oneUiShift << " UI shift for phaser wrap and/or RX clock wrap" << endl;
				}
			}

			struct ShiftPoint {
				int anchorPoint;
				double crossoverFrequency;
			};
			ShiftPoint shiftPoints[] = {
				{15, 0.0},
				{15, 596.0E+6}, 
				{15, 721.0E+6}, 
				{16, 847.0E+6}, 
				{16, 972.0E+6}, 
			};
			unsigned const NUM_PNTS = sizeof(shiftPoints) / sizeof(*shiftPoints);

			int offset = actualMinusProgrammed + oneUiShift;
			offset -= rxShiftFlag[resourceNum];
			// Reduce the start of the search from the default value by the offset
			// just computed.  In order to keep the actual starting values within an
			// 8 UI window, the default starting value increases with frequency.
			int anchorPoint = 0;
			for (int i=NUM_PNTS-1; i >= 0; --i) {
				if (freq > shiftPoints[i].crossoverFrequency) {
					anchorPoint = shiftPoints[i].anchorPoint;
					break;
				}
			}

			int searchStartValue = anchorPoint - offset;
			while (searchStartValue < 0) {
				// Compensate for negative RX bit shift values by adding 8, which is the
				// period of the divided TX clock that is used as the test pattern for
				// RX pipe alignment.
				searchStartValue += 8;
				offset -= 8;
			}
			// Write the Starting offset to hardware (to PE_RX_BIT_SHIFT).  The
			// current hardware context includes just one pin.  Note that an increase
			// in RX_BIT_SHIFT effectively means that the compare data arrive sooner
			// at the compare (fail) logic.  The drive side (TX_BIT_SHIFT) functions
			// in the opposite way.
			rxSearchStartOffset[resourceNum] = offset;
#if 0
			// Starting PE_RX_BIT_SHIFT values for SN 355.  Enable this code to test
			// the firmware fix for non-zero Pin Fail count after restart tester.
			unsigned startValues[] = {5,4,6,5,5,5,5,5,5,5,6,5,5,4};
			searchStartValue = startValues[p];
			++p;
#endif
			setTxRxBitShift(hwc, rxShift, searchStartValue);
		}  // for rItr
	}  // for sItr
}

// For 2 UI slip detection, the search must start at initial RX bit shift
// minus 4, and end at initial RX bit shift plus 4 (or sooner, if the pin fail
// counter == 0).  This function sets the proper starting value for RX bit
// shift.
void MP1SetPeriod::calculateSearchStartOffsetFor2UiSlip(Core::HWContext &hwc,
	double const freq)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc(hwc.getResource());

	// Channels 0 and 10 (port relative) are used to represent each FPGA
	// port.  PE_RX_BIT_SHIFT has one instance per FPGA port.
	for (MP1::MP1GroupRsrcIter rItr(rsrc, MP1::rxIter); !rItr.atEnd(); ++rItr) {
		int const slot = rItr.getSlotId();
		int const chan = (*rItr).getInstrRelativeId();
		int const resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
		int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(*rItr);

		// Read PE_RX_BIT_SHIFT (programmed value) and subtract 4.
		unsigned data = (reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL) >> PE_RX_BIT_SHIFT_VAL_OFFSET;
		if (data >= 4) {
			data -= 4;
		}
		else {
			data = 0;
		}
		setTxRxBitShift(hwc, rxShift, data);
	}  // for rItr
}

// This is the search routine for the finding the RX pipe align data when
// using the TX 1/16th clock loopback.
// The caller must push the appropriate resources (one pin per FPGA port) into
// the HWContext.
void MP1SetPeriod::searchRxBitShift(Core::HWContext &hwc,
	double const freq, bool _2UiSlipMode)
{
	FuncTracer f( __PRETTY_FUNCTION__ );
	MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
	Core::Resource rsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	// Map key is testerbus resource numnber.  Second is the saved register
	// value from PIN_STATE.
	std::map<unsigned, int> savedPinState;
	std::map<unsigned, int> savedCgenInputFiltCsr;

#if defined(MP1_SHOW_EXEC_TIME)
	Cosmos::CpuTickTime startTime;
	double time0, time1;
#endif

	// SPR172843:  Don't use MP1GroupRsrcIter, because searchRxBitShift can be
	// called from either a TX or RX context.  The caller must push the
	// appropriate resources (one pin per TX or RX phaser port) into the
	// HWContext.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		unsigned bitShiftIter = 0;
		unsigned const MAX_LOOPS = 31;
		// Initialize PE_RX_BIT_SHIFT to the appropriate value for each port:
		if (_2UiSlipMode)
			calculateSearchStartOffsetFor2UiSlip(hwc, freq);
		else 
			calculateSearchStartOffset(hwc, freq);
		// bitShiftIter starts out equal to the hdwr bit shift on each port, but the
		// values will diverge eventually, because some ports 'settle' sooner than
		// others.
		while (bitShiftIter <= MAX_LOOPS) {
			enableFailCounters(hwc, true /*enable*/, savedPinState, savedCgenInputFiltCsr);
			if (1 /*showDebug*/) {
				setupCaptureMemory(hwc, 0, 128);
			}
			// Run the pipe align pattern.
#if defined(MP1_SHOW_EXEC_TIME)
			time0 = Cosmos::CpuTickTime().time(startTime);
#endif
			CheckPinFailCnt(hwc, rxShift, 0);   // delete this?
			// MP_ResourceAllocator.cpp does an extra pattern start on the first
			// iteration of the while loop, to workaround a supposed FW bug.  TODO:
			// try the same thing here.
			if (_2UiSlipMode)
				loader->start("searchTxBitShiftSeq", hwc, 0.1 /*timeout*/, true /*isSendTrigger*/);
			else 
				loader->start("searchRxBitShiftSeq", hwc, 0.1 /*timeout*/, true /*isSendTrigger*/);

#if defined(MP1_SHOW_EXEC_TIME)
				time1 = Cosmos::CpuTickTime().time(startTime);
				cout << "searchRxBitShift:  pattern start time = " << (time1-time0)*1e6 << " usec." << endl;
#endif
			loader->abort(hwc);
			// MP_ResourceAllocator.cpp checks for flat-line condition in all cases,
			// but this code skips it in 2UISlipMode.  PE_RX_RB is a debug
			// register; its behavior is not guaranteed.
			if (! _2UiSlipMode)
				dumpRxRb(hwc);
			if (showDebug) {
				// dump just a portion of the 128 captured cycles.
				dumpCaptureMemory(hwc, 0, 40, rxShift);
			}
			enableFailCounters(hwc, false /*disable*/, savedPinState, savedCgenInputFiltCsr);
			// Is the fail counter == zero for the current port?  If yes, the RX
			// pipe for that port is aligned.  If not, increment the RX bit shift, and
			// try again.  Increment by 1, regardless of how many fails were found.
			// If bit shift > upper limit, abort.
			std::vector<int> failCounts = CheckPinFailCnt(hwc, rxShift, 0);
#if defined(MP1_SHOW_EXEC_TIME)
				time0 = Cosmos::CpuTickTime().time(startTime);
#endif
			bool incremented = incrementTxRxBitShift(hwc, rxShift, failCounts);
#if defined(MP1_SHOW_EXEC_TIME)
				time1 = Cosmos::CpuTickTime().time(startTime);
				cout << "searchRxBitShift:  incrementTxRxBitShift time = " << (time1-time0)*1e6 << " usec." << endl;
#endif
			if (!incremented) {
			// No failing pins found, search is done.
			// Read the PE_RX_BIT_SHIFT register and increase its value by the
			// amount of the calculated search start offset.
			// Channels 0 and 10 (port relative) are used to represent each FPGA
			// port.  PE_RX_BIT_SHIFT has one instance per FPGA port.
			{
				int slot = rItr.getSlotId();
				int chan = (*rItr).getInstrRelativeId();
				int resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
				reg.setResource(*rItr);
				unsigned data = (reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL)
					>> PE_RX_BIT_SHIFT_VAL_OFFSET;
				if (showDebug) {
					cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan
						<< " RX_BIT_SHIFT ended at " << setw(2) << data << endl;
				}
				if (! _2UiSlipMode) {
					data += rxSearchStartOffset[resourceNum] ;
					if (showDebug) {
						cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan
							<< " increase RX_BIT_SHIFT to " << setw(2) << data << endl;
					}
					// And, write the modified value back to the register.
					data = (data & PE_RX_BIT_SHIFT_VAL) << PE_RX_BIT_SHIFT_VAL_OFFSET;
					reg.write(PE_RX_BIT_SHIFT, data);
				}

			}  // for rItr

				break;
			}
			if ((++bitShiftIter) > MAX_LOOPS) {
				std::ostringstream detail;
				detail << "resource = " << (*rItr) << ".";
				COSMOS_THROW(Cosmos::OutOfBounds, "RX bit shift search failed ", detail.str());
			}
		}  // while bitShiftIter
	}  // for rItr
}

// This is the search routine for the finding the TX pipe align data after RX
// pipe align has completed.
// The caller is responsible for pushing the proper
// pin list (one per TX phaser port) into the HWContext.
void MP1SetPeriod::searchTxBitShift(Core::HWContext &hwc)
{

	// Map key is testerbus resource numnber.  Second is the saved register
	// value from PIN_STATE.
	std::map<unsigned, int> savedPinState;
	std::map<unsigned, int> savedCgenInputFiltCsr;

	FuncTracer f( __PRETTY_FUNCTION__ );
	Core::Resource const rsrc(hwc.getResource());
	MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	// RsrcItemIter (not MP1GroupRsrcIter) is used here; caller is responsible
	// for pushing the proper pin list (one per TX phaser port) into the
	// HWContext.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		// Algorithm:
		// Initialize bit shift value to 0 (or other TBD starting value).
		unsigned const startBitShift = 0;
		unsigned bitShiftIter = startBitShift;
		unsigned const MAX_LOOPS = 31;
		// Initialize PE_TX_BIT_SHIFT to zero for all ports:
		setTxRxBitShift(hwc, txShift, startBitShift);
		// bitShiftIter starts out equal to the bit shift on each port, but the
		// values will diverge eventually, because some ports settle sooner than
		// others, and some will require a 4 UI slip adjustment.
		while (bitShiftIter <= MAX_LOOPS) {
			enableFailCounters(hwc, true /*enable*/, savedPinState, savedCgenInputFiltCsr);
			// Run the pipe align pattern.
			// Pattern file has been loaded during searchRxBitShift
			unsigned const NUM_LOOPS=1;
			std::vector<int> failCounts[NUM_LOOPS];
			for (unsigned loop=0; loop<NUM_LOOPS; ++loop) {
				if (1 /*showDebug*/) {
					setupCaptureMemory(hwc, 0, 144);
				}
				loader->start("searchTxBitShiftSeq", hwc, 0.1 /*timeout*/, true /*isSendTrigger*/);
				loader->abort(hwc);
				if (showDebug) {
					dumpCaptureMemory(hwc, 0, 20, txShift);
				}
				failCounts[loop] = CheckPinFailCnt(hwc, txShift, 0);
			}

			// TODO:  save and restore fail counter enable to previous state.
			enableFailCounters(hwc, false /*disable*/, savedPinState, savedCgenInputFiltCsr);
			// Is the fail counter == zero for the current port?  If yes, the TX
			// pipe for that port is aligned.  If not, increment the TX bit shift, and
			// try again.  Increment by 1, regardless of how many fails were found.
			// If bit shift > upper limit, abort.
			bool incremented = incrementTxRxBitShift(hwc, txShift, failCounts[0]);
			if (!incremented) {
				// No failing pins, search is done.
				if (showDebug) {
					std::cout << __PRETTY_FUNCTION__  << " finished TX search at bitShiftIter = " 
						<< bitShiftIter << std::endl;

					std::cout << "All ports PE_TX_BIT_SHIFT:" << std::endl;
					Core::Resource rsrc(hwc.getResource());
					Core::Register  &reg(hwc.getRegister());
					int prevSlot=-1;
					for (MP1::MP1GroupRsrcIter rItr(rsrc, MP1::txIter); !rItr.atEnd(); ++rItr) {
						int slot = rItr.getSlotId();
						int chan = (*rItr).getInstrRelativeId();
						if (slot != prevSlot) {
							cout << endl;  // print blank line between slots
						}
						prevSlot = slot;
						reg.setResource(*rItr);
						unsigned data = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
						std::cout << "Slot " << setw(2) << slot << " chan " << setw(2) << chan
							<< " rd reg=PE_TX_BIT_SHIFT  data=0x"
							<< std::hex << data << std::dec << std::endl;
					}  // for rItr
				}  // if showDebug
				break;
			}
			if ((++bitShiftIter) > MAX_LOOPS) {
				std::ostringstream detail;
				detail << "resource = " << hwc.getResource() << ".";
				COSMOS_THROW(Cosmos::OutOfBounds, "TX bit shift search failed ", detail.str());
			}
		}
	}  // for rItr
}

// During LoadTxT0_OffsetPe, some pins had 1 or more UI subtracted from
// TX_T0_OFFSET_PE to avoid overflowing that register.  Now that the TX pipe
// alignment is (nearly) complete, we must compensate for that subtraction, by
// making an equal size change to PE_TX_BIT_SHIFT.
void MP1SetPeriod::DoTxBitShiftCompensation(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc(hwc.getResource());

	// Iterate over all selected pins
	for (MP1::MP1GroupRsrcIter rItr(rsrc, MP1::txIter); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(*rItr);  //Set reg to current resource
			int slot = (*rItr).getSlotId();
			int chan = (*rItr).getInstrRelativeId();
			// TODO:  Do we need to correct for chan 68 and 80 here?
			int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
			int const resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
			if (oneUiShiftFlag[resourceNum]) {
				// The per-pin flag contains the number of whole UI that were
				// subtracted earlier from TX_T0_OFFSET_PE.  Subtract an equal number
				// of UI here from PE_TX_BIT_SHIFT.
				int data = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
				data -= oneUiShiftFlag[resourceNum];
				cout << "DoTxBitShiftCompensation: Add " << oneUiShiftFlag[resourceNum] << " UI to PE_TX_BIT_SHIFT for "
				     << "slot " << slot << " chan " << endl;
				data = (data << PE_TX_BIT_SHIFT_VAL_OFFSET) & PE_TX_BIT_SHIFT_VAL;
				reg.write(PE_TX_BIT_SHIFT, data);
			}
	}  // rItr loop
}

// Restore hardware to the state it was in prior to RX pipe alignment.
void MP1SetPeriod::rxPipeAlignmentCleanup(Core::HWContext &hwc, double const freq)
{
	LoadTxClkDivOs(hwc, freq, MP1::restoreTxClkDivOs);
	setTxClockDivider(hwc, 1);
	AdjustFirstEdgeTiming(hwc, freq);
	setRxPipeAlignment(false);
	resyncMpatTiming(hwc);
	restorePinState(hwc);
	restoreRepRate(hwc);
	_txT0_OffsetPe.restore(hwc);
}

// RX pipe stage alignment.
// For details of the algorithm, see TornadoTiming Cal_Align44.docx or
// http://pdeng.ltxc.com/projects/mpt/Phase3_design/Software_Engineering/DCV/Pipe_Stage_Align.docx
void MP1SetPeriod::rxPipeAlignment(Core::HWContext &hwc, double const freq)
{
		FuncTracer f( __PRETTY_FUNCTION__ );
		MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
		std::string filePath = GetPatternFilePath("mpt", "searchRxBitShift.pat");
#if defined(MP1_SHOW_EXEC_TIME)
		Cosmos::CpuTickTime startTime;
		double time0, time1;
#endif

	// Stuff the hwcontext with just the RX port pins, before loading the
	// pattern.  Because the RX bit shift search operates on the port pins (0,
	// 10, 12, 20, etc.), the pattern must be loaded on those pins, which is
	// not always the same as the user-selected pins.  For example, if the
	// user selects pins 1, 13, 25, 37, this code will stuff pins 0, 12, 24,
	// and 36 as the pins to represent each port.
	// Do this here, so the hwc is the same for the try and catch block.
	Core::Resource patPins("Core::nullResourceGroup");
	for (MP1::MP1GroupRsrcIter rItr(hwc.getResource(), MP1::rxIter); !rItr.atEnd(); ++rItr) {
		patPins += *rItr;
	}
	Core::HWContext::ResourcePusher pusher(hwc, patPins);
	if (showDebug) {
		cout << __func__ << " for resources " << hwc.getResource() << endl;
	}

	try {
		//Setup
		// Load pattern in a reserved area of upper vector memory.  Do not clear
		// out any previous diag pattern data.
    setRxPipeAlignment(true);
		loader->unload(hwc);
#if defined(MP1_SHOW_EXEC_TIME)
			time0 = Cosmos::CpuTickTime().time(startTime);
#endif
		loader->load(filePath.c_str(), hwc, false /*clear*/);
#if defined(MP1_SHOW_EXEC_TIME)
			time1 = Cosmos::CpuTickTime().time(startTime);
			cout << "pattern load time = " << (time1-time0)*1e6 << " usec." << endl;
#endif
#if defined(MP1_SHOW_EXEC_TIME)
		Cosmos::CpuTickTime startTime;
		time0 = Cosmos::CpuTickTime().time(startTime);
#endif
		enableKapIosBank(hwc, true /*enable*/);
		_txT0_OffsetPe.save(hwc);
		savePinState(hwc);
		saveRepRate(hwc);
		LoadTxClkDivOs(hwc, freq, MP1::clearCalData);
		setTxT0OffsetPeForRxPipeAlign(hwc, freq);
		SetupTxClkLoopback(hwc, true);
		save40_ChanMode(hwc);
#if defined(MP1_SHOW_EXEC_TIME)
		time1 = Cosmos::CpuTickTime().time(startTime);
		cout << "RX alignment setup time = " << (time1-time0)*1e6 << " usec." << endl;
#endif

#if defined(MP1_SHOW_EXEC_TIME)
		time0 = Cosmos::CpuTickTime().time(startTime);
#endif

		// Prime the pattern burst with one "dummy" burst. This is to *hide* what appears to be FW bug.
		// Without the extra burst an intermittent failure in the user pattern is observed. The fail
		// signature shows an 8UI slip. In such cases we found that the RxPattern (as part of RxPipeAlignment)
		// produces a failcount value of 3 (or 4) however, the pattern log shows a passing pattern. This issue
		// can also be seen in the DCV software, however, root cause was never performed.
		// The intermittent fails were observed in the WFCompiler 193 period test.
		// Above comment was from Henk, see SPR 157772
		loader->start("searchRxBitShiftSeq", hwc, 0.1 /*timeout*/, true /*isSendTrigger*/);

		//Run test
		searchRxBitShift(hwc, freq, false /*_2UiSlipMode*/);
#if defined(MP1_SHOW_EXEC_TIME)
		time1 = Cosmos::CpuTickTime().time(startTime);
		cout << "searchRxBitShift time = " << (time1-time0)*1e6 << " usec." << endl;
#endif

#if defined(MP1_SHOW_EXEC_TIME)
		Cosmos::CpuTickTime startTime2;
		time0 = Cosmos::CpuTickTime().time(startTime2);
#endif
		//Cleanup
		rxPipeAlignmentCleanup(hwc, freq);
		restore40_ChanMode(hwc);
#if defined(MP1_SHOW_EXEC_TIME)
		time1 = Cosmos::CpuTickTime().time(startTime2);
		cout << "RX align cleanup time = " << (time1-time0)*1e6 << " usec." << endl;
#endif
	}
	catch (...) {
		rxPipeAlignmentCleanup(hwc, freq);
		restore40_ChanMode(hwc);
		throw;
	}
}

// Restore hardware to the state it was in prior to TX pipe alignment.
void MP1SetPeriod::txPipeAlignmentCleanup(Core::HWContext &hwc)
{
	_txT0_OffsetPe.restore(hwc);
	restoreRepRate(hwc);
	setTxPipeAlignment(false);
	restorePinState(hwc);
	enableKapIosBank(hwc, false /*disable*/);
	check4UiSlip(hwc);
}

// TX pipe stage alignment.  Must be done after RX pipe align.
void MP1SetPeriod::txPipeAlignment(Core::HWContext &hwc, double const freq)
{
	FuncTracer f( __PRETTY_FUNCTION__ );
	MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
	std::string filePath = GetPatternFilePath("mpt", "searchRxBitShift.pat");

	// Stuff the hwcontext with just the TX port pins, before loading the
	// pattern.  Because the TX bit shift search operates on the port pins (0,
	// 10, 12, 20, etc.), the pattern must be loaded on those pins, which is
	// not always the same as the user pins.  The TX port pin list differs
	// slightly from the RX pin list, so the RX resources and HWContext cannot
	// be reused.
	loader->unload(hwc);
	Core::Resource patPins("Core::nullResourceGroup");
	for (MP1::MP1GroupRsrcIter rItr(hwc.getResource(), MP1::txIter); !rItr.atEnd(); ++rItr) {
		patPins += *rItr;
	}
	// Push resource into hwc so it's the same for both the try and catch
	// blocks.
	Core::HWContext::ResourcePusher pusher(hwc, patPins);
	if (showDebug)
		cout << __func__ << " for resources " << patPins << endl;

	try {
		//Setup
		savePinState(hwc);
		setTxPipeAlignment(true);
		SetupTxDataLoopback(hwc, true);
		// SPR 155917:  4 UI slips have been seen during TX pipe alignment, so we
		// must now use the slip detector at each iteration of TX pipe alignment.
		// This establishes the baseline (initial) slip state.
		findInitialSlipState(hwc);
		_txT0_OffsetPe.save(hwc);
		LoadTxT0_OffsetPe(hwc, freq);

		loader->load(filePath.c_str(), hwc, false /*clear*/);

		//Run test
		searchTxBitShift(hwc);
		DoTxBitShiftCompensation(hwc);

		txPipeAlignmentCleanup(hwc);

		// deferred cleanup from rxPipeAlignment
	}
	catch (...) {
		txPipeAlignmentCleanup(hwc);
		throw;
	}
}

// This is a common search routine used for both initial and subsequent UI
// slip searches.
// Args
//   rsrc          - denotes a single port (phaser) to search
//   riseFallState - returns the saved 2-bit state value in this variable
//   delay         - returns the saved delay search value in this variable
//   phase         - returns the current phaser actual value
void MP1SetPeriod::searchOnePhaserDelay(Core::Resource const &rsrc,
	unsigned& riseFallState, unsigned& delay, unsigned& phase)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	// Force drive data to be zero (ignore vector memory).
	reg.write(PE_TX_FRC_MODE, (0 << PE_TX_FRC_MODE_DISABLE_OFFSET) |
		(1 << PE_TX_FRC_MODE_SEL_OFFSET));
	reg.write(PE_TX_FRC, (0 << PE_TX_FRC_DAT_OFFSET));

	unsigned data = 0;
	unsigned initialState = 0;
	unsigned const MAX_DELAY = 15;  // # of UI delays in the slip detector
	riseFallState = 0;
	delay = 0;
	while ((riseFallState == 0) && (delay <= MAX_DELAY)) {
		// Set the phaser delay.
		data  = (delay) << PE_FIFO_DLY_TST_UI_SEL_OFFSET;
		data |= PE_FIFO_DLY_TST_UI_SEL_WE;
		reg.write(PE_FIFO_DLY_TST, data);
		Core::HwStatus::TagPtr tag = reg.getTag(1 /*usec*/);
		reg.waitForTag(tag);
		// Only about 100 nsec of delay is needed for the data to propagate
		// through the slip detect circuit, but 1 usec is the minimum delay
		// available with the tag mechanism.
		// Drive a rising edge into the slip detector.
		reg.write(PE_FIFO_DLY_TST,
			(PE_FIFO_DLY_TST_STRT_WE | (1 << PE_FIFO_DLY_TST_STRT_OFFSET)));
		// This will wait for each tag (i.e. each port) sequentially.
		tag = reg.getTag(1 /*usec*/);
		reg.waitForTag(tag);
		data = reg.read(PE_FIFO_DLY_TST);
		riseFallState = (data & (PE_FIFO_DLY_TST_EDGE_F | PE_FIFO_DLY_TST_EDGE_R));
		riseFallState >>= PE_FIFO_DLY_TST_EDGE_R_OFFSET;
		// Drive a falling edge into the slip detector.
		reg.write(PE_FIFO_DLY_TST,
			(PE_FIFO_DLY_TST_STRT_WE | (0 << PE_FIFO_DLY_TST_STRT_OFFSET)));
		// TODO:  see if this delay can be eliminated.  Since the R/F state has
		// already been read, I don't think a delay is needed after the pulse is
		// complete.
		tag = reg.getTag(1 /*usec*/);
		reg.waitForTag(tag);

		// Expect initial state, before any delay change, to be 0.
		if ((delay == 0) && (riseFallState != 0)) {
			std::ostringstream detail;
			detail << "was " << riseFallState << " for slot "
						 << rsrc.getSlotId() << " chan " << rsrc.getInstrRelativeId() << ".";
			COSMOS_THROW(Cosmos::OutOfBounds,
				"Initial state of PE_FIFO_DLY_TST fall/rise bits should be zero, ",
				detail.str());
		}
		if (riseFallState != initialState) {
			// A state change was seen.
			break;
		}
		++delay;
	}
	if ((delay > MAX_DELAY) && ((Core::TesterBusIf().isSimMode() == false))) {
		std::ostringstream detail;
		detail << " for slot " << rsrc.getSlotId()
		       << " chan " << rsrc.getInstrRelativeId() << ".";
		COSMOS_THROW(Cosmos::OutOfBounds,
			"UI slip search did not find a state change.", detail.str());
	}
	if (riseFallState == 0x1) {
		std::ostringstream detail;
		detail << delay 
		       << " for slot " << rsrc.getSlotId()
		       << " chan " << rsrc.getInstrRelativeId() << ".";
		COSMOS_THROW(Cosmos::OutOfBounds,
			"UI slip detector in illegal state 0x1 at delay = ", detail.str());
	}

	phase = (reg.read(PE_TX_PHASE) & PE_TX_PHASE_ACT) >> PE_TX_PHASE_ACT_OFFSET;

	// Store the state and delay for the current port.
	if (showDebug4) {
		int slot = rsrc.getSlotId();
		int chan = rsrc.getInstrRelativeId();
		cout << "Found state " << riseFallState << " at delay "
		  << dec << setw(2) << delay
		  << " PE_TX_PHASE.ACT = " << setw(2) << phase
		  << " for slot " << setw(2) << slot
			<< " chan " << setw(2) << chan << endl;
	}
	// Restore drive data to normal mode (i.e. use vector memory).
	reg.write(PE_TX_FRC_MODE, (0 << PE_TX_FRC_MODE_DISABLE_OFFSET) |
		(0 << PE_TX_FRC_MODE_SEL_OFFSET));
}

// Determine the initial phaser setting after pipe alignment, and before
// restoring timing registers to their original state.  This setting will be
// compared with later when timing changes are made.
void MP1SetPeriod::findInitialSlipState(Core::HWContext &hwc)
{
	Core::Resource rsrc(hwc.getResource());
	Core::Register  &reg(hwc.getRegister());
	// Visit each TX resource in the hardware context.  It's up to the caller to
	// make sure that the hwc includes all ports (phasers) that may be affected
	// by a timing change, now or later in the program / session.
	for (MP1::MP1GroupRsrcIter rItr(rsrc, MP1::txIter); !rItr.atEnd(); ++rItr) {
		Core::Resource r(*rItr);
		unsigned riseFallState=0;
		unsigned delay=0;
		unsigned phaserActual=0;
		unsigned previousRiseFallState=0; 
		unsigned iDelay=0;
		int stateChangedAtDelay=-1;
		double phaserValueAtStateChange = 0.0;
		double phaserOffsetFromStart = 0.0;
		double phaserOffsetFromEnd   = 0.0;
		double const iDelayLsb = 80.0E-12;
		// Search through the Idelay range (confusingly, also called the phase) in
		// the slip detector circuit, to find the transition zone (there may be
		// none).  Always run the first loop iteration, and use the state value
		// found as the "baseline" for deciding when to exit from the for loop.
		// Although the MPAT functional spec (as of rev 0.244) shows PHASE as a
		// 6-bit field, only the low-order 5 bits are functional.  Therefore, we
		// loop from 0 to 31.
		for (iDelay=0; iDelay<32; ++iDelay) {
			Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
			Core::HWContext::ResourcePusher pushit(hwc, r);
			reg.setResource(r);

			unsigned data = (iDelay << PE_FIFO_DLY_TST_PHASE_OFFSET) & PE_FIFO_DLY_TST_PHASE;
			data |= PE_FIFO_DLY_TST_PHASE_WE;
			reg.write(PE_FIFO_DLY_TST, data);
			if (showDebug4) {
				int slot = r.getSlotId();
				int chan = r.getInstrRelativeId();
				cout << "write Idelay = 0x" << hex << data << dec << " for slot " << slot << " chan " << chan << endl;
			}
			// The 4 bins correspond to the 4 R/F states, one of which is N/A.
			// The binning is for debug / characterization, and can eventually be
			// removed.
			unsigned const NUM_BINS = 4;
			unsigned const NUM_SAMPLES = 1;
			unsigned bins[NUM_BINS] = {0, 0, 0, 0};
			for (int smpls=0; smpls<NUM_SAMPLES; ++smpls) {
				searchOnePhaserDelay(r, riseFallState, delay, phaserActual);
				if ((riseFallState < 0) || (riseFallState > 3)) {
					std::ostringstream detail;
					detail << riseFallState;
					COSMOS_THROW(Cosmos::OutOfBounds,
						"Error:  riseFallState out of range (0..3): ", "");
				}
				bins[riseFallState]++;
			}
			if (showDebug4) {
				int slot = r.getSlotId();
				int chan = r.getInstrRelativeId();
				cout << "States {0, 1, 2, 3} = {" ;
					for (int b=0; b<NUM_BINS; ++b) {
						cout << setw(3) << dec << bins[b];
					}
					cout << "} "
					<< " at delay "
					<< dec << setw(2) << delay
					<< " PE_TX_PHASE.ACT = " << setw(2) << phaserActual
					<< " at iDelay = " << iDelay
					<< " for slot " << setw(2) << slot
					<< " chan " << setw(2) << chan << endl;
			}
			//
			if (iDelay == 0) {
				previousRiseFallState = riseFallState;
			}
			if (riseFallState != previousRiseFallState) {
				stateChangedAtDelay = iDelay;
				break;  // from for loop, and do not ++iDelay
			}
		}  // for iDelay

		phaserValueAtStateChange = (phaserActual / 64.0);
		if (stateChangedAtDelay != -1) {
			// A state change was seen during the delay element search.  Increment
			// (or decrement, to stay within the range of PE_FIFO_DLY_TST_PHASE) the
			// delay value by 4 ticks (320 psec) to avoid the metastable point, and
			// then repeat the UI slip search.
			{
				// Multiply period by 1E-16 to convert to seconds, then divide by 8 to
				// convert from Seq period to UI.
				double ui = getUi(reg);
				// Calculate how far the phaser is away from start of the UI, and from
				// the end.
				phaserOffsetFromStart  = phaserValueAtStateChange * ui;
				phaserOffsetFromEnd    = (ui - phaserOffsetFromStart);
				phaserOffsetFromStart /= iDelayLsb;
				phaserOffsetFromEnd   /= iDelayLsb;
			}
			if ((iDelay - phaserOffsetFromEnd) >= 5) {
				// Convert to 80 psec ticks (the nominal LSB weight of the
				// programmable delay element), and add 4 ticks (320 psec).
				phaserOffsetFromEnd += 5.0;
				iDelay -= rint(phaserOffsetFromEnd);
				if (showDebug4) {
					cout << "Decr programmable delay by "
						<< rint(phaserOffsetFromEnd) * (iDelayLsb*1e12) << " psec." << endl;
				}
			}
			else if ((iDelay + phaserOffsetFromStart) <= 26) {
				// Convert to 80 psec ticks (the nominal LSB weight of the
				// programmable delay element), and add 4 ticks (320 psec).
				phaserOffsetFromStart += 5.0;
				iDelay += rint(phaserOffsetFromStart);
				if (showDebug4) {
					cout << "Incr programmable delay by "
						<< rint(phaserOffsetFromStart) * (iDelayLsb*1e12) << " psec." << endl;
				}
			}
			else {
				int lowError  = ((iDelay - phaserOffsetFromEnd));
				int highError = 31 - ((iDelay + phaserOffsetFromStart));
				if (abs(lowError) > abs(highError)) {
					iDelay = 31;
				}
				else {
					iDelay = 0;
				}
				if (showDebug4) {
					std::ostringstream detail;
					detail << "Full 5-tap delay compensation is not possible.  Setting iDelay to " 
							 << iDelay << " for"
							 << " slot = "              << (*rItr).getSlotId()
							 << " chan = "              << (*rItr).getInstrRelativeId() ;
					cout << detail.str() << endl;
				}
			}
		}
		else {
			// No state change was seen during the iDelay search.  Calculate the
			// fraction of a UI by which the phaser is offset from zero.
			// This places the delay element away from the metastable point, for
			// now, and also in case PE_TX_BIT_SHIFT is adjusted later.
			iDelay = ((phaserValueAtStateChange) * 31);
		}
		// Write the new programmable delay value to hdw.
		unsigned data = (iDelay << PE_FIFO_DLY_TST_PHASE_OFFSET) & PE_FIFO_DLY_TST_PHASE;
		data |= PE_FIFO_DLY_TST_PHASE_WE;
		reg.write(PE_FIFO_DLY_TST, data);
		if (showDebug4) {
			int slot = r.getSlotId();
			int chan = r.getInstrRelativeId();
			cout << "write Idelay = 0x" << hex << data << dec << " for slot " << slot << " chan " << chan << endl;
		}

		// After changing the programmable delay (iDelay), the search for the
		// rise/fall transition state must be run again.
		{
			Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
			Core::HWContext::ResourcePusher pushit(hwc, r);
			reg.setResource(r);

			// The 4 bins correspond to the 4 R/F states, one of which is N/A.
			// The binning is for debug / characterization, and can eventually be
			// removed.
			unsigned const NUM_BINS = 4;
			unsigned const NUM_SAMPLES = 1;
			unsigned bins[NUM_BINS] = {0, 0, 0, 0};
			for (int smpls=0; smpls<NUM_SAMPLES; ++smpls) {
				searchOnePhaserDelay(r, riseFallState, delay, phaserActual);
				if ((riseFallState < 0) || (riseFallState > 3)) {
					std::ostringstream detail;
					detail << riseFallState;
					COSMOS_THROW(Cosmos::OutOfBounds,
						"Error:  riseFallState out of range (0..3): ", "");
				}
				bins[riseFallState]++;
			}
			if (showDebug4) {
				int slot = r.getSlotId();
				int chan = r.getInstrRelativeId();
				cout << "States {0, 1, 2, 3} = {" ;
					for (int b=0; b<NUM_BINS; ++b) {
						cout << setw(3) << dec << bins[b];
					}
					cout << "} "
					<< " at delay "
					<< dec << setw(2) << delay
					<< " PE_TX_PHASE.ACT = " << setw(2) << phaserActual
					<< " at iDelay = " << iDelay
					<< " for slot " << setw(2) << slot
					<< " chan " << setw(2) << chan << endl;
			}
		}

		int resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
		stateMap[resourceNum] = riseFallState;
		delayMap[resourceNum] = delay;
		txPhaseMap[resourceNum] = phaserActual;

	}  // for rItr
}

// Return the initial phaser state (rising/falling bits and UI delay value)
// that was determined during the initial search immediately after pipe
// alignment.
// Args:
//   rsrc    - must to refer to a single resource (i.e. ResourceItem),
//             and must be one of the ports that was searched during a
//             previous call to findInitialSlipState
//   RFstate - returns the saved 2-bit state value in this variable
//   delay   - returns the saved delay search value in this variable
//   phase   - returns the saved phase search value in this variable
void MP1SetPeriod::getInitialPhaserState(Core::Resource const &rsrc,
	unsigned& RFstate, unsigned& delay, unsigned& phase)
{

	if (Core::TesterBusIf().isSimMode() == true) {
		RFstate = 0;
		delay   = 0;
		phase   = 0;
		return;
	}

	// Visit each TX resource in the hardware context.  It's up to the caller to
	// make sure that the rsrc includes all ports (phasers) that may be affected
	// by a timing change, now or later in the program / session.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Store the state and delay for the current port.
		int resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
		if ((stateMap.find(resourceNum)   == stateMap.end()) ||
			  (delayMap.find(resourceNum)   == delayMap.end()) ||
			  (txPhaseMap.find(resourceNum) == txPhaseMap.end())) {
			COSMOS_THROW(Cosmos::OutOfBounds,
				"getInitialPhaserState:  map lookup failed.", "");
		}
		RFstate = stateMap[resourceNum];
		delay   = delayMap[resourceNum];
		phase   = txPhaseMap[resourceNum];

	}  // for rItr
}

// Set (update) the saved initial phaser state (rising/falling bits and UI
// delay value).  Anytime a new adjustment of the UI slip behavior is
// performed, the new results replace the old saved results.
// Args:
//   rsrc    - must to refer to a single resource (i.e. ResourceItem),
//             and must be one of the ports that was searched during a
//             previous call to findInitialSlipState
//   RFstate - 2-bit state value 
//   delay   - delay search value
//   phase   - phase search value
void MP1SetPeriod::setInitialPhaserState(Core::Resource const &rsrc,
	unsigned RFstate, unsigned delay, unsigned phase)
{

	// Visit each TX resource in the hardware context.  It's up to the caller to
	// make sure that the hwc includes all ports (phasers) that may be affected
	// by a timing change, now or later in the program / session.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Store the state and delay for the current port.
		int resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
		stateMap[resourceNum]   = RFstate;
		delayMap[resourceNum]   = delay;
		txPhaseMap[resourceNum] = phase;

	}  // for rItr
}



namespace {


// The map is statically initialized (at compile time).
bool mapBuilt = false;
typedef std::tuple<int,int,int,int> mapkey;
std::map<mapkey, int> uiAdjustMap = {
	// The 4 sub-parts of key are defined as:
	//   Current Phaser Delay - Initial Delay (typically 0, +1 or -1)
	//   R/F bits initial state (from PE_FIFO_DLY_TST)
	//   R/F bits current state
	//   PE_TX_PHASE actual value bits (current val <, ==, or > than initial val)
	//         -1, 0, or +1, respectively.
	// The action is the second of each pair in the map:
	//   0 = do nothing
	//   other = required adjustment to PE_TX_BIT_SHIFT
	// Values not in the map are treated as error conditions.

	// For the cases where new pipe delay == initial pipe delay, new R/F bit
	// state == initial R/F bit state, and TX_PHASE is don't-care.  Action is do
	// nothing (no UI slip).
	{pair<mapkey,int>(mapkey( make_tuple( 0, 0, 0,  0) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 0, 0,  0) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 2, 2,  0) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 3, 3,  0) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 0, 0, -1) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 2, 2, -1) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 3, 3, -1) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 0, 0,  1) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 2, 2,  1) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 3, 3,  1) ),  0)},

	// For the case where new pipe delay == initial pipe delay, R/F bit changed
	// from 0x2 to 0x3, and new TX_PHASE > old TX_PHASE.
	// state == initial R/F bit state.  Action is do nothing (2 UI slip).
	{pair<mapkey,int>(mapkey( make_tuple( 0, 2, 3,  1) ),  0)},
	// New pipe delay == initial pipe delay, R/F bit changed from 0x2 to 0x3,
	// and new TX_PHASE < old TX_PHASE.
	{pair<mapkey,int>(mapkey( make_tuple( 0, 2, 3, -1) ),  0)},

	// New pipe delay == initial pipe delay, R/F bit changed from 0x3 to 0x2,
	// and TX_PHASE is don't-care.  Action is do nothing (saw 2UI shift).
	{pair<mapkey,int>(mapkey( make_tuple( 0, 3, 2,  0) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 2, 3,  0) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 3, 2, -1) ),  -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 0, 3, 2,  1) ),  0)},

	// New pipe delay == (initial pipe delay + 1), R/F bit state unchanged and
	// TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT by 4 (saw 2UI
	// shift).
	{pair<mapkey,int>(mapkey( make_tuple( 1, 0, 0,  0) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 2, 2,  0) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 3, 3,  0) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 0, 0, -1) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 2, 2, -1) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 3, 3, -1) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 0, 0,  1) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 2, 2,  1) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 3, 3,  1) ), -4)},

	// New pipe delay == (initial pipe delay + 1), R/F bit state changed from
	// 0x3 to 0x2, and TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT
	// by 4 (saw 4UI shift).
	{pair<mapkey,int>(mapkey( make_tuple( 1, 3, 2,  0) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 3, 2, -1) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 3, 2,  1) ), -4)},

	// New pipe delay == (initial pipe delay + 1), R/F bit state changed from
	// 0x2 to 0x3, and TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT
	// by 4 (saw 6UI shift).
	{pair<mapkey,int>(mapkey( make_tuple( 1, 2, 3,  0) ),  0)},
	{pair<mapkey,int>(mapkey( make_tuple( 1, 2, 3, -1) ), -4)},
	// Change rule per email from Henk Zantmann, 2015-01-21
	{pair<mapkey,int>(mapkey( make_tuple( 1, 2, 3,  1) ),  0)},

	// New pipe delay == (initial pipe delay + 2), R/F bit state changed from
	// 0x3 to 0x2, and TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT
	// by 4 (saw 6UI shift).
	{pair<mapkey,int>(mapkey( make_tuple( 2, 3, 2,  0) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 3, 2, -1) ), -4)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 3, 2,  1) ), -4)},

	// New Phaser delay < initial phaser delay.  Do nothing.
	{pair<mapkey,int>(mapkey( make_tuple(-1, 3, 2, -1) ),  0)},
	// New TX phase == prev TX phase.  Saw 2 UI jump, adjust by 4.
	{pair<mapkey,int>(mapkey( make_tuple(-1, 3, 2,  0) ),  0)},

	// This is to handle jumps (FIFO was clocked twice), as opposed to the
	// more common slips (FIFO got deeper).
	{pair<mapkey,int>(mapkey( make_tuple(-1, 2, 2,  0) ),  4)},
	{pair<mapkey,int>(mapkey( make_tuple(-1, 2, 2, -1) ),  4)},
	{pair<mapkey,int>(mapkey( make_tuple(-1, 2, 2,  1) ),  4)},
	{pair<mapkey,int>(mapkey( make_tuple(-1, 3, 3,  0) ),  4)},
	{pair<mapkey,int>(mapkey( make_tuple(-1, 3, 3, -1) ),  4)},
	{pair<mapkey,int>(mapkey( make_tuple(-1, 3, 3,  1) ),  4)},

	{pair<mapkey,int>(mapkey( make_tuple(-2, 2, 2,  0) ),  8)},
	{pair<mapkey,int>(mapkey( make_tuple(-2, 2, 2, -1) ),  8)},
	{pair<mapkey,int>(mapkey( make_tuple(-2, 2, 2,  1) ),  8)},
	{pair<mapkey,int>(mapkey( make_tuple(-2, 3, 3,  0) ),  8)},
	{pair<mapkey,int>(mapkey( make_tuple(-2, 3, 3, -1) ),  8)},
	{pair<mapkey,int>(mapkey( make_tuple(-2, 3, 3,  1) ),  8)},

	// These rules deal with 8, 12, and 16 UI jumps.  2015-03-10
	{pair<mapkey,int>(mapkey( make_tuple( 2, 2, 2,  0) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 3, 3,  0) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 0, 0, -1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 2, 2, -1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 3, 3, -1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 0, 0,  1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 2, 2,  1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 3, 3,  1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 2, 2, 3, -1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 3, 2,  0) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 3, 2, -1) ), -8)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 3, 2,  1) ), -8)},

	{pair<mapkey,int>(mapkey( make_tuple( 3, 0, 0,  0) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 2, 2,  0) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 3, 3,  0) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 0, 0, -1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 2, 2, -1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 3, 3, -1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 0, 0,  1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 2, 2,  1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 3, 3,  1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 3, 2, 3, -1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 4, 3, 2,  0) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 4, 3, 2, -1) ), -12)},
	{pair<mapkey,int>(mapkey( make_tuple( 4, 3, 2,  1) ), -12)},

	{pair<mapkey,int>(mapkey( make_tuple(-3, 2, 2,  0) ), 12)},
	{pair<mapkey,int>(mapkey( make_tuple(-3, 2, 2, -1) ), 12)},
	{pair<mapkey,int>(mapkey( make_tuple(-3, 2, 2,  1) ), 12)},
	{pair<mapkey,int>(mapkey( make_tuple(-3, 3, 3,  0) ), 12)},
	{pair<mapkey,int>(mapkey( make_tuple(-3, 3, 3, -1) ), 12)},
	{pair<mapkey,int>(mapkey( make_tuple(-3, 3, 3,  1) ), 12)},

};

// TODO:  consider using boost flat_map, it's more efficient.

};


// Check to see if the phaser pipe alignment has changed.  If it has changed,
// this routine will make a compensating adjustment.  This routine should
// be called after any change to the TX timing engine.  That means a write to
// any of the following registers:
//   TO_OFFSET_CM
//   STARTUP_DLY
//   ST_LAT_DLY
//   TX_T0_OFFSET_PE
//   TX_PORT2PORT_DESKEW
//   PE_TX_BIT_SHIFT
//   PE_TX_PHASE
//   TX_CLK_DLY_OS
//   TX_CLK_DIV_OS
//   TX_PE_CLK_DLY_ADJ
//   TX_PE_PHASE_ADJ
//
// It is necessary to call this routine after making a timing change, and
// before running a pattern burst.  If multiple timing registers are being
// changed, it is sufficient to call this routine once, after the last
// register write.
// Args:
//    hwc - the caller is responsible for passing in a hardware context that
//          includes all ports (phasers) where timing was adjusted.
void MP1SetPeriod::check4UiSlip(Core::HWContext &hwc)
{
	FuncTracer f( __PRETTY_FUNCTION__ );
	// SPR 155917:  4 UI slips have been seen during TX pipe alignment, so we
	// must now run the slip detector at each iteration of TX pipe alignment.
	if (isCalibrationProgram() || isRxPipeAlignment()) {
		// Do not run the UI slip characterization for timing cal, nor when RX
		// pipe alignment is running.
		return;
	}

	Core::Resource rsrc(hwc.getResource());
	Core::Register  &reg(hwc.getRegister());
	// Visit each TX resource in the hardware context.  It's up to the caller to
	// make sure that the hwc includes all ports (phasers) that may be affected
	// by a timing change, now or later in the program / session.
	//
	// Channels 0 and 10 (port relative) are used to represent each FPGA
	// port.  PE_TX_PHASE has one instance per FPGA port, plus 2
	// more "special" clock pins (69,81).
	for (MP1::MP1GroupRsrcIter rItr(rsrc, MP1::txIter); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		unsigned riseFallState=0, initialState=0;
		int delay=0, initialDelay=0;
		int phase=0, initialPhase=0;
		unsigned u_initialDelay=0, u_initialPhase=0;
		searchOnePhaserDelay(*rItr, riseFallState, u_initialDelay, u_initialPhase);
		delay = u_initialDelay;
		phase = u_initialPhase;
		int resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
		getInitialPhaserState(*rItr, initialState, u_initialDelay, u_initialPhase);
		initialDelay = u_initialDelay;
		initialPhase = u_initialPhase;

		// Compare the current phaser state with the initial (setPeriod) state,
		// and take action accordingly.
		int ph=0;
		if ((phase-initialPhase) > 0) 
			ph = 1;
		else if ((phase-initialPhase) < 0) 
			ph = -1;
		mapkey k = make_tuple(static_cast<int>(delay-initialDelay),
			static_cast<int>(initialState), static_cast<int>(riseFallState), ph);
		int action = 0;
		if (uiAdjustMap.find(k) == uiAdjustMap.end()) {
			reg.setResource(*rItr);
			unsigned data = reg.read(PE_FIFO_DLY_TST);
			unsigned iDelay = (data & PE_FIFO_DLY_TST_PHASE) >> PE_FIFO_DLY_TST_PHASE_OFFSET;
			std::ostringstream detail;
			detail << " initial R/F state = " << initialState
			       << " new R/F state = "     << riseFallState
			       << " initial delay = "     << initialDelay
			       << " new delay = "         << delay
			       << " initial tx phase = "  << initialPhase
			       << " new tx phase = "      << phase
			       << " iDelay = "            << iDelay
			       << " slot = "              << (*rItr).getSlotId()
						 << " chan = "              << (*rItr).getInstrRelativeId() ;
#if 0
			COSMOS_THROW(Cosmos::OutOfBounds,
				"check4UiSlip:  detected illegal state change.  ", detail.str());
#else
#if defined(DEBUG)
			if (!Core::TesterBusIf().isSimMode())
				cout << "check4UiSlip:  detected illegal state change.  " <<  detail.str() << endl;
#endif
			int action = 0;
#endif
		} else {
			action = uiAdjustMap[k];
		}
		if (action) {
			// Adjust the bit shift only if the required adjustment from the map
			// lookup is non-zero.  The adjustment is done on a per-phaser basis.
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(*rItr);
			int bitShift = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL)
				>> PE_TX_BIT_SHIFT_VAL_OFFSET;
			// Display the message if debug mode is set, or if decrementing will
			// result in a negative bit shift value.
			if (showDebug4) {
				cout << "Changing bit shift from " << hex << setw(2) << bitShift ;
			}
			bitShift += action;
			if (bitShift < 0) {
				cout << " Tried to set bitShift to " << setw(3) << bitShift
						 << " for slot " << dec << setw(2) << (*rItr).getSlotId()
						 << " chan "  << (*rItr).getInstrRelativeId() << endl;
				bitShift = 0;
			}
			if (showDebug4) {
				// TODO:  use a helper to iterate through the elements of the tuple
				// when printing.  See http://en.cppreference.com/w/cpp/utility/tuple/tuple_cat
				cout << " to " << setw(2) << bitShift
						 << " for slot " << dec << setw(2) << (*rItr).getSlotId()
						 << " chan "  << (*rItr).getInstrRelativeId()
						 << " key { ";
							 cout << setw(2) << get<0>(k) << ", ";
							 cout << setw(2) << get<1>(k) << ", ";
							 cout << setw(2) << get<2>(k) << ", ";
							 cout << setw(2) << get<3>(k) << ", ";
						 cout << " } " << endl;
			}
			bitShift = (bitShift << PE_TX_BIT_SHIFT_VAL_OFFSET) & PE_TX_BIT_SHIFT_VAL;
			reg.write(PE_TX_BIT_SHIFT, bitShift);
			hwc.usDelay() |= reg.getTag(1).get();   // 1 usec delay
		}
		// Reset initial state equal to the new state
		setInitialPhaserState(*rItr, riseFallState, delay, phase);

	}  // for rItr
	hwc.usDelay().wait();  // wait for all ports (writes) to complete
}


namespace {
// This class exists to make sure cleanup gets done upon exit from
// MP1SetPeriod::check2UiSlip(), regardless of how the function exists (via
// return, or via exception).
class Check2UiSlipCleanup {
	public:
	~Check2UiSlipCleanup() {
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		MP1SetPeriod *mp1Per = MP1SetPeriod::instance();
		mp1Per->setChecking2Ui(false);
		// TODO: Is hwc correct here?  Must ResourcePusher before creating the Check2UiSlipCleanup object.
		mp1Per->restoreRepRate(hwc);
		mp1Per->getTxT0_OffsetPeObject()->restore(hwc);  // _txT0_OffsetPe->restore(hwc);
		mp1Per->enableKapIosBank(hwc, false /*disable*/);
		mp1Per->restorePinState(hwc);
		mp1Per->restore40_ChanMode(hwc);
		// Do we need to disconnect the loopback at the end?  Neither DCV nor sys
		// software currently do this, and it seems to work without it.
		// mp1Per->SetupTxDataLoopback(hwc, false);
	}
};
};

namespace {

	// Channels to skip .  The negative side of each
	// differential pair is skipped, and there are also some pins that are
	// disabled for user patterns.
	std::set<int> skipList = {9, 11, 21, 23, 33, 35, 45, 47,
		57, 59, 68, 69, 71, 80, 81, 83};

};

// Check to see if a 2 UI slip in the receive pipeline has occurred.  If it
// has, this routine will make a compensating adjustment.  This routine should
// be called after any change to the TX timing engine.  See list of affected
// registers in check4UiSlip.
// Args:
//    hwc - the caller is responsible for passing in a hardware context that
//          includes all ports (phasers) where timing was adjusted.
void MP1SetPeriod::check2UiSlip(Core::HWContext &hwc)
{
	FuncTracer f( __PRETTY_FUNCTION__ );
	Core::Resource rsrc(hwc.getResource());
	Core::Register  &reg(hwc.getRegister());

	if (isCalibrationProgram() || isRxPipeAlignment()
		|| isTxPipeAlignment() || isChecking2Ui()) {
		// Do not run the UI slip characterization for timing cal, nor when either
		// RX or TX pipe alignment is running, nor if check2UiSlip is already in
		// progress on the call stack.
		return;
	}
	setChecking2Ui(true);

	savePinState(hwc);
	enableKapIosBank(hwc, true /*enable*/);
	_txT0_OffsetPe.save(hwc);
	saveRepRate(hwc);
	save40_ChanMode(hwc);

	// Actual cleanup occurs when this obj goes out of scope.  Don't create the
	// object until all of the setups have been done.
	Check2UiSlipCleanup cleanupObj;

	double freq = 1.0 / getUi(reg);
	LoadTxT0_OffsetPeFor2UiSlip(hwc, freq);

	check4UiSlip(hwc);

	// Channels 0 and 10 (port relative) are used to represent each FPGA
	// port.  PE_TX_PHASE has one instance per FPGA port, plus 2
	// more "special" clock pins (69,81).
	for (MP1::MP1GroupRsrcIter rItr(rsrc, MP1::txIter); !rItr.atEnd(); ++rItr) {
		int resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
		reg.setResource(*rItr);
		int const slot = (*rItr).getSlotId();
		int const chan = (*rItr).getInstrRelativeId();
		if (skipList.find(chan) != skipList.end())
			continue;

		// Save PE_TX_BIT_SHIFT
		savedPeTxBitShift[resourceNum] = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL)
			>> PE_TX_BIT_SHIFT_VAL_OFFSET;

		// If it was necessary to reduce TX_T0_OFFSET_PE by 1 or more UI, increase
		// the value now in PE_TX_BIT_SHIFT by that number of UI.
		unsigned peTxBitShift = savedPeTxBitShift[resourceNum] + oneUiShiftFlag[resourceNum];
		reg.write(PE_TX_BIT_SHIFT, (peTxBitShift << PE_TX_BIT_SHIFT_VAL_OFFSET));
		Core::HWContext::ResourcePusher pushit(hwc, (*rItr));
		SetupTxDataLoopback(hwc, true);
		// unsigned peRxBitShift = (reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL) >> PE_RX_BIT_SHIFT_VAL_OFFSET;
		searchRxBitShift(hwc, freq, true /*_2UiSlipMode*/);
	}  // for rItr


	restorePeTxBitShift(hwc);
	hwc.usDelay().wait();  // wait for all ports (writes) to complete
	check4UiSlip(hwc);
}

// Program TX / RX timing cal values (AKA bit cell alignment) into the
// hardware.   There are cal values for four different frequencies, and 193
// possible user periods, so linear interpolation will be used to calculate
// the proper cal values. 
// Args:
//  period - Sequencer period in units of 1/10 femtosecond
//  hwc    - Hardware context (MP1 boards to be updated)
void MP1SetPeriod::loadBitCellAlignment(unsigned const period,
	Core::HWContext &hwc)
{
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
			int slot = (*sItr).getSlotId();
			Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
			MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
				LTXC::Core::InstrCal::PREVIOUS_CALMODE));
			Core::HWContext::ResourcePusher pushit(hwc, *sItr);
			Core::Register &reg(hwc.getRegister());
			reg.setResource(*sItr);

			// Convert Sequencer period (75000000 <= period <= 150000000) to DUT
			// frequency (533e+6 <= f <= 1066.67)
			double f = (8.0/(period*1.0e-16));
			calData.timing.setTargetFrequency(f);
			calData.timing.bitCellVern0.writeDataToHw(hwc);
			calData.timing.bitCellPhaserMod.writeDataToHw(hwc);
	}  // for sItr

	return;
}

// Note that the instrument disables Msync upon receipt of the event.
void MP1SetPeriod::enableMsync(Core::HWContext &hwc, DCV::msyncEnum msyncType, bool enable)
{
	using namespace PHX_MP1::SEG0::CPIN;
	const unsigned int seg0 = 0;
	// Define register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());

	if (showDebug && (msyncType == DCV::moonMsync)) {
		// TODO:  enhance to show debug info for pattern start msync.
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
		unsigned int addr=0;
		unsigned int data=0;
		unsigned int mask=0;
		if (enable) {
			mask = 0xFFFFFFFF;
		}
		switch (msyncType) {
		case DCV::moonMsync:
			addr = TGEN_MOON_REF50_CNT;
			// Enable & disable of moon counter reset is now done in
			// EvsEventHandler.cpp, as part of the pre-msync and post-msync event.
			data = 0;
			break;
		case DCV::patStartMsync:
			addr = PAT_START_MOON_CNT;
			data = (PAT_START_MOON_CNT_MSYNC_EN_WE | (mask & PAT_START_MOON_CNT_MSYNC_EN));
			break;
		// No default, let the compiler warn of missing cases!
		};
		// Enable or Disable receipt of MSYNC (i.e.  enable re-syncing of the moon
		// counters) for the desired boards only, so concurrent test will work
		// properly.
		reg.write(addr, data);
		// force delay before msync is launched
		hwc.usDelay() |= reg.getTag(1).get();
	}  // for sItr
	// This will wait for all segments at one time.  They delays were queued
	// within the slot loop above.
	hwc.usDelay().wait();
}

void MP1SetPeriod::initForMoonAlign(Core::HWContext &hwc, 
			int ref50_moon_cnt,
			int seq_moon_cnt,
			int moon_period)        // in nanoseconds
{
	// Define register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());
	clearPOWCache();

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());

		// Clear the moon count registers, and enable receipt of MSYNC (i.e.
		// enable re-syncing of the moon counters) for the desired boards only,
		// so concurrent test will work properly.
		reg.write(TGEN_MOON_REF50_CNT, (TGEN_MOON_REF50_CNT_CVAL_WE | 0));
		reg.write(TGEN_MOON_TREF_CNT, 0);
		reg.write(TGEN_MOON_DDS_CNT, 0);
		reg.write(TGEN_MOON_CAL_CNT, 0);
		// Used to delay Msync with respect to other instruments.  Reserved for
		// future use.
		reg.write(MSYNC_DLY, 0);
		// Conditionally override the
		// setting of ST_LAT_DLY that was programmed in the phx_mp1 config driver.
		if (isCalibrationProgram()) {
			// Do not program the pattern start delay for timing calibration tasks:
			// when combined arithmetically with other offsets used in timing cal,
			// this can cause an overflow in the 14-bit PE_clk_dly adder.  The
			// ST_LAT_DLY offset is only needed for running patterns on mixed
			// digital types (e.g. slot cal), so it is safe to clear it for MP1
			// timing cal tasks.
			reg.write(ST_LAT_DLY, 0);
		}
		else {
			reg.write(ST_LAT_DLY, MP1_TO_DPIN96_POST_MOON_LATENCY);
		}
		// Define a tag for delay purposes,
		// force delay before msync is launched
		hwc.usDelay() |= reg.getTag(1).get();

		// Input periods are expressed in nanosec.  Output values are integer clock
		// counts.  Subtract one from count values, because the hardware
		// registers use zero-based counts.
		//getMoonCounts(moon_50_d5_period, iSeqPeriod, ref50_moon_cnt, seq_moon_cnt, moon_period);
		reg.write(TGEN_MOON_REF50_CNT, TGEN_MOON_REF50_CNT_CVAL_WE | (ref50_moon_cnt - 1));
		// TODO: TREF moon count currently tracks REF50 moon count, but must
		// eventually be independent.
		reg.write(TGEN_MOON_TREF_CNT, (ref50_moon_cnt - 1));
		reg.write(TGEN_MOON_DDS_CNT, seq_moon_cnt - 1);

		// Set phase delay to middle of range.  Coarse alignment does not adjust
		// the phase delay, but fine align must start with the same known delay
		// used during coarse align.  It cannot start with zero, because that
		// leaves no adjustment room on the low end.
		writePOW((*sItr).getSlotId(), reg, hwc, initialPhaseDelay, moon_period, -1);
	}  // for sItr
	// This will wait for all segments at one time.  The delays were queued
	// within the slot loop above.
	hwc.usDelay().wait();
}

// Align the Sequencer clock to the 50 MHz reference clock from the
// backplane, per the procedure specified in the MPT functional spec.
// The input period is the Sequencer period, or 1/8 of the DUT period.
void MP1SetPeriod::moonAlignCoarse(unsigned int const iSeqPeriod,
     Core::HWContext &hwc,
		 int moon_period)   // in nanosec
{
	// Define register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());

	// The Mysnc event is now issued by the global driver, for all instruments.

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());

		if (showDebug) {
			// Check that the flip-flop output is high (DDS moon clk leads REF50 moon
			// clk) after Msync and before enabling the adjust loop.
			bool loopStatus = checkMoonCtlMaskStatus(hwc);
				std::cout << ",";
			for (int ii=0; (ii<100) && (loopStatus != true); ii++) {
				// No need to std::cout.flush, we don't need to see the dots in real-time.
				loopStatus =  checkMoonCtlMaskStatus(hwc);
					std::cout << ",";
			}
				std::cout << std::endl;
			if (loopStatus != true) {
				std::cout << "TGEN_CTL_MOON_CTL_MSK flip-flop was 0, expected 1 !!" << std::endl;
			}
			std::cout << "TGEN_MOON_REF50_CNT = 0x" << std::hex << reg.read(TGEN_MOON_REF50_CNT) << std::endl;
			std::cout << "TGEN_MOON_TREF_CNT = 0x" << std::hex << reg.read(TGEN_MOON_TREF_CNT) << std::dec << std::endl;
			std::cout << "TGEN_MOON_DDS_CNT = 0x" << reg.read(TGEN_MOON_DDS_CNT) << std::endl;
		}

		// Coarse (major moon) alignment.
		// Enable the automatic alignment state machine for each Tornado board.
		// Need to wait at least one moon period before enabling adjustment loop.
		// The synchronizing read occurred above.
		//Cosmos::MicroSecDelay::wait((moon_period * 2 / 1000));
		//reg.setResource(hwc.getResource());
		unsigned int data = (TGEN_CTL_PH_ADJ_LOOP_ERR | TGEN_CTL_PH_ADJ_LOOP_EN_WE | TGEN_CTL_PH_ADJ_LOOP_EN);
		(void) reg.write(TGEN_CTL, data);
		hwc.usDelay() |= reg.getTag(10).get();
		// TODO:  move this wait outside the slot loop, so we wait for all brds in
		// parallel.  Then, use a second slot (or segment) loop to read the TGEN
		// busy status for each board.
		hwc.usDelay().wait();  // Wait for write to complete, and for state machine to start.

		// Wait for alignment to complete.  This must be done on a per-slot or
		// per-segment basis.
		// 2013-08-26, bwhite.  The delay here is variable (as is expected for the
		// moon alignment process).  As measured with CPU polling of the
		// PH_ADJ_LOOP_STAT bit, I've seen it take anywhere from 1 to 6 loop
		// iterations, where the loop time is dominated by the time required to
		// read the TGEN_CTL register contents (5 usec ??).
		bool tgenStat = checkTgenBusyStatus(reg, (*sItr).currRegisterBus());
		unsigned numLoops = 1;
		for (unsigned ii=0; (ii<30) && (tgenStat); ii++) {
			tgenStat = checkTgenBusyStatus(reg, (*sItr).currRegisterBus());
			++numLoops;
		}
		if (showDebug) {
			for (unsigned ii=0; (ii<numLoops); ii++) {
					std::cout << "." ;
				}
				std::cout << std::endl;
		}
		if ((Core::TesterBusIf().isSimMode() == false) && (tgenStat)) {
			std::string detail("");
			COSMOS_THROW(Cosmos::OutOfBounds, "Coarse moon alignment timed out.", detail);
		}
		// Check to see if Moon control Flip-flop is in the expected state after
		// coarse alignment.  To improve end-user execution time, don't check this
		// in an optimized build.
		if (showDebug) {
			unsigned const NSAMPLES = 6;
			unsigned mask_count=0;
			for (unsigned ii=0; ii<NSAMPLES; ii++) {
				if ((reg.read(TGEN_CTL) & TGEN_CTL_MOON_CTL_MSK) != 0) {
					++mask_count;
				}
			}  // for ii
			if (mask_count == NSAMPLES) {
				// Some toggling of the flip-flop output is to be expected.  It is only
				// considered an error if it stays high for an extended length of time.
				// With max moon period expected to be 10 usec, this should give us
				// samples over at least 3 moon periods.
				COSMOS_THROW(Cosmos::OutOfBounds, "TGEN_CTL_MOON_CTL_MSK is 1, expected 0!", "");
			}
		}  // showDebug

		// Disable the state machine.
		data = (TGEN_CTL_PH_ADJ_LOOP_EN_WE | 0);
		reg.write(TGEN_CTL, data);

#if defined(DEBUG)
		// This bit was reported as an intermittent error condition in SPR 155487,
		// and later found to be not reproducible, when tested with MPAT 1.4.33.
		// I am leaving the check for this condition enabled in debug builds, as a
		// warning message, not an exception, in case the error comes back in the
		// future.  It is treated as a warning, because it does not seem to cause
		// a problem with moon alignment.
		if ((reg.read(TGEN_CTL) & TGEN_CTL_PH_ADJ_LOOP_ERR) != 0) {
			cout << "TGEN_CTL_PH_ADJ_LOOP_ERR = 1 !!!" << endl;
		}
#endif
	}  // for sItr

	// No need to store the moon counter values in a cal file.  Just leave them
	// in the counters.
	return;
}

// Lookup table for phase change vs. required settling delay.
// Values were obtained from PLL_PhaseResponse.xlsx (created by Warren N.)
typedef struct {
	double const phaseChange;   // in degrees
	unsigned const delay;       // in microseconds
} DdsDelayStruct;
DdsDelayStruct ddsDelay[] = {
	{90.0,    5},
	{45.0,    4},
	{22.5,    4},
	{11.25,   3},
	{5.625,   2},
	{2.8125,  2},
	{1.40625, 2},
};


// Compute the proper DDS settling delay based on phase change and moon
// period.  Then, wait that much time.
// Args:
//     hwc - testerbus HWContext
//     phase (delay) in LSBs (4.88 psec)
//     moon_period in nanosec
void MP1SetPeriod::DdsSettlingDelay(
     Core::HWContext &hwc, unsigned int phase, int moon_period)
{
	// TODO:  See PLL_PhaseResponse.xlsx (created by Warren N.) for a graph of
	// phase change vs. settling delay.  In the meantime, use the worst-case
	// delay.
	unsigned int const phase_delay = 1; // in microseconds
	// Allow enough delay to cover 2 moon periods.
	unsigned int const moon_delay = (moon_period / 1000) * 1; // in microseconds
	// Define register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(*segItr);
		// Define a tag for delay purposes.  The delay will be relative to the
		// time the register write occurs on the SegBus side of the CPI.
		// If the down-stream FPGA can have a significant delay you need to
		// account for this also.
		//
		// The greater of the two numbers is probably sufficient delay.
		unsigned int dly = std::max(phase_delay, moon_delay);
		hwc.usDelay() |= reg.getTag(dly).get();
	}
	hwc.usDelay().wait();  // This will wait for all segments at one time.
}

// Read the PLL lock error status from the DDS CFR1 register.  Once a lock
// error occurs, the bit stays set until the register is read.  See the AD9956
// data sheet for details.
bool MP1SetPeriod::readPllLockError(Core::Register& reg)
{
	if (Core::TesterBusIf().isSimMode()) {
		return false;  // pretend PLL is always locked in sim
	}
	unsigned int dds_data_L(0);
	{
		// Initiate a two-cycle read from DDS CFR1
		reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_CFR1);
		// No need to read DDS_DATA_U, we only need one bit from DDS_DATA_L.
		dds_data_L = reg.read(DDS_DATA_L);
	}

	// The PLL lock error flag is in bit 24 of the lower data word.
	unsigned int err = (dds_data_L >> 24) & 0x01;
	return (err == 1 ? true : false);
}


// Read the moon alignment flip-flop and report its status.
// 'reg' must refer to a single resource (a single MP1 board).
// Return value:
// 1 == Sequencer moon is later than Ref50 Moon.
// 0 == Ref50 moon is later than Sequencer  Moon.
int MP1SetPeriod::readTgenCtl(Core::Register& reg, int simValue)
{
		if (Core::TesterBusIf().isSimMode()) {
			return simValue;
		}

		unsigned int data = reg.read(TGEN_CTL);
		data = (data & TGEN_CTL_MOON_CTL_MSK) >> TGEN_CTL_MOON_CTL_MSK_OFFSET;
		return data;
}

// Read the moon fail counter and return the fail density.  The moon fail
// counter automatically samples the TGEN_CTL_MOON_CTL_MSK flip-flop, and
// counts the number of "high" vs. number of times sampled.
// Args:
//   'reg' must refer to a single resource (a single MP1 board).
//   sampleCount is the minimum number of samples requested.  Because of
//   timing, the actual sample count may be higher.
//   simValue - fail density to return in simulation.
//   moon_period - moon period (in nanosec), for choosing optimal loop delay.
//
// Return value:
//   fail density as a ratio (0 <= f <= 1.0).
double MP1SetPeriod::readMoonFailCount(Core::Register& reg,
       unsigned numSamples, double simValue, int moon_period)
{
	if (Core::TesterBusIf().isSimMode()) {
		return simValue;
	}

	const unsigned maxLoops(100);
	unsigned numLoops(0);
	unsigned baseCount(0);
	unsigned failCount(0);
	// Clear the Moon fail counter, prior to collecting a new sample set.
	// 'reg' must refer to a single resource (a single MP1 board).
	reg.write(TGEN_MOON_FAIL_CNT, TGEN_MOON_FAIL_CNT_FAIL_CLR);
	// Include a crude timeout in the loop, just in case the counter never
	// increments.
	while ((baseCount < numSamples)) {
		unsigned int data = reg.read(TGEN_MOON_FAIL_CNT);
		failCount = ((data & TGEN_MOON_FAIL_CNT_FAIL_CNT) >> TGEN_MOON_FAIL_CNT_FAIL_CNT_OFFSET);
		baseCount = ((data & TGEN_MOON_FAIL_CNT_BASE_CNT) >> TGEN_MOON_FAIL_CNT_BASE_CNT_OFFSET);
		Cosmos::MicroSecDelay::wait(moon_period / 1000);
		if (numLoops >= maxLoops) {
			COSMOS_THROW(Cosmos::OutOfBounds,
				"MP1SetPeriod::readMoonFailCount timed out while waiting for moon fail counter.",
				"");
		}
	}

	// Convert to double BEFORE doing division, and then return the fail
	// density as a ratio (0 <= f <= 1.0).
	return (static_cast<double>(failCount) / baseCount);
}

void MP1SetPeriod::clearPOWCache()
{
	for (unsigned i=0; i<MAX_SLOTS; i++) {
		DDS_DATA_U_cacheInitialized[i] = false;
	}
}

// Utility function to write the phase offset word (POW).  It will preserve
// the previous contents of the other bit-field(s) in PCR0.  Multiple 'rsrcs'
// (boards) may be specified, and each will be updated individually, because
// of the need to preserve the other data in PCR0.
// Args:
//   slot - MP1 board slot (used to index into the cache)
//   reg  - testerBus register I/O object
//   delay -  phase delay value in LSB's (nominally 4.88 psec)
//   moon_period - in nanosec, used to determine settling time.
void MP1SetPeriod::writePOW(int slot, Core::Register& reg,
     Core::HWContext &hwc,
     unsigned int delay,
		 int moon_period,
		 int sweep)    // in nanosec
{

		// initiate a two-cycle read from DDS PCR0
		reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_PCR0);
		unsigned int dds_data_U(0);
		if (DDS_DATA_U_cacheInitialized[slot]) {
			dds_data_U = DDS_DATA_U_cache[slot];
		}
		else {
			dds_data_U = reg.read(DDS_DATA_U);
			DDS_DATA_U_cache[slot] = dds_data_U;
			DDS_DATA_U_cacheInitialized[slot] = true;
		}

		unsigned int POWdata = (delay);
		if (POWdata > 0x3FFF) {
			std::ostringstream detail;
			detail << "requested delay = " << delay * POW_LSB << "ps on sweep " << sweep << ".";
			cout << "MP1SetPeriod::writePOW delay value exceeds available range (0-80000 psec)"
			  << detail.str() << endl;
			COSMOS_THROW(Cosmos::OutOfBounds,
				"MP1SetPeriod::writePOW delay value exceeds available range (0-80000 psec)",
				detail.str());
		}
		// The phase offset word is in bits 48:62 of DDS PCR0.  But, we must also
		// preserve the lower bits of PCR0, which contain the DDS frequency.
		dds_data_U = ((POWdata & 0x3FFF) << 16) | (dds_data_U & 0xFFFF);
		//reg.write(DDS_DATA_L,  dds_data_L);
		reg.write(DDS_DATA_U,  dds_data_U);
		reg.write(DDS_INST, (0 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_PCR0);
		DDS_DATA_U_cache[slot] = dds_data_U;
		DDS_DATA_U_cacheInitialized[slot] = true;
		DdsSettlingDelay(hwc, delay, moon_period);
}

// Wrapper for fine moon alignment.  The main purpose of the wrapper is to
// allow for repeated attempts at alignment if the first attempt fails.
// Args:
//   iSeqPeriod - sequencer period, units are 1E-16 sec
//   hwc - testerBus HWContext
//   moon_period - in nanosec, used to select settling delay
void MP1SetPeriod::moonAlignFine(unsigned int const iSeqPeriod,
     Core::HWContext &hwc,
		 int moon_period)    // in nanosec
{
	_moonAlignFine(iSeqPeriod, hwc, moon_period);
}

// Make sure there are no "holes" in the alignment.  Increment (or
// decrement) by 1 LSB and read again.  Since the sweep just completed
// with failDensity == 1.0 (or 0.0), the next phase delay setting should have
// the same failDenisty.
void MP1SetPeriod::phaseRetest(int direction,
	int slot,
	unsigned &delay,  // this function modifies delay from the caller
	Core::HWContext& hwc,
	unsigned numSamples,
	double simValue,
	int moon_period,
	int sweep)
{
	Core::Register &reg(hwc.getRegister());
	double expectFailDensity = 1.0;
	if (direction < 0) {
		direction = -1;
		expectFailDensity = 1.0;
	}
	else {
		direction = 1;
		expectFailDensity = 0.0;
	}

	delay += 1*direction;
	writePOW(slot, reg, hwc, delay, moon_period, sweep);
	double failDensity = readMoonFailCount(reg, numSamples, simValue, moon_period);
	if (showDebug) {
		std::cout << "    fail density = " << failDensity << " at " << delay*POW_LSB << std::endl;
	}
	if (failDensity < expectFailDensity ) {
		std::ostringstream detail;
		detail << "Sweep # " << sweep << ", delay = " << delay * POW_LSB 
			<< ", fail density = " << failDensity
			<< ", expected " << expectFailDensity ;
		COSMOS_THROW(Cosmos::OutOfBounds, "MoonAlignFine: found hole in phase sweep.",
		detail.str());
	}
}

// Private internal moonAlignFine.  Client code should call the public verison
// (without the underscore).  This version does the actual moon alignment
// algorithm.
// The moon counter values are determined during coarse alignment.  The fine
// alignment uses DDS phase adjustment to get the edges lined up as close as
// possible.  This is a 5-step procedure for completing the moon alignment.
// Each successive step uses a smaller increment of phase adjustment.
// Input arg seqPeriod is in picosec.
void MP1SetPeriod::_moonAlignFine(unsigned int const iSeqPeriod,
     Core::HWContext &hwc,
		 int moon_period)    // in nanosec
{
	bool isSim = Core::TesterBusIf().isSimMode();

	// Define register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource((*sItr));
		int slot = (*sItr).getSlotId();
#if 0
		// TODO:  Need to poll this in a loop here, as done after coarse moon
		// alignment.  Or, not poll at all?
		if ((reg.read(TGEN_CTL) & TGEN_CTL_MOON_CTL_MSK) != 0) {
			COSMOS_THROW(Cosmos::OutOfBounds, "TGEN_CTL_MOON_CTL_MSK is 1, expected 0!", "");
		}
#endif

		// Get the delay used during coarse alignment.  That is our starting
		// point.
		unsigned int delay = initialPhaseDelay;  // delay in picosec
		unsigned int simValue = 1;
		unsigned int data = 0;
		unsigned int sweep = 1;

		// This is the first of five sweeps:  Decrementing delay and using large
		// steps.  Continue looping as long as the phase detector flip-flop is 1
		// (high).
		if (showDebug) {
			std::cout << "Sweep " << sweep << " begins at " << delay*POW_LSB << " psec " << std::endl;
		}
		unsigned NUM_SAMPLES=7;
		double failDensity = 0.0;
		while (failDensity < 1.0) {
			writePOW(slot, reg, hwc, delay, moon_period, sweep);
			failDensity = readMoonFailCount(reg, NUM_SAMPLES, simValue, moon_period);
			simValue = 1;   // cause while loop to exit after 1 iteration.
			if (showDebug && (delay==initialPhaseDelay) && (failDensity == 1.0)) {
				// Display the waveform across the full 80 nsec POW range.
				unsigned d = 0x0;
				cout << "Shmoo from sweep # " << sweep << endl;
				while (d <= 0x3FFF) {
					writePOW(slot, reg, hwc, delay, moon_period, sweep);
					failDensity = readMoonFailCount(reg, NUM_SAMPLES, simValue, moon_period);
					cout << static_cast<int>(failDensity) ;
					d += 512;
				}
				cout << endl;
			}
			if (showDebug) {
				std::cout << "    fail density = " << failDensity << " at " << delay*POW_LSB << std::endl;
			}
			delay -= 512 ;  // Decrement by 2.5 nsec.
		}
		if (showDebug) {
			std::cout << "Sweep " << sweep << " ends at " << delay*POW_LSB << " psec " << std::endl;
		}

		// This is the second of TBD sweeps:  Incrementing delay with step size
		// 1/4 of the previous sweep.
		// Continue looping as long as the phase detector flip-flop is 0
		// (low).
		sweep++;
		if (showDebug) {
			std::cout << "Sweep " << sweep << " begins at " << delay*POW_LSB << " psec " << std::endl;
		}
		data = 1;
		failDensity = 1.0;
		while (failDensity > 0.0) {
			writePOW(slot, reg, hwc, delay, moon_period, sweep);
			failDensity = readMoonFailCount(reg, NUM_SAMPLES, simValue, moon_period);
			simValue = 0;   // cause while loop to exit after 1 iteration.
			if (showDebug) {
				std::cout << "    fail density = " << failDensity << " at " << delay*POW_LSB << std::endl;
			}
			delay += 128 ;  // Decrement by ~~ 624 psec.
		}
		if (showDebug) {
			std::cout << "Sweep " << sweep << " ends at " << delay*POW_LSB << " psec " << std::endl;
		}

		// This is the third of TBD sweeps:  Decrementing delay with step size
		// 1/4 of the previous sweep.
		// Continue looping as long as the phase detector flip-flop is 0
		// (low).
		sweep++;
		if (showDebug) {
			std::cout << "Sweep " << sweep << " begins at " << delay*POW_LSB << " psec " << std::endl;
		}
		failDensity = 0.0;
		while (failDensity < 1.0) {
			writePOW(slot, reg, hwc, delay, moon_period, sweep);
			failDensity = readMoonFailCount(reg, NUM_SAMPLES, simValue, moon_period);
			simValue = 1;   // cause while loop to exit after 1 iteration.
			if (showDebug) {
				std::cout << "    fail density = " << failDensity << " at " << delay*POW_LSB << std::endl;
			}
			delay -= 32 ;  // Decrement by ~~ 156 psec.
		}
		if (showDebug) {
			std::cout << "Sweep " << sweep << " ends at " << delay*POW_LSB << " psec " << std::endl;
		}

		sweep++;
		if (showDebug) {
			std::cout << "Sweep " << sweep << " begins at " << delay*POW_LSB << " psec " << std::endl;
		}
		//unsigned NUM_SAMPLES = 7;
		// This is the Nth of TBD sweeps:  Incrementing delay and using
		// medium steps.  Continue looping as long as the phase detector flip-flop
		// is 0 (low).
		double failDensity2 = 0.5;
		while ((failDensity2 > (1.0/NUM_SAMPLES))) {
			writePOW(slot, reg, hwc, delay, moon_period, sweep);
			// NOTE: if moon period is much slower than about 600KHz, a delay should
			// be added here to be sure each sample is after the next moon period
			// measurement
			data = readTgenCtl(reg, simValue);
			{
				failDensity2 = readMoonFailCount(reg, NUM_SAMPLES, simValue, moon_period);
				if (showDebug) {
					std::cout << "    fail density = " << failDensity2 << " at " << delay*POW_LSB << std::endl;
				}
			}
			delay += 8 ;    // ~~ 39.0 psec
			simValue = 0;   // cause while loop to exit
		}
		if (showDebug) {
			std::cout << "Sweep " << sweep << " ends at " << delay*POW_LSB << " psec " << std::endl;
		}

		sweep++;
		if (showDebug) {
			std::cout << "Final sweep " << sweep << " begins at " << delay*POW_LSB << " psec " << std::endl;
		}
		// This is the final sweep:  Decrementing delay and using 1 LSB steps.
		// Continue looping as long as the phase detector flip-flop is 1 (high).
		// Take multiple samples to average out jitter.
		NUM_SAMPLES = 7;
		// Initialize the record of the "best" fail density seen so far (where 50%
		// is ideal), and the delay step at which that density was found.
		double failDensity3(0.0);
		double bestFailDensity(0.0);
		unsigned int bestDelayStep(delay);
		while ((failDensity3 < 0.85)) {
			unsigned int count(0);
			writePOW(slot, reg, hwc, delay, moon_period, sweep);
			// Clear moon fail counter before collecting samples.
			failDensity3 = readMoonFailCount(reg, NUM_SAMPLES, simValue, moon_period);
			if (showDebug) {
				std::cout << "    fail density = " << failDensity3 <<
						" at phase delay step " << delay*POW_LSB << std::endl;
			}
			// The second part of the "if" here is for the case where we missed the
			// true fractional fail density (due to limited POW resolution), so
			// choose the current transition as the best point seen so far.
	    if (((std::fabs(failDensity3 - 0.5)) < fabs(bestFailDensity - 0.5))
				|| (bestFailDensity == 0.0) && (failDensity3 == 1.0)) {
				// This will record a new "best" fail density whenever a value is seen
				// that is closer to 50% than the previous best value.
				bestFailDensity = fabs(failDensity3);
				bestDelayStep = delay;
				if (showDebug) {
					std::cout << "    Best fail density = " << bestFailDensity <<
									" at phase delay step " << bestDelayStep*POW_LSB << std::endl;
				}
			}
			simValue = 1;   // cause while loop to exit
			delay -= 1;   // one LSB ~~ 4.88 psec
		}  // while failDensity3
		if (showDebug) {
			std::cout << "Final sweep " << sweep << " ends at " << delay*POW_LSB << " psec " << std::endl;
		}

		// The last step of the sweep is not necessarily the best fail density.
		// Set the phase delay to the best value seen during the sweep.
		writePOW(slot, reg, hwc, bestDelayStep, moon_period, sweep);
		if (showDebug) {
			std::cout << "    Last Best fail density = " << bestFailDensity <<
							" at phase delay step " << bestDelayStep*POW_LSB << std::endl;
		}
		// When fail density == 50%, we're done.  There's no need to store the
		// phase offset word for later use.

	}  // for sItr
}

void MP1SetPeriod::cleanup(Core::HWContext &hwc)
{
}

// Workaround for a FPGA bug: after an FPGA reset, or a clock divider reset,
// the user-facing timing registers retain their values, but the "buried" math
// logic that sets the phaser delays does not.  This forces a recompute of all
// the timing related math in the MPAT.  See SPR 153273 task notes.
void MP1SetPeriod::resyncMpatTiming(Core::HWContext &hwc)
{
	// This operation should no longer be necessary.  Delete?
#if 0
	// Define register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());
	if (showDebug) {
		std::cout << "resync Mpat Timing"  << std::endl;
	}

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		unsigned int startup = reg.read(STARTUP_DLY);
		reg.write(STARTUP_DLY, startup);
		// Tag read to ensure write has completed.
		Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
		reg.waitForTag(tag);
		hwc.usDelay() |= reg.getTag(0).get();  // queue a delay in CPIn
	}  // for sItr
	hwc.usDelay().wait();  // wait once for all queued delays to complete
#endif
}

namespace {
	// Store the startup_dly adjustment used for each slot.
	std::map<int,unsigned> startupDelayAdjustment;
}

// Return the period-based adjustment applied to STARTUP_DLY during pipe
// alignment.  This number is needed by slot-to-slot cal, because both pipe
// alignment and slot cal use the STARTUP_DLY register for different purposes.
// Slot cal needs to store the pure (frequency-independent) STARTUP_DLY value
// in the cal file.
unsigned int MP1SetPeriod::getStartupDelayAdjustment(int slot)
{
	return startupDelayAdjustment[slot];
}

// Correct for frequency-related (i.e. period-related) creep of the first DUT
// pin edge, relative to the pattern start event.
void MP1SetPeriod::AdjustFirstEdgeTiming(Core::HWContext &hwc, double const freq)
{
	if (showDebug) {
		std::cout << __PRETTY_FUNCTION__  << std::endl;
	}
	double const FTW_LSB = (((80000.0 / 16384.0) / 4.0) * PSEC);  // approx 1.22 psec
	double const period = 1.0/freq;

	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		MP1::MP1BoardCalData const &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(),
					LTXC::Core::InstrCal::PREVIOUS_CALMODE));
		unsigned int startup = static_cast<unsigned>(static_cast<int>(calData.timing.deskewSlotOffset.getElement().getD())) & STARTUP_DLY_VAL;
		unsigned int creepCal = static_cast<unsigned>(static_cast<int>(calData.timing.driveCreepFactor.getElement().getD()));
		//cout << "MP1SetPeriod::AdjustFirstEdgeTiming TX CREEP FACTOR = " << creepCal << endl;
		unsigned int adjustment = (creepCal * (MAX_UI_PERIOD - period)) / (FTW_LSB);
		startupDelayAdjustment[slot] = adjustment;
		startup += adjustment;
		reg.write(STARTUP_DLY, startup);

		// The intent here is to do a read-modify-write, but since the data are
		// available in the cal data struct, we can avoid the time spent reading
		// from hardware.
		unsigned t0_offset = (static_cast<unsigned>(static_cast<int>(calData.timing.deskew.rxT0OffsetCm.getElement().getD())) & RX_T0_OFFSET_CM_VAL);

		int txCreepDiff(creepCal - mp_START_EDGE_CREEP_FACTOR);
		int rxCreep(mp_RX_CREEP_FACTOR - txCreepDiff);
//		cout << "MP1SetPeriod::AdjustFirstEdgeTiming RX CREEP FACTOR = " << rxCreep << endl;

		t0_offset += (rxCreep * (MAX_UI_PERIOD - period)) / (FTW_LSB);
		reg.write(RX_T0_OFFSET_CM, t0_offset);
		// Tag read to ensure write has completed.
		Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
		hwc.usDelay() |= reg.getTag(0).get();  // queue a delay in CPIn
	}  // for sItr
}

void MP1SetPeriod::disablePhaseAdjustLoop(Core::HWContext &hwc)
{
	// Define register once, before writing to registers.
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		// Disable the coarse moon alignment state machine.
		unsigned int data = (TGEN_CTL_PH_ADJ_LOOP_EN_WE | 0);
		(void) reg.write(TGEN_CTL, data);
		// Tag read to ensure write has completed.
		Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
		reg.waitForTag(tag);
	}  // for sItr
	resyncMpatTiming(hwc);
}

// Read back the Sequencer period (AKA DDS clock period) for the given MP1
// board (segment).  This is needed for ramping of the DDS clock (controlled,
// gradual changing of the clock rate).  It's not intended as a user-level
// "getPeriod" API.
// Return:
//   Sequencer period scaled in units of 1E-16 seconds
unsigned long long const MP1SetPeriod::getSeqPeriod(Core::Register &reg)
{
	if (periodCacheValid) {
		// TODO:  This uses a single cache value per system.  Need one cache per
		// board (per slot).
		return cachedPeriod;
	}
	const int Seq_DIVN = 2;      // FPGA internal clock divider.
	const int RefClk_Div4 = 80;  // 50 MHz REFCLK / 4 in AD9956 RF div = 80 nsec
	reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_PCR0);
	unsigned long long ddsL = reg.read(DDS_DATA_L);
	unsigned long long ddsU = reg.read(DDS_DATA_U);
	unsigned long long FTW = ((ddsU & 0xFFFF) << 32 | ddsL);  // frequency tuning word
#if 0
	// Here's the formula before optimization.
	double period = (FTW) * (Seq_DIVN * RefClk_Div4);
	period = period / (0x01LL << 48);
	double const expr = double(Seq_DIVN * RefClk_Div4) / double(0x01LL << 48);
	double period = FTW * expr * 10000000;
#else
	// And, after a second round of optimization:
	unsigned long long const ftwDelta = mp1MoonCounts[1].FTW - mp1MoonCounts[0].FTW;   // 68719476736 FTW LSBs
	unsigned long long index = (FTW - mp1MoonCounts[0].FTW) / ftwDelta;

	//SPR 149759 - Remove exception and force default if index is out of bounds
	if (index < 0) {
	    if (showDebug) {
		std::cout << "MP1SetPeriod::getSeqPeriod : index value of " << index << " violates lower bounds - clamping at lower limit" << std::endl;
	    }
	    index = 0;
	}
	else if (index >= numMoonPeriods)
	{
	    if (showDebug) {
		std::cout << "MP1SetPeriod::getSeqPeriod : index value of " << index << " violates upper bounds - clamping at upper limit" << std::endl;
	    }
	    index = (numMoonPeriods - 1);
	}

	unsigned long long period = mp1MoonCounts[index].period;

#endif
	if (showDebug) {
		std::cout << "Previous Period = " << period << std::endl;
	}

	return static_cast<unsigned long long>(period);
}

// Read back the user interval (AKA DUT period).
// Return:
//   DUT period in seconds
double const MP1SetPeriod::getUi(Core::Register &reg)
{
	return (getSeqPeriod(reg) * 1.0E-16) / 8.0;
}

// There is no Resource list as input here:  all participating MP1 boards will
// have the same programmed period in the DDS.
// Note:  using the cache showed negligible speed improvement when running the
// HUT, maybe 5 usec total.  And, it's really only useful when ramping.  You
// can't cache between successive calls to SetPeriod (debug tools could change
// the period ??).
void MP1SetPeriod::updatePeriodCache(unsigned long long const newFTW)
{
	// TODO:  This uses a single cache value per system.  Need one cache per
	// board (per slot).
	cachedPeriod = newFTW;
	periodCacheValid = true;
}

// Measure the actual DDS period using a 100MHz counter in the MPAT.
double MP1SetPeriod::measurePeriod(Core::Register &reg, double simValue)
{
	char dlogMsg[128];
	int  readData, writeData;
	double seqPeriod;

	using namespace PHX_MP1::SEG1::PAT;

	// Defines a window of time in which to allow the FPGA counter to count in
	// # of 100MHz clocks (10 nsec per tick).
	int count_window = 0x1FFF;  // count=8191 decimal (82us)

	// Program the window open time
	const int regAddr = SEQ_CLK_CSR;
	writeData = SEQ_CLK_CSR_WINDOW_WE | (count_window<<1);
	reg.write(regAddr, writeData);

	// Start to count the number of Sequencer CLK cycles
	writeData = SEQ_CLK_CSR_CNT_EN;
	reg.write(regAddr, writeData);
	// Delay to allow counter to finish
	// TODO:  this seems way to long.  Optimize this delay!
	Cosmos::MicroSecDelay::wait(1000);

	// Read the number of cycles counted in the open window
	readData = reg.read(regAddr);

	// Measure the sequencer clk frequency
	if (Core::TesterBusIf().isSimMode()) {
			seqPeriod = simValue * NSEC;
	} else {
			int count_readback = ((readData & SEQ_CLK_CSR_CNT_RB) >> 15) & 0x7FFF;
			double windowTime = static_cast<double>(count_window) / 100.0;  // usec
			seqPeriod = (windowTime * 1000.0) / static_cast<double>(count_readback);    //nsec
			seqPeriod = seqPeriod / 1.0e+9;    // seconds
	}
	if (showDebug) {
		std::cout << "Measured sequencer period for current slot = "
				 << seqPeriod << " seconds." << std::endl;
	}

	return seqPeriod;
}

// Calculate the MP1 sequencer period based on requested DUT period.
// Returns period scaled in 1/10 femtoseconds, e.g. seqPeriod == 10000000
// means 1.0 nsec.  This is a calculation only; does not write to hardware.
unsigned int MP1SetPeriod::calcSeqPeriod(unsigned numUI, double baseUI)
{
	// For MP1, DUT period = baseUI.  numUI does not apply.
	double dutPeriod = baseUI;
	// Convert caller DUT period to sequencer period value, in nanoseconds.
	// Sequencer runs at 8x the DUT period (or 1/8 the DUT frequency).
	double dSeqPeriod = dutPeriod * 8e+9;

	// seqPeriod is scaled in 1/10 femtoseconds, e.g. seqPeriod == 10000000
	// means 1.0 nsec, and it refers to the sequencer period (which is 1/8 the
	// DUT period).  The nominal lower limit is 7.5 nsec, and the upper limit is
	// 15 nsec.  Here, we loosen those limits by .001 nsec, to allow for
	// rounding error in previous calculations.
	// TODO should be in validate?
	unsigned int seqPeriod = roundPeriod(dSeqPeriod);
	if (seqPeriod < (75000000) || seqPeriod > (150000000)) {
		std::ostringstream detail;
		detail << "value=" << (seqPeriod / 1.0E-7) << "ns out of range: [7.5ns..15ns]";
		COSMOS_THROW(Cosmos::OutOfBounds, "MP1 Sequencer Period Value out of range.", detail.str());
	}

	return seqPeriod;
}

// Sets the fundamental (sequencer) period for the specified MP1 boards.
// Both setClockPeriod() and a pattern file sequence block can specify a period.
// The MP1DiagPatternLoader::load() API processes the sequence block(s), so
// whichever API is called last wins, when it comes to setting the period. All
// MP1 boards must run at the same period. The period specified here is the
// DUT data rate; the sequencer runs at 1/8 of the DUT period.
// Args:
//    numUI  - number of user intervals in period
//    baseUI - base user interval, in seconds
//    hwc    - hwc containing affected resources (MP1 boards)
//    repDecRate - replicate/decimate rate (defaulted to 0 for bypass)
// Return:
//    Sequencer clock period as integer, units 1/10 femtosecond
unsigned int MP1SetPeriod::setClockPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate)
{
  // Define register once, before writing to registers.
  Core::Register &reg(hwc.getRegister());

  if (repDecRate && repDecRate !=  1 && repDecRate !=  2 && repDecRate !=  4 && repDecRate !=   8 &&
      repDecRate != 16 && repDecRate != 32 && repDecRate != 64 && repDecRate != 128) {
    std::ostringstream msg;
    msg << "MP1SetPeriod::setClockPeriod(): Invalid replicate/decimate Rate " << repDecRate << ". Valid rates are 0, 1, 2, 4, 8, 16, 32, 64 and 128. Default rate 0 indicates keep current rate";
    COSMOS_THROW(Cosmos::OutOfBounds, "Invalid repDecRate", msg.str());
  }

	// For MP1, DUT period = baseUI.  numUI does not apply.
	double dutPeriod = baseUI;
	// newPeriod is scaled in 1/10 femtoseconds.
	unsigned int newPeriod = calcSeqPeriod(numUI, baseUI);

  // Loop through all selected boards.  DDS registers are one instance per
  // MP1 board.  This iterator selects one pin per board from the pin
  // (resource) list.
  for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());
		if (showDebug) {
				std::cout << "setClockPeriod for slot " << sItr->getSlotId() << ", DUT period = " << dutPeriod << "sec, Seq period = " << (newPeriod * 1.0E-7) << "ns" << std::endl;
		}

		if (repDecRate) {
			//TODO msync trigger issue when rate 1 is written so do not write if 1 already
			if (repDecRate != reg.read(REPDEC_RATE))
				reg.write(REPDEC_RATE, REPDEC_RATE_SEL & (repDecRate << REPDEC_RATE_SEL_OFFSET));
		}

		// Change the period in small steps to avoid DDS lockup.  Currently, we
		// believe that 20% of range is the largest safe step size.
		periodCacheValid = false;
		unsigned int prevPeriod = getSeqPeriod(reg);
		unsigned int const minPeriod =  75000000;  // units are 1e-16 seconds
		unsigned int const maxPeriod = 150000000;
		int stepSize = ((maxPeriod - minPeriod) * 0.2);
		const unsigned int minStep = 1;
		if (abs(stepSize) > abs(static_cast<int>(newPeriod) - static_cast<int>(prevPeriod))) {
			stepSize = abs(static_cast<int>(newPeriod) - static_cast<int>(prevPeriod));
		}
		if (newPeriod < prevPeriod) {
			stepSize *= -1;
		}

		for (unsigned int per=prevPeriod; abs(stepSize) > minStep; )
		{
			// Check for PLL lock error by reading the DDS register bit.  No error is
			// expected, since we have not yet changed the DDS frequency.
			bool PllErr = readPllLockError(reg);
			if (PllErr) {
				std::ostringstream detail;
				detail << "Found PLL lock error before changing DDS frequency." ;
				COSMOS_THROW(Cosmos::OutOfBounds, "MP1SetPeriod::setClockPeriod: ", detail.str());
			}

			// This block will program a user-requested period.
			unsigned long long FTW = getFTW(per);
			// Mask off FTW bits 0-30 (set to zero).  We deliberately limit period
			// resolution in order to keep moon count values reasonable, and to use
			// period values that are compatible with other digital instruments.
			// This reduces the effective period resolution to ~~ 1.22 psec.
			FTW = FTW & 0xFFFFFFFF80000000LL;
			if (showDebug) {
				std::cout << "Setting incremental period to " << per << std::endl;
			}
			reg.write(DDS_DATA_L, DDS_DATA_L_DATA_L &  FTW);
			reg.write(DDS_DATA_U, DDS_DATA_U_DATA_U & (FTW >> 32));
			reg.write(DDS_INST, DDS_INST_RW_CTRL_W | DDS_INST_PCR0);
			updatePeriodCache(per);  // The cached value retains all 48 bits precision.
			// 10 usec delay after each ramp step, when using charge pump value 0 in
			// CFR2.
			hwc.usDelay() |= reg.getTag(10).get();  // queue a delay in CPIn
			hwc.usDelay().wait();  // wait for delay to complete

			// Clear the PLL lock error by reading the DDS register bit.  A PLL lock
			// error is to be expected after a large change of DDS frequency, but it
			// is okay if the PLL remains locked.  We always clear the error flag
			// here, so if an error is seen BEFORE changing frequency, then we'll
			// know something is wrong.
			PllErr = readPllLockError(reg);

			// The final iteration sets the period value requested by the caller, and may
			// be smaller than stepSize.  However, don't allow zero as the step
			// size, or the loop will never complete.
			if (abs(static_cast<int>(per) - static_cast<int>(newPeriod)) < abs(stepSize)) {
				stepSize = std::max(abs((static_cast<int>(newPeriod) - static_cast<int>(per))),
					static_cast<int>(minStep));
				if (per > newPeriod) {
					stepSize *= -1;
				}
			}
			per += stepSize;
		}  // for per
		//RATE_SYNC: Writing a one to this register will pulse the RATE clock divider device sync signal active
		reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);  //Force LMK SYNC
		if (!hwc.isSimMode()){
			reg.read(RATE_CLKDIV); // dummy read before starting the delay.
			//1mS delay to allow VCO to settle after clock sync
			Cosmos::MicroSecDelay::wait(1000);
			// Looking for SEQCLK_LOCK
			pollClockStatus(hwc);
		}      
		// TODO:  Issue the resets in parallel for all MP1 boards.  Each board
		// must be reset in the following sequence, but other boards can be doing
		// the same thing in parallel.
#if 1
		// Attempt to fix the firmware bug where the pin fail count is non-zero on
		// the first pattern burst after restart tester.
		reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
		hwc.usDelay() |= reg.getTag(3).get();
#endif
		reg.write(MPAT_RST, MPAT_RST_SEQ_RST);
		hwc.usDelay() |= reg.getTag(2).get();
		hwc.usDelay().wait();  // wait for delay to complete
		reg.write(MPAT_RST, MPAT_RST_PE_DIV_RST);
		hwc.usDelay() |= reg.getTag(3).get();
		hwc.usDelay().wait();  // wait for delay to complete
		reg.write(MPAT_RST, MPAT_RST_PE_EN_RST);
		hwc.usDelay() |= reg.getTag(3).get();
		hwc.usDelay().wait();  // wait for delay to complete
		if (!hwc.isSimMode()){
			// looking for PE_PHASE_LOCK
			pollClockStatus(hwc);
		}      
	}  // for sItr
	// 50 usec delay after final ramp step, when using charge pump value 0 in
	// CFR2.  The first 10 usec are included in the above loop.
	hwc.usDelay() |= reg.getTag(40).get();  // queue a delay in CPIn
	hwc.usDelay().wait();  // wait for delay to complete
	return newPeriod;
}

// Set the pattern start delay per instrument type.  Units for MP1 is 1.22
// psec per LSB.
void MP1SetPeriod::setStartDelay(Core::HWContext &hwc, int delay)
{
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());
		if (showDebug) {
				cout << "set ST_LAT_DLY for slot " << sItr->getSlotId() << " = " << delay << endl;
		}
		reg.write(ST_LAT_DLY, delay);
	}
}


// Cache and clear the 'reduced channel' mode (a.k.a. 40-channel mode).
void MP1SetPeriod::save40_ChanMode(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());
    _is40_ChanMode = reg.read(MPAT_CSR) & MPAT_CSR_HS_RC;
    for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
	// Push resource into the hardware context for access.
	Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	reg.setResource(hwc.getResource());
	if (showDebug) {
	    cout << "clear MPAT_CSR_HS_RC for slot " << sItr->getSlotId() << endl;
	}
	reg.write(MPAT_CSR, MPAT_CSR_HS_RC_WE);
    }
}

// Restore the 'reduced channel mode' (a.k.a. 40-channel mode).
void MP1SetPeriod::restore40_ChanMode(Core::HWContext &hwc)
{
    if (_is40_ChanMode) {
	Core::Register &reg(hwc.getRegister());
	for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
	    // Push resource into the hardware context for access.
	    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	    reg.setResource(hwc.getResource());
	    if (showDebug) {
	        cout << "set MPAT_CSR_HS_RC for slot " << sItr->getSlotId() << endl;
	    }
	    reg.write(MPAT_CSR, MPAT_CSR_HS_RC | MPAT_CSR_HS_RC_WE);
	}
    }
}

// Restore original values for PE_TX_BIT_SHIFT.
void MP1SetPeriod::restorePeTxBitShift(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource rsrc(hwc.getResource());

	for (MP1::MP1GroupRsrcIter rItr(rsrc, MP1::txIter); !rItr.atEnd(); ++rItr) {
		int resourceNum = (*rItr).getFirstResourceItem().getRsrcNum();
		reg.setResource(*rItr);
		reg.write(PE_TX_BIT_SHIFT, (savedPeTxBitShift[resourceNum] << PE_TX_BIT_SHIFT_VAL_OFFSET));
	}  // for rItr
}


// Deprecated.
void MP1SetPeriod::setPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate)
{
	// TODO:  Delete this method here, and in the base class, once the full set
	// of DCV has been run as a regression test.
	COSMOS_THROW(Cosmos::OutOfBounds, "Call to obsolete method ", __PRETTY_FUNCTION__);


}

