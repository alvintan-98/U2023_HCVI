#ifndef _CSC_CMD_DMD_UINT_STRING_MAP_H_

#include <map>
#include <string>
#include "CmdResult.h"

class CSCCmdUintStringMap : public CSCCmdResult
{
 public:
	CSCCmdUintStringMap() {};
	~CSCCmdUintStringMap() {};
	CSCCmdUintStringMap(const CSCCmdUintStringMap& source)
	  : m_map(source.m_map) {}
	CSCCmdUintStringMap& operator=(const CSCCmdUintStringMap& source) {
		if (this != &source) {
			m_map = source.m_map;
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdUintStringMap;
	}

	void addMapEntry(unsigned int key, const std::string& value) {
		m_map[key] = value;
	}
	std::map<unsigned int,std::string>getMap() const {
		return m_map;
	}

private:
	std::map<unsigned int,std::string>m_map;
};

#define  _CSC_CMD_DMD_UINT_STRING_MAP_H_
#endif //_CSC_CMD_DMD_UINT_STRING_MAP_H_
