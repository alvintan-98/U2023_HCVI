#pragma once
#ifndef CSCRM_RESMAPINTERFACE_H_HEADER_INCLUDED
#define CSCRM_RESMAPINTERFACE_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ResMapInterface.h $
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
//  Description:    Read access interface to Resource Map. 
//
//--------------------------------------------------------------

#include "CSCInstrumentTypes.h"
#include "CSCRM_ResChannelPair.h"            //    CSCRM_ResChannelPair class
#include <vector>                            //    STL vector class
#include <map>                               //    STL map class
#include <set>                               //    STL set class

class CSCRM_SigChannelPairs;
class CSCRM_ResourceInfo;
class CSCRM_InstrumentTypeInfo;

//##ModelId=3EF8B324009A
//##Documentation
//## Resource Map interface for Instrument Services.
class CSCRM_ResMapInterface
{
  public:
      virtual ~CSCRM_ResMapInterface() {}

    //##ModelId=3EF8B32501F0
    //##Documentation
    //## Returns resource count.
    virtual csc::UINT32 getResourceCount() = 0;

    //##ModelId=3EF8B3250204
    //##Documentation
    //## Returns site count.
    virtual csc::UINT32 getSiteCount() = 0;

    //##ModelId=3EF8B3250206
    //##Documentation
    //## Returns number of Instrument Types.
    virtual csc::UINT32 getInstrumentTypeCount() = 0;

    //##ModelId=3EF8B325020F
    //##Documentation
    //## Returns Instrument Type constant by SignalID.
    virtual csc::teInstrumentType getInstrumentTypeForSignal(csc::SignalID uiSignalID) = 0;

    //##Documentation
    //## Returns Signal Group ID by SignalID.
    //##ModelId=3F2570D90252
   virtual csc::UINT32 getGroupIDBySignal(csc::SignalID uiSignalID) = 0;

    //##ModelId=3EF8B325021A
    //##Documentation
    //## Returns Resource/Channel for specified Signal/Site.
    //## Do not delete the returned object!
    virtual std::vector<CSCRM_ResChannelPair*>* getResChannel(csc::SignalID uiSignalID, csc::Site uiSite) = 0;

    //##Documentation
    //## Returns Resources associated with a particular Signal for
    //## all or only Qualified sites.
    //##ModelId=3F2570D902A2
   virtual void getResources(csc::SignalID uiSignalID, bool bQualifiedSitesOnly, 
                        std::vector<csc::ResID>& arrResources) = 0;

    //##ModelId=3EF8B3250236
    //##Documentation
    //## Returns Signal ID for specified Resource/Channel/Site.
    //## Returns 0 if association is not found.
    //## Do not delete the returned vector!
    virtual std::vector<csc::SignalID>*    getSignals(csc::ResID uiResID, csc::Channel uiChannel, 
                        csc::Site uiSite) = 0;

    //##ModelId=3EF8B325024B
    //##Documentation
    //## Returns Channel for specified Resource/Signal/Site.
    //## Returns 0 if association is not found.
    //## Do not delete the returned vector!
    virtual std::vector<csc::Channel>*    getChannels(csc::ResID uiResID, csc::SignalID uiSignalID, 
                        csc::Site uiSite) = 0;

    //##ModelId=3EF8B3250260
    //##Documentation
    //## Returns collection of Signal/Channel pairs for specified Resource/Site.
    //## Can return 0 if association is not found.
    virtual CSCRM_SigChannelPairs* getSignalChannel(csc::ResID uiResID, csc::Site uiSite) = 0;

   //##ModelId=3F1C2B6B0055
    //##Documentation
    //## Returns collection of Signal/Site pairs for specified Resource/Channel.
    virtual void getSignalSite(csc::ResID uiResID, csc::Channel uiChannel, 
                        std::vector<csc::SignalID>& arrSignals,
                        std::vector<csc::Site>& arrSites, bool bOnlyElementalSignals) = 0;


    //##ModelId=3EF8B3250273
    //##Documentation
    //## Returns Resource information for specified Resource ID.
    virtual CSCRM_ResourceInfo* getResourceInfoByID(csc::ResID uiResID) = 0;

   //##ModelId=3F12E11B0313
    //##Documentation
    //## Returns Resource information for Resource at the specified index.
    virtual CSCRM_ResourceInfo* getResourceInfo(csc::UINT32 uiIndex) = 0;

    //##ModelId=3F006B6A0195
    //##Documentation
    //## Returns Resource information for specified Location.
    virtual CSCRM_ResourceInfo* getResourceInfoAtLoc(csc::Slot uiSlot) = 0;

    //##Documentation
    //## Returns list of resource IDs associated with the given site.
    //##ModelId=3F4CDC500364
   virtual void    getResourcesBySite(const csc::UINT32 uiSite, std::vector<csc::ResID>& listResources) = 0;

    //##ModelId=3EF8B3250287
    //##Documentation
    //## Returns Instrument type for specified Instrument Type constant.
    virtual CSCRM_InstrumentTypeInfo* getInstrumentTypeByType(csc::teInstrumentType type) = 0;

    //##ModelId=3EF8B3250292
    //##Documentation
    //## Returns Instrument Type by index.
    virtual CSCRM_InstrumentTypeInfo* getInstrumentTypeInfo(csc::UINT32 uiIndex) = 0;

   //##ModelId=3F171FEF036F
    //##Documentation
    //## Sets site status.
    virtual void setQualifiedSite(csc::Site uiSite, bool bQualified) = 0;

   //##ModelId=3F12E11C006B
    //##Documentation
    //## Returns wheather the site is qualified.
    virtual bool isQualifiedSite(csc::Site uiSite) = 0;

   //##ModelId=3F171FEF03D4
    //##Documentation
    //## Returns vector of qualified sites.
    //## WARNING! Do not delete the returned vector!
    virtual std::vector<csc::Site>* getQualifiedSites() = 0;

   //##ModelId=3F1C2B6B016E
    //##Documentation
    //## Returns wheather the signal element is a group.
    virtual bool isGroup(csc::SignalID uiSignalID) = 0;

    //##Documentation
    //## Returns number of instruments used in the job.
    //##ModelId=404E56F8013A
   virtual csc::UINT32 getJobInstrumentTypeCount() = 0;

    //##Documentation
    //## Returns a set of instrument types used in the job.
    //##ModelId=404E56F80163
   virtual void getJobInstrumentTypes(std::set<csc::teInstrumentType>& setInstrTypes) = 0;

    //##Documentation
    //## Sets scan channel and scan chain number.
    virtual void addScanChannel(csc::ResID resID, csc::Channel channel, 
        csc::UINT32 uiSignal, bool scanIn, csc::UINT32& uiScanBusUsed) = 0;

    //##Documentation
    //## Sets scan channels and scan chain number.
    virtual void addScanChannels(csc::ResID resID, csc::Channel channelIn, csc::UINT32 uiSignalIn, 
        csc::Channel channelOut, csc::UINT32 uiSignalOut, csc::UINT32& uiScanBusUsed) = 0;

    //##Documentation
    //## Returns wheather scan chain for signal is found and returns scan chain number.
    virtual bool getScanChain(csc::UINT32 uiSignal, csc::UINT32& uiScanChain) = 0;

    //##Documentation
    //## Returns number of scan chains.
    virtual csc::UINT32 getScanChainCount() = 0;

    //##Documentation
    //## Returns pointer to scan chains map
    virtual std::map<csc::UINT32, csc::UINT32>* getScanChains() = 0;

    //##Documentation
    //## Returns pointer to map of scan outs to scan chains
    virtual std::map<csc::UINT32, csc::UINT32>* getScanOutChains() = 0;

    //##Documentation
    //## Returns pointer to map of scan ins and scan outs to scan chains
    virtual void getAllScanSignals(std::map<csc::UINT32, csc::UINT32>& mapScans) = 0;

    //##Documentation
    //## Returns wheather channel is scan.
    virtual bool isScanChannel(csc::ResID resID, csc::Channel channel, bool scanIn) = 0;

    //##Documentation
    //## Sets scan mode.
    virtual void setScanMode(csc::UINT32 scanMode) = 0;

    //##Documentation
    //## Returns scan mode.
    virtual csc::UINT32 getScanMode() = 0;

    //##ModelId=3F006B6A01E5
    //##Documentation
    //## Serializes the object into a stream.
    //virtual void serialize(std::iostream& stream, bool bSave, void* pParam) = 0;
};
#endif    /*    CSCRM_RESMAPINTERFACE_H_HEADER_INCLUDED    */

