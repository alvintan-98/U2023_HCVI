#ifndef  _CSC_DATALOG_FLUSH_RECORD_H_

#include "CSCDatalogRecord.h"
#include <string>
#include <time.h>

namespace CSC {
namespace Datalog {

class FlushRecord : public Record
{
public:
	FlushRecord()
	  : Record(Flush, Record::FlushName) {}
	FlushRecord(const FlushRecord& source) : Record(source) { }
	virtual ~FlushRecord() {}

	FlushRecord& operator=(const FlushRecord& source) {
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

#define  _CSC_DATALOG_FLUSH_RECORD_H_
#endif //_CSC_DATALOG_FLUSH_RECORD_H_
