#ifndef  _CSC_DATALOG_TEXT_RECORD_H_

#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class TextRecord : public Record
{
public:
	TextRecord()
	  : Record(Text, Record::TextName) {}
	TextRecord(const std::string& text)
	  : Record(Text, Record::TextName),
		m_text(text) {}
	TextRecord(const TextRecord& source) : Record(source) {
		m_text = source.m_text;
	}
	virtual ~TextRecord() {}

	TextRecord& operator=(const TextRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			m_text = source.m_text;
		}
		return *this;
	}

	void setText(const std::string text) { m_text = text; }
	const std::string& getText() const { return m_text; }

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const {}
	virtual void unmarshal(void *rootNode) {}

	std::string m_text;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_TEXT_RECORD_H_
#endif //_CSC_DATALOG_TEXT_RECORD_H_
