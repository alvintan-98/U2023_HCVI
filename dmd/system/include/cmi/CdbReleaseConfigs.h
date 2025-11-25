#ifndef INCLUDE_CDB_CSCReleaseConfigs_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CDB_CSCReleaseConfigs_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include <map>
#include <vector>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "CdbInstDeps.h"
#include "CdbSoftwareDepends.h"

// This is base class for shmoo parameter data model. 
class CSCCdbReleaseConfigs : public CSCCmdResult
{
 public:
   CSCCdbReleaseConfigs() { m_softwareDeps = 0; }


   CSCCdbReleaseConfigs & operator=(const CSCCdbReleaseConfigs &inData);
   virtual ~CSCCdbReleaseConfigs();

   // Convert the instrument data into DOM elements. 
   //            rootElement - the DOM root element to start wit.h
   virtual void marshal(DOMElement *elem);

   // Unmarshal the DOM doc, and fill in the data object. 
   //         rootElement - the element to be unpacked.
   virtual void unmarshal(DOMElement *elem);

   std::string getVersion() const { return m_version; }

   std::vector <CSCCdbInstDeps *> getInstDeps() const { return m_instrumentDeps; }


   void addInstDeps(CSCCdbInstDeps* instDeps) { m_instrumentDeps.push_back(instDeps); }   
   CSCCdbSoftwareDepends* getSoftwareDeps() const { return m_softwareDeps; }

   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbReleaseConfigs; }

 protected:

   virtual void copyData(const CSCCdbReleaseConfigs &inData);

   cscCmdData::eXMLObjectType m_paramType;

   std::string m_version;
   std::vector <CSCCdbInstDeps *> m_instrumentDeps;	
   CSCCdbSoftwareDepends *m_softwareDeps;
};

#endif /* INCLUDE_CDB_CSCCdbReleaseConfigs_H_HEADER_INCLUDED_C0009D2C */
