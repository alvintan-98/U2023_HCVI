#ifndef  _CSC_DATALOG_DEVICE_RESULT_RECORD_H_

#include <map>
#include "CSCDatalogDeviceRecord.h"

namespace CSC {
namespace Datalog {

class DeviceResultRecord : public DeviceRecord
/// One device result record is created at the end of testing each device.
/// The record can be modified in the \p user_device_end() callback. Any
/// changes made in \p user_device_end() will appear in the final datalog.
{
public:
	DeviceResultRecord()
	  : DeviceRecord(DeviceResult, Record::DeviceResultName),
		//m_retest(false),
		m_abort(false),
		m_status(NoTestStatus),
		m_numberOfTests(MissingUInt),
		m_hardBinNumber(MissingUInt),
		m_hardBinType(NoBinType),
		m_softBinNumber(MissingUInt),
		m_softBinType(NoBinType),
		m_testTime(MissingULongLong) {}
	DeviceResultRecord(const DeviceResultRecord& source)
	  : DeviceRecord(source) {
		copyData(source);
	}
	DeviceResultRecord(const DeviceRecord& source)
	  : DeviceRecord(source),
		//m_retest(false),
		m_abort(false),
		m_status(NoTestStatus),
		m_numberOfTests(MissingUInt),
		m_hardBinNumber(MissingUInt),
		m_hardBinType(NoBinType),
		m_softBinNumber(MissingUInt),
		m_softBinType(NoBinType),
		m_testTime(MissingULongLong) {
		m_recordType = DeviceResult;
		m_recordName = DeviceResultName;
	}
	virtual ~DeviceResultRecord() {}

	DeviceResultRecord& operator=(const DeviceResultRecord& source) {
		if (this != &source) {
			DeviceRecord::operator=(source);
			copyData(source);
		}
		return *this;
	}

#if 0  //move to CSCDatalogSiteRecord.h
	/// Set device retest flag.
	void setRetest(bool retest) { m_retest = retest; }

	/// \brief Get device retest flag.
	///
	/// Returns the rest flag.  If \p true, this record is for a retested
	/// device.
	bool getRetest() const { return m_retest; }
#endif
	/// Set device abort flag.
	void setAbort(bool abort) { m_abort = abort; }

	/// \brief Get device abort flag.
	///
	/// Returns the device abort flag. If \p true, the device test was
	/// abnormally terminated. If an unhandled exception caused the
	/// termination, the text of the exception is in the device description.
	bool getAbort() const { return m_abort; }

	/// \brief Set device test status
	///
	/// Set the test status of this device. Set to CSC::Datalog::NoTestStatus
	/// is no pass/fail decision was determined on this device.
	void setStatus(TestStatus status) { m_status = status; }

	/// \brief Get device test status.
	///
	/// Returns the device test status. CSC::Datalog::NoTestStatus is returned
	/// if no pass/fail decision was determined on this device,
	TestStatus getStatus() const { return m_status; }

	/// \brief Set number of tests.
	///
	/// Set the number of tests executed on this device. Set to
	/// CSC::Datalog::MissingUInt for no tests.
	void setNumberOfTests(unsigned int number) { m_numberOfTests = number; }

	/// \brief Get number of tests.
	///
	/// Returns the number of tests executed on this device.
	/// CSC::Datalog::MissingUInt is returned if no tests were run on this
	/// device.
	unsigned int getNumberOfTests() const { return m_numberOfTests; }

	/// \brief Set hard bin number.
	///
	/// Set the hard bin number.  Set to CSC::Datalog::MissingUInt for no
	/// bin.
	void setHardBinNumber(unsigned int number) { m_hardBinNumber = number; }

	/// \brief Get hard bin number.
	///
	/// Returns the hard bin number.  CSC::Datalog::MissingUInt is returned if		/// no bin was determined for this device.
	unsigned int getHardBinNumber() const { return m_hardBinNumber; }

	/// Set hard bin name.
	void setHardBinName(const std::string& name) { m_hardBinName = name; }
	/// Get hard bin name.
	const std::string& getHardBinName() const { return m_hardBinName; }

	/// \brief Set hard bin type.
	///
	/// Set the hard bin number. Set the value to CSC::Datalog::MissingUInt
	/// for no hard bin number.
	void setHardBinType(BinType type) { m_hardBinType = type; }

	/// \brief Get hard bin type.
	///
	/// Returns the hard bin type. CSC::Datalog::NoBinType is returned if no
	/// bin was determined for this device.
	BinType getHardBinType() const { return m_hardBinType; }

	/// \brief Set soft bin number.
	///
	/// Set the soft bin number.  Set to CSC::Datalog::MissingUInt for no
	/// bin.
	void setSoftBinNumber(unsigned int number) { m_softBinNumber = number; }

	/// \brief Get soft bin number.
	///
	/// Returns the soft bin number.  CSC::Datalog::MissingUInt is returned if		/// no bin was determined for this device.
	unsigned int getSoftBinNumber() const { return m_softBinNumber; }

	/// Set soft bin name.
	void setSoftBinName(const std::string& name) { m_softBinName = name; }
	/// Get soft bin name.
	const std::string& getSoftBinName() const { return m_softBinName; }

	/// \brief Set soft bin type.
	///
	/// Set the soft bin number. Set the value to CSC::Datalog::MissingUInt
	/// for no soft bin number.
	void setSoftBinType(BinType type) { m_softBinType = type; }

	/// \brief Get soft bin type.
	///
	/// Returns the soft bin type. CSC::Datalog::NoBinType is returned if no
	/// bin was determined for this device.
	BinType getSoftBinType() const { return m_softBinType; }

	/// \brief Set test time
	///
	/// Set the elapsed test time in microseconds. Set the value to
	/// CSC::Datalog::MissingULongLong for no test time.
	void setTestTime(unsigned long long microSeconds) {
		m_testTime = microSeconds;
	}

	/// \brief Get test time
	///
	/// Returns the elapsed test time in microseconds.
	/// CSC::Datalog::MissingULongLong is returned if this value has not
	/// been set.
	unsigned long long getTestTime() const { return m_testTime; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void copyData(const DeviceResultRecord& source);
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	//bool m_retest;
	bool m_abort;
	TestStatus m_status;
	unsigned int m_numberOfTests;
	unsigned int m_hardBinNumber;
	std::string m_hardBinName;
	BinType m_hardBinType;
	unsigned int m_softBinNumber;
	std::string m_softBinName;
	BinType m_softBinType;
	unsigned long long m_testTime;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_DEVICE_RESULT_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_DEVICE_RESULT_RECORD_H_
