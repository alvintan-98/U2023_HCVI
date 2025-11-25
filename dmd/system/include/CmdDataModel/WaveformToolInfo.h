#ifndef _CSC_CMD_WaveformToolInfo_H_
#define _CSC_CMD_WaveformToolInfo_H_

#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdDCLevelsPerSignal.h"
#include "VisualizePinPmu.h"
#include "CmdWaveform.h"

class CSCCmdWaveformToolInfo : public CSCCmdResult
{
 public:
	CSCCmdWaveformToolInfo() : 
                m_addr(-1), 
                m_period(0),
                m_waveform(0),
                m_dclevel(0),
                m_pinpmu(0) {};
	~CSCCmdWaveformToolInfo() { 
           m_signalName.clear(); 
           delete m_waveform;
           delete m_dclevel;
           delete m_pinpmu;
        }
	CSCCmdWaveformToolInfo(const CSCCmdWaveformToolInfo& source) {
           copyData(source);
	}
	CSCCmdWaveformToolInfo& operator=(const CSCCmdWaveformToolInfo& source) {
		if (this != &source) {
                   copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::WaveformToolInfo;
	}

	void setSignalName(const std::string& name) { m_signalName = name; }
	std::string getSignalName() const { return m_signalName; }
        void setVecAddr(unsigned long long addr ) { m_addr  = addr; }
        unsigned long long getVecAddr() { return m_addr; }
        void setPeriod(double period) { m_period = period; }
        double getPeriod() { return m_period; }
        void setWFTName(const std::string &name) { m_wftName = name; }
        std::string getWFTName() const { return m_wftName; }
        void setTimingName(const std::string &name) { m_timingName = name; }
        std::string getTimingName() const { return m_timingName; }
        void setWaveform(CSCCmdWaveform *waveform) { m_waveform = waveform; }
        CSCCmdWaveform *getWaveform() { return m_waveform; }
        void setDCLevels(CSCCmdDCLevelsPerSignal *dclevel) { m_dclevel = dclevel; }
        CSCCmdDCLevelsPerSignal *getDCLevels() { return m_dclevel; }
        void setPinPMU(CSCVisualizePinPmu *pinpmu) { m_pinpmu = pinpmu; }
        CSCVisualizePinPmu *getPinPMU() { return m_pinpmu; }
private:
        void copyData(const CSCCmdWaveformToolInfo& source) {
           m_signalName = source.m_signalName;
           m_addr = source.m_addr;
           m_timingName = source.m_timingName;
           m_period = source.m_period;
           m_wftName = source.m_wftName;
           if ( source.m_waveform ) {
              m_waveform = new CSCCmdWaveform;
              *m_waveform = *(source.m_waveform);
           }
           if ( source.m_dclevel) {
              m_dclevel = new CSCCmdDCLevelsPerSignal;
              *m_dclevel = *(source.m_dclevel);
           }
           if ( source.m_pinpmu ) {
               m_pinpmu = new CSCVisualizePinPmu;
               *m_pinpmu = *(source.m_pinpmu);
           }
        }
	std::string m_signalName;
        long long m_addr;
        double m_period;
        std::string m_timingName;
        std::string m_wftName;
        CSCCmdWaveform *m_waveform;
        CSCCmdDCLevelsPerSignal *m_dclevel;
        CSCVisualizePinPmu *m_pinpmu;
};

#endif //_CSC_CMD_WaveformToolInfo_H_
