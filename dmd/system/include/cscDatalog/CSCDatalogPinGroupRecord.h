#ifndef  _CSC_DATALOG_PIN_GROUP_RECORD_H_

#include <vector>
#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class PinGroupRecord : public Record
{
public:
	PinGroupRecord()
	  : Record(PinGroup, Record::PinGroupName) {}
	PinGroupRecord(const PinGroupRecord& source) : Record(source) {
		m_name = source.m_name;
		m_members = source.m_members;
	}
	virtual ~PinGroupRecord() {}

	PinGroupRecord& operator=(const PinGroupRecord&
	  source) {
		if (this != &source) {
			Record::operator=(source);
			m_name = source.m_name;
			m_members = source.m_members;
		}
		return *this;
	}

	void setName(const std::string& name) {  m_name = name; }
	const std::string& getName() const { return m_name; }

	void addMember(const std::string& member) { m_members.push_back(member); }
	size_t getNumMembers() const { return m_members.size(); }
	const std::string& getMember(size_t number) const {
		return m_members.at(number);
	}
	std::vector<std::string>getMembers() const { return m_members; };
	void resetMembers() { m_members.clear(); }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	std::string m_name;
	std::vector<std::string>m_members;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_PIN_GROUP_RECORD_H_
#endif //_CSC_DATALOG_PIN_GROUP_RECORD_H_
