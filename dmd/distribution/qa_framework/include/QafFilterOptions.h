#ifndef _QAF_FILTER_OPTIONS_H_

#include <bitset>
#include <map>
#include <vector>
#include "CmdResult.h"

class CSCQafFilterOptions : public CSCCmdResult
{
 public:
	CSCQafFilterOptions()
	{
	}
	~CSCQafFilterOptions(){}
	CSCQafFilterOptions(const CSCQafFilterOptions& source) {
		copyData(source);
	}
	CSCQafFilterOptions& operator=(const CSCQafFilterOptions& source) {
		if (this != &source) {
			copyData(source);
		}

		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::QafFilterOptions;
	}

	void addFixtureType(std::string name, long unsigned int value) {
	  m_fixtureType[name] = value;
	}
	std::map<std::string, long unsigned int> getFixtureType() {
	  return m_fixtureType;
	}

private:
	void copyData(const CSCQafFilterOptions& source) {
		m_fixtureType = source.m_fixtureType;
	}

	std::map<std::string, long unsigned int>m_fixtureType;
};


#define  _QAF_FILTER_OPTIONS_H_
#endif //_QAF_FILTER_OPTIONS_H_
