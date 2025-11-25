#ifndef INCLUDE_EXEUTIL_CMDRESULTDOUBLES_H_HEADER_INCLUDED_C000CB80
#define INCLUDE_EXEUTIL_CMDRESULTDOUBLES_H_HEADER_INCLUDED_C000CB80
#include "CmdResult.h"
#include <vector>

//##ModelId=404932F30285
class CSCCmdDoubleCollection : public CSCCmdResult
{
 public:
   //##ModelId=404932F50025
   void add(double);

   //##ModelId=404932F50027
   CSCCmdDoubleCollection();
    //##ModelId=404932F5002F
   CSCCmdDoubleCollection(const std::string &command);

   //##ModelId=404932F50031
   virtual ~CSCCmdDoubleCollection();

   // convert the m_result to DOM elements.
   //##ModelId=404932F50039
    void marshal(DOMElement *parent);

   // unpack the DOM element to m_result.
   //##ModelId=404932F5003B
    void unmarshal(DOMElement *parent);
   // Description:
   // get the double data.
   // Return: 
   //     returned the vector of double result. 
   //##ModelId=404932F50044
    std::vector <double > getResult() const;
    //##ModelId=404932F50045
    cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDoubleCollection;}

private:
    //##ModelId=404932F5001C
    std::vector <double> m_result;


};



#endif /* INCLUDE_EXEUTIL_CmdDoubleCollection_H_HEADER_INCLUDED_C000CB80 */
