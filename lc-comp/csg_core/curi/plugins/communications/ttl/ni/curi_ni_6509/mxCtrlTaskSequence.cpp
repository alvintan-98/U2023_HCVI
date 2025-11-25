#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>

#include <string>
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>
#include "mxCtrlTask.h"

#ifdef DEBUG
#include <iostream>
#endif

using namespace curi::plugins::helperApps;

#include "curi_utils_lock.h"
curi::utilities::CmutexCtrl& GetReadAccess();

void CmxTaskSequence::commonInit(void)
{
	try {m_timeWriteMap.clear(); } catch (...) {}

	m_writeDataPosition = 0;
	m_dataLoc = 0;
	m_ctrlLoc = 0;
	m_isInput = true;
	m_isCtrl = false;
	m_useCtrl = false;
	m_usingChangeDetect = false;
	m_sequence = false;
	m_serialize = false;
	m_singleHex = false;
	m_dataMask = (uint32_t) -1;
	m_ctrlMask = (uint32_t) -1;
	m_sequenceList.clear();
	m_dataLines = NULL;
	m_ctrlLines = NULL;
	m_readData = 0;
	m_haveReadData = false;
	m_asyncLatches = false;
	m_pulseRead = 0;

	if (m_timeWriteMarks.size()) m_timeWriteMarks.clear();
}

bool CmxTaskSequence::reorderLines(const std::string& dev, Str2Str& lineSettings)
{
	// Check if the card allows re-order, only the DIO-24/96 have the logic for hardware handshake.
	std::string l_dev = dev;

	char buffer[4096];
	memset(buffer, 0, sizeof(buffer));

	if (l_dev.length() < 1) {
		if (DAQmxGetSysDevNames(buffer, sizeof(buffer)) == 0) {
			if (strlen(buffer) > 0) {
				l_dev = buffer;
			}
			else return false;
		}
		else return false;
	}

	bool l_doReorder = false;

	if (DAQmxGetDevProductType(l_dev.c_str(), buffer, sizeof(buffer)) == 0) {
		if (strlen(buffer) > 0) {
			if (_STRNICMP_("PCI-DIO-96", buffer) == 0) l_doReorder = true;
			else if (_STRNICMP_("PCI-DIO-24", buffer) == 0) l_doReorder = true;
		}
	}

	if (!l_doReorder) return false;

	// Correct card and device, so lets finally do the checks.

	Str2Str l_reorderCheck;

	Str2Str::iterator strIter;

	std::string l_check;
	for (strIter = lineSettings.begin(); strIter != lineSettings.end(); strIter++) {
		l_check = strIter->second;
		std::transform(l_check.begin(), l_check.end(), l_check.begin(), tolower);
		std::replace(l_check.begin(), l_check.end(), ',', ' ');
		// The check is very simple, when the new driver is brought online, it can be more comprehesive
		if ((l_check.find("input") != std::string::npos)
			&& (l_check.find("pulse") != std::string::npos)
			&& (l_check.find("port") != std::string::npos)
			&& (l_check.find("negative") != std::string::npos)
			&& (l_check.find("line") != std::string::npos)) l_reorderCheck[strIter->first] = l_check;
	}

	if (l_reorderCheck.size() < 1) return false;

	Str2Str l_allowsReorder;
	l_allowsReorder["port2/line2"] = "1";
	l_allowsReorder["port2/line4"] = "1";
	l_allowsReorder["port5/line2"] = "1";
	l_allowsReorder["port5/line4"] = "1";
	l_allowsReorder["port8/line2"] = "1";
	l_allowsReorder["port8/line4"] = "1";
	l_allowsReorder["port11/line2"] = "1";
	l_allowsReorder["port11/line4"] = "1";


	Str2Str l_reorderedData;
	bool l_didReorder = true;
	uint32_t l_reorderReader = 1;
	for (strIter = l_reorderCheck.begin(); strIter != l_reorderCheck.end(); strIter++) {
		// find out how many port/line entries first.
		size_t l_startPorts = strIter->second.find_first_of("[");
		if (l_startPorts == std::string::npos) continue;
		size_t l_endPorts = strIter->second.find_first_of("]", l_startPorts);
		if (l_endPorts == std::string::npos) continue;
		std::istringstream l_portData(strIter->second.substr(l_startPorts+1, l_endPorts - l_startPorts -1));
		std::vector<std::string> l_ports;
		while (!l_portData.eof()) {
			std::string l_str;
			l_portData >> l_str;
			l_ports.push_back(l_str);
		}
		if (l_ports.size() == 0) continue;
		std::string l_newSequence("READ [");
		uint32_t l_mask = 0x01;
		l_mask <<= (l_ports.size() -1);
		for (unsigned idx = 0; idx < l_ports.size(); idx++) {
			std::string l_test = l_ports[idx];
			if (_STRNICMP_("dev", l_test.c_str()) == 0) {
				size_t l_st = l_test.find_first_of("/");
				if (l_st == std::string::npos) { l_didReorder = false; continue; }
				l_test = l_test.substr(l_st+1);
			}
			if (l_allowsReorder.find(l_test) == l_allowsReorder.end())  { l_didReorder = false; continue; }
			// Add to reorder list
			char buf[256];
			char bufReorder[256];
			memset(buf, 0, sizeof(buf));
			memset(bufReorder, 0, sizeof(bufReorder));
			sprintf(buf, "I__REORDER_READER_%d", l_reorderReader);
			l_reorderReader++;
			sprintf(bufReorder, "input [%s] negative handshake:0x%d", l_ports[idx].c_str(), l_mask);
			l_mask >>= 1;
			l_reorderedData[buf] = bufReorder;
			l_newSequence += buf;
			if (idx+1 != l_ports.size()) l_newSequence += ", ";
		}
		l_newSequence += "] SINGLE_HEX";
		strIter->second = l_newSequence;
	}

	if (l_didReorder) {
		for (strIter = l_reorderCheck.begin(); strIter != l_reorderCheck.end(); strIter++) {
			Str2Str::iterator findLine = lineSettings.find(strIter->first);
			if (findLine != lineSettings.end()) findLine->second = strIter->second;
		}
		for (strIter = l_reorderedData.begin(); strIter != l_reorderedData.end(); strIter++) {
			lineSettings[strIter->first] = strIter->second;
		}

	}


	return l_didReorder;

}


bool CmxTaskSequence::updateSequence(const std::string& accessID, std::map<std::string, CmxTaskSequence *, std::less<std::string> >& globalSequences , Str2CmxTaskNodePtr& globalTasks, const std::string& dioType, std::istream& settings, Str2Str& globalSettings, bool isChangeDetectCard)
{

	// Check if the sequence is already in the list.

	CmxTaskSequence *seqPtr = NULL;
	std::map<std::string, CmxTaskSequence *, std::less<std::string> >::iterator iter = globalSequences.find(accessID);
	if (iter == globalSequences.end()) {
		seqPtr = new CmxTaskSequence(accessID);
		if (seqPtr == NULL) return false;
		globalSequences[accessID] = seqPtr;
	}
	else seqPtr = iter->second;


	return seqPtr->updateSequenceEntry(globalSequences, globalTasks, dioType, settings, globalSettings, isChangeDetectCard);
}

bool CmxTaskSequence::updateSequenceEntry(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& globalSequences , Str2CmxTaskNodePtr& globalTasks, const std::string& dioType, std::istream& settings, Str2Str& globalSettings, bool isChangeDetectCard)
{
	m_usingChangeDetect = false;
	if      (dioType.compare("input") == 0)  { m_isInput = true; }
	else if (dioType.compare("input_ctrl") == 0) { m_isInput = true; m_isCtrl = true; }
	else if (dioType.compare("input") == 0) { m_isInput = true; }
	else if (dioType.compare("output") == 0) { m_isInput = false; }
	else if (dioType.compare("read") == 0)   { m_isInput = true; m_sequence = true; }
	else if (dioType.compare("write") == 0)  { m_isInput = false; m_sequence = true; }
	else return false;


	// Setup the sream read termninations:
	std::vector<std::string> l_dataSettings;
	std::vector<std::string> l_ctrlSettings;

	while (!settings.eof()) {
		std::string l_str;
		settings >> l_str;
		if (m_isInput && (_STRNICMP_("ASYNC", l_str.c_str()) == 0)) m_asyncLatches = true;
		else if (m_isInput && (_STRNICMP_("SINGLE_HEX", l_str.c_str()) == 0)) m_singleHex = true;
		else if (!m_isInput && m_sequence && (_STRNICMP_("SERIAL", l_str.c_str()) == 0)) m_serialize = true;
		else {

			if(l_str.length() > 0) {
				if (l_str[0] == '[') {
					size_t pos = std::string::npos;
					if ((pos = l_str.find(']')) != std::string::npos) 
						l_str = l_str.substr(1, (pos-1));
					else { // May have spaces
						char l_grp[4096];
						settings.getline(l_grp, sizeof(l_grp), ']');
						l_str += l_grp;
						l_str = l_str.substr(1, std::string::npos);
					}
				}

				if (_STRNICMP_("CTRL", l_str.c_str()) == 0) 
					m_useCtrl = true;
				else {
					if (m_useCtrl) 
						l_ctrlSettings.push_back(l_str);
					else           
						l_dataSettings.push_back(l_str);
				}
			}
		}
	}

	if (l_dataSettings.size() < 1) return false;

	// This is the reader, so parse the rest of the string.

	// look at first component

	// Check if the group already exists before doing a new

	if (!m_sequence) {
		bool l_createdLines = false;
		bool ignore = false;
		bool ok = updateSeqenceTask(m_accessID, false, globalTasks, globalSettings, m_isInput, l_dataSettings, l_createdLines, isChangeDetectCard);
		if (ok && m_useCtrl) {
			ok = updateSeqenceTask(m_accessID, true, globalTasks, globalSettings, m_isInput, l_ctrlSettings, ignore, isChangeDetectCard);
			if (!ok) errorCleanup(l_createdLines, globalTasks);
		}

	}
	else { // Sequence control
		bool breakout = false;
		size_t pos = 0;
		Str2CmxTaskSequencePtr::iterator seqIter;
		while (!breakout) {
			size_t curPos = l_dataSettings[0].find_first_of(",;:", pos);
			if (curPos == std::string::npos) { breakout = true; curPos = l_dataSettings[0].length(); }

			std::string lookup = l_dataSettings[0].substr(pos, (curPos - pos));
			seqIter = globalSequences.find(lookup);
			if (seqIter != globalSequences.end()) m_sequenceList.push_back(seqIter->second);
			else { // Create a holder location
				CmxTaskSequence* ptr = new CmxTaskSequence(lookup); // Will get filled in later.
				if (ptr == NULL) return false;
				globalSequences[lookup] = ptr;
				m_sequenceList.push_back(ptr);
			}

			pos = curPos+1;
			while ((pos < l_dataSettings[0].length()) && ((l_dataSettings[0][pos] == ' ') || (l_dataSettings[0][pos] == '\t'))) pos++;
			if (pos >= l_dataSettings[0].length()) breakout = true;
		}

	}

	return true;
}


bool CmxTaskSequence::updateSeqenceTask(const std::string& accessID, bool ctrl, Str2CmxTaskNodePtr& globalTasks, Str2Str& globalSettings, bool isInput, std::vector<std::string>& lineSettings, bool& createdLines, bool isChangeDetectCard)
{
	createdLines = false;
	CmxTaskNode *lines = NULL;
	// check if new setup or group refernce.
	Str2CmxTaskNodePtr::iterator iter = globalTasks.end();
	bool l_grp = false;
	if ((_STRNICMP_("port", lineSettings[0].c_str()) != 0) &&
		(_STRNICMP_("dev", lineSettings[0].c_str()) != 0)) l_grp = true;

	if (!l_grp) { // New task line setup.
		// look into the task list first.
		if ((iter = globalTasks.find(accessID)) != globalTasks.end()) {
			lines = iter->second;
			lines->setLineData(isInput, lineSettings, globalSettings, isChangeDetectCard);  // Was created as a group, need to set data.
		} else {
			lines = new CmxTaskNode(accessID);
			if (!lines) return false;
			lines->setLineData(isInput, lineSettings, globalSettings, isChangeDetectCard);
			globalTasks[accessID] = lines;
			createdLines = true;
		}
	}
	else { // is a group, need to do a double check.
		// check for : to indicate mask.
		std::string lookup = lineSettings[0];
		size_t pos = lookup.find(":");
		if (pos != std::string::npos)  {
			uint32_t mask = (uint32_t) -1;
			sscanf(lookup.substr(pos+1).c_str(), "%x", &mask);
			if (ctrl) m_ctrlMask = mask;
			else      m_dataMask = mask;
			lookup = lookup.substr(0, pos);
		}
		iter = globalTasks.find(lookup);
		if (iter != globalTasks.end()) lines = iter->second;
		else {
			lines = new CmxTaskNode(lookup); // Create a local group that can be filled in later.
			if (!lines) return false;
			globalTasks[lookup] = lines;
			createdLines = true;
		}
	}

	if (lines != NULL) {
		if (ctrl) m_ctrlLines = lines;
		else      m_dataLines = lines;
	}

	return true;
}






void CmxTaskSequence::errorCleanup(bool createdLines, Str2CmxTaskNodePtr& taskList)
{
	if (createdLines) {
		Str2CmxTaskNodePtr::iterator iter = taskList.find(m_accessID);
		if (iter != taskList.end()) delete iter->second;
		taskList.erase(iter);
		m_dataLines = NULL;
	}
	throw (false);
}

CmxTaskSequence::~CmxTaskSequence()
{
	m_accessID.erase();
	try { m_sequenceList.clear(); } catch (...) {}
	std::map<uint32_t, CmxWriter *>::iterator iter;
	for (iter = m_timeWriteMap.begin(); iter != m_timeWriteMap.end(); iter++) {
		try { delete iter->second; } catch (...) {}
	}
	try {m_timeWriteMap.clear(); } catch (...) {}

}

bool CmxTaskSequence::showAll(std::ostream& os, const std::string& indent)
{
	std::string nextIndent = indent + std::string("    ");
	os << indent << "AccessID  : " << m_accessID << std::endl;
	if (m_sequence) {
		os << indent << "[Sequence List]" << std::endl;
		for (size_t idx = 0; idx < m_sequenceList.size(); idx++) {
			if (m_sequenceList[idx] != NULL) m_sequenceList[idx]->showAll(os, nextIndent);
		}
	}
	else {
		os << indent << "Direction : " << (m_isInput ? "input" : "output") << std::endl;
		os << indent << "Data Mask : 0x" << std::hex << static_cast<unsigned int>(m_dataMask) << std::dec << std::endl;
		os << indent << "Ctrl Mask : 0x" << std::hex << static_cast<unsigned int>(m_ctrlMask) << std::dec << std::endl;
		if (m_dataLines != NULL) {
			os << indent << "[Data Lines]" << std::endl;
			m_dataLines->showAll(os, nextIndent);
		}
		if (m_useCtrl && (m_ctrlLines != NULL)) {
			os << indent << "[Ctrl Lines]" << std::endl;
			m_ctrlLines->showAll(os, nextIndent);
		}

	}

	os << std::endl;
	return true;
}


bool CmxTaskSequence::read(std::ostream& readData, bool clear)
{
    //	curi::utilities::EntryLock<curi::utilities::CmutexCtrl> localLock(GetReadAccess());
	if (!m_isInput) return false; // not a reader sequence
	bool ok = false;

	if (!m_sequence) {
		ok = true;
		if (!clear) readData << "0x" << std::hex << static_cast<unsigned int>(m_haveReadData ? m_readData : 0) << std::dec << std::endl;
		if (m_useCtrl) m_ctrlLines->clearTriggers(m_ctrlMask);
		m_dataLines->clearTriggers((m_asyncLatches ? m_readData : m_dataMask));
		m_readData = 0;
		m_haveReadData = false;
	}
	else {
		ok = true;
		try {
			std::stringstream l_os;
			for (size_t idx = 0; idx < m_sequenceList.size(); idx++) if (ok) ok = m_sequenceList[idx]->read((m_singleHex ? l_os : readData), clear);
			if (!clear && m_singleHex) {
				uint32_t l_single = 0;
				std::string look = l_os.str();
				while (!l_os.eof()) {
					uint32_t l_val = 0;
					std::string l_str("");
					l_os >> l_str;
					sscanf(l_str.c_str(), "%x", &l_val);
					l_single |= l_val;
				}
				readData << "0x" << std::hex << static_cast<unsigned int>(l_single) << std::dec;
			}
		} catch (...) { ok = false; }
	}
	return ok;
}

bool CmxTaskSequence::readPoll(bool changeDetectTrigger)
{
        curi::utilities::EntryLock<curi::utilities::CmutexCtrl> localLock(GetReadAccess());
	if (!m_isInput) return false; // not a reader sequence
	if (m_isCtrl) return true; // Do not do a scan on a control signal unless specified.
	bool ok = true;

	if (!m_sequence) {
		uint32_t l_data = 0;
		ok = m_dataLines->doInput(l_data, m_dataMask, changeDetectTrigger, m_ctrlLines, m_ctrlMask);

		if (ok) {
			if (m_dataLines->setReadToLevel()) {
				m_readData = l_data;
				m_haveReadData = true;
			}
			else if (l_data) {
				if (!m_haveReadData || m_asyncLatches || changeDetectTrigger) {
					m_readData |= l_data; // To allow async reads. ASYNC logic to move down into doInput.
					m_haveReadData = true;
				}
			}
		}
	}
	else {
		try {
//			for (size_t idx = 0; idx < m_sequenceList.size(); idx++) if (ok) ok = m_sequenceList[idx]->readPoll();
		} catch (...) { ok = false; }
	}

	// if (changeDetectTrigger) fprintf(stderr, "readPoll: m_readData:0x%x m_haveReadData:%d\n", m_readData, m_haveReadData);

	return ok;
}

bool CmxTaskSequence::prepWrite(const std::string& input)
{
    //	curi::utilities::EntryLock<curi::utilities::CmutexCtrl> localLock(GetReadAccess());
	if (m_isInput) return false; // not a writer sequence

	if (m_writeDataPosition != m_timeWriteMarks.size()) { // need to do some buffering later.
		return false;
	}
	uint32_t l_data = 0x00;

	if (!m_sequence) {
		sscanf(input.c_str(), "%x", &l_data);
		m_dataLoc->setData(l_data);
		if (m_useCtrl) m_ctrlLoc->setData((uint32_t) -1);
	}
	else { // Do for sequences
		std::istringstream l_is(input);
		uint32_t idx = 0;
		std::string l_str("");
		while (!l_is.eof()) {
			l_is >> l_str;
			size_t sitePos = l_str.find_first_of(",;:", 0);
			if (sitePos != std::string::npos) {
				sscanf(l_str.substr(0, sitePos).c_str(), "%d", &idx);
				sscanf(l_str.substr(sitePos+1).c_str(), "%x", &l_data);
			}
			else sscanf(l_str.c_str(), "%x", &l_data);
			if (idx < m_sequenceList.size()) {
			    m_sequenceList[idx]->m_dataLoc->setData(l_data);
			    if (m_sequenceList[idx]->m_useCtrl) m_sequenceList[idx]->m_ctrlLoc->setData((uint32_t) -1);
			}
			idx++;
		}
	}


	m_writeDataPosition = 0;
	return  ((m_writeDataPosition == m_timeWriteMarks.size()) ? true : false);
}

bool CmxTaskSequence::writeNext(cmos_PrecisionTimer& timeMarker, double& pollTime)
{
	if (m_writeDataPosition == 0) timeMarker.reStart();
	else if (m_writeDataPosition >= m_timeWriteMarks.size()) return false;
	timeMarker.mark();
	uint32_t dt = (timeMarker.getRunTime().tv_sec*1000000) + timeMarker.getRunTime().tv_usec;

	if (dt >= m_timeWriteMarks[m_writeDataPosition].first) {
	    // fprintf(stderr, "dt:%d m_timeWriteMarks[%d]:%d\n", dt, m_writeDataPosition, m_timeWriteMarks[m_writeDataPosition].first);
		m_timeWriteMarks[m_writeDataPosition].second->write();
		m_writeDataPosition++;
                timeMarker.reStart(); // marks are every entry, need to restart once we have an event
	}
	else {
		double diff = dt * 1.0e-6; // Get the difference
		if (pollTime > diff) pollTime = diff; // Reduce polling to allow closer edge.
	}
	// True if data write complete, else false.
	return  ((m_writeDataPosition >= m_timeWriteMarks.size()) ? true : false);
}
bool CmxTaskSequence::reorderSequences(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& seq, Str2CmxTaskNodePtr& globalTasks)
{
	bool ok = true;

	std::map<std::string, CmxTaskSequence *, std::less<std::string> >::iterator seqIter;
	std::vector< std::string > l_testReorg;
	std::vector< std::string > l_allowReorg;

	try {
		for (seqIter = seq.begin(); ok && (seqIter != seq.end()); seqIter++) {
			if (seqIter->second->isInput() && seqIter->second->usePulse()) l_testReorg.push_back(seqIter->first);

		}
	} catch (...) { ok = false; }


	if (l_testReorg.size() < 1) return ok; // No pulse inputs, early abort.


	Str2CmxTaskNodePtr::iterator taskIter;
	std::vector< std::vector< std::string > > l_portInUse;

	try {
		l_portInUse.resize(12);
		//	for (size_t idx = 0; idx < l_portInUse.size(); idx++) l_portInUse[idx] = false;

		for (taskIter = globalTasks.begin(); taskIter != globalTasks.end(); taskIter++) {
			const std::map<uint32_t, uint32_t >& l_taskPorts = taskIter->second->getPortsInUse();
			std::map<uint32_t, uint32_t >::const_iterator l_portIter;
			for (l_portIter = l_taskPorts.begin(); l_portIter != l_taskPorts.end(); l_portIter++) l_portInUse[l_portIter->first].push_back(taskIter->first);
		}
	} catch (...) { ok = false; }

	size_t idx;

	for (idx = 0; idx < l_testReorg.size(); idx++) {
		seqIter = seq.find(l_testReorg[idx]);
		if (seqIter != seq.end()) { // Sanity check, should never happen that it is seq.end()
			bool breakout = false;

			std::map<uint32_t, uint32_t >::const_iterator l_portIter;

			if (seqIter->second->m_useCtrl) {
				const std::map<uint32_t, uint32_t >& l_taskPorts = seqIter->second->m_ctrlLines->getPortsInUse();
				// Input handshake lines are bit 2 & 4, make sure no other lines are set.
				for (l_portIter = l_taskPorts.begin(); l_portIter != l_taskPorts.end(); l_portIter++) {
					if (l_portIter->second & 0xEB) breakout = true; // Lines other than handshaking are active, re-org not allowed.
					if (l_portIter->second & 0x04) { // Test p-1 port
						uint32_t tp = l_portIter->first-1;
						if (l_portInUse[tp].size() > 0) {
							// Check if it is our port first
							bool iUse = false;
							for (size_t piu = 0; piu < l_portInUse[tp].size(); piu++) {
								if (l_portInUse[tp][piu].compare(l_testReorg[idx]) == 0) iUse = true;
							}
							// for (size_t pChk = 0; pChk < l_portInUse[(l_portIter->first)-1].
							if (!iUse) breakout = true; // port needed to convert is in use
						}
					}
					if (l_portIter->second & 0x10) { // Test p-2 port
						uint32_t tp = l_portIter->first-2;
						if (l_portInUse[tp].size() > 0) {
							// Check if it is our port first
							bool iUse = false;
							for (size_t piu = 0; piu < l_portInUse[tp].size(); piu++) {
								if (l_portInUse[tp][piu].compare(l_testReorg[idx]) == 0) iUse = true;
							}
							// for (size_t pChk = 0; pChk < l_portInUse[(l_portIter->first)-1].
							if (!iUse) breakout = true; // port needed to convert is in use
						}
					}
				}
				if (!breakout) l_allowReorg.push_back(l_testReorg[idx]);
			}
			else { // Data line reorg
				if (!seqIter->second->m_dataLines) continue; // Sanity check.
				const std::map<uint32_t, uint32_t >& l_taskPorts = seqIter->second->m_dataLines->getPortsInUse();
				// Input handshake lines are bit 2 & 4, make sure no other lines are set.
				for (l_portIter = l_taskPorts.begin(); l_portIter != l_taskPorts.end(); l_portIter++) {
					if (l_portIter->second & 0xEB) breakout = true; // Lines other than handshaking are active, re-org not allowed.
					if (l_portIter->second & 0x04) { // Test p-1 port
						if (l_portInUse[(l_portIter->first)-1].size() > 0) breakout = true; // port needed to convert is in use
					}
					if (l_portIter->second & 0x10) { // Test p-2 port
						if (l_portInUse[(l_portIter->first)-2].size() > 0) breakout = true; // port needed to convert is in use
					}
				}
				if (!breakout) l_allowReorg.push_back(l_testReorg[idx]);
			}
		}
	}

	for (idx = 0; idx < l_allowReorg.size(); idx++) {

	}

	return ok;

}

bool CmxTaskSequence::prepSequenceTiming(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& seq, Str2CmxTaskNodePtr& globalTasks, double mpw)
{
	std::map<std::string, CmxTaskSequence *, std::less<std::string> >::iterator iter;

	bool ok = true;

	try {
		for (iter = seq.begin(); ok && (iter != seq.end()); iter++) {
			if (iter->second->m_isInput) ok = iter->second->prepReadTiming(mpw);
			else { if (ok) ok = iter->second->prepWriteTiming(); }
		}
	} catch (...) { ok = false; }

	return ok;
}

bool CmxTaskSequence::prepReadTiming(double mpw)
{
	if (NULL != m_dataLines) m_dataLines->setMinPulseWidthFilter(mpw);
	if (NULL != m_ctrlLines) { 
		m_ctrlMask &= m_ctrlLines->getMask(); 
		m_ctrlLines->setMinPulseWidthFilter(mpw);
	}
	return true;
}

bool CmxTaskSequence::prepWriteTiming(void)
{
	try { m_timeWriteMap.clear(); } catch (...) {}

	bool ok = prepWriteTimingMap(m_timeWriteMap);
	if (ok) ok = updateWriteTimingDelays(m_timeWriteMap);
        // After switching over to diff times for SPR 147320, the
        // check for write allowed changed from <map>.end() to
        // m_writeDataPosition at max size. The initialization
        // of the write sequence did not set this correctly.
        if (ok) m_writeDataPosition = m_timeWriteMap.size();

	return ok;
}

bool CmxTaskSequence::updateWriteTimingDelays(std::map<uint32_t, CmxWriter *>& timeMap)
{
	// The sequences are set without any data points set, so lets set that up.

	std::vector<uint32_t> diffTime;
	std::map<uint32_t, CmxWriter *>::iterator iter;

	//	diffTime.resize((timeMap.size() + 1));
	diffTime.resize(timeMap.size());

	if (m_timeWriteMarks.size()) m_timeWriteMarks.clear();

	m_timeWriteMarks.resize(timeMap.size());


	size_t idx = 0;
	uint32_t runTime = 0, maxTime = 0;
	for (iter = timeMap.begin(); iter != timeMap.end(); iter++, idx++) {
		iter->second->updateMultiLink(maxTime);
		diffTime[idx] = iter->first - runTime;
		m_timeWriteMarks[idx].first = diffTime[idx];
		m_timeWriteMarks[idx].second = iter->second;
		runTime += diffTime[idx];
	}
	// Put the final pulse width into the array now.

	//	if ((maxTime - runTime) > 0) diffTime[idx] = maxTime-runTime;
	//	else diffTime[idx] = 10;

	iter = timeMap.begin();
	for (idx = 1; idx < diffTime.size(); iter++, idx++) {
		iter->second->setSize(diffTime[idx]);
	}

	return true;
}

bool CmxTaskSequence::prepWriteTimingMap(std::map<uint32_t, CmxWriter *>& timeMap)
{
	bool ok = true;
	try {
		if (!m_sequence) {
			ok = addTiming(m_dataLines, true, m_dataMask, timeMap, &m_dataLoc);
			if (ok && m_useCtrl) ok = addTiming(m_ctrlLines, false, m_ctrlMask, timeMap, &m_ctrlLoc);
			// Convert this to a sequence for later use?
		}
		else {
			for (size_t idx = 0; idx < m_sequenceList.size(); idx++) m_sequenceList[idx]->prepWriteTimingMap(timeMap);
		}
	}catch (...) { ok = false; }

	return ok;
}

bool CmxTaskSequence::addTiming(CmxTaskNode * whichTask, bool isDataLine, uint32_t mask, std::map<uint32_t, CmxWriter *>& timeMap, CmxWriterNode **dataLocation)
{
	if (whichTask == NULL) return false;

	std::map<uint32_t, CmxWriter *>::iterator iter = timeMap.find(0);
	// Create the first point always.
	if (iter == timeMap.end()) timeMap[0] = new CmxWriter(whichTask, mask);
	else timeMap[0]->insert(whichTask, mask, isDataLine);

	if (!whichTask->pulseLogic()) {
		// Indentify this as a data point.
		*dataLocation = timeMap[0]->getLastNode();
		return true;
	}

	uint32_t loc = 0;

	if ((loc = whichTask->getDelay()) != 0) {
		iter = timeMap.find(loc);
		if (iter == timeMap.end()) timeMap[loc] = new CmxWriter(whichTask, mask);
		else timeMap[loc]->insert(whichTask, mask, isDataLine);
	}

	*dataLocation = timeMap[loc]->getLastNode();

	// now set the end data location.


	loc += whichTask->getPulseWidth();
	iter = timeMap.find(loc);
	if (iter == timeMap.end()) timeMap[loc] = new CmxWriter(whichTask, mask);
	else timeMap[loc]->insert(whichTask, mask, !isDataLine); // Control before data.

	return true;
}

bool CmxTaskSequence::usingChangeDetect(bool b)
{
	bool ok = true;
	if (!b) {
		if (NULL != m_ctrlLines) m_ctrlLines->disableChangeDetection();
		if (NULL != m_dataLines) m_dataLines->disableChangeDetection();
	}
	else {
		if (NULL != m_ctrlLines) {
			try { ok = m_ctrlLines->enableChangeDetection(CmxTaskSequence::onChangeDetection, (void *) this, m_ctrlMask); }
			catch (...) { ok = false; }
		}
		else if (NULL != m_dataLines) {
			try { ok = m_dataLines->enableChangeDetection(CmxTaskSequence::onChangeDetection, (void *) this, m_dataMask); }
			catch (...) { ok = false; }
		}
		else return false;
	}

	if (ok) m_usingChangeDetect = b;
	return m_usingChangeDetect; 
}

int32 CVICALLBACK CmxTaskSequence::onChangeDetection(TaskHandle taskHandle, int32 signalID, void *callbackData)
{
	CmxTaskSequence *l_data = (CmxTaskSequence *) callbackData;
	l_data->readPoll(true);

#ifdef USE_NI_DDK
#ifndef WINDOWS_CURI
	// Need to read all the contents out of the fifo.
	// No guarantee we will get called again from select
	// (if an interrupt occurs while we are out of the select we will miss it)
	// so do it now before we go back to select.
	bool validRead = true;
	while(validRead) {
	    validRead = l_data->readPoll(true);
	}
#endif
#endif

// Changing over interrupts to be fully handled in NI driver
// #if USE_NI_DDK
// 	int error = DAQmxStopTask(taskHandle);  // Stop extra interupts and allow reset of the change detect.
//         if (0 == error) error = DAQmxStartTask(taskHandle);
// #endif

	return 0;
}


bool CmxTaskSequence::startMonitor(void)
{
	if (!m_isInput) return false; // Can only monitor inputs.
#if 0
	if (m_sequence) {
		if (m_sequenceList.size() > 1) return false; // Only allowed to monitor single data/ctrl combos.
		else return m_sequenceList[0]->startMonitor();
	}

	// Start the tasks, if not already running.
	TaskHandle l_monitorHandle = 0;


	if (m_dataLines && m_ctrlLines) { // Merge tasks into one for easier read options.
		m_dataLines->mergeTask(m_ctrlLines);
	}

	if (!m_dataLines) return false;
	else {
		l_monitorHandle = m_dataLines->startTask();
		if (!l_monitorHandle) return false;
	}
	if (m_useCtrl) {
		if (!m_ctrlLines) return false;
		else {
			l_monitorHandle = m_ctrlLines->startTask();
			if (!l_monitorHandle) return false;
		}
	}

	if (!l_monitorHandle) return false;
#endif
#if 0
	int error = 0;

	std::string l_lines;
	if (m_useCtrl) l_lines = m_ctrlLines->getNiLines();
	else l_lines = m_dataLines->getNiLines();

	if (!error) error = DAQmxCfgChangeDetectionTiming(l_monitorHandle, l_lines.c_str(), l_lines.c_str(), DAQmx_Val_ContSamps, 1);
	if (!error) DAQmxRegisterSignalEvent(l_monitorHandle, DAQmx_Val_ChangeDetectionEvent, 0, CmxTaskSequence::onMonitorEvent, (void *) this);

	if (error) {
		m_dataLines->setMxErrorStr(error);
		return false;
	}
#endif

	// from here, we are in the data/ctrl section of the sequence.
	return true;
}

#if 0
int32 CVICALLBACK CmxTaskSequence::onMonitorEvent(TaskHandle taskHandle, int32 signalID, void *callbackData)
{
	// CmxTaskSequence *ptr = (CmxTaskSequence *) callbackData;
	return 0;
}
#endif

