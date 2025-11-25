#ifndef CSCRM_SERVICESRESMAPINTERFACEIMPL_H_HEADER_INCLUDED
#define CSCRM_SERVICESRESMAPINTERFACEIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ServicesResMapInterfaceImpl.h $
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
//  Description:    Resource Map interface implementation for Services. 
//
//--------------------------------------------------------------

#include "CSCRM_ServicesResMapInterface.h"   //    CSCRM_ServicesResMapInterface class

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
	#include "XMLSerializer.h"
#endif

class CSCRM_ResMap;

//##ModelId=3F13422902F1
//##Documentation
//## Resource Map interface implementation for Services.
class CSCRM_ServicesResMapInterfaceImpl : public CSCRM_ServicesResMapInterface
{
    //##Documentation
    //## The Resource Map application mode, true - application, false - diagnostic.
    bool m_applicationMode;
     
  public:
   //##ModelId=3F1342290391
    //##Documentation
    //## Returns interface instance.
    static CSCRM_ServicesResMapInterfaceImpl*  getInterface();
    
   //##ModelId=3F17209E007B
    //##Documentation
    //## Initializes Resource Map with given parameters.
    void    init(csc::UINT32 uiResourceCount, csc::UINT32 uiSiteCount, 
                 csc::UINT32 uiChassisCount, csc::UINT32 uiSlotCount);

   //##ModelId=3F13422903BB
    //##Documentation
    //## Returns CSCRM_ResMapInterface pointer.
    virtual CSCRM_ResMapInterface*  getResMapInterface();

   //##ModelId=3F17209E00F4
    //##Documentation
    //## Returns CSCRM_ResMap pointer.
    CSCRM_ResMap*  getResMap();

   //##ModelId=3F13422903C4
    //##Documentation
    //## Returns CSCInstrumentType by Instrument Type.
    virtual CSCInstrumentType* getInstrumentTypePtr(csc::teInstrumentType type);

   //##ModelId=3F13422903CE
    //##Documentation
    //## Associates CSCInstrumentType with Instrument Type.
    virtual void setInstrumentTypePtr(csc::teInstrumentType type, CSCInstrumentType* pInstrumentType);

    //##Documentation
    //## Returns CSCInstrument type pointer by SignalID.
    //##ModelId=3F25725601C3
   virtual CSCInstrumentType* getInstrumentType(csc::SignalID uiSignalID);

   //##ModelId=3F17209E00FE
    //##Documentation
    //## Generates Signal and Site Map tables.
    void generateTables();
    
    // dynamiclly update the table for each instrument.
    void updateTables(const std::map<csc::ResID, std::set<csc::SignalID> > &sigIDs, const std::map<csc::SignalID, bool> isNewSigGrp);


   //##ModelId=3F17209E0112
    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);


//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
    //##Documentation
    //## Serializes the object into XML document.
    virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam);

    //##Documentation
    //## Serializes the object from XML document.
    virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam);
#endif

    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream);

    //##Documentation
    //## Set Resource Map mode to application, diagnostic by default.
    void    setApplicationMode() {m_applicationMode = true;}

    //##Documentation
    //## Get the Resource Map application mode, true - application, false - diagnostic.
    bool    getApplicationMode() {return m_applicationMode;}

  private:
   //##ModelId=3F33F49401FB
    //##Documentation
    //## The only instance of CSCRM_ServicesResMapInterfaceImpl.
    static CSCRM_ServicesResMapInterfaceImpl    m_Instance;

   //##ModelId=3F13422A0003
    //##Documentation
    //## Constructor.
    CSCRM_ServicesResMapInterfaceImpl();

   //##ModelId=3F13422A0022
    //##Documentation
    //## Destructor.
    virtual ~CSCRM_ServicesResMapInterfaceImpl();

   //##ModelId=3F33F4940220
    //##Documentation
    //## Resource Map.
    CSCRM_ResMap* m_pResMap;

   //##ModelId=3F1342290387
    //##Documentation
    //## Instrument Type to CSCInstrumentType map.
    std::map<csc::teInstrumentType, CSCInstrumentType*>   m_mapInstrumentTypeToPtr;
};


#endif    /*    CSCRM_SERVICESRESMAPINTERFACEIMPL_H_HEADER_INCLUDED    */

