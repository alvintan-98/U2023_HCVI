#ifndef _CSC_CMD_PATTERN_BLK_COL_H_
#define _CSC_CMD_PATTERN_BLK_COL_H_

#include <map>
#include <vector>
#include "CmdResult.h"
#include "CmdPatternBlk.h"
class CSCCmdPatternBlk;

//##ModelId=41EF0728019B
class CSCCmdPatternBlkCol : public CSCCmdResult
{
 public:
    
    //##ModelId=41EF072A01D0
	CSCCmdPatternBlkCol() {};
    //##ModelId=41EF072A01DA
	~CSCCmdPatternBlkCol();
    //##ModelId=41EF072A01DB
    CSCCmdPatternBlkCol(const CSCCmdPatternBlkCol& source) {
		copyData(source);
	}
    //##ModelId=41EF072A01DD
	CSCCmdPatternBlkCol& operator=(const CSCCmdPatternBlkCol& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

    //##ModelId=41EF072A01E5
	virtual void marshal(DOMElement *parent);
    //##ModelId=41EF072A01F0
	virtual void unmarshal(DOMElement *parent);
    //##ModelId=41EF072A01FA
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdPatternBlkCol;
	}

    //##ModelId=41EF072A0203
    void add(CSCCmdPatternBlk* pattern) {
		m_patternBlk.push_back(pattern);
		m_mappedPatternBlk[pattern->getPatternName()] = pattern;
	}
    
    //##ModelId=41EF072A020C
	size_t getNumPatterns() const { return m_patternBlk.size(); }    
    //##ModelId=41EF072A020E
	std::vector<CSCCmdPatternBlk*>getPatterns() const { return m_patternBlk; }    
    //##ModelId=41EF072A0216
	CSCCmdPatternBlk* findByName(const std::string name) const {
		CSCCmdPatternBlk *pattern = 0;
		std::map<std::string,CSCCmdPatternBlk*>::const_iterator pos;
		if ((pos = m_mappedPatternBlk.find(name)) != m_mappedPatternBlk.end()) {
			pattern = pos->second;
		}
		return pattern;
	}

    virtual std::string toString();

private:
    //##ModelId=41EF072A0220
	void copyData(const CSCCmdPatternBlkCol& source) {
		for (std::vector<CSCCmdPatternBlk*>::const_iterator pos =
		  source.m_patternBlk.begin(); pos != source.m_patternBlk.end(); ++pos) {
			add(new CSCCmdPatternBlk(*(*pos)));
		}
	}
    
    //##ModelId=41EF072A01BD
	std::vector<CSCCmdPatternBlk*>m_patternBlk;    
    //##ModelId=41EF072A01C6
	std::map<std::string,CSCCmdPatternBlk*>m_mappedPatternBlk;
};

#endif //_CSC_CMD_PATTERN_BLK_COL_H_
