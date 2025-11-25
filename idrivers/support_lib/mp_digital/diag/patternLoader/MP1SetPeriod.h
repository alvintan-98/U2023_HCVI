#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <map>
#include <vector>
#include "support_lib/include/DigitalSetPeriod.h"

namespace LTXC {

namespace Core {
	class HWContext;    // forward
	class Register;
	class RegisterBus;
	class Resource;
};
namespace MP1 {
	class MP1BoardCalData;    // forward

	enum loadAction {
		clearCalData,
		loadRxTxClockAlign,
		loadRxTxDataAlign,
		restoreTxT0_Offset,
		restoreTxPort2Port,
		restoreRxPort2Port,
		restoreTxClkDivOs,
		restoreStartupDelay,
		restoreRxT0offsetCm,
	};
};


  class MP1SetPeriod : public DigitalSetPeriod {
	// This group of methods is inherited from the base class.
  public:
    static MP1SetPeriod *instance();

		// Calculate the MP1 sequencer period based on requested DUT period.
		// Returns period scaled in 1/10 femtoseconds, e.g. seqPeriod == 10000000
		// means 1.0 nsec.  This is a calculation only; does not write to hardware.
		unsigned int calcSeqPeriod(unsigned numUI, double baseUI);

		// This function is similar to setPeriod (below), but only sets the clock
		// period / frequency, and does not perform moon alignment.  This is
		// useful for setting up multiple instrument types, where everything must
		// be done one step at a time.
		virtual unsigned int setClockPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate = 0);

		// Set the pattern start delay per instrument type.  Units for MP1 is 1.22
		// psec per LSB.
		virtual void setStartDelay(Core::HWContext &hwc, int delay);

		// Cache and clear the 'reduced channel' mode (a.k.a. 40-channel mode).
		virtual void save40_ChanMode(Core::HWContext &hwc);

		// Restore the 'reduced channel mode' (a.k.a. 40-channel mode).
		virtual void restore40_ChanMode(Core::HWContext &hwc);

		// Restore original values for PE_TX_BIT_SHIFT.
		virtual void restorePeTxBitShift(Core::HWContext &hwc);

		// Sets the fundamental period for the specified MP1 boards.
		// Both setPeriod() and a pattern file sequence block can specify a
		// period.  So, whichever API is called last wins, when it comes to
		// setting the period. All MP1 boards must run at the same period. The
		// period specified here is the DUT data rate; the sequencer runs at 1/8
		// of the DUT period.
		// repRate is the vector replicate / decimate rate.
		// 1 <= repDecRate <= 128, and it must be an integer power of 2.
		//  Default rate 0 indicates keep current rate.
		virtual void setPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate);

		// Determine the count values for moon_ref50 and moon_ddsm counters.
		//   Return values are integer counter values.
		virtual void getMoonCounts(
				const double ref50_per, const unsigned int seq_per,
				int &ref50_moon_cnt, int &seq_moon_cnt, int &moon_period);

		// Align the Sequencer clock to the 50 MHz reference clock from the
		// backplane, per the procedure specified in the MPT functional spec.
		virtual void initForMoonAlign(Core::HWContext &hwc, int ref50_moon_cnt,
			int seq_moon_cnt, int moon_period);
		virtual void moonAlignCoarse(unsigned const period, Core::HWContext &hwc, int moon_period);
		// Wrapper for use by client software (e.g. diags).
		virtual void moonAlignFine(unsigned const period, Core::HWContext &hwc, int moon_period);

		// Program TX / RX timing cal values (AKA bit cell alignment) into the
		// hardware.
		virtual void loadBitCellAlignment(unsigned const period, Core::HWContext &hwc);

		virtual void enableMsync(Core::HWContext &hwc, DCV::msyncEnum msyncType, bool enable);

		virtual void cleanup(Core::HWContext &hwc);

	// This group of functions is not inherited.
  public:
		// Generate Msync from EVS to all participating MP1 boards.
		void msync(Core::HWContext &hwc);

		// Check to see if the Moon Alignment flip-flop is high (ready for coarse
		// alignment) or low.
		// Returns true for ready (FF output high), false for not ready.
		bool checkMoonCtlMaskStatus(Core::HWContext &hwc);

		// Check to see if the Moon Alignment phase adjustment loop has completed.
		// This is done by asking the status poller to read the PH_ADJ_LOOP_STAT bit
		// in the TGEN_CTL register.
		// Returns true for busy, false for not busy (alignment complete).
		bool checkTgenBusyStatus(Core::Register &reg, Core::RegisterBus *regBus);

		// Wait for the proper DDS settling delay based on phase change.
		void DdsSettlingDelay(Core::HWContext &hwc, unsigned phase, int moon_period);

		void resyncMpatTiming(Core::HWContext &hwc);
		unsigned int getStartupDelayAdjustment(int slot);
		void AdjustFirstEdgeTiming(Core::HWContext &hwc, double const freq);
		virtual void disablePhaseAdjustLoop(Core::HWContext &hwc);

		// Utility functions to read & write the phase offset word (POW).  Read
		// operates on a single board, write can operate on multiple
		// boards.
		void writePOW(int slot, Core::Register& reg, Core::HWContext &hwc,
				unsigned int delay, int moon_period, int sweep);
		void clearPOWCache();

		// Read the PLL lock error status from the DDS CFR1 register.
		bool readPllLockError(Core::Register& reg);

		// Read the moon alignment flip-flop and report its status.  'reg' is
		// assumed to refer to a single MP1 board.
		int readTgenCtl(Core::Register& reg, int simValue);

		// Read back the Sequencer period (AKA DDS clock period) for the given MP1
		// board.  This reads back the programmed period from the DDS registers.
		unsigned long long const getSeqPeriod(Core::Register &reg);
		// Read back the user iterval (AKA DUT period)
		double const getUi(Core::Register &reg);
		void updatePeriodCache(unsigned long long const newFTW);
		// Measure the actual DDS period using a 100MHz counter in the MPAT.
		double measurePeriod(Core::Register &reg, double sim_value);

		// Read the moon fail counter and return the fail density.  The moon fail
		// counter automatically samples the TGEN_CTL_MOON_CTL_MSK flip-flop, and
		// counts the number of "high" vs. number of times sampled.
		double readMoonFailCount(Core::Register& reg, unsigned numSamples,
				double simValue, int moon_period);

		void phaseRetest(int direction, int slot, unsigned &delay, Core::HWContext& hwc,
			unsigned numSamples, double simValue, int moon_period, int sweep);

		// Convert an arbitrary period from the caller into one of the ~~ 192 "exact"
		// period values that the MP1 software will support.
		unsigned int roundPeriod(double const seqPeriod);
		// Get the frequency tuning word (FTW) associated with the caller-specified
		// period.
		unsigned long long getFTW(unsigned int const period);

		void enableDriver(LTXC::Core::Register& reg);
		void disableDriver(LTXC::Core::Register& reg);
		bool doPipeAlign(Core::HWContext &hwc);
		void pollClockStatus(Core::HWContext &hwc);
		void setTxClockDivider(Core::HWContext &hwc, unsigned rate);
		void enableKapIosBank(Core::HWContext &hwc, bool enable);
		void LoadTxT0_OffsetPe(Core::HWContext &hwc, double freq);
		void LoadTxT0_OffsetPeFor2UiSlip(Core::HWContext &hwc, double freq);
		void LoadTxPort2PortDeskew(Core::HWContext &hwc, double const freq, MP1::loadAction action);
		void LoadStartupDelay(Core::HWContext &hwc, MP1::loadAction action);
		void LoadRxPort2PortDeskew(Core::HWContext &hwc, MP1::loadAction action);
		void LoadRxT0offsetCm(Core::HWContext &hwc, MP1::loadAction action);
		void LoadTxClkDivOs(Core::HWContext &hwc, double const freq, MP1::loadAction action);
		void SetupTxClkLoopback(Core::HWContext &hwc, bool loopClosed);
		void savePinState(Core::HWContext &hwc);
		void restorePinState(Core::HWContext &hwc);
		void saveRepRate(Core::HWContext &hwc);
		void restoreRepRate(Core::HWContext &hwc);
		void disableRxPhaseShift(Core::HWContext &hwc);
		void SetupTxDataLoopback(Core::HWContext &hwc, bool loopClosed);
		void enableFailCounters(Core::HWContext &hwc, bool enable, std::map<unsigned, int> &savedPinState, std::map<unsigned, int> &savedCgenInputFiltCsr);
		//void enableFailCounters(Core::HWContext &hwc, bool enable);
		void setupCaptureMemory(Core::HWContext &hwc, unsigned const capStartAddr, unsigned const length);
		void dumpCaptureMemory(Core::HWContext &hwc, unsigned const startAddr, unsigned const length, int txRx = 1);
		void dumpRxRb(Core::HWContext &hwc);
		void setTxRxBitShift(Core::HWContext &hwc, int txRx, int value);
		bool incrementTxRxBitShift(Core::HWContext &hwc, int txRx, std::vector<int> values);
		std::vector<int> CheckPinFailCnt(Core::HWContext &hwc, int txRx, int simValue);
		void comparePinFailCnts(Core::HWContext &hwc, int txRx,
			std::vector<int> counts1, std::vector<int> counts2);
		void dumpRxBitShift(Core::HWContext &hwc);
		void setTxT0OffsetPeForRxPipeAlign(Core::HWContext &hwc, double const freq);
		void calculateSearchStartOffset(Core::HWContext &hwc, double const freq);
		void calculateSearchStartOffsetFor2UiSlip(Core::HWContext &hwc, double const freq);
		void searchRxBitShift(Core::HWContext &hwc, double const freq,
				bool _2UiSlipMode);
		void searchTxBitShift(Core::HWContext &hwc);
		void DoTxBitShiftCompensation(Core::HWContext &hwc);

		void rxPipeAlignmentCleanup(Core::HWContext &hwc, double const freq);
		void rxPipeAlignment(Core::HWContext &hwc, double const freq);
		void txPipeAlignmentCleanup(Core::HWContext &hwc);
		void txPipeAlignment(Core::HWContext &hwc, double const freq);

		void searchOnePhaserDelay(Core::Resource const &rsrc, unsigned& state,
				unsigned& delay, unsigned& phase);
		void findInitialSlipState(Core::HWContext &hwc);
		void getInitialPhaserState(Core::Resource const &rsrc,
			unsigned& RFstate, unsigned& delay, unsigned& phase);
		void setInitialPhaserState(Core::Resource const &rsrc,
			unsigned RFstate, unsigned delay, unsigned phase);
		void check4UiSlip(Core::HWContext &hwc);
		void check2UiSlip(Core::HWContext &hwc);

		// Returns true if a cal program (task) is running.  MP1SetPeriod runs
		// pipe stage alignment only if cal is not running.  The cal program sets
		// this flag, and the driver code reads it.
		bool isCalibrationProgram() const  { return _isCalProg; }
		void setCalibrationProgram(bool b) { _isCalProg = b; }
		bool isRxPipeAlignment() const  { return _isRxPipeAlign; }
		void setRxPipeAlignment(bool b) { _isRxPipeAlign = b; }
		bool isTxPipeAlignment() const  { return _isTxPipeAlign; }
		void setTxPipeAlignment(bool b) { _isTxPipeAlign = b; }
		bool isChecking2Ui() const  { return _isChecking2Ui; }
		void setChecking2Ui(bool b) { _isChecking2Ui = b; }

		// This nested class is part of MP1SetPeriod, and not part of
		// MP1BoardCalData, because the hardware access methods should be called
		// only as part of SetPeriod, not as part of regular cal data loading.
		class TxT0_OffsetPe {
		public:
			// Default cal values for use with TxT0_OffsetPe.
			static unsigned const TxT0_OffsetDefault = 0;

			void save(Core::HWContext &hwc);
			void restore(Core::HWContext &hwc);
		private:
			// Key is testerbus resource num, second is TX_T0_OFFSET_PE data
			std::map<int, unsigned int> txT0_OffsetPeData;
		};
		TxT0_OffsetPe * const getTxT0_OffsetPeObject() {return &_txT0_OffsetPe;};

		// This nested class is part of MP1SetPeriod, and not part of
		// MP1BoardCalData, because the hardware access methods should be called
		// only as part of SetPeriod, not as part of regular cal data loading.
		class RxT0_OffsetPe {
		public:
			// Default cal values for use with RxT0_OffsetPe.
			static unsigned const RxT0_OffsetDefault = 0;

			void save(Core::HWContext &hwc);
			void restore(Core::HWContext &hwc);
			void writeDefaultsToHw(Core::HWContext &hwc);
		private:
			// Key is testerbus resource num, second is RX_T0_OFFSET_PE data
			std::map<int, unsigned int> rxT0_OffsetPeData;
		};

		// This nested class is part of MP1SetPeriod, and not part of
		// MP1BoardCalData, because the hardware access methods should be called
		// only as part of SetPeriod, not as part of regular cal data loading.
		class RxT0_OffsetCm {
		public:
			// Default cal values for use with Pipe Alignment.  Not the same as the
			// run-time default cal value.  This MUST MATCH the value that is used
			// in MPT_PipeStageAlign.cpp (pipePhase_RxT0CM_var).
			static unsigned const RxT0_OffsetCmDefault = 500;

			void writeDefaultsToHw(Core::HWContext &hwc);
		};

		class StartLatDelay {
		public:
			// Default value for use during pipe alignment.
			static unsigned const startLatDelayDefault = 0;

			void save(Core::HWContext &hwc);
			void restore(Core::HWContext &hwc);
			void writeDefaultsToHw(Core::HWContext &hwc);
		private:
			// Key is testerbus resource num, second is register data
			std::map<int, unsigned int> StartLatDelayData;
		};

		class RxPort2PortDeskew {
		public:
			// Default cal value for use with RX pipe alignment.
			static unsigned const RxPort2PortDeskewDefault = 0;

			void writeDefaultsToHw(Core::HWContext &hwc);
		};

		// This nested class is part of MP1SetPeriod, and not part of
		// MP1BoardCalData, because the hardware access methods should be called
		// only as part of SetPeriod, not as part of regular cal data loading.
		class TxClockDivOs {
		public:
			void writeDefaultsToHw(Core::HWContext &hwc);
			void writeAlignDataToHw(Core::HWContext &hwc, double freq, MP1::MP1BoardCalData const &calData);
		};

		class TxPort2PortDeskew {
		public:
			// Default cal value for use with pipe alignment.
			static unsigned const TxPort2PortDeskewDefault = 0;
			void writeDefaultsToHw(Core::HWContext &hwc);
		};

		int getTxClkDlyOsAtCalTime(Core::HWContext &hwc, double freq,
				MP1::MP1BoardCalData const &calData);
		int getRxClkDlyOsAtCalTime(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData);
		int getTxClkDlyOs(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData);
		int getRxClkDlyOs(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData);



 private:
		TxT0_OffsetPe _txT0_OffsetPe;
		RxT0_OffsetPe _rxT0_OffsetPe;
		StartLatDelay _startLatDelay;
		RxPort2PortDeskew _rxPort2PortDeskew;
		TxPort2PortDeskew _txPort2PortDeskew;
		TxClockDivOs _txClockDivOs;
		RxT0_OffsetCm _rxT0_OffsetCm;
		bool _isCalProg;
		bool _isRxPipeAlign;
		bool _isTxPipeAlign;
		bool _isChecking2Ui;
		bool _is40_ChanMode;

		// Map key is testerbus resource numnber.  Second is the saved register
		// value from PE_TX_BIT_SHIFT.
		std::map<unsigned, int> savedPeTxBitShift;

		// In both maps, the key (first) is testerBus resourceNum.  The second is
		// phaser fall/rise state, delay at which that state was seen, and the
		// "actual" bits from PE_TX_PHASE, respectively.
		std::map<int, int> stateMap;
		std::map<int, int> delayMap;
		std::map<int, int> txPhaseMap;

    // Singleton constructor is private.
    MP1SetPeriod();
    ~MP1SetPeriod();

		// Private internal moonAlignFine.  Client code should call the public
		// verison (without the underscore).
		void _moonAlignFine(unsigned const period, Core::HWContext &hwc, int moon_period);

    // Disallow copies of any kind.
    MP1SetPeriod(MP1SetPeriod const &);
    MP1SetPeriod &operator=(MP1SetPeriod const &);
  };
}

