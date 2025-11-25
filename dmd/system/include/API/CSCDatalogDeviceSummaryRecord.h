#ifndef  _CSC_DATALOG_DEVICE_SUMMARY_RECORD_H_

#include <map>
#include "CSCDatalogSiteRecord.h"

namespace CSC {
namespace Datalog {

class DeviceSummaryRecord : public SiteRecord
/// The device summary record contains the device counts for each site. A
/// record is created for each site at lot end.  The record can be modified
/// in the \p user_lot_end() callback.  Any changes made in \p user_lot_end()
/// will appear in the final datalog.
{
public:
	DeviceSummaryRecord()
	  : SiteRecord(DeviceSummary, Record::DeviceSummaryName),
		m_deviceCount(MissingULong),
		m_retestCount(MissingULong),
		m_abortCount(MissingULong),
		m_goodCount(MissingULong),
		m_functionalCount(MissingULong) {}
	DeviceSummaryRecord(const DeviceSummaryRecord& source)
	  : SiteRecord(source) {
		copyData(source);
	}
	virtual ~DeviceSummaryRecord() {};

	DeviceSummaryRecord& operator=(const DeviceSummaryRecord& source) {
		if (this != &source) {
			SiteRecord::operator=(source);
			copyData(source);
		}
		return *this;
	}

	/// \brief Set device test count.
	///
	/// Set the number of devices tested. Set the count to
	/// CSC::Datalog::MissingLong for no device count.
	void setDeviceCount(unsigned int count) { m_deviceCount = count; }

	/// \brief Get device test count.
	///
	/// Returns the number of devices tested. CSC::Datalog::MissingLong is
	/// returned if this value has not been set.
	unsigned int getDeviceCount() const { return m_deviceCount; }

	/// \brief Set device retest count.
	///
	/// Set the number devices retested. Set the count to
	/// CSC::Datalog::MissingLong for no retest count.
	void setRetestCount(unsigned int count) { m_retestCount = count; }

	/// \brief Get device retest count.
	///
	/// Returns the number of devices retested. CSC::Datalog::MissingLong is
	/// returned if this value has not been set.
	unsigned int getRetestCount() const { return m_retestCount; }

	/// \brief Set device abort count.
	///
	/// Set the number aborted device tests. Set the count to
	/// CSC::Datalog::MissingLong for no abort count.
	void setAbortCount(unsigned int count) { m_abortCount = count; }

	/// \brief Get device abort count.
	///
	/// Returns the number aborted devices. CSC::Datalog::MissingLong
	/// is returned if this value has not been set.
	unsigned int getAbortCount() const { return m_abortCount; }

	/// \brief Set good device count.
	///
	/// Set the number of good (passed) devices. Set the count to
	/// CSC::Datalog::MissingLong for no good count.
	void setGoodCount(unsigned int count) { m_goodCount = count; }

	/// \brief Get good device count.
	///
	/// Returns the number of good (passed) devices. CSC::Datalog::MissingLong
	/// is returned if this value has not been set.
	unsigned int getGoodCount() const { return m_goodCount; }

	/// \brief Set functional device count.
	///
	/// Set the number of functional devices. Set the count to
	/// CSC::Datalog::MissingLong for no functional count.
	void setFunctionalCount(unsigned int count) { m_functionalCount = count; }

	/// \brief Get functional device count.
	///
	/// Returns the number of functional devices. CSC::Datalog::MissingLong
	/// is returned if this value has not been set.
	unsigned int getFunctionalCount() const { return m_functionalCount; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void copyData(const DeviceSummaryRecord& source);
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	unsigned int m_deviceCount;
	unsigned int m_retestCount;
	unsigned int m_abortCount;
	unsigned int m_goodCount;
	unsigned int m_functionalCount;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC


#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_DEVICE_SUMMARY_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_DEVICE_SUMMARY_RECORD_H_
