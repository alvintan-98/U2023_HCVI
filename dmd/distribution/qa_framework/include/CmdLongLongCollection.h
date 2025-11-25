#ifndef INCLUDE_EXEUTIL_CMDLONGLONGCOLLECTION_H_HEADER_INCLUDED_
#define INCLUDE_EXEUTIL_CMDLONGLONGCOLLECTION_H_HEADER_INCLUDED_
#include "CmdResult.h"
#include <vector>

class CSCCmdLongLongCollection : public CSCCmdResult
{
 public:
   
   void add(unsigned long long data);

   
   CSCCmdLongLongCollection();

   
   CSCCmdLongLongCollection(const std::string &command);

   
   virtual ~CSCCmdLongLongCollection();

    
   void marshal(DOMElement *parent);
    
   void unmarshal(DOMElement *parent);
    
   std::vector <unsigned long long > getResult() const ;
    
   cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdLongLongCollection;}

private:
    
    std::vector <unsigned long long> m_result;


};


#endif /* INCLUDE_EXEUTIL_CMDLONGLONGCOLLECTION_H_HEADER_INCLUDED_ */
