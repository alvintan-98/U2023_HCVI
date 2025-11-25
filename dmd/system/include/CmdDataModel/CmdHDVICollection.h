#ifndef _CMDDATAMODEL_HDVI_COLLECTION_H
#define _CMDDATAMODEL_HDVI_COLLECTION_H

#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdHDVI.h"
#include <map>

class CSCCmdHDVICollection : public CSCCmdResult
{
 public:
	CSCCmdHDVICollection();


	CSCCmdHDVICollection(const CSCCmdHDVICollection& source) {
		for (std::vector<CSCCmdHDVI*>::const_iterator pos =
			source.m_HDVI.begin(); pos != source.m_HDVI.end(); ++pos) {
			m_HDVI.push_back(new CSCCmdHDVI(*(*pos)));
		}
	}
	virtual ~CSCCmdHDVICollection();

	CSCCmdHDVICollection& operator=(const CSCCmdHDVICollection&
		source) {
		if (this != &source) {
			for (std::vector<CSCCmdHDVI*>::const_iterator pos =
				source.m_HDVI.begin(); pos != source.m_HDVI.end();
				++pos) {
				m_HDVI.push_back(new CSCCmdHDVI(*(*pos)));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdHDVICollection;}
	
	virtual void serialize(std::iostream& stream, bool bSave, void* pParam);
	
	std::vector <CSCCmdHDVI *> getHDVI() const { return m_HDVI;}
	bool addHDVI(CSCCmdHDVI *hdvi, bool check=false);


	virtual std::string toSTILString()const;

 private:
	std::vector<CSCCmdHDVI *> m_HDVI;
};

#endif // _CMDDATAMODEL_HDVI_COLLECTION_H 

