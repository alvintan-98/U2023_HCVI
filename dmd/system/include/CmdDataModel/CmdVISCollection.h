#ifndef INCLUDE_EXEUTIL_CMDVIS_COLLECTION_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMDVIS_COLLECTION_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdVIS.h"
#include <map>

class CSCCmdVISCollection : public CSCCmdResult
{
 public:
	CSCCmdVISCollection();


	CSCCmdVISCollection(const CSCCmdVISCollection& source) {
		for (std::vector<CSCCmdVIS*>::const_iterator pos =
		  source.m_VIS.begin(); pos != source.m_VIS.end(); ++pos) {
			m_VIS.push_back(new CSCCmdVIS(*(*pos)));
		}
	}
	virtual ~CSCCmdVISCollection();

	CSCCmdVISCollection& operator=(const CSCCmdVISCollection&
	  source) {
		if (this != &source) {
			for (std::vector<CSCCmdVIS*>::const_iterator pos =
			  source.m_VIS.begin(); pos != source.m_VIS.end();
			  ++pos) {
				m_VIS.push_back(new CSCCmdVIS(*(*pos)));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdVISCollection;}
	std::vector <CSCCmdVIS *> getVIS() const { return m_VIS;}
	bool addVIS(CSCCmdVIS * vis, bool check=false);


   virtual std::string toSTILString()const;

 private:
	std::vector<CSCCmdVIS *> m_VIS;
};



#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
