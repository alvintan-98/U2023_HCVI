#ifndef  _CSC_DATALOG_PRINT_RECORD_H_

#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class PrintRecord : public Record
{
public:
	PrintRecord()
	  : Record(Print, Record::PrintName) {}
	PrintRecord(const PrintRecord& source) : Record(source) { }
	virtual ~PrintRecord() {}

	PrintRecord& operator=(const PrintRecord& source) {
		if (this != &source) {
			Record::operator=(source);
		}
		return *this;
	}

	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);

private:
	virtual void marshal(void *DOMdoc, void *rootNode) const {}
	virtual void unmarshal(void *rootNode) {}
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_PRINT_RECORD_H_
#endif //_CSC_DATALOG_PRINT_RECORD_H_
