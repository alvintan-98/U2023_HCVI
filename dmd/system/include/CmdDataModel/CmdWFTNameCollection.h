#ifndef INCLUDE_EXEUTIL_CMDRESULT_WFTNAME_COLLECTION_H_HEADER_INCLUDED
#define INCLUDE_EXEUTIL_CMDRESULT_WFTNAME_COLLECTION_H_HEADER_INCLUDED

#include "CmdResult.h"
#include "CmdWFTName.h"
#include <vector>


class CSCCmdWFTNameCollection : public CSCCmdResult
{
 public:
  
  
   CSCCmdWFTNameCollection() {}

  
   virtual ~CSCCmdWFTNameCollection();


   // Name
   //     marshal
   // Synopsis
   //     void marshal(DOMNode *parent)
   // Parameters:
   //   DOMNode *parent - the element to append from. 
   // Return
   //   None
   // Description
   //   To write the string results to XML doc.
    void marshal(DOMElement *parent);
   
   // Name
   //     unmarshal
   // Synopsis
   //     void unmarshal(DOMNode *parent)
   // Parameters:
   //   DOMNode *parent - the element to be interprated.
   // Return
   //   None
   // Description
   //   To read the XML doc and create the vector <string> of results.
    void unmarshal(DOMElement *parent);


   // return the object type.
    cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdWFTNameCollection;}
 
private:
    
     std::vector <CSCCmdWFTName *> m_result;   

};



#endif /* INCLUDE_EXEUTIL_CMDRESULTEDAFEEDBACK_H_HEADER_INCLUDED_C000B921 */


