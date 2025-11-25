#ifndef _CSC_MEM_STREAM_TMDS_H_

#include <vector>
#include "CSCMemStream.h"
#include "CSCMemStreamTMD.h"

class CSCMemStreamTMDs : public CSCMemStream
{
public:
	CSCMemStreamTMDs() {}
	CSCMemStreamTMDs(const CSCMemStreamTMDs& source) {
		for (std::vector<CSCMemStreamTMD*>::const_iterator pos =
		  source.m_tmds.begin(); pos != source.m_tmds.end(); ++pos) {
			m_tmds.push_back(new CSCMemStreamTMD(*(*pos)));
		}
	}
	~CSCMemStreamTMDs() {
		for (std::vector<CSCMemStreamTMD*>::iterator pos = m_tmds.begin();
		  pos != m_tmds.end(); ++pos) {
			delete *pos;
		}
	}
	CSCMemStreamTMDs& operator=(const CSCMemStreamTMDs& source) {
		if (this != &source) {
			for (std::vector<CSCMemStreamTMD*>::const_iterator pos =
			  source.m_tmds.begin(); pos != source.m_tmds.end(); ++pos) {
				m_tmds.push_back(new CSCMemStreamTMD(*(*pos)));
			}
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamTMDs;
	}

	void addTMD(CSCMemStreamTMD *tmd) {
		m_tmds.push_back(tmd);
	}
	const std::vector<CSCMemStreamTMD*>& getTMDs() const {
		return m_tmds;
	}

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	std::vector<CSCMemStreamTMD*>m_tmds;
};

#define  _CSC_MEM_STREAM_TMDS_H_
#endif //_CSC_MEM_STREAM_TMDS_H_
