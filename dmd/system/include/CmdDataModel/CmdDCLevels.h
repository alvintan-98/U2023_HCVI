#ifndef INCLUDE_EXEUTIL_CMD_DCLevels_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_DCLevels_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CscDmdApi.h"
#include "CmdDCLevelsPerSignal.h"

class CSCCmdDCLevels : public CSCCmdResult
{
  public:
	CSCCmdDCLevels();

	CSCCmdDCLevels(const CSCCmdDCLevels& source)
	  : m_dcName(source.m_dcName),
		m_patExecName(source.m_patExecName) {
		for (std::map<std::string,CSCCmdDCLevelsPerSignal*>::const_iterator
		  pos = source.m_dcLevels.begin(); pos != source.m_dcLevels.end();
		  ++pos) {
			m_dcLevels.insert(std::make_pair(pos->first,
			  new CSCCmdDCLevelsPerSignal(*(pos->second))));
		}
	}
	virtual ~CSCCmdDCLevels();

	CSCCmdDCLevels& operator=(const CSCCmdDCLevels& source) {
		if (this != &source) {
	  		m_dcName = source.m_dcName;
			m_patExecName = source.m_patExecName;
			for (std::map<std::string,CSCCmdDCLevelsPerSignal*>::const_iterator
			  pos = source.m_dcLevels.begin(); pos != source.m_dcLevels.end();
			  ++pos) {
				m_dcLevels.insert(std::make_pair(pos->first,
				  new CSCCmdDCLevelsPerSignal(*(pos->second))));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDCLevels;}

	void setName(const std::string &name) { m_dcName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
	std::string getName() const { return m_dcName; }
	std::string getPatExecName() const { return m_patExecName; }
	bool addDCLevelsPerSignal(CSCCmdDCLevelsPerSignal *dcLevels);
	std::map<std::string, CSCCmdDCLevelsPerSignal *>  getDCLevelsMap() const {
	   return m_dcLevels;
	}
	bool isMatch(CSCCmdDCLevels *dcLevels);

	virtual std::string toSTILString()const;

        void setDelayExpr(const std::string &expr) { m_delayExpr = expr; } 
        void setDelay(double delay) { m_delay = delay; } 
        std::string getDelayExpr() const { return m_delayExpr; }
        double getDelay() { return m_delay; }
        void addStilMap(int stilOrder, CSCCmdDCLevelsPerSignal *dc) { m_stilMap[stilOrder] = dc; }
	std::map<int, CSCCmdDCLevelsPerSignal *> getStilMap() const { return m_stilMap; }

 private:
    void clear();
	std::string m_dcName;
	std::string m_patExecName;
	std::map<std::string, CSCCmdDCLevelsPerSignal *> m_dcLevels;
        std::string m_delayExpr;
        double m_delay;
	std::map<int, CSCCmdDCLevelsPerSignal *> m_stilMap;
      
};

extern std::ostream& operator<<(std::ostream& stream, const CSCCmdDCLevels&
  object);

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
