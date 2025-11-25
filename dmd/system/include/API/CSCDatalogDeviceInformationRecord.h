#ifndef  _CSC_DATALOG_DEVICE_INFORMATION_RECORD_H_

#include "CSCDatalogDeviceRecord.h"

namespace CSC {
namespace Datalog {

class DeviceInformationRecord : public DeviceRecord
/// A device information record is created for every device before the device
/// test is started.  The record can be modified in the \p user_device_start()
/// callback. Any changes made in \p user_device_start() will appear in the
/// final datalog.  Any changes made to this record will appear in the
/// corresponding device result record.
{
public:
	DeviceInformationRecord()
	  : DeviceRecord(DeviceInformation, Record::DeviceInformationName) {}
	DeviceInformationRecord(const DeviceInformationRecord& source)
	  : DeviceRecord(source) { }
	virtual ~DeviceInformationRecord() {}

	DeviceInformationRecord& operator=(const DeviceInformationRecord& source) {
		if (this != &source) {
			DeviceRecord::operator=(source);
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
#define  _CSC_DATALOG_DEVICE_INFORMATION_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_DEVICE_INFORMATION_RECORD_H_
