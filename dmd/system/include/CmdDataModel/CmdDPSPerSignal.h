#ifndef INCLUDE_EXEUTIL_CMD_DPSPerSignal_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_DPSPerSignal_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdSignal.h"
#include "CscDmdApi.h"
#include "CmdValueSiteMap.h"

class CSCCmdDPSPerSignal : public CSCCmdResult
{
  public:
        #define addToStilMap(data) { m_stilMap[data->getStilOrder()] = data; } 
	CSCCmdDPSPerSignal();


	CSCCmdDPSPerSignal(const CSCCmdDPSPerSignal& source) {
		copyData(source);
	}
	virtual ~CSCCmdDPSPerSignal();

	CSCCmdDPSPerSignal& operator=(const CSCCmdDPSPerSignal& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDPSPerSignal;}

	void setDPSPerSignalName(const std::string &name) { m_dpsName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
    void setLimitHi(CSCCmdValueSiteMap *limitHi) {m_limitHi = limitHi; addToStilMap(limitHi)}
	void setLimitLo(CSCCmdValueSiteMap *limitLo) {m_limitLo = limitLo; addToStilMap(limitLo)}
    void setIclamp(CSCCmdValueSiteMap *iclamp) { m_iclamp = iclamp; addToStilMap(iclamp)}
    void setIclampRange(CSCCmdValueSiteMap *range) { m_iclampRange = range; addToStilMap(range)}
    void setIclamp(CSCCmdValueSiteMap *iclamp, CSCCmdValueSiteMap *range) {m_iclamp = iclamp; m_iclampRange = range; addToStilMap(iclamp); addToStilMap(range);}
	void setVforce(CSCCmdValueSiteMap *voltage) {m_vforce = voltage; addToStilMap(voltage)}
    void setVforceRange(CSCCmdValueSiteMap *range) {m_vforceRange = range; addToStilMap(range)}
    void setVforce(CSCCmdValueSiteMap *voltage, CSCCmdValueSiteMap *range) {m_vforce = voltage; m_vforceRange = range; addToStilMap(voltage); addToStilMap(range);}
    //
	std::string getDPSPerSignalName() const { return m_dpsName; }
	std::string getPatExecName() const { return m_patExecName; }

    void setSignal(CSCCmdSignal  *sig) { m_signal = sig; }
	CSCCmdSignal  *getSignal() const {return m_signal; }
	bool isMatch(CSCCmdDPSPerSignal *DPS); 
	void setStilOrder(int order) { m_stilOrder = order; }
	int getStilOrder() { return m_stilOrder; }	 
	void getLimitHi(CSCCmdValueSiteMap *&value) { value = m_limitHi; }
	void getLimitLo(CSCCmdValueSiteMap *&value ) { value = m_limitLo; }
    void getIlimitHi(CSCCmdValueSiteMap *&value) { value = m_ilimitHi; }
    void getIlimitLo(CSCCmdValueSiteMap *&value ) { value = m_ilimitLo; }
    void getIclamp(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_iclamp; range = m_iclampRange;}
    void getVforce(CSCCmdValueSiteMap *&voltage, CSCCmdValueSiteMap *&range) { voltage = m_vforce; range = m_vforceRange;}
    void setIrange(CSCCmdValueSiteMap *range) { m_irange = range; }
    void getIrange(CSCCmdValueSiteMap *&value ) { value = m_irange; }
    void setMeasVrange(CSCCmdValueSiteMap *range) { m_measVrange = range; addToStilMap(range)}
    void getMeasVrange(CSCCmdValueSiteMap *&value ) { value = m_measVrange; }
    virtual std::string toSTILString()const;
    void setMeasFilter(CSCCmdValueSiteMap *filter) { m_measFilter = filter; addToStilMap(filter)}
    void getMeasFilter(CSCCmdValueSiteMap *&value ) { value = m_measFilter; }
    void setMeasParam(unsigned int index, CSCCmdValueSiteMap *delay, CSCCmdValueSiteMap *duration, CSCCmdValueSiteMap *sample) {
          m_measIndex = index;
          m_measDelay = delay; 
          m_measDuration = duration; 
          m_measSample = sample; 
    }
    void setMeasIndex(unsigned int index) { m_measIndex = index;}
    void setMeasDelay(CSCCmdValueSiteMap *delay) { m_measDelay = delay; addToStilMap(delay)}
    void setMeasDuration(CSCCmdValueSiteMap *duration) { m_measDuration = duration; addToStilMap(duration)}
    void setMeasSample(CSCCmdValueSiteMap *sample) { m_measSample = sample; addToStilMap(sample)}
    void getMeasParam(unsigned int &index, CSCCmdValueSiteMap *&delay,  CSCCmdValueSiteMap *&duration,  CSCCmdValueSiteMap *&sample) { 
          index = m_measIndex;
          delay = m_measDelay;
          duration = m_measDuration;
          sample = m_measSample;
     }

 private:
	void copyData(const CSCCmdDPSPerSignal&source) {
		m_dpsName = source.m_dpsName;
		m_patExecName = source.m_patExecName;
		m_signal = source.m_signal == 0 ? 0 : 
		  new CSCCmdSignal(*source.m_signal);
        m_limitHi = source.m_limitHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_limitHi);
		m_limitLo = source.m_limitLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_limitLo);
        m_ilimitHi = source.m_ilimitHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ilimitHi);
        m_ilimitLo = source.m_ilimitLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ilimitLo);
		m_vforce = source.m_vforce == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vforce);
        m_vforceRange = source.m_vforceRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vforceRange);
        m_iclamp = source.m_iclamp == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_iclamp);
        m_iclampRange = source.m_iclampRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_iclampRange);
        m_irange = source.m_irange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_irange);
        m_measVrange = source.m_measVrange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_measVrange);
        m_measFilter = source.m_measFilter == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_measFilter);
		}

	std::string m_dpsName;
	std::string m_patExecName;
	CSCCmdSignal *m_signal;
	CSCCmdValueSiteMap *m_limitHi;
	CSCCmdValueSiteMap *m_vforce;
	CSCCmdValueSiteMap *m_vforceRange;
	CSCCmdValueSiteMap *m_iclamp;
	CSCCmdValueSiteMap *m_iclampRange;
	CSCCmdValueSiteMap *m_limitLo;
    CSCCmdValueSiteMap *m_ilimitHi;
    CSCCmdValueSiteMap *m_ilimitLo;
    CSCCmdValueSiteMap *m_irange;
    CSCCmdValueSiteMap *m_measVrange;
    CSCCmdValueSiteMap *m_measFilter;
    unsigned int m_measIndex;
    CSCCmdValueSiteMap *m_measDelay;
    CSCCmdValueSiteMap *m_measDuration;
    CSCCmdValueSiteMap *m_measSample;
	int m_stilOrder;
	static double m_initValue;
        std::map<int, CSCCmdValueSiteMap*> m_stilMap;
};

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
