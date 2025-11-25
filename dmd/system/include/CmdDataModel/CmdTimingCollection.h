#ifndef _CSC_CMD_TIMING_COLLECTION_H_
#define _CSC_CMD_TIMING_COLLECTION_H_

#include <map>
#include <vector>
#include "CmdResult.h"
#include "CmdTiming.h"

class CSCCmdTimingCollection : public CSCCmdResult
{
 public:
	CSCCmdTimingCollection() {};
	~CSCCmdTimingCollection() {
		for (std::vector<CSCCmdTiming*>::iterator pos = m_timing.begin();
		  pos != m_timing.end(); ++pos) {
			delete *pos;
		}
		m_timing.clear();
		m_mappedTiming.clear();
	}
	CSCCmdTimingCollection(const CSCCmdTimingCollection& source) {
		copyData(source);
	}
	CSCCmdTimingCollection& operator=(const CSCCmdTimingCollection& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdTimingCollection;
	}

	void add(CSCCmdTiming *timing) {
		m_timing.push_back(timing);
		m_mappedTiming[timing->getName()] = timing;
	}
	void reset() {
		m_timing.clear();
		m_mappedTiming.clear();
	}
	size_t getNumTiming() const { return m_timing.size(); }
	std::vector<CSCCmdTiming*>getTiming() const { return m_timing; }
	CSCCmdTiming *findByName(const std::string name) const {
		CSCCmdTiming *timing = 0;
		std::map<std::string,CSCCmdTiming*>::const_iterator pos;
		if ((pos = m_mappedTiming.find(name)) != m_mappedTiming.end()) {
			timing = pos->second;
		}
		return timing;
	}


	virtual std::string toSTILString()const;

private:
	void copyData(const CSCCmdTimingCollection& source) {
		for (std::vector<CSCCmdTiming*>::const_iterator pos =
		  source.m_timing.begin(); pos != source.m_timing.end(); ++pos) {
			add(new CSCCmdTiming(*(*pos)));
		}
	}

	std::vector<CSCCmdTiming*>m_timing;
	std::map<std::string,CSCCmdTiming*>m_mappedTiming;
};


#endif //_CSC_CMD_TIMING_COLLECTION_H_
