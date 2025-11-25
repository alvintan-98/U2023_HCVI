#ifndef  _CSC_DATALOG_SITE_INFORMATION_RECORD_H_

#include <map>
#include <vector>
#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class SiteInformationRecord : public Record
/// The site information record contains information about the sites and the
/// robot. One record is created at lot start. The record can be modified in
/// the \p user_lot_start() callback. Any changes made in \p user_lot_start()
/// will appear in the final datalog.
{
public:
	SiteInformationRecord()
	  : Record(SiteInformation, Record::SiteInformationName) {}
	SiteInformationRecord(const SiteInformationRecord& source)
	  : Record(source) {
		copyData(source);
	}
	virtual ~SiteInformationRecord() {}

	SiteInformationRecord& operator=(const SiteInformationRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			copyData(source);
		}
		return *this;
	}

	/// Add a site number.
	void addSiteNumber(unsigned int site) { m_siteNumbers.push_back(site); }
	/// Get the list of site numbers for this lot.
	std::vector<unsigned int>getSiteNumbers() const { return m_siteNumbers; }
	/// Reset (clear) the site number list.
	void resetSiteNumbers() { m_siteNumbers.clear(); }

	/// Get the number of sites.
	size_t getNumberOfSites() const { return m_siteNumbers.size(); }

	/// Set the handler type.
	void setHandlerType(const std::string& type) { m_handlerType = type; }
	/// Get the handler type.
	const std::string& getHandlerType() const { return m_handlerType; }

	/// Set the handler ID.
	void setHandlerId(const std::string& id) { m_handlerId = id; }
	/// Get the handler ID.
	const std::string& getHandlerId() const { return m_handlerId; }

	/// Set the probe card type.
	void setProbeCardType(const std::string& type) { m_probeCardType = type; }
	/// Get the probe card type.
	const std::string& getProbeCardType() const { return m_probeCardType; }

	/// Set the probe card ID.
	void setProbeCardId(const std::string& id) { m_probeCardId = id; }
	/// Get the probe card ID.
	const std::string& getProbeCardId() const { return m_probeCardId; }

	/// Set the load board type.
	void setLoadBoardType(const std::string& type) { m_loadBoardType = type; }
	/// Get the load board type.
	const std::string& getLoadBoardType() const { return m_loadBoardType; }

	/// Set the load board ID.
	void setLoadBoardId(const std::string& id) { m_loadBoardId = id; }
	/// Get the load board ID.
	const std::string& getLoadBoardId() const { return m_loadBoardId; }

	/// Set the DIB board type.
	void setDibBoardType(const std::string& type) { m_dibBoardType = type; }
	/// Get the DIB board type.
	const std::string& getDibBoardType() const { return m_dibBoardType; }

	/// Set the DIB board ID.
	void setDibBoardId(const std::string& id) { m_dibBoardId = id; }
	/// Get the DIB board ID.
	const std::string& getDibBoardId() const { return m_dibBoardId; }

	/// Set the interface cable type.
	void setCableType(const std::string& type) { m_cableType = type; }
	/// Get the interface cable type.
	const std::string& getCableType() const { return m_cableType; }

	/// Set the interface cable ID.
	void setCableId(const std::string& id) { m_cableId = id; }
	/// Get the interface cable ID.
	const std::string& getCableId() const { return m_cableId; }

	/// Set the handler contactor type.
	void setContactorType(const std::string& type) { m_contactorType = type; }
	/// Get the handler contactor type.
	const std::string& getContactorType() const { return m_contactorType; }

	/// Set the handler contactor ID.
	void setContactorId(const std::string& id) { m_contactorId = id; }
	/// Get the handler contactor ID.
	const std::string& getContactorId() const { return m_contactorId; }

	/// Set the laser type.
	void setLaserType(const std::string& type) { m_laserType = type; }
	/// Get the laser type.
	const std::string& getLaserType() const { return m_laserType; }

	/// Set the laser ID.
	void setLaserId(const std::string& id) { m_laserId = id; }
	/// Get the laser ID.
	const std::string& getLaserId() const { return m_laserId; }

	/// Set the extra equipment type.
	void setExtraType(const std::string& type) { m_extraType = type; }
	/// Get the extra equipment type.
	const std::string& getExtraType() const { return m_extraType; }

	/// Set the extra equipment ID.
	void setExtraId(const std::string& id) { m_extraId = id; }
	/// Get the extra equipment ID.
	const std::string& getExtraId() const { return m_extraId; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void copyData(const SiteInformationRecord& source);
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	std::vector<unsigned int>m_siteNumbers;
	std::string m_handlerType;
	std::string m_handlerId;
	std::string m_probeCardType;
	std::string m_probeCardId;
	std::string m_loadBoardType;
	std::string m_loadBoardId;
	std::string m_dibBoardType;
	std::string m_dibBoardId;
	std::string m_cableType;
	std::string m_cableId;
	std::string m_contactorType;
	std::string m_contactorId;
	std::string m_laserType;
	std::string m_laserId;
	std::string m_extraType;
	std::string m_extraId;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_SITE_INFORMATION_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_SITE_INFORMATION_RECORD_H_
