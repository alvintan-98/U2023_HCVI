#ifndef _CSC_CMD_PATTERN_BLOCK_H_
#define _CSC_CMD_PATTERN_BLOCK_H_

#include <string>
#include <vector>
#include <map>
#include "CmdResult.h"
#include "CmdPatternLabelCol.h"
#include "CmdPatternLabel.h"


class CSCCmdPatternBlk : public CSCCmdResult
{
 public:
    CSCCmdPatternBlk();    
	~CSCCmdPatternBlk() { clear(); };    
	CSCCmdPatternBlk( const CSCCmdPatternBlk& source );    
    CSCCmdPatternBlk& operator=(const CSCCmdPatternBlk& source);
     
	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
    virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdPatternBlk;
	}
    
    CSCCmdPatternLabelCol * getPatternLabelCol() const
                        { return m_pPatLabelCol; }    
    
	void setFileName(const std::string& name) { m_fileName = name; }
    std::string getFileName() const { return m_fileName; }
    void setPatternName(const std::string& name) { m_patternName = name; }    
	std::string getPatternName() const { return m_patternName; }    
	void setStartAddr(unsigned long long addr) { m_startAddr = addr; }    
	unsigned long long getStartAddr() const { return m_startAddr; }    
	void setSize(unsigned long long size) { m_size = size; }    
	unsigned long long getSize() const { return m_size; }    

   
    void setPatLabelCol( CSCCmdPatternLabelCol* pLabelCol );
    virtual std::string toString();
  

    
private:

    void clear();  
	std::string m_fileName;    
	std::string m_patternName;    
	unsigned long long m_startAddr;    
	unsigned long long m_size;    
    CSCCmdPatternLabelCol *m_pPatLabelCol;
};


#endif //_CSC_CMD_PATTERN_BLOCK_H_
