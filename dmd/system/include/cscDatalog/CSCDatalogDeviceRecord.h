#ifndef  _CSC_DATALOG_DEVICE_RECORD_H_

#include <map>
#include "CSCDatalogSiteRecord.h"

namespace CSC {
namespace Datalog {

class DeviceRecord : public SiteRecord
{
public:
	DeviceRecord(RecordType type, const std::string& name)
	  : SiteRecord(type, name),
		m_xCoordinate(MissingLong),
		m_yCoordinate(MissingLong),
		m_zCoordinate(MissingLong) {}
	DeviceRecord(const DeviceRecord& source) : SiteRecord(source) {
		m_id = source.m_id;
		m_xCoordinate = source.m_xCoordinate;
		m_yCoordinate = source.m_yCoordinate;
		m_zCoordinate = source.m_zCoordinate;
		m_description = source.m_description;
	}
	virtual ~DeviceRecord() {}

	DeviceRecord& operator=(const DeviceRecord& source) {
		if (this != &source) {
			SiteRecord::operator=(source);
			m_id = source.m_id;
			m_xCoordinate = source.m_xCoordinate;
			m_yCoordinate = source.m_yCoordinate;
			m_zCoordinate = source.m_zCoordinate;
			m_description = source.m_description;
		}
		return *this;
	}

	/// Set device Id (serial number).
	void setId(const std::string& id) { m_id = id; }
	/// Get device Id (serial number).
	const std::string& getId() const { return m_id; }

	/// \brief Set device X coordinate.
	///
	/// Set the map X coordinate.  Set the value to CSC::Datalog::MissingLong
	/// for no X map coordinate.
	void setXCoordinate(signed int coordinate) { m_xCoordinate = coordinate; }

	/// \brief Get device X coordinate
	///
	/// Returns the X map coordinate.  Map testing only. Otherwise,
	/// CSC::Datalog::MissingLong is returned.
	signed int getXCoordinate() const { return m_xCoordinate; }

	/// \brief Set device Y coordinate.
	///
	/// Set the map Y coordinate.  Set the value to CSC::Datalog::MissingLong
	/// for no Y map coordinate.
	void setYCoordinate(signed int coordinate) { m_yCoordinate = coordinate; }

	/// \brief Get device Y coordinate.
	///
	/// Returns the Y map coordinate.  Map testing only. Otherwise,
	/// CSC::Datalog::MissingLong is returned.
	signed int getYCoordinate() const { return m_yCoordinate; }

	/// \brief Set device Z coordinate.
	///
	/// Set the map Z coordinate.  Set the value to CSC::Datalog::MissingLong
	/// for no Z map coordinate.
	void setZCoordinate(signed int coordinate) { m_zCoordinate = coordinate; }

	/// \brief Get device Z coordinate.
	///
	/// Returns the Z map coordinate.  Map testing only and only for
	/// technologies, which support a Z, coordinate. Otherwise,
	/// CSC::Datalog::MissingLong is returned.
	signed int getZCoordinate() const { return m_zCoordinate; }

	/// Get device description.
	void setDescription(const std::string& desc) { m_description = desc; }
	/// Set device description.
	const std::string& getDescription() const { return m_description; }

protected:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	std::string m_id;
	signed int m_xCoordinate;
	signed int m_yCoordinate;
	signed int m_zCoordinate;
	std::string m_description;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_DEVICE_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_DEVICE_RECORD_H_
