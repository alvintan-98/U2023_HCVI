#ifndef INCLUDE_EXEUTIL_CMD_DPS_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_DPS_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CscDmdApi.h"
#include "CmdDPSPerSignal.h"

class CSCCmdDPS : public CSCCmdResult
{
  public:
	CSCCmdDPS();


	CSCCmdDPS(const CSCCmdDPS& source)
	  : m_dpsName(source.m_dpsName),
		m_patExecName(source.m_patExecName) {
		for (std::map<std::string,CSCCmdDPSPerSignal*>::const_iterator
		  pos = source.m_DPS.begin(); pos != source.m_DPS.end();
		  ++pos) {
			m_DPS.insert(std::make_pair(pos->first,
			  new CSCCmdDPSPerSignal(*(pos->second))));
		}
	}
	virtual ~CSCCmdDPS();

	CSCCmdDPS& operator=(const CSCCmdDPS& source) {
		if (this != &source) {
	  		m_dpsName = source.m_dpsName;
			m_patExecName = source.m_patExecName;
			for (std::map<std::string,CSCCmdDPSPerSignal*>::const_iterator
			  pos = source.m_DPS.begin(); pos != source.m_DPS.end();
			  ++pos) {
				m_DPS.insert(std::make_pair(pos->first,
				  new CSCCmdDPSPerSignal(*(pos->second))));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDPS;}

	void setName(const std::string &name) { m_dpsName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
	std::string getName() const { return m_dpsName; }
	std::string getPatExecName() const { return m_patExecName; }
	//bool addDPSPerSignal(CSCCmdDPSPerSignal *DPS, bool check=false);
	bool addDPSPerSignal(CSCCmdDPSPerSignal *DPS);
	std::map<std::string, CSCCmdDPSPerSignal *>  getDPSMap() const {
	   return m_DPS;
	}
	bool isMatch(CSCCmdDPS *DPS);

	virtual std::string toSTILString()const;

        void setDelayExpr(const std::string &expr) { m_delayExpr = expr; } 
        void setDelay(double delay) { m_delay = delay; }
        std::string getDelayExpr() { return m_delayExpr; }
        double getDelay() { return m_delay; }
	void addStilMap(int stilOrder, CSCCmdDPSPerSignal *DPS) { m_stilMap[stilOrder] = DPS; }

 private:
	std::string m_dpsName;
	std::string m_patExecName;
	std::map<std::string, CSCCmdDPSPerSignal *> m_DPS;
        std::string m_delayExpr;
        double m_delay;
        std::map<int, CSCCmdDPSPerSignal *> m_stilMap;

};

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
