#ifndef _CSC_CMD_DMD_STRING_STRING_MAP_H_

#include <map>
#include <string>
#include "CmdResult.h"

class CSCCmdStringStringMap : public CSCCmdResult
{
 public:
	CSCCmdStringStringMap() {};
	~CSCCmdStringStringMap() {};
	CSCCmdStringStringMap(const CSCCmdStringStringMap& source)
	  : m_map(source.m_map) {}
	CSCCmdStringStringMap& operator=(const CSCCmdStringStringMap& source) {
		if (this != &source) {
			m_map = source.m_map;
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdStringStringMap;
	}

	void addMapEntry(const std::string& key, const std::string& value) {
		m_map[key] = value;
	}
	std::map<std::string,std::string>getMap() const {
		return m_map;
	}

private:
	std::map<std::string,std::string>m_map;
};

#define  _CSC_CMD_DMD_STRING_STRING_MAP_H_
#endif //_CSC_CMD_DMD_STRING_STRING_MAP_H_
