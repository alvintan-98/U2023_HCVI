#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include "TTLPinData.h"
#define _SCAN_bool_AS_BOOL_INT_
#include "common_helper.h"
#include <math.h>

#include <iostream>
#include <fstream>


//#define SHOW_HANDLER_VALS

using namespace ASL_HANDLER_PORT;


bool binaryReadStreamB(std::istream& whichStream, bool &whichData);
//unsigned int binaryReadStream(std::istream &whichStream, unsigned int &whichData);


static CpinToLine g_emptyBinMask;


bool binaryReadStreamB(std::istream &whichStream, bool &whichData)
{
// Special case as we could be using BOOL or bool

	std::streamsize readSize =
#ifdef _SCAN_bool_AS_BOOL_INT_
		sizeof(BOOL);
#else
		sizeof(bool);
#endif

	whichStream.read((char *)&whichData, readSize);
	return whichData;
}

unsigned int binaryReadStream(std::istream &whichStream, unsigned int &whichData)
{
	whichStream.read((char *)&whichData, sizeof(unsigned int));
	return whichData;
}



bool CpinToLine::setLine(BYTE pin)
{
	m_lineMask.allLines = 0;

	if (pin < 32) {
		m_lineMask.allLines = 0x01 << pin;
		m_lineMask.handlerLines[1] &= 0xFFF0; // Clear control bits.
	}
	return (m_lineMask.allLines ? true : false);
}

bool C_TTL_PinData::CPin::CBinDef::convertBinType(uint32_t& bin)
{
	bool ok = true;
	char bcdBuf[32];
	size_t i = 0, len = 0;
	static size_t bcdSize = sizeof(unsigned short) * 2; // Nibbles, not bytes.

	int chk = (int)(pow(10.0, (int)bcdSize)-1);
	switch (m_type) {
		case CBinDef::HEX: // Normal index, no need to change anything.
			break;
		case CBinDef::BCD:
			if (bin > (pow(10.0, (int)bcdSize)-1)) ok = false; // ASL cannot do greater than 19 really, but bcd on unsigned short can goto 9999 so make that the limit here.
			else {
				// Lets just use string manulipation to get the 4 chars.
				sprintf(bcdBuf, "%ld", bin);
				len = strlen(bcdBuf); // Should never be larger than bcdSize due to check above.
				for (i = 0, bin = 0; i < len; i++) bin |= ((bcdBuf[(len - i - 1)] -'0') << (4*i));
			}
			break;
		case CBinDef::PARALLEL:
			if (bin > m_binPins.size()) ok = false;
			else bin = 0x01 << (bin - 1);
			break;
		case CBinDef::BINARY:
			if (bin) bin = 0x01; // First line in hex mode.
			else bin = 0;
			break;
		default: ok = false;
	}

	return ok;
}

CpinToLine& C_TTL_PinData::CPin::CBinDef::binToLines(uint32_t whichBin, CpinToLine& whichLines, bool clearAllLines)
{
	bool ok = false;
	if (convertBinType(whichBin)) {
		if (clearAllLines) whichLines = 0;
		else whichLines &= ~m_binMask; // Just clear the bin lines.
		size_t idx;
		uint32_t mask;
		for (idx = 0, mask = 0x01; idx < m_binLines.size(); idx++, mask <<= 1) {
			if (mask & whichBin) whichLines |= m_binLines[idx];
		}

		// set the lines in which Lines.
	}
	return (ok ? m_binMask : g_emptyBinMask);
}


C_TTL_PinData::C_TTL_PinData()
{
	clearAll();
}

C_TTL_PinData::C_TTL_PinData(std::istream& inStream, std::ostream& errStream)
{
	clearAll();
	scan(inStream, errStream);
}

void C_TTL_PinData::clearAll(void)
{
	m_pin_ver = 0;
	m_numSites = 1;
	m_wait_active_sites = 50;

	m_wafer = false;
	m_set_lotID = false;
	m_ping_pong = false;
	m_sync_sot = false;
	m_primeTimer = true;

	T1 = 0;	// delay before sending Bin signal
	T2 = 5;	// Bin signal duration
	T3 = 1;	// delay before sending Eot signal
	T4 = 4;	// Eot signal duration
	T5 = 0;	// delay after stop BIN
	try { m_pinInfo.clear(); } catch (...) {}

	unsigned idx = 0;

	for (idx = 0; idx < 5; idx++) {
		m_data[idx] = 0;
		m_dataDelays[idx] = 0;
	}
	m_ctrlMask.handlerLines(0) = 0xFFFF;
	m_ctrlMask.handlerLines(1) = 0xFFF0 | DEFAULT_NOLATCH_NORESET_RISE_EDGE;
	m_readLatchMask = 0x0;
	m_readNoLatchMask = 0x0;
	m_invertedReadMask = 0x00;
	m_sotMask = 0x00;

    m_resetEdge = C_TTL_PinData::LEOT;

	m_haveWriteData = false;


	for (idx = 0; idx < 16; idx ++) {
		m_sotPerSite[idx] = 0;
		m_eowPerSite[idx] = 0;
		m_retestPerSite[idx] = 0;
	}


}


C_TTL_PinData::~C_TTL_PinData()
{
}


unsigned int C_TTL_PinData::setLatchesAndMasks(CPin::CPinDef& whichPin)
{
	bool ok = true;

	unsigned int m = whichPin.mask();

	if (whichPin.negLogic() || whichPin.isLatched()) m_invertedReadMask |= m;

	if (whichPin.isLatched()) {
		m_readLatchMask |= m;
		if (whichPin.negLogic()) { // Need to set the edge to use.
			if (m & D00_D02_MASK) m_ctrlMask.handlerLines(1) |= LATCH_D00_D02_FALL_EDGE_SEL;
			else if (m & D01_D03_MASK) m_ctrlMask.handlerLines(1) |= LATCH_D01_D03_FALL_EDGE_SEL;
		}
	}
	else m_readNoLatchMask |= m;

	return m;
}

bool C_TTL_PinData::scan(std::istream& inStream, std::ostream& errStream)
{
	bool ok = true;
	unsigned int idx = 0;

	binaryReadStream(inStream, m_pin_ver);

	checkStreamState(inStream, errStream);
	if ((m_pin_ver > 0) && (m_pin_ver < 5)) {
		// Old version I
		m_numSites = m_pin_ver;
		m_pin_ver = 0; // later decoding
	}
	else if ((m_pin_ver > 100) && (m_pin_ver < 105)) {
		// Old version II
		m_numSites = m_pin_ver - 100;
		m_pin_ver = 1; // later decoding
	}
	else binaryReadStream(inStream, m_numSites);

	if (!m_numSites) m_numSites = 1; // Lets be sure.

	binaryReadStreamB(inStream, m_wafer);

	if (m_pin_ver >= 10) {
		binaryReadStreamB(inStream, m_ping_pong);
	}
	else m_ping_pong = false;

	if (m_pin_ver >= 11) {
		binaryReadStreamB(inStream, m_sync_sot);
		binaryReadStream(inStream, m_wait_active_sites);
		if (m_sync_sot) m_wait_active_sites = 0; // No wait of sync sot set.
	}
	else {
		m_sync_sot = false;
		m_wait_active_sites = 50; // default 50ms
	}

	binaryReadStream(inStream, T1);
	binaryReadStream(inStream, T2);
	binaryReadStream(inStream, T3);
	binaryReadStream(inStream, T4);
	binaryReadStream(inStream, T5);


	m_pinInfo.resize(m_numSites);
	for (idx = 0; idx < m_numSites; idx++) m_pinInfo[idx].scan(inStream, errStream, (m_pin_ver ? true : false));

	if (m_pin_ver >= 11) {
		m_syncPin.scan(inStream, errStream); // Do not scan for jConn which is strange....
	}

	m_resetEdge = C_TTL_PinData::LEOT;
	if (m_pin_ver >= 12) {
		int readVal = 0;
		binaryReadStream(inStream, readVal);
		switch (readVal) {
			case 0: m_resetEdge = C_TTL_PinData::LBIN; break;
			case 2: m_resetEdge = C_TTL_PinData::TEOT; break;
			case 3: m_resetEdge = C_TTL_PinData::TBIN; break;

			case 1:
			default:
				m_resetEdge = C_TTL_PinData::LEOT;
		}
	}

	if(m_pin_ver >= 13) {
		binaryReadStreamB(inStream, m_set_lotID);
	}
	else 
		m_set_lotID = false;

	// Create the write mask, this is set for negative logic.
	// We modify it if positive logic is used or an input pin.

	m_ctrlMask.handlerLines(0) = 0xFFFF;
	// If latch was enabled, then this sets POS logic
	m_ctrlMask.handlerLines(1) = 0xFFF0 | DEFAULT_NOLATCH_NORESET_RISE_EDGE;
	m_readLatchMask = 0x0;
	m_readNoLatchMask = 0x0;
	m_invertedReadMask = 0x00;
	m_sotMask = 0x00;
	
	for (idx = 0; idx < 16; idx ++) {
		m_sotPerSite[idx] = 0;
		m_eowPerSite[idx] = 0;
		m_retestPerSite[idx] = 0;
	}


	// Latched inputs are ALWAYS negitive logic inputs.

	if (m_sync_sot && m_syncPin.valid())  setLatchesAndMasks(m_syncPin);

	// Now go through each of the site descriptors.

	for (idx = 0; idx < m_pinInfo.size(); idx++) {
		if (m_pinInfo[idx].sot().valid()) {

			unsigned int m = setLatchesAndMasks(m_pinInfo[idx].sot());
			
			if (m) {
				unsigned loc = 0;
				while (m) {
					loc++;
					m >>= 1;
				}
				m_sotPerSite[loc-1] = 0x01 << idx;
			}
		}

		if (m_wafer) {
			if (m_pinInfo[idx].eow().valid())  { //Output, so will set ctrlMask to zero if pos logic.
				unsigned int m = setLatchesAndMasks(m_pinInfo[idx].eow());

				if (m) {
					unsigned loc = 0;
					while (m) {
						loc++;
						m >>= 1;
					}
					m_eowPerSite[loc-1] = 0x01 << idx;
				}
			}
		}

		if (m_pinInfo[idx].retest().valid()) {
			unsigned int m = setLatchesAndMasks(m_pinInfo[idx].retest());

			if (m) {
				unsigned loc = 0;
				while (m) {
					loc++;
					m >>= 1;
				}
				m_retestPerSite[loc-1] = 0x01 << idx;
			}
		}

		if (m_pinInfo[idx].eot().valid()) { // Output
			if (!m_pinInfo[idx].eot().negLogic()) m_ctrlMask.allLines() &= ~m_pinInfo[idx].eot().mask();
		}

		if (m_pinInfo[idx].binning().valid()) {
			if (!m_pinInfo[idx].bin().negLogic()) m_ctrlMask.allLines() &= ~m_pinInfo[idx].binning().mask();
		}
	}

#if 0
	// Set the latch line if set.
	if (m_readLatchMask.allLines()) {
		ctrlMask().handlerLines(1) &= ~READ_NOLATCH;
		// Make sure there is no read lines 0:3 active.
		m_readNoLatchMask.handlerLines(0) &= 0xFFF0;
	}
#endif


	return ok;
}


void C_TTL_PinData::setWriteOutportTime(double writeTime)
{
	try { // prevent divide by zeros causing problems.
		m_dataDelays[0] = (uint32_t)((double)T1/writeTime);
		m_dataDelays[1] = (uint32_t)((double)(T3-T1)/writeTime);
		m_dataDelays[2] = (uint32_t)((double)T4/writeTime);
		m_dataDelays[3] = (uint32_t)((double)((T1+T2)-(T3+T4))/writeTime);
		m_dataDelays[4] = (uint32_t)((double)T5/writeTime);
	} catch (...) {}
}


C_TTL_PinData::CPin::CPin()
{
	m_j_connector = 2;
}

bool C_TTL_PinData::CPin::scan(std::istream& inStream, std::ostream& errStream, bool scan_j_connector)
{
	bool ok = true;
	ok &= m_sot.scan(inStream, errStream);
	ok &= m_eot.scan(inStream, errStream);
	ok &= m_eow.scan(inStream, errStream);
	ok &= m_retest.scan(inStream, errStream);
	ok &= m_bin.scan(inStream, errStream);
	ok &= m_binningDef.scan(inStream, errStream);

	if (scan_j_connector) binaryReadStream(inStream, m_j_connector);

	return ok;
}


bool C_TTL_PinData::CPin::CPinDef::scan(std::istream& inStream, std::ostream& errStream)
{
	bool ok = true;

	BYTE readVal = 0;
	binaryReadStream(inStream, readVal); m_isLatched = (readVal ? true : false);
	binaryReadStream(inStream, readVal); m_negLogic = (readVal ? true : false);
	binaryReadStream(inStream, readVal); m_pinNumber = (unsigned int) readVal;

	return ok;
}

bool C_TTL_PinData::CPin::CBinDef::scan(std::istream& inStream, std::ostream& errStream, unsigned int numBinLines)
{
	bool ok = true;
	try {
		m_binPins.resize(numBinLines, (unsigned int) -1);
		m_binLines.resize(numBinLines);
	} catch (...) { ok = false; }

	BYTE readVal = 0;
	binaryReadStream(inStream, readVal);

	switch (readVal) {
		case 0: m_type = CBinDef::HEX;		break;
		case 1: m_type = CBinDef::BCD;		break;
		case 2: m_type = CBinDef::PARALLEL;	break;
		case 3: m_type = CBinDef::BINARY;	break;
	}

	for (unsigned int idx = 0; idx < numBinLines; idx++) {
		binaryReadStream(inStream, readVal);
		m_binPins[idx] = (unsigned int)readVal;
		if (readVal < 32) m_valid = true;

		m_binLines[idx] = CpinToLine(readVal, m_binMask);
	}
	return ok;
}

bool C_TTL_PinData::convertToSiteData(unsigned short activePins, uint32_t& sotLines, uint32_t& retestLines, uint32_t& eowLines)
{
	unsigned idx = 0;

	sotLines = eowLines = retestLines = 0;

	while (activePins && (idx < 16)) {
		if (activePins & 0x01) {
			if      (m_sotPerSite[idx])    sotLines    |= m_sotPerSite[idx];
			else if (m_retestPerSite[idx]) retestLines |= m_retestPerSite[idx];
			else if (m_eowPerSite[idx])    eowLines    |= m_eowPerSite[idx];
		}
		activePins >>= 1;
		idx++;
	}
	return (sotLines || retestLines);
}

void C_ASL_TTL::common_init(void)
{
	m_baseAddr = 0;
	m_aslPorts = NULL;
	m_isPciCard = true;
	m_lastLatchRead = 0x00;
	m_carryLatchRead = 0x00;
	m_carryNoLatchRead = 0x00;

	m_showDebugInfo = false;
	m_lastCarryLatchValue = 0x00;
}

C_ASL_TTL::C_ASL_TTL() : C_TTL_PinData()
{
	common_init();
}

C_ASL_TTL::C_ASL_TTL(std::istream& inStream, std::ostream& errStream) : C_TTL_PinData(inStream, errStream)
{
	common_init();
}

C_ASL_TTL::~C_ASL_TTL()
{
}

bool C_ASL_TTL::baseAddr(uint32_t addr)
{
	bool ok = false;
	if (addr) {
		m_baseAddr = addr;
		m_aslPorts = (struct asl_ports *)m_baseAddr;
		ok = true;
	}
	return ok;
}

bool C_ASL_TTL::resetAllLines(bool isPciCard)
{
	if (m_showDebugInfo) getOutputStream() << "Start resetAllLines()" << std::endl;

	m_isPciCard = isPciCard;
//	doMirrorLoop();

	handler1(ctrlMask().handlerLines(0));
	handler2(ctrlMask().handlerLines(1));
	resetLatch();
	
	cmos_PrecisionTimer l_timer;
	int avgCnt = 0;
	double rt = 0.0;
	unsigned int numCalReads = 5000;
	for (avgCnt = 0; avgCnt < 10; avgCnt++) {
	    l_timer.mark();
#ifndef NO_COMMUNICATION_WITH_INTERFACE
	    for (unsigned int idx = 0; idx < numCalReads; idx++) m_aslPorts->handler2.outPort = ctrlMask().handlerLines(1);
#else
	    _SLEEP_MSEC_(10);
#endif
	    l_timer.mark();
	    rt += (double)(l_timer.getDiffTime().tv_sec * 1000000) + l_timer.getDiffTime().tv_usec;
		_SLEEP_MSEC_(5); // unblock other threads etc that can affect timing.
	}
	rt /= (double) avgCnt;

	// Time in uSecs now, convert to msec
	rt /= 1000.0;
	// Now get the time for a single read.
	rt /= (double) numCalReads;

	setWriteOutportTime(rt);

	if (m_showDebugInfo) getOutputStream() << "End resetAllLines()" << std::endl;
	return true;
}

void C_ASL_TTL::carryLatchReset(unsigned short value)
{
	if (!readLatchMask().handlerLines(0)) return;

	if (m_showDebugInfo) getOutputStream() << "Performing carryLatchReset()" << std::endl;

	if ((numSites() > 1) && (!sync_sot() || ping_pong())) {

		handler2(value & ~READ_NOLATCH);

		unsigned short l_currentLatchStatus = (unsigned short) -1;

#ifndef NO_COMMUNICATION_WITH_INTERFACE
		l_currentLatchStatus = m_aslPorts->handler1.inPort;
#else
		l_currentLatchStatus =0xFFF0;
#endif

		if (m_showDebugInfo) {
			static unsigned short testVal = 0;
			if (testVal != l_currentLatchStatus) {
				testVal = l_currentLatchStatus;
				getOutputStream() << "Handler1 Read: 0x" << std::hex << testVal << std::dec << std::endl;
			}
		}

		l_currentLatchStatus ^= (unsigned short) -1; // Latches are always inverted.
		l_currentLatchStatus &= readLatchMask().handlerLines(0); // Only look at latch lines

		l_currentLatchStatus &= ~m_lastCarryLatchValue;

		m_carryLatchRead = (m_lastLatchRead ^ l_currentLatchStatus) & l_currentLatchStatus;
		m_lastCarryLatchValue = m_carryLatchRead;

	}
	else m_carryLatchRead = 0x00;
	handler2(value | LATCH_RESET); // Have read the value if latch and ping pong, so reset the latch.
	m_carryNoLatchRead = 0x00;
	primeTimer();
//	handler2((value | LATCH_RESET) & ~READ_NOLATCH); // Have read the value if latch and ping pong, so reset the latch.
//	handler2(value & ~READ_NOLATCH);
	handler2(value);
	if (m_showDebugInfo) getOutputStream() << "Carry Latch: 0x" << std::hex << m_carryLatchRead << std::dec << std::endl;

	m_lastLatchRead = 0x00; // Reset for next round.
}

// The function expects normalized data, (it will flip for neg logic lines etc).
void C_ASL_TTL::handler2(unsigned short value)
{
	if (!m_aslPorts) return;
#ifndef NO_COMMUNICATION_WITH_INTERFACE
	m_aslPorts->handler2.outPort = value;
#endif // COMMUNICATE_WITH_INTERFACE

	if (m_showDebugInfo) {
		static unsigned short testVal = 0;
		if (testVal != value) {
			testVal = value;
			getOutputStream() << "Handler2 Set To: 0x" << std::hex << testVal << std::dec << std::endl;
		}
	}
}

// The function will normalize all data to Positive logic (flip for neg logic lines etc).
unsigned short C_ASL_TTL::handler2(void)
{
#ifndef NO_COMMUNICATION_WITH_INTERFACE
	if (!m_aslPorts) return 0;

	unsigned short us = m_aslPorts->handler2.inPort;
#else
	unsigned short us = 0xFFF0;
#endif

	if (m_showDebugInfo) {
		static unsigned short testVal = 0;
		if (testVal != us) {
			testVal = us;
			getOutputStream() << "Handler2 Read: 0x" << std::hex << us << std::dec << std::endl;
		}
	}

	return us;
}


void C_ASL_TTL::handler1(unsigned short value)
{
	if (!m_aslPorts) return;

#ifndef NO_COMMUNICATION_WITH_INTERFACE
	m_aslPorts->handler1.outPort = value;
#endif // COMMUNICATE_WITH_INTERFACE

	if (m_showDebugInfo) {
		static unsigned short testVal = 0;
		if (testVal != value) {
			testVal = value;
			getOutputStream() << "Handler1 Set To: 0x" << std::hex << testVal << std::dec << std::endl;
		}
	}
}

bool C_ASL_TTL::readData(uint32_t& sotLines, uint32_t& retestLines, uint32_t& eowLines)
{

	unsigned short rdl = 0x00;
	unsigned short rdnl = 0x00;

	if (readLatchMask().handlerLines(0)) {
		bool l_doRead = false;
		if (m_carryLatchRead) {
			if (ping_pong()) rdl = m_carryLatchRead;
			else if (numSites() > 1) {
				if (!sync_sot()) rdl = (readHandler1(true) | m_carryLatchRead);
				else l_doRead = true;
			}
			else l_doRead = true;
		}
		else l_doRead = true;
		if (l_doRead) rdl = readHandler1(true);
	}
	if (readNoLatchMask().handlerLines(0)) rdnl = readHandler1(false);

	unsigned short rd = rdnl | rdl;


	bool ok = convertToSiteData(rd, sotLines, retestLines, eowLines);

	if (ok && sync_sot()) { // Then we may need to clear the sot or retest data if not set.
		if (!(rd & syncPin().mask())) { // No sync, clear the start test data. leave eow alone
		    sotLines = 0;
			retestLines = 0;
			ok = false;
		}
	}

	if (!ok) return (eowLines ? true : false); // Early out,

	int l_sitesReady = 0;
	uint32_t mask = 0x01;
	for (int idx = 0; idx < 32; idx++, mask <<= 1) {
		if (sotLines & mask) l_sitesReady++;
		if (retestLines & mask) l_sitesReady++;
    }

	if (waitForMoreSites(l_sitesReady)) {
	    // m_carryNoLatchRead = rdnl; review if we want software latch for level pins later.
		sotLines = 0;
		retestLines = 0;
		ok = false;
	}
    else if (ok && l_sitesReady) primeTimer();

	if (ok) m_carryLatchRead = 0x00; // we got data, we have sot/eot or eow, so reset carry.

	return (ok || eowLines);
}


// The function will normalize all data to Positive logic (flip for neg logic lines etc).
unsigned short C_ASL_TTL::readHandler1(bool readLatchedData)
{
	if (!m_aslPorts) return 0;
	unsigned short rd = 0;

	if (readLatchedData) {
		handler2(ctrlMask().handlerLines(1) & ~READ_NOLATCH);
	}

#ifndef NO_COMMUNICATION_WITH_INTERFACE
	rd = m_aslPorts->handler1.inPort;
#else
	rd = 0xFFFF;
#endif

	if (m_showDebugInfo) {
		static unsigned short testVal = 0;
		if (testVal != rd) {
			testVal = rd;
			getOutputStream() << "Handler1 Read (rd): 0x" << std::hex << rd << std::dec << std::endl;
		}
	}

	if (readLatchedData) {
		handler2(ctrlMask().handlerLines(1)); // Turn off latch read.
	}

	rd ^= invertedReadMask().handlerLines(0);

	if (readLatchedData) { // Turn off latch read now.
		rd &= readLatchMask().handlerLines(0);
		m_lastLatchRead = rd;
	}
	else {
		rd &= readNoLatchMask().handlerLines(0);
	}

	if (m_showDebugInfo) getOutputStream() << "Read: 0x" << std::hex << rd << std::dec << std::endl;
	return rd;
}

bool C_TTL_PinData::clearWriteData(void)
{
	bool ok = true;
	m_haveWriteData = false;

	for (unsigned idx = 0; idx < 5; idx++) {
		m_data[idx] = m_ctrlMask.allLines();
	}

	return ok;
}

bool C_TTL_PinData::setWriteData(uint32_t data, uint32_t site)
{
	if (site >= numSites()) return false;
	bool ok = true;

	try {
		CpinToLine l_bins; l_bins = 0;
		pinData(site).binning().binToLines(data, l_bins);
		for (unsigned idx = BIN_LOC; idx < END_BIN_LOC; idx++) m_data[idx] ^= l_bins;
		if (pinData(site).eot().valid()) m_data[CTRL_LOC] ^= pinData(site).eot().mask();
		m_haveWriteData = true;
	} catch (...) { ok = false; }

	return ok;
}

bool C_ASL_TTL::writeData(bool doLeadingLatchReset, bool doTrailingLatchReset)
{
	if (!haveWriteData()) return true; // easy out.
	bool ok = true;

	unsigned short h1Data = 0, h2Data = 0;
	uint32_t h2LoopCnt = 0;

	cmos_PrecisionTimer l_timer;

	// Set latch reset location;

	unsigned latchResetLoc = 0;
	bool leading = true;
	switch (m_resetEdge) {
	case C_TTL_PinData::LBIN:
		latchResetLoc = 1;
		leading = true;
		break;
	case C_TTL_PinData::TBIN:
		latchResetLoc = 4;
		leading = false;
		break;
	case C_TTL_PinData::TEOT:
		latchResetLoc = 3;
		leading = false;
		break;
	case C_TTL_PinData::LEOT:
	default:
		latchResetLoc = 2;
		leading = true;
	}

	for (unsigned idx = 0; idx < 5; idx++) {
		getOutData(idx, h1Data, h2Data, h2LoopCnt);
		handler1(h1Data);
		if (doLeadingLatchReset && leading && (idx == latchResetLoc)) carryLatchReset(h2Data);
		for (unsigned lc = 0; lc < h2LoopCnt; lc++) handler2(h2Data);
                if (!h2LoopCnt) handler2(h2Data);
		if (doTrailingLatchReset && !leading && (idx == latchResetLoc)) carryLatchReset(h2Data);
		handler2(h2Data);
	}
	l_timer.mark();

	uint32_t rt = (l_timer.getDiffTime().tv_sec * 1000000) + l_timer.getDiffTime().tv_usec;
	clearWriteData();
	return ok;
}


void C_ASL_TTL::inTest(bool isTesting)
{
#if 0
	if (isTesting) ctrlMask().handlerLines(0) &= 0x07F;
	else ctrlMask().handlerLines(0) |= 0x080;
	handler1(ctrlMask().handlerLines(0));
#endif
}

std::ofstream g_debugFile;

std::ostream& C_ASL_TTL::getOutputStream(void) 
{

	if (!m_showDebugInfo) return std::cerr;
#ifdef NO_COMMUNICATION_WITH_INTERFACE
	return std::cout;
#else
	if (!g_debugFile.is_open()) {
//		g_debugFile.open("D:\\Documents and Settings\\operator\\ttlDbg.log", std::ios_base::out | std::ios_base::trunc);
		g_debugFile.open("C:\\ttlDbg.log", std::ios_base::out | std::ios_base::trunc);
		if (!g_debugFile.is_open()) return std::cerr;
	}
	return g_debugFile;
#endif
}

