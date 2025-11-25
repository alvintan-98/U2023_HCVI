#ifndef  _CSC_DATALOG_MAP_INFORMATION_RECORD_H_

#include "CSCDatalogMapRecord.h"

namespace CSC {
namespace Datalog {

class MapInformationRecord : public MapRecord
/// One map information record is created at the start of each map. The
/// record can be modified in the \p user_map_start() callback.  Any changes
/// made in \p user_map_start() will appear in the final datalog.  Any
/// changes made to this record will appear in the corresponding map
/// result record.
{
public:
	MapInformationRecord()
	  : MapRecord(MapInformation, Record::MapInformationName) {}
	MapInformationRecord(const MapInformationRecord& source)
	  : MapRecord(source) {}
	virtual ~MapInformationRecord() {}

	MapInformationRecord& operator=(const MapInformationRecord& source) {
		if (this != &source) {
			MapRecord::operator=(source);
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
#define  _CSC_DATALOG_MAP_INFORMATION_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_MAP_INFORMATION_RECORD_H_
