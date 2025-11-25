#ifndef _CSC_CMD_SCAN_ENTRY_H_
#define _CSC_CMD_SCAN_ENTRY_H_

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include "CmdResult.h"


//##ModelId=41E8136C038B
class CSCCmdScanEntry : public CSCCmdResult
{
 public:
    //##ModelId=41E8136E02CF
	CSCCmdScanEntry();
    //##ModelId=41E8136E02D0
	~CSCCmdScanEntry() { clear(); }    

    //##ModelId=41E8136E02DB
	CSCCmdScanEntry& operator=(const CSCCmdScanEntry& source) {
		if (this != &source) {
             m_uiScanLength     = source.m_uiScanLength;
             m_uiScanInversion  = source.m_uiScanInversion;
             m_strScanInName    = source.m_strScanInName;
             m_strScanOutName   = source.m_strScanOutName;
             m_strScanClkName   = source.m_strScanClkName;
        }
		return *this;
	}

    //##ModelId=41E8136E02E3
	virtual void marshal(DOMElement *parent);
    //##ModelId=41E8136E02E6
	virtual void unmarshal(DOMElement *parent);
    //##ModelId=41E8136E02EF
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdScanEntry;
	}

    //##ModelId=41E8136E02F8
    unsigned long long getScanLength(){ return m_uiScanLength; }
    //##ModelId=41E8136E02F9
    unsigned int      getScanInversion(){ return m_uiScanInversion; }
    //##ModelId=41E8136E02FA
    std::string getScanInName() { return m_strScanInName;  }
    //##ModelId=41E8136E0301
    std::string getScanOutName() { return m_strScanOutName; }
    //##ModelId=41E8136E0302
    std::string getScanClkName() { return m_strScanClkName; }
    std::string getChainName() { return m_strChainName; }
    
    
    //##ModelId=41E8136E030B
    void setScanLength( unsigned long long inValue ) {
        m_uiScanLength = inValue;
    }

    //##ModelId=41E8136E030D
    void setScanInversion( unsigned int inValue ){
        m_uiScanInversion = inValue;
    }
    //##ModelId=41E8136E0316
    void setScanInName( std::string &inValue ){
        m_strScanInName = inValue;
    }

    //##ModelId=41E8136E0320
    void setScanOutName( std::string &inValue ){
        m_strScanOutName = inValue;
    }
    //##ModelId=41E8136E0322
    void setScanClkName( std::string &inValue ){
        m_strScanClkName = inValue;
    }

    void setChainName( std::string &inValue ) {
        m_strChainName = inValue;
    }
        
    virtual std::string toString();

private:

    //##ModelId=41E8136E02A7
    unsigned long long m_uiScanLength;
    //##ModelId=41E8136E02A8
    unsigned int m_uiScanInversion;
    //##ModelId=41E8136E02B1
    std::string m_strScanInName;
    //##ModelId=41E8136E02BB
    std::string m_strScanOutName;
    //##ModelId=41E8136E02C5
    std::string m_strScanClkName;

    std::string m_strChainName;



    //##ModelId=41E8136E032B
    void clear();
   
};


#endif //_CSC_CMD_SCAN_ENTRY_H_
