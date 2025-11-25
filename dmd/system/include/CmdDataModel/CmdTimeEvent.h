#ifndef _CSC_CMD_TIME_EVENT_H_
#define _CSC_CMD_TIME_EVENT_H_

#include "CmdResult.h"
#include "CmdValueSiteMap.h"

class CSCCmdTimeEvent : public CSCCmdResult
{
 public:
	CSCCmdTimeEvent() : m_time(0), m_timeVal(0), m_passFlag(0) {};
	~CSCCmdTimeEvent() {delete m_timeVal;}
	CSCCmdTimeEvent(const CSCCmdTimeEvent& source) {
        copyData(source);
	}
	CSCCmdTimeEvent& operator=(const CSCCmdTimeEvent& source) {
		if (this != &source) {
            copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdTimeEvent;
	}

	// set event number
	void setEventNumber(unsigned int number) {m_eventNumber = number;}
	// get event number
	unsigned int getEventNumber() const {return m_eventNumber;}

	// set time value
	void setTime(double time) { 
           if ( !m_timeVal ) {
              m_timeVal = new CSCCmdValueSiteMap;
           }
           m_timeVal->setValue(time, 0);
        }
	// get time value
	double getTime() const { return m_timeVal?m_timeVal->getValue(0):0.0; } 
   
        void setTimeVal(CSCCmdValueSiteMap *value) { delete m_timeVal; m_timeVal = value; }
    CSCCmdValueSiteMap *getTimeVal() const { return m_timeVal; }

	// set event
	void setEvent(const std::string& event) { m_event = event; }
	// get event
	std::string getEvent() const { return m_event; }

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
    void copyData(const CSCCmdTimeEvent &source) {
		m_eventNumber = source.m_eventNumber; 
        m_time = source.m_time; 
        m_event = source.m_event; 
        if ( source.m_timeVal ) { 
            m_timeVal = new CSCCmdValueSiteMap; 
            *m_timeVal = *(source.m_timeVal); 
        }
    }

	unsigned int m_eventNumber;
	std::string m_event;
	double m_time;
    CSCCmdValueSiteMap *m_timeVal;

	bool			m_passFlag;
	std::string		m_message;
};


#endif //_CSC_CMD_TIME_EVENT_H_

