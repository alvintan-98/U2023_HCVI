#ifndef INCLUDE_SHMOOENGINE_CSCShmooTestMethodFunc_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooTestMethodFunc_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooTestMethodData.h"

// This is base class for shmoo parameter data model. 
//##ModelId=408FEF1A0330
class CSCShmooTestMethodFunc : public CSCShmooTestMethodData
{
 public:
    //##ModelId=408FEF2203DC
   CSCShmooTestMethodFunc() ;

    //##ModelId=408FEF2203DD
   CSCShmooTestMethodFunc(const CSCShmooTestMethodFunc &inData);

    //##ModelId=408FEF2203E5
   CSCShmooTestMethodFunc & operator=(const CSCShmooTestMethodFunc &inData);

    //##ModelId=408FEF2203E7
   virtual ~CSCShmooTestMethodFunc() {};

	virtual bool isMeasure() const { return false; }

    //##ModelId=408FEF230007
   virtual void marshal(DOMElement *elem) ;
    //##ModelId=408FEF23000A
   virtual void unmarshal(DOMElement *elem) ;
    //##ModelId=408FEF230013
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::FuncTest; }
 protected:
    //##ModelId=408FEF23001C
   virtual void copyData(const CSCShmooTestMethodFunc &inData);
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooTestMethodFunc_H_HEADER_INCLUDED_C0009D2C */
