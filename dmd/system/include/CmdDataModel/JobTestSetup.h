#ifndef _JOB_TEST_SETUP_H_

#include <vector>
#include <map>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "StilInfo.h"


class CSCJobTestSetup : public CSCCmdResult
{
public:


  	CSCJobTestSetup(const std::string& jobName);


	CSCJobTestSetup& operator=(const CSCJobTestSetup& source);
	~CSCJobTestSetup() { delete m_saveStilSettings;}

	void setJobName(std::string name) { m_jobName = name; };
	std::string getJobName() const { return m_jobName; };

	// Pause settings
	void setPauseMode(unsigned int mode) { m_pauseMode = mode; };
	unsigned int getPauseMode() const { return m_pauseMode; };
	void addPauseTestName(std::string name) { m_pauseTestName.push_back(name); };
	std::vector<std::string> getPauseTestName() const { return m_pauseTestName; };
	void addPauseTestNumber(unsigned int number) { m_pauseTestNumber.push_back(number); };
	std::vector<unsigned int> getPauseTestNumber() const { return m_pauseTestNumber; };

	void addPauseTestObject(const std::string& name) {
		m_pauseTestObjects.push_back(name);
	}
	const std::vector<std::string>&getPauseTestObjects() const {
		return m_pauseTestObjects;
	}

	void addPauseFlowNode(const std::string& name) {
		m_pauseFlowNodes.push_back(name);
	}
	const std::vector<std::string>&getPauseFlowNodes() const {
		return m_pauseFlowNodes;
	}

	void addPauseAPI(std::string api) { m_pauseAPI.push_back(api); };
	std::vector<std::string> getPauseAPI() const { return m_pauseAPI; };

	// Global Datalog settings
	void setDatalogCount (unsigned int count) { m_datalogCount = count; };
	unsigned int getDatalogCount() const { return m_datalogCount; };
	void setDatalogSource (CSC::DMD::CSCCaptureSource source) {
		m_datalogSource = source;
	}
	CSC::DMD::CSCCaptureSource getDatalogSource() const {
		return m_datalogSource;
	}
	void setDatalogQueue(bool queue) { m_datalogQueue = queue; };
	bool getDatalogQueue() const { return m_datalogQueue; };
	void setDatalogCaptureTests(bool capture) { m_datalogCaptureTests = capture; };
	bool getDatalogCaptureTests() const { return m_datalogCaptureTests; };
	void setDatalogExpandMode(bool expand) { m_datalogExpandMode = expand; };
	bool getDatalogExpandMode() const { return m_datalogExpandMode; };

	// RealTime Datalog settings
	void setRealTimeDatalogMode(unsigned int mode) { m_realTimeDatalogMode = mode; };
	unsigned int getRealTimeDatalogMode() const { return m_realTimeDatalogMode; };
	void addRealTimeDatalogTestName(std::string name) { m_realTimeDatalogTestName.push_back(name); };
	std::vector<std::string> getRealTimeDatalogTestName() const { return m_realTimeDatalogTestName; };
	void addRealTimeDatalogTestNumber(unsigned int start, unsigned int end) { 
	  m_realTimeDatalogTestNumber.insert(std::make_pair(start, end)); };
	std::map<unsigned int, unsigned int> getRealTimeDatalogTestNumber() const { return m_realTimeDatalogTestNumber; };

	// STDF Datalog settings
	void setSTDFDatalogMode(unsigned int mode) { m_stdfDatalogMode = mode; };
	unsigned int getSTDFDatalogMode() const { return m_stdfDatalogMode; };
	void addSTDFDatalogTestName(std::string name) { m_stdfDatalogTestName.push_back(name); };
	std::vector<std::string> getSTDFDatalogTestName() const { return m_stdfDatalogTestName; };
	void addSTDFDatalogTestNumber(unsigned int start, unsigned int end) { 
	  m_stdfDatalogTestNumber.insert(std::make_pair(start, end)); };
	std::map<unsigned int, unsigned int> getSTDFDatalogTestNumber() const { return m_stdfDatalogTestNumber; };

	// Override settings
	void setOverrideMode(unsigned int mode) { m_overrideMode = mode; };
	unsigned int getOverrideMode() const { return m_overrideMode; };
	void addOverrideTestName(std::string name) { m_overrideTestName.push_back(name); };
	std::vector<std::string> getOverrideTestName() const { return m_overrideTestName; };
	void addOverrideTestNumber(unsigned int number) { m_overrideTestNumber.push_back(number); };
	std::vector<unsigned int> getOverrideTestNumber() const { return m_overrideTestNumber; };

	// Profile settings
	void setProfileMode(unsigned int mode) { m_profileMode = mode; };
	unsigned int getProfileMode() const { return m_profileMode; };
	void setProfileQueue(bool queue) { m_profileQueue = queue; };
	bool getProfileQueue() const { return m_profileQueue; };

	// Site settings
	void addDisabledSite(unsigned int number) { m_disabledSite.push_back(number); };
	std::vector<unsigned int> getDisabledSite() const { return m_disabledSite; };

	// save stil options
	CSCStilInfo* getSaveStilSettings() const {return m_saveStilSettings;}
	void setSaveStilSettings(CSCStilInfo* saveStilSettings) { m_saveStilSettings = saveStilSettings; }


	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::JobTestSetup;
	}

private:
	void copyData(const CSCJobTestSetup &source);

	std::string m_jobName;

	// Pause settings
	unsigned int m_pauseMode;
	std::vector<std::string>m_pauseTestName;
	std::vector<unsigned int>m_pauseTestNumber;
	std::vector<std::string>m_pauseTestObjects;
	std::vector<std::string>m_pauseFlowNodes;
	std::vector<std::string>m_pauseAPI;

	// Global Datalog settings
	unsigned int m_datalogCount;
	CSC::DMD::CSCCaptureSource m_datalogSource;
	bool m_datalogQueue;
	bool m_datalogCaptureTests;
	bool m_datalogExpandMode;

	// RealTime Datalog settings
	unsigned int m_realTimeDatalogMode;
	std::vector<std::string>m_realTimeDatalogTestName;
	std::map<unsigned int, unsigned int>m_realTimeDatalogTestNumber;

	// STDF Datalog settings
	unsigned int m_stdfDatalogMode;
	std::vector<std::string>m_stdfDatalogTestName;
	std::map<unsigned int, unsigned int>m_stdfDatalogTestNumber;

	// Override settings
	unsigned int m_overrideMode;
	std::vector<std::string>m_overrideTestName;
	std::vector<unsigned int>m_overrideTestNumber;

	// Profile settings
	unsigned int m_profileMode;
	bool m_profileQueue;

	// Site settings
	std::vector<unsigned int>m_disabledSite;

	// save stil dlg settings
	std::vector<std::string>	m_stilKeyNames;

	// save stil settings
	CSCStilInfo*		m_saveStilSettings;
};

#define   _JOB_TEST_SETUP_H_
#endif // _JOB_TEST_SETUP_H_
