#ifndef INCLUDE_EXEUTIL_CMDTestHeadInfoCol_H_HEADER_INCLUDED_C000D30B
#define INCLUDE_EXEUTIL_CMDTestHeadInfoCol_H_HEADER_INCLUDED_C000D30B
#include "CmdResult.h"
#include <vector>
#include "CmdTestHeadInfo.h"
#include "CSCCmdDataDefs.h"

class CSCCmdTestHeadInfoCol : public CSCCmdResult
{
 public:


   CSCCmdTestHeadInfoCol();


   virtual ~CSCCmdTestHeadInfoCol();

   void marshal(DOMElement *parent);
   void unmarshal(DOMElement *parent);


   cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdTestHeadInfoCol;}

private:
    std::vector <CSCCmdTestHeadInfo *> m_result;


};


#endif /* INCLUDE_EXEUTIL_CMDTestHeadInfoCol_H_HEADER_INCLUDED_C000D30B */
