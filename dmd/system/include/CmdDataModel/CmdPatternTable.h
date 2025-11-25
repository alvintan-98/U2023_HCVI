#ifndef _CSC_CMD_PATTERN_TABLE_H_
#define _CSC_CMD_PATTERN_TABLE_H_

#include <limits>
#include <map>
#include <vector>
#include "CmdResult.h"
#include "CmdPatternEntry.h"

#ifdef max
#undef max
#endif

class CSCCmdPatternTable : public CSCCmdResult
{
 public:
	CSCCmdPatternTable()
	  : m_seqStartOffset(0),
		m_failOffset(std::numeric_limits<unsigned long long>::max()),
		m_failSite(std::numeric_limits<unsigned int>::max()) {}
	~CSCCmdPatternTable() {
		for (std::vector<CSCCmdPatternEntry*>::iterator pos =
		  m_patterns.begin(); pos != m_patterns.end(); ++pos) {
			delete *pos;
		}
		m_patterns.clear();
		m_mappedPatterns.clear();
	}
	CSCCmdPatternTable(const CSCCmdPatternTable& source) {
		copyData(source);
	}
	CSCCmdPatternTable& operator=(const CSCCmdPatternTable& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdPatternTable;
	}

	void add(CSCCmdPatternEntry *pattern) {
		m_patterns.push_back(pattern);
		m_mappedPatterns[pattern->getPatternName()] = pattern;
	}
	size_t getNumPatterns() const { return m_patterns.size(); }
	std::vector<CSCCmdPatternEntry*>getPatterns() const { return m_patterns; }
	CSCCmdPatternEntry *findByName(const std::string name) const {
		CSCCmdPatternEntry *pattern = 0;
		std::map<std::string,CSCCmdPatternEntry*>::const_iterator pos;
		if ((pos = m_mappedPatterns.find(name)) != m_mappedPatterns.end()) {
			pattern = pos->second;
		}
		return pattern;
	}

	void setSeqStartPattern(const std::string& pattern) {
		m_seqStartPattern = pattern;
	}
	const std::string& getSeqStartPattern() const { return m_seqStartPattern; }

	void setSeqStartOffset(unsigned long long offset) {
		m_seqStartOffset = offset;
	}
	unsigned long long getSeqStartOffset() const { return m_seqStartOffset; }

	void setFailPattern(const std::string& pattern) {
		m_failPattern = pattern;
	}
	const std::string& getFailPattern() const { return m_failPattern; }

	void setFailOffset(unsigned long long offset) {
		m_failOffset = offset;
	}
	unsigned long long getFailOffset() const { return m_failOffset; }

	void setFailSite(unsigned int sit) { m_failSite = sit; }
	unsigned int getFailSite() const { return m_failSite; }

private:
	void copyData(const CSCCmdPatternTable& source) {
		for (std::vector<CSCCmdPatternEntry*>::const_iterator pos =
		  source.m_patterns.begin(); pos != source.m_patterns.end(); ++pos) {
			add(new CSCCmdPatternEntry(*(*pos)));
		}
		m_seqStartPattern = source.m_seqStartPattern;
		m_seqStartOffset = source.m_seqStartOffset;
		m_failPattern = source.m_failPattern;
		m_failOffset = source.m_failOffset;
		m_failSite = source.m_failSite;
	}

	std::vector<CSCCmdPatternEntry*>m_patterns;
	std::map<std::string,CSCCmdPatternEntry*>m_mappedPatterns;
	std::string m_seqStartPattern;
	unsigned long long m_seqStartOffset;
	std::string m_failPattern;
	unsigned long long m_failOffset;
	unsigned int m_failSite;
};

#endif //_CSC_CMD_PATTERN_TABLE_H_
