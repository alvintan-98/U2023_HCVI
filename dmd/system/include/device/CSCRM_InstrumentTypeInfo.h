#ifndef CSCRM_INSTRUMENTTYPEINFO_H_HEADER_INCLUDED
#define CSCRM_INSTRUMENTTYPEINFO_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_InstrumentTypeInfo.h $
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

#include "CSCInstrumentTypes.h"
#include "CSCRM_ResChannelPair.h"            //    CSCRM_ResChannelPair class
#if defined(_MSC_VER)
#pragma warning(disable:4786)                //    disable STL warnings in map.h
#endif
#include <vector>                            //    STL vector class
#include "CscDmdApi.h"

//class CSCInstrumentType;

//##ModelId=3EF8B324000E
//##Documentation
//## Instrument Type information.
class CSCRM_InstrumentTypeInfo
{
public:
    virtual ~CSCRM_InstrumentTypeInfo() {}

    //##ModelId=3F006B690107
    //##Documentation
    //## Returns Instrument Type constant.
    virtual csc::teInstrumentType getType() = 0;

    //##ModelId=3EF8B32401EF
    //##Documentation
    //## Returns the first signal group.
    virtual csc::UINT32 getFirstSigGroup() = 0;

    //##Documentation
    //## Returns the last signal group.
    //##ModelId=4050A69B01E1
   virtual csc::UINT32 getLastSigGroup() = 0;

    //##ModelId=3EF8B32401F9
    //##Documentation
    //## Returns number of channels in the instrument type.
    virtual csc::UINT32 getChannelCount() = 0;

    //##ModelId=3EF8B32401FB
    //##Documentation
    //## Returns vector of Resource IDs of this Instrument Type.
    virtual std::vector<csc::ResID>* getResourceIDs() = 0;

    //##ModelId=3F006B690125
    //##Documentation
    //## Returns Resource/Channel pairs for specified Signal/Site.
    //## Do not delete the returned object!
    virtual std::vector<CSCRM_ResChannelPair*>* getResChannel(csc::SignalID uiSigGroupID, csc::Site uiSite) = 0;

   //##ModelId=3F12E11A00A5
    //##Documentation
    //## Returns wheather the signal element is a group.
    virtual bool isGroup(csc::SignalID uiSigGroupID) = 0;

    //##Documentation
    //## Returns signal type.
    //##ModelId=4068BE6C02F1
   virtual CSC::DMD::CSCSignalType getSigType(csc::SignalID uiSigGroupID) = 0;

    //##ModelId=3F006B69017F
    //##Documentation
    //## Serializes the object into a stream.
    //virtual void serialize(std::iostream& stream, bool bSave, void* pParam) = 0;
   virtual void setLastGroup(csc::UINT32 group) = 0;

   virtual void deleteSigGroup(csc::SignalID sig) = 0;
};

#endif    /*    CSCRM_INSTRUMENTTYPEINFO_H_HEADER_INCLUDED    */

