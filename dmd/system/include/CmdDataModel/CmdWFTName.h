#ifndef INCLUDE_CSC_DATA_WFT_NAME_
#define INCLUDE_CSC_DATA_WFT_NAME_
#include "CmdResult.h"
#include <string>
#include <vector>
#include <map>
#include "CscDmdApi.h"

class CSCCmdWFTName : public CSCCmdResult
{
 public:

   virtual ~CSCCmdWFTName();

   CSCCmdWFTName();


   CSCCmdWFTName &operator=(const CSCCmdWFTName &inData);

   void marshal(DOMElement *root);

   void unmarshal(DOMElement *root);

   cscCmdData::eXMLObjectType getObjType() const  {return cscCmdData::CmdWFTName; }

   void setTimeName(std::string &inTime ) { m_strTimeName = inTime; }
   void setWftName( std::string &inWft ) { m_strWftName = inWft; }

   std::string getTimeName() { return m_strTimeName; }
   std::string getWftName() { return m_strWftName; }
 
    
 private:
   void copyData(const CSCCmdWFTName &inData);
   std::string m_strTimeName;
   std::string m_strWftName;
  
};

#endif /* INCLUDE_CSC_DATA_WFT_NAME_ */
