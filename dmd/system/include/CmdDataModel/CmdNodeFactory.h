#ifndef INCLUDE_EXEUTIL_CMD_NODE_FACTORY_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_EXEUTIL_CMD_NODE_FACTORY_H_HEADER_INCLUDED_C0009D2C
#include "CmdResult.h"
#include <string>
#include <map>
#include "ShmooParamData.h"
#include "CscDmdApi.h"

//##ModelId=404932F302FD
class CSCCmdNodeFactory
{
 public:
   // this is used in unmarshal to get a object.
   //##ModelId=404932F500B1
    CSCCmdResult* getObject(const std::string &name) ;
   // this is used in marshal to return a object name 
   // which is set as the XML child node name.
   //##ModelId=404932F500BC
    std::string  getObjName(cscCmdData::eXMLObjectType objType) const  ;

	CSC::DMD::CSCShmooTestMethods getTestMethodType(cscCmdData::eXMLObjectType objType) const  ;

    //##ModelId=407CA1A100EE
    cscCmdData::eXMLObjectType getObjTypeByName(const std::string &name) ;
    //##ModelId=404932F500CF
   static CSCCmdNodeFactory *getInstance();
   static void unload() { delete m_instance; }
    //##ModelId=404932F500D1
   virtual ~CSCCmdNodeFactory();
 private:
    //##ModelId=404932F500D9
   CSCCmdNodeFactory() ;
    //##ModelId=404932F50093
   std::map <std::string, cscCmdData::eXMLObjectType> m_cmdResultObjs;
    //##ModelId=406207E202AE
   static CSCCmdNodeFactory *m_instance;
};



#endif /* INCLUDE_EXEUTIL_CMD_NODE_FACTORY_H_HEADER_INCLUDED_C0009D2C */
