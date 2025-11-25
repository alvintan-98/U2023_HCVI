#ifndef  _CSC_DATALOG_LOT_RECORD_H_

#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class LotRecord : public Record
{
public:
	LotRecord(RecordType type, const std::string& name)
	  : Record(type, name),
		m_startTime(0) {}
	LotRecord(const LotRecord& source) : Record(source) {
		m_id = source.m_id;
		m_startTime = source.m_startTime;
	}
	virtual ~LotRecord() {}

	LotRecord& operator=(const LotRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			m_id = source.m_id;
			m_startTime = source.m_startTime;
		}
		return *this;
	}

	/// Set the lot ID.
	void setId(const std::string& id) { m_id = id; }
	/// Get the lot ID.
	const std::string& getId() const { return m_id; }

	/// \brief Set the lot start time.
	///
	/// Set the lot start time. The value of time is in coordinated universal
	/// time (UTC) as returned by time(2), gettimeofday(2), etc. Set the time
	/// to zero for no start time.
	void setStartTime(time_t time) { m_startTime = time; }

	/// \brief Get the lot start time.
	///
	/// Returns the start time for the lot in coordinated universal time (UTC)
	/// (see time(2)). Zero is returned if this value has not been set.
	time_t getStartTime() const { return m_startTime; }

protected:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	std::string m_id;
	time_t m_startTime;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_LOT_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_LOT_RECORD_H_
