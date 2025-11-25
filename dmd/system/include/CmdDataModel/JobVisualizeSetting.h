#ifndef _JOB_VISUALIZE_SETTING_H_

#include <vector>
#include <map>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "CmdTimingCollection.h"

class CSCJobVisualizeSetting : public CSCCmdResult
{
public: 


  	CSCJobVisualizeSetting(const std::string& jobName);


	CSCJobVisualizeSetting& operator=(const CSCJobVisualizeSetting& source);
	~CSCJobVisualizeSetting() {};

	void setJobName(std::string name) { m_jobName = name; };
	std::string getJobName() const { return m_jobName; };

	void addPinstateSignalName(std::string signal) { m_pinstateSignalName.push_back(signal); };
	std::vector<std::string> getPinstateSignalName() const { return m_pinstateSignalName; };
	void addPinstateParamName(std::string param) { m_pinstateParamName.push_back(param); };
	std::vector<std::string> getPinstateParamName() const { return m_pinstateParamName; };

	void addPinpmuSignalName(std::string signal) { m_pinpmuSignalName.push_back(signal); };
	std::vector<std::string> getPinpmuSignalName() const { return m_pinpmuSignalName; };
	void addPinpmuParamName(std::string param) { m_pinpmuParamName.push_back(param); };
	std::vector<std::string> getPinpmuParamName() const { return m_pinpmuParamName; };

	struct timingTriplet 
	{
	  std::string timingName;
	  std::string wftName;
	  std::string signalName;
	};

	void addTimingName(std::string timing, std::string wft, std::string signal) 
	  {
	    struct timingTriplet* triplet = new timingTriplet;
	    triplet->timingName = timing;
	    triplet->wftName = wft;
	    triplet->signalName = signal;
	    m_timingName.push_back(triplet);
	  };
	std::vector<timingTriplet*> getTimingName() const { return m_timingName; };
	void addTimingParamName(std::string param) { m_timingParamName.push_back(param); };
	std::vector<std::string> getTimingParamName() const { return m_timingParamName; };

	void addDpsSignalName(std::string signal) { m_dpsSignalName.push_back(signal); };
	std::vector<std::string> getDpsSignalName() const { return m_dpsSignalName; };
	void addDpsParamName(std::string param) { m_dpsParamName.push_back(param); };
	std::vector<std::string> getDpsParamName() const { return m_dpsParamName; };

	void addVisSignalName(std::string signal) { m_visSignalName.push_back(signal); };
	std::vector<std::string> getVisSignalName() const { return m_visSignalName; };
	void addVisParamName(std::string param) { m_visParamName.push_back(param); };
	std::vector<std::string> getVisParamName() const { return m_visParamName; };

	void addDibuSignalName(std::string signal) { m_dibuSignalName.push_back(signal); };
	std::vector<std::string> getDibuSignalName() const { return m_dibuSignalName; };
	void addDibuParamName(std::string param) { m_dibuParamName.push_back(param); };
	std::vector<std::string> getDibuParamName() const { return m_dibuParamName; };

	void addHdviSignalName(std::string signal) { m_hdviSignalName.push_back(signal); };
	std::vector<std::string> getHdviSignalName() const { return m_hdviSignalName; };
	void addHdviParamName(std::string param) { m_hdviParamName.push_back(param); };
	std::vector<std::string> getHdviParamName() const { return m_hdviParamName; };


	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::JobVisualizeSetting;
	}

private:
	void copyData(const CSCJobVisualizeSetting &source);

	std::string m_jobName;

	// setting dialogs
	std::vector<std::string>m_pinstateSignalName;
	std::vector<std::string>m_pinstateParamName;
	std::vector<std::string>m_pinpmuSignalName;
	std::vector<std::string>m_pinpmuParamName;
	std::vector<timingTriplet*>m_timingName;
	std::vector<std::string>m_timingParamName;
	std::vector<std::string>m_dpsSignalName;
	std::vector<std::string>m_dpsParamName;
	std::vector<std::string>m_visSignalName;
	std::vector<std::string>m_visParamName;
	std::vector<std::string>m_dibuSignalName;
	std::vector<std::string>m_dibuParamName;
	std::vector<std::string>m_hdviSignalName;
	std::vector<std::string>m_hdviParamName;

};

#define   _JOB_VISUALIZE_SETTING_H_
#endif // _JOB_VISUALIZE_SETTING_H_
