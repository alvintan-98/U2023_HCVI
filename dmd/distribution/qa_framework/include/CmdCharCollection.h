#ifndef INCLUDE_EXEUTIL_CMDRESULTCHAR_H_HEADER_INCLUDED_C000
#define INCLUDE_EXEUTIL_CMDRESULTCHAR_H_HEADER_INCLUDED_C000
#include "CmdResult.h"
#include <vector>


class CSCCmdCharCollection : public CSCCmdResult
{
 public:
   
   CSCCmdCharCollection(const std::string &command);

  
   CSCCmdCharCollection() {}

  
   virtual ~CSCCmdCharCollection();


   // Name 
   //    add
   // Synopsis
   //    void add(std::string &item)
   // Parameters:
   //    std::string - one data need to add in.
   // Return
   //    None.
   // Description
   //   To add a element in result buffer.
   void add(const char &item);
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

   // Name
   //    getResult 
   // Synopsis
   //     void getResult(vector<string> &result)
   // Parameters:
   //  OUT:
   //   vector <string> &result - the result to be returned.
   // Return
   //   None
   // Description
   //   To get the result and return.
    std::vector <char> getResult() const;
   // return the object type.
    cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdCharCollection;}

   std::string toString();
 private:
    
   std::vector <char> m_result;

};



#endif /* INCLUDE_EXEUTIL_CMDRESULTCHAR_H_HEADER_INCLUDED_C000B921 */

