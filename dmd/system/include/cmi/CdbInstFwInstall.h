#ifndef INCLUDE_CDB_CSCInstFwInstall_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCInstFwInstall_H_HEADER_INCLUDED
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
 *                <CdbInstrumentFwInstall [attributes]/>
 * Where attributes are:
 * LOAD_MSG = "A message telling the user how to install firmware"
 * LOAD_CMD = "A command to automatically load firmware"
 **********************************************************************/
class CSCCdbInstFwInstall : public CSCCmdResult
{
 public:
  virtual std::string toString();

   CSCCdbInstFwInstall() {}


   CSCCdbInstFwInstall & operator=(const CSCCdbInstFwInstall &inData);
   virtual ~CSCCdbInstFwInstall();

   virtual void marshal(DOMElement *elem) ;
   virtual void unmarshal(DOMElement *elem) ;

   void setLoadCmd(std::string command) { m_instFwLoadCmd = command; }
   void setLoadMsg(std::string message) { m_instFwLoadMsg = message; }
   std::string getLoadCmd() { return m_instFwLoadCmd; }
   std::string getLoadMsg() { return m_instFwLoadMsg; }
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


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbInstrumentFwInstall; }

 protected:
   virtual void copyData(const CSCCdbInstFwInstall &inData);

 private:

   std::string m_instFwLoadMsg;
   std::string m_instFwLoadCmd;
   std::map <std::string, std::string> m_instFwAttributes;

};

#endif /* INCLUDE_CDB_CSCInstFwInstall_H_HEADER_INCLUDED */
