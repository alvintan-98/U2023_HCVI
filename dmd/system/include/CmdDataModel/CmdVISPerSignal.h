#ifndef INCLUDE_EXEUTIL_CMD_VISPerSignal_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_VISPerSignal_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdSignal.h"
#include "CscDmdApi.h"
#include "CmdValueSiteMap.h"

class CSCCmdVISPerSignal : public CSCCmdResult
{
  public:
        #define addToStilMap(data) { m_stilMap[data->getStilOrder()] = data; } 
	CSCCmdVISPerSignal();


	CSCCmdVISPerSignal(const CSCCmdVISPerSignal& source) {
		copyData(source);
	}
	virtual ~CSCCmdVISPerSignal();

	CSCCmdVISPerSignal& operator=(const CSCCmdVISPerSignal& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdVISPerSignal;}

	void setVISPerSignalName(const std::string &name) { m_visName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
    void setVlimitHi(CSCCmdValueSiteMap *vlimitHi, CSCCmdValueSiteMap *range) { m_vlimitHi = vlimitHi; m_vlimitHiRange = range; addToStilMap(vlimitHi); addToStilMap(range)}
    void setVlimitHi(CSCCmdValueSiteMap *vlimitHi) { m_vlimitHi = vlimitHi; addToStilMap(vlimitHi)}
    void setVlimitHiRange(CSCCmdValueSiteMap *range) {m_vlimitHiRange = range; addToStilMap(range)}
	void setVlimitLo(CSCCmdValueSiteMap *vlimitLo, CSCCmdValueSiteMap *range) { m_vlimitLo = vlimitLo; m_vlimitLoRange = range; addToStilMap(vlimitLo); addToStilMap(range)}
    void setVlimitLo(CSCCmdValueSiteMap *vlimitLo) { m_vlimitLo = vlimitLo; addToStilMap(vlimitLo)}
    void setVlimitLoRange(CSCCmdValueSiteMap *range) {m_vlimitLoRange = range; addToStilMap(range)}
	void setIlimitHi(CSCCmdValueSiteMap *ilimitHi, CSCCmdValueSiteMap *range) {m_ilimitHi = ilimitHi;m_ilimitHiRange = range; addToStilMap(ilimitHi); addToStilMap(range)}
    void setIlimitHi(CSCCmdValueSiteMap *ilimitHi) {m_ilimitHi = ilimitHi; addToStilMap(ilimitHi)}
    void setIlimitHiRange(CSCCmdValueSiteMap *range) {m_ilimitHiRange = range; addToStilMap(range)}
	void setIlimitLo(CSCCmdValueSiteMap *ilimitLo, CSCCmdValueSiteMap *range) {m_ilimitLo = ilimitLo;m_ilimitLoRange = range; addToStilMap(ilimitLo); addToStilMap(range)}
    void setIlimitLo(CSCCmdValueSiteMap *ilimitLo) { m_ilimitLo = ilimitLo; addToStilMap(ilimitLo)}
    void setIlimitLoRange(CSCCmdValueSiteMap *range) {m_ilimitLoRange = range; addToStilMap(range)}
    void setLimitLo(CSCCmdValueSiteMap *limitLo) {m_limitLo = limitLo; addToStilMap(limitLo)}
    void setLimitHi(CSCCmdValueSiteMap *limitHi) {m_limitHi = limitHi; addToStilMap(limitHi)}
    void setVoltage(CSCCmdValueSiteMap *voltage, CSCCmdValueSiteMap *range) { m_voltage = voltage; m_voltageRange = range; addToStilMap(voltage); addToStilMap(range)}
    void setVoltage(CSCCmdValueSiteMap *voltage) { m_voltage = voltage; addToStilMap(voltage)}
    void setVoltageRange(CSCCmdValueSiteMap *range) {m_voltageRange = range; addToStilMap(range)}
	void setCurrent(CSCCmdValueSiteMap *current, CSCCmdValueSiteMap *range) { m_current = current; m_currentRange = range; addToStilMap(current); addToStilMap(range)}
    void setCurrent(CSCCmdValueSiteMap *current) { m_current = current; addToStilMap(current)}
    void setCurrentRange(CSCCmdValueSiteMap *range) {m_currentRange = range; addToStilMap(range)}
    void setVGateTimer(CSCCmdValueSiteMap *delay, CSCCmdValueSiteMap *duration, CSC::DMD::CSCTimerTrigger mode) { 
        m_vgateDelay = delay; 
        m_vgateDuration = duration;
        m_vgateMode = mode;
    }
    void setVGateDelay(CSCCmdValueSiteMap *delay) { m_vgateDelay = delay; addToStilMap(delay)}
    void setVGateDuration(CSCCmdValueSiteMap *duration) {m_vgateDuration = duration; addToStilMap(duration)}
    void setIGateDelay(CSCCmdValueSiteMap *delay) { m_igateDelay = delay;  addToStilMap(delay) } 
    void setIGateDuration(CSCCmdValueSiteMap *duration) {m_igateDuration = duration;  addToStilMap(duration)}
    void setMGateDelay(CSCCmdValueSiteMap *delay) { m_mgateDelay = delay;  addToStilMap(delay)} 
    void setMGateDuration(CSCCmdValueSiteMap *duration) {m_mgateDuration = duration;  addToStilMap(duration)}
    void setOGateHiDelay(CSCCmdValueSiteMap *delay) { m_ogateHiDelay = delay;  addToStilMap(delay)} 
    void setOGateHiDuration(CSCCmdValueSiteMap *duration) {m_ogateHiDuration = duration;  addToStilMap(duration)}
    void setOGateLoDelay(CSCCmdValueSiteMap *delay) { m_ogateLoDelay = delay;  addToStilMap(delay)}     
    void setOGateLoDuration(CSCCmdValueSiteMap *duration) {m_ogateLoDuration = duration;  addToStilMap(duration)}
    void setGeneratorDelay(CSCCmdValueSiteMap *delay) { m_generatorDelay = delay;  addToStilMap(delay)}
    void setGeneratorDuration(CSCCmdValueSiteMap *duration) {m_generatorDuration = duration;  addToStilMap(duration)}
    void setVGateMode(CSC::DMD::CSCTimerTrigger mode) { m_vgateMode = mode; }
    void setIGateMode(CSC::DMD::CSCTimerTrigger mode) { m_igateMode = mode; }
    void setOGateHiMode(CSC::DMD::CSCTimerTrigger mode) { m_ogateHiMode = mode; }
    void setOGateLoMode(CSC::DMD::CSCTimerTrigger mode) { m_ogateLoMode = mode; }
    void setMGateMode(CSC::DMD::CSCTimerTrigger mode) { m_mgateMode = mode; }
    void setGeneratorMode(CSC::DMD::CSCTimerTrigger mode) { m_generatorMode = mode; }

    void setMGateTimer(CSCCmdValueSiteMap *delay, CSCCmdValueSiteMap *duration, CSC::DMD::CSCTimerTrigger mode) { 
        m_mgateDelay = delay; 
        m_mgateDuration = duration;
        m_mgateMode = mode;
    }
    void setIGateTimer(CSCCmdValueSiteMap *delay, CSCCmdValueSiteMap *duration, CSC::DMD::CSCTimerTrigger mode) { 
        m_igateDelay = delay; 
        m_igateDuration = duration;
        m_igateMode = mode;
    }
    void setOGateHiTimer(CSCCmdValueSiteMap *delay, CSCCmdValueSiteMap *duration, CSC::DMD::CSCTimerTrigger mode) { 
        m_ogateHiDelay = delay; 
        m_ogateHiDuration = duration;
        m_ogateHiMode = mode;
    }
    void setOGateLoTimer(CSCCmdValueSiteMap *delay, CSCCmdValueSiteMap *duration, CSC::DMD::CSCTimerTrigger mode) { 
        m_ogateLoDelay = delay; 
        m_ogateLoDuration = duration;
        m_ogateLoMode = mode;
    }
    void setGeneratorTimer(CSCCmdValueSiteMap *delay, CSCCmdValueSiteMap *duration, CSC::DMD::CSCTimerTrigger mode) { 
        m_generatorDelay = delay; 
        m_generatorDuration = duration;
        m_generatorMode = mode;
    }

    void setMeasSampleCount(CSCCmdValueSiteMap *count, CSC::DMD::CSCSampleMode mode) { 
        m_measSampleCount = count; 
        m_measSampleMode = mode; 
    }
    void setMeasSampleCount(CSCCmdValueSiteMap *count) {
               m_measSampleCount = count;
               addToStilMap(count)
    }
    void setMeasPeriodic(CSCCmdValueSiteMap *cycles) { m_measPeriodic = cycles; addToStilMap(cycles);
    }
    void setMeasDelay(CSCCmdValueSiteMap *delay) { m_measDelay = delay; addToStilMap(delay);
    }
    void setMeasFreq(CSCCmdValueSiteMap *freq) { m_measFreq = freq; addToStilMap(freq);
    }
    void setCurrentBipolar(CSCCmdValueSiteMap *pcurrent, CSCCmdValueSiteMap *ncurrent, CSCCmdValueSiteMap *range) {
        m_pcurrent = pcurrent;
        m_ncurrent = ncurrent;
        m_ibipolarRange = range;
    }
    void setPCurrent(CSCCmdValueSiteMap *pcurrent) {
       m_pcurrent = pcurrent;
       addToStilMap(pcurrent);
    }
    void setNCurrent(CSCCmdValueSiteMap *ncurrent) { 
       m_ncurrent = ncurrent; 
       addToStilMap(ncurrent);
    }
    void setIbipolarRange(CSCCmdValueSiteMap *range) {
       m_ibipolarRange = range;
       addToStilMap(range);
    }

    void setSignal(CSCCmdSignal *signal) {m_signal = signal; }
    
    //
	std::string getVISPerSignalName() const { return m_visName; }
	std::string getPatExecName() const { return m_patExecName; }
    void getVlimitHi(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_vlimitHi; range = m_vlimitHiRange;}
	void getVlimitLo(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_vlimitLo; range = m_vlimitLoRange;}
	void getIlimitHi(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_ilimitHi; range = m_ilimitHiRange;}
	void getIlimitLo(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_ilimitLo; range = m_ilimitLoRange;}
        void getLimitLo(CSCCmdValueSiteMap *&value) { value = m_limitLo; }
        void getLimitHi(CSCCmdValueSiteMap *&value) { value = m_limitHi; }
    void getVoltage(CSCCmdValueSiteMap *&voltage, CSCCmdValueSiteMap *&range) { voltage = m_voltage; range = m_voltageRange;}
	void getCurrent(CSCCmdValueSiteMap *&current, CSCCmdValueSiteMap *&range) { current = m_current; range = m_currentRange;}
	void getVGateTimer(CSCCmdValueSiteMap *&delay, CSCCmdValueSiteMap *&duration, CSC::DMD::CSCTimerTrigger &mode) {
        delay = m_vgateDelay;
        duration = m_vgateDuration;
        mode = m_vgateMode;
    }
    void getMGateTimer(CSCCmdValueSiteMap *&delay, CSCCmdValueSiteMap *&duration, CSC::DMD::CSCTimerTrigger &mode) {
        delay = m_mgateDelay;
        duration = m_mgateDuration;
        mode = m_mgateMode;
    }
    void getIGateTimer(CSCCmdValueSiteMap *&delay, CSCCmdValueSiteMap *&duration, CSC::DMD::CSCTimerTrigger &mode) {
        delay = m_igateDelay;
        duration = m_igateDuration;
        mode = m_igateMode;
    }
    void getOGateHiTimer(CSCCmdValueSiteMap *&delay, CSCCmdValueSiteMap *&duration, CSC::DMD::CSCTimerTrigger &mode) {
        delay = m_ogateHiDelay;
        duration = m_ogateHiDuration;
        mode = m_ogateHiMode;
    }
    void getOGateLoTimer(CSCCmdValueSiteMap *&delay, CSCCmdValueSiteMap *&duration, CSC::DMD::CSCTimerTrigger &mode) {
        delay = m_ogateLoDelay;
        duration = m_ogateLoDuration;
        mode = m_ogateLoMode;
    }
    void getGeneratorTimer(CSCCmdValueSiteMap *&delay, CSCCmdValueSiteMap *&duration, CSC::DMD::CSCTimerTrigger &mode) {
               delay = m_generatorDelay; 
               duration = m_generatorDuration; 
               mode = m_generatorMode; 
    }

    void getCurrentBipolar(CSCCmdValueSiteMap *&pcurrent, CSCCmdValueSiteMap *&ncurrent, CSCCmdValueSiteMap *&range){
        pcurrent = m_pcurrent;
        ncurrent = m_ncurrent;
        range = m_ibipolarRange;
    }

    CSCCmdValueSiteMap * getMeasPeriodic() { return m_measPeriodic; }
    CSCCmdValueSiteMap * getMeasDelay() { return m_measDelay; }
    CSCCmdValueSiteMap * getMeasFreq() { return m_measFreq; }
    CSCCmdValueSiteMap * getMeasSampleCount() { return m_measSampleCount; }
    CSC::DMD::CSCSampleMode getMeassampleMode() { return m_measSampleMode; }
    void setDiffVmeasRange(CSCCmdValueSiteMap *range) { m_diffVmeasRange = range; }
    void getDiffVmeasRange(CSCCmdValueSiteMap *&range) { range = m_diffVmeasRange; }

	CSCCmdSignal  *getSignal() const {return m_signal; }
	bool isMatch(CSCCmdVISPerSignal *VIS); 
	void setStilOrder(int order) { m_stilOrder = order; }
	int getStilOrder() { return m_stilOrder; }
	  
	virtual std::string toSTILString();
        std::string gateString(CSC::DMD::CSCTimerTrigger mode);
        std::string sampleModeString(CSC::DMD::CSCSampleMode mode);

 private:
	void copyData(const CSCCmdVISPerSignal&source) {
		m_visName = source.m_visName;
		m_patExecName = source.m_patExecName;
		m_signal = source.m_signal == 0 ? 0 : new CSCCmdSignal(*source.m_signal);
        m_vlimitHi = source.m_vlimitHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vlimitHi);
        m_vlimitHiRange = source.m_vlimitHiRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vlimitHiRange);
		m_vlimitLo = source.m_vlimitLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vlimitLo);
        m_vlimitLoRange = source.m_vlimitLoRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vlimitLoRange);
		m_ilimitHi = source.m_ilimitHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ilimitHi);
        m_ilimitHiRange = source.m_ilimitHiRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ilimitHiRange);
		m_ilimitLo = source.m_ilimitLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ilimitLo);
        m_ilimitLoRange = source.m_ilimitLoRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ilimitLoRange);
		m_voltage = source.m_voltage == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_voltage);
        m_voltageRange = source.m_voltageRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_voltageRange);
        m_current = source.m_current == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_current);
        m_currentRange = source.m_currentRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_currentRange);
        m_limitHi = source.m_limitHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_limitHi);
	m_limitLo = source.m_limitLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_limitLo);
        m_vgateDelay = source.m_vgateDelay == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vgateDelay);
        m_vgateDuration = source.m_vgateDuration == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vgateDuration);
        m_vgateMode = source.m_vgateMode;
        m_igateDelay = source.m_igateDelay == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_igateDelay);
        m_igateDuration = source.m_igateDuration == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_igateDuration);
        m_igateMode = source.m_igateMode;
        m_mgateDelay = source.m_mgateDelay == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_mgateDelay);
        m_mgateDuration = source.m_mgateDuration == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_mgateDuration);
        m_mgateMode = source.m_mgateMode;
        m_ogateHiDelay = source.m_ogateHiDelay == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ogateHiDelay);
        m_ogateHiDuration = source.m_ogateHiDuration == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ogateHiDuration);
        m_ogateHiMode = source.m_ogateHiMode;
        m_ogateLoDelay = source.m_ogateLoDelay == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ogateLoDelay);
        m_ogateLoDuration = source.m_ogateLoDuration == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ogateLoDuration);
        m_ogateLoMode = source.m_ogateLoMode;
        m_generatorDelay = source.m_generatorDelay == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_generatorDelay);
        m_generatorDuration = source.m_generatorDuration == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_generatorDuration);
        m_generatorMode = source.m_generatorMode;
        m_measSampleCount = source.m_measSampleCount == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_measSampleCount);
        m_measSampleMode = source.m_measSampleMode;
        m_measPeriodic = source.m_measPeriodic == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_measPeriodic);
        m_measDelay = source.m_measDelay == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_measDelay);
        m_measFreq = source.m_measFreq == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_measFreq);
        m_pcurrent = source.m_pcurrent == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_pcurrent);
        m_ncurrent = source.m_ncurrent == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ncurrent);
        m_ibipolarRange = source.m_ibipolarRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ibipolarRange);
        m_diffVmeasRange = source.m_diffVmeasRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_diffVmeasRange);

		m_stilOrder = source.m_stilOrder;
	}

	std::string m_visName;
	std::string m_patExecName;
	CSCCmdSignal *m_signal;
    CSCCmdValueSiteMap *m_vlimitHi;
    CSCCmdValueSiteMap *m_vlimitHiRange;
    CSCCmdValueSiteMap *m_vlimitLo;
    CSCCmdValueSiteMap *m_vlimitLoRange;
    CSCCmdValueSiteMap *m_ilimitHi;
    CSCCmdValueSiteMap *m_ilimitHiRange;
    CSCCmdValueSiteMap *m_ilimitLo;
    CSCCmdValueSiteMap *m_ilimitLoRange;
    CSCCmdValueSiteMap *m_voltage;
    CSCCmdValueSiteMap *m_voltageRange;
    CSCCmdValueSiteMap *m_current;
    CSCCmdValueSiteMap *m_currentRange;
    CSCCmdValueSiteMap *m_limitHi;
    CSCCmdValueSiteMap *m_limitLo;
    CSCCmdValueSiteMap *m_vgateDelay;
    CSCCmdValueSiteMap *m_vgateDuration;
    CSC::DMD::CSCTimerTrigger m_vgateMode;
    CSCCmdValueSiteMap *m_igateDelay;
    CSCCmdValueSiteMap *m_igateDuration;
    CSC::DMD::CSCTimerTrigger m_igateMode;
    CSCCmdValueSiteMap *m_mgateDelay;
    CSCCmdValueSiteMap *m_mgateDuration;
    CSC::DMD::CSCTimerTrigger m_mgateMode;
    CSCCmdValueSiteMap *m_ogateHiDelay;
    CSCCmdValueSiteMap *m_ogateHiDuration;
    CSC::DMD::CSCTimerTrigger m_ogateHiMode;
    CSCCmdValueSiteMap *m_ogateLoDelay;
    CSCCmdValueSiteMap *m_ogateLoDuration;
    CSC::DMD::CSCTimerTrigger m_ogateLoMode;
    CSCCmdValueSiteMap *m_generatorDelay;
    CSCCmdValueSiteMap *m_generatorDuration;
    CSC::DMD::CSCTimerTrigger m_generatorMode;
    CSCCmdValueSiteMap *m_measPeriodic;
    CSCCmdValueSiteMap *m_measDelay;
    CSCCmdValueSiteMap *m_measFreq;
    CSCCmdValueSiteMap *m_pcurrent;
    CSCCmdValueSiteMap *m_ncurrent;
    CSCCmdValueSiteMap *m_ibipolarRange;

    CSCCmdValueSiteMap *m_measSampleCount;
    CSC::DMD::CSCSampleMode m_measSampleMode;
    CSCCmdValueSiteMap *m_diffVmeasRange;

	int m_stilOrder;
	static double m_initValue;
        std::map<int, CSCCmdValueSiteMap*> m_stilMap;

};

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
