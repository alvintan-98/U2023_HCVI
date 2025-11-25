
#ifndef _CMDDATAMODEL_HDVI_PERSIGNAL_VAL_H
#define _CMDDATAMODEL_HDVI_PERSIGNAL_VAL_H

#include <string>
#include "CmdResult.h"
#include "CmdSignal.h"
#include "CscDmdApi.h"

class CSCCmdHDVIPerSignalVal : public CSCCmdResult
{
public:
	CSCCmdHDVIPerSignalVal ();
	virtual ~ CSCCmdHDVIPerSignalVal ();


	CSCCmdHDVIPerSignalVal& operator=(const CSCCmdHDVIPerSignalVal& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdHDVIPerSignalVal;}

	CSCCmdSignal* getSignal() const {return m_signal;}
	void setSignal(CSCCmdSignal *signal){m_signal = signal;}

	// ---------------------------------------------------------------------------------------------------
	
	CSC::DMD::CSCHDVIOnOffStatus getOnOffStatus() const {return m_onOffStatus;}
	void setOnOffStatus(CSC::DMD::CSCHDVIOnOffStatus onOffStatus) {m_onOffStatus = onOffStatus;}

	// ---------------------------------------------------------------------------------------------------

	CSC::DMD::CSCHDVIMode getMode() const {return m_mode;}
	void setMode(CSC::DMD::CSCHDVIMode mode) {m_mode = mode;}

	CSC::DMD::CSCConnectStatus getConForceLoop() const {return m_conForceLoop;}
	void setConForceLoop(CSC::DMD::CSCConnectStatus conn) {m_conForceLoop = conn;}

	CSC::DMD::CSCConnectStatus getConSense() const {return m_conSense;}
	void setConSense(CSC::DMD::CSCConnectStatus conn) {m_conSense = conn;}

	std::vector<double> getAvailableVRanges() const {return m_vAvaRanges;}
	void setAvailableVRanges(std::vector<double> AvaRanges) {m_vAvaRanges = AvaRanges;}
	void addVAvaRanges(double range);

	std::vector<double> getAvailableVRangesVis() const {return m_vAvaRangesVis;}
	void setAvailableVRangesVis(std::vector<double> AvaRanges) {m_vAvaRangesVis = AvaRanges;}
	void addVAvaRangesVis(double range);

	std::vector<double> getAvailableVRangesPas() const {return m_vAvaRangesPas;}
	void setAvailableVRangesPas(std::vector<double> AvaRanges) {m_vAvaRangesPas = AvaRanges;}
	void addVAvaRangesPas(double range);

	std::vector<double> getAvailableIRanges() const {return m_iAvaRanges;}
	void setAvailableIRanges(std::vector<double> AvaRanges) {m_iAvaRanges = AvaRanges;}
	void addIAvaRanges(double range);

	CSC::DMD::CSCForceMode getForceMode() const {return m_forceMode;}
	void setForceMode(CSC::DMD::CSCForceMode forceMode) {m_forceMode = forceMode;}

	double getVForce() const {return m_vForce;}
	void setVForce(double vForce) {m_vForce = vForce;}

	double getVForceRange() const {return m_vForceRange;}
	void setVForceRange (double vForceRange) {m_vForceRange = vForceRange;}

	double getIForce() const {return m_iForce;}
	void setIForce(double iForce) {m_iForce = iForce;}

	double getIForceRange() const {return m_iForceRange;}
	void setIForceRange(double iForceRange) {m_iForceRange = iForceRange;}

	CSC::DMD::CSCVClampStatus getVClampStatus() const {return m_vClampStatus;}
	void setVClampStatus(CSC::DMD::CSCVClampStatus vClampStatus) {m_vClampStatus = vClampStatus;}

	double getVClampHi() const {return m_vClampHi;}
	void setVClampHi(double vClampHi) {m_vClampHi = vClampHi;}

	double getVClampHiRange() const {return m_vClampHiRange;}
	void setVClampHiRange(double vClampHiRange) {m_vClampHiRange = vClampHiRange;}

	double getVClampLo() const {return m_vClampLo;}
	void setVClampLo(double vClampLo) {m_vClampLo = vClampLo;}

	double getVClampLoRange() const {return m_vClampLoRange;}
	void setVClampLoRange(double vClampLoRange) {m_vClampLoRange = vClampLoRange;}

	CSC::DMD::CSCIClampStatus getIClampStatus() const {return m_iClampStatus;}
	void setIClampStatus(CSC::DMD::CSCIClampStatus iClampStatus) {m_iClampStatus = iClampStatus;}

	double getIClampSrc() const {return m_iClampSrc;}
	void setIClampSrc(double iClampSrc) {m_iClampSrc = iClampSrc;}

	double getIClampSrcRange() const {return m_iClampSrcRange;}
	void setIClampSrcRange(double iClampSrcRange) {m_iClampSrcRange = iClampSrcRange;}

	double getIClampSink() const {return m_iClampSink;}
	void setIClampSink(double iClampSink) {m_iClampSink = iClampSink;}

	double getIClampSinkRange() const {return m_iClampSinkRange;}
	void setIClampSinkRange(double iClampSinkRange) {m_iClampSinkRange = iClampSinkRange;}

	double getHdviVLimitHi() const {return m_vLimitHi;}
	void setHdviVLimitHi(double vLimitHi) {m_vLimitHi = vLimitHi;}

	double getHdviVLimitHiRange() const {return m_vLimitHiRange;}
	void setHdviVLimitHiRange(double vLimitHiRange) {m_vLimitHiRange = vLimitHiRange;}

	double getHdviVLimitLo() const {return m_vLimitLo;}
	void setHdviVLimitLo(double vLimitLo) {m_vLimitLo = vLimitLo;}

	double getHdviVLimitLoRange() const {return m_vLimitLoRange;}
	void setHdviVLimitLoRange(double vLimitLoRange) {m_vLimitLoRange = vLimitLoRange;}

	double getHdviILimitHi() const {return m_iLimitHi;}
	void setHdviILimitHi(double iLimitHi) {m_iLimitHi = iLimitHi;}

	double getHdviILimitHiRange() const {return m_iLimitHiRange;}
	void setHdviILimitHiRange(double iLimitHiRange) {m_iLimitHiRange = iLimitHiRange;}

	double getHdviILimitLo() const {return m_iLimitLo;}
	void setHdviILimitLo(double iLimitLo) {m_iLimitLo = iLimitLo;}

	double getHdviILimitLoRange() const {return m_iLimitLoRange;}
	void setHdviILimitLoRange(double iLimitLoRange) {m_iLimitLoRange = iLimitLoRange;}

	CSC::DMD::CSCSlewRateSetting getSlewRateSetting() const {return m_slewRateSetting;}
	void setSlewRateSetting(CSC::DMD::CSCSlewRateSetting slewRateSetting) { m_slewRateSetting = slewRateSetting;}

	unsigned int getCaptureSampleCount() const {return m_captureSampleCount;}
	void setCaptureSampleCount(unsigned int captureSampleCount) {m_captureSampleCount = captureSampleCount;}

	bool getLoopMode() const {return m_loopMode;}
	void setLoopMode(bool loopMode) {m_loopMode = loopMode;}

	unsigned int getStartAddress() const {return m_startAddress;}
	void setStartAddress(unsigned int startAddress){m_startAddress = startAddress;}

	unsigned int getStopAddress() const {return m_stopAddress;}
	void setStopAddress(unsigned int stopAddress){m_stopAddress = stopAddress;}

	double getClockFrequency() const {return m_clockFrequency;}
	void setClockFrequency(double clockFrequency) {m_clockFrequency = clockFrequency;}

	CSC::DMD::CSCHDVIRunMode getRunMode() const {return m_runMode;}
	void setRunMode(CSC::DMD::CSCHDVIRunMode runMode) {m_runMode = runMode;}

	bool getIsBusy() const {return m_isBusy;}
	void setIsBusy(bool isBusy) {m_isBusy = isBusy;}

	// ---------------------------------------------------------------------------------------------------

	bool getHasAlarm() const {return m_hasAlarm;}
	void setHasAlarm(bool hasAlarm) {m_hasAlarm = hasAlarm;}

	unsigned int getAlarmCond() const {return m_alarmCond;}
	void setAlarmCond(unsigned int alarmCond) {m_alarmCond = alarmCond;}

	double getAlarmLimit(int type){return m_alarmLimit[type];}
	void setAlarmLimit(int type, double alarmLimit) {m_alarmLimit[type] = alarmLimit;}
	
	bool getAlarmStatus(int type) {return m_alarmStatus[type];}
	void setAlarmStatus(int type, bool enabled) { m_alarmStatus[type] = enabled;}

	unsigned int getRealtimeAlarmCond() const {return m_realtimeAlarmCond;}
	void setRealtimeAlarmCond(unsigned int alarmCond) {m_realtimeAlarmCond = alarmCond;}

	bool getRealtimeAlarm(int type) {return m_realtimeAlarm[type];}
	void setRealtimeAlarm(int type, bool enabled) { m_realtimeAlarm[type] = enabled;}

	unsigned int getLatchedAlarmCond() const {return m_latchedAlarmCond;}
	void setLatchedAlarmCond(unsigned int alarmCond) {m_latchedAlarmCond = alarmCond;}

	bool getLatchedAlarm(int type) {return m_latchedAlarm[type];}
	void setLatchedAlarm(int type, bool enabled) { m_latchedAlarm[type] = enabled;}

	// ---------------------------------------------------------------------------------------------------

	unsigned int getWaveformNum() const {return m_waveformNum;}
	void setWaveformNum(unsigned int waveformNum) {m_waveformNum = waveformNum;}
	
	std::vector<std::string> getWaveformNames() {return m_waveformNames;}
	void setWaveformNames(const std::vector<std::string>& waveformNames) { m_waveformNames = waveformNames; }
	void addWaveformName(const std::string& waveformName);

	std::map<std::string, unsigned int> getWaveformAddrs() {return m_waveformAddrs;}
	unsigned int getWaveformAddr(const std::string& waveformName) {return m_waveformAddrs[waveformName];}
	void setWaveformAddr(const std::string& waveformName, unsigned int waveformAddr);

	std::map<std::string, unsigned int> getWaveformSizes() {return m_waveformSizes;}
	unsigned int getWaveformSize(const std::string& waveformName) {return m_waveformSizes[waveformName];}
	void setWaveformSize(const std::string& waveformName, unsigned int waveformSize);

    double getMeasResult() {return m_measResult;}
    void setMeasResult(double measResult) {m_measResult = measResult;}

    CSC::DMD::CSCMeasMode getMeasMode() {return m_measMode;}
    void setMeasMode(CSC::DMD::CSCMeasMode measMode) {m_measMode = measMode;}
    
	// ---------------------------------------------------------------------------------------------------
	
	void addModifiedParam(int  param);
	std::vector<int> getModifiedParams() const {return m_modifiedParams;}
	void setModifiedParams(const std::vector<int>& params) {m_modifiedParams = params;}
	
	void addParamMessage(int param, const std::string& message);
	std::map<int, std::string>	getParamMessages() const {return m_paramMessages;}
	void setParamMessages(const std::map<int, std::string>& messages) {m_paramMessages = messages;}


	int getParamMessageNum() {return m_paramMessages.size();}

	
private:
	void copyData(const CSCCmdHDVIPerSignalVal &source); 

	CSCCmdSignal*							m_signal;
	CSC::DMD::CSCHDVIOnOffStatus			m_onOffStatus;

	CSC::DMD::CSCHDVIMode					m_mode;
	CSC::DMD::CSCConnectStatus				m_conForceLoop;
	CSC::DMD::CSCConnectStatus				m_conSense;

	std::vector<double>						m_vAvaRanges;
    std::vector<double>						m_iAvaRanges;

    std::vector<double>						m_vAvaRangesVis;
    std::vector<double>						m_vAvaRangesPas;

	CSC::DMD::CSCForceMode					m_forceMode;
	double									m_vForce;
	double									m_vForceRange;
	double									m_iForce;
	double									m_iForceRange;
	CSC::DMD::CSCVClampStatus				m_vClampStatus;
	double									m_vClampHi;
	double									m_vClampHiRange;
	double									m_vClampLo;
	double									m_vClampLoRange;
	CSC::DMD::CSCIClampStatus				m_iClampStatus;
	double									m_iClampSrc;
	double									m_iClampSrcRange;
	double									m_iClampSink;
	double									m_iClampSinkRange;

	double									m_vLimitHi;
	double									m_vLimitHiRange;
	double									m_vLimitLo;
	double									m_vLimitLoRange;
	double									m_iLimitHi;
	double									m_iLimitHiRange;
	double									m_iLimitLo;
	double									m_iLimitLoRange;

	CSC::DMD::CSCSlewRateSetting			m_slewRateSetting;
	unsigned int							m_captureSampleCount;
	bool									m_loopMode;
	unsigned int							m_startAddress;
	unsigned int							m_stopAddress;
	CSC::DMD::CSCHDVIRunMode				m_runMode;
	double									m_clockFrequency;
	bool									m_isBusy;
	
	bool									m_hasAlarm;
	unsigned int							m_alarmCond;
	unsigned int							m_realtimeAlarmCond;
	unsigned int							m_latchedAlarmCond;
	std::map<int, double>					m_alarmLimit;
	std::map<int, bool>						m_alarmStatus;
	std::map<int, bool>						m_realtimeAlarm;
	std::map<int, bool>						m_latchedAlarm;
	
	unsigned int							m_waveformNum;
	std::vector<std::string>				m_waveformNames;
	std::map<std::string, unsigned int>	m_waveformAddrs;
	std::map<std::string, unsigned int>	m_waveformSizes;

	std::vector<int>						m_modifiedParams;
	std::map<int, std::string>				m_paramMessages;

    double                                  m_measResult;
    CSC::DMD::CSCMeasMode                   m_measMode;
};

#endif //_CMDDATAMODEL_HDVI_PERSIGNAL_VAL_H

