#ifndef _CSC_CMD_TIMING_H_
#define _CSC_CMD_TIMING_H_

#include <vector>
#include "CmdResult.h"
#include "CmdWaveformTable.h"

class CSCCmdTiming : public CSCCmdResult
{
 public:
	CSCCmdTiming() {};
	~CSCCmdTiming() {
		for (std::vector<CSCCmdWaveformTable*>::iterator pos =
		  m_waveformTables.begin(); pos != m_waveformTables.end(); ++pos) {
			delete *pos;
		}
		m_waveformTables.clear();
	}
	CSCCmdTiming(const CSCCmdTiming& source) {
		copyData(source);
	}
	CSCCmdTiming& operator=(const CSCCmdTiming& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::CmdTiming;
	}

	void setName(const std::string& name) { m_name = name; }
	std::string getName() const { return m_name; }

	void addWaveformTable(CSCCmdWaveformTable *table) {
		m_waveformTables.push_back(table);
	}
	size_t getNumWaveformTables() const { return m_waveformTables.size(); }
	std::vector<CSCCmdWaveformTable*>getWaveformTables() const {
		return m_waveformTables;
	}

	// get waveformtable by name
	CSCCmdWaveformTable *findByName(const std::string name) const {
		std::vector<CSCCmdWaveformTable*>::const_iterator pos;
		for (pos = m_waveformTables.begin(); pos != m_waveformTables.end(); ++pos) {
			CSCCmdWaveformTable *wfTable = (*pos);
			if((wfTable->getName()) == name) {
				return wfTable;
			}
		}		
		return 0;
   }


	virtual std::string toSTILString()const;

private:
	void copyData(const CSCCmdTiming& source) {
		m_name = source.m_name;
		for (std::vector<CSCCmdWaveformTable*>::const_iterator pos =
		  source.m_waveformTables.begin(); pos != source.m_waveformTables.end();
		  ++pos) {
			addWaveformTable(new CSCCmdWaveformTable(*(*pos)));
		}
	}

	std::string m_name;
	std::vector<CSCCmdWaveformTable*>m_waveformTables;

	
};


#endif //_CSC_CMD_TIMING_H_
