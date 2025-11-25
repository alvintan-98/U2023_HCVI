#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>

#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <sstream>
// #include <fstream>
#include "mxCtrlTask.h"

std::ostream &getOutputStream(void);


using namespace curi::plugins::helperApps;

// double CmxTaskNode::m_digOutRate_uS = (1.816/2.0);

unsigned long CmxTaskNode::m_calRead_1 = 1;
unsigned long CmxTaskNode::m_calRead_50 = 10;
unsigned long CmxTaskNode::m_calRead_100 = 100;
unsigned long CmxTaskNode::m_calRead_1000 = 1000;
TaskHandle CmxTaskNode::m_calDelayHandle = 0;


const std::string& portType(mxDataSizes ds, std::string& buffer);


void CPortInfo::commonInit(void)
{
	m_portMask = 0;
	memset(m_lineMasks, 0, sizeof(m_lineMasks));
	m_niStr = "";
	m_numLines = 0;
	m_ports.clear();
}

CPortInfo::~CPortInfo()
{
	m_device.erase();
	m_niStr.erase();
	m_ports.clear();
}

bool CPortInfo::scanStr(const std::string& inStr)
{
	commonInit();

	std::vector<std::string> l_parts, l_ni;

	std::istringstream l_is(inStr);

	// Vectorize first.


	std::string scanStr("");
	while (!l_is.eof()) {
		l_is >> scanStr;
		l_parts.push_back(scanStr);
		//l_parts.push_back(scanStr.substr(0, scanStr.find(',')));
	}

	if (l_parts.size() < 1) return false;

	bool ok = true;

	std::string l_sep("");
	bool l_devSet = false;
	unsigned long idx = 0;

	m_numLines = 0;

	unsigned long l_lineMasks[LINE_MASK_SIZE];
	memset(l_lineMasks, 0, sizeof(l_lineMasks));

	for (idx = 0; ok && (idx < l_parts.size()); idx++) {
		// Do in reverse order to allow for MSB->LSB reading
		ok = scanEntry(l_parts[((l_parts.size() - idx) - 1)], l_devSet, l_lineMasks, m_numLines, m_ports, l_ni);
	}

	if (!ok) return false;

	if (m_ports.size() == 1) m_dataSize = CMX_UINT_8;
	else if (m_ports.size() == 2) m_dataSize = CMX_UINT_16;
	else m_dataSize = CMX_UINT_32;


	m_niStr = "";
	for (idx = 0; idx < l_ni.size(); idx++) {
		m_niStr += l_sep + m_device + l_ni[idx];
		if (l_sep.length() < 1) l_sep = ", ";
	}

	// Now re-order the masks, based on the port order.
	std::map<unsigned long, unsigned long >::iterator iter;

	long shift;
	idx = 0;
	for (iter = m_ports.begin(); iter != m_ports.end(); iter++, idx++) {
		unsigned long curPos = 0;
		unsigned long curMask = iter->second;
		while (!(curMask & 0x01)) { curPos++; curMask >>= 8; }
		// now we know where we are in the mask, work the offsets
		curMask = 0x0FF << (8 * curPos);
		shift = ((curPos - idx) * 8);
		if (shift < 0) {
			for (unsigned long j = 0; j < m_numLines; j++) {
				if (l_lineMasks[j] & curMask) {
					m_lineMasks[j] = l_lineMasks[j] << (-shift);
					m_portMask |= m_lineMasks[j];
				}
			}
		}
		else {
			for (unsigned long j = 0; j < m_numLines; j++) {
				if (l_lineMasks[j] & curMask) {
					m_lineMasks[j] = l_lineMasks[j] >> shift;
					m_portMask |= m_lineMasks[j];
				}
			}
		}
	}

	// Reorder m_ports now to contain the mask per port
	shift = 0;
	unsigned long l_mask = 0x0FF;

	for (iter = m_ports.begin(); iter != m_ports.end(); iter++, shift+=8, l_mask <<= 8) {
		iter->second = ((m_portMask & l_mask) >> shift);
	}

	return ok;
}

bool CPortInfo::scanEntry(const std::string& entry, bool& devSet, unsigned long lineMasks[LINE_MASK_SIZE],  unsigned long& numLines, std::map<unsigned long, unsigned long >& ports, std::vector<std::string>& niPorts)
{
	bool ok = true;

	std::vector<std::string> l_parts;
	std::string scanStr("");

	size_t startPos = 0;
	size_t curPos = std::string::npos;

	do {
		curPos = entry.find('/', startPos);
		l_parts.push_back(entry.substr(startPos, curPos - startPos));
		startPos = curPos+1; // don't care if we go past npos as while test will catch this.
	} while (curPos != std::string::npos);

	if (l_parts.size() < 1) return false;

	unsigned long idx = 0;

	// always goes dev, port, line
	if (_STRNICMP_("dev", l_parts[idx].c_str()) == 0) {
		if (devSet) {
			if (_STRNICMP_(l_parts[idx].c_str(), this->m_device.c_str()) != 0) return false; // Only allowed to set device once
		}
		else {
			m_device = l_parts[idx];
			devSet = true;
		}
		idx++;
	}

	unsigned long startVal, endVal, scanVal;
	unsigned long maskStart = 0x01000000; // Start on port 4, we will shift this later.
	long incVal;
	std::string l_niStr("");
	// ports
	std::map<unsigned long, unsigned long >::iterator pIter;
	if (idx < l_parts.size()) {
		if (_STRNICMP_("port", l_parts[idx].c_str()) != 0) return false;

		if (!scanRange(l_parts[idx].substr(4), startVal, endVal, incVal)) return false;

		l_niStr = std::string("/") + l_parts[idx];

		idx++;

		for (scanVal = startVal; scanVal != (endVal+incVal); scanVal += incVal) {
			pIter = ports.find(scanVal);
			if (pIter != ports.end()) {
				maskStart = pIter->second;
			}
			else {
				maskStart = 0x01000000;
				unsigned long psize = (unsigned long) ports.size();
				if (psize == 4) return false; // Only 4 ports per init.
				maskStart >>= (psize * 8);
				ports[scanVal] = maskStart;
				pIter = ports.find(scanVal);
			}
			if (idx == l_parts.size()) { // is a full port, so add.
				for (unsigned int j = 0; j < 8; j++, maskStart <<= 1, numLines++) {
					lineMasks[numLines] = maskStart;
				}
			}
		}
	}

	// lines
	if (ok && (idx < l_parts.size())) {
		if (_STRNICMP_("line", l_parts[idx].c_str()) != 0) return false;
		if (!scanRange(l_parts[idx].substr(4), startVal, endVal, incVal)) return false;

		l_niStr += std::string("/") + l_parts[idx];

		for (scanVal = startVal; scanVal != (endVal+incVal); scanVal += incVal, numLines++) {
			lineMasks[numLines] = maskStart << scanVal;
		}
	}

	niPorts.push_back(l_niStr);


	return ok;
}

bool CPortInfo::scanRange(const std::string& str, unsigned long& start, unsigned long& end, long& inc)
{
	size_t pos = str.find(':');

	if (pos == std::string::npos) {
		if (sscanf(str.c_str(), "%ld", &start) != 1) return false;
		end = start;
	} else {
		if (sscanf(str.substr(0, pos).c_str(), "%ld", &start) != 1) return false;
		if (sscanf(str.substr(pos+1).c_str(), "%ld", &end) != 1) return false;
	}

	if (start > end) inc = -1;
	else inc = 1;

	return true;
}

unsigned long CPortInfo::getLinesMask(unsigned long lines)
{

	unsigned long outLines = 0, idx = 0;
	for (idx = 0; lines; idx++, lines >>= 1) {
		if (lines & 0x01) outLines |= m_lineMasks[idx];
	}


	return outLines;
}

unsigned long CPortInfo::getPortData(unsigned long data)
{
	unsigned long outData = 0x00, mask = 0x01;
	for (unsigned long idx = 0; idx < m_numLines; idx++, mask <<= 1) {
		if (data & m_lineMasks[idx]) outData |= mask;
	}
	return outData;
}


void CmxTaskNode::commonInit(void)
{
	m_linesSet = false;
	m_niPortInfo.device("Dev1");
	m_Handle = 0;
	m_negativeLogic = true;
	m_pulseLogic = false;
	m_edgeLogic = false;
	m_handshake = false;
	m_handshakeData = 0;
	m_stuckAtOne = 0;

	m_writeData.ui32 = 0;
	m_isInput = true;
	m_error = "";
	m_mask = 0x00;

	m_delay = 0.0;
	m_pulseWidth = 1.0e-3;
	m_inPulse = 0;
	m_triggered = 0;
	m_armed = 0;

	try {
		m_readPulseDurations.clear();
	} catch (...) {}
}

bool CmxTaskNode::setLineData(bool isInput, std::vector<std::string>& settings, Str2Str& globalSettings)
{
	if (m_linesSet) return false; // Only allowed to set once.

	bool l_localMaskSet = false;

	m_isInput = isInput;

	if ((_STRNICMP_("port", settings[0].c_str()) != 0) && (_STRNICMP_("dev", settings[0].c_str()) != 0)) return false;

	Str2Str::iterator iter = globalSettings.find("Device");
	if (iter != globalSettings.end()) m_niPortInfo.device(iter->second);

	std::string::iterator pScan;
	for (pScan = settings[0].begin(); pScan != settings[0].end(); pScan++ ) {
		if (*pScan == ',') *pScan = ' ';

	}
	m_niPortInfo.scanStr(settings[0]);

	size_t idx = 1;
	while (idx < settings.size()) {
		if      (_STRNICMP_("NEG", settings[idx].c_str()) == 0) m_negativeLogic = true;
		else if (_STRNICMP_("POS", settings[idx].c_str()) == 0) m_negativeLogic = false;
		else if (_STRNICMP_("EDG", settings[idx].c_str()) == 0) {
			m_pulseLogic = false;
			m_edgeLogic = true;
			m_pulseWidth = -1.0; // Use negative number to distinguish between pulse and edge.
		}
		else if (_STRNICMP_("LEV", settings[idx].c_str()) == 0) {
			m_pulseLogic = false;
			m_edgeLogic = false;
		}
		else if (_STRNICMP_("PUL", settings[idx].c_str()) == 0) {
			m_pulseLogic = true;
			m_edgeLogic = false;
			if ((idx+1 < settings.size()) && (scanDouble(settings[idx+1], m_pulseWidth))) idx++;
		}
		else if (_STRNICMP_("DEL", settings[idx].c_str()) == 0) {
			if ((idx+1 < settings.size()) && (scanDouble(settings[idx+1], m_delay))) idx++;
		}
		else if (_STRNICMP_("HANDSHAKE", settings[idx].c_str()) == 0) {
			m_handshake = true;
			m_mask = 0x01;
			unsigned long l_rMask = 0;
			size_t l_pos = settings[idx].find_first_of(":");
			if (l_pos != std::string::npos) {
				l_pos++;
				if (1 == sscanf(settings[idx].substr(l_pos).c_str(), "%lx", &l_rMask)) {
					l_localMaskSet = true;
					m_mask = l_rMask;
				}
			}
		}
		idx++;
	}

	unsigned long mask = 0x01;
	if (!l_localMaskSet) for (unsigned long i = 0; i < m_niPortInfo.numLines(); i++, mask <<= 1) m_mask |= mask;

	m_writeData.ui32 = 0;

	if (m_handshake) { // We know it is a single line as we fudged the rules for the moment, so just change the port.
		Str2Str l_remake;
		l_remake[m_niPortInfo.device() + "/port2/line2"] = m_niPortInfo.device() + "/port1";
		l_remake[m_niPortInfo.device() + "/port2/line4"] = m_niPortInfo.device() + "/port0";
		l_remake[m_niPortInfo.device() + "/port5/line2"] = m_niPortInfo.device() + "/port4";
		l_remake[m_niPortInfo.device() + "/port5/line4"] = m_niPortInfo.device() + "/port3";
		l_remake[m_niPortInfo.device() + "/port8/line2"] = m_niPortInfo.device() + "/port7";
		l_remake[m_niPortInfo.device() + "/port8/line4"] = m_niPortInfo.device() + "/port6";
		l_remake[m_niPortInfo.device() + "/port11/line2"] = m_niPortInfo.device() + "/port10";
		l_remake[m_niPortInfo.device() + "/port11/line4"] = m_niPortInfo.device() + "/port0";
		Str2Str::iterator l_find = l_remake.find(m_niPortInfo.niString());
		if (l_remake.end() != l_find) {
			m_niPortInfo.niString(l_find->second);
			m_stuckAtOne = 0x0FF;
		}
	}

	m_linesSet = true;

	return true;
}

CmxTaskNode::~CmxTaskNode()
{
	shutdownTask();
	m_accessID.erase();
	m_error.erase();
	try {
		m_readPulseDurations.clear();
	} catch (...) {}
}

void CmxTaskNode::setMxErrorStr(int e)
{
	if (e == 0) return;

	char errorBuffer[2048]={'\0'};
	DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
	m_error = std::string(errorBuffer);
#if (defined(DEBUG) || defined(_DEBUG))
	getOutputStream() << "Error [" << e << "] " << m_accessID << " : " << m_error << std::endl;
	getOutputStream() << "    Lines : " << m_niPortInfo.niString() << std::endl;
#endif
}

bool CmxTaskNode::initLevels(void)
{
	bool ok = true;

	try {
		if (!m_Handle) createLineHandle();
		if (!m_isInput) {
			int error = 0;
			int32 written = 0;
			portData l_data;
			l_data.ul = ( m_negativeLogic ? (unsigned long)-1 : 0);
			if      (m_niPortInfo.getDataSize() == CMX_UINT_8) {
				if (!error) error = DAQmxWriteDigitalU8(m_Handle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &l_data.ui8, &written, NULL);
			}
			else if (m_niPortInfo.getDataSize() == CMX_UINT_16) {
				if (!error) error = DAQmxWriteDigitalU16(m_Handle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &l_data.ui16, &written, NULL);
			}
			else if (m_niPortInfo.getDataSize() == CMX_UINT_32) {
				if (!error) error = DAQmxWriteDigitalU32(m_Handle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &l_data.ui32, &written, NULL);
			}
		}
	} catch (...) { ok = false; }

	return ok;
}

bool CmxTaskNode::createLineHandle(void)
{
	if (m_Handle) return true;

	int error = 0;
	// Check if PULSE logic, is one of the control lines, and the handshake port is free, if so, switch to 
	// using handshaking

	if (m_isInput) {
		error = DAQmxCreateTask(m_accessID.c_str(), &m_Handle);

	}
	else error = DAQmxCreateTask(m_accessID.c_str(), &m_Handle);

	if (error < 0) {
		setMxErrorStr(error);
		return false;
	}

	if (m_isInput) {
		error = DAQmxCreateDIChan(m_Handle, m_niPortInfo.niString().c_str(), "", DAQmx_Val_ChanForAllLines);
		// Create the list of precision timers used for pulse logic.
		m_readPulseDurations.resize(m_niPortInfo.numLines());
		if (!error) error = DAQmxSetBufInputBufSize(m_Handle, 1);

		if (m_handshake) {
			m_handshakeData = 0;
			if (!error) error = DAQmxSetReadOverWrite(m_Handle, DAQmx_Val_DoNotOverwriteUnreadSamps);
			if (!error) error = DAQmxCfgHandshakingTiming(m_Handle, DAQmx_Val_FiniteSamps, 1);
			if (!error) error = DAQmxRegisterDoneEvent(m_Handle, 0, CmxTaskNode::onMonitorEvent, (void *) this);
		}
	}
	else {
		error = DAQmxCreateDOChan(m_Handle, m_niPortInfo.niString().c_str(), "", DAQmx_Val_ChanForAllLines);
		if (!error) error = DAQmxSetBufOutputBufSize(m_Handle, 1);
	}
	if (!error) error = DAQmxStartTask(m_Handle);


	if (error) setMxErrorStr(error);
	return (error ? false : true);
}

int32 CVICALLBACK CmxTaskNode::onMonitorEvent(TaskHandle taskHandle, int32 signalID, void *callbackData)
{
	CmxTaskNode *l_taskNode = (CmxTaskNode *) callbackData;
	uInt8 l_readData = 0;
	int32 l_samplesRead = 0;

	// Always read to clear buffers.
	int error = DAQmxReadDigitalU8(l_taskNode->m_Handle, 1, 1.0, DAQmx_Val_GroupByChannel, &l_readData, 1, &l_samplesRead, NULL);


	if (l_taskNode->negativeLogic()) l_readData ^= 0x0FF;

	if (error < 0) l_readData = 0;

	l_readData &= 0x0FF;
	l_readData |= l_taskNode->stuckAtOne(); // Used by re-order to grab a control line when no port is used by the data lines.

	l_taskNode->m_handshakeData = (l_readData & l_taskNode->m_mask);

	// Restart the callback
	DAQmxStopTask(l_taskNode->m_Handle);
	DAQmxStartTask(l_taskNode->m_Handle);
	return 0;
}


bool CmxTaskNode::delayWithRead_uSec(unsigned long usec)
{
	// Going to let reads cause the triggers from now on.
#ifdef _GIL_DONT_REMOVE_FOR_NEW_POLLING_SYSTEM_
	if (!m_calDelayHandle) return false;
	uInt8 buffer[1000];
	int32 numRead;
	long rt = usec;

	while (rt > 0) {
		if (rt > (long)m_calRead_1000) {
			numRead = 1000;
			rt -= m_calRead_1000;
		}
		else if (rt > (long)m_calRead_100) {
			numRead = 100;
			rt -= m_calRead_100;
		}
		else if (rt > (long)m_calRead_50) {
			numRead = 50;
			rt -= m_calRead_50;
		}
		else {
			numRead = 1;
			rt -= m_calRead_1;
		}
		if (DAQmxReadDigitalU8(m_calDelayHandle, 1, 10.0, DAQmx_Val_GroupByChannel, buffer, numRead, &numRead, NULL) != 0)
			return false;
	}
#endif
	return true;
}

bool CmxTaskNode::triggered(unsigned long& data, unsigned long mask)
{
	if (!m_pulseLogic && !m_edgeLogic) return true; // Level logic is always triggered.

	// Edge only, check pulse width later.

	if (m_edgeLogic) {
		data &= m_armed;
		m_triggered |= data;

		// Clear the arm
		m_armed = (data ^ m_armed) & m_armed; // Remove any armed data.
	}
	else if (m_pulseLogic) {
		unsigned long l_risingEdge = (((m_armed ^ m_inPulse) & m_armed) & data);
		unsigned long l_fallingEdge = (~data & m_inPulse) & m_inPulse;

		// Clear the data, falling edge will reset it.
		data = 0;

		if (l_risingEdge || l_fallingEdge) {
			for (int idx = 0, nMask = 0x01; idx < 32; idx++, nMask <<= 1) {
				if (l_risingEdge & nMask) {
					m_inPulse |= nMask;
					m_readPulseDurations[idx].reStart();
				}
				else if (l_fallingEdge & nMask) {
					m_readPulseDurations[idx].mark();
					m_inPulse &= ~nMask; // Reset pulse
					const _TIMEVAL_ & dt = m_readPulseDurations[idx].getDiffTime();
					double verTime = (double)(dt.tv_sec) + ((double)(dt.tv_usec) * 1.0e-6);
					if ((verTime * 1.2) > m_pulseWidth) {
						data |= nMask; // Register the pulse.
						m_triggered |= nMask;
						m_armed &= ~nMask; // Remove any armed data.
					}
				}
				bool b = true;
				b = false;
			}
		}
	}


	return (data ? true : false); // data will contain the new trigger data.
}

bool CmxTaskNode::armed(unsigned long& data, unsigned long mask)
{
	if (!m_pulseLogic && !m_edgeLogic) return true; // Level logic is always armed.

	// Remove any data that is not yet armmed.
	// data &= !m_armed;
	// read data must be zero and triggered to re-arm
	unsigned long testArmMask = ((~m_armed & ~m_triggered) & mask); // Remove any triggered data.
	unsigned long armedNotTriggered = (testArmMask & ~data) & testArmMask;

	m_armed |= armedNotTriggered;

	data &= m_armed;

	return (m_armed ? true : false);
}


void CmxTaskNode::clearTriggers(unsigned long clearLines)
{
	//	m_armed &= !m_triggered;
	m_triggered &= ~clearLines;
}
bool CmxTaskNode::doInput(unsigned long& data, unsigned long mask, CmxTaskNode *ctrlLines, unsigned long ctrlMask)
{
	if (ctrlLines != NULL) {
		unsigned long ctrlData = 0x00;
		bool ok = ctrlLines->doInput(ctrlData, ctrlMask);
		if (!ok) return false;
		bool testCtrl = (ctrlData & ctrlMask) == ctrlMask;
		if (ctrlLines->m_pulseLogic) {
			if (testCtrl) return true; // End of pulse does not do a read.
			if (!ctrlLines->m_inPulse) return true; // armed?
		} else if (!testCtrl) return true; // Edge not found.
	}

	data = 0;
	if (!m_Handle) {
		if (!createLineHandle()) return false;
	}
	if (m_handshake) {
		data = m_handshakeData;
		m_handshakeData = 0;
		return true; // Handshake uses callbacks, so ignore the rest.
	}

	int32 numRead;
	int error = 0;
	portData pd;

	if      (m_niPortInfo.getDataSize() == CMX_UINT_8)  error = DAQmxReadDigitalU8(m_Handle, 1, 0.001, DAQmx_Val_GroupByChannel, &pd.ui8, 1, &numRead, NULL);
	else if (m_niPortInfo.getDataSize() == CMX_UINT_16) error = DAQmxReadDigitalU16(m_Handle, 1, 0.001, DAQmx_Val_GroupByChannel, &pd.ui16, 1, &numRead, NULL);
	else if (m_niPortInfo.getDataSize() == CMX_UINT_32) error = DAQmxReadDigitalU32(m_Handle, 1, 0.001, DAQmx_Val_GroupByChannel, &pd.ui32, 1, &numRead, NULL);
	else return false;


	unsigned long l_readData = 0;
	if (error) setMxErrorStr(error);
	else {
		if (m_negativeLogic) l_readData = ~pd.ul; // invert
		else l_readData = pd.ul;
		l_readData &= m_niPortInfo.getPortMask();
		l_readData = m_niPortInfo.getPortData(l_readData);
	}

	if (armed(l_readData, (mask & m_mask))) triggered(l_readData, (mask & m_mask));
	data = l_readData;

	return (error ? false : true);
}

bool CmxTaskNode::doOutput(unsigned long data, unsigned long dataSize)
{
	if (!m_Handle) {
		if (!createLineHandle()) return false;
	}


	int32 written = 0;
	int error = 0;

	if (m_negativeLogic) data = (~data & m_mask); // invert
	data = m_niPortInfo.getLinesMask(data); // Let the port swizle.


	if      (m_niPortInfo.getDataSize() == CMX_UINT_8) {
		//		memset(m_writeData.ui8, data, dataSize);
		m_writeData.ui8 = (uInt8) data;
		error = DAQmxWriteDigitalU8(m_Handle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &m_writeData.ui8, &written, NULL);
	}
	else if (m_niPortInfo.getDataSize() == CMX_UINT_16) {
		//		for (unsigned long idx = 0; idx < dataSize; idx++) m_writeData.ui16[idx] = (uInt16) data;
		m_writeData.ui16 = (uInt16) data;
		error = DAQmxWriteDigitalU16(m_Handle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &m_writeData.ui16, &written, NULL);
	}
	else if (m_niPortInfo.getDataSize() == CMX_UINT_32) {
		//		for (unsigned long idx = 0; idx < dataSize; idx++) m_writeData.ui32[idx] = (uInt32) data;
		m_writeData.ui32 = data;
		error = DAQmxWriteDigitalU32(m_Handle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &m_writeData.ui32, &written, NULL);
	}
	else return false;


	if (error) {
		setMxErrorStr(error);
		return false;
	}

	return ((unsigned long)written == dataSize ? true : false);
}

bool CmxTaskNode::scanDouble(const std::string& inStr, double& dVal)
{
	// Check the first char:

	size_t loc = inStr.find_first_of("0123456789.+-");
	if (loc != 0) return false; // not a number.

	loc = inStr.find_first_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ");
	std::string val("0.0"), scale("");
	if (loc != std::string::npos) {
		val = inStr.substr(0, loc);
		scale = inStr.substr(loc);
	}
	else val = inStr;
	dVal = 0.0;
	sscanf(val.c_str(), "%lf", &dVal);

	if (scale.length() > 0) {
		if      (scale[0] == 'm') dVal *= 1.0e-3;
		else if (scale[0] == 'u') dVal *= 1.0e-6;
		else if (scale[0] == 'n') dVal *= 1.0e-9;
		else if (scale[0] == 'p') dVal *= 1.0e-12;
		else if (scale[0] == 'f') dVal *= 1.0e-15;
	}

	return true;
}

bool CmxTaskNode::shutdownTask(void)
{
	if (m_Handle == 0) return true;
	DAQmxRegisterDoneEvent(m_Handle, 0, NULL, NULL);

	DAQmxStopTask(m_Handle);
	DAQmxClearTask(m_Handle); // Will stop if running
	// res + is warning, res - is error, 0 is success, will check later.
	m_Handle = 0;
	return true;
}
const std::string& portType(mxDataSizes ds, std::string& buffer)
{
	if (ds == CMX_UINT_8) buffer = "uInt8";
	else if (ds == CMX_UINT_16)  buffer = "uInt16";
	else if (ds == CMX_UINT_32)  buffer = "uInt32";
	else buffer = "UNKNOWN PORT TYPE";

	return buffer;
}


bool CmxTaskNode::showAll(std::ostream& os, const std::string& indent)
{
	std::string strBuf("");

	os << indent << "AccessID    : " << m_accessID << std::endl;
	os << indent << "NI Dev      : " << m_niPortInfo.device() << std::endl;
	os << indent << "NI Lines    : [" << portType(m_niPortInfo.getDataSize(), strBuf) << "] " << m_niPortInfo.niString() << std::endl;
	os << indent << "Mask        : 0x" << std::hex << m_niPortInfo.getPortMask() << std::dec << std::endl;
	os << indent << "Logic       : " << (m_negativeLogic ? "Negative" : "Positive") << std::endl;
	os << indent << "Direction   : " << (m_isInput ? "input" : "output") << std::endl;
	os << indent << "Delay/Pulse : " << m_delay << " [" << m_pulseWidth << "]" << std::endl;
	os << indent << "Have Task   : " << (m_Handle == 0 ? "false" : "true") << std::endl;
	os << indent << "Error Str   : " << m_error << std::endl;

	os << std::endl;
	return true;
}

//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////

CmxWriter::CmxWriter()
{
	try {m_nodeList.clear(); } catch (...) {}
	m_lastNodeEntry = NULL;
}

CmxWriter::CmxWriter(CmxTaskNode *lines, unsigned long mask)
{
	try {m_nodeList.clear(); } catch (...) {}
	m_lastNodeEntry = NULL;

	m_nodeList.push_back(CmxWriterNode(lines, mask));
	m_lastNodeEntry = m_nodeList.back().getPtr();
}

CmxWriter::~CmxWriter()
{
	//	std::list<CmxWriterNode *>::iterator iter;
	//	for (iter = m_nodeList.begin(); iter != m_nodeList.end(); iter++) {
	//		try {
	//			delete ((CmxWriterNode *)iter);
	//		} catch (...) {}
	//	}
	try {m_nodeList.clear(); } catch (...) {}
	m_lastNodeEntry = NULL;
}


bool CmxWriter::updateMultiLink(unsigned long& maxWidth)
{
	// Need to isure that if there are multi links, that the last in the list is the owner of the multilink.

	std::list<CmxWriterNode>::iterator iter; //, iter2, mlOwner, mlLast;
//	std::map<CmxTaskNode *, bool> testedLines;
//	CmxTaskNode *mlOwnerLines;
	unsigned long ul = 0;
	for (iter = m_nodeList.begin(); iter != m_nodeList.end(); iter++) {
		iter->setSize(1);
		if ((ul = (iter->getLines()->getPulseWidth() + iter->getLines()->getDelay() )) > maxWidth) maxWidth = ul;
#if 0
		if (iter->isMultiLink() && iter->ownMultiLink()) {
			mlOwner = iter;
			mlOwnerLines = iter->getLines();
			if (testedLines.find(mlOwnerLines) == testedLines.end()) {
				testedLines[mlOwnerLines] = true;
				iter2 = iter;
				iter2++;
				mlLast = m_nodeList.end();
				for (; iter2 != m_nodeList.end(); iter2++) {
					if (iter2->isMultiLink() && (mlOwnerLines == iter->getLines())) mlLast = iter2;
				}
				if (mlLast != m_nodeList.end()) {
					// we make the last element the owner.
					mlOwner->passOwnership(mlLast->getPtr());
				}
			}
		}
#endif
	}
	return true;
}



bool CmxWriter::insert(CmxTaskNode *lines, unsigned long mask, bool toFront)
{
	// first check if it alredy exists.
	CmxWriterNode *l_ml = NULL;
	std::list<CmxWriterNode>::iterator iter;
	for (iter = m_nodeList.begin(); ((l_ml == NULL) && (iter !=  m_nodeList.end())); iter++) {
		if (lines == iter->getLines()) {
			// add multi link reference.
			l_ml = iter->PrepMultiLink();
		}
	}

	if (!toFront) {
		m_nodeList.push_back(CmxWriterNode(lines, mask, l_ml));
		m_lastNodeEntry = m_nodeList.back().getPtr();

	}
	else {
		m_nodeList.push_front(CmxWriterNode(lines, mask, l_ml));
		m_lastNodeEntry = m_nodeList.front().getPtr();
	}
	return false;
}


bool CmxWriter::write(void)
{
	bool ok = true;
	std::list<CmxWriterNode>::iterator iter;
	try {
		for (iter = m_nodeList.begin(); iter !=  m_nodeList.end(); iter++) if (ok) ok = iter->write();
	} catch (...) { ok = false; }
	return ok;
}


bool CmxWriter::write(unsigned long  data)
{
	bool ok = true;
	std::list<CmxWriterNode>::iterator iter;
	try {
		for (iter = m_nodeList.begin(); iter !=  m_nodeList.end(); iter++) if (ok) ok = iter->write();
	} catch (...) { ok = false; }
	return ok;
}


//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////


CmxWriterNode::CmxWriterNode()
{
	m_lines = NULL;
	m_ownMultiLink = false;
	m_value = 0;
	m_mask = 0x01;
	m_dataPoints = 0;
}

CmxWriterNode::CmxWriterNode(CmxTaskNode *lines, unsigned long mask, CmxWriterNode *mlNode)
{
	m_multiLink = mlNode;
	m_ownMultiLink = false;
	m_value = 0;
	m_mask = mask;

	try {
		if (m_multiLink != NULL) {
			m_lines = NULL;
			m_multiLink->m_mask |= m_mask;
			m_dataPoints = 0;
		}
		else {
			m_dataPoints = 1;
			m_lines = lines;
		}
	} catch (...) { throw (false); }
}

CmxWriterNode *CmxWriterNode::PrepMultiLink(void)
{
	if (m_multiLink != NULL) return m_multiLink; // dont care about ownership.

	m_multiLink = new CmxWriterNode(m_lines, m_mask, NULL);
	if (m_multiLink) {
		m_lines = NULL; // We passed it down
		m_ownMultiLink = true; // We must delete this one.
	}
	return m_multiLink;
}

CmxWriterNode::~CmxWriterNode()
{
	if (m_ownMultiLink) delete m_multiLink;
}

bool CmxWriterNode::setSize(unsigned long points)
{
	if (!points) return false;
	if (m_multiLink) return m_multiLink->setSize(points);

	m_dataPoints = points;

	m_value = 0;

	return true;
}


bool CmxWriterNode::setData(unsigned long data)
{
	data &= m_mask; // Mask to the top node first.
	CmxWriterNode *whichNode = this;

	if (m_multiLink) whichNode = m_multiLink;

	return whichNode->updateData(data, m_mask);
}

bool CmxWriterNode::updateData(unsigned long data, unsigned long mask)
{
	m_value |= (data & m_mask);

	return true;
}

bool CmxWriterNode::write(void)
{
	CmxWriterNode *whichNode = this;
	if (!m_lines) {
		if (!m_multiLink) return false;
		if (!m_ownMultiLink) return true;
		whichNode = m_multiLink;
	}

	return whichNode->writeNodeLines();
}

bool CmxWriterNode::writeNodeLines(void)
{
	bool ok = true;
	try {
		//		ok = m_lines->doOutput(m_value,  m_dataPoints);
		ok = m_lines->doOutput(m_value,  1); // Using writeFirst & writeNext logic now.
	}
	catch (...) { ok = false; }

	m_value = 0;

	return ok;
}

bool CmxWriterNode::write(unsigned long data)
{
	bool ok = setData(data);
	if (ok) ok = write();
	return ok;
}


