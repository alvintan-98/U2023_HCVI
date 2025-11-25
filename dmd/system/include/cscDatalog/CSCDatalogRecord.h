#ifndef  _CSC_DATALOG_RECORD_H_

#include <map>
#include <string>
#include "CSCDatalogDefs.h"

namespace CSC {
namespace Datalog {

class Record
{
public:
	Record(RecordType type, const std::string& name)
	  : m_recordType(type),
		m_recordName(name) {}
	Record(const Record& source) {
		m_recordType = source.m_recordType;
		m_recordName = source.m_recordName;
	}
	virtual ~Record() {}

	Record& operator=(const Record& source) {
		if (this != &source) {
			m_recordType = source.m_recordType;
			m_recordName = source.m_recordName;
		}
		return *this;
	}

	RecordType getRecordType() const { return m_recordType; }
	const std::string& getRecordName() const { return m_recordName; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	// To avoid dependencies on Xerces-c header files, use opaque pointers
	// for all DOM classes.
	//
	// DOMNode *toXML(DOMDocument *DOMdoc)
	virtual void *toXML(void *DOMdoc) const = 0;
	// void fromXML(DOMNode *rootNode)
	virtual void fromXML(void *rootNode) = 0;

	static const std::string BinMapName;
	static const std::string DeviceInformationName;
	static const std::string DeviceResultName;
	static const std::string DeviceSummaryName;
	static const std::string EDAFeedbackName;
	static const std::string EndGroupName;
	static const std::string FlushName;
	static const std::string FunctionalTestName;
	static const std::string HardBinSummaryName;
	static const std::string LotInformationName;
	static const std::string LotResultName;
	static const std::string MapConfigurationName;
	static const std::string MapInformationName;
	static const std::string MapResultName;
	static const std::string ParametricTestName;
	static const std::string PinGroupName;
	static const std::string PinMapName;
	static const std::string PrintName;
	static const std::string SiteInformationName;
	static const std::string SoftBinSummaryName;
	static const std::string SortOrderName;
	static const std::string SublotInformationName;
	static const std::string SublotResultName;
	static const std::string TestSummaryName;
	static const std::string TextName;

	static Record *copyRecord(const Record& source);

	// Record *getXMLRecord(DOMNode *rootNode)
	static Record *getXMLRecord(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

protected:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	// DOMNode *createRootNode(DOMDocument *DOMDoc)
	void *createRootNode(void *DOMdoc) const;

	// void marshal(DOMDocument *DOMdoc, DOMNode *rootNode)
	virtual void marshal(void *DOMdoc, void *rootNode) const = 0;

	// void unmarshal(DOMNode *rootNode)
	virtual void unmarshal(void *rootNode) = 0;

	RecordType m_recordType;
	std::string m_recordName;

	static std::map<std::string,RecordType>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_RECORD_H_
