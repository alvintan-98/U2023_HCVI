#ifndef INCLUDE_EXEUTIL_CMD_PinPMUPerSignal_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_PinPMUPerSignal_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdSignal.h"
#include "CscDmdApi.h"
#include "CmdValueSiteMap.h"

class CSCCmdPinPMUPerSignal : public CSCCmdResult
{
  public:
        #define addToStilMap(data) { m_stilMap[data->getStilOrder()] = data; } 
	CSCCmdPinPMUPerSignal();


	CSCCmdPinPMUPerSignal(const CSCCmdPinPMUPerSignal& source) {
		copyData(source);
	}
	virtual ~CSCCmdPinPMUPerSignal();

	CSCCmdPinPMUPerSignal& operator=(const CSCCmdPinPMUPerSignal& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdPinPMUPerSignal;}

	void setPinPMUPerSignalName(const std::string &name) { m_pinPmuName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
	void setVlimitHi(CSCCmdValueSiteMap *vlimitHi, CSCCmdValueSiteMap *range) { m_vlimitHi = vlimitHi; m_vlimitHiRange = range; addToStilMap(vlimitHi) }
        void setVlimitHi(CSCCmdValueSiteMap *vlimitHi) { m_vlimitHi = vlimitHi; addToStilMap(vlimitHi)}
        void setVlimitHiRange(CSCCmdValueSiteMap *range) {m_vlimitHiRange = range; }
	void setVlimitLo(CSCCmdValueSiteMap *vlimitLo, CSCCmdValueSiteMap *range) { m_vlimitLo = vlimitLo; m_vlimitLoRange = range; addToStilMap(vlimitLo); addToStilMap(range)}
        void setVlimitLo(CSCCmdValueSiteMap *vlimitLo) { m_vlimitLo = vlimitLo; addToStilMap(vlimitLo);} 
        void setVlimitLoRange(CSCCmdValueSiteMap *range) {m_vlimitLoRange = range; }
	void setIlimitHi(CSCCmdValueSiteMap *ilimitHi, CSCCmdValueSiteMap *range) {m_ilimitHi = ilimitHi;m_ilimitHiRange = range; addToStilMap(ilimitHi); addToStilMap(range)}
        void setIlimitHi(CSCCmdValueSiteMap *ilimitHi) { m_ilimitHi = ilimitHi; addToStilMap(ilimitHi)} 
        void setIlimitHiRange(CSCCmdValueSiteMap *range) {m_ilimitHiRange = range; addToStilMap(m_ilimitHiRange)}
	void setIlimitLo(CSCCmdValueSiteMap *ilimitLo, CSCCmdValueSiteMap *range) {m_ilimitLo = ilimitLo;m_ilimitLoRange = range; addToStilMap(ilimitLo); addToStilMap(range)}
        void setIlimitLo(CSCCmdValueSiteMap *ilimitLo) { m_ilimitLo = ilimitLo; addToStilMap(ilimitLo)}
        void setIlimitLoRange(CSCCmdValueSiteMap *range) {m_ilimitLoRange = range; addToStilMap(range)}
    void setVclampHi(CSCCmdValueSiteMap *vclampHi, CSCCmdValueSiteMap *range) { m_vclampHi = vclampHi;m_vclampHiRange = range; addToStilMap(vclampHi); addToStilMap(range)}
    void setVclampHi(CSCCmdValueSiteMap *vclampHi){ m_vclampHi = vclampHi; addToStilMap(vclampHi)}
    void setVclampHiRange(CSCCmdValueSiteMap *range) {m_vclampHiRange = range; addToStilMap(range)}
	void setVclampLo(CSCCmdValueSiteMap *vclampLo, CSCCmdValueSiteMap *range) { m_vclampLo = vclampLo;m_vclampLoRange = range; addToStilMap(vclampLo); addToStilMap(range)}
        void setVclampLo(CSCCmdValueSiteMap *vclampLo){ m_vclampLo = vclampLo; addToStilMap(vclampLo)} 
        void setVclampLoRange(CSCCmdValueSiteMap *range) {m_vclampLoRange = range;  addToStilMap(range)}
    void setVforce(CSCCmdValueSiteMap *voltage, CSCCmdValueSiteMap *range) { m_vforce = voltage; m_vforceRange = range;  addToStilMap(voltage);  addToStilMap(range)}
    void setVforce(CSCCmdValueSiteMap *voltage) { m_vforce = voltage; addToStilMap(voltage)}
    void setVforceRange(CSCCmdValueSiteMap *range) {m_vforceRange = range; addToStilMap(range)}
	void setIforce(CSCCmdValueSiteMap *current, CSCCmdValueSiteMap *range) { m_iforce = current; m_iforceRange = range; addToStilMap(current); addToStilMap(range)}
        void setIforce(CSCCmdValueSiteMap *current) { m_iforce = current; addToStilMap(current)}
        void setIforceRange(CSCCmdValueSiteMap *range) {m_iforceRange = range; addToStilMap(range)}
	void setForceMode(CSC::DMD::CSCForceMode forceMode) {m_forceMode = forceMode; }
	
    //
	std::string getPinPMUPerSignalName() const { return m_pinPmuName; }
	std::string getPatExecName() const { return m_patExecName; }
	void getVlimitHi(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_vlimitHi; range = m_vlimitHiRange;}
	void getVlimitLo(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_vlimitLo; range = m_vlimitLoRange;}
	void getIlimitHi(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_ilimitHi; range = m_ilimitHiRange;}
	void getIlimitLo(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_ilimitLo; range = m_ilimitLoRange;}
    void getVclampHi(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_vclampHi; range = m_vclampHiRange;}
	void getVclampLo(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_vclampLo; range = m_vclampLoRange;}
    void getVforce(CSCCmdValueSiteMap *&voltage, CSCCmdValueSiteMap *&range) { voltage = m_vforce; range = m_vforceRange;}
	void getIforce(CSCCmdValueSiteMap *&current, CSCCmdValueSiteMap *&range) { current = m_iforce; range = m_iforceRange;}
	CSC::DMD::CSCForceMode getForceMode() { return m_forceMode; }
        void setSignal(CSCCmdSignal  *signal) { m_signal = signal; }
	CSCCmdSignal  *getSignal() const {return m_signal; }
	bool isMatch(CSCCmdPinPMUPerSignal *PinPMU); 
	void setStilOrder(int order) { m_stilOrder = order; }
	int getStilOrder() { return m_stilOrder; } 
	
	virtual std::string toSTILString()const;

 private:
	void copyData(const CSCCmdPinPMUPerSignal&source) {
		m_pinPmuName = source.m_pinPmuName;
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
		m_vforce = source.m_vforce == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vforce);
        m_vforceRange = source.m_vforceRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vforceRange);
        m_iforce = source.m_iforce == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_iforce);
        m_iforceRange = source.m_iforceRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_iforceRange);
        m_vclampHi = source.m_vclampHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vclampHi);
        m_vclampHiRange = source.m_vclampHiRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vclampHiRange);
		m_vclampLo = source.m_vclampLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vclampLo);
        m_vclampLoRange = source.m_vclampLoRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vclampLoRange);
        m_forceMode = source.m_forceMode;
		m_stilOrder = source.m_stilOrder;
	}

	std::string m_pinPmuName;
	std::string m_patExecName;
	CSCCmdSignal *m_signal;
	CSCCmdValueSiteMap *m_vlimitHi;
	CSCCmdValueSiteMap *m_vlimitLo;
	CSCCmdValueSiteMap *m_ilimitHi;
	CSCCmdValueSiteMap *m_ilimitLo;
	CSCCmdValueSiteMap *m_vforce;
    CSCCmdValueSiteMap *m_iforce;
    CSCCmdValueSiteMap *m_vclampHi;
	CSCCmdValueSiteMap *m_vclampLo;
	CSCCmdValueSiteMap *m_vlimitHiRange;
	CSCCmdValueSiteMap *m_vlimitLoRange;
	CSCCmdValueSiteMap *m_ilimitHiRange;
	CSCCmdValueSiteMap *m_ilimitLoRange;
	CSCCmdValueSiteMap *m_vforceRange;
    CSCCmdValueSiteMap *m_iforceRange;
    CSCCmdValueSiteMap *m_vclampHiRange;
	CSCCmdValueSiteMap *m_vclampLoRange;
	CSC::DMD::CSCForceMode m_forceMode;
    
	int m_stilOrder;
	static double m_initValue;
        std::map<int , CSCCmdValueSiteMap *> m_stilMap;
};

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
