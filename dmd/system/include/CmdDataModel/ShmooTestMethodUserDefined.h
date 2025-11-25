#ifndef INCLUDE_CSCShmooTestMethodUserDefined_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CSCShmooTestMethodUserDefined_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooTestMethodData.h"

//##ModelId=40BE7AC100E9
class CSCShmooTestMethodUserDefined: public CSCShmooTestMethodData
{
 public:

    //##ModelId=40BE7AC301AA
   CSCShmooTestMethodUserDefined(); 

    //##ModelId=40BE7AC301AB
   CSCShmooTestMethodUserDefined(const CSCShmooTestMethodUserDefined &inData);

    //##ModelId=40BE7AC301AD
   CSCShmooTestMethodUserDefined &operator=(const CSCShmooTestMethodUserDefined &inData);
    //##ModelId=40BE7AC301B5
   virtual ~CSCShmooTestMethodUserDefined() {};

	virtual bool isMeasure() const {
		return m_testMethodType == CSC::DMD::USER_MEAS ? true : false;
	}

   // pack the data to DpsVForce node in XML doc.
   //##ModelId=40BE7AC301BE
    virtual void  marshal(DOMElement *parent);
   // unpack the data from XML DpsVForce node.
   //##ModelId=40BE7AC301C1
    virtual void  unmarshal(DOMElement *parent);
    //##ModelId=40BE7AC301CA
   virtual cscCmdData::eXMLObjectType getObjType() const { 
		   return (getTestMethodType() == CSC::DMD::USER_TEST? cscCmdData::UserTest : cscCmdData::UserMeas);
   } 
 private:
    //##ModelId=40BE7AC301D3
   void copyData(const CSCShmooTestMethodUserDefined &inData);
  };

#endif /* INCLUDE_SHMOOENGINE_CSCShmooTestMethodUserDefined_H_HEADER_INCLUDED_C0009D2C */
