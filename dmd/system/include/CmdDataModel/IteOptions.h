#ifndef _ITE_OPTIONS_H_

#include "CmdResult.h"
#include "PatToolOptions.h"
#include "IteToolOptions.h"
#include "VisualizeToolOptions.h"
#include "StilToolOptions.h"

class CSCIteOptions : public CSCCmdResult
{
 public:
	CSCIteOptions(){}
	~CSCIteOptions(){}
	CSCIteOptions(const CSCIteOptions& source) {
		copyData(source);
	}
	CSCIteOptions& operator=(const CSCIteOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::IteOptions;
	}

	CSCPatToolOptions& getPatToolOptions() { return m_patToolOptions; }
	void setPatToolOptions(const CSCPatToolOptions& options) {
		m_patToolOptions = options;
	}

	CSCIteToolOptions& getIteToolOptions() { return m_iteToolOptions; }
	void setIteToolOptions(const CSCIteToolOptions& options) {
		m_iteToolOptions = options;
	}

	CSCVisualizeToolOptions& getVisualizeToolOptions() { return m_visualizeToolOptions; }
	void setVisualizeToolOptions(const CSCVisualizeToolOptions& options) {
		m_visualizeToolOptions = options;
	}

	CSCStilToolOptions& getStilToolOptions() { return m_stilToolOptions; }
	void setStilToolOptions(const CSCStilToolOptions& options) {
		m_stilToolOptions = options;
	}

private:
	void copyData(const CSCIteOptions& source) {
		m_patToolOptions = source.m_patToolOptions;
		m_iteToolOptions = source.m_iteToolOptions;
		m_visualizeToolOptions = source.m_visualizeToolOptions;
		m_stilToolOptions = source.m_stilToolOptions;
	}

	CSCPatToolOptions m_patToolOptions;
	CSCIteToolOptions m_iteToolOptions;
	CSCVisualizeToolOptions m_visualizeToolOptions;
	CSCStilToolOptions m_stilToolOptions;
};

#define  _ITE_OPTIONS_H_
#endif //_ITE_OPTIONS_H_
