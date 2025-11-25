#ifndef _CSC_TEST_EXEC_STATE_H_

#include <string>
#include "CmdResult.h"
#include "CmdIntCollection.h"
#include "CmdStringCollection.h"
#include "BinDefsBlock.h"
#include "BinMapCol.h"
#include "CscDmdApi.h"

class CSCTestExecState : public CSCCmdResult
{
 public:
	CSCTestExecState()
	  : m_state(static_cast<unsigned int>(-1)),
		m_online(false),
		m_TSEMmode(static_cast<unsigned int>(-1)),
		m_seqStartAddr(static_cast<unsigned long long>(-1)),
		m_datalogCount(0),
		m_datalogSource(CSC::DMD::HRAM),
		m_datalogQueue(true),
		m_datalogCaptureTests(true),
		m_datalogExpandedLog(false),
		m_realTimeMode(CSC::DMD::OFF),
		m_stdfMode(CSC::DMD::OFF),
		m_xmlMode(CSC::DMD::OFF),
		m_overrideMode(CSC::DMD::OFF),
		m_pauseMode(CSC::DMD::OFF),
		m_profileMode(CSC::DMD::PROFILE_OFF),
		m_profileQueue(true),
		m_binDefs(0),
		m_binMap(0) {}
	~CSCTestExecState() {
		delete m_binDefs;
		delete m_binMap;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::TestExecState;
	}

	void setState(unsigned int state) { m_state = state; }
	unsigned int getState() const { return m_state; }

	void setOnline(bool online) { m_online = online; }
	bool isOnline() const { return m_online; }

	void setTSEMmode(unsigned int mode) { m_TSEMmode = mode; }
	unsigned int getTSEMmode() const { return m_TSEMmode; }

	void setJobPath(const std::string& path) { m_jobPath = path; }
	const std::string& getJobPath() const { return m_jobPath; }

	void setSiteStatus(const CSCCmdIntCollection& status) {
		m_siteStatus = status;
	}
	const CSCCmdIntCollection& getSiteStatus() const { return m_siteStatus; }

	void setSeqStartAddr(unsigned long long addr) { m_seqStartAddr = addr; }
	unsigned long long getSeqStartAddr() const { return m_seqStartAddr; }

	void setDatalogCount(unsigned int count) { m_datalogCount = count; }
	unsigned int getDatalogCount() const { return m_datalogCount; }

	void setDatalogQueue(bool queue) { m_datalogQueue = queue; }
	bool getDatalogQueue() const { return m_datalogQueue; }

	void setDatalogCaptureTests(bool value) { m_datalogCaptureTests = value; }
	bool getDatalogCaptureTests() const { return m_datalogCaptureTests; }

	void setDatalogExpandedLog(bool value) { m_datalogExpandedLog = value; }
	bool getDatalogExpandedLog() const { return m_datalogExpandedLog; }

	void setDatalogSource(CSC::DMD::CSCCaptureSource source) {
		m_datalogSource = source;
	}
	CSC::DMD::CSCCaptureSource getDatalogSource() const {
		return m_datalogSource;
	}

	void setRealTimeMode(unsigned int mode) { m_realTimeMode = mode; }
	unsigned int getRealTimeMode() const { return m_realTimeMode; }

	void setRealTimeNames(const std::vector<std::string>& names) {
		m_realTimeNames = names;
	}
	const std::vector<std::string>& getRealTimeNames() const {
		return m_realTimeNames;
	}

	void addRealTimeNumber(const std::string& number) {
		m_realTimeNumbers.push_back(number);
	}
	const std::vector<std::string>& getRealTimeNumbers() const {
		return m_realTimeNumbers;
	}

	void setSTDFMode(unsigned int mode) { m_stdfMode = mode; }
	unsigned int getSTDFMode() const { return m_stdfMode; }

	void setSTDFNames(const std::vector<std::string>& names) {
		m_stdfNames = names;
	}
	const std::vector<std::string>& getSTDFNames() const {
		return m_stdfNames;
	}

	void addSTDFNumber(const std::string& number) {
		m_stdfNumbers.push_back(number);
	}
	const std::vector<std::string>& getSTDFNumbers() const {
		return m_stdfNumbers;
	}

	void setXMLMode(unsigned int mode) { m_xmlMode = mode; }
	unsigned int getXMLMode() const { return m_xmlMode; }

	void setXMLNames(const std::vector<std::string>& names) {
		m_xmlNames = names;
	}
	const std::vector<std::string>& getXMLNames() const {
		return m_xmlNames;
	}

	void addXMLNumber(const std::string& number) {
		m_xmlNumbers.push_back(number);
	}
	const std::vector<std::string>& getXMLNumbers() const {
		return m_xmlNumbers;
	}

	void setOverrideMode(unsigned int mode) { m_overrideMode = mode; }
	unsigned int getOverrideMode() const { return m_overrideMode; }

	void setOverrideNames(const std::vector<std::string>& names) {
		m_overrideNames = names;
	}
	const std::vector<std::string>& getOverrideNames() const {
		return m_overrideNames;
	}

	void setOverrideNumbers(const std::vector<unsigned int>&numbers) {
		m_overrideNumbers = numbers;
	}
	const std::vector<unsigned int>& getOverrideNumbers() const {
		return m_overrideNumbers;
	}

	void setPauseMode(unsigned int mode) { m_pauseMode = mode; }
	unsigned int getPauseMode() const { return m_pauseMode; }

	void setProfileMode(unsigned int mode) { m_profileMode = mode; }
	unsigned int getProfileMode() const { return m_profileMode; }

	void setPauseAPIs(const std::vector<std::string>& apis) {
		m_pauseAPIs = apis;
	}
	const std::vector<std::string>& getPauseAPIs() const {
		return m_pauseAPIs;
	}

	void setPauseNames(const std::vector<std::string>& names) {
		m_pauseNames = names;
	}
	const std::vector<std::string>& getPauseNames() const {
		return m_pauseNames;
	}

	void setPauseNumbers(const std::vector<unsigned int>&numbers) {
		m_pauseNumbers = numbers;
	}
	const std::vector<unsigned int>& getPauseNumbers() const {
		return m_pauseNumbers;
	}

	void setPauseObjects(const std::vector<std::string>& objects) {
		m_pauseObjects = objects;
	}
	const std::vector<std::string>& getPauseObjects() const {
		return m_pauseObjects;
	}

	void setPauseNodes(const std::vector<std::string>& nodes) {
		m_pauseNodes = nodes;
	}
	const std::vector<std::string>& getPauseNodes() const {
		return m_pauseNodes;
	}

	void setProfileQueue(bool queue) { m_profileQueue = queue; }
	bool getProfileQueue() const { return m_profileQueue; }

	void setDisabledComparators(const CSCCmdStringCollection& status) {
		m_disabledComparators = status;
	}
	const CSCCmdStringCollection& getDisabledComparators() const {
		return m_disabledComparators;
	}

	void setBinDefs(CSCBinDefsBlock *binDefs) { m_binDefs = binDefs; }
	CSCBinDefsBlock *getBinDefs() const { return m_binDefs; }

	void setBinMap(CSCBinMapCol *binMap) { m_binMap = binMap; }
	CSCBinMapCol *getBinMap() const { return m_binMap; }

private:
	CSCTestExecState(const CSCTestExecState& source);
	CSCTestExecState& operator=(const CSCTestExecState& source);

	unsigned int m_state;
	bool m_online;
	unsigned int m_TSEMmode;
	std::string m_jobPath;
	CSCCmdIntCollection m_siteStatus;
	unsigned long long m_seqStartAddr;
	unsigned int m_datalogCount;
	CSC::DMD::CSCCaptureSource m_datalogSource;
	bool m_datalogQueue;
	bool m_datalogCaptureTests;
	bool m_datalogExpandedLog;
	unsigned int m_realTimeMode;
	std::vector<std::string>m_realTimeNames;
	std::vector<std::string>m_realTimeNumbers;
	unsigned int m_stdfMode;
	std::vector<std::string>m_stdfNames;
	std::vector<std::string>m_stdfNumbers;
	unsigned int m_xmlMode;
	std::vector<std::string>m_xmlNames;
	std::vector<std::string>m_xmlNumbers;
	unsigned int m_overrideMode;
	std::vector<std::string>m_overrideNames;
	std::vector<unsigned int>m_overrideNumbers;
	unsigned int m_pauseMode;
	std::vector<std::string>m_pauseAPIs;
	std::vector<std::string>m_pauseNames;
	std::vector<unsigned int>m_pauseNumbers;
	std::vector<std::string>m_pauseObjects;
	std::vector<std::string>m_pauseNodes;
	unsigned int m_profileMode;
	bool m_profileQueue;
	CSCCmdStringCollection m_disabledComparators;
	CSCBinDefsBlock *m_binDefs;
	CSCBinMapCol *m_binMap;
};

#define  _CSC_TEST_EXEC_STATE_H_
#endif //_CSC_TEST_EXEC_STATE_H_
