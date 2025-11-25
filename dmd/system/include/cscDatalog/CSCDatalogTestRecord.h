#ifndef  _CSC_DATALOG_TEST_RECORD_H_

#include <map>
#include <bitset>
#include "CSCDatalogSiteRecord.h"

namespace CSC {
namespace Datalog {

class TestRecord : public SiteRecord
{
public:
	TestRecord(RecordType type, const std::string& name, TestType testType)
	  : SiteRecord(type, name),
		m_testType(testType),
		m_testNumber(MissingUInt),
		m_testStatus(NoTestStatus) {
		m_testFlag[TestFlagAlarm] = false;
		m_testFlag[TestFlagTimeout] = false;
		m_testFlag[TestFlagExecuted] = true;
		m_testFlag[TestFlagAbort] = false;
		m_testFlag[TestFlagMatchTimeout] = false;
	}
	TestRecord(const TestRecord& source) : SiteRecord(source) {
		m_testType = source.m_testType;
		m_testNumber = source.m_testNumber;
		m_testName = source.m_testName;
		m_testFlag = source.m_testFlag;
		m_testStatus = source.m_testStatus;
		m_testText = source.m_testText;
		m_alarmId = source.m_alarmId;
	}
	virtual ~TestRecord() {}

	TestRecord& operator=(const TestRecord& source) {
		if (this != &source) {
			SiteRecord::operator=(source);
			m_testType = source.m_testType;
			m_testNumber = source.m_testNumber;
			m_testName = source.m_testName;
			m_testFlag = source.m_testFlag;
			m_testStatus = source.m_testStatus;
			m_testText = source.m_testText;
			m_alarmId = source.m_alarmId;
		}
		return *this;
	}

	TestType getTestType() const { return m_testType; }

	void setTestNumber(unsigned int number) { m_testNumber = number; }
	unsigned int getTestNumber() const { return m_testNumber; }

	void setTestName(const std::string& name) { m_testName = name; }
	const std::string& getTestName() const { return m_testName; }

	void setAlarm(bool alarm) { m_testFlag[TestFlagAlarm] = alarm; }
	bool getAlarm() const { return m_testFlag[TestFlagAlarm]; }

	void setTimeout(bool timeout) { m_testFlag[TestFlagTimeout] = timeout; }
	bool getTimeout() const { return m_testFlag[TestFlagTimeout]; }

	void setExecuted(bool executed) { m_testFlag[TestFlagExecuted] = executed; }
	bool getExecuted() const { return m_testFlag[TestFlagExecuted]; }

	void setAbort(bool abort) { m_testFlag[TestFlagAbort] = abort; }
	bool getAbort() const { return m_testFlag[TestFlagAbort]; }

	void setMatchTimeout(bool timeout) {
		m_testFlag[TestFlagMatchTimeout] = timeout;
	}
	bool getMatchTimeout() const { return m_testFlag[TestFlagMatchTimeout]; }

	void setTestStatus(TestStatus status) { m_testStatus = status; }
	TestStatus getTestStatus() const { return m_testStatus; }

	// NOTE: Test Text has been deprecated.  Use Test Name.
	void setTestText(const std::string& text) { m_testText = text; }
	const std::string& getTestText() const { return m_testText; }

	void setAlarmId(const std::string& id) { m_alarmId = id; }
	const std::string& getAlarmId() const { return m_alarmId; }

protected:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

private:
	TestType m_testType;
	unsigned int m_testNumber;
	std::string m_testName;
	enum {
		TestFlagAlarm = 0,
		TestFlagTimeout,
		TestFlagExecuted,
		TestFlagAbort,
		TestFlagMatchTimeout,
		NumTestFlags
	};
	std::bitset<NumTestFlags>m_testFlag;
	TestStatus m_testStatus;
	std::string m_testText;
	std::string m_alarmId;

	static std::map<std::string,unsigned int>m_tagMap;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_TEST_RECORD_H_
#endif //_CSC_DATALOG_TEST_RECORD_H_
