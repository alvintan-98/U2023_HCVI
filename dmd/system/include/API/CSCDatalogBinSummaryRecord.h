#ifndef  _CSC_DATALOG_BIN_SUMMARY_RECORD_H_

#include <map>
#include "CSCDatalogSiteRecord.h"

namespace CSC {
namespace Datalog {

class BinSummaryRecord : public SiteRecord
{
public:
	BinSummaryRecord(RecordType type, const std::string& name)
	  : SiteRecord(type, name),
		m_number(MissingUInt),
		m_type(NoBinType),
		m_deviceCount(MissingULong) {}
	BinSummaryRecord(const BinSummaryRecord& source) : SiteRecord(source) {
		m_number = source.m_number;
		m_name = source.m_name;
		m_type = source.m_type;
		m_description = source.m_description;
		m_deviceCount = source.m_deviceCount;
	}
	virtual ~BinSummaryRecord() {};

	BinSummaryRecord& operator=(const BinSummaryRecord& source) {
		if (this != &source) {
			SiteRecord::operator=(source);
			m_number = source.m_number;
			m_name = source.m_name;
			m_type = source.m_type;
			m_description = source.m_description;
			m_deviceCount = source.m_deviceCount;
		}
		return *this;
	}

	/// Set the bin number.
	void setNumber(unsigned int number) { m_number = number; }
	/// Get the bin number.
	unsigned int getNumber() const { return m_number; }

	/// Set the bin name.
	void setName(const std::string& name) { m_name = name; }
	/// Get the bin name.
	const std::string& getName() const { return m_name; }

	/// Set the bin type.
	void setType(BinType type) { m_type = type; }
	/// Get the bin type.
	BinType getType() const { return m_type; }

	/// Set the bin description.
	void setDescription(const std::string& description) {
		m_description = description;
	}
	/// Get the bin description.
	const std::string& getDescription() const { return m_description; }

	/// \brief Set bin device count
	///
	/// Set the number of devices binned to this bin for this site.  Set to
	/// CSC::Datalog::MissingULong for no devices.
	void setDeviceCount(unsigned int count) { m_deviceCount = count; }

	/// \brief Get bin device count
	///
	/// Returns the number of devices binned to this bin for this site.
	/// CSC::Datalog::MissingULong is returned if no devices were binned to
	/// this bin.
	unsigned int getDeviceCount() const { return m_deviceCount; }

protected:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	unsigned int m_number;
	std::string m_name;
	BinType m_type;
	std::string m_description;
	unsigned int m_deviceCount;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_BIN_SUMMARY_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_BIN_SUMMARY_RECORD_H_
