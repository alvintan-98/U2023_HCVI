#ifndef _CSC_DATALOG_TEST_LOG_H_

#include "CSCDatalogDefs.h"
#include <string>

#include <map>

namespace CSC {
namespace Datalog {

class TestLog
{
public:
	TestLog()
	  : m_number(MissingUInt),
		m_type(NoTestType) {}
	~TestLog() {}
	TestLog(const TestLog& source)
	  : m_number(source.m_number),
		m_name(source.m_name),
		m_type(source.m_type),
		m_executionCounts(source.m_executionCounts),
		m_failCounts(source.m_failCounts) {}
	TestLog& operator=(const TestLog& source) {
		if (this != &source) {
			m_number = source.m_number;
			m_name = source.m_name;
			m_type = source.m_type;
			m_executionCounts = source.m_executionCounts;
			m_failCounts = source.m_failCounts;
		}
		return *this;
	}

	void setNumber(unsigned int number) { m_number = number; }
	unsigned int getNumber() const { return m_number; }

	void setName(const std::string& name) { m_name = name; }
	std::string getName() const { return m_name; }

	void setType(TestType type) { m_type = type; }
	TestType getType() const { return m_type; }

	void incrementExecutionCount(unsigned int siteNumber) {
		std::map<unsigned int,unsigned int>::iterator pos =
		  m_executionCounts.find(siteNumber);
		if (pos == m_executionCounts.end()) {
			m_executionCounts[siteNumber] = 1;
		} else {
			++pos->second;
		}
	}
	unsigned int getExecutionCount(unsigned int siteNumber) const {
		unsigned int count = MissingULong;
		std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_executionCounts.find(siteNumber);
		if (pos != m_executionCounts.end()) {
			count = pos->second;
		}
		return count;
	}

	void incrementFailCount(unsigned int siteNumber) {
		std::map<unsigned int,unsigned int>::iterator pos =
		  m_failCounts.find(siteNumber);
		if (pos == m_failCounts.end()) {
			m_failCounts[siteNumber] = 1;
		} else {
			++pos->second;
		}
	}
	unsigned int getFailCount(unsigned int siteNumber) const {
		unsigned int count = MissingULong;
		std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_failCounts.find(siteNumber);
		if (pos != m_failCounts.end()) {
			count = pos->second;
		}
		return count;
	}

private:
	unsigned int m_number;
	std::string m_name;
	TestType m_type;
	std::map<unsigned int,unsigned int>m_executionCounts;
	std::map<unsigned int,unsigned int>m_failCounts;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_TEST_LOG_H_
#endif //_CSC_DATALOG_TEST_LOG_H_
