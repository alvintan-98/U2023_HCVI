#ifndef INCLUDE_EXEUTIL_CMDRESULTCHAR_H_HEADER_INCLUDED_C000
#define INCLUDE_EXEUTIL_CMDRESULTCHAR_H_HEADER_INCLUDED_C000
#include "CmdResult.h"
#include <vector>


class CSCCmdCharCollection : public CSCCmdResult
{
 public:
  

  
   CSCCmdCharCollection() {}

  
   virtual ~CSCCmdCharCollection();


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
    cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdCharCollection;}

   std::string toString();
 private:
    
   std::vector <char> m_result;

};



#endif /* INCLUDE_EXEUTIL_CMDRESULTCHAR_H_HEADER_INCLUDED_C000B921 */

