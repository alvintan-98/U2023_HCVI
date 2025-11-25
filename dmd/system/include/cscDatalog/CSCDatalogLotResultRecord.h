#ifndef  _CSC_DATALOG_LOT_RESULT_RECORD_H_

#include <map>
#include "CSCDatalogLotRecord.h"

namespace CSC {
namespace Datalog {

class LotResultRecord : public LotRecord
/// One lot result record is created at the end of testing for each lot. It
/// contains information about the lot just tested. The record can be modified
/// in the \p user_lot_end() callback.  Any changes made in \p user_lot_end()
/// will appear in the final datalog.
{
public:
	LotResultRecord()
	  : LotRecord(LotResult, Record::LotResultName),
		m_finishTime(0),
		m_dispositionCode(' ') {}
	LotResultRecord(const LotResultRecord& source)
	  : LotRecord(source) {
		m_finishTime = source.m_finishTime;
		m_dispositionCode = source.m_dispositionCode;
		m_userDescription = source.m_userDescription;
		m_execDescription = source.m_execDescription;
	}
	LotResultRecord(const LotRecord& source)
	  : LotRecord(source),
		m_finishTime(0),
		m_dispositionCode(' ') {
		m_recordType = LotResult;
		m_recordName = LotResultName;
	}
	virtual ~LotResultRecord() {}

	LotResultRecord& operator=(const LotResultRecord& source) {
		if (this != &source) {
			LotRecord::operator=(source);
			m_finishTime = source.m_finishTime;
			m_userDescription = source.m_userDescription;
			m_execDescription = source.m_execDescription;
		}
		return *this;
	}

	/// \brief Set lot finish time.
	///
	/// Set the lot finish time.  The value of time is in coordinated universal
	/// time (UTC) as returned by time(2), gettimeofday(2), etc. Set the time
	/// to zero for no finish time.
	void setFinishTime(time_t time) { m_finishTime = time; }

	/// \brief Get lot finish time.
	///
	/// Returns the finish time for the lot in coordinated universal time (UTC)
	/// (see time(2)). Zero is returned if this value has not been set.
	time_t getFinishTime() const { return m_finishTime; }

	/// \brief Set disposition code.
	///
	/// Set the lot disposition code. Set the code to the space character for
	/// no disposition mode code.
	void setDispositionCode(char code) { m_dispositionCode = code; }

	/// \brief Get disposition code.
	///
	/// Returns the disposition code for this lot. The space character is
	/// returned if this value has not been set.
	char getDispositionCode() const { return m_dispositionCode; }

	/// Set user description.
	void setUserDescription(const std::string& desc) {
		m_userDescription = desc;
	}
	/// Get user description.
	const std::string& getUserDescription() const { return m_userDescription; }

	/// Set exec description.
	void setExecDescription(const std::string& desc) {
		m_execDescription = desc;
	}
	/// Get exec description.
	const std::string& getExecDescription() const { return m_execDescription; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	time_t m_finishTime;
	char m_dispositionCode;
	std::string m_userDescription;
	std::string m_execDescription;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_LOT_RESULT_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_LOT_RESULT_RECORD_H_
