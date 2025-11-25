#ifndef INCLUDE_EXEUTIL_CMDGATETIMERCOLLECTION_H_HEADER_INCLUDED_C000D30B
#define INCLUDE_EXEUTIL_CMDGATETIMERCOLLECTION_H_HEADER_INCLUDED_C000D30B
#include "CmdResult.h"
#include <vector>
#include "CmdGateTimer.h"
#include "CSCCmdDataDefs.h"

class CSCCmdGateTimerCollection : public CSCCmdResult
{
 public:


   CSCCmdGateTimerCollection();


   virtual ~CSCCmdGateTimerCollection();

   void marshal(DOMElement *parent);
   void unmarshal(DOMElement *parent);


   cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdGateTimerCollection;}

private:
    std::vector <CSCCmdGateTimer *> m_result;


};


#endif /* INCLUDE_EXEUTIL_CMDGATETIMERCOLLECTION_H_HEADER_INCLUDED_C000D30B */
