#ifndef INCLUDE_CDB_CSCSoftwareDepends_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCSoftwareDepends_H_HEADER_INCLUDED
#include <string>
#include <vector>
#include <map>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"

/**********************************************************************
 * This class covers the following CMI Configuration Database entry
 *                <CdbSoftwareDepends [attributes]/>
 * Where attributes are:
 * Version - SW Release
 * CURI - curi build
 * PCI_DRIVER - jungo or pci_access or ????
 * ???
 **********************************************************************/
class CSCCdbSoftwareDepends : public CSCCmdResult
{
 public:
   virtual std::string toString();

   CSCCdbSoftwareDepends() {}

   CSCCdbSoftwareDepends & operator=(const CSCCdbSoftwareDepends &inData);
   virtual ~CSCCdbSoftwareDepends() { m_softwareAttributes.clear(); }

   const std::map <std::string, std::string> getAttributes() const
     { return m_softwareAttributes; }

   const std::string getAttribute (std::string name) 
   { 
       if (m_softwareAttributes.find(name) != m_softwareAttributes.end())
	 return m_softwareAttributes.find(name)->second;
       else
	 return "";
   }
   void setAttribute (std::string name, std::string value) 
   {
     if (m_softwareAttributes.find(name) == m_softwareAttributes.end())
       m_softwareAttributes[name] = value;
   }


   virtual void marshal(DOMElement *elem) ;
   virtual void unmarshal(DOMElement *elem) ;


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbSoftwareDepends; }

 protected:
   virtual void copyData(const CSCCdbSoftwareDepends &inData);

 private:

   std::map<std::string, std::string> m_softwareAttributes;

};

#endif /* INCLUDE_CDB_CSCSoftwareDepends_H_HEADER_INCLUDED */
