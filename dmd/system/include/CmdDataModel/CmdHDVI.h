#ifndef _CMDDATAMODEL_HDVI_H
#define _CMDDATAMODEL_HDVI_H

#include "CmdResult.h"
#include <string>
#include <vector>
#include "CscDmdApi.h"

#include "CmdHDVIPerSignalVal.h"
#include "CmdHDVIPerSignal.h"

class CSCCmdHDVI : public CSCCmdResult
{
  public:
	CSCCmdHDVI();


	CSCCmdHDVI(const CSCCmdHDVI& source)
	  : m_HDVIName(source.m_HDVIName),
		m_patExecName(source.m_patExecName) {
		for (std::map<std::string,CSCCmdHDVIPerSignal*>::const_iterator
		  pos = source.m_HDVI.begin(); pos != source.m_HDVI.end();
		  ++pos) {
			m_HDVI.insert(std::make_pair(pos->first,
			  new CSCCmdHDVIPerSignal(*(pos->second))));
		}

		for (std::map<std::string,CSCCmdHDVIPerSignalVal*>::const_iterator
		  ite = source.m_HDVIVal.begin(); ite != source.m_HDVIVal.end();
		  ++ite) {
			m_HDVIVal.insert(std::make_pair(ite->first,
			  new CSCCmdHDVIPerSignalVal(*(ite->second))));
		}
	}
	virtual ~CSCCmdHDVI();

	CSCCmdHDVI& operator=(const CSCCmdHDVI& source) {
		if (this != &source) {
	  		m_HDVIName = source.m_HDVIName;
			m_patExecName = source.m_patExecName;
		
			for (std::map<std::string,CSCCmdHDVIPerSignal*>::const_iterator
			  pos = source.m_HDVI.begin(); pos != source.m_HDVI.end();
			  ++pos) {
				m_HDVI.insert(std::make_pair(pos->first,
				  new CSCCmdHDVIPerSignal(*(pos->second))));
			}

			for (std::map<std::string,CSCCmdHDVIPerSignalVal*>::const_iterator
			  ite = source.m_HDVIVal.begin(); ite != source.m_HDVIVal.end();
			  ++ite) {
				m_HDVIVal.insert(std::make_pair(ite->first,
				  new CSCCmdHDVIPerSignalVal(*(ite->second))));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdHDVI;}

	virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

	void setName(const std::string &name) { m_HDVIName = name; }
	std::string getName() const { return m_HDVIName; }

	void setPatExecName(const std::string &name) { m_patExecName = name; }
	std::string getPatExecName() const { return m_patExecName; }

	void setType(CSC::DMD::CSCHDVIMode type) { m_type = type; }
	CSC::DMD::CSCHDVIMode getType() const { return m_type; }

	bool addHDVIPerSignal(CSCCmdHDVIPerSignal *HDVI);


	std::map<std::string, CSCCmdHDVIPerSignal *>  getHDVIMap() const {
		return m_HDVI;
	}


	bool isMatch(CSCCmdHDVI *HDVI);

	void addHDVIPerSignalVal(CSCCmdHDVIPerSignalVal *hdviPerSigVal);


	std::map<std::string, CSCCmdHDVIPerSignalVal *> getHDVIValMap() const {
	   return m_HDVIVal;
	}


	virtual std::string toSTILString()const;

    void setDelayExpr(const std::string &expr) { m_delayExpr = expr; }
    void setDelay(double delay) { m_delay = delay; }
    std::string getDelayExpr() { return m_delayExpr; }
    double getDelay() { return m_delay; }
    void addStilMap(int stilOrder, CSCCmdHDVIPerSignal *hdvi) { m_stilMap[stilOrder] = hdvi; }


	std::map<int, std::string>	getVisSignalNameMap() {return m_visSignalNameMap;}
	std::map<int, std::string>	getPasSignalNameMap() {return m_pasSignalNameMap;}
	
 private:
	std::string m_HDVIName;
	std::string m_patExecName;
	CSC::DMD::CSCHDVIMode m_type;

	// key - signal name, val - CSCCmdHDVIPerSignalVal object
	std::map<std::string, CSCCmdHDVIPerSignalVal *> m_HDVIVal;

	// key - signal name, val - CSCCmdHDVIPerSignal object
	std::map<std::string, CSCCmdHDVIPerSignal *> m_HDVI;

        std::string m_delayExpr;
        double m_delay;

	std::map<int, CSCCmdHDVIPerSignal *> m_stilMap;

	std::map<int,std::string>	m_visSignalNameMap;
	std::map<int,std::string>	m_pasSignalNameMap;
};

#endif // _CMDDATAMODEL_HDVI_H

