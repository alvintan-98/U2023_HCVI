#ifndef _CSC_MEM_STREAM_TODS_H_

#include <vector>
#include "CSCMemStream.h"
#include "CSCMemStreamTOD.h"

class CSCMemStreamTODs : public CSCMemStream
{
public:
	CSCMemStreamTODs() {}
	CSCMemStreamTODs(const CSCMemStreamTODs& source) {
		for (std::vector<CSCMemStreamTOD*>::const_iterator pos =
		  source.m_tods.begin(); pos != source.m_tods.end(); ++pos) {
			m_tods.push_back(new CSCMemStreamTOD(*(*pos)));
		}
	}
	~CSCMemStreamTODs() {
		for (std::vector<CSCMemStreamTOD*>::iterator pos = m_tods.begin();
		  pos != m_tods.end(); ++pos) {
			delete *pos;
		}
	}
	CSCMemStreamTODs& operator=(const CSCMemStreamTODs& source) {
		if (this != &source) {
			for (std::vector<CSCMemStreamTOD*>::const_iterator pos =
			  source.m_tods.begin(); pos != source.m_tods.end(); ++pos) {
				m_tods.push_back(new CSCMemStreamTOD(*(*pos)));
			}
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamTODs;
	}

	void addTOD(CSCMemStreamTOD *tod) {
		m_tods.push_back(tod);
	}
	const std::vector<CSCMemStreamTOD*>& getTODs() const {
		return m_tods;
	}

	void setDeletedTODs(const std::set<std::string>& names) {
		m_deletedTODs = names;
	}
	void addDeletedTOD(const std::string& name) {
		m_deletedTODs.insert(name);
	}
	const std::set<std::string>&getDeletedTODs() const {
		return m_deletedTODs;
	}

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	std::vector<CSCMemStreamTOD*>m_tods;
	std::set<std::string>m_deletedTODs;
};

#define  _CSC_MEM_STREAM_TODS_H_
#endif //_CSC_MEM_STREAM_TODS_H_
