#ifndef  _CSC_DATALOG_TEST_SUMMARY_RECORD_H_

#include <map>
#include <time.h>
#include <string>
#include "CSCDatalogSiteRecord.h"

namespace CSC {
namespace Datalog {

class TestSummaryRecord : public SiteRecord
/// The test summary record contains the summary information for each device
/// test executed. A record is created for each site for every executed device
/// test at lot end. The record can be modified in the \p user_lot_end()
/// callback. Any changes made in \p user_lot_end() will appear in the final
/// datalog.
{
public:
	TestSummaryRecord()
	  : SiteRecord(TestSummary, Record::TestSummaryName),
		m_number(MissingUInt),
		m_type(NoTestType),
		m_executionCount(MissingULong),
		m_failCount(MissingULong),
		m_alarmCount(MissingULong),
		m_averageTime(MissingULongLong),
		m_minimumValue(MissingDouble),
		m_maximumValue(MissingDouble),
		m_resultSum(MissingDouble),
		m_resultSumSquare(MissingDouble) {}
	TestSummaryRecord(const TestSummaryRecord& source) : SiteRecord(source) {
		copyData(source);
	}
	virtual ~TestSummaryRecord() {}

	TestSummaryRecord& operator=(const TestSummaryRecord& source) {
		if (this != &source) {
			SiteRecord::operator=(source);
			copyData(source);
		}
		return *this;
	}

	/// Set test number.
	void setNumber(unsigned int number) { m_number = number; }
	/// Get test number.
	unsigned int getNumber() const { return m_number; }

	/// Set test name.
	void setName(const std::string& name) { m_name = name; }
	/// Get test name.
	const std::string& getName() const { return m_name; }

	/// \brief Set test type.
	///
	/// Set the test type.  Set type to CSC::Datalog::NoTestType for no test
	/// type. 
	void setType(TestType type) { m_type = type; }

	/// \brief Get test type.
	///
	/// Returns the test type. CSC::Datalog::NoTestType is returned if this
	/// value has not been set.
	TestType getType() const { return m_type; }

	/// Set sequencer (program segment/flow) for this test.
	void setSequenceName(const std::string& name) { m_sequenceName = name; }
	/// Get sequencer (program segment/flow) for this test.
	const std::string& getSequenceName() const { return m_sequenceName; }

	/// Set test label or text.
	void setLabel(const std::string& label) { m_label = label; }
	/// Get test label or text.
	const std::string& getLabel() const { return m_label; }

	/// \brief Set number of test executions.
	///
	/// Set the number of test executions. Set count to
	/// CSC::Datalog::MissingULong for no execution count.
	void setExecutionCount(unsigned int count) { m_executionCount = count; }

	/// \brief Get number of test executions.
	///
	/// Returns the number of test executions. CSC::Datalog::MissingULong is
	/// returned if this value has not been set.
	unsigned int getExecutionCount() const { return m_executionCount; }

	/// \brief Set number of test failures.
	///
	/// Set the number of test failures. Set count to
	/// CSC::Datalog::MissingULong for no fail count.
	void setFailCount(unsigned int count) { m_failCount = count; }

	/// \brief Get number of test failures.
	///
	/// Returns the number of test failures. CSC::Datalog::MissingULong is
	/// returned if this value has not been set.
	unsigned int getFailCount() const { return m_failCount; }

	/// \brief Set number of alarmed tests.
	///
	/// Set the number of alarmed tests. Set count to
	/// CSC::Datalog::MissingULong for no alarm count.
	void setAlarmCount(unsigned int count) { m_alarmCount = count; }

	/// \brief Get number of alarmed tests.
	///
	/// Returns the number of alarmed tests. CSC::Datalog::MissingULong is
	/// returned if this value has not been set.
	unsigned int getAlarmCount() const { return m_alarmCount; }

	/// \brief Set average test execution time.
	///
	/// Set average test execution time in microseconds. Set time to
	/// CSC::Datalog::MissingULongLong for no average execution time.
	void setAverageTime(unsigned long long microSeconds) {
		m_averageTime = microSeconds;
	}

	/// \brief Get average test execution time.
	///
	/// Returns average test execution time in microseconds.
	/// CSC::Datalog::MissingULongLong is returned if this value has not been
	/// set.
	unsigned long long getAverageTime() const { return m_averageTime; }

	/// \brief Set lowest test result value.
	///
	/// Set the lowest test result value. Set value to
	/// CSC::Datalog::MissingDouble for no minimum value.
	void setMinimumValue(double value) { m_minimumValue = value; }

	/// \brief Get lowest test result value.
	///
	/// Returns the lowest test result value. CSC::Datalog::MissingDouble is
	/// returned if this value has not been set.
	double getMinimumValue() const { return m_minimumValue; }

	/// \brief Set highest test result value.
	///
	/// Set the highest test result value. Set value to
	/// CSC::Datalog::MissingDouble for no maximum value.
	void setMaximumValue(double value) { m_maximumValue = value; }

	/// \brief Get highest test result value.
	///
	/// Returns the highest test result value. CSC::Datalog::MissingDouble is
	/// returned if this value has not been set.
	double getMaximumValue() const { return m_maximumValue; }

	/// \brief Set sum of the test result values.
	///
	/// Set the sum of the test result values. Set value to
	/// CSC::Datalog::MissingDouble for no result sum.
	void setResultSum(double sum) { m_resultSum = sum; }

	/// \brief Get sum of the test result values.
	///
	/// Returns the sum of the test result values. CSC::Datalog::MissingDouble
	/// is returned if this value has not been set.
	double getResultSum() const { return m_resultSum; }

	/// \brief Set sum of the squares of the test result values.
	///
	/// Set the sum of the squares of the test result values. Set value to
	/// CSC::Datalog::MissingDouble for no result sum square.
	void setResultSumSquare(double sum) { m_resultSumSquare = sum; }

	/// \brief Get sum of the squares of the test result values.
	///
	/// Returns the sum of the squares of the test result values.
	/// CSC::Datalog::MissingDouble is returned if this value has not been set.
	double getResultSumSquare() const { return m_resultSumSquare; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void copyData(const TestSummaryRecord& source);
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	unsigned int m_number;
	std::string m_name;
	TestType m_type;
	std::string m_sequenceName;
	std::string m_label;
	unsigned int m_executionCount;
	unsigned int m_failCount;
	unsigned int m_alarmCount;
	unsigned long long m_averageTime;
	double m_minimumValue;
	double m_maximumValue;
	double m_resultSum;
	double m_resultSumSquare;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_TEST_SUMMARY_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_TEST_SUMMARY_RECORD_H_
