/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ThctlImaFabric.h" // Assure can compile standalone.
#include "EvsEventHandler.h"
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "cosmos/cosmlib/time/CpuTickTime.h"
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "core/testerbus/resource/RsrcItemIter.h"

#include <iomanip>
#include <sys/time.h>

#include "XDB/Phoenix/derived/registers/THCTL.h"

using namespace LTXC;
using Phoenix::ThctlImaFabric;

#define getThreadId pthread_self

namespace {
	// Mutex used throughout event mechanism for master control.
	//  Locks all masterEvent Hw related items.
	Cosmos::Mutex _masterEventHw;

	ThctlImaFabric::TimeCorrolator _timeCorrolator;
	Core::TesterBus::EventHandler *_eventHandler = 0; // Singleton created when needed.

	const int    ClkRefWaitDly(10000); // 10ms.
	const double MaxFreqStep (0.25e6);
	const double MaxFrequency(50.0e6);
	const double MinFrequency(48.25e6);
	const double FreqRounder (0.05);

	const double DefaultClkRefFreq(50.0e6);

	double _systemClkRefFreq(DefaultClkRefFreq);

	//----------------------------------------------------------------------
	// Data alignment sequence.
	enum {
		// opcodes followed by 8 bit operand
		EVSW_OPC_SYNCDBS  = 0x1,
		EVSW_OPC_STARTPAT = 0x2,
		EVSW_OPC_RESUME   = 0x3,
		EVSW_OPC_STOP     = 0x4,
		EVSW_OPC_DONE     = 0x5,
		EVSW_OPC_R6       = 0x6,
		EVSW_OPC_R7       = 0x7,
		EVSW_OPC_R8       = 0x8,
		EVSW_OPC_MSYNCOP  = 0x9,
		EVSW_OPC_RTMSTMP  = 0xA,
		EVSW_OPC_CRC      = 0xB,
		EVSW_OPC_EOPC     = 0xC,
		// opcodes with no operand
		EVSW_OPC_NULL     = 0x0,
		EVSW_OPC_NOP      = 0xD,
		EVSW_OPC_SYNC10   = 0xE,
		EVSW_OPC_FFRST    = 0xF,
		// exteneded opcodes when EVSW_OPC_EOPC operand contains instruction
		EVSW_EOPC_TMSTMP  = 0x1,
		EVSW_EOPC_CRCSTRT = 0x2,

		EVS_RTC_INIT_VAL = 0xa	// Expect value from RTC alignment.
	};

	const unsigned int _linkCalMicroCode[] = {
		// each value = 4bit nibble matching event order on link: event 3-0, 7-4, OpCode, ...
        0x0, 0x0, EVSW_OPC_NOP,     // opcode event, null
        0x0, 0x0, EVSW_OPC_FFRST,   // reset write port of cpin fifo
        0x0, 0x0, EVSW_OPC_NULL | 0x40, // with msync to reset read port of cpin fifo 
        0x0, 0x0, EVSW_OPC_NULL, 
        0x0, 0x0, EVSW_OPC_NOP,     // aligment NOP in cpin rx fifo
        0x0, 0x0, EVSW_OPC_NOP,     // aligment NOP in cpin rx fifo
        0x0, 0x0, EVSW_OPC_MSYNCOP, // cmd for setting the mync operation register
        0x0, 0x0, 0x0,              // operand msb  the mync operation register
        0x0, 0x0, 0x3,              // operand lsb  the mync operation register, reset RTC and ERTC
        0x0, 0x0, EVSW_OPC_NOP,     // opcode event, null
        0x0, 0x0, EVSW_OPC_NOP | 0x40, // with msync
        0x0, 0x0, EVSW_OPC_EOPC,    // extended opcode to request timestamp
        0x0, 0x0, EVSW_EOPC_TMSTMP >>4,   // Upper 4 bit value of TMSTMP.
        0x0, 0x0, EVSW_EOPC_TMSTMP & 0xF, // Lower 4 bit value of TMSTMP.
        0x0, 0x0, EVSW_OPC_NOP,      // opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra1  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra2  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra3  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra4  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra5  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra6  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra7  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra8  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra9  : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra10 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra11 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra12 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra13 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra14 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra15 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra16 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra17 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra18 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP,      // extra19 : opcode event, null
        0x0, 0x0, EVSW_OPC_NOP       // extra20 : opcode event, null
	};
} // end of private namespace

//--------------------------------------------------------------------------
ThctlImaFabric::ThctlImaFabric(const Core::InstrumentInfo &iInfo, Core::RegisterBus &seg0,
							   Core::RegisterBus &evs, Core::RegisterBus &thc, Phoenix::EvsModule &emod):
	ImaEventFabric(iInfo), 
	_seg0Bus(seg0), _evsBus(evs), _thcBus(thc), 
	_evsMod(emod), _evHandler(0),
	_activeSlots(0), _activeLinks(0), _imaPhy(0), _linkAlignErr(false), _systemClkRefTicks(0)
{ 
	using namespace THCTL::SEG1::EVS;
	CpiRegBus &evsCpi(static_cast<CpiRegBus&>(evs.wrappedBus()));
	_iStatusErr = evsCpi.registerStatusItem("EVS::ERROR", Core::HwStatus::Error, EV_STAT, 
											(EV_STAT_DULCK      | EV_STAT_RULCK |
											 EV_STAT_SLT_LNKERR | EV_STAT_OPERR |
											 EV_STAT_IMA_LNKERR | EV_STAT_LOG_OVF), 0,true);
	evsCpi.registerStatusItem(EvsCtl_Mirror::EVDAT_AVA,   Core::HwStatus::Info, EV_STAT, EV_STAT_LOG_DAV, 0,true);
	evsCpi.registerStatusItem(EvsCtl_Mirror::EVOPC_EMPTY, Core::HwStatus::Info, OPC_CSR, OPC_CSR_OPC_EMPTY,0,true);
}

ThctlImaFabric::~ThctlImaFabric()
{
}

void ThctlImaFabric::createRsrcGroups()
{
	if (!_pciFabric)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ThctlImaFabric CreateRsrcGroups", "PciFabric not set.");

	_slotLinks.clear();	// Init our slotLink table and determine active slots.
	Cosmos::BitMask actLinks; 
	for(int i(0); i < 21; ++i) { // Get link from each slot including THCTL.
		CpiEventLink *elink(_pciFabric->getSlotFabric(i).findEventLink());
		_slotLinks.push_back(elink);
		if (elink) {
			actLinks += i;
			int rNum(elink->imaSlot());
			if (rNum > 20) rNum = 20; // Reposition thctl to evs item20.
			rNum += _evsMod.getBaseRsrc();
			elink->setEvsRsrcId(Core::ResourceManager::Reference().getResourceId(rNum));
		}
	}

	Cosmos::BitMask actSlots(actLinks);
	actSlots.shift(_evsMod.getSlotId()&~31); // Shift to slot based position.
	_activeSlots = &Core::ResourceManager::Reference().createResourceGroup
		((_imaName+"_ActiveEvsSlots"), actSlots);

	actLinks.shift(_evsMod.getBaseRsrc());	// Shift link mask to proper resource alignment to create mask.
	_activeLinks = &Core::ResourceManager::Reference().createResourceGroup
		((_imaName+"_ActiveEvsLinks"), actLinks);

	Cosmos::BitMask phyMsk;	
	phyMsk += _evsBus.getBaseRsrc();
	phyMsk += _evsBus.getBaseRsrc()+1; // Create the physical GBitLink RsrcMask.
	_imaPhy = &Core::ResourceManager::Reference().createResourceGroup
		((_imaName+"_EVSGBIT"), phyMsk);
}

//-----------------------------------------------------------------------
Core::TesterBus::EventHandler &ThctlImaFabric::getHandler()
{
	if (!_eventHandler) {
		Cosmos::Mutex::Lock lock(_masterEventHw); // Lock for update.
		if (!_eventHandler) { // Recheck after lock.
			// First accessor to this point, create handler and establish timeCorrolator.
			CpiEvLinkTable emptySlave;
			CpiEvLinkTable *slaveLinks(&emptySlave);
			if (_pciFabric->linkedIma()) 
				slaveLinks = &static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric())._slotLinks;
			EvsEventHandler *ptr(new EvsEventHandler(_evsBus, _masterEventHw, _slotLinks, *slaveLinks));
			_eventHandler = ptr; // Only set pointer after construction is completed.
			_evHandler = ptr;
			Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			_evHandler->initHw(hwc);
		}
	}
	return *_eventHandler;
}

//-----------------------------------------------------------------------
double ThctlImaFabric::validateClkRefFreq(double reqFreq)
{
	if (reqFreq < FreqRounder) return DefaultClkRefFreq;
	if ((reqFreq > (MaxFrequency + FreqRounder)) || 
		(reqFreq < (MinFrequency - FreqRounder))) {
		std::stringstream detail;
		detail <<"Requested freq:"<<Cosmos::FrequencyValue(reqFreq)
			   <<", Min/Max="<<Cosmos::FrequencyValue(MinFrequency)
			   <<" / "<<Cosmos::FrequencyValue(MinFrequency);
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::EstablishSystemClockFrequency Out of range", detail.str());
	}
	if (reqFreq > MaxFrequency) return MaxFrequency;
	if (reqFreq < MinFrequency) return MinFrequency;
	return reqFreq; //FreqRounder(reqFreq);
}

void ThctlImaFabric::setClkRefFreq(double freq, int64_t ticks, bool force)
{
    _systemClkRefTicks = ticks;
    // Expect to be called with freq<=0 to set default, without error.
	if (freq < 1.05) 
		freq = validateClkRefFreq(-1); // Get system default

	static int maxTry = -1;
	if (maxTry < 0) {
		const char *max_try_str = getenv("LTXC_DEBUG_MAX_TRY");
		maxTry = (max_try_str != NULL) ? atoi(max_try_str) : 50;    // defaults to 50. Refer to SPR158505 for more information.
	}

	Cosmos::Mutex::Lock lock(_masterEventHw); // Lock for update.
	bool changed(freq != _systemClkRefFreq);
	if (changed || force) {
		Core::HWContext hwc;
		Core::Resource sysRsrcs("AllSystemResources");
		Core::HWContext::ResourcePusher pushit(hwc, sysRsrcs);
		std::string errString;
		if (!hwc.isSimMode()) { // Move up/down by max step amount.
			disableEventLink(hwc);	// Disable the event link before changing ClkRef. They will be re-enabled by syncClocks().
			hwc.usDelay().wait();	// Wait for all slots before continuing.
			double cfreq(_systemClkRefFreq);
			if (cfreq < freq) { 
				while((cfreq += MaxFreqStep) < freq) 
					_progClkRef(hwc, cfreq);
			}
			else 
				while((cfreq -= MaxFreqStep) > freq) 
					_progClkRef(hwc, cfreq);

			_systemClkRefFreq = _progClkRef(hwc, freq, &_linkAlignErr);
			if (_linkAlignErr) errString="ProgramError";
		}
		else 
			_systemClkRefFreq = _calcSimRef(freq);

		if (!hwc.isSimMode() && _evsMod.isAlive(hwc)) {
			for(int tcnt(0); true; ) {
				lock.lock(); // (Re)Lock for loop start.

				bool aErr(_syncClocks(hwc));
				aErr   |= _cycleAlign(hwc);

				// Send resync across system (multiple ima's).
				Core::Register &reg(hwc.getRegister());
				using namespace THCTL::SEG1; // EVS is on Seg1 bus.
				reg.setRegisterBus(_evsBus);
				int rtcFlg(3);		// Issue resync.
				reg.write(EVS::OPC_CSR, (EVS::OPC_CSR_OPC_WE | EVS::OPC_CSR_GMSYNC |
										 (EVSW_OPC_MSYNCOP << EVS::OPC_CSR_OPC_OFFSET) |
										 (rtcFlg           << EVS::OPC_CSR_OPERAND_OFFSET)));
				reg.read(EVS::OPC_CSR);		// Dummy read.

				// Re-sync time corrolator since RTC's were updated.
				_timeCorrolator.update(hwc, _seg0Bus, _evsBus);
				lock.unlock(); // Done with masterEvent HW lock section.

				aErr |= !checkAlignment(hwc);

				if (!aErr) { // Made it thru with no err, break out.
					if (tcnt > 0) 	
						std::cout<<"++++ ImaFabric-SyncClock alignment passed on try "<<tcnt+1<<std::endl;
					break; 
				}

				if (++tcnt >= maxTry) {
					_linkAlignErr = true;
					std::cout<<"**** ImaFabric-SyncClock alignment error,"
							 <<" giving up. Tried "<<tcnt<<" times."<<std::endl;
					break;
				}
			}
		}
		else {
			_timeCorrolator.setClkRefFreq(freq);
			_linkAlignErr = !hwc.isSimMode(); // If NO EVS we have an alignment error.
		}
		if (!_linkAlignErr) errString = "OK";
		else if (errString.empty()) errString = "AlignError";
		_evsMod.updateAttribute("ClkRef50",errString);
	}
}

double ThctlImaFabric::getClkRefFreq()
{
	return _systemClkRefFreq;
}

int64_t ThctlImaFabric::getClkRefTicks()
{
	return _systemClkRefTicks;
}

//-----------------------------------------------------------------------
bool ThctlImaFabric::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool errStat(_iStatusErr->isSet());
    if (errStat) {
        Core::HWContext hwc;
        Core::Register &reg(hwc.getRegister());

        using namespace THCTL::SEG1::EVS; // Set to Segment1-EVS register space.
        reg.setRegisterBus(_evsBus);

        unsigned int evStat(reg.read(EV_STAT)); // Read the raw status.

        // Process Evs error status.
        std::stringstream detail;
        detail<<"EVSERR(0x"<<std::hex<<evStat<<std::dec<<"):";

        if (evStat & (EV_STAT_SLT_LNKERR |
                      EV_STAT_DULCK |
                      EV_STAT_RULCK)) {
            int srx(reg.read(SRX_CSR));
            detail<<" SLT_LNKERR("<<std::hex<<srx;
            if (srx & (SRX_CSR_CHKERR | SRX_CSR_AERR))
                detail<<"/"<<reg.read(SRX_ERR);
            detail<<std::dec<<")";
            if (srx & SRX_CSR_DULCK)  detail<<"-DuLck";
            if (srx & SRX_CSR_RULCK)  detail<<"-RuLck";
            if (srx & SRX_CSR_CHKERR) detail<<"-ChkErr";
            if (srx & SRX_CSR_AERR)   detail<<"-AErr";
            reg.write(SRX_CSR, (SRX_CSR_DULCK  | SRX_CSR_RULCK |
                                SRX_CSR_CHKERR | SRX_CSR_AERR));
        }
        if (evStat & EV_STAT_IMA_LNKERR) {
            int ic1(reg.read(IMA_CSR1));
            int ir0(reg.read(IRX_PHY0));
            detail<<" IMA_LNKERR("<<std::hex<<ic1<<"/"<<ir0<<")"<<std::dec;
            if (ic1 & IMA_CSR1_RXD_ERR)  detail<<"-RxdEr";
            if (ic1 & IMA_CSR1_TX_OVF_ERR) detail<<"-TxOvf";
            if (ic1 & IMA_CSR1_RX_OVF_ERR) detail<<"-RxOvf";
            if (ic1 & IMA_CSR1_RX_UDF_ERR) detail<<"-RxUdf";
            if (ic1 & IMA_CSR1_RX_PTY_ERR) detail<<"-RxPty";

            if (ir0 & IRX_PHY0_LOS)      detail<<"-LOSync";
            if (ir0 & IRX_PHY0_CHNRA)    detail<<"-ChnRa";
            if (ir0 & IRX_PHY0_BYTE_RA)  detail<<"-BytRa";
            if (ir0 & IRX_PHY0_SYM_ERR)  detail<<"-SymEr";
            if (ir0 & IRX_PHY0_DISP_ERR) detail<<"-DspEr";

            reg.write(IMA_CSR1, (IMA_CSR1_RXD_ERR | IMA_CSR1_TX_OVF_ERR | IMA_CSR1_RX_OVF_ERR | 
                                 IMA_CSR1_RX_UDF_ERR | IMA_CSR1_RX_PTY_ERR));
            reg.write(IRX_PHY0, (IRX_PHY0_LOS | IRX_PHY0_CHNRA | IRX_PHY0_BYTE_RA | 
                                 IRX_PHY0_SYM_ERR | IRX_PHY0_DISP_ERR));
            reg.write(IMA_CSR0, (IMA_CSR0_LNKERR |
                                 IMA_CSR0_PHYUP_WE | IMA_CSR0_PHYUP));
        }

        if (evStat & EV_STAT_OPERR) {
            int operr(reg.read(OPC_CSR));
            detail<<" OPERR";
            if (operr & OPC_CSR_DUN_OVF) detail<<"-Done";
            if (operr & OPC_CSR_OPC_OVF) detail<<"-Opc";
            reg.write(OPC_CSR, (OPC_CSR_DUN_OVF | OPC_CSR_OPC_OVF));
        }
        if (evStat & EV_STAT_LOG_OVF) {
            int lerr(reg.read(EVLOG_CSR));
            detail<<" LOG";
            if (lerr & EVLOG_CSR_OVF) detail<<"-OVF";
            if (lerr & EVLOG_CSR_UNF) detail<<"-UNF";
            reg.write(EVLOG_CSR, (EVLOG_CSR_OVF | EVLOG_CSR_UNF));
            if (_evHandler)
                _evHandler->markOverFlowErr();
        }
        estat.insertError(_evsMod.getSlotId(), 0x40000010, detail.str());
    }
    // add eventHandler error after register status errors.
    if (_evHandler) // Hw status error could induce handler error.
        errStat |= _evHandler->checkAndClearStatus(estat);

    return errStat;
}

//--------------------------------------------------------------------------
void ThctlImaFabric::initialize(Core::HWContext &hwc)
{
	Cosmos::Mutex::Lock lock(_masterEventHw); // Lock for update.
	_syncImas(hwc);	// Initiate a sync-up of the Ima modules. (One time config)
}

//-----------------------------------------------------------------------
void ThctlImaFabric::defaultEvsSetup(Core::HWContext &hwc)
{
	if (_evHandler) 			// Have the handler init what it can.
		_evHandler->initHw(hwc);

	if (_pciFabric->linkedIma()) {
		// If linked have our partner establish it's EVS default setup.
		// Do before our default, as master can over-ride.
		ThctlImaFabric &slave(static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric()));
		slave.defaultEvsSetup(hwc);
	}

	Core::Register &reg(hwc.getRegister());
	Core::Resource evsRsrc(_evsMod.getRsrcId());
	reg.setResource(evsRsrc); // Select all links in EVS.
	using namespace THCTL::SEG1::EVS;

	Cosmos::Mutex::Lock lock(_masterEventHw); // Lock for update.
	reg.write(MR_EVNT_P, 0);
	for(int i(0); i < 4; ++i) // Select local events for input.
		reg.write(MR_EVNT, 0xaaaaaaaa);

	reg.write(MR_GEN_P, MR_GEN_P_ADR_WE | 0); // Select line 0.
	for(int i(0); i < 8; ++i)  // Default CPU event generation to be pulsed events.
		reg.write(MR_GEN, 0x99999999); // All events(8 per reg) = enable + 1:pulse.

	reg.write(SL_EVNT_P, 0);
	for(int i(0); i < 64; ++i) // Hardwire all input events to 0.
		reg.write(SL_EVNT, 0xff);	// Selection255 = hard-wired 0.

	reg.write(SLT_EVNT_P, SLT_EVNT_P_ADR_WE | 0); // Select line 0.
	for(int i(0); i < 8; ++i)  // Disable event output for all slots. 
		reg.write(SLT_EVNT, 0); 

	reg.write(F0_MASK0, 0);	// Clear fail 'OR' trees, for all slots.
	reg.write(F0_MASK1, 0);
	reg.write(F1_MASK0, 0);
	reg.write(F1_MASK1, 0);

	// Both DONE_MSK and DONE_OPC share the same DONE_CSR pointer,
	// thus MUST have two separate loops
	reg.write(DONE_CSR, DONE_CSR_ADR_WE | 0);
	for(int idx(0); idx < 256; ++idx) // Default done Masks to 0.
		reg.write(DONE_MSK, 0);
	reg.write(DONE_CSR, DONE_CSR_ADR_WE | 0); // reinit pointer
	for(int idx(0); idx < 256; ++idx) // Default done OPCs to Done.
		reg.write(DONE_OPC, DONE_OPC_OPC_WE | (ImaEvent::EOpDone << DONE_OPC_OPC_OFFSET) | // (0 << DONE_OPC_ACL_OFFSET)
		                    DONE_OPC_ID_WE | (idx << DONE_OPC_ID_OFFSET));

	// Both FRAME_MSK and FRAME_OPC share the same FRAME_CSR pointer,
	// thus MUST have two separate loops
	reg.write(FRAME_CSR, FRAME_CSR_ADR_WE | 0);
	for(int idx(0); idx < 64; ++idx) // Default frame Masks to 0.
		reg.write(FRAME_MSK, 0);
	reg.write(FRAME_CSR, FRAME_CSR_ADR_WE | 0); // reinit pointer
	for(int idx(0); idx < 64; ++idx) // Default frame OPCs to NOP.
		reg.write(FRAME_OPC, FRAME_OPC_OPC_WE | (0 << FRAME_OPC_OPC));

	reg.write(MSYNC_CSR, MSYNC_CSR_OPSEL_WE); // Set MSYNC to normal operation, default delay
	reg.write(MSYNC_DLY, MSYNC_DLY_DAT_RESET);
	reg.write(DONE_CSR, DONE_CSR_POLL_WE | DONE_CSR_POLL); 	// Enable done poller.
	reg.write(FRAME_CSR, FRAME_CSR_POLL_WE | FRAME_CSR_POLL); 	// Enable frame poller.
	reg.write(COIN_CSR, (COIN_CSR_MPHASE_WE | COIN_CSR_WAIT_WE | COIN_CSR_EN_WE | 
						 (isMaster()) ? COIN_CSR_EN : 0)); // Coin, master=On, slave=Off.

	reg.write(EVLOG_CSR, (EVLOG_CSR_CLR | EVLOG_CSR_OVF | EVLOG_CSR_UNF));
	reg.write(EVLATCH0,  0xffffffff);
	reg.write(EVLATCH1,  0xffffffff);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
namespace {
        // Wait for bits in mdat to be at the correct state as defined by the value of isZero. Return true if desired state met
        // If more than one bit is set in mdat, then it waits for ALL bits to be at the correct state.
        // If timeout defined in hwc.usDelay occurs before the bits are at the desired state, then return false.
	bool waitFor(Core::HWContext &hwc, unsigned int &rdata, int func, unsigned int mdat, bool isZero) {
		Core::Register &reg(hwc.getRegister());
		bool tout(false);
		int trys(2);
		while(trys > 0) {
			rdata = reg.read(func);
		        unsigned int ldat(mdat & ((isZero) ? rdata : ~rdata));
			if (ldat == 0) return true; // Wait condition met.
			if (!tout) {
				tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
				if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
			}
			else --trys;
		}
		return false; 			// Timeout.
	}
  /*
	bool waitFor(Core::HWContext &hwc, unsigned int &rdata, int func, unsigned int mdat, bool isZero) {
		Core::Register &reg(hwc.getRegister());
		bool tout(false);
		int trys(2);
		while(trys > 0) {
			rdata = reg.read(func);
		        unsigned int ldat(mdat & rdata);
			if ((ldat == 0) == isZero) return true; // Wait condition meet.
			if (!tout) {
				tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
				if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
			}
			else --trys;
		}
		return false; 			// Timeout.
	}
  */
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
bool ThctlImaFabric::_imaPllInit(Core::HWContext &hwc, int step)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
	Core::HWContext::ResourcePusher pusher(hwc, phyRsrc);
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.

	hwc.usDelay().wait(); // Assure all writes are done, both ima's.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	if (step==0) {					// Start condition.
		reg.write(IRX_PHY0, (IRX_PHY0_INV_WE | // Clear invert
							 IRX_PHY0_PRBS_WE)); // Disable PRBS.
		reg.write(ITX_PHY0, (ITX_PHY0_INH_WE  | // Assure driver is on.
							 ITX_PHY0_LPBK_WE |	// Loopback off
							 ITX_PHY0_PRBS_WE | // Prbs off.
							 ITX_PHY0_DFC_WE  | ITX_PHY0_DFC_RESET |
							 ITX_PHY0_PRE_WE  | ITX_PHY0_PRE_RESET));
		reg.write(IMA_CSR1, (IMA_CSR1_LPBK_WE));
		unsigned int rdata(0);
		hwc.usDelay() |= reg.getTag(100).get(); // Wait upto 100us for Pll LCK.
		waitFor(hwc, rdata, IMA_CSR0, IMA_CSR0_PLL_LCK, false);
		hwc.usDelay() = 0; // Clear remaining timeout.

								// Set Master / Slave mode.
		reg.write(EV_STAT, (isMaster()) ? 0 : EV_STAT_SLAVE);
		reg.write(IMA_CSR0, (IMA_CSR0_TXSYNC | // Clear TxSync indication.
							 IMA_CSR0_GTP_RST)); // Reset the interface.
		hwc.usDelay() |= reg.getTag(100).get(); // Wait upto 100us for Pll LCK.
		waitFor(hwc, rdata, IMA_CSR0, IMA_CSR0_PLL_LCK, false);
		return false;
	}
	hwc.usDelay() |= 100; // Wait upto 100us for TxSync.
	unsigned int rdata(0);
	waitFor(hwc, rdata, IMA_CSR0, IMA_CSR0_TXSYNC, false);
	hwc.usDelay() = 0; // Clear remaining timeout.
	if ((rdata ^ (IMA_CSR0_PLL_LCK |
				  IMA_CSR0_TXSYNC)) & (IMA_CSR0_PLL_LCK |
									   IMA_CSR0_TXSYNC)) {
		std::cout<<"**"<<_imaName<<"-ImaLink Pll init error";
		std::cout<<", IMA_CSR0=0x"<<std::hex<<rdata<<std::dec<<" (";
		if (!(rdata & IMA_CSR0_PLL_LCK)) std::cout<<" PLL_LCK";
		if (!(rdata & IMA_CSR0_TXSYNC))  std::cout<<" TXSYNC";
		std::cout<<" )"<<std::endl;
		return true;
	}
	return false;
}
		
bool ThctlImaFabric::_imaCdrLock(Core::HWContext &hwc, int step)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
	Core::HWContext::ResourcePusher pusher(hwc, phyRsrc);
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.

	hwc.usDelay().wait(); // Assure all writes are done, both ima's.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	if (step==0) {					// Start condition, init the recievers.
		reg.write(IRX_PHY0, (IRX_PHY0_INV_WE | // Clear invert
							 IRX_PHY0_PRBS_WE)); // Disable PRBS.
		reg.write(IRX_PHY1, (IRX_PHY1_EQMIX_WE  | IRX_PHY1_EQMIX_RESET |
							 IRX_PHY1_EQPOLE_WE | IRX_PHY1_EQPOLE_RESET));
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	reg.write(IRX_PHY0, IRX_PHY0_CDR_LCK); // Clear cdr lock indication.
	reg.read(IRX_PHY0);			// Dummy read.
	hwc.usDelay() |= 50;		// Wait upto 50us for CDR.
	bool err(false);
	unsigned int rdata(0);
	std::stringstream detail;
	for(Core::RsrcItemIter rItr(phyRsrc); !rItr.atEnd(); ++rItr) {
		reg.setResource(*rItr);
		if (!waitFor(hwc, rdata, IRX_PHY0, IRX_PHY0_CDR_LCK, false)) {
			err = true;
			detail<<", GTP["<<rItr.getInstrRelativeId()<<"] IRX_PHY0=0x"<<std::hex<<rdata<<std::dec;
		}
	}
	hwc.usDelay() = 0; // Clear out leftover timeout.
	rdata = reg.read(IMA_CSR0);
	if (err || ((rdata ^ (IMA_CSR0_PLL_LCK |
						  IMA_CSR0_TXSYNC)) & (IMA_CSR0_PLL_LCK |
											   IMA_CSR0_TXSYNC))) {
		std::cout<<"**"<<_imaName<<"-ImaLink CDR lock error";
		if ((rdata ^ (IMA_CSR0_PLL_LCK | IMA_CSR0_TXSYNC)) & (IMA_CSR0_PLL_LCK | IMA_CSR0_TXSYNC)) {
			std::cout<<", IMA_CSR0=0x"<<std::hex<<rdata<<std::dec<<" (";
			if (!(rdata & IMA_CSR0_PLL_LCK)) std::cout<<" PLL_LCK";
			if (!(rdata & IMA_CSR0_TXSYNC))  std::cout<<" TXSYNC";
			std::cout<<" )";
		}
		if (err) std::cout<<detail.str();
		std::cout<<std::endl;
		return true;
	}
	return false;
}

bool ThctlImaFabric::_imaCommaAlg(Core::HWContext &hwc, int step)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
	Core::HWContext::ResourcePusher pusher(hwc, phyRsrc);
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.

	hwc.usDelay().wait(); // Assure all writes are done, both ima's.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	if (step==0) {					// Step0 = Force comma's into TX.
		reg.write(ITX_PHY1, (ITX_PHY1_FRC_WE | ITX_PHY1_FRC |
							 ITX_PHY1_DAT_WE | (3 << ITX_PHY1_ISK_OFFSET) | // K characters.
							 (0xbcbc << ITX_PHY1_DAT_OFFSET)));        // 2 bytes comma code.
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	if (step>=3) {			// Step3 = Disable transmitter, after reciever disabled.
		reg.write(ITX_PHY1, ITX_PHY1_FRC_WE);
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	if (step==1) {			// Step1 = Enable reciever, enable comma detect.
		reg.write(IRX_PHY0, (IRX_PHY0_CMD_EN_WE | (1 << IRX_PHY0_CMD_EN_OFFSET) |
							 IRX_PHY0_CMA_DET));
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	// Step2 = do the test.
	hwc.usDelay() |= 50; // Wait upto 50us for comma detect.
	bool err(false);
	unsigned int rdata(0);
	std::stringstream detail;
	for(Core::RsrcItemIter rItr(phyRsrc); !rItr.atEnd(); ++rItr) {
		reg.setResource(*rItr);
		waitFor(hwc, rdata, IRX_PHY0, IRX_PHY0_CMA_DET, false);
		if ((rdata ^ (IRX_PHY0_CMA_DET | IRX_PHY0_BYTE)) & 
			(IRX_PHY0_CMA_DET | // CMA Detect true.
			 IRX_PHY0_BYTE)) {  // Byte aligned true.
			err = true;
			detail<<", GTP["<<rItr.getInstrRelativeId()<<"] IRX_PHY0=0x"
				  <<std::hex<<rdata<<std::dec<<"(";
			if (!(rdata & IRX_PHY0_CMA_DET)) detail<<" CMA_DET";
			if (!(rdata & IRX_PHY0_BYTE))    detail<<" BYTE";
			detail<<" )";
		}
	}
	hwc.usDelay() = 0; // Clear remaining timeout delay.
	if (err)
		std::cout<<"**"<<_imaName<<"-ImaLink Comma align error"<<detail.str()<<std::endl;

	// Turn off comma alignment recieving.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	reg.write(IRX_PHY0, (IRX_PHY0_CMD_EN_WE | 
						 IRX_PHY0_CMA_DET | 
						 IRX_PHY0_BYTE_RA));
	hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
	return err;
}

bool ThctlImaFabric::_imaChanBond(Core::HWContext &hwc, int step)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
	Core::HWContext::ResourcePusher pusher(hwc, phyRsrc);
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.

	hwc.usDelay().wait(); // Assure all writes are done, both ima's.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	if (step==0) {					// Step0 = Init transmit.
		reg.write(ITX_BOND, (ITX_BOND_FRC_WE | ITX_BOND_FRC |
							 ITX_BOND_PTR_WE | (0 << ITX_BOND_PTR_OFFSET) |
							 ITX_BOND_DAT_WE | 0x1B15C     ));
		reg.write(ITX_BOND, (ITX_BOND_PTR_WE | (1 << ITX_BOND_PTR_OFFSET) |
							 ITX_BOND_DAT_WE | 0x100BC     ));
		reg.write(ITX_BOND, (ITX_BOND_PTR_WE | (2 << ITX_BOND_PTR_OFFSET) |
							 ITX_BOND_DAT_WE | 0x0         ));
		reg.write(ITX_BOND, (ITX_BOND_PTR_WE | (3 << ITX_BOND_PTR_OFFSET) |
							 ITX_BOND_DAT_WE | 0x0         ));
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	if (step>=3) {			// Step3 = Disable transmitter, after reciever disabled.
        reg.write(ITX_BOND, ITX_BOND_FRC_WE);
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	if (step==1) {					// Step1 = Enable reciever.
		reg.write(IRX_PHY0, (IRX_PHY0_CBND_EN_WE | IRX_PHY0_CBND_EN  | 
							 IRX_PHY0_CHNA     | 
							 IRX_PHY0_CHNRA    | 
							 IRX_PHY0_SYM_ERR  |
							 IRX_PHY0_DISP_ERR |
							 IRX_PHY0_LOS));
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	// Step2 = do the test.
	hwc.usDelay() |= 50; // Wait upto 50us for TxSync.
	bool err(false);
	unsigned int rdata(0);
	std::stringstream detail;
	for(Core::RsrcItemIter rItr(phyRsrc); !rItr.atEnd(); ++rItr) {
		reg.setResource(*rItr);
		waitFor(hwc, rdata, IRX_PHY0, IRX_PHY0_CMA_DET, false);
		if ((rdata ^ (IRX_PHY0_CHNA | IRX_PHY0_BYTE)) & 
			(IRX_PHY0_BYTE    | // Byte alignment maintained.
			 IRX_PHY0_BYTE_RA | 
			 IRX_PHY0_CHNA    | // Chan aligned.
			 IRX_PHY0_SYM_ERR | // no errors.
			 IRX_PHY0_DISP_ERR |
			 IRX_PHY0_LOS)) {
			err = true;
			detail<<", GTP["<<rItr.getInstrRelativeId()<<"] IRX_PHY0=0x"
				  <<std::hex<<rdata<<std::dec<<"(";
			if (!(rdata & IRX_PHY0_BYTE))    detail<<" BYTE";
			if (  rdata & IRX_PHY0_BYTE_RA)  detail<<" BYTE_RA";
			if (!(rdata & IRX_PHY0_CHNA))    detail<<" CHNA";
			if (  rdata & IRX_PHY0_SYM_ERR)  detail<<" SYM_ERR";
			if (  rdata & IRX_PHY0_DISP_ERR) detail<<" DISP_ERR";
			if (  rdata & IRX_PHY0_LOS)      detail<<" LOS";
			detail<<" )";
		}
	}
	hwc.usDelay() = 0; // Clear remaining timeout delay.
	if (err)
		std::cout<<"**"<<_imaName<<"-ImaLink ChanBond error"<<detail.str()<<std::endl;

	// Disable recieved channel bonding.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	reg.write(IRX_PHY0, (IRX_PHY0_CBND_EN_WE |
						 IRX_PHY0_CHNA | 
						 IRX_PHY0_CHNRA));
	hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
	return err;
}

bool ThctlImaFabric::_imaWordAlgn(Core::HWContext &hwc, int step)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
	Core::HWContext::ResourcePusher pusher(hwc, phyRsrc);
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.

	hwc.usDelay().wait(); // Assure all writes are done, both ima's.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	if (step==0) {					// Step0 = set TX data  for RXBS check
		// this ensures that the two byte rxdata matches the orientation of the txdata
		for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
			reg.setResource(*rItr);
			reg.write(ITX_PHY1, (ITX_PHY1_FRC_WE | ITX_PHY1_FRC |
								 ITX_PHY1_DAT_WE | (rItr.getInstrRelativeId()?0x5678:0x1234)));
		}
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	if (step>=2) {			// Step2 = Disable transmitter
		reg.write(ITX_PHY1, ITX_PHY1_FRC_WE);
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	// Step1 = do the test.
	bool err(false);
	std::stringstream detail;
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		reg.setResource(*rItr);
        reg.write(IRX_PHY2, IRX_PHY2_RXBS_WE); // Trigger capture no byteSwap.
        reg.read(IRX_PHY2); // Dummy read.
        unsigned int rdataNS(reg.read(IRX_PHY2)); // Read non-swapped data.
        reg.write(IRX_PHY2, IRX_PHY2_RXBS_WE | IRX_PHY2_RXBS);  // Trigger byteSwap capture.
        reg.read(IRX_PHY2); // Dummy read.
        unsigned int rdataBS(reg.read(IRX_PHY2)); // Read swapped data.
		unsigned int expData(rItr.getInstrRelativeId()?0x5678:0x1234);
		bool cerr(false);
		if (((rdataNS & IRX_PHY2_DAT) != expData) &&
			((rdataBS & IRX_PHY2_DAT) != expData)) err=cerr=true;
		else 
			if ((rdataNS & IRX_PHY2_DAT) == expData)
				reg.write(IRX_PHY2, IRX_PHY2_RXBS_WE); // Set back to no byteSwap.
		detail<<", GTP["<<rItr.getInstrRelativeId()<<"] IMA_PHY2=0x"
			  <<std::hex<<rdataNS<<"/BS=0x"<<rdataBS;
		if (cerr) detail<<",**Exp=0x"<<expData;
		detail<<std::dec;
	}
	hwc.usDelay() = 0; // Clear remaining timeout delay.
	if (err)
		std::cout<<"**"<<_imaName<<"-ImaLink WordAlign error"<<detail.str()<<std::endl;
	return err;
}

bool ThctlImaFabric::_imaLinkVerify(Core::HWContext &hwc, int step)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
	Core::HWContext::ResourcePusher pusher(hwc, phyRsrc);
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.

	hwc.usDelay().wait(); // Assure all writes are done, both ima's.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	if (step==0) {				// Step0 = do final error clear and enable link.
		reg.write(IRX_PHY0, (IRX_PHY0_LOS | IRX_PHY0_CHNRA | IRX_PHY0_BYTE_RA | 
							 IRX_PHY0_SYM_ERR | IRX_PHY0_DISP_ERR | IRX_PHY0_LNKERR));
		reg.write(IMA_CSR0, (IMA_CSR0_PHYUP_WE | IMA_CSR0_PHYUP |
							 IMA_CSR0_ENSTAT_WE | IMA_CSR0_ENSTAT));
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	bool err(false);
	unsigned int rdata(0);
	std::stringstream detail;
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		reg.setResource(*rItr);
		rdata = reg.read(IRX_PHY0);
		if ((rdata ^ (IRX_PHY0_CDR_LCK | IRX_PHY0_CHNA | IRX_PHY0_BYTE)) & 
			(IRX_PHY0_CDR_LCK | // CDR is locked.
			 IRX_PHY0_CHNRA   | // Chan alignment maintained.
			 IRX_PHY0_CHNA    | // Chan aligned.
			 IRX_PHY0_BYTE_RA | // Byte alignment maintained.
			 IRX_PHY0_BYTE    | // Byte aligned.
			 IRX_PHY0_SYM_ERR | // no errors.
			 IRX_PHY0_DISP_ERR |
			 IRX_PHY0_LNKERR  |
			 IRX_PHY0_LOS)) {
			err = true;
			detail<<", GTP["<<rItr.getInstrRelativeId()<<"] IRX_PHY0=0x"
				  <<std::hex<<rdata<<std::dec<<"(";
			if (  rdata & IRX_PHY0_LOS)      detail<<" LOSync";
			if (!(rdata & IRX_PHY0_CDR_LCK)) detail<<" CdrLck";
			if (  rdata & IRX_PHY0_CHNRA)    detail<<" ChnRa";
			if (!(rdata & IRX_PHY0_CHNA))    detail<<" ChnA";
			if (  rdata & IRX_PHY0_BYTE_RA)  detail<<" BytRa";
			if (!(rdata & IRX_PHY0_BYTE))    detail<<" BytA";
			if (  rdata & IRX_PHY0_SYM_ERR)  detail<<" SymEr";
			if (  rdata & IRX_PHY0_DISP_ERR) detail<<" DspEe";
			if (  rdata & IRX_PHY0_LNKERR)   detail<<" LnkERR";
			detail<<" )";
		}
	}
	rdata = reg.read(IMA_CSR0);
	bool csrErr((rdata ^ (IMA_CSR0_PLL_LCK | IMA_CSR0_TXSYNC | IMA_CSR0_PHYUP | IMA_CSR0_ENSTAT))
				& (IMA_CSR0_PLL_LCK | 
				   IMA_CSR0_TXSYNC  | 
				   IMA_CSR0_PHYUP   |
				   IMA_CSR0_ENSTAT));
	if (err || csrErr) {
		std::cout<<"**"<<_imaName<<"-ImaLink alignment error";
		if (csrErr) {
			std::cout<<", IMA_CSR0=0x"<<std::hex<<rdata<<std::dec<<" (";
			if (!(rdata & IMA_CSR0_PLL_LCK)) std::cout<<" PLL_LCK";
			if (!(rdata & IMA_CSR0_TXSYNC))  std::cout<<" TXSYNC";
			if (!(rdata & IMA_CSR0_PHYUP))   std::cout<<" PHYUP";
			if (!(rdata & IMA_CSR0_ENSTAT))  std::cout<<" ENSTAT";
			std::cout<<" )";
		}
		if (err) std::cout<<detail.str();
		std::cout<<std::endl;
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------
bool ThctlImaFabric::_syncImas(Core::HWContext &hwc)
{
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus
	if (!_pciFabric->linkedIma()) {
	    if (isMaster()) { // If standalone IMA, disable the IMA link.
            Core::Register &reg(hwc.getRegister());
            Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
            reg.setResource(phyRsrc);
            reg.write(ITX_PHY0, (ITX_PHY0_INH_WE | ITX_PHY0_INH)); // Turn off driver.
            reg.write(IMA_CSR0, IMA_CSR0_ENSTAT_WE); // Disable status reporting to EVS_Stat.
        }
    }
    else if (!hwc.isSimMode() && _evsMod.isAlive(hwc)) {
		ThctlImaFabric &slave(static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric()));
		if (slave._evsMod.isAlive(hwc)) {

			bool alignErr(false);
			alignErr |=       _imaPllInit (hwc, 0); // Init link 
			alignErr |= slave._imaPllInit (hwc, 0); 
			alignErr |=       _imaPllInit (hwc, 1); // Wait pll lock.
			alignErr |= slave._imaPllInit (hwc, 1); 

			alignErr |=       _imaCdrLock (hwc, 0); // Cdr init
			alignErr |= slave._imaCdrLock (hwc, 0); 
			alignErr |=       _imaCdrLock (hwc, 1); // Clear Cdr indication.
			alignErr |= slave._imaCdrLock (hwc, 1); 
			alignErr |=       _imaCdrLock (hwc, 2); // Wait for lock.
			alignErr |= slave._imaCdrLock (hwc, 2);

			alignErr |=       _imaCommaAlg(hwc, 0); // Setup TX
			alignErr |= slave._imaCommaAlg(hwc, 0); 
			alignErr |=       _imaCommaAlg(hwc, 1); // Setup RX
			alignErr |= slave._imaCommaAlg(hwc, 1); 
			alignErr |=       _imaCommaAlg(hwc, 2); // Wait/check/clear Rx
			alignErr |= slave._imaCommaAlg(hwc, 2);
			alignErr |=       _imaCommaAlg(hwc, 3); // Clear Tx
			alignErr |= slave._imaCommaAlg(hwc, 4); 

			alignErr |=       _imaChanBond(hwc, 0); // Setup TX
			alignErr |= slave._imaChanBond(hwc, 0); 
			alignErr |=       _imaChanBond(hwc, 1); // Setup RX
			alignErr |= slave._imaChanBond(hwc, 1);
			alignErr |=       _imaChanBond(hwc, 2); // Wait/check/clear Rx
			alignErr |= slave._imaChanBond(hwc, 2);
			alignErr |=       _imaChanBond(hwc, 3); // Clear Tx
			alignErr |= slave._imaChanBond(hwc, 3);

			alignErr |=       _imaWordAlgn(hwc, 0); // Setup TX
			alignErr |= slave._imaWordAlgn(hwc, 0);
			alignErr |=       _imaWordAlgn(hwc, 1); // check
			alignErr |= slave._imaWordAlgn(hwc, 1);
			alignErr |=       _imaWordAlgn(hwc, 2); // Clear Tx
			alignErr |= slave._imaWordAlgn(hwc, 2);

			alignErr |=       _imaLinkVerify(hwc, 0); // Enable all flags.
			alignErr |= slave._imaLinkVerify(hwc, 0);
			alignErr |=       _imaLinkVerify(hwc, 1); // Verify condition.
			alignErr |= slave._imaLinkVerify(hwc, 1);
			std::cout<<" THCTL Ima Alignment complete";
			if (alignErr) std::cout<<" with Errors ****";
			std::cout<<std::endl;
			_evsMod.updateAttribute("ImaAlignment",(alignErr?"Error":"OK"));
		}
	}
	return false;
}
		
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
namespace {
	bool ddsWait(Core::HWContext &hwc) {
		Core::Register &reg(hwc.getRegister());
		using namespace THCTL::SEG2::THC; // Set to THC FPGA reg-space.
		hwc.usDelay() |= reg.getTag(250).get(); // Use a 250us time-out delay
		unsigned int rdata(0);
		if (!waitFor(hwc, rdata, DDSCSR, (DDSCSR_BSYI | 
										  DDSCSR_BSYM |
										  DDSCSR_BSYR), true)) {
			std::cout<<"**THCTL-DDS Busy error: DDSCSR=0x"<<std::hex<<rdata<<std::dec<<" (";
			if (  rdata & DDSCSR_BSYI) std::cout<<" BSYI";
			if (  rdata & DDSCSR_BSYM) std::cout<<" BSYM";
			if (  rdata & DDSCSR_BSYR) std::cout<<" BSYR";
			std::cout<<" )"<<std::endl;
			return false;
		}
		hwc.usDelay() = 0; // Clear remaining timeout.
		return true;
	}
	int _ddsResetDly = 20000; 


	double readClkRef(Core::HWContext &hwc, const std::string &iname) {
		Core::Register &reg(hwc.getRegister());
		using namespace THCTL::SEG2::THC; // Set to the THC register space.

		reg.write(DDSINST, (DDSINST_SEL_WE | DDSINST_SEL)); // Select Main DDS.
		reg.write(DDSINST, (DDSINST_INST_WE | DDSINST_RW |  // Trigger a read.
							(0x14 << DDSINST_INST_OFFSET)));
		hwc.usDelay() |= reg.getTag(250).get(); // Use a 250us time-out delay
		unsigned int rdata(0);
		if (!waitFor(hwc, rdata, DDSCSR, (DDSCSR_BSYI | 
										  DDSCSR_BSYM |
										  DDSCSR_BSYR), true)) {
			std::cout<<"**"<<iname<<"-readClkRef timeout: DDSCSR=0x"<<std::hex<<rdata<<std::dec<<" (";
			if (rdata & DDSCSR_BSYI) std::cout<<" BSYI";
			if (rdata & DDSCSR_BSYM) std::cout<<" BSYM";
			if (rdata & DDSCSR_BSYR) std::cout<<" BSYR";
			std::cout<<" )"<<std::endl;
		}
		hwc.usDelay() = 0; // Clear remaining timeout.
		union {
			Cosmos::ulong64 whole;
			unsigned int     i[2];
		} splitter;
		splitter.i[0] = reg.read(DDSDAT0); // Read the dds value.
		splitter.i[1] = reg.read(DDSDAT1); // Read the dds value.
		if (hwc.isSimMode())
			return DefaultClkRefFreq;
		else
			return (double) (splitter.whole / (1<<19));
	}
}

//--------------------------------------------------------------------------
void ThctlImaFabric::resetDDS(Core::HWContext &hwc) {
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_thcBus);
	using namespace THCTL::SEG2::THC; // Set to the THC register space.

	// reset DDS and restore Clk_1074 and ClkRef50.
	reg.write(DDSCSR, DDSCSR_RST);
	ddsWait(hwc);				// Wait for Shifter Busy.
	hwc.usDelay().wait(reg.getTag(_ddsResetDly).get());

	//-----------------------------------
	// Setup Reference Clk_1074 DDS.
	reg.write(DDSINST,  DDSINST_SEL_WE); // Select Reference DDS.

	reg.write(DDSDAT0, 0x4010);	// Setup Func control0.
	reg.write(DDSDAT1,      0);
	reg.write(DDSINST, (DDSINST_INST_WE | (0 << DDSINST_INST_OFFSET)));
	ddsWait(hwc);				// Wait for Shifter Busy.

	reg.write(DDSDAT0, 0x790017); // Setup Func control1.
	reg.write(DDSDAT1,        0);
	reg.write(DDSINST, (DDSINST_INST_WE | (1 << DDSINST_INST_OFFSET)));
	ddsWait(hwc);				// Wait for Shifter Busy.
	
	reg.write(DDSDAT0, 0x68000000); // set the freq to 2^30 hertz
	reg.write(DDSDAT1, 0x989);    	// 0x98968000000 == 10743741824
	reg.write(DDSINST, (DDSINST_INST_WE | (6 << DDSINST_INST_OFFSET)));
	ddsWait(hwc);				// Wait for Shifter Busy.

	//-----------------------------------
	// Setup Clk_Ref50 DDS.
	reg.write(DDSINST, (DDSINST_SEL_WE | DDSINST_SEL)); // Select Main DDS.

	reg.write(DDSDAT0, 0x9020099);	// Setup serial config port.
	reg.write(DDSDAT1,      0);
	reg.write(DDSINST, (DDSINST_INST_WE | (0x10 << DDSINST_INST_OFFSET)));
	ddsWait(hwc);				// Wait for Shifter Busy.

	reg.write(DDSDAT0,     0x90); // Power down un-used sections.
	reg.write(DDSDAT1,        0);
	reg.write(DDSINST, (DDSINST_INST_WE | (0x11 << DDSINST_INST_OFFSET)));
	ddsWait(hwc);				// Wait for Shifter Busy.

	if (!hwc.isSimMode()) {
		double freq(readClkRef(hwc, _imaName)); // Always start from existing hw value.
		if ((freq > (MaxFrequency + MaxFreqStep*2)) ||
			(freq < (MinFrequency - MaxFreqStep*2)))
			std::cout<<"**** Warning, Found THCTL clkRef50Mhz out of expected range, value= "
					 <<Cosmos::FrequencyValue(freq)<<std::endl;
		else 
			_systemClkRefFreq = freq; // Step in increments to selected value.
	}
	_systemClkRefFreq = _progClkRef(hwc, DefaultClkRefFreq);
}

void ThctlImaFabric::initClkRef(Core::HWContext &hwc) {
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_thcBus);

	double freq(readClkRef(hwc, _imaName));
	if ((freq > (MaxFrequency + FreqRounder)) || 
		(freq < (MinFrequency - FreqRounder))) {
		freq = DefaultClkRefFreq;
		_systemClkRefFreq = _progClkRef(hwc, freq);
	}
	else _systemClkRefFreq = freq;
}

double ThctlImaFabric::_progClkRef(Core::HWContext &hwc, double reqFreq, bool *eflg)
{
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG2::THC; // Set to THC FPGA reg-space.
	reg.setRegisterBus(_thcBus);
	union {
		Cosmos::ulong64 whole;
		unsigned int     i[2];
	} splitter;
	splitter.whole = (Cosmos::ulong64) (reqFreq * (1<<19));
	reg.write(DDSINST, (DDSINST_SEL_WE | DDSINST_SEL)); // Select Main DDS.
	reg.write(DDSDAT0, splitter.i[0]); // Write the value to the DDS.
	reg.write(DDSDAT1, splitter.i[1]);
	reg.write(DDSINST, (DDSINST_INST_WE | (0x14 << DDSINST_INST_OFFSET)));
	hwc.usDelay() |= reg.getTag(250).get(); // Use a 250us time-out delay
	double actFreq(((double)splitter.whole) / (1<<19)); // Compute actual value
	unsigned int rdata(0);
	bool err(false);
	if (!waitFor(hwc, rdata, DDSCSR, (DDSCSR_BSYI | 
									  DDSCSR_BSYM |
									  DDSCSR_BSYR), true)) {
		std::cout<<"**"<<_imaName<<"-SetMasterClk timeout: DDSCSR=0x"<<std::hex<<rdata<<std::dec<<" (";
		if (rdata & DDSCSR_BSYI) std::cout<<" BSYI";
		if (rdata & DDSCSR_BSYM) std::cout<<" BSYM";
		if (rdata & DDSCSR_BSYR) std::cout<<" BSYR";
		std::cout<<" )"<<std::endl;

		err = true;

	}
	hwc.usDelay() = 0; // Clear remaining timeout delay.
	Cosmos::MicroSecDelay::wait(reg.getTag(ClkRefWaitDly).get()); // Wait for the proper wait dly.

	_timeCorrolator.setClkRefFreq(actFreq);
	if (eflg) *eflg = err;
	return actFreq;
}

double ThctlImaFabric::_calcSimRef(double reqFreq)
{
	Cosmos::ulong64 whole((Cosmos::ulong64) (reqFreq * (1<<19)));
	double actFreq((double)(whole / (1<<19))); // Compute actual value
	return actFreq;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
bool ThctlImaFabric::_imaLinkSync(Core::HWContext &hwc, int step)
{
	Core::Register &reg(hwc.getRegister());
	Core::Resource phyRsrc(*_imaPhy); // Select both Phy channels.
	Core::HWContext::ResourcePusher pusher(hwc, phyRsrc);
	using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.

	int mdly(15);
	int rdly(10);
	int msyncCode(0xc02);

	hwc.usDelay().wait(); // Assure all writes are done, both ima's.
	reg.setResource(phyRsrc);	// Select both GTP lanes on our IMA.
	if (step==0) {
		reg.write(IMA_CSR1, (IMA_CSR1_FFRST_WE | IMA_CSR1_FFRST |
                             IMA_CSR1_FFR_RDLY_WE | (rdly<<IMA_CSR1_FFR_RDLY_OFFSET)  |
                             IMA_CSR1_FFR_MDLY_WE | (mdly<<IMA_CSR1_FFR_MDLY_OFFSET) |
							 IMA_CSR1_RXD_ERR  | IMA_CSR1_TX_OVF_ERR | IMA_CSR1_RX_OVF_ERR | 
							 IMA_CSR1_RX_UDF_ERR | IMA_CSR1_RX_PTY_ERR));
		reg.write(IRX_PHY0, (IRX_PHY0_LOS | IRX_PHY0_CHNRA | IRX_PHY0_BYTE_RA | 
							 IRX_PHY0_SYM_ERR | IRX_PHY0_DISP_ERR | IRX_PHY0_LNKERR));
		reg.write(IMA_CSR0, (IMA_CSR0_PHYUP_WE | IMA_CSR0_PHYUP | 
							 IMA_CSR0_LNKERR));

		reg.write(MSYNC_OP,  (MSYNC_OP_DAT_WE | (msyncCode << MSYNC_OP_DAT_OFFSET)));
		reg.write(MSYNC_CSR, (MSYNC_CSR_SLERR | MSYNC_CSR_OPSEL_WE | MSYNC_CSR_OPSEL));
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		return false;
	}
	if (step>=2) {			// Step2 = Check link health.
		bool err(false);
		unsigned int rdata(0);
		std::stringstream detail;
		rdata = reg.read(IRX_PHY0);
		if ((rdata ^ (IRX_PHY0_CDR_LCK | IRX_PHY0_CHNA | IRX_PHY0_BYTE)) & 
			(IRX_PHY0_CDR_LCK | // CDR is locked.
			 IRX_PHY0_CHNRA   | // Chan alignment maintained.
			 IRX_PHY0_BYTE_RA | // Byte alignment maintained.
			 IRX_PHY0_SYM_ERR | // no errors.
			 IRX_PHY0_DISP_ERR |
			 IRX_PHY0_LNKERR  |
			 IRX_PHY0_LOS)) {
			err = true;
			detail<<", IRX_PHY0=0x"<<std::hex<<rdata<<std::dec<<" (";
			if (  rdata & IRX_PHY0_LOS)      detail<<" LOSync";
			if (!(rdata & IRX_PHY0_CDR_LCK)) detail<<" CdrLck";
			if (  rdata & IRX_PHY0_CHNRA)    detail<<" ChnRa";
			if (  rdata & IRX_PHY0_BYTE_RA)  detail<<" BytRa";
			if (  rdata & IRX_PHY0_SYM_ERR)  detail<<" SymEr";
			if (  rdata & IRX_PHY0_DISP_ERR) detail<<" DspEe";
			if (  rdata & IRX_PHY0_LNKERR)   detail<<" LnkERR";
			detail<<" )";
		}
		rdata = reg.read(IMA_CSR1);
		if (rdata & (IMA_CSR1_RXD_ERR    | // RX Data Error
					 IMA_CSR1_TX_OVF_ERR | // TX fifo overflow
					 IMA_CSR1_RX_OVF_ERR | // RX fifo overflow
					 IMA_CSR1_RX_UDF_ERR | // RX fifo error
					 IMA_CSR1_RX_PTY_ERR)) { // RX parity error
			err = true;
			detail<<", IMA_CSR1=0x"<<std::hex<<rdata<<std::dec<<" (";
			if (rdata & IMA_CSR1_RXD_ERR)  detail<<" RxdEr";
			if (rdata & IMA_CSR1_TX_OVF_ERR) detail<<" TxOvf";
			if (rdata & IMA_CSR1_RX_OVF_ERR) detail<<" RxOvf";
			if (rdata & IMA_CSR1_RX_UDF_ERR) detail<<" RxUdf";
			if (rdata & IMA_CSR1_RX_PTY_ERR) detail<<" Parity";
			detail<<" )";
		}
		rdata = reg.read(IMA_CSR0);
		bool csrErr((rdata ^ (IMA_CSR0_PLL_LCK | IMA_CSR0_TXSYNC | IMA_CSR0_PHYUP | IMA_CSR0_ENSTAT))
					& (IMA_CSR0_PLL_LCK | 
					   IMA_CSR0_TXSYNC  | 
					   IMA_CSR0_PHYUP   |
					   IMA_CSR0_ENSTAT  | 
					   IMA_CSR0_LNKERR));
		if (err || csrErr) {
			if (csrErr) {
				detail<<", IMA_CSR0=0x"<<std::hex<<rdata<<std::dec<<" (";
				if (!(rdata & IMA_CSR0_PLL_LCK)) detail<<" PLL_LCK";
				if (!(rdata & IMA_CSR0_TXSYNC))  detail<<" TXSYNC";
				if (!(rdata & IMA_CSR0_PHYUP))   detail<<" PHYUP";
				if (!(rdata & IMA_CSR0_ENSTAT))  detail<<" ENSTAT";
				if (  rdata & IMA_CSR0_LNKERR)   detail<<" LNKERR";
				detail<<" )";
			}
			std::cout<<"**"<<_imaName<<"-ImaLink LinkSync error"
					 <<detail.str()
					 <<std::endl;
			return true;
		}
		return false;
	}

	// Step1 = check results.
	bool err(false);
	unsigned int csdata(reg.read(MSYNC_CSR)); // Read SLErr stat.
	unsigned int opdata(reg.read(MSYNC_OP));  // Read captured MSYNC.
	if ((csdata & MSYNC_CSR_SLERR) ||
		(((opdata & MSYNC_OP_LAST)>>MSYNC_OP_LAST_OFFSET) != msyncCode)) {
		err = true;
		std::cout<<"**"<<_imaName<<"-ImaLink LinkSync error";
		if (csdata & MSYNC_CSR_SLERR)
			std::cout <<", MSYNC_CSR=0x"<<std::hex<<csdata<<std::dec<<" ( SLERR )";
		if (((opdata & MSYNC_OP_LAST)>>MSYNC_OP_LAST_OFFSET) != msyncCode) 
			std::cout <<", MSYNC_OP=0x"<<std::hex<<opdata<<std::dec<<" ( MisMatch )";
		std::cout<<std::endl;
	}

	reg.write(IMA_CSR1, (IMA_CSR1_FFRST_WE |
						 IMA_CSR1_RXD_ERR  | IMA_CSR1_TX_OVF_ERR | IMA_CSR1_RX_OVF_ERR | 
						 IMA_CSR1_RX_UDF_ERR | IMA_CSR1_RX_PTY_ERR));
	reg.write(IRX_PHY0, (IRX_PHY0_LOS | IRX_PHY0_CHNRA | IRX_PHY0_BYTE_RA | 
						 IRX_PHY0_SYM_ERR | IRX_PHY0_DISP_ERR | IRX_PHY0_LNKERR));
	reg.write(IMA_CSR0, IMA_CSR0_LNKERR);
	hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
	return err;
}

//-----------------------------------------------------------------------
bool ThctlImaFabric::_imaLinkUp(Core::HWContext &hwc)
{
	if (!_pciFabric->linkedIma()) return false;
	ThctlImaFabric &slave(static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric()));

        if (!slave._checkExt10Mhz(hwc) && !_checkExt10Mhz(hwc))
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "Phoenix::_imaLinkUp, slave external clock not present.", "Make sure there is a 10Mhz cable from the OUT of one IMA to the IN of the other.");
	bool linkErr(false);
	linkErr |=       _imaLinkSync(hwc, 0); // Setup MSYNC event condition, both IMA's.
	linkErr |= slave._imaLinkSync(hwc, 0); 

	{ // Generate MSYNC from master.
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_evsBus);
		using namespace THCTL::SEG1::EVS; // EVS on Seg1 bus.
		hwc.usDelay().wait();		// Wait for previous setups SPR 167161.

		hwc.usDelay().wait();		// Wait for previous setups 167161.
		reg.write(MSYNC_CSR, (MSYNC_CSR_GEN_WE | MSYNC_CSR_GEN));
	}

	linkErr |=       _imaLinkSync(hwc, 1); // Verify msync capture
	linkErr |= slave._imaLinkSync(hwc, 1); 
	linkErr |=       _imaLinkSync(hwc, 2); // Verify overall link status
	linkErr |= slave._imaLinkSync(hwc, 2); 

	return linkErr;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
bool ThctlImaFabric::_syncClocks(Core::HWContext &hwc)
{
	bool syncErr(false);

	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1; // Set to Segment1 access.
	reg.setRegisterBus(_evsBus);
	reg.write(EVS::IMA_CSR0, (EVS::IMA_CSR0_DLY_MATCH_WE | (14 << EVS::IMA_CSR0_DLY_MATCH_OFFSET))); // Initialize the match delay value to 14 (value from HW Engr. - Tim Alton)

	if (_pciFabric->linkedIma())
		syncErr |= _imaLinkUp(hwc); // First Trigger ima-link-up with the new freq.

	reg.setRegisterBus(_evsBus); // Restore the register bus as call to _imaLinkUp will have changed it

	//Enable all active slots for transimission.
	unsigned int smsk(_activeLinks->getMask().extract(getInstrInfo().getBaseRsrc()));	
	reg.write(EVS::SRX_SLOT, smsk);
	//----------------------------------------------------------
	// First Lock the EVS / CPI PLLs to the updated ClkRef freq
	//----------------------------------------------------------
	{ // Trigger EVS clock re-sync.
		reg.write(EVS::SRX_CSR, (EVS::SRX_CSR_DRST | // Force reset of Dll.
								 EVS::SRX_CSR_CHKR_WE)); // Disable checker.
		hwc.usDelay() |= reg.getTag(500).get();	// Re-lock spec is 500us
		unsigned int rdata(0);
		bool tout(false);
		int trys(2);
		while(trys > 0) {
			reg.write(EVS::SRX_CSR, (EVS::SRX_CSR_DULCK | EVS::SRX_CSR_RULCK));
			reg.read(EVS::SRX_CSR); // Dummy read.
			rdata = reg.read(EVS::SRX_CSR);
			unsigned int mdat(rdata ^ (EVS::SRX_CSR_DLCK | EVS::SRX_CSR_RLCK));
			mdat &= (EVS::SRX_CSR_DLCK | EVS::SRX_CSR_DULCK |  
					 EVS::SRX_CSR_RLCK | EVS::SRX_CSR_RULCK);
			if (mdat == 0) break; // Wait condition meet.
			if (!tout) {
				tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
				if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
			}
			else --trys;
		}
		if (trys <= 0) {
			syncErr = true;
			std::cout<<"**"<<_imaName<<"-EventBus SyncClocks Evs DLL error: "
					 <<std::hex<<rdata<<std::dec<<std::endl;
		}
		hwc.usDelay() = 0; // Clear remaining timeout delay.
	}


	//------------------------------------------------------------------
	// Disable normal / diag event usage on link before starting resync.
	//---------------------------------------------
	{
		std::stringstream dmyDetail; // Used to simply provide a 2nd start state.
		for(int i(0); i < _slotLinks.size(); ++i) 
			if (_slotLinks[i])
				_slotLinks[i]->syncClocks(hwc,true,&dmyDetail);
		hwc.usDelay().wait();		// Wait for all slots to disable.
	}
	//----------------------------------------------------------
	// Do Slot Pll lockup and eye-center with fixed data pattern.
	//----------------------------------------------------------
	Core::Resource linkRsrc(*_activeLinks); // Select all active links on our IMA.
	reg.setResource(linkRsrc); // Start the EVS transmitter to a fixed "d" pattern.
	reg.write(EVS::STX_CSR, ((EVS::STX_CSR_FDAT_WE | (0x0d << EVS::STX_CSR_FDAT_OFFSET)) |
							 (EVS::STX_CSR_SRC_WE  | (3    << EVS::STX_CSR_SRC_OFFSET))));
	reg.read(EVS::STX_CSR);		// Dummy read before starting slot receivers.
    { //-----------------------------------------------------------
		Cosmos::BitMask waitList; // Trigger pllSync on all slots.
		for(int i(0); i < _slotLinks.size(); ++i) 
			if (_slotLinks[i])
				if (_slotLinks[i]->syncClocks(hwc,true,0))
					waitList += _slotLinks[i]->imaSlot();	// Wait needed, add to waitList.

		int trys(2); // Wait for relock, dly in hwc based on slowest slots needs.
		bool tout(false);
		while (trys > 0) {
			for(int i(0); i < _slotLinks.size(); ++i) 
				if (waitList[i])
					if (!_slotLinks[i]->syncClocks(hwc,false,0))
						waitList -= _slotLinks[i]->imaSlot();	// Done, Take rsrc out of waitList.

			if (waitList.empty()) break;
			if (!tout) {
				tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
				if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
			}
			else --trys;
		}
		hwc.usDelay() = 0; // Clear remaining timeout delay.
		Cosmos::BitMask errList;
		std::stringstream errDetail;
		for(int i(0); i < _slotLinks.size(); ++i) 
			if (_slotLinks[i])
				if (_slotLinks[i]->syncClocks(hwc,false,&errDetail))
					errList += _slotLinks[i]->imaSlot();

		if (!errList.empty()) {	// Something was not done, create error message.
			syncErr = true;
			std::cout<<"**"<<_imaName<<"-EventFabric SyncClocks error, slots: "<<errList
					 <<errDetail.str()<<std::endl;
		}
	}
	//----------------------------------------------------------
	// Do data eye centering with locked PLL's
	//----------------------------------------------------------
    { // Do the EVS->CPIN direction first.
		Cosmos::BitMask waitList; // Trigger eyeCenter on all slots.
		for(int i(0); i < _slotLinks.size(); ++i) 
			if (_slotLinks[i])
				if (_slotLinks[i]->eyeCenterRx(hwc,true,0))
					waitList += _slotLinks[i]->imaSlot();	// Wait needed, add to waitList.
		
		int trys(2); // Wait for relock, dly in hwc based on slowest slots needs.
		bool tout(false);
		while (trys > 0) {
			for(int i(0); i < _slotLinks.size(); ++i) 
				if (waitList[i])
					if (!_slotLinks[i]->eyeCenterRx(hwc,false,0))
						waitList -= _slotLinks[i]->imaSlot();	// Done, Take rsrc out of waitList.

			if (waitList.empty()) break;
			if (!tout) {
				tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
				if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
			}
			else --trys;
		}
		hwc.usDelay() = 0; // Clear remaining timeout delay.
		Cosmos::BitMask errList;
		std::stringstream errDetail;
		for(int i(0); i < _slotLinks.size(); ++i) 
			if (_slotLinks[i])
				if (_slotLinks[i]->eyeCenterRx(hwc,false,&errDetail))
					errList += _slotLinks[i]->imaSlot();
		
		if (!errList.empty()) {	// Something was not done, create error message.
			syncErr = true;
			std::cout<<"**"<<_imaName<<"-EvsToSlot alignment error, slots: "<<errList
					 <<errDetail.str()<<std::endl;
		}
	}
	//----------------------------------------------------------
	//----------------------------------------------------------
	// Do the CPIN->EVS direction.
	//  Start Slot Tx transmitter to alignment pattern.
	for(int i(0); i < _slotLinks.size(); ++i) 
		if (_slotLinks[i])
			_slotLinks[i]->eyeCenterTx(hwc,true,0);
	hwc.usDelay().wait();		// Wait for slot setup.

	reg.setResource(linkRsrc); // Start the EVS reciever alignment.
	reg.write(EVS::SRX_CSR, (EVS::SRX_CSR_ABUSY  | // Retrigger alignment.
							 EVS::SRX_CSR_LNKERR | // Clear link  errors.
							 EVS::SRX_CSR_CHKERR | // Clear check errors.
							 EVS::SRX_CSR_AERR));  // Clear align errors.
	hwc.usDelay() |= reg.getTag(800).get();	// Re-lock spec is 500us, use 800 for margin.
	unsigned int rdata(0);
	waitFor(hwc, rdata, EVS::SRX_CSR, EVS::SRX_CSR_ABUSY, true);
	hwc.usDelay() = 0; // Clear remaining timeout delay.
	unsigned int errMask(reg.read(EVS::SRX_SLOT)); // Verify all enabled slots properly aligned.
	errMask &= ~reg.read(EVS::SRX_PHYUP);
	if (((rdata ^ (EVS::SRX_CSR_ADONE | 
				   EVS::SRX_CSR_RLCK  |
				   EVS::SRX_CSR_DLCK  |
				   EVS::SRX_CSR_DLRDY)) & (EVS::SRX_CSR_LNKERR |
										   EVS::SRX_CSR_AERR   |
										   EVS::SRX_CSR_ADONE  |
										   EVS::SRX_CSR_ABUSY  |
										   EVS::SRX_CSR_APEND  |
										   EVS::SRX_CSR_CHKERR |
										   EVS::SRX_CSR_DLRDY  |
										   EVS::SRX_CSR_RLCK   |
										   EVS::SRX_CSR_RULCK  |
										   EVS::SRX_CSR_DLCK   |
										   EVS::SRX_CSR_DULCK)) || (errMask != 0)) {
		syncErr = true;
		Cosmos::BitMask errList;
		errList = errMask;
		if (errList[20]) {
			errList -= 20;
			if (_slotLinks[20])
				errList += _slotLinks[20]->imaSlot();
		}
		std::cout<<"**"<<_imaName<<"-SlotToEvs alignment error";
		if (!errList.empty()) std::cout<<", slots:"<<errList;
		std::cout<<", SRX_CSR=0x"<<std::hex<<rdata;
		if (rdata & (EVS::SRX_CSR_CHKERR | EVS::SRX_CSR_AERR))
			std::cout<<"/"<<reg.read(EVS::SRX_ERR);
		std::cout<<std::dec<<" (";
		if (!errList.empty()) std::cout<<" PHYUP";
		if (  rdata & EVS::SRX_CSR_LNKERR) std::cout<<" LNKERR";
		if (  rdata & EVS::SRX_CSR_AERR)   std::cout<<" AERR";
		if (!(rdata & EVS::SRX_CSR_ADONE)) std::cout<<" ADONE";
		if (  rdata & EVS::SRX_CSR_ABUSY)  std::cout<<" ABUSY";
		if (  rdata & EVS::SRX_CSR_APEND)  std::cout<<" APEND";
		if (  rdata & EVS::SRX_CSR_CHKERR) std::cout<<" CHKERR";
		if (!(rdata & EVS::SRX_CSR_DLRDY)) std::cout<<" DLRDY";
		if (!(rdata & EVS::SRX_CSR_RLCK))  std::cout<<" RLCK";
		if (  rdata & EVS::SRX_CSR_RULCK)  std::cout<<" RULCK";
		if (!(rdata & EVS::SRX_CSR_DLCK))  std::cout<<" DLCK";
		if (  rdata & EVS::SRX_CSR_DULCK)  std::cout<<" DULCK";
		std::cout<<" )"<<std::endl;
	}

	// All done, clear the EVS and Slot TxRx back to normal data operation.
	reg.setResource(linkRsrc); // Clear the EVS transmitter to normal mode.
	reg.write(EVS::STX_CSR, (EVS::STX_CSR_FDAT_WE |
							 EVS::STX_CSR_SRC_WE  | (0 << EVS::STX_CSR_SRC_OFFSET)));
	hwc.usDelay() |= reg.getTag(0).get();

	std::stringstream errDetail;
	for(int i(0); i < _slotLinks.size(); ++i) 
		if (_slotLinks[i])
			_slotLinks[i]->eyeCenterTx(hwc,false,&errDetail);

	if (_pciFabric->linkedIma()) {
		// If linked have our partner sync clocks also.
		ThctlImaFabric &slave(static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric()));
		syncErr |= slave._syncClocks(hwc);
	}
	return syncErr;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
bool ThctlImaFabric::_cycleAlign(Core::HWContext &hwc)
{
	bool alignErr(false);
	Core::Resource linkRsrc(*_activeLinks);
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1; // EVS is on Seg1 bus.

	reg.setResource(linkRsrc); // Load _linkCalMicroCode into EVS transmit buffer.
	int mcSize(sizeof(_linkCalMicroCode)/sizeof(unsigned int));
	reg.write(EVS::SRX_MCOD_P, 0);
	for(int i(0); i < mcSize; ++i) 
		reg.write(EVS::SRX_MCOD, _linkCalMicroCode[i]);
	reg.write(EVS::SRX_LCSR, (EVS::SRX_LCSR_MAX_WE | (mcSize << EVS::SRX_LCSR_MAX_OFFSET)));
	// Enable the microCode table playback.
	reg.write(EVS::STX_CSR, (EVS::STX_CSR_SRC_WE | (1 << EVS::STX_CSR_SRC_OFFSET)));

	reg.write(EVS::SRX_CSR,  EVS::SRX_CSR_PHASE_WE); // Clear the phase offset for auto alignment.
	reg.write(EVS::SRX_LRTC, EVS::SRX_LRTC_DAT); // Clear the RTC capture value for all enabled slots.
	hwc.usDelay() |= reg.getTag(0).get();	// Tag our setup done.

	for(int i(0); i < _slotLinks.size(); ++i) 
		if (_slotLinks[i])
			_slotLinks[i]->dataAlignRx(hwc,true,0); // get ready for alignment
	hwc.usDelay().wait();		// Wait for all setup to be ready.

	//---------------------------------------------------
	// Trigger alignment using microCode load.
	reg.setResource(linkRsrc);
	reg.write(EVS::SRX_LCSR, (EVS::SRX_LCSR_PHASE | // Enable auto alignment.
							  EVS::SRX_LCSR_PEND)); // and Trigger send (replay) of microcode data.
	hwc.usDelay() |= reg.getTag(10).get();	// Replay takes 10ns per line.
	unsigned int rdata(0);
	waitFor(hwc, rdata, EVS::SRX_CSR, EVS::SRX_CSR_ABUSY, true);
	hwc.usDelay() = 0; // Clear remaining timeout delay.
	if ((rdata ^ (EVS::SRX_CSR_ADONE | 
				  EVS::SRX_CSR_RLCK  |
				  EVS::SRX_CSR_DLCK  |
				  EVS::SRX_CSR_DLRDY)) & (EVS::SRX_CSR_LNKERR |
										  EVS::SRX_CSR_AERR   |
										  EVS::SRX_CSR_ADONE  |
										  EVS::SRX_CSR_ABUSY  |
										  EVS::SRX_CSR_APEND  |
										  EVS::SRX_CSR_CHKERR |
										  EVS::SRX_CSR_DLRDY  |
										  EVS::SRX_CSR_RLCK   |
										  EVS::SRX_CSR_RULCK  |
										  EVS::SRX_CSR_DLCK   |
										  EVS::SRX_CSR_DULCK)) {
		alignErr = true;
		std::cout<<"**"<<_imaName<<"-EventAlign Tx error, SRX_CSR=0x"<<std::hex<<rdata;
		if (rdata & (EVS::SRX_CSR_CHKERR | EVS::SRX_CSR_AERR))
			std::cout<<"/"<<reg.read(EVS::SRX_ERR);
		std::cout<<std::dec<<" (";
		if (  rdata & EVS::SRX_CSR_LNKERR) std::cout<<" LNKERR";
		if (  rdata & EVS::SRX_CSR_AERR)   std::cout<<" AERR";
		if (!(rdata & EVS::SRX_CSR_ADONE)) std::cout<<" ADONE";
		if (  rdata & EVS::SRX_CSR_ABUSY)  std::cout<<" ABUSY";
		if (  rdata & EVS::SRX_CSR_APEND)  std::cout<<" APEND";
		if (  rdata & EVS::SRX_CSR_CHKERR) std::cout<<" CHKERR";
		if (!(rdata & EVS::SRX_CSR_DLRDY)) std::cout<<" DLRDY";
		if (!(rdata & EVS::SRX_CSR_RLCK))  std::cout<<" RLCK";
		if (  rdata & EVS::SRX_CSR_RULCK)  std::cout<<" RULCK";
		if (!(rdata & EVS::SRX_CSR_DLCK))  std::cout<<" DLCK";
		if (  rdata & EVS::SRX_CSR_DULCK)  std::cout<<" DULCK";
		std::cout<<" )"<<std::endl;
	}
	//----------------------------------------------------------------
	// Verify Slot Rx alignment from the Evs. 
	//----------------------------------------------------------------
	hwc.usDelay() = 0; // Clear remaining timeout delay.
	Cosmos::BitMask errSlots;
	std::stringstream errDetail;
	for(int i(0); i < _slotLinks.size(); ++i) 
		if (_slotLinks[i])
			if (_slotLinks[i]->dataAlignRx(hwc,false,&errDetail))
				errSlots += _slotLinks[20]->imaSlot();

	if (!errSlots.empty()) {	// Something was not done, create error message.
		alignErr = true;
		std::cout<<"**"<<_imaName<<"-EventAlign slot error"<<errDetail.str()<<std::endl;
	}
	hwc.usDelay().wait();		// Wait for cleanup.

	//----------------------------------------------------------------
	// Verify EVS Rx alignment from the slot. 
	//----------------------------------------------------------------
	reg.setResource(linkRsrc); // Read the alignment controller status.
	rdata = reg.read(EVS::SRX_LCSR);
	if ((rdata ^ ((mcSize << EVS::SRX_LCSR_RP_OFFSET)  |
				  (mcSize << EVS::SRX_LCSR_MAX_OFFSET) |
				  EVS::SRX_LCSR_PHY_UP  |
				  EVS::SRX_LCSR_LNK_UP)) & (EVS::SRX_LCSR_LNK_UP |
											EVS::SRX_LCSR_PHY_UP |
											EVS::SRX_LCSR_PEND   |
											EVS::SRX_LCSR_PHASE  |
											EVS::SRX_LCSR_MAX    |
											EVS::SRX_LCSR_RP)) {
		alignErr = true;
		std::cout<<"**"<<_imaName<<"-EventAlign result error, status=0x"
				 <<std::hex<<rdata<<std::dec<<" (";
		if (!(rdata & EVS::SRX_LCSR_LNK_UP)) std::cout<<" LNKUP";
		if (!(rdata & EVS::SRX_LCSR_PHY_UP)) std::cout<<" PHYUP";
		if (  rdata & EVS::SRX_LCSR_PEND)    std::cout<<" PEND";
		if (  rdata & EVS::SRX_LCSR_PHASE)   std::cout<<" PHASE";
		int rpSize((rdata & EVS::SRX_LCSR_RP)  >> EVS::SRX_LCSR_RP_OFFSET);
		int mxSize((rdata & EVS::SRX_LCSR_MAX) >> EVS::SRX_LCSR_MAX_OFFSET);
		if (rpSize != mcSize) std::cout<<" RP:"<<rpSize<<"!="<<mcSize;
		if (mxSize != mcSize) std::cout<<" MAX:"<<mxSize<<"!="<<mcSize;
		std::cout<<" )"<<std::endl;
	}
	unsigned int expSlots(_activeLinks->getMask().extract(getInstrInfo().getBaseRsrc()));	
	expSlots &= 0x1fffff;		// Mask out cross link resource.
	unsigned int enSlots(reg.read(EVS::SRX_SLOT));
	unsigned int upSlots(reg.read(EVS::SRX_PHYUP));
	if ((enSlots != expSlots) || (upSlots != expSlots)) {
		alignErr = true;
		std::cout<<"**"<<_imaName<<"-EventAlign enable error, expect=0x"
				 <<std::hex<<expSlots
				 <<", enabled=0x"<<enSlots
				 <<", aligned=0x"<<upSlots
				 <<std::dec<<std::endl;
	}
	bool partial(false);
	int matchCnt(0);
	std::stringstream rsltDetail;
	for(Core::RsrcItemIter rItr(linkRsrc); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		reg.setResource(hwc.getResource());
		unsigned int rdata(reg.read(EVS::SRX_LRTC));
		unsigned int phase((rdata & EVS::SRX_LRTC_PHASE) >> EVS::SRX_LRTC_PHASE_OFFSET);
		rdata &=  EVS::SRX_LRTC_DAT;
		rdata >>= EVS::SRX_LRTC_DAT_OFFSET;		
		rsltDetail<<", Slot"<<_pciFabric->getSlotFabric(rItr.getInstrRelativeId()).getImaSlot()
				  <<"="<<std::hex<<rdata<<"/"<<phase<<std::dec;
		if (rdata == EVS_RTC_INIT_VAL)
			matchCnt++;
		else partial = true;
	}
	if (partial) {
		alignErr = true;
		std::cout<<"**"<<_imaName<<"-EventAlign phase error, expect=0x"
				 <<std::hex<<EVS_RTC_INIT_VAL<<std::dec
				 <<", rtc/phase"<<rsltDetail.str()<<std::endl;
	}
	//else std::cout<<"  "<<_imaName<<"-EventAlign captured rtc/phase:"<<rsltDetail.str()<<std::endl;

	//-----------------------------------------------------------------------
	// All done, set back to normal data operation with aligned phase value.
	reg.setResource(linkRsrc);
	reg.write(EVS::STX_CSR, EVS::STX_CSR_SRC_WE);

	//-----------------------------------------------------------------------
	// Do local alignment for each slot.
	//-----------------------------------------------------------------------
	for(int i(0); i < _slotLinks.size(); ++i) 
		if (_slotLinks[i])
			_slotLinks[i]->localAlign(hwc,true,0);
		
	errSlots = 0;
	std::stringstream lclDetail;
	for(int i(0); i < _slotLinks.size(); ++i) 
		if (_slotLinks[i])
			if (_slotLinks[i]->localAlign(hwc,false,&lclDetail))
				errSlots += _slotLinks[i]->imaSlot();
		
	if (!errSlots.empty()) {	// Something was not done, create error message.
		alignErr = true;
		std::cout<<"**"<<_imaName<<"-Event local alignment error"<<lclDetail.str()<<std::endl;
	}
	//else std::cout<<"  "<<_imaName<<"-EventAlign local alignment"<<lclDetail.str()<<std::endl;

	reg.setRegisterBus(_evsBus);
	reg.write(EVS::MSYNC_CSR, EVS::MSYNC_CSR_OPSEL_WE); // Set back to normal control.

	if (_pciFabric->linkedIma()) { // If linked have our partner align also.
		ThctlImaFabric &slave(static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric()));
		alignErr |= slave._cycleAlign(hwc);
	}

	return alignErr;
}

//--------------------------------------------------------------------------
bool ThctlImaFabric::_alignCheck(Core::HWContext &hwc, int mRtc, int flgs, std::ostream *ostr)
{
	Core::Resource linkRsrc(*_activeLinks);
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1; // EVS is on Seg1 bus.
	if (!ostr) { // Step0 = Use output pointer NULL as an indication to clear the capture value.
		reg.setResource(linkRsrc);
		reg.write(EVS::SRX_LRTC, EVS::SRX_LRTC_DAT); // Clear the RTC capture value for all enabled slots.
		hwc.usDelay() |= reg.getTag(0).get(); // Tag for write completion.
		if (_pciFabric->linkedIma()) { // If linked have our partner clear the capture also.
			ThctlImaFabric &slave(static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric()));
			return slave._alignCheck(hwc, mRtc, flgs, ostr);
		}
		return false;
	}

	reg.setResource(linkRsrc);
	int evRtc(reg.read(EVS::ERTC) & EVS::ERTC_DAT);

	int slotLRtc(-1), slotMisMatch(0), slotCount(0);
	std::stringstream slotDetail;
	for(Core::RsrcItemIter rItr(linkRsrc); !rItr.atEnd(); ++rItr) {
		int rid(rItr.getInstrRelativeId());
//std::cout << "ThctlImaFabric::_alignCheck() rid = " << rid << std::endl;							
		if (rid == 21) continue; // Skip crosslink resource.
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		reg.setResource(hwc.getResource());
		unsigned int rdata(reg.read(EVS::SRX_LRTC));
		rdata &= EVS::SRX_LRTC_DAT;
		if (slotLRtc < 0) slotLRtc = rdata;
		else if (rdata != slotLRtc) slotMisMatch++;
		slotDetail<<", Slot"<<_pciFabric->getSlotFabric(rid).getImaSlot()
				  <<"="<<std::hex<<rdata<<std::dec;
		slotCount++;
	}

	std::stringstream dsDetail;
	dsDetail<<" DsRTC";
	if ((flgs & Core::ConfigDisplay::ExtraRaw) != 0)
		for(int i(0); i < _slotLinks.size(); ++i) 
			if (_slotLinks[i]) {
				int rtc(_slotLinks[i]->captureTickRTC(hwc));
				if (flgs & Core::ConfigDisplay::Raw) 
					dsDetail<<", Slot["<<_slotLinks[i]->imaSlot()
							<<"]:"<<std::hex<<rtc<<std::dec;
				else {
					dsDetail<<"="<<std::hex<<rtc<<std::dec;
					break; // Only grab first value.
				}
			}

	bool chkErr(slotMisMatch != 0);
	if ((mRtc >= 0) && (mRtc != slotLRtc)) chkErr = true;
	if (chkErr) {
		// Something was not done, create error message.
		if (flgs != Core::ConfigDisplay::DispNone) {
			*ostr<<"**"<<_imaName<<"-EventAlign rtc check error."<<std::hex;
			if (mRtc >= 0) *ostr<<" MRtc="<<std::setw(2)<<mRtc<<",";
			*ostr<<" EvRtc="<<evRtc;
			if (!slotMisMatch) 
				*ostr<<", ** LRtc="<<std::setw(2)<<slotLRtc;
			if (((flgs & Core::ConfigDisplay::Extra) != 0) &&
				((flgs & Core::ConfigDisplay::Raw) == 0)) *ostr<<","<<dsDetail.str();
			if (slotMisMatch) 
				*ostr<<", ** LRtc"<<slotDetail.str();
			*ostr<<std::dec<<std::endl;
		}
		if ((flgs & Core::ConfigDisplay::Raw) != 0)
			*ostr<<"  "<<dsDetail.str()<<std::endl;
	}
	else if ((flgs & Core::ConfigDisplay::ExtraRaw) != 0) {
		*ostr<<"  "<<_imaName<<"-EventAlign rtc checked for "<<slotCount
			 <<" slots. MRtc="<<std::hex<<std::setw(2)<<slotLRtc
			 <<", EvRtc="<<evRtc<<std::dec;
		if ((flgs & Core::ConfigDisplay::Raw) == 0)
			*ostr<<","<<dsDetail.str()<<std::endl;
		else 
			*ostr<<std::endl<<"  "<<dsDetail.str()<<std::endl;
	}

	if (mRtc < 0) mRtc = slotLRtc;
	if (_pciFabric->linkedIma()) { // If linked have our partner also check for match.
		ThctlImaFabric &slave(static_cast<ThctlImaFabric&>(_pciFabric->linkedIma()->getEventFabric()));
		chkErr |= slave._alignCheck(hwc, mRtc, flgs, ostr);
	}
	return chkErr;
}

bool ThctlImaFabric::checkAlignment(Core::HWContext &hwc, Core::ConfigDisplay::Flags flgs)
{
	if (hwc.isSimMode()) return true; // Always ok in sim mode.
	if (!_evsMod.isAlive(hwc)) return false; // Can never be ok if EVS is not alive.

	Cosmos::Mutex::Lock lock(_masterEventHw); // Lock for check process.

	bool chkErr = _alignCheck(hwc, -1, flgs, 0); // Step0 = clear capture.

	Core::Register &reg(hwc.getRegister()); // Step1 = trigger capture.
	using namespace THCTL::SEG1; // EVS is on Seg1 bus.
	reg.setRegisterBus(_evsBus); // Trigger the rtc capture.
	reg.write(EVS::OPC_CSR, (EVS::OPC_CSR_OPC_WE | EVS::OPC_CSR_GMSYNC |
							 (EVSW_OPC_EOPC    << EVS::OPC_CSR_OPC_OFFSET) |
							 (EVSW_EOPC_TMSTMP << EVS::OPC_CSR_OPERAND_OFFSET)));
	reg.read(EVS::OPC_CSR);		// Dummy read.

	chkErr |= _alignCheck(hwc, -1, flgs, &std::cout); // Step2= Verify capture.
	return !chkErr;
}

unsigned int ThctlImaFabric::resyncRTC(Core::HWContext &hwc, int rtcFlg)
{
	// Skip in Sim or not alive mode.
	if (hwc.isSimMode() || !_evsMod.isAlive(hwc)) return 0;

	Cosmos::Mutex::Lock lock(_masterEventHw); // Lock for resync process.

	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1; // EVS is on Seg1 bus.
	reg.setRegisterBus(_evsBus);
	rtcFlg &= RTCboth;
	if (rtcFlg != 0) {
		reg.write(EVS::OPC_CSR, (EVS::OPC_CSR_OPC_WE | EVS::OPC_CSR_GMSYNC |
								 (EVSW_OPC_MSYNCOP << EVS::OPC_CSR_OPC_OFFSET) |
								 (rtcFlg           << EVS::OPC_CSR_OPERAND_OFFSET)));
		reg.read(EVS::OPC_CSR);		// Dummy read.

		_timeCorrolator.update(hwc, _seg0Bus, _evsBus);
	}
	return reg.read(EVS::ERTC) & EVS::ERTC_DAT;
}

//--------------------------------------------------------------------------
void ThctlImaFabric::disableEventLink(Core::HWContext &hwc)
{
	for(int i(0); i < _slotLinks.size(); ++i) 
		if (_slotLinks[i]) // Have each active slot disable the link.
			_slotLinks[i]->disableLink(hwc);
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
ThctlImaFabric::TimeCorrolator::TimeCorrolator():
	_timeMutex((std::string(__FILE__)+"_TimeCorr").c_str()),
	_procTodRef(0), _evRtcLsb(10e-9),
	_evRtcMax(_evRtcLsb*((THCTL::SEG1::EVS::ERTC_DAT>>THCTL::SEG1::EVS::ERTC_DAT_OFFSET)+1)),
	_dsRtcMax(_dsRtcLsb*((THCTL::SEG0::CPIN::RTC_DAT>>THCTL::SEG0::CPIN::RTC_DAT_OFFSET)+1)),
	_evRtcBase(0), _dsRtcBase(0)
{
	struct timeval tv;
	gettimeofday(&tv,0);
	_procTodRef = tv.tv_sec;
}

ThctlImaFabric::TimeCorrolator::~TimeCorrolator()
{
}

ThctlImaFabric::TimeCorrolator &ThctlImaFabric::TimeCorrolator::Reference()
{
	return _timeCorrolator;
}

void ThctlImaFabric::TimeCorrolator::printTime(std::ostream&, double time)
{
	//XXXXXX
}

void ThctlImaFabric::TimeCorrolator::setClkRefFreq(double freq)
{
	Cosmos::Mutex::Lock lock(_timeMutex);
	_evRtcLsb = 1.0 / (freq * 2.0);  // EVS uses a 2x clock.
	_evRtcMax = _evRtcLsb*((THCTL::SEG1::EVS::ERTC_DAT >>THCTL::SEG1::EVS::ERTC_DAT_OFFSET)+1);
}

void ThctlImaFabric::TimeCorrolator::update(Core::HWContext &hwc, Core::RegisterBus &seg0, Core::RegisterBus &evs)
{
	Cosmos::Mutex::Lock lock(_timeMutex);
	Core::Register &reg(hwc.getRegister());
	// Establish reference time with the EvsRTC/DseqRTC and TimeOfDay system time.
	int trys = 0;
	struct timeval todTv;
	Cosmos::CpuTickTime::RawTickVal tick1, tick2, checkDelta;
	tick1 = Cosmos::CpuTickTime::readCpuClockCount();
	gettimeofday(&todTv,0);
	reg.setRegisterBus(evs);
	unsigned int evRtc(reg.read(THCTL::SEG1::EVS::ERTC));
	reg.setRegisterBus(seg0);
	unsigned int dsRtc(reg.read(THCTL::SEG0::CPIN::RTC));
	tick2 = Cosmos::CpuTickTime::readCpuClockCount();
	checkDelta = (Cosmos::CpuTickTime::RawTickVal) (Cosmos::CpuTickTime::getTickRate() * 200e-6);
	while (((tick2 - tick1) > checkDelta) && (++trys < 10)) {
		tick1   = tick2;
		gettimeofday(&todTv,0);
		reg.setRegisterBus(evs);
		evRtc = reg.read(THCTL::SEG1::EVS::ERTC);
		reg.setRegisterBus(seg0);
		dsRtc = reg.read(THCTL::SEG0::CPIN::RTC);
		tick2 = Cosmos::CpuTickTime::readCpuClockCount();
	}
	double currT((todTv.tv_sec - _procTodRef) + (todTv.tv_usec * 1e-6));
	_evRtcBase = currT - (evRtc * _evRtcLsb);
	_dsRtcBase = currT - (dsRtc * _dsRtcLsb);
	bool dbgPrint(false);
	if (dbgPrint) //(_controlData._debugLevel >= TesterBus::RescoutGncInfoLog) 
		std::cout << "TimeOfDay.sec(start)="<< _procTodRef
				  << ", CpuTickTime="<<tick2
				  << ", currSec="<< todTv.tv_sec
				  << ", curr="<<Cosmos::SecondsValue(currT)
				  << ", evRtcBase="<<Cosmos::SecondsValue(_evRtcBase)
				  << ", evRtc="<<Cosmos::SecondsValue(evRtc*_evRtcLsb)
				  << ", dsRtcBase="<<Cosmos::SecondsValue(_dsRtcBase)
				  << ", dsRtc="<<Cosmos::SecondsValue(dsRtc*_dsRtcLsb)
				  << ", Trys="<<trys
				  <<std::endl;
}

void ThctlImaFabric::TimeCorrolator::getEvRtcControl(double &rtcLsb, double &rtcMax) const
{
	rtcLsb = _evRtcLsb;
	rtcMax = _evRtcMax;
}


void ThctlImaFabric::TimeCorrolator::syncEvRtc(double &rtcBase, double &rtcCur)
{
	Cosmos::Mutex::Lock lock(_timeMutex);
	struct timeval tv;
	gettimeofday(&tv,0);
	double currT((tv.tv_sec - _procTodRef) + (tv.tv_usec * 1e-6));
	int offset((int)((currT - _evRtcBase) / _evRtcMax));
	if (offset > 0) 
		_evRtcBase += _evRtcMax * offset;
	rtcCur  = currT - _evRtcBase;
	rtcBase = _evRtcBase;
}


double ThctlImaFabric::TimeCorrolator::getSysTime()
{
	struct timeval tv;
	gettimeofday(&tv,0);
	double currT((tv.tv_sec - _procTodRef) + (tv.tv_usec * 1e-6));
	return currT;
}

bool ThctlImaFabric::_checkExt10Mhz(Core::HWContext &hwc)
{
    if (hwc.isSimMode())
        return true;
    Core::Register &reg(hwc.getRegister());
    using namespace THCTL::SEG2::THC; // Set to THC FPGA reg-space.
    reg.setRegisterBus(_thcBus);
    int thMisc(reg.read(TH_MISC)); // Read the raw status.
    return (thMisc & TH_MISC_CLK_SEL);
}
//--------------------------------------------------------------------------
