#ifndef INCLUDE_CDB_CSCInstFwRev_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCInstFwRev_H_HEADER_INCLUDED
#include <string>
#include <vector>
#include <map>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "CdbInstFwInstall.h"

/**********************************************************************
 * This class covers the following CMI Configuration Database entry
 *                <CdbInstrumentHwRev [attributes]/>
 * Where attributes are:
 * SWREV = n.n.n - Note: "v1.4.1" is NOT supported. Should be "1.4.1"
 * TYPE = "current" or "mininumum" for Software Release Configuration
 * Various Firmware: BI, IC, MC, LS, BPM etc. 
 **********************************************************************/
class CSCCdbInstFwRev : public CSCCmdResult
{
 public:
  virtual std::string toString();

   CSCCdbInstFwRev() {}


   CSCCdbInstFwRev & operator=(const CSCCdbInstFwRev &inData);
   virtual ~CSCCdbInstFwRev();

   const std::map <std::string, std::string> getAttributes() const
     { return m_instFwAttributes; }

   const std::string getAttribute (std::string name) 
   { 
       if (m_instFwAttributes.find(name) != m_instFwAttributes.end())
	 return m_instFwAttributes.find(name)->second;
       else
	 return "";
   }
   void setAttribute (std::string name, std::string value) 
   {
     if (m_instFwAttributes.find(name) == m_instFwAttributes.end())
       m_instFwAttributes[name] = value;
   }

   void addFwInstallInfo(CSCCdbInstFwInstall* fwInstall) { m_instFwInstallInfo.push_back(fwInstall); }   
   std::vector <CSCCdbInstFwInstall *> getFwInstallInfo() const { return m_instFwInstallInfo; }


   virtual void marshal(DOMElement *elem) ;
   virtual void unmarshal(DOMElement *elem) ;


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbInstrumentFwRev; }

 protected:
   virtual void copyData(const CSCCdbInstFwRev &inData);

 private:


   std::map <std::string, std::string> m_instFwAttributes;	

   std::vector <CSCCdbInstFwInstall *> m_instFwInstallInfo;
};

#endif /* INCLUDE_CDB_CSCInstFwRev_H_HEADER_INCLUDED */
