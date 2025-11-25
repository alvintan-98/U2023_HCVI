#ifndef INCLUDE_EXEUTIL_CMDRESULTSTRINGS_H_HEADER_INCLUDED_C000B921
#define INCLUDE_EXEUTIL_CMDRESULTSTRINGS_H_HEADER_INCLUDED_C000B921
#include "CmdResult.h"
#include <vector>

//##ModelId=404932F400A6
class CSCCmdStringCollection : public CSCCmdResult
{
 public:
   //##ModelId=404932F503B4
   CSCCmdStringCollection(const std::string &command);

    //##ModelId=404932F503BE
   CSCCmdStringCollection() {}

   //##ModelId=404932F503BF
   virtual ~CSCCmdStringCollection();

   void addStrElement(std::string strElement);
   //##ModelId=404932F503C1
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
   void add(const std::string &item);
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
   //##ModelId=404932F503C9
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
   //##ModelId=404932F503D2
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
   //##ModelId=404932F503D4
    std::vector <std::string> getResult() const;
   // return the object type.
   //##ModelId=404932F503DC
    cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdStringCollection;}

    //##ModelId=404932F503DD
   std::string toString();

   void setStringVector(const std::vector <std::string>& stringVector) {
	   m_result.clear();
	   m_result = stringVector;
   }

   void removeString(const std::string& item);
   void addStringNoDuplicated(const std::string &item);

 private:
    //##ModelId=404932F503AB
   std::vector <std::string> m_result;

};



#endif /* INCLUDE_EXEUTIL_CMDRESULTSTRINGS_H_HEADER_INCLUDED_C000B921 */
