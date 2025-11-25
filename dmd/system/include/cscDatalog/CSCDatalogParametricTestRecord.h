#ifndef  _CSC_DATALOG_PARAMETRIC_TEST_RECORD_H_

#include <bitset>
#include <vector>
#include "CSCDatalogTestRecord.h"
#include "CSCDatalogParametricResult.h"

namespace CSC {
namespace Datalog {

class ParametricTestRecord : public TestRecord
{
public:
	ParametricTestRecord()
		: TestRecord(ParametricTest, ParametricTestName, Parametric),
		  m_goNoGoResult(NoTestStatus) {}
	ParametricTestRecord(const ParametricTestRecord& source)
	  : TestRecord(source) {
		m_result = source.m_result;
		m_goNoGoResult = source.m_goNoGoResult;
	}
	virtual ~ParametricTestRecord() {}

	ParametricTestRecord& operator=(const ParametricTestRecord& source) {
		if (this != &source) {
			TestRecord::operator=(source);
			m_result = source.m_result;
			m_goNoGoResult = source.m_goNoGoResult;
		}
		return *this;
	}

	void setResult(const ParametricResult& result) { m_result = result; }
	ParametricResult getResult() const { return m_result; }

	void setGoNoGoResult(TestStatus result) { m_goNoGoResult = result; }
	TestStatus getGoNoGoResult() const { return m_goNoGoResult; }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	ParametricResult m_result;
	TestStatus m_goNoGoResult;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_PARAMETRIC_TEST_RECORD_H_
#endif //_CSC_DATALOG_PARAMETRIC_TEST_RECORD_H_
