#ifndef  _CSC_DATALOG_MAP_RESULT_RECORD_H_

#include <map>
#include "CSCDatalogMapRecord.h"

namespace CSC {
namespace Datalog {

class MapResultRecord : public MapRecord
/// One map result record is created at the end of each map.  The record can
/// be modified in the \p user_map_end() callback.  Any changes made in
/// \p user_map_end() will appear in the final datalog.
{
public:
	MapResultRecord()
	  : MapRecord(MapResult, Record::MapResultName),
		m_finishTime(0),
		m_deviceCount(MissingULong),
		m_retestCount(MissingULong),
		m_abortCount(MissingULong),
		m_goodCount(MissingULong),
		m_functionalCount(MissingULong) {}
	MapResultRecord(const MapResultRecord& source)
	  : MapRecord(source) {
		copyData(source);
	}
	MapResultRecord(const MapRecord& source)
	  : MapRecord(source),
		m_finishTime(0),
		m_deviceCount(MissingULong),
		m_retestCount(MissingULong),
		m_abortCount(MissingULong),
		m_goodCount(MissingULong),
		m_functionalCount(MissingULong) {
		m_recordType = MapResult;
		m_recordName = MapResultName;
	}
	virtual ~MapResultRecord() {}

	MapResultRecord& operator=(const MapResultRecord& source) {
		if (this != &source) {
			MapRecord::operator=(source);
			copyData(source);
		}
		return *this;
	}

	/// \brief Set map finish time.
	///
	/// Set the map test finish time. The value of time is in coordinated
	/// universal time (UTC) as returned by time(2), gettimeofday(2), etc.
	/// Set the time to zero for no finish time.
	void setFinishTime(time_t time) { m_finishTime = time; }

	/// \brief Get map finish time.
	///
	/// Returns the test finish time for the map in coordinated universal time
	/// (UTC) (see time(2)). Zero is returned if this value has not been set.
	time_t getFinishTime() const { return m_finishTime; }

	/// \brief Set device test count.
	///
	/// Set the number of devices tested for. Set the count to
	/// CSC::Datalog::MissingLong for no device count.
	void setDeviceCount(unsigned int count) { m_deviceCount = count; }

	/// \brief Get device test count.
	///
	/// Returns the number of devices tested for this map.
	/// CSC::Datalog::MissingLong is returned if this value has not been set.
	unsigned int getDeviceCount() const { return m_deviceCount; }

	/// \brief Set device retest count.
	///
	/// Set the number devices retested for this map. Set the count to
	/// CSC::Datalog::MissingLong for no retest count.
	void setRetestCount(unsigned int count) { m_retestCount = count; }

	/// \brief Get device retest count.
	///
	/// Returns the number of devices retested for this map.
	/// CSC::Datalog::MissingLong is returned if this value has not been set.
	unsigned int getRetestCount() const { return m_retestCount; }

	/// \brief Set device abort count.
	///
	/// Set the number aborted device tests for this. Set the count to
	/// CSC::Datalog::MissingLong for no abort count.
	void setAbortCount(unsigned int count) { m_abortCount = count; }

	/// \brief Get device abort count.
	///
	/// Returns the number aborted devices for this map.
	/// CSC::Datalog::MissingLong is returned if this value has not been set.
	unsigned int getAbortCount() const { return m_abortCount; }

	/// \brief Set good device count.
	///
	/// Set the number of good (passed) devices for this map. Set the count to
	/// CSC::Datalog::MissingLong for no good count.
	void setGoodCount(unsigned int count) { m_goodCount = count; }

	/// \brief Get good device count.
	///
	/// Returns the number of good (passed) devices for this map.
	/// CSC::Datalog::MissingLong is returned if this value has not been set.
	unsigned int getGoodCount() const { return m_goodCount; }

	/// \brief Set good device count.
	///
	/// Set the number of functional devices for this map. Set the count to
	/// CSC::Datalog::MissingLong for no functional count.
	void setFunctionalCount(unsigned int count) { m_functionalCount = count; }

	/// \brief Get functional device count.
	///
	/// Returns the number of functional devices for this map.
	/// CSC::Datalog::MissingLong
	/// is returned if this value has not been set.
	unsigned int getFunctionalCount() const { return m_functionalCount; }

	/// Set the fab ID.
	void setFabId(const std::string& id) { m_fabId = id; }
	/// Get the fab ID.
	const std::string& getFabId() const { return m_fabId; }

	/// Set the frame ID.
	void setFrameId(const std::string& id) { m_frameId = id; }
	/// Get the frame ID.
	const std::string& getFrameId() const { return m_frameId; }

	/// Set the mask ID.
	void setMaskId(const std::string& id) { m_maskId = id; }
	/// Get the mask ID.
	const std::string& getMaskId() const { return m_maskId; }

	/// Set the user descripiton.
	void setUserDescription(const std::string& desc) {
		m_userDescription = desc;
	}
	/// Get the user descripiton.
	const std::string& getUserDescription() const { return m_userDescription; }

	/// Set the exec descripiton.
	void setExecDescription(const std::string& desc) {
		m_execDescription = desc;
	}
	/// Get the exec descripiton.
	const std::string& getExecDescription() const { return m_execDescription; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void copyData(const MapResultRecord& source);
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	time_t m_finishTime;
	unsigned int m_deviceCount;
	unsigned int m_retestCount;
	unsigned int m_abortCount;
	unsigned int m_goodCount;
	unsigned int m_functionalCount;
	std::string m_fabId;
	std::string m_frameId;
	std::string m_maskId;
	std::string m_userDescription;
	std::string m_execDescription;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_MAP_RESULT_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_MAP_RESULT_RECORD_H_
