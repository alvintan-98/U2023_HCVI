#ifndef INCLUDE_EXEUTIL_CMDPinPMU_COLLECTION_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMDPinPMU_COLLECTION_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdPinPMU.h"
#include <map>

class CSCCmdPinPMUCollection : public CSCCmdResult
{
 public:
	CSCCmdPinPMUCollection();


	CSCCmdPinPMUCollection(const CSCCmdPinPMUCollection& source) {
		for (std::vector<CSCCmdPinPMU*>::const_iterator pos =
		  source.m_PinPMU.begin(); pos != source.m_PinPMU.end(); ++pos) {
			m_PinPMU.push_back(new CSCCmdPinPMU(*(*pos)));
		}
	}
	virtual ~CSCCmdPinPMUCollection();

	CSCCmdPinPMUCollection& operator=(const CSCCmdPinPMUCollection&
	  source) {
		if (this != &source) {
			for (std::vector<CSCCmdPinPMU*>::const_iterator pos =
			  source.m_PinPMU.begin(); pos != source.m_PinPMU.end();
			  ++pos) {
				m_PinPMU.push_back(new CSCCmdPinPMU(*(*pos)));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdPinPMUCollection;}
	std::vector <CSCCmdPinPMU *> getPinPMU() const { return m_PinPMU;}
	bool addPinPMU(CSCCmdPinPMU * ppmu, bool check=false);


   virtual std::string toSTILString()const;

 private:
	std::vector<CSCCmdPinPMU *> m_PinPMU;
};



#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
