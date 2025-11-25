#ifndef _CMDDATAMODEL_HDVI_PERSIGNAL_H
#define _CMDDATAMODEL_HDVI_PERSIGNAL_H

#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdSignal.h"
#include "CscDmdApi.h"
#include "CmdValueSiteMap.h"

class CSCCmdHDVIPerSignal : public CSCCmdResult
{
  public:
        #define addToStilMap(data) { m_stilMap[data->getStilOrder()] = data; } 

	CSCCmdHDVIPerSignal();


	CSCCmdHDVIPerSignal(const CSCCmdHDVIPerSignal& source) {
		copyData(source);
	}
	virtual ~CSCCmdHDVIPerSignal();

	CSCCmdHDVIPerSignal& operator=(const CSCCmdHDVIPerSignal& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdHDVIPerSignal;}

	virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

	void setHDVIPerSignalName(const std::string &name) { m_HDVIName = name; }
	std::string getHDVIPerSignalName() const { return m_HDVIName; }

	void setPatExecName(const std::string &name) { m_patExecName = name; }
	std::string getPatExecName() const { return m_patExecName; }
    
	void setSignal(CSCCmdSignal *signal) {m_signal = signal; }
	CSCCmdSignal  *getSignal() const {return m_signal; }
	
	bool isMatch(CSCCmdHDVIPerSignal *HDVI); 
	void setStilOrder(int order) { m_stilOrder = order; }
	int getStilOrder() { return m_stilOrder; }
	
	virtual std::string toSTILString()const;

    void setHDVISelectType(CSC::DMD::CSCHDVIMode mode) { m_sigMode = mode; }
    CSC::DMD::CSCHDVIMode getHDVISelectStatus() { return m_sigMode; }

	void setVISVForce(CSCCmdValueSiteMap *vforce, CSCCmdValueSiteMap *range) { m_VISVForce = vforce; m_VISVForceRange = range; }
    void setVISVForce(CSCCmdValueSiteMap *vforce) { m_VISVForce = vforce; addToStilMap(vforce)}
    void setVISVForceRange(CSCCmdValueSiteMap *range) {m_VISVForceRange = range; addToStilMap(range)}
    void setVISIForce(CSCCmdValueSiteMap *iforce, CSCCmdValueSiteMap *range) { m_VISIForce = iforce; m_VISIForceRange = range;}
    void setVISIForce(CSCCmdValueSiteMap *iforce) { m_VISIForce = iforce; addToStilMap(iforce)}
    void setVISIForceRange(CSCCmdValueSiteMap *range) {m_VISIForceRange = range; addToStilMap(range)}
	void setVISVClampHi(CSCCmdValueSiteMap *value, CSCCmdValueSiteMap *range) { m_VISVClampHi = value; m_VISVClampHiRange = range;}
    void setVISVClampHi(CSCCmdValueSiteMap *value) { m_VISVClampHi = value; addToStilMap(value)}
    void setVISVClampHiRange(CSCCmdValueSiteMap *range) {m_VISVClampHiRange = range; addToStilMap(range)}
    void setVISVClampLo(CSCCmdValueSiteMap *value, CSCCmdValueSiteMap *range) { m_VISVClampLo = value; m_VISVClampLoRange = range;} 
    void setVISVClampLo(CSCCmdValueSiteMap *value) { m_VISVClampLo = value; addToStilMap(value)} 
    void setVISVClampLoRange(CSCCmdValueSiteMap *range) {m_VISVClampLoRange = range; addToStilMap(range)}
    void setVISIClampSrc(CSCCmdValueSiteMap *value, CSCCmdValueSiteMap *range) { m_VISIClampSrc = value; m_VISIClampSrcRange = range; }
    void setVISIClampSrc(CSCCmdValueSiteMap *value) { m_VISIClampSrc = value; addToStilMap(value)} 
    void setVISIClampSrcRange(CSCCmdValueSiteMap *range) {m_VISIClampSrcRange = range; addToStilMap(range)} 
    void setVISIClampSink(CSCCmdValueSiteMap *value, CSCCmdValueSiteMap *range) { m_VISIClampSink = value; m_VISIClampSinkRange = range;} 
    void setVISIClampSink(CSCCmdValueSiteMap *value) { m_VISIClampSink = value; addToStilMap(value)} 
    void setVISIClampSinkRange(CSCCmdValueSiteMap *range) {m_VISIClampSinkRange = range; addToStilMap(range)}
	void setVISVLimitHi(CSCCmdValueSiteMap *value, CSCCmdValueSiteMap *range ) { m_VISVLimitHi = value; m_VISVLimitHiRange = range;} 
	void setVISVLimitHi(CSCCmdValueSiteMap *value) { m_VISVLimitHi = value; addToStilMap(value)} 
    void setVISVLimitHiRange(CSCCmdValueSiteMap *range) {m_VISVLimitHiRange = range; addToStilMap(range)} 
	void setVISVLimitLo(CSCCmdValueSiteMap *value, CSCCmdValueSiteMap *range) { m_VISVLimitLo = value; m_VISVLimitLoRange = range;} 
	void setVISVLimitLo(CSCCmdValueSiteMap *value) { m_VISVLimitLo = value; addToStilMap(value)} 
    void setVISVLimitLoRange(CSCCmdValueSiteMap *range) {m_VISVLimitLoRange = range; addToStilMap(range)}
	void setVISILimitHi(CSCCmdValueSiteMap *value,CSCCmdValueSiteMap *range) { m_VISILimitHi = value;m_VISILimitHiRange = range; } 
	void setVISILimitHi(CSCCmdValueSiteMap *value) { m_VISILimitHi = value; addToStilMap(value)} 
    void setVISILimitHiRange(CSCCmdValueSiteMap *range) {m_VISILimitHiRange = range; addToStilMap(range)} 
	void setVISILimitLo(CSCCmdValueSiteMap *value, CSCCmdValueSiteMap *range) { m_VISILimitLo = value; m_VISILimitLoRange = range;} 
	void setVISILimitLo(CSCCmdValueSiteMap *value) { m_VISILimitLo = value; addToStilMap(value)} 
    void setVISILimitLoRange(CSCCmdValueSiteMap *range) {m_VISILimitLoRange = range; addToStilMap(range)} 
	void setVISAlarmLimit(CSCCmdValueSiteMap *limit, CSC::DMD::CSCHDVIAlarmCond type) {m_VISAlarmLimit[type] = new CSCCmdValueSiteMap(*limit);}
	void setVISClockFreq(CSCCmdValueSiteMap *value) {m_VISClockFreq = value; addToStilMap(value)}

    void setPASVForce(CSCCmdValueSiteMap *vforce, CSCCmdValueSiteMap *range) { m_PASVForce = vforce; m_PASVForceRange = range; } 
    void setPASVForce(CSCCmdValueSiteMap *vforce) { m_PASVForce = vforce; addToStilMap(vforce)} 
    void setPASVForceRange(CSCCmdValueSiteMap *range) {m_PASVForceRange = range; addToStilMap(range)}
	void setPASClockFreq(CSCCmdValueSiteMap *value) {m_PASClockFreq = value; addToStilMap(value)}
    
	void getVISVForce(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_VISVForce; range = m_VISVForceRange;}
	void getVISIForce(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_VISIForce; range = m_VISIForceRange;}
	void getVISVClampHi(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_VISVClampHi; range = m_VISVClampHiRange;}
    void getVISVClampLo(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_VISVClampLo; range = m_VISVClampLoRange;}
    void getVISIClampSrc(CSCCmdValueSiteMap *&value,  CSCCmdValueSiteMap *&range) { value = m_VISIClampSrc; range = m_VISIClampSrcRange; }
    void getVISIClampSink(CSCCmdValueSiteMap *&value,  CSCCmdValueSiteMap *&range) { value = m_VISIClampSink; range = m_VISIClampSinkRange; }
    void getVISVLimitHi(CSCCmdValueSiteMap *&value,  CSCCmdValueSiteMap *&range) { value = m_VISVLimitHi; range = m_VISVLimitHiRange; }
	void getVISVLimitLo(CSCCmdValueSiteMap *&value,  CSCCmdValueSiteMap *&range) { value = m_VISVLimitLo; range = m_VISVLimitLoRange; }
    void getVISILimitHi(CSCCmdValueSiteMap *&value,  CSCCmdValueSiteMap *&range) { value = m_VISILimitHi; range = m_VISILimitHiRange; }
	void getVISILimitLo(CSCCmdValueSiteMap *&value,  CSCCmdValueSiteMap *&range) { value = m_VISILimitLo; range = m_VISILimitLoRange; }
	void getVISAlarmLimit(CSCCmdValueSiteMap *&value, CSC::DMD::CSCHDVIAlarmCond type) { value = m_VISAlarmLimit[type]; }
    void getVISClockFreq(CSCCmdValueSiteMap *&value) { value = m_VISClockFreq; }

    void getPASVForce(CSCCmdValueSiteMap *&value, CSCCmdValueSiteMap *&range) { value = m_PASVForce; range = m_PASVForceRange;}
	void getPASClockFreq(CSCCmdValueSiteMap *&value) { value = m_PASClockFreq; }
    void setVISSampleAvgCount(CSCCmdValueSiteMap *count) {m_VISSampleAvgCount = count; addToStilMap(count)} 
    void getVISSampleAvgCount(CSCCmdValueSiteMap *&value) { value = m_VISSampleAvgCount;}

 private:
        void init();
		void copyData(const CSCCmdHDVIPerSignal&source) {
			m_HDVIName = source.m_HDVIName;
			m_patExecName = source.m_patExecName;
			m_sigMode = source.m_sigMode;
			m_signal = source.m_signal == 0 ? 0 : new CSCCmdSignal(*source.m_signal);
			m_stilOrder = source.m_stilOrder;
			
			m_VISVForce = source.m_VISVForce == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVForce);
			m_VISVForceRange = source.m_VISVForceRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVForceRange);
			m_VISIForce = source.m_VISIForce == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISIForce);
			m_VISIForceRange = source.m_VISIForceRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISIForceRange);
			m_VISVClampLo = source.m_VISVClampLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVClampLo);
			m_VISVClampLoRange = source.m_VISVClampLoRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVClampLoRange);
			m_VISVClampHi = source.m_VISVClampHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVClampHi); 
			m_VISVClampHiRange = source.m_VISVClampHiRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVClampHiRange);
			m_VISIClampSrc = source.m_VISIClampSrc == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISIClampSrc); 
			m_VISIClampSrcRange = source.m_VISIClampSrcRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISIClampSrcRange);
			m_VISIClampSink = source.m_VISIClampSink == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISIClampSink); 
			m_VISIClampSinkRange = source.m_VISIClampSinkRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISIClampSinkRange);
			m_VISVLimitHi = source.m_VISVLimitHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVLimitHi); 
			m_VISVLimitHiRange = source.m_VISVLimitHiRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVLimitHiRange);
			m_VISVLimitLo = source.m_VISVLimitLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVLimitLo); 
			m_VISVLimitLoRange = source.m_VISVLimitLoRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISVLimitLoRange);
			m_VISILimitHi = source.m_VISILimitHi == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISILimitHi); 
			m_VISILimitHiRange = source.m_VISILimitHiRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISILimitHiRange);
			m_VISILimitLo = source.m_VISILimitLo == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISILimitLo); 
			m_VISILimitLoRange = source.m_VISILimitLoRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISILimitLoRange);
			m_VISClockFreq = source.m_VISClockFreq == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISClockFreq);
			m_VISSampleAvgCount = source.m_VISSampleAvgCount == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_VISSampleAvgCount);

			for (std::map<CSC::DMD::CSCHDVIAlarmCond, CSCCmdValueSiteMap*>::const_iterator
				 pos = source.m_VISAlarmLimit.begin(); pos != source.m_VISAlarmLimit.end(); ++pos) {		
				m_VISAlarmLimit.insert(std::make_pair(pos->first,new CSCCmdValueSiteMap(*(pos->second))));
			}
			
			m_PASVForce = source.m_PASVForce == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_PASVForce); 
			m_PASVForceRange = source.m_PASVForceRange == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_PASVForceRange);
			m_PASClockFreq = source.m_PASClockFreq == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_PASClockFreq);
		}

	std::string m_HDVIName;
	std::string m_patExecName;
	CSCCmdSignal *m_signal;
	CSC::DMD::CSCHDVIMode m_sigMode;
	int m_stilOrder;
	static double m_initValue;

    CSCCmdValueSiteMap *m_VISVForce;
    CSCCmdValueSiteMap *m_VISVForceRange;
    CSCCmdValueSiteMap *m_VISIForce;
    CSCCmdValueSiteMap *m_VISIForceRange;
    CSCCmdValueSiteMap *m_VISVClampHi;
    CSCCmdValueSiteMap *m_VISVClampHiRange;
    CSCCmdValueSiteMap *m_VISVClampLo;
    CSCCmdValueSiteMap *m_VISVClampLoRange;
    CSCCmdValueSiteMap *m_VISIClampSrc;
    CSCCmdValueSiteMap *m_VISIClampSrcRange;
    CSCCmdValueSiteMap *m_VISIClampSink;
    CSCCmdValueSiteMap *m_VISIClampSinkRange;
	CSCCmdValueSiteMap *m_VISVLimitHi;
	CSCCmdValueSiteMap *m_VISVLimitHiRange;
	CSCCmdValueSiteMap *m_VISVLimitLo;
	CSCCmdValueSiteMap *m_VISVLimitLoRange;
	CSCCmdValueSiteMap *m_VISILimitHi;
	CSCCmdValueSiteMap *m_VISILimitHiRange;
	CSCCmdValueSiteMap *m_VISILimitLo;
	CSCCmdValueSiteMap *m_VISILimitLoRange;
	CSCCmdValueSiteMap *m_VISClockFreq;
	CSCCmdValueSiteMap *m_VISSampleAvgCount;
	std::map<CSC::DMD::CSCHDVIAlarmCond, CSCCmdValueSiteMap*>  m_VISAlarmLimit;
  
    CSCCmdValueSiteMap *m_PASVForce;
    CSCCmdValueSiteMap *m_PASVForceRange;
	CSCCmdValueSiteMap *m_PASClockFreq;
    std::map<int, CSCCmdValueSiteMap *> m_stilMap;
};

#endif //_CMDDATAMODEL_HDVI_PERSIGNAL_H


