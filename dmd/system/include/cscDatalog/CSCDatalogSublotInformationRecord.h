#ifndef  _CSC_DATALOG_SUBLOT_INFORMATION_RECORD_H_

#include "CSCDatalogSublotRecord.h"

namespace CSC {
namespace Datalog {

class SublotInformationRecord : public SublotRecord
/// One sublot information record is created at the start of each sublot. The
/// record can be modified in the \p user_sublot_start() callback. Any changes
/// made in \p user_sublot_start() will appear in the final datalog. Any
/// changes made to this record will appear in the corresponding sublot result
/// record.
{
public:
	SublotInformationRecord()
	  : SublotRecord(SublotInformation, Record::SublotInformationName) {}
	SublotInformationRecord(const SublotInformationRecord& source)
	  : SublotRecord(source) {}
	virtual ~SublotInformationRecord() {}

	SublotInformationRecord& operator=(const SublotInformationRecord& source) {
		if (this != &source) {
			SublotRecord::operator=(source);
		}
		return *this;
	}

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_SUBLOT_INFORMATION_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_SUBLOT_INFORMATION_RECORD_H_
