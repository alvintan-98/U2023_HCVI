#ifndef _CSC_CMD_SCAN_STRUCTURES_H_
#define _CSC_CMD_SCAN_STRUCTURES_H_

#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdScanChain.h"

class CSCCmdScanStructures : public CSCCmdResult
{
 public:
	CSCCmdScanStructures() {}
	CSCCmdScanStructures(const CSCCmdScanStructures& source)
	  : m_name(source.m_name),
		m_chains(source.m_chains) {}
	~CSCCmdScanStructures() {}
	CSCCmdScanStructures &operator=(const CSCCmdScanStructures& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_chains = source.m_chains;
		}
		return *this;
	}

	void setName(const std::string &name){ m_name = name; }
	const std::string& getName() const { return m_name; }

	void addChain(const CSCCmdScanChain& chain) {
		m_chains.push_back(chain);
	}
	const std::vector<CSCCmdScanChain>&getChains() const { return m_chains; }

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdScanStructures;
	}

	virtual std::string toSTILString()const;

private:
	std::string m_name;
	std::vector<CSCCmdScanChain>m_chains;
};


#endif //_CSC_CMD_SCAN_STRUCTURES_H_

