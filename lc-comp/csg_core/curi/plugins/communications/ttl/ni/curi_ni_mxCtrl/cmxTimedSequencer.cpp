#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>

#include "cmxTimedSequencer.h"

using namespace curi::plugins::helperApps;

void CmxTimedSequencer::common_init()
{
	try { m_taskSeqs.clear(); } catch (...) {}
	try { m_tasks.clear(); } catch (...) {}
	try { m_readerSeqs.clear(); } catch (...) {}
	try { m_changeDetectSeq.clear(); } catch (...) {}
	m_usingChangeDetect = false;
	m_defaultRead = NULL;
	m_defaultWrite = NULL;
	m_defaultQuery = NULL;
	m_currentWriter = NULL;
	m_scannedReaders = false;

}

CmxTimedSequencer::~CmxTimedSequencer()
{
	// find the device name: shutdownAndReset(const std::string& device);
}

bool CmxTimedSequencer::shutdownAndReset(const std::string& device)
{
	Str2CmxTaskNodePtr::iterator taskIter;

	// The global lists point to each unique entry, so no need to do deeper logic.
	for (taskIter = m_tasks.begin(); taskIter != m_tasks.end(); taskIter++) {
		try {
			taskIter->second->shutdownTask();
		} catch (...) { }
	}

	return true;
}
bool CmxTimedSequencer::clearTasksAndSequences(void)
{
	bool ok = false;

	Str2CmxTaskNodePtr::iterator taskIter;
	Str2CmxTaskSequencePtr::iterator seqIter;

	try {
		m_readerSeqs.clear();
	} catch (...) {}

	try {
		m_changeDetectSeq.clear();
	} catch (...) {}
	m_usingChangeDetect = false;

	// The global lists point to each unique entry, so no need to do deeper logic.
	for (taskIter = m_tasks.begin(); taskIter != m_tasks.end(); taskIter++) {
		try {
			delete taskIter->second;
		} catch (...) {ok = false;}
	}
	try {
		m_tasks.clear();
	} catch (...) {ok = false;}

	for (seqIter = m_taskSeqs.begin(); seqIter != m_taskSeqs.end(); seqIter++) {
		try {
			delete seqIter->second;
		} catch (...) {ok = false;}
	}
	try {
		m_taskSeqs.clear();
	} catch (...) {ok = false;}

	m_defaultRead = NULL;
	m_defaultWrite = NULL;
	m_defaultQuery = NULL;

	if (m_WriteAccess.lockStatus() == true) {
		// Release the semaphore!
		m_WriteAccess.release();
	}
	m_currentWriter = NULL;

	m_scannedReaders = false;

	return ok;
}

bool CmxTimedSequencer::initOutputLevels(void)
{
    bool ok = true;

	Str2CmxTaskNodePtr::iterator taskIter;
	// The global lists point to each unique entry, so no need to do deeper logic.
	// Create all the tasks first.
	for (taskIter = m_tasks.begin(); taskIter != m_tasks.end(); taskIter++) {
		try {
			taskIter->second->createLineHandle();
		} catch (...) {ok = false;}
	}
	// Now set the levels for outputs.
	for (taskIter = m_tasks.begin(); taskIter != m_tasks.end(); taskIter++) {
		try {
			taskIter->second->initLevels();
		} catch (...) {ok = false;}
	}
    return ok;
}

bool CmxTimedSequencer::showAll(std::ostream& os, const std::string& indent)
{
	Str2CmxTaskSequencePtr::iterator s2di;

	for (s2di = m_taskSeqs.begin(); s2di != m_taskSeqs.end(); s2di++) {
		os << "SEQUENCE: [" << s2di->first << "]" << std::endl;
		std::string idt = indent + std::string("    ");
		if (s2di->second != NULL) s2di->second->showAll(os, idt);
	}

	return true;
}



bool CmxTimedSequencer::defaultRead(const std::string& s)
{
	bool ok = setDefaultSequence(s, m_defaultRead);
	//	if (ok) ok = CmxTaskNode::changeCalDelayHandle(m_defaultRead);

	return ok;
}

bool CmxTimedSequencer::defaultWrite(const std::string& s)
{
	return setDefaultSequence(s, m_defaultWrite);
}

bool CmxTimedSequencer::defaultQuery(const std::string& s)
{
	return setDefaultSequence(s, m_defaultQuery);
}

bool CmxTimedSequencer::setDefaultSequence(const std::string& s, CmxTaskSequence *def)
{
	bool ok = false;
	Str2CmxTaskSequencePtr::iterator iter;

	if ((iter = m_taskSeqs.find(s)) != m_taskSeqs.end()) {
		def = iter->second;
		ok = true;
	}
	return ok;
}


CmxTaskSequence *CmxTimedSequencer::getReader(const std::string& whichReader)
{
	CmxTaskSequence *r = m_defaultRead;

	// Check if reply holds a read structure.
	if (whichReader.length() > 0) {
		Str2CmxTaskSequencePtr::iterator iter = m_taskSeqs.find(whichReader);
		if (iter != m_taskSeqs.end()) r = iter->second;
	}
	return r;
}

CmxTaskSequence *CmxTimedSequencer::getWriter(const std::string& whichWriter)
{
	CmxTaskSequence *w = m_defaultWrite = NULL;

	// Check if reply holds a read structure.
	if (whichWriter.length() > 0) {
		Str2CmxTaskSequencePtr::iterator iter = m_taskSeqs.find(whichWriter);
		if (iter != m_taskSeqs.end()) {
			w = iter->second;
			if (w->isInput()) w = NULL;
		}
	}
	return w;
}


bool CmxTimedSequencer::haveReaders(bool isChangeDetectCard)
{
	if (!m_scannedReaders) {
		Str2CmxTaskSequencePtr::iterator iter;
		m_usingChangeDetect = false;
		try { m_readerSeqs.clear(); } catch (...) {}
		try { m_changeDetectSeq.clear(); } catch (...) {}

		for (iter = m_taskSeqs.begin(); iter != m_taskSeqs.end(); iter++) {
			try {
				if (iter->second->isInput()) {
					iter->second->usingChangeDetect(false);
					if (!(iter->second->isCtrl() || iter->second->isSequence())) {
						if (iter->second->needChangeDetect()) m_changeDetectSeq.push_back(iter->second);
						else m_readerSeqs.push_back(iter->second);
					}
				}
			} catch (...) {}
		}
		if (m_changeDetectSeq.size() > 0) {
			m_usingChangeDetect = isChangeDetectCard; // review after NI respond with change detect logic.
			for (size_t idx = 0; idx < m_changeDetectSeq.size(); idx++) {
				if (!m_usingChangeDetect) m_readerSeqs.push_back(m_changeDetectSeq[idx]);
				else m_changeDetectSeq[idx]->usingChangeDetect(true);
			}
			if (!m_usingChangeDetect) { try { m_changeDetectSeq.clear(); } catch (...) {} }
		}
		m_scannedReaders = true;
		// One pass to prep for change detect, ie we need a baseline for the change
		// if (m_usingChangeDetect) readChangeDetect();
	}

	return ((m_readerSeqs.size() > 0) ? true : false);
}


bool CmxTimedSequencer::haveWriters(void)
{
	return (m_currentWriter!= NULL ? true : false);
}


bool CmxTimedSequencer::serialize(const std::string& seqName)
{
	curi::plugins::helperApps::CmxTaskSequence *l_writer = getWriter(seqName);
	if (NULL == l_writer) return false;
	bool ser = false;
	
	try { ser = l_writer->serialize(); } catch (...) {ser = false; }

	return ser;
}

bool CmxTimedSequencer::write(const std::string& seqName, const std::string& data, bool& isWriting)
{
	// Must use critical section in case of single thread operation.
	m_WriteAccess.access();

	bool ok = true;
	bool dataWriteComplete = false;


	m_currentWriter = getWriter(seqName);

	if (!m_currentWriter) {
		ok = false;
		m_WriteAccess.release();
	}
	else {

		try {

			dataWriteComplete = m_currentWriter->prepWrite(data);
            isWriting = !dataWriteComplete;
			if (dataWriteComplete) {
				m_currentWriter = NULL;
				m_WriteAccess.release();
			}
		} catch (...) { ok = false; }


	}


	return ok;
}
bool CmxTimedSequencer::isWriter(const std::string& seqName)
{
	m_WriteAccess.access();

	bool ok = true;

	if (!getWriter(seqName)) {
		ok = false;
	}
	m_WriteAccess.release();

    return ok;
}

bool CmxTimedSequencer::readPoll(double& pollTime)
{
	cmos_PrecisionTimer l_time; // Used to reduce time from poll time.
	m_ReadAccess.access();

	// Do reading here.

	for (size_t idx = 0; idx < m_readerSeqs.size(); idx++) {
		try {
			m_readerSeqs[idx]->readPoll();
		} catch (...) {}
	}

	m_ReadAccess.release();
	l_time.mark();
	const _TIMEVAL_& tv = l_time.getRunTime();

	pollTime -= ((tv.tv_sec*1000000+tv.tv_usec) * 1.0e-6);
	return true;
}

bool CmxTimedSequencer::readChangeDetect(void)
{
	m_ReadAccess.access();

	// Do reading here.

	for (size_t idx = 0; idx < m_changeDetectSeq.size(); idx++) {
		try {
			m_changeDetectSeq[idx]->readPoll(true);
		} catch (...) {}
	}

	m_ReadAccess.release();

	return true;
}


bool CmxTimedSequencer::writePoll(double& pollTime)
{
	cmos_PrecisionTimer l_time; // Used to reduce time from poll time.

	// Do writing here.

	bool dataWriteComplete = m_currentWriter->writeNext(m_writeTimer, pollTime); // Reduce pollTime fo edge is less.
	if (dataWriteComplete) {
		m_currentWriter = NULL;
		m_WriteAccess.release();
	}

	l_time.mark();
	const _TIMEVAL_& tv = l_time.getRunTime();

	pollTime -= ((tv.tv_sec*1000000+tv.tv_usec) * 1.0e-6);
	return true;
}
#include <iostream>
bool CmxTimedSequencer::delay(double& pollTime)
{
	//	if (pollTime <= 0.0) return true;

	if (m_currentWriter == NULL) {
#ifdef _SLEEP_USEC_
		int32_t stime = (int32_t)((pollTime * 1000000) - 0.1);
		if (stime < 20) stime = 0;
//		else stime = 200;

//		std::cout << "Sleep Time: " << stime << std::endl;

		_SLEEP_USEC_(stime);
//		_SLEEP_MSEC_(1);
#else
		int32_t stime = (int32_t)((pollTime * 1000) - 0.5);
		if (stime < 0) stime = 0;
		_SLEEP_MSEC_(stime);
#endif
	}
	else {
		// how many uSec are required.
		int32_t l_us = (uint32_t)(pollTime / 1.0e-6);

		// This function has become a no-op, letting the
		// normal reads set the timing.
		if (l_us > 0) CmxTaskNode::delayWithRead_uSec((uint32_t) l_us);
	}
	return true; // Do delay above later.
}

