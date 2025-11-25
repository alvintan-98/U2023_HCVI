#ifndef _JOB_OPTIONS_H_

#include "CmdResult.h"
#include "PatToolOptions.h"
#include "IteToolOptions.h"
#include "VisualizeToolOptions.h"
#include "StilToolOptions.h"
#include "SaveStilJobOptions.h"

class CSCJobOptions : public CSCCmdResult
{
 public:
	CSCJobOptions(){}
	~CSCJobOptions(){}
	CSCJobOptions(const CSCJobOptions& source) {
		copyData(source);
	}
	CSCJobOptions& operator=(const CSCJobOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::JobOptions;
	}

	CSCPatToolJobOptions& getPatToolJobOptions() { return m_patToolOptions; }
	void setPatToolJobOptions(const CSCPatToolJobOptions& options) {
		m_patToolOptions = options;
	}

	CSCIteJobOptions& getIteJobOptions() { return m_iteToolOptions; }
	void setIteJobOptions(const CSCIteJobOptions& options) {
		m_iteToolOptions = options;
	}

	CSCVisualizeJobOptions& getVisualizeJobOptions() { return m_visualizeToolOptions; }
	void setVisualizeJobOptions(const CSCVisualizeJobOptions& options) {
		m_visualizeToolOptions = options;
	}

	CSCStilToolJobOptions& getStilToolJobOptions() { return m_stilToolOptions; }
	void setStilToolJobOptions(const CSCStilToolJobOptions& options) {
		m_stilToolOptions = options;
	}

	CSCSaveStilJobOptions& getSaveStilJobOptions() { return m_saveStilOptions; }
	void setSaveStilJobOptions(const CSCSaveStilJobOptions& options) {
		m_saveStilOptions = options;
	}

private:
	void copyData(const CSCJobOptions& source) {
		m_patToolOptions = source.m_patToolOptions;
		m_iteToolOptions = source.m_iteToolOptions;
		m_visualizeToolOptions = source.m_visualizeToolOptions;
		m_stilToolOptions = source.m_stilToolOptions;
		m_saveStilOptions = source.m_saveStilOptions;
	}

	CSCPatToolJobOptions m_patToolOptions;
	CSCIteJobOptions m_iteToolOptions;
	CSCVisualizeJobOptions m_visualizeToolOptions;
	CSCStilToolJobOptions m_stilToolOptions;
	CSCSaveStilJobOptions	m_saveStilOptions;
};

#define  _JOB_OPTIONS_H_
#endif //_JOB_OPTIONS_H_
