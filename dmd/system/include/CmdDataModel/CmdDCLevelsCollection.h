#ifndef INCLUDE_EXEUTIL_CMDDCLEVEL_COLLECTION_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMDDCLEVEL_COLLECTION_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdDCLevels.h"
#include <map>

class CSCCmdDCLevelsCollection : public CSCCmdResult
{
 public:
	CSCCmdDCLevelsCollection();


	CSCCmdDCLevelsCollection(const CSCCmdDCLevelsCollection& source) {
		for (std::vector<CSCCmdDCLevels*>::const_iterator pos =
		  source.m_dcLevels.begin(); pos != source.m_dcLevels.end(); ++pos) {
			m_dcLevels.push_back(new CSCCmdDCLevels(*(*pos)));
		}
	}
	virtual ~CSCCmdDCLevelsCollection();

	CSCCmdDCLevelsCollection& operator=(const CSCCmdDCLevelsCollection&
	  source) {
		if (this != &source) {
			for (std::vector<CSCCmdDCLevels*>::const_iterator pos =
			  source.m_dcLevels.begin(); pos != source.m_dcLevels.end();
			  ++pos) {
				m_dcLevels.push_back(new CSCCmdDCLevels(*(*pos)));
			}
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDCLevelsCollection;}
	std::vector <CSCCmdDCLevels *> getDCLevels() const { return m_dcLevels;}
	bool addDCLevels(CSCCmdDCLevels * dcLevel, bool check=false);


	// remove all dc levels from vector
   void removeAllDCLevels();

   virtual std::string toSTILString()const;

 private:
    void clear();
	std::vector<CSCCmdDCLevels *> m_dcLevels;
};



#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
