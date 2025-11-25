#ifndef  _CSC_DATALOG_SUBLOT_RESULT_RECORD_H_

#include <map>
#include "CSCDatalogSublotRecord.h"

namespace CSC {
namespace Datalog {

class SublotResultRecord : public SublotRecord
/// One sublot result record is created at the end of each sublot. The record
/// can be modified in the \p user_sublot_end() callback.  Any changes made
/// in \p user_sublot_end() will appear in the final datalog.
{
public:
	SublotResultRecord()
	  : SublotRecord(SublotResult, Record::SublotResultName),
		m_finishTime(0) {}
	SublotResultRecord(const SublotResultRecord& source)
	  : SublotRecord(source),
		m_finishTime(source.m_finishTime) {}
	SublotResultRecord(const SublotRecord& source)
	  : SublotRecord(source),
		m_finishTime(0) {
		m_recordType = SublotResult;
		m_recordName = SublotResultName;
	}
	virtual ~SublotResultRecord() {}

	SublotResultRecord& operator=(const SublotResultRecord& source) {
		if (this != &source) {
			SublotRecord::operator=(source);
			m_finishTime = source.m_finishTime;
		}
		return *this;
	}

	/// \brief Set the sublot finish time.
	///
	/// Set the sublot finish time.  The value of time is in coordinated
	/// universal time (UTC) as returned by time(2), gettimeofday(2), etc.
	/// Set the time to zero for no finish time. Default value is zero.
	void setFinishTime(time_t time) { m_finishTime = time; }

	/// \brief Get the sublot finish time.
	///
	/// Returns the finish time for the sublot in coordinated universal time
	/// (UTC) (see time(2)). Zero is returned if this value has not been set.
	time_t getFinishTime() const { return m_finishTime; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	time_t m_finishTime;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_SUBLOT_RESULT_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_SUBLOT_RESULT_RECORD_H_
