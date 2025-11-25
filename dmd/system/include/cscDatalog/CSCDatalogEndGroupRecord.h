#ifndef  _CSC_DATALOG_END_GROUP_RECORD_H_

#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class EndGroupRecord : public Record
{
public:
	EndGroupRecord()
	  : Record(EndGroup, Record::EndGroupName),
		m_groupType(NoRecordType) {}
	EndGroupRecord(RecordType groupType)
	  : Record(EndGroup, EndGroupName),
		m_groupType(groupType) {}
	EndGroupRecord(const EndGroupRecord& source) : Record(source) {
		m_groupType = source.m_groupType;
	}
	virtual ~EndGroupRecord() {}

	EndGroupRecord& operator=(const EndGroupRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			m_groupType = source.m_groupType;
		}
		return *this;
	}

	void setGroupType(RecordType type) { m_groupType = type; }
	RecordType getGroupType() const { return m_groupType; }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	RecordType m_groupType;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_END_GROUP_RECORD_H_
#endif //_CSC_DATALOG_END_GROUP_RECORD_H_
