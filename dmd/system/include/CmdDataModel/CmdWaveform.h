#ifndef _CSC_CMD_WAVEFORM_H_
#define _CSC_CMD_WAVEFORM_H_

#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdTimeEvent.h"

class CSCCmdWaveform : public CSCCmdResult
{
 public:
	CSCCmdWaveform() : m_wfc(0) {};
	~CSCCmdWaveform() { 
           std::vector<CSCCmdTimeEvent *>::iterator pos;
           for ( pos = m_events.begin(); pos != m_events.end(); ++pos) {
              delete (*pos);
           }
           m_events.clear(); 
        }
	CSCCmdWaveform(const CSCCmdWaveform& source) {
           copyData(source);
	}
	CSCCmdWaveform& operator=(const CSCCmdWaveform& source) {
		if (this != &source) {
                   copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdWaveform;
	}

	void setSignalName(const std::string& name) { m_signalName = name; }
	std::string getSignalName() const { return m_signalName; }

	void setWfc(char wfc) { m_wfc = wfc; }
	char getWfc() const { return m_wfc; }
	
	void addEvent(CSCCmdTimeEvent *event) { m_events.push_back(event); }
	size_t getNumEvent() const { return m_events.size(); }
	std::vector<CSCCmdTimeEvent*>getEvents() const { return m_events; }
	CSCCmdTimeEvent* getEventByIndex(unsigned int index) {
		std::vector<CSCCmdTimeEvent*>::iterator pos;
        for (pos = m_events.begin(); pos != m_events.end(); ++pos) {
			if ((*pos)->getEventNumber() == index) {
				return (*pos);
			}
		}
		return 0;
	}

        void setPatExecName(const std::string &name) { m_patExecName = name; }
        std::string getPatExecName() { return m_patExecName; }
	virtual std::string toSTILString()const;

private:
        void copyData(const CSCCmdWaveform& source) {
           m_signalName = source.m_signalName;
           m_wfc = source.m_wfc;
           m_patExecName = source.m_patExecName;
           std::vector<CSCCmdTimeEvent *> events = source.getEvents();
           std::vector<CSCCmdTimeEvent *>::iterator pos;
           for ( pos = events.begin(); pos != events.end(); ++pos) {
              if ( *pos ) {
                 CSCCmdTimeEvent *newEvent = new CSCCmdTimeEvent;
                 *newEvent = *(*pos);
                 m_events.push_back(newEvent);
              }
           }
        }
	std::string m_signalName;
	char m_wfc;
	std::vector<CSCCmdTimeEvent*>m_events;
        std::string m_patExecName;
};


#endif //_CSC_CMD_WAVEFORM_H_
