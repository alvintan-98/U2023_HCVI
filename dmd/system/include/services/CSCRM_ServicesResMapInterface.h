#ifndef CSCRM_SERVICESRESMAPINTERFACE_H_HEADER_INCLUDED
#define CSCRM_SERVICESRESMAPINTERFACE_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCRM_ServicesResMapInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Resource Map interface for Services. 
//
//--------------------------------------------------------------

#include "CSCRM_ResMapInterface.h"           //    CSCRM_ResMapInterface class
#include "CInstrumentType.h"                 //    CSCInstrumentType class

//##ModelId=3F134229028E
//##Documentation
//## Resource Map interface for Services.
class CSCRM_ServicesResMapInterface
{
  public:
      virtual ~CSCRM_ServicesResMapInterface() {}

   //##ModelId=3F1342290323
    //##Documentation
    //## Returns CSCRM_ResMapInterface pointer.
    virtual CSCRM_ResMapInterface*  getResMapInterface() = 0;

   //##ModelId=3F134229032E
    //##Documentation
    //## Returns CSCInstrumentType by Instrument Type.
    virtual CSCInstrumentType* getInstrumentTypePtr(csc::teInstrumentType type) = 0;

   //##ModelId=3F1342290338
    //##Documentation
    //## Associates CSCInstrumentType with Instrument Type.
    virtual void setInstrumentTypePtr(csc::teInstrumentType type, CSCInstrumentType* pInstrumentType) = 0;

    //##Documentation
    //## Returns CSCInstrument type pointer by SignalID.
    //##ModelId=3F2572560173
   virtual CSCInstrumentType* getInstrumentType(csc::SignalID uiSignalID) = 0;

    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream) = 0;
};


#endif    /*    CSCRM_SERVICESRESMAPINTERFACE_H_HEADER_INCLUDED    */

