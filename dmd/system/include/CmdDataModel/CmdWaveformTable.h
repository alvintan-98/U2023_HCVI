#ifndef _CSC_CMD_WAVEFORM_TABLE_H_
#define _CSC_CMD_WAVEFORM_TABLE_H_

#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdTimingPerSignal.h"
#include "CmdValueSiteMap.h"

class CSCCmdWaveformTable : public CSCCmdResult
{
 public:
	CSCCmdWaveformTable() : m_periodVal(0), m_passFlag(0) {};
	~CSCCmdWaveformTable() {
		for (std::vector<CSCCmdTimingPerSignal*>::iterator pos = m_timingPerSig.begin();
		  pos != m_timingPerSig.end(); ++pos) {
			delete *pos;
		}
		m_timingPerSig.clear();
                delete m_periodVal;
	};
	CSCCmdWaveformTable(const CSCCmdWaveformTable& source) {
		copyData(source);
	}
	CSCCmdWaveformTable& operator=(const CSCCmdWaveformTable& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdWaveformTable;
	}

	void setName(const std::string& name) { m_name = name; }
	std::string getName() const { return m_name; }

	void setPeriod(double period) { 
        if ( !m_periodVal ) {
            m_periodVal = new CSCCmdValueSiteMap;
        }
        m_periodVal->setValue(period, 0); 
    }
	double getPeriod() const { return m_periodVal?m_periodVal->getValue(0):0.0; }

        void setPeriodVal(CSCCmdValueSiteMap *value) {delete m_periodVal; m_periodVal = value; }
        CSCCmdValueSiteMap *getPeriodVal() const { return m_periodVal; }
	
	void addTimingPerSignal(CSCCmdTimingPerSignal *timing) {
		m_timingPerSig.push_back(timing);
	}
	std::vector<CSCCmdTimingPerSignal*>getTimingPerSignal() const { return m_timingPerSig; } 
    
        void setPatExecName(const std::string &name) { m_patExecName = name; }
        std::string getPatExecName() const { return m_patExecName; }

	// get timingpersignal by signal name
	CSCCmdTimingPerSignal *findByName(const std::string name) const {
		std::vector<CSCCmdTimingPerSignal*>::const_iterator pos;
		for (pos = m_timingPerSig.begin(); pos != m_timingPerSig.end(); ++pos) {
			CSCCmdTimingPerSignal *persig = (*pos);
			CSCCmdSignal* signal = persig->getSignal();
			if((signal->getName()) == name) {
				return persig;
			}
		}		
		return 0;
    }


	// get pass flag
	bool getPassFlag()const{return m_passFlag;}
	// set pass flag
	void setPassFlag(bool passFlag) {m_passFlag = passFlag;}
	
	// get message
	std::string getMessage()const {return m_message;}
	// set message
	void setMessage(std::string message) {m_message = message;}

	// get string in stil format
	virtual std::string toSTILString()const;

private:
	void copyData(const CSCCmdWaveformTable& source) {
		m_name = source.m_name;
                m_patExecName = source.m_patExecName;
                if ( source.m_periodVal ) {
                    m_periodVal = new CSCCmdValueSiteMap;
                    *m_periodVal = *(source.m_periodVal);
                }
		for (std::vector<CSCCmdTimingPerSignal*>::const_iterator pos =
		  source.m_timingPerSig.begin(); pos != source.m_timingPerSig.end(); ++pos) {
			addTimingPerSignal(new CSCCmdTimingPerSignal(*(*pos)));
		}
	}

	std::string m_name;
	std::vector<CSCCmdTimingPerSignal*>m_timingPerSig;
	CSCCmdValueSiteMap *m_periodVal;
	std::string m_patExecName;

	bool			m_passFlag;
	std::string		m_message;

};

#endif //_CSC_CMD_WAVEFORM_TABLE_H_
