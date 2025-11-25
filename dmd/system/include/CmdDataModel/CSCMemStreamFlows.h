#ifndef _CSC_MEM_STREAM_FLOWS_H_

#include <vector>
#include "CSCMemStream.h"
#include "CSCMemStreamFlow.h"

class CSCMemStreamFlows : public CSCMemStream
{
public:
	CSCMemStreamFlows() {}
	CSCMemStreamFlows(const CSCMemStreamFlows& source)
	  : m_userMainFlow(source.m_userMainFlow),
		m_deletedFlows(source.m_deletedFlows) {
		for (std::vector<CSCMemStreamFlow*>::const_iterator pos =
		  source.m_flows.begin(); pos != source.m_flows.end(); ++pos) {
			m_flows.push_back(new CSCMemStreamFlow(*(*pos)));
		}
	}
	~CSCMemStreamFlows() {
		for (std::vector<CSCMemStreamFlow*>::iterator pos = m_flows.begin();
		  pos != m_flows.end(); ++pos) {
			delete *pos;
		}
	}
	CSCMemStreamFlows& operator=(const CSCMemStreamFlows& source) {
		if (this != &source) {
			for (std::vector<CSCMemStreamFlow*>::const_iterator pos =
			  source.m_flows.begin(); pos != source.m_flows.end(); ++pos) {
				m_flows.push_back(new CSCMemStreamFlow(*(*pos)));
			}
			m_userMainFlow = source.m_userMainFlow;
			m_deletedFlows = source.m_deletedFlows;
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamFlows;
	}

	void addFlow(CSCMemStreamFlow *flow) {
		m_flows.push_back(flow);
	}
	const std::vector<CSCMemStreamFlow*>& getFlows() const {
		return m_flows;
	}

	void setUserMainFlow(const std::string& name) { m_userMainFlow = name; }
	const std::string& getUserMainFlow() const { return m_userMainFlow; }

	void setDeletedFlows(const std::set<std::string>& names) {
		m_deletedFlows = names;
	}
	void addDeletedFlow(const std::string& name) {
		m_deletedFlows.insert(name);
	}
	const std::set<std::string>&getDeletedFlows() const {
		return m_deletedFlows;
	}

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	std::vector<CSCMemStreamFlow*>m_flows;
	std::string m_userMainFlow;
	std::set<std::string>m_deletedFlows;
};

#define  _CSC_MEM_STREAM_FLOWS_H_
#endif //_CSC_MEM_STREAM_FLOWS_H_
