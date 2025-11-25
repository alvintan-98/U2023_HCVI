#ifndef INCLUDE_EXEUTIL_CMDDPS_COLLECTION_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMDDPS_COLLECTION_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdDPS.h"
#include <map>

class CSCCmdDPSCollection : public CSCCmdResult
{
 public:
	CSCCmdDPSCollection();


	CSCCmdDPSCollection(const CSCCmdDPSCollection& source) {
		for (std::vector<CSCCmdDPS*>::const_iterator pos =
		  source.m_DPS.begin(); pos != source.m_DPS.end(); ++pos) {
			m_DPS.push_back(new CSCCmdDPS(*(*pos)));
		}
	}
	virtual ~CSCCmdDPSCollection();

	CSCCmdDPSCollection& operator=(const CSCCmdDPSCollection&
	  source) {
		if (this != &source) {
			for (std::vector<CSCCmdDPS*>::const_iterator pos =
			  source.m_DPS.begin(); pos != source.m_DPS.end();
			  ++pos) {
				m_DPS.push_back(new CSCCmdDPS(*(*pos)));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDPSCollection;}
	std::vector <CSCCmdDPS *> getDPS() const { return m_DPS;}
	bool addDPS(CSCCmdDPS * dps, bool check=false);


   virtual std::string toSTILString()const;

 private:
	std::vector<CSCCmdDPS *> m_DPS;
};



#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
