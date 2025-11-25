#ifndef  _CSC_DATALOG_BIN_MAP_RECORD_H_

#include <map>
#include <vector>
#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class Bin;

#ifndef  DOXYGEN_SHOULD_SKIP_THIS

class BinMapRecord : public Record
{
public:
	BinMapRecord()
	  : Record(BinMap, Record::BinMapName) {}
	BinMapRecord(const BinMapRecord& source) : Record(source) {
		m_hardBins = source.m_hardBins;
		m_softBins = source.m_softBins;
	}
	virtual ~BinMapRecord() {}

	BinMapRecord& operator=(const BinMapRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			m_hardBins = source.m_hardBins;
			m_softBins = source.m_softBins;
		}
		return *this;
	}

	void addHardBin(const Bin& bin) { m_hardBins.push_back(bin); }
	size_t getNumHardBins() const { return m_hardBins.size(); }
	void resetHardBins() { m_hardBins.clear(); }

	void addSoftBin(const Bin& bin) { m_softBins.push_back(bin); }
	size_t getNumSoftBins() const { return m_softBins.size(); }
	void resetSoftBins() { m_softBins.clear(); }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	std::vector<Bin>m_hardBins;
	std::vector<Bin>m_softBins;
};

#endif //DOXYGEN_SHOULD_SKIP_THIS

class Bin
{
public:
	Bin()
	  : m_number(MissingUInt),
		m_type(NoBinType) {}
	Bin(const std::string& name, unsigned int number, BinType type,
	  const std::string& description)
	  : m_name(name),
		m_number(number),
		m_type(type),
		m_description(description) {}
	Bin(const Bin& source) {
		m_name = source.m_name;
		m_number = source.m_number;
		m_type = source.m_type;
		m_description = source.m_description;
	}
	~Bin() {}

	Bin& operator=(const Bin& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_number = source.m_number;
			m_type = source.m_type;
			m_description = source.m_description;
		}
		return *this;
	}

	/// Set bin name.
	void setName(const std::string& name) { m_name = name; }
	/// Get bin name.
	const std::string& getName() const { return m_name; }

	/// Set bin number.
	void setNumber(unsigned int number) { m_number = number; }
	/// Get bin number.
	unsigned int getNumber() const { return m_number; }

	/// Set bin type.
	void setType(BinType type) { m_type = type; }
	/// Get bin type.
	BinType getType() const { return m_type; }

	/// Set bin description.
	void setDescription(const std::string& description) {
		m_description = description;
	}
	/// Get bin description.
	const std::string& getDescription() const { return m_description; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void marshal(void *DOMdoc, void *rootNode) const;
	void unmarshal(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	std::string m_name;
	unsigned int m_number;
	BinType m_type;
	std::string m_description;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_BIN_MAP_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_BIN_MAP_RECORD_H_
