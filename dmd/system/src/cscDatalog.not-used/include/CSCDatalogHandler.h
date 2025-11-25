#ifndef  _CSC_DATALOG_HANDLER_H_

#include <map>
#include <string>
#include <vector>
#include <time.h>
#include "CSCDatalogTestRecord.h"
#include "CSCDatalogProcessor.h"
#include "CSCDatalogTime.h"
#include "CSCDatalogTestLog.h"
#include "CSCDatalogDeviceCounts.h"

namespace CSC {
namespace Datalog {

class Handler
{
public:
	static Handler *getInstance() { 
		if (m_instance == 0) {
			m_instance = new Handler;
		}
		return m_instance;
	}

	static void unload() {
		delete m_instance;
		m_instance = 0;
	}

	void setUserValue(const std::string& userKey, const std::string& value) {
		m_userValues[userKey] = value;
	}
	std::string removeUserValue(const std::string& userKey);
	
	void bindUserValue(const std::string& userKey, const std::string& key) {
		m_keys[key] = userKey;
	}
	void removeTestFilter(unsigned int testNumber);
	void removeTestFilter(ProcessorHandle handle, unsigned int testNumber);
	void removeTestFilter(unsigned int firstTestNumber,
	  unsigned int lastTestNumber);
	void removeTestFilter(ProcessorHandle handle, unsigned int firstTestNumber,
	  unsigned int lastTestNumber);
	void removeTestFilter(const std::string& testName);
	void removeTestFilter(ProcessorHandle handle, const std::string& testName);

	Processor *removeProcessor(ProcessorHandle handle);
	Processor *findProcessor(ProcessorHandle handle) const;

	bool isQueueingEnabled() const { return m_enableQueuing; }
	bool isSerialBufferEnabled() const { return m_serialBufferEnabled; }

	void setLotStartTime(time_t time) { m_lotStartTime = time; }
	time_t getLotStartTime() const { return m_lotStartTime; }

	void setLotFinishTime(time_t time) { m_lotFinishTime = time; }
	time_t getLotFinishTime() const { return m_lotFinishTime; }

	void setSerialNumber(unsigned int number) { m_serialNumber = number; }
	unsigned int getSerialNumber(bool increment = true) {
		unsigned int serialNumber = m_serialNumber;
		if (increment == true) {
			++m_serialNumber;
		}
		return serialNumber;
	}

	void setTestStartTime(unsigned int siteNumber, const Time& time) {
		m_testStartTimes[siteNumber] = time;
	}
	Time getTestStartTime(unsigned int siteNumber) const {
		Time startTime;
		std::map<unsigned int,Time>::const_iterator pos =
		  m_testStartTimes.find(siteNumber);
		if (pos != m_testStartTimes.end()) {
			startTime = pos->second;
		}
		return startTime;
	}

	void setTestEndTime(unsigned int siteNumber, const Time& time) {
		m_testEndTimes[siteNumber] = time;
	}
	Time getTestEndTime(unsigned int siteNumber) const {
		Time endTime;
		std::map<unsigned int,Time>::const_iterator pos =
		  m_testEndTimes.find(siteNumber);
		if (pos != m_testEndTimes.end()) {
			endTime = pos->second;
		}
		return endTime;
	}

	unsigned long long getTestTime(unsigned int siteNumber) const {
		unsigned long long testTime = MissingULongLong;
		std::map<unsigned int,Time>::const_iterator startPos =
		  m_testStartTimes.find(siteNumber);
		std::map<unsigned int,Time>::const_iterator endPos =
		  m_testEndTimes.find(siteNumber);
		if (startPos != m_testStartTimes.end() && endPos !=
		  m_testEndTimes.end()) {
			testTime = CSC::Datalog::Time::getElapsedTime(startPos->second,
			  endPos->second);
		}
		return testTime;
	}
	void resetTestTimes() {
		m_testStartTimes.clear();
		m_testEndTimes.clear();
	}

	void incrementTestCount(unsigned int siteNumber) {
		std::map<unsigned int,unsigned int>::iterator pos =
		  m_testCounts.find(siteNumber);
		if (pos != m_testCounts.end()) {
			++pos->second;
		} else {
			m_testCounts[siteNumber] = 1;
		}
	}
	unsigned int getTestCount(unsigned int siteNumber) const {
		unsigned int count = MissingUInt;
		std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_testCounts.find(siteNumber);
		if (pos != m_testCounts.end()) {
			count = pos->second;
		}
		return count;
	}
	void resetTestCounts() { m_testCounts.clear(); }

	std::vector<unsigned int>getLoggedSites() const {
		std::vector<unsigned int>sites;
		for (std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_loggedSites.begin(); pos != m_loggedSites.end(); ++pos) {
			sites.push_back(pos->first);
		}
		return sites;
	}

	std::vector<unsigned int>getLoggedTestNumbers() const {
		std::vector<unsigned int>numbers;
		for (std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_loggedTestNumbers.begin(); pos != m_loggedTestNumbers.end();
		  ++pos) {
			numbers.push_back(pos->first);
		}
		return numbers;
	}
	

	void resetLotCounts() {
		m_loggedSites.clear();
		m_loggedTestNumbers.clear();
		m_loggedTests.clear();
		m_lotDeviceCounts.clear();
		m_hardBinCounts.clear();
		m_softBinCounts.clear();
	}

	void incrementMapDeviceCount() { m_mapDeviceCounts.incrementDevice(); }
	unsigned int getMapDeviceCount() const {
		return m_mapDeviceCounts.getDevice();
	}

	void incrementMapRetestCount() { m_mapDeviceCounts.incrementRetest(); }
	unsigned int getMapRetestCount() const {
		return m_mapDeviceCounts.getRetest();
	}

	void incrementMapAbortCount() { m_mapDeviceCounts.incrementAbort(); }
	unsigned int getMapAbortCount() const {
		return m_mapDeviceCounts.getAbort();
	}

	void incrementMapGoodCount() { m_mapDeviceCounts.incrementGood(); }
	unsigned int getMapGoodCount() const {
		return m_mapDeviceCounts.getGood();
	}

	void incrementMapFunctionalCount() {
		m_mapDeviceCounts.incrementFunctional();
	}
	unsigned int getMapFunctionalCount() const {
		return m_mapDeviceCounts.getFunctional();
	}

	void resetMapCounts() {
		DeviceCounts counts;
		m_mapDeviceCounts = counts;
	}
	
private:
	Handler();
	~Handler();
	Handler(const Handler& source);
	Handler& operator=(const Handler& source);

	void learnSite(unsigned int siteNumber) {
		std::map<unsigned int,unsigned int>::iterator pos =
		  m_loggedSites.find(siteNumber);
		if (pos == m_loggedSites.end()) {
			m_loggedSites[siteNumber] = siteNumber;
		}
	}

	void learnTestNumber(unsigned int testNumber) {
		std::map<unsigned int,unsigned int>::iterator pos =
		  m_loggedTestNumbers.find(testNumber);
		if (pos == m_loggedTestNumbers.end()) {
			m_loggedTestNumbers[testNumber] = testNumber;
		}
	}

	static Handler *m_instance;

	std::map<std::string,std::string>m_userValues;
	std::map<std::string,std::string>m_keys;
	std::map<ProcessorHandle,Processor*>m_processors;
	ProcessorHandle m_nextHandle;
	bool m_enableQueuing;
	bool m_queueEnabled;
	bool m_serialBufferEnabled;
	std::vector<Record*>m_queue;
	std::map<unsigned int,std::vector<Record*> >m_serialBuffer;
	std::vector<Record*>*m_lastUsedSerialBuffer;
	time_t m_lotStartTime;
	time_t m_lotFinishTime;
	unsigned int m_serialNumber;
	std::map<unsigned int,unsigned int>m_loggedSites;
	std::map<unsigned int,unsigned int>m_loggedTestNumbers;
	std::map<unsigned int,Time>m_testStartTimes;
	std::map<unsigned int,Time>m_testEndTimes;
	std::map<unsigned int,unsigned int>m_testCounts;
	std::map<unsigned int,TestLog>m_loggedTests;
	std::map<unsigned int,DeviceCounts>m_lotDeviceCounts;
	std::map<unsigned int,std::map<unsigned int,unsigned int> >m_hardBinCounts;
	std::map<unsigned int,std::map<unsigned int,unsigned int> >m_softBinCounts;
	DeviceCounts m_mapDeviceCounts;
};

} // namespace Datalog
} // namespace CSC


#define  _CSC_DATALOG_HANDLER_H_
#endif //_CSC_DATALOG_HANDLER_H_
