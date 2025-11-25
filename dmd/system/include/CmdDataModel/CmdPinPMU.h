#ifndef INCLUDE_EXEUTIL_CMD_PinPMU_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_PinPMU_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CscDmdApi.h"
#include "CmdPinPMUPerSignal.h"

class CSCCmdPinPMU : public CSCCmdResult
{
  public:
	CSCCmdPinPMU();


	CSCCmdPinPMU(const CSCCmdPinPMU& source)
	  : m_pinPmuName(source.m_pinPmuName),
		m_patExecName(source.m_patExecName) {
		for (std::map<std::string,CSCCmdPinPMUPerSignal*>::const_iterator
		  pos = source.m_PinPMU.begin(); pos != source.m_PinPMU.end();
		  ++pos) {
			m_PinPMU.insert(std::make_pair(pos->first,
			  new CSCCmdPinPMUPerSignal(*(pos->second))));
		}
	}
	virtual ~CSCCmdPinPMU();

	CSCCmdPinPMU& operator=(const CSCCmdPinPMU& source) {
		if (this != &source) {
	  		m_pinPmuName = source.m_pinPmuName;
			m_patExecName = source.m_patExecName;
			for (std::map<std::string,CSCCmdPinPMUPerSignal*>::const_iterator
			  pos = source.m_PinPMU.begin(); pos != source.m_PinPMU.end();
			  ++pos) {
				m_PinPMU.insert(std::make_pair(pos->first,
				  new CSCCmdPinPMUPerSignal(*(pos->second))));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdPinPMU;}

	void setName(const std::string &name) { m_pinPmuName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
	std::string getName() const { return m_pinPmuName; }
	std::string getPatExecName() const { return m_patExecName; }
	bool addPinPMUPerSignal(CSCCmdPinPMUPerSignal *PinPMU);
	std::map<std::string, CSCCmdPinPMUPerSignal *>  getPinPMUMap() const {
	   return m_PinPMU;
	}
	bool isMatch(CSCCmdPinPMU *PinPMU);

	virtual std::string toSTILString()const;

        void setDelayExpr(const std::string &expr) { m_delayExpr = expr; }
        void setDelay(double delay) { m_delay = delay; }
        std::string getDelayExpr() { return m_delayExpr; }
        double getDelay() { return m_delay; }
        void addStilMap(int stilOrder, CSCCmdPinPMUPerSignal *ppmu) { m_stilMap[stilOrder] = ppmu; }


 private:
	std::string m_pinPmuName;
	std::string m_patExecName;
	std::map<std::string, CSCCmdPinPMUPerSignal *> m_PinPMU;
        std::string m_delayExpr;
        double m_delay;
	std::map<int, CSCCmdPinPMUPerSignal *> m_stilMap;

};

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
