#ifndef _CSC_CMD_PATTERN_ENTRY_H_
#define _CSC_CMD_PATTERN_ENTRY_H_

#include <string>
#include "CmdResult.h"

class CSCCmdPatternEntry : public CSCCmdResult
{
 public:
	CSCCmdPatternEntry()
	  : m_startAddr(0),
		m_size(0),
		m_scanSize(0),
		m_deterministic(true) {}
	~CSCCmdPatternEntry() {}
	CSCCmdPatternEntry(const CSCCmdPatternEntry& source) {
		m_fileName = source.m_fileName;
		m_patternName = source.m_patternName ;
		m_startAddr = source.m_startAddr ;
		m_size = source.m_size ;
		m_scanSize = source.m_scanSize ;
		m_deterministic = source.m_deterministic ;
	}
	CSCCmdPatternEntry& operator=(const CSCCmdPatternEntry& source) {
		if (this != &source) {
			m_fileName = source.m_fileName;
			m_patternName = source.m_patternName ;
			m_startAddr = source.m_startAddr ;
			m_size = source.m_size ;
			m_scanSize = source.m_scanSize ;
			m_deterministic = source.m_deterministic ;
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdPatternEntry;
	}

	void setFileName(const std::string& name) { m_fileName = name; }
	std::string getFileName() const { return m_fileName; }

	void setPatternName(const std::string& name) { m_patternName = name; }
	std::string getPatternName() const { return m_patternName; }

	void setStartAddr(unsigned long long addr) { m_startAddr = addr; }
	unsigned long long getStartAddr() const { return m_startAddr; }

	void setSize(unsigned long long size) { m_size = size; }
	unsigned long long getSize() const { return m_size; }

	void setScanSize(unsigned long long size) { m_scanSize = size; }
	unsigned long long getScanSize() const { return m_scanSize; }

	void setDeterministic(bool value) { m_deterministic = value; }
	bool isDeterministic() const { return m_deterministic; }

private:
	std::string m_fileName;
	std::string m_patternName;
	unsigned long long m_startAddr;
	unsigned long long m_size;
	unsigned long long m_scanSize;
	bool m_deterministic;
};


#endif //_CSC_CMD_PATTERN_ENTRY_H_
