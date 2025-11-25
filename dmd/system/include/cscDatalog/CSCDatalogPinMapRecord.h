#ifndef  _CSC_DATALOG_PIN_MAP_RECORD_H_

#include <map>
#include <vector>
#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class Pin;

#ifndef  DOXYGEN_SHOULD_SKIP_THIS

class PinMapRecord : public Record
{
public:
	PinMapRecord()
	  : Record(PinMap, Record::PinMapName) {}
	PinMapRecord(const PinMapRecord& source) : Record(source) {
		m_siteNumbers = source.m_siteNumbers;
		m_pins = source.m_pins;
	}
	virtual ~PinMapRecord() {}

	PinMapRecord& operator=(const PinMapRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			m_siteNumbers = source.m_siteNumbers;
			m_pins = source.m_pins;
		}
		return *this;
	}

	void addSiteNumber(unsigned int site) { m_siteNumbers.push_back(site); }
	std::vector<unsigned int>getSiteNumbers() const { return m_siteNumbers; }
	void resetSiteNumbers() { m_siteNumbers.clear(); }

	void addPin(const Pin& pin) { m_pins.push_back(pin); }
	size_t getNumPins() const { return m_pins.size(); }
	void resetPins() { m_pins.clear(); }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	std::vector<unsigned int>m_siteNumbers;
	std::vector<Pin>m_pins;
};

#endif //DOXYGEN_SHOULD_SKIP_THIS

class Pin
{
public:
	Pin() : m_type(NoPinType) {}
	Pin(const Pin& source) {
		m_name = source.m_name;
		m_type = source.m_type;
		m_logicalName = source.m_logicalName;
		m_resourceNames = source.m_resourceNames;
		m_chassises = source.m_chassises;
		m_slots = source.m_slots;
		m_channels = source.m_channels;
	}
	~Pin() {}

	Pin& operator=(const Pin& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_type = source.m_type;
			m_logicalName = source.m_logicalName;
			m_resourceNames = source.m_resourceNames;
			m_chassises = source.m_chassises;
			m_slots = source.m_slots;
			m_channels = source.m_channels;
		}
		return *this;
	}

	/// Set pin name.
	void setName(const std::string& name) { m_name = name; }
	/// Get pin name.
	const std::string& getName() const { return m_name; }

	/// Set pin type.
	void setType(PinType type) { m_type = type; }
	/// Get pin type.
	PinType getType() const { return m_type; }

	/// \brief Add resource name
	///
	/// \param [in] site Zero-based site number.
	/// \param [in] name Resource name for this pin for this site.
	/// \return void
	void addResourceName(unsigned int site, const std::string& name) {
		m_resourceNames[site] = name;
	}
	
	/// \brief Get resource names.
	///
	/// Get the resource names for all defined sites.
	/// \retval "const std::map<unsigned int,std::string>&" A constant
	///   reference to all defined resource names indexed by zero-based
	///   site number.
	const std::map<unsigned int,std::string>& getResourceNames() const {
		return m_resourceNames;
	}

	/// \brief Add chassis number.
	///
	/// \param [in] site Zero-based site number.
	/// \param [in] chassis Chassis number for this pin for this site.
	/// \return void
	void addChassis(unsigned int site, unsigned int chassis) {
		m_chassises[site] = chassis;
	}
	
	/// \brief Get chassis numbers.
	///
	/// Get the chassis numbers for all defined sites.
	/// \retval "const std::map<unsigned int,unsigned int>&" A constant
	///   reference to all defined chassis numbers indexed by zero-based
	///   site number.
	const std::map<unsigned int,unsigned int>& getChassises() const {
		return m_chassises;
	}

	/// \brief Add slot number.
	///
	/// \param [in] site Zero-based site number.
	/// \param [in] slot Slot number for this pin for this site.
	/// \return void
	void addSlot(unsigned int site, unsigned int slot) {
		m_slots[site] = slot;
	}
	
	/// \brief Get slot numbers.
	///
	/// Get the slot numbers for all defined sites.
	/// \retval "const std::map<unsigned int,unsigned int>&" A constant
	///   reference to all defined slot numbers indexed by zero-based
	///   site number.
	const std::map<unsigned int,unsigned int>& getSlots() const {
		return m_slots;
	}

	/// \brief Add channel number.
	///
	/// \param [in] site Zero-based site number.
	/// \param [in] channel Channel number for this pin for this site.
	/// \return void
	void addChannel(unsigned int site, unsigned int channel) {
		m_channels[site] = channel;
	}
	/// \brief Get channel number.
	///
	/// \param [in] site Zero-based site number.
	/// \retval unsigned int The channel number for this site. If not set,
	///   CSC::Datalog::MissingUInt is returned.
	unsigned int getChannel(unsigned int site) const;
	/// \brief Get channel numbers.
	///
	/// Get the channel numbers for all defined sites.
	/// \retval "const std::map<unsigned int,unsigned int>&" A constant
	///   reference to all defined channel numbers indexed by zero-based
	///   site number.
	const std::map<unsigned int,unsigned int>& getChannels() const {
		return m_channels;
	}

	/// \brief Set logical pin name.
	///
	/// Set the logical name for this pin. For Sapphire D Series, the
	/// pin name and the logical pin name are the same.
	/// \param [in] name The logical pin name.
	/// \return void
	/// \see CSC::Datalog::Pin::setName
	void setLogicalName(const std::string& name) { m_logicalName = name; }
	/// Get logical pin name.
	const std::string& getLogicalName() const { return m_logicalName; }


#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void marshal(void *DOMdoc, void *rootNode) const;
	void unmarshal(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	std::string m_name;
	PinType m_type;
	std::string m_logicalName;
	std::map<unsigned int,std::string>m_resourceNames;
	std::map<unsigned int,unsigned int>m_chassises;
	std::map<unsigned int,unsigned int>m_slots;
	std::map<unsigned int,unsigned int>m_channels;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_PIN_MAP_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_PIN_MAP_RECORD_H_
