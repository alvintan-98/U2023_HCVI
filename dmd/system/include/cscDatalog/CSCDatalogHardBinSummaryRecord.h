#ifndef  _CSC_DATALOG_HARD_BIN_SUMMARY_RECORD_H_

#include "CSCDatalogBinSummaryRecord.h"

namespace CSC {
namespace Datalog {

class HardBinSummaryRecord : public BinSummaryRecord
/// The hard bin summary record contains the summary information for a hard
/// bin. A record is created for each site for every hard bin at lot end. The
/// record can be modified in the \p user_lot_end() callback.  Any changes
/// made in \p user_lot_end() will appear in the final datalog.
{
public:
	HardBinSummaryRecord()
	  : BinSummaryRecord(HardBinSummary, Record::HardBinSummaryName) {}
	HardBinSummaryRecord(const HardBinSummaryRecord& source)
	  : BinSummaryRecord(source) {}
	virtual ~HardBinSummaryRecord() {}

	HardBinSummaryRecord& operator=(const HardBinSummaryRecord& source) {
		if (this != &source) {
			BinSummaryRecord::operator=(source);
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
#define  _CSC_DATALOG_HARD_BIN_SUMMARY_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_HARD_BIN_SUMMARY_RECORD_H_
