#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_PrecisionTimer.h>

#include "mxController.h"
#include <NIDAQmx.h>
#include <iostream>
#include <algorithm>

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

curi::plugins::CmxEventManager::CmxEventManager()
{
	commonInit();
}

curi::plugins::CmxEventManager::~CmxEventManager()
{
}

void curi::plugins::CmxEventManager::commonInit(void)
{
	m_reader = NULL;
	m_writer = NULL;
	m_multiSequence = false;
}

bool curi::plugins::CmxEventManager::copyMe(CmxEventManager& lhs, const CmxEventManager& rhs)
{
	lhs.m_reader = rhs.m_reader;
	lhs.m_writer = rhs.m_writer;
	lhs.m_multiSequence = rhs.m_multiSequence;

	lhs.m_dataOptions.resize(rhs.m_dataOptions.size());
	lhs.m_ctrlOptions.resize(rhs.m_ctrlOptions.size());

	size_t idx;
	for (idx = 0; idx < lhs.m_dataOptions.size(); idx++) lhs.m_dataOptions[idx] = rhs.m_dataOptions[idx];
	for (idx = 0; idx < lhs.m_ctrlOptions.size(); idx++) lhs.m_ctrlOptions[idx] = rhs.m_ctrlOptions[idx];

	return true;
}

curi::plugins::CmxEventManager::CmxEventManager(const CmxEventManager& rhs)
{
	commonInit();
	copyMe(*this, rhs);
}

curi::plugins::CmxEventManager& curi::plugins::CmxEventManager::operator=(const curi::plugins::CmxEventManager& rhs)
{
	copyMe(*this, rhs);
	return *this;
}

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


bool curi::plugins::CmxTaskReader::doRead(const std::string& key, unsigned long& data, bool clearOnRead)
{
	std::cout << m_ID << " : Do Read : " << key << (clearOnRead ? " : Clear On Read" : "") << std::endl;
	data = 1;

	return true;
}

bool curi::plugins::CmxTaskReader::addLines(const std::string& key, std::vector<std::string> dataOptions, std::vector<std::string> ctrlOptions)
{
	std::cout << m_ID << " : Add Lines : " << key << std::endl;
	unsigned long idx = 0;
	for (idx = 0; idx < dataOptions.size(); idx++) {
		if (idx == 0 ) std::cout << "\tData Options:";
		std::cout << " : " << dataOptions[idx];
	}
	if (idx) std::cout << std::endl;

	for (idx = 0; idx < ctrlOptions.size(); idx++) {
		if (idx == 0 ) std::cout << "\tCTRL Options:";
		std::cout << " : " << ctrlOptions[idx];
	}
	if (idx) std::cout << std::endl;

	return true;
}

bool curi::plugins::CmxTaskReader::processLines(void)
{
	std::cout << m_ID << "Process Lines" << std::endl; 

	return true;
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

bool curi::plugins::CmxTaskWriter::prepWrite(const std::string& key, unsigned long data)
{
	std::cout << m_ID << " : Prep Write : " << key << " : 0x" << std::hex << data << std::dec << std::endl;
	return true;
}

bool curi::plugins::CmxTaskWriter::triggerWrite(void)
{
	std::cout << m_ID << " : Write Triggered" << std::endl;
	return true;
}

bool curi::plugins::CmxTaskWriter::addLines(const std::string& key, std::vector<std::string> dataOptions, std::vector<std::string> ctrlOptions)
{
	std::cout << m_ID << " : Add Lines : " << key << std::endl;
	unsigned long idx = 0;
	for (idx = 0; idx < dataOptions.size(); idx++) {
		if (idx == 0 ) std::cout << "\tData Options:";
		std::cout << " : " << dataOptions[idx];
	}
	if (idx) std::cout << std::endl;

	for (idx = 0; idx < ctrlOptions.size(); idx++) {
		if (idx == 0 ) std::cout << "\tCTRL Options:";
		std::cout << " : " << ctrlOptions[idx];
	}
	if (idx) std::cout << std::endl;

	return true;
}

bool curi::plugins::CmxTaskWriter::processLines(void)
{
	std::cout << m_ID << "Process Lines" << std::endl; 

	return true;
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


curi::plugins::CmxLineSequence::CmxLineSequence()
{
	m_manage = NULL;
	m_isInput = true;
	m_ignoreMe = false;
	m_useCtrl  = false;
	m_ctrlIsRef = true;
	m_dataIsRef = true;
	m_readClearsData = true;

	m_ctrlMask = (unsigned long) -1;
	m_dataMask = (unsigned long) -1;
	m_ctrlRef = "";
	m_dataRef = "";


	m_readData = NULL;
	m_readCtrl = NULL;
	m_writeData = NULL;
	m_writeCtrl = NULL;

	m_taskRead = NULL;
	m_taskWrite = NULL;


}

bool curi::plugins::CmxLineSequence::preProcessLines(std::vector<std::string>& lines, bool isData)
{
	if (!isData) {
		if (lines.size() > 0) m_useCtrl = true;
		else return false;
	}


	bool l_haveLines = false;

	for (size_t idx = 0; idx < lines.size(); idx++) {
		if (_STRNICMP_("dev", lines[idx].c_str()) == 0) l_haveLines = true;
		else if (_STRNICMP_("port", lines[idx].c_str()) == 0) l_haveLines = true;
	}

	if (l_haveLines) {
		if (isData) m_dataIsRef = false;
		else m_ctrlIsRef = false;
	}
	else { // Add the ref and mask, references must be the first entry
		size_t pos = lines[0].find_first_of(":");
		if (pos == std::string::npos) {
			if (isData) m_dataRef = lines[0];
			else        m_ctrlRef = lines[0];
		}
		else {
			if (isData) {
				m_dataRef = lines[0].substr(0, pos);
				sscanf(lines[0].substr(pos+1).c_str(), "%lx", &m_dataMask);
			}
			else {
				m_ctrlRef = lines[0].substr(0, pos);
				sscanf(lines[0].substr(pos+1).c_str(), "%lx", &m_ctrlMask);
			}
		}
	}

	return true;
}

bool curi::plugins::CmxLineSequence::readFrom(unsigned long& readData)
{
	if (!m_isInput) return false;

	if (m_ignoreMe) {
		readData = 0;
		return true;
	}

	if (NULL == m_taskRead) return false;

	return m_taskRead->doRead(m_manage->m_accessID, readData, m_readClearsData);
}

bool curi::plugins::CmxLineSequence::writeTo(unsigned long writeData, bool trigger)
{
	if (m_isInput) return false;
	if (m_ignoreMe) return true;

	if (NULL == m_taskWrite) return false;

	bool ok = m_taskWrite->prepWrite(m_manage->m_accessID, writeData);
	if (ok && trigger) ok = m_taskWrite->triggerWrite();

	return ok;
}

bool curi::plugins::CmxLineSequence::triggerWrite(void)
{
	if (m_isInput) return false;
	if (m_ignoreMe) return true;

	if (NULL == m_taskWrite) return false;
	
	return m_taskWrite->triggerWrite();

}

bool curi::plugins::CmxLineSequence::processLinks(curi::plugins::Str2pLineSequence& refTable)
{

	Str2pLineSequence::iterator refIter;
	Str2pLineSequence::iterator findRef;
	bool found = false;

	for (refIter = refTable.begin(); refIter != refTable.end(); refIter++) {
		if (!refIter->second->m_dataIsRef) {
			if (refIter->second->m_isInput) refIter->second->m_readData = refIter->second;
			else refIter->second->m_writeData = refIter->second;
		}
		else { // Find data reference
			std::string l_ref = refIter->first;
			found = false;
			while (!found) {
				findRef = refTable.find(l_ref);
				if (findRef->second->m_dataIsRef) l_ref = findRef->second->m_dataRef;
				else found = true;
			}
			if (found) {
				if (refIter->second->m_isInput) refIter->second->m_readData = findRef->second;
				else                            refIter->second->m_writeData = findRef->second;
			}
		}
		if (refIter->second->m_useCtrl) {
			if (!refIter->second->m_ctrlIsRef) {
				if (refIter->second->m_isInput) refIter->second->m_readCtrl = refIter->second;
				else refIter->second->m_writeCtrl = refIter->second;
			}
			else { // find ctrl reference
				std::string l_ref = refIter->first;
				bool lookForCtrl = true;
				found = false;
				while (!found) {
					findRef = refTable.find(l_ref);
					if (lookForCtrl) {
						if (!findRef->second->m_useCtrl) {
							lookForCtrl = false;
							if (findRef->second->m_dataIsRef) l_ref = findRef->second->m_dataRef;
							else                              found = true;
						}
						else {
							if (findRef->second->m_ctrlIsRef) l_ref = findRef->second->m_ctrlRef;
							else                              found = true;
						}
					}
					else { // Switched over to data lines
						if (findRef->second->m_dataIsRef) l_ref = findRef->second->m_dataRef;
						else                              found = true;
					}
				}
				if (found) {
					if (refIter->second->m_isInput) refIter->second->m_readCtrl = findRef->second;
					else                            refIter->second->m_writeCtrl = findRef->second;
				}
			}
		}
	}

// Lets do a scan now to see what happens:

	for (refIter = refTable.begin(); refIter != refTable.end(); refIter++) {
		std::cout << refIter->second->m_manage->m_accessID;
		if (!refIter->second->m_dataIsRef) {
			std::cout << " Data:";
			for (unsigned long idx = 0; idx < refIter->second->m_manage->m_dataOptions.size(); idx++) {
				std::cout << " " << refIter->second->m_manage->m_dataOptions[idx];
			}
		}
		if (!refIter->second->m_ctrlIsRef) {
			std::cout << " Ctrl:";
			for (unsigned long idx = 0; idx < refIter->second->m_manage->m_ctrlOptions.size(); idx++) {
				std::cout << " " << refIter->second->m_manage->m_ctrlOptions[idx];
			}
		}
		std::cout << std::endl;
	}

	return true;
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

void curi::plugins::CmxLineManager::commonInit(const std::string& device)
{
	m__errorCode = 0;
	m__errorStr = "";
	m_emptyStr = "";
	m_defaultDevice = device;
	m_productType = "";
	m_maxLines = 0;
	m_maxPorts = 0;
	m_supportHandshake = false;
	m_supportChangeDetect = true;


	char buffer[4096];
	memset(buffer, 0, sizeof(buffer));

	if (m_defaultDevice.length() < 1) {
		if (mxVerify(DAQmxGetSysDevNames(buffer, sizeof(buffer)))) {
			if (strlen(buffer) > 0) {
				m_defaultDevice = buffer;
				if (mxVerify(DAQmxGetDevProductType(m_defaultDevice.c_str(), buffer, sizeof(buffer)))) {
					if (strlen(buffer) > 0) m_productType = buffer;
				}
			}
		}
	}
	if (m_productType.compare("PCI-DIO-96") == 0) {
		m_maxLines = 96;
		m_supportHandshake = true;
	}
	m_maxPorts = (m_maxLines / 8);
}

curi::plugins::CmxLineManager::~CmxLineManager()
{
}

bool curi::plugins::CmxLineManager::registerLines(CmxEventManager& mgr, bool isInput, bool isAsync)
{
	Str2pLineSequence::iterator iter = m_lineSequences.find(mgr.m_accessID);
	if (iter != m_lineSequences.end()) return false; // Already registered!

	CmxLineSequence *node = new CmxLineSequence();

	if (NULL == node) return false; // Memory error!

	m_lineSequences[mgr.m_accessID] = node;

	node->m_isInput = isInput;
	if (isInput) mgr.m_reader = node->getReader();
	else         mgr.m_writer = node->getWriter();


	node->preProcessLines(mgr.m_dataOptions, true);
	node->preProcessLines(mgr.m_ctrlOptions, false);



	return true;
}

bool curi::plugins::CmxLineManager::mxVerify(long code, bool ignoreWarnings)
{
	bool testIt = (code != 0);


	if (testIt) {
		m_errorCode = code;
		char *errorBuffer = NULL;
		int32 bufSize = DAQmxGetExtendedErrorInfo(errorBuffer, 0);
		if (bufSize) {
			errorBuffer = new char [bufSize+2];
			if (errorBuffer) {
				memset(errorBuffer, 0, bufSize+2);
				DAQmxGetExtendedErrorInfo(errorBuffer, bufSize);
				m_errorStr = errorBuffer;
				delete [] errorBuffer;
			}
		}
	}

	if (testIt && ignoreWarnings) testIt = (code < 0);

	return !testIt;
}

bool curi::plugins::CmxLineManager::shutdownDevice(bool doReset)
{
	bool ok = true;

	// clean up all tasks etc, then reset.

	if (doReset) ok = mxVerify(DAQmxResetDevice(m_defaultDevice.c_str()));
	return ok;
}

bool curi::plugins::CmxLineManager::initLineLevels(void)
{
	return true;
}

bool curi::plugins::CmxLineManager::processEvents(void)
{
	bool ok = true;

	std::map<std::string, bool> l_usesCtrl;
	std::map<std::string, std::vector<std::string> > l_readCtrls;
	std::map<std::string, std::vector<std::string> > l_writeCtrls;

	Str2pLineSequence::iterator lSeqIter;
	std::map<std::string, bool>::iterator l_useCtrlRef;
	std::map<std::string, std::vector<std::string> >::iterator l_ctrlRef;
	
	for (lSeqIter = m_lineSequences.begin(); lSeqIter != m_lineSequences.end(); lSeqIter++) {
		if (lSeqIter->second->m_useCtrl) {
			l_usesCtrl[lSeqIter->first] = true;
			if (lSeqIter->second->m_isInput) {
				std::string& l_strRef = lSeqIter->second->m_readCtrl->m_manage->m_accessID;
				l_ctrlRef = l_readCtrls.find(l_strRef);
				if (l_readCtrls.end() == l_ctrlRef) {
					std::vector<std::string> firstEntry;
					firstEntry.push_back(lSeqIter->first);
					l_readCtrls[l_strRef] = firstEntry;
				}
				else l_ctrlRef->second.push_back(lSeqIter->first);
			}
			else {
				std::string& l_strRef = lSeqIter->second->m_writeCtrl->m_manage->m_accessID;
				l_ctrlRef = l_writeCtrls.find(l_strRef);
				if (l_writeCtrls.end() == l_ctrlRef) {
					std::vector<std::string> firstEntry;
					firstEntry.push_back(lSeqIter->first);
					l_writeCtrls[l_strRef] = firstEntry;
				}
				else l_ctrlRef->second.push_back(lSeqIter->first);
			}
		}
		else l_usesCtrl[lSeqIter->first] = false;
	}

	for (l_useCtrlRef = l_usesCtrl.begin(); l_useCtrlRef != l_usesCtrl.end(); l_useCtrlRef++) {
		if (!l_useCtrlRef->second) {
			if ((l_readCtrls.find(l_useCtrlRef->first) != l_readCtrls.end()) || (l_writeCtrls.find(l_useCtrlRef->first) != l_writeCtrls.end())) {
				// Tell the sequence that during reads, not to clear the bits.
				Str2pLineSequence::iterator i = m_lineSequences.find(l_useCtrlRef->first);
				if (m_lineSequences.end() != i) i->second->m_readClearsData = false;
			}
		}
	}


	unsigned long rd_idx;
	for (l_ctrlRef = l_readCtrls.begin(), rd_idx = 1; l_ctrlRef != l_readCtrls.end(); l_ctrlRef++, rd_idx++) {
		char buf[256];
		sprintf(buf, "Reader %ld", rd_idx);
		curi::plugins::CmxTaskReader * l_read = new curi::plugins::CmxTaskReader(buf);
		if (NULL == l_read) return false;
		m_lineReaders.push_back(l_read);

		lSeqIter = m_lineSequences.find(l_ctrlRef->first);
		if (m_lineSequences.end() != lSeqIter) {
			lSeqIter->second->m_taskRead = l_read;
			l_read->addLines(lSeqIter->second->m_manage->m_accessID, lSeqIter->second->m_manage->m_dataOptions, lSeqIter->second->m_manage->m_ctrlOptions);

			for (size_t vi = 0; vi < l_ctrlRef->second.size(); vi++) {
				lSeqIter = m_lineSequences.find(l_ctrlRef->second[vi]);
				if (m_lineSequences.end() != lSeqIter) {
					lSeqIter->second->m_taskRead = l_read;
					l_read->addLines(lSeqIter->second->m_manage->m_accessID, lSeqIter->second->m_manage->m_dataOptions, lSeqIter->second->m_manage->m_ctrlOptions);
				}
			}
		}
	}

	unsigned long wrt_idx;
	for (l_ctrlRef = l_writeCtrls.begin(), wrt_idx = 1; l_ctrlRef != l_writeCtrls.end(); l_ctrlRef++, wrt_idx++) {
		char buf[256];
		sprintf(buf, "Writer %ld", wrt_idx);
		curi::plugins::CmxTaskWriter * l_write = new curi::plugins::CmxTaskWriter(buf);
		if (NULL == l_write) return false;
		m_lineWriters.push_back(l_write);

		lSeqIter = m_lineSequences.find(l_ctrlRef->first);
		if (m_lineSequences.end() != lSeqIter) {
			lSeqIter->second->m_taskWrite = l_write;
			l_write->addLines(lSeqIter->second->m_manage->m_accessID, lSeqIter->second->m_manage->m_dataOptions, lSeqIter->second->m_manage->m_ctrlOptions);

			for (size_t vi = 0; vi < l_ctrlRef->second.size(); vi++) {
				lSeqIter = m_lineSequences.find(l_ctrlRef->second[vi]);
				if (m_lineSequences.end() != lSeqIter) {
					lSeqIter->second->m_taskWrite = l_write;
					l_write->addLines(lSeqIter->second->m_manage->m_accessID, lSeqIter->second->m_manage->m_dataOptions, lSeqIter->second->m_manage->m_ctrlOptions);
				}
			}
		}
	}

	// All sequences that were cross referened are now set, so create reader/writers for remaining sequences.

	for (lSeqIter = m_lineSequences.begin(); lSeqIter != m_lineSequences.end(); lSeqIter++) {
		if (lSeqIter->second->m_isInput) {
			if (NULL == lSeqIter->second->m_taskRead) {
				char buf[256];
				sprintf(buf, "Reader %ld", rd_idx);
				rd_idx++;
				curi::plugins::CmxTaskReader * l_read = new curi::plugins::CmxTaskReader(buf);
				if (NULL == l_read) return false;
				m_lineReaders.push_back(l_read);

				lSeqIter->second->m_taskRead = l_read;
				l_read->addLines(lSeqIter->second->m_manage->m_accessID, lSeqIter->second->m_manage->m_dataOptions, lSeqIter->second->m_manage->m_ctrlOptions);
			}
		}
		else {
			if (NULL == lSeqIter->second->m_taskWrite) {
				char buf[256];
				sprintf(buf, "Writer %ld", wrt_idx);
				wrt_idx++;
				curi::plugins::CmxTaskWriter * l_write = new curi::plugins::CmxTaskWriter(buf);
				if (NULL == l_write) return false;
				m_lineWriters.push_back(l_write);

				lSeqIter->second->m_taskWrite = l_write;
				l_write->addLines(lSeqIter->second->m_manage->m_accessID, lSeqIter->second->m_manage->m_dataOptions, lSeqIter->second->m_manage->m_ctrlOptions);
			}
		}
	}

	unsigned long idx = 0;
	for (idx = 0; idx < m_lineReaders.size(); idx++) m_lineReaders[idx]->processLines();
	for (idx = 0; idx < m_lineWriters.size(); idx++) m_lineWriters[idx]->processLines();
	return ok;
}

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

void curi::plugins::CmxController::CSequenceEntry::commonInit(void)
{
	m_mxCtrl = NULL;
	m_accessID = "";
	m_lineData = "";
}

curi::plugins::CmxController::CSequenceEntry::CSequenceEntry()
{
	commonInit();
}

curi::plugins::CmxController::CSequenceEntry::CSequenceEntry(const std::string& accessID, const std::string& lineData, CmxController *ctrl)
{
	commonInit();

	m_accessID = accessID;
	m_lineData = lineData;
	m_mxCtrl = ctrl;
}

curi::plugins::CmxController::CSequenceEntry::~CSequenceEntry()
{
}

bool curi::plugins::CmxController::CSequenceEntry::copyMe(curi::plugins::CmxController::CSequenceEntry& lhs, const curi::plugins::CmxController::CSequenceEntry& rhs)
{
	lhs.m_accessID = rhs.m_accessID;
	lhs.m_lineData = rhs.m_lineData;
	lhs.m_mxCtrl = rhs.m_mxCtrl;

	return true;
}

curi::plugins::CmxController::CSequenceEntry::CSequenceEntry(const curi::plugins::CmxController::CSequenceEntry& rhs)
{
	copyMe(*this, rhs);
}

curi::plugins::CmxController::CSequenceEntry& curi::plugins::CmxController::CSequenceEntry::operator= (const curi::plugins::CmxController::CSequenceEntry& rhs)
{
	copyMe(*this, rhs);
	return *this;
}

bool curi::plugins::CmxController::CSequenceEntry::preProcessLines(curi::plugins::CmxLineManager& lineManager)
{
	if (m_mxCtrl == NULL) return false; // Cannot process without the main class.


	std::string l_currentSetting("");
	bool inBlock = false;
	bool doPush = false;
	bool l_linesAreData = true;
	bool l_isInput = true;
	bool l_isAsync = false;
	size_t idx = 0;
	for (idx = 0; idx < m_lineData.length(); idx++) {
		char nextChar = m_lineData[idx];
		if (!inBlock && nextChar == '[') inBlock = true;
		else if (inBlock && nextChar == ']') {
			inBlock = false;
			doPush = true;
		}
		else if (!inBlock && ((nextChar == ':') || (nextChar == ',') || (nextChar == '\t') || (nextChar == ' ') || (nextChar == ';'))) {
			doPush = true;
		}

		if (!doPush && (nextChar != '[')) l_currentSetting += nextChar;
		if (doPush) {
			if (l_currentSetting.length() > 1) { // handles "] " condition
				if (_STRNICMP_("READ", l_currentSetting.c_str()) == 0) { l_isInput = true; m_multiSequence = true; }
				else if (_STRNICMP_("WRITE", l_currentSetting.c_str()) == 0) { l_isInput = false; m_multiSequence = true; }
				else if (_STRNICMP_("INPUT", l_currentSetting.c_str()) == 0) l_isInput = true;
				else if (_STRNICMP_("OUTPUT", l_currentSetting.c_str()) == 0) l_isInput = false;
				else if (_STRNICMP_("CTRL", l_currentSetting.c_str()) == 0) l_linesAreData = false;
				else {
					if (l_linesAreData) m_dataOptions.push_back(l_currentSetting);
					else                m_ctrlOptions.push_back(l_currentSetting); // handles "] " condition
				}
			}
			l_currentSetting = "";
			doPush = false;
		}
	}
	if (l_currentSetting.length() > 0) {
		if (l_linesAreData) m_dataOptions.push_back(l_currentSetting);
		else                m_ctrlOptions.push_back(l_currentSetting); // handles "] " condition
	}

	if (!m_multiSequence) lineManager.registerLines(onEvents(), l_isInput, l_isAsync);
	return true;
}


bool curi::plugins::CmxController::CSequenceEntry::postProcessLines(std::map<std::string, CSequenceEntry, std::less<std::string> >& allSequences)
{
	Str2SequenceEntry::iterator iter;
	Str2SequenceEntry::iterator findSeq;

	for (iter = allSequences.begin(); iter != allSequences.end(); iter++) {
		if (iter->second.m_multiSequence) {
			// Build links.
			bool breakout = false;
			size_t pos = 0;
			bool earlyAbort = (iter->second.m_dataOptions.size() < 1); // No sequence options!

			while (!breakout && !earlyAbort) {
				std::string& seqRef = iter->second.m_dataOptions[0];
				size_t curPos = seqRef.find_first_of(",;:", pos);
				if (curPos == std::string::npos) { breakout = true; curPos = seqRef.length(); }
			
				std::string lookup = seqRef.substr(pos, (curPos - pos));
			
				
				findSeq = allSequences.find(lookup);
				if (findSeq != allSequences.end()) iter->second.m_multiReferences.push_back(findSeq->second.onEventsPtr());

				pos = curPos+1;
				while ((pos < seqRef.length()) && ((seqRef[pos] == ' ') || (seqRef[pos] == '\t'))) pos++;
				if (pos >= seqRef.length()) breakout = true;
			}
		}
	}
	return true;
}
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

void curi::plugins::CmxController::commonInit(const std::string& accessID)
{
	m_accessID = accessID;
	m__errorCode = 0;
	m__errorStr = "";
	m_emptyStr = "";
	try { m_lineSettings.clear(); } catch (...) {}
}

curi::plugins::CmxController::~CmxController()
{
	shutdownDevice();
	try { m_lineSettings.clear(); } catch (...) {}
}

const std::string& curi::plugins::CmxController::defaultDevice(const std::string& device)
{
	if (m_lineManager.defaultDevice().compare(device) != 0) {
		// reset all and start
	}

	return m_lineManager.defaultDevice();
}

bool curi::plugins::CmxController::showAll(std::ostream& os, const std::string& indent)
{
	return true;
}

bool curi::plugins::CmxController::shutdownDevice(bool doReset)
{
	if (m_lineManager.defaultDevice().length() < 1) return false;

	// clean up all tasks etc, then reset.

	return m_lineManager.shutdownDevice(doReset);
}


bool curi::plugins::CmxController::processLines(const Str2Str& lineSettings)
{
	bool sameLines = checkIfSameLines(lineSettings);

	if (sameLines) return true;


	shutdownDevice(false);
	try {m_lineSettings.clear(); } catch (...) {}
	Str2Str::const_iterator iter;
	for (iter = lineSettings.begin(); iter != lineSettings.end(); iter++) m_lineSettings[iter->first] = CSequenceEntry(iter->first, iter->second, this);

	bool ok = true;
	std::vector<std::string> l_testLineData;
	Str2SequenceEntry::iterator seqIter;
	for (seqIter = m_lineSettings.begin(); seqIter != m_lineSettings.end(); seqIter++) {
		if (ok) ok = seqIter->second.preProcessLines(m_lineManager);
	}

	Str2pLineSequence::iterator lineIter;
	for (lineIter = m_lineManager.m_lineSequences.begin(); lineIter != m_lineManager.m_lineSequences.end(); lineIter++) {
		seqIter = m_lineSettings.find(lineIter->first);
		if (seqIter != m_lineSettings.end()) lineIter->second->m_manage = seqIter->second.onEventsPtr();
	}


	m_lineManager.processLinks();

	curi::plugins::CmxController::CSequenceEntry::postProcessLines(m_lineSettings);


	// At this point, all the links for CURI read/writes are complete, now it is time to build
	// the real line translations and IO port logic.

	ok = m_lineManager.processEvents();

	return ok;
}


bool curi::plugins::CmxController::checkIfSameLines(const Str2Str& lineSettings)
{
	if (lineSettings.size() != m_lineSettings.size()) return false;
	Str2Str::const_iterator iter;
	Str2SequenceEntry::iterator currentLine;

	for (iter = lineSettings.begin(); iter != lineSettings.end(); iter++) {
		currentLine = m_lineSettings.find(iter->first);
		if (currentLine == m_lineSettings.end()) return false;
		if (currentLine->second.lineData().compare(iter->second) != 0) return false;
	}

	return true;
}

