#ifndef _CSC_WFC_EVENT_H_
#define _CSC_WFC_EVENT_H_
#include <string>
#include "CSCSpecEquData.h"

class CSCWfcEvent 
{
public: 
    CSCWfcEvent(const std::string eventStr, CSCSpecEquData *data) {
        m_eventStr = eventStr;
        if ( !eventStr.empty() ) {
            m_eventChar = m_eventStr[0];
        }
        else {
            m_eventChar = 0;
        }
        m_data = data;
    }
  CSCWfcEvent(const CSCWfcEvent& theOther){
    m_eventStr = theOther.m_eventStr;
    m_eventChar = theOther.m_eventChar;
    m_data = new CSCSpecEquData(*(theOther.m_data));
  }
  
    CSCWfcEvent() { m_data = 0; m_eventStr.clear(); m_eventChar = 0; }
    ~CSCWfcEvent() { delete m_data;}
    void setEventChar(const char eventChar) {
        m_eventChar = eventChar;
    }
    char getEventChar() {
        return m_eventChar;
    }

    void setEventStr(const std::string &eventStr) {
        m_eventStr = eventStr;
    }

    std::string getEventStr() { return m_eventStr; }

    void setEquData(CSCSpecEquData *data) {
        delete m_data;
        m_data = data;
    }
    CSCSpecEquData *getEquData() { return m_data; }
private:
    std::string m_eventStr;
    char m_eventChar;
    CSCSpecEquData *m_data;
};

#endif
