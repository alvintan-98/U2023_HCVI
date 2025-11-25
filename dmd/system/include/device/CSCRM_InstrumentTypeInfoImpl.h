#ifndef CSCRM_INSTRUMENTTYPEINFOIMPL_H_HEADER_INCLUDED
#define CSCRM_INSTRUMENTTYPEINFOIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_InstrumentTypeInfoImpl.h $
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
//  Description:    A class representing Instrument Type information in the Resource Map. 
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
#include "CSCRM_InstrumentTypeInfo.h"        //    CSCRM_InstrumentTypeInfo class
#include <vector>                            //    STL vector class
#include "CException.h"                      //    CSCException class

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#include "XMLSerializer.h"
#endif


//##ModelId=3EF8B3240040
//##Documentation
//## Instrument Type information.
class CSCRM_InstrumentTypeInfoImpl : public CSCRM_InstrumentTypeInfo
{
public:
    //##ModelId=3EF8B324027B
    //##Documentation
    //## Constructor.
    CSCRM_InstrumentTypeInfoImpl(csc::UINT32 uiFirstSigGroup, csc::UINT32 uiLastSigGroup, csc::UINT32 uiSiteCount);

    //##ModelId=3EF8B324027C
    //##Documentation
    //## Destructor.
    virtual ~CSCRM_InstrumentTypeInfoImpl();

    //##ModelId=3EF8B3240285
    //##Documentation
    //## Clear the content.
    void clear();

    //##ModelId=3F006B6902E8
    //##Documentation
    //## Returns Instrument Type constant.
    virtual csc::teInstrumentType getType();

    //##ModelId=3F006B6902FC
    //##Documentation
    //## Sets Instrument Type constant.
    void setType(csc::teInstrumentType type);

    //##ModelId=3EF8B3240286
    //##Documentation
    //## Returns the first signal group.
    virtual csc::UINT32 getFirstSigGroup();

    //##Documentation
    //## Returns the last signal group.
    //##ModelId=4050A69B030D
   virtual csc::UINT32 getLastSigGroup();

    //##ModelId=3EF8B3240299
    //##Documentation
    //## Returns number of channels in the instrument type.
    virtual csc::UINT32 getChannelCount();

    //##ModelId=3EF8B32402A3
    //##Documentation
    //## Sets number of channels in the instrument type.
    void setChannelCount(csc::UINT32 uiSignalCount);

    //##ModelId=3EF8B32402AD
    //##Documentation
    //## Returns vector of Resource IDs of this Instrument Type.
    virtual std::vector<csc::ResID>* getResourceIDs();

    //##ModelId=3EF8B32402AF
    //##Documentation
    //## Assosiates Resource with the Instrument Type.
    void addResourceID(csc::ResID uiResID);

    //##ModelId=3F006B69032E
    //##Documentation
    //## Returns Resource/Channel pairs for specified Signal/Site.
    //## Do not delete the returned object!
    virtual std::vector<CSCRM_ResChannelPair*>* getResChannel(csc::SignalID uiSigGroupID, csc::Site uiSite);

    //##ModelId=3F006B6903B0
    //##Documentation
    //## Adds Signal information into Resource Map.
    virtual void addSignal(csc::SignalID uiSigGroupID, bool bGroup, CSC::DMD::CSCSignalType sigType, 
                    csc::Site uiSite, csc::ResID uiResID, csc::Channel uiChannel);

   //##ModelId=3F12E11B006A
    //##Documentation
    //## Returns wheather the signal element is a group.
    virtual bool isGroup(csc::SignalID uiSigGroupID);

    //##Documentation
    //## Returns signal type.
    //##ModelId=4068BE6D0022
   virtual CSC::DMD::CSCSignalType getSigType(csc::SignalID uiSigGroupID);

   virtual void setLastGroup(csc::UINT32 group);

   virtual void deleteSigGroup(csc::SignalID sig);

    //##ModelId=3F006B6A004A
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

private:
    //##ModelId=3F1C2B690229
    //##Documentation
    //## Instrument Type ID.
    csc::teInstrumentType     m_type;

    //##ModelId=3F4A83640083
    //##Documentation
    //## First signal group.
    csc::UINT32     m_uiFirstSigGroup;

    //##Documentation
    //## Last signal group.
    //##ModelId=4050A69B0277
   csc::UINT32     m_uiLastSigGroup;   

   csc::UINT32     m_uiSiteCount; 

   //##ModelId=3F4A836400A1
    //##Documentation
    //## Number of items in m_arrSigSiteMap array.
    csc::UINT32     m_uiItemCount;

   //##ModelId=3F4A836400C0
    //##Documentation
    //## Number of channels in the instrument type.
    csc::UINT32     m_uiChannelCount;

    //##ModelId=3EF8B3240253
    //##Documentation
    //## Collection of ResourceIDs of this Instrument Type.
    std::vector<csc::ResID>    m_arrResourceIDs;

    //##ModelId=3F4A836400E7
    //##Documentation
    //## m_arrSigSiteMap[SigGroupID, Site] = vector<CSCRM_ResChannelPair*>*.
    std::vector<CSCRM_ResChannelPair*>** m_arrSigSiteMap;

   //##ModelId=3F12E11A022C
    //##Documentation
    //## Array of signal group types (1-group, 0-signal).
    char*   m_arrSigGroupTypes;

    //##Documentation
    //## Array of signal types.
    //##ModelId=4068BE6C03BA
   CSC::DMD::CSCSignalType* m_arrSigTypes;
};

#endif    /*    CSCRM_INSTRUMENTTYPEINFOIMPL_H_HEADER_INCLUDED    */

