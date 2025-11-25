#ifndef INCLUDE_EXEUTIL_CMD_VIS_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_VIS_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CscDmdApi.h"
#include "CmdVISPerSignal.h"

class CSCCmdVIS : public CSCCmdResult
{
  public:
	CSCCmdVIS();


	CSCCmdVIS(const CSCCmdVIS& source)
	  : m_visName(source.m_visName),
		m_patExecName(source.m_patExecName) {
		for (std::map<std::string,CSCCmdVISPerSignal*>::const_iterator
		  pos = source.m_VIS.begin(); pos != source.m_VIS.end();
		  ++pos) {
			m_VIS.insert(std::make_pair(pos->first,
			  new CSCCmdVISPerSignal(*(pos->second))));
		}
	}
	virtual ~CSCCmdVIS();

	CSCCmdVIS& operator=(const CSCCmdVIS& source) {
		if (this != &source) {
	  		m_visName = source.m_visName;
			m_patExecName = source.m_patExecName;
			for (std::map<std::string,CSCCmdVISPerSignal*>::const_iterator
			  pos = source.m_VIS.begin(); pos != source.m_VIS.end();
			  ++pos) {
				m_VIS.insert(std::make_pair(pos->first,
				  new CSCCmdVISPerSignal(*(pos->second))));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdVIS;}

	void setName(const std::string &name) { m_visName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
	std::string getName() const { return m_visName; }
	std::string getPatExecName() const { return m_patExecName; }
	bool addVISPerSignal(CSCCmdVISPerSignal *VIS);
	std::map<std::string, CSCCmdVISPerSignal *>  getVISMap() const {
	   return m_VIS;
	}
	bool isMatch(CSCCmdVIS *VIS);

	virtual std::string toSTILString()const;

        void setDelayExpr(const std::string &expr) { m_delayExpr = expr; }
        void setDelay(double delay) { m_delay = delay; }
        std::string getDelayExpr() { return m_delayExpr; }
        double getDelay() { return m_delay; }
        void addStilMap(int stilOrder, CSCCmdVISPerSignal *VIS) { m_stilMap[stilOrder] = VIS; }

 private:
	std::string m_visName;
	std::string m_patExecName;
	std::map<std::string, CSCCmdVISPerSignal *> m_VIS;
        std::string m_delayExpr;
        double m_delay;
	std::map<int, CSCCmdVISPerSignal *> m_stilMap;

};

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
