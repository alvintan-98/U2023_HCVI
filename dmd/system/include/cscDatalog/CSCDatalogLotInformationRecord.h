#ifndef  _CSC_DATALOG_LOT_INFORMATION_RECORD_H_

#include <map>
#include "CSCDatalogLotRecord.h"

namespace CSC {
namespace Datalog {

class LotInformationRecord : public LotRecord
/// One lot information record is created at the start of testing for each
/// lot. It contains information about the lot to be tested. The record can
/// be modified in the \p user_lot_start() callback. Any changes made in
/// \p user_lot_start() will appear in the final datalog. Changes to lot ID
/// or start time will appear in the corresponding lot result record.
{
public:
	LotInformationRecord()
	  : LotRecord(LotInformation, Record::LotInformationName),
		m_setupTime(0),
		m_stationNumber(MissingUInt),
		m_testMode(NoTestMode),
		m_retestCode(' '),
		m_protectionCode(' '),
		m_burninTime(MissingUInt),
		m_commandModeCode(' ') {}
	LotInformationRecord(const LotInformationRecord& source)
	  : LotRecord(source) {
		copyData(source);
	}
	virtual ~LotInformationRecord() {}

	LotInformationRecord& operator=(const LotInformationRecord& source) {
		if (this != &source) {
			LotRecord::operator=(source);
			copyData(source);
		}
		return *this;
	}

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	// Internal version of the datalog stream
	const std::string& getVersion() const { return m_version; }
#endif //DOXYGEN_SHOULD_SKIP_THIS

	/// \brief Set lot setup time.
	///
	/// Set the lot setup time. The value of time is in coordinated universal
	/// time (UTC) as returned by time(2), gettimeofday(2), etc. Set the time
	/// to zero for no setup time.
	void setSetupTime(time_t time) { m_setupTime = time; }

	/// \brief Get lot setup time.
	///
	/// Returns the setup time for the lot in coordinated universal time (UTC)
	/// (see time(2)). Zero is returned if this value has not been set.
	time_t getSetupTime() const { return m_setupTime; }

	/// \brief Set tester station number.
	///
	/// Set the tester station number. Set the number to
	/// CSC::Datalog::MissingUInt for no station number.
	void setStationNumber(unsigned int number) { m_stationNumber = number; }

	/// \brief Get tester station number.
	///
	/// Returns the tester station number. CSC::Datalog::MissingUInt is
	/// returned if this value has not been set.
	unsigned int getStationNumber() const { return m_stationNumber; }

	/// \brief Set test mode.
	///
	/// Set the test mode. Set the mode to CSC::Datalog::NoTestMode for no
	/// test mode. 
	void setTestMode(TestMode mode) { m_testMode = mode; }

	/// \brief Get test mode.
	///
	/// Returns the test mode. CSC::Datalog::NoTestMode is returned if this
	/// value has not been set.
	TestMode getTestMode() const { return m_testMode; }

	/// \brief Set lot retest code.
	///
	/// Set the lot retest code. Set the code to the space character for no
	/// retest code.
	void setRetestCode(char code) { m_retestCode = code; }

	/// \brief Get lot retest code.
	///
	/// Returns the lot retest code. The space character is returned if this
	/// value has not been set.
	char getRetestCode() const { return m_retestCode; }

	/// \brief Set data protection code.
	///
	/// Set the data protection code. Set the code to the space character for
	/// no protection code.
	void setProtectionCode(char code) { m_protectionCode = code; }

	/// \brief Get data protection code.
	///
	/// Returns the data protection code. The space character is returned if
	/// this value has not been set.
	char getProtectionCode() const { return m_protectionCode; }

	/// \brief Set burn-in time.
	///
	/// Set the burn-in time in minutes. Set the time to
	/// CSC::Datalog::MissingUInt for no burn-in time.
	void setBurninTime(unsigned int time) { m_burninTime = time; }

	/// \brief Get burn-in time.
	///
	/// Returns the burn-in time in minutes. CSC::Datalog::MissingUInt is
	/// returned if this value has not been set.
	unsigned int getBurninTime() const { return m_burninTime; }
	
	/// \brief Set command mode.
	///
	/// Set the command mode code. Set the code to the space character for
	/// no command mode code.
	void setCommandModeCode(char code) { m_commandModeCode = code; }

	/// \brief Get command mode.
	///
	/// Returns the command mode code. The space character is returned if
	/// this value has not been set.
	char getCommandModeCode() const { return m_commandModeCode; }

	/// Set part type (or product ID).
	void setPartType(const std::string& type) { m_partType = type; }
	/// Get part type (or product ID).
	const std::string& getPartType() const { return m_partType; }

	/// Set test node name (host name).
	void setNodeName(const std::string& name) { m_nodeName = name; }
	/// Get test node name (host name).
	const std::string& getNodeName() const { return m_nodeName; }

	/// Set tester type.
	void setTesterType(const std::string& type) { m_testerType = type; }
	/// Get tester type.
	const std::string& getTesterType() const { return m_testerType; }

	/// Set job name (test program name).
	void setJobName(const std::string& name) { m_jobName = name; }
	/// Get job name (test program name).
	const std::string& getJobName() const { return m_jobName; }

	/// Set job revision.
	void setJobRevision(const std::string& revision) {
		m_jobRevision = revision;
	}
	/// Get job revision.
	const std::string& getJobRevision() const { return m_jobRevision; }

	/// Set sublot ID
	void setSublotId(const std::string& id) { m_sublotId = id; }
	/// Get sublot ID
	const std::string& getSublotId() const { return m_sublotId; }

	/// Set operator name or ID.
	void setOperatorName(const std::string& name) { m_operatorName = name; }
	/// Get operator name or ID.
	const std::string& getOperatorName() const { return m_operatorName; }

	/// Set test executive software type
	void setExecutiveType(const std::string& type) {
		m_executiveType = type;
	}
	/// Get test executive software type
	const std::string& getExecutiveType() const { return m_executiveType; }

	/// Set test executive software version.
	void setExecutiveVersion(const std::string& version) {
		m_executiveVersion = version;
	}
	/// Get test executive software version.
	const std::string& getExecutiveVersion() const {
		return m_executiveVersion;
	}

	/// Set test phase or step code.
	void setTestCode(const std::string& code) { m_testCode = code; }
	/// Get test phase or step code.
	const std::string& getTestCode() const { return m_testCode; }

	/// Set test temperature.
	void setTemperature(const std::string& temperature) {
		m_temperature = temperature;
	}
	/// Get test temperature.
	const std::string& getTemperature() const { return m_temperature; }

	/// Set generic user text.
	void setUserText(const std::string& text) { m_userText = text; }
	/// Get generic user text.
	const std::string& getUserText() const { return m_userText; }

	/// Set the name of the auxiliary date file.
	void setAuxiliaryFile(const std::string& file) { m_auxiliaryFile = file; }
	/// Get the name of the auxiliary date file.
	const std::string& getAuxiliaryFile() const { return m_auxiliaryFile; }

	/// Set package type.
	void setPackageType(const std::string& type) { m_packageType = type; }
	/// Get package type.
	const std::string& getPackageType() const { return m_packageType; }

	/// Set product family ID.
	void setFamilyId(const std::string& id) { m_familyId = id; }
	/// Get product family ID.
	const std::string& getFamilyId() const { return m_familyId; }

	/// Set date code.
	void setDateCode(const std::string& code) { m_dateCode = code; }
	/// Get date code.
	const std::string& getDateCode() const { return m_dateCode; }

	/// Set test facility ID.
	void setTestFacilityId(const std::string& id) { m_testFacilityId = id; }
	/// Get test facility ID.
	const std::string& getTestFacilityId() const { return m_testFacilityId; }

	/// Set test floor ID.
	void setTestFloorId(const std::string& id) { m_testFloorId = id; }
	/// Get test floor ID.
	const std::string& getTestFloorId() const { return m_testFloorId; }

	/// Set fabrication process ID.
	void setProcessId(const std::string& id) { m_processId = id; }
	/// Get fabrication process ID.
	const std::string& getProcessId() const { return m_processId; }

	/// Set operation frequency or step.
	void setOperationFrequency(const std::string& frequency) {
		m_operationFrequency = frequency;
	}
	/// Get operation frequency or step.
	const std::string& getOperationFrequency() const {
		return m_operationFrequency;
	}

	/// Set test specification name.
	void setSpecificationName(const std::string& name) {
		m_specificationName = name;
	}
	/// Get test specification name.
	const std::string& getSpecificationName() const {
		return m_specificationName;
	}

	/// Set test specification version.
	void setSpecificationVersion(const std::string& version) {
		m_specificationVersion = version;
	}
	/// Get test specification version.
	const std::string& getSpecificationVersion() const {
		return m_specificationVersion;
	}

	/// Set test flow ID.
	void setTestFlowId(const std::string& id) { m_testFlowId = id; }
	/// Get test flow ID.
	const std::string& getTestFlowId() const { return m_testFlowId; }

	/// Set test setup ID.
	void setTestSetupId(const std::string& id) { m_testSetupId = id; }
	/// Get test setup ID.
	const std::string& getTestSetupId() const { return m_testSetupId; }

	/// Set device design revision.
	void setDesignRevision(const std::string& revision) {
		m_designRevision = revision;
	}
	/// Get device design revision.
	const std::string& getDesignRevision() const { return m_designRevision; }

	/// Set engineering lot ID.
	void setEngineeringId(const std::string& id) { m_engineeringId = id; }
	/// Get engineering lot ID.
	const std::string& getEngineeringId() const { return m_engineeringId; }

	/// Set ROM code ID.
	void setRomCode(const std::string& code) { m_romCode = code; }
	/// Get ROM code ID.
	const std::string& getRomCode() const { return m_romCode; }

	/// Set tester serial number.
	void setTesterSerialNumber(const std::string& number) {
		m_testerSerialNumber = number;
	}
	/// Get tester serial number.
	const std::string& getTesterSerialNumber() const {
		return m_testerSerialNumber;
	}

	/// Set supervisor name or ID.
	void setSupervisorName(const std::string& name) { m_supervisorName = name; }
	/// Get supervisor name or ID.
	const std::string& getSupervisorName() const { return m_supervisorName; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void copyData(const LotInformationRecord& source);
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	time_t m_setupTime;
	unsigned int m_stationNumber;
	TestMode m_testMode;
	char m_retestCode;
	char m_protectionCode;
	unsigned int m_burninTime;
	char m_commandModeCode;
	std::string m_partType;
	std::string m_nodeName;
	std::string m_testerType;
	std::string m_jobName;
	std::string m_jobRevision;
	std::string m_sublotId;
	std::string m_operatorName;
	std::string m_executiveType;
	std::string m_executiveVersion;
	std::string m_testCode;
	std::string m_temperature;
	std::string m_userText;
	std::string m_auxiliaryFile;
	std::string m_packageType;
	std::string m_familyId;
	std::string m_dateCode;
	std::string m_testFacilityId;
	std::string m_testFloorId;
	std::string m_processId;
	std::string m_operationFrequency;
	std::string m_specificationName;
	std::string m_specificationVersion;
	std::string m_testFlowId;
	std::string m_testSetupId;
	std::string m_designRevision;
	std::string m_engineeringId;
	std::string m_romCode;
	std::string m_testerSerialNumber;
	std::string m_supervisorName;

	static const std::string m_version;
	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_LOT_INFORMATION_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_LOT_INFORMATION_RECORD_H_
