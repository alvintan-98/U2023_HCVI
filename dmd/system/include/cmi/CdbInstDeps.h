#ifndef INCLUDE_CDB_CSCInstDeps_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CDB_CSCInstDeps_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include <map>
#include <vector>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "CdbInstHwRev.h"

// This is base class for shmoo parameter data model. 
class CSCCdbInstDeps : public CSCCmdResult
{
 public:
   CSCCdbInstDeps() {}


   CSCCdbInstDeps & operator=(const CSCCdbInstDeps &inData);
   virtual ~CSCCdbInstDeps() {
       m_instDepsAttributes.clear();
       std::vector <CSCCdbInstHwRev *>::iterator itr;	
       for (itr = m_instrumentHwRev.begin(); itr != m_instrumentHwRev.end(); ++itr) {
           if (*itr) {
               delete *itr;
           }
       }
   }

   std::map<std::string, std::string> getAttributes() const
     { return m_instDepsAttributes; }

   std::string getAttribute (std::string name) 
   { 
       if (m_instDepsAttributes.find(name) != m_instDepsAttributes.end())
	 return m_instDepsAttributes.find(name)->second;
       else
	 return "";
   }

   void setAttribute (std::string name, std::string value) 
   {
     if (m_instDepsAttributes.find(name) == m_instDepsAttributes.end())
       m_instDepsAttributes[name] = value;
   }

   std::vector <CSCCdbInstHwRev *> getHwRevs() const { return m_instrumentHwRev; }
   void addHwRev(CSCCdbInstHwRev* hwRev) { m_instrumentHwRev.push_back(hwRev); }   

   // Convert the instrument data into DOM elements. 
   //            rootElement - the DOM root element to start wit.h
   virtual void marshal(DOMElement *elem);

   // Unmarshal the DOM doc, and fill in the data object. 
   //         rootElement - the element to be unpacked.
   virtual void unmarshal(DOMElement *elem);



   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbInstrumentDepends; }

 protected:

   virtual void copyData(const CSCCdbInstDeps &inData);

   cscCmdData::eXMLObjectType m_paramType;

   std::map <std::string, std::string> m_instDepsAttributes;	
   std::vector <CSCCdbInstHwRev *> m_instrumentHwRev;	
};

#endif /* INCLUDE_CDB_CSCCdbInstDeps_H_HEADER_INCLUDED_C0009D2C */
