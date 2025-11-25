#pragma once
#ifndef CSCRM_RESMAP_H_HEADER_INCLUDED
#define CSCRM_RESMAP_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ResMap.h $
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
//  Description:    A class representing Resource Map. 
//
//--------------------------------------------------------------

#include "CSCRM_ResMapInterface.h"           //    CSCRM_ResMapInterface class
#if defined(_MSC_VER)
#pragma warning(disable:4786)                //    disable STL warnings in map.h
#endif
#include "CSCRM_SigChannelPairsImpl.h"       //    CSCRM_SigChannelPairsImpl class
#include "CSCRM_ResourceInfoImpl.h"          //    CSCRM_ResourceInfoImpl class
#include "CSCRM_InstrumentTypeInfoImpl.h"    //    CSCRM_InstrumentTypeInfoImpl class

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#endif

//##ModelId=3EF8B3240086
//##Documentation
//## A class representing Resource map.
class CSCRM_ResMap : public CSCRM_ResMapInterface
{
  public:
   //##ModelId=3F133C2A0167
    //##Documentation
    //## Returns interface instance.
    static CSCRM_ResMap*  getInterface();

   //##ModelId=3F171FEF01AD
    //##Documentation
    //## Initializes Resource Map with given parameters.
    void    init(csc::UINT32 uiResourceCount, csc::UINT32 uiSiteCount, 
                 csc::UINT32 uiChassisCount, csc::UINT32 uiSlotCount);

    //##ModelId=3EF8B3250008
    //##Documentation
    //## Clear the content.
    virtual void clear();

    //##ModelId=
    //##Documentation
    //## Clear Scan Related Information 
    virtual void clearScanConfig();

    //##ModelId=3EF8B3250011
    //##Documentation
    //## Returns resource count.
    virtual csc::UINT32 getResourceCount();

    //##ModelId=3EF8B325001C
    //##Documentation
    //## Returns site count.
    virtual csc::UINT32 getSiteCount();

    //##ModelId=3F006B6A03C6
    //##Documentation
    //## Returns chassis count.
    virtual csc::UINT32 getChassisCount();

    //##ModelId=3F006B6A03E4
    //##Documentation
    //## Returns site count.
    virtual csc::UINT32 getSlotCount();

   //##ModelId=3F12E11E005A
    //##Documentation
    //## Sets site status.
    virtual void setQualifiedSite(csc::Site uiSite, bool bQualified);

   //##ModelId=3F12E11E028B
    //##Documentation
    //## Returns wheather the site is qualified.
    virtual bool isQualifiedSite(csc::Site uiSite);

   //##ModelId=3F171FEF02CF
    //##Documentation
    //## Returns vector of qualified sites.
    //## WARNING! Do not delete the returned vector!
    virtual std::vector<csc::Site>* getQualifiedSites();

    //##ModelId=3EF8B3250025
    //##Documentation
    //## Adds Instrument Type information into Resource Map.
    virtual void addInstrumentType(csc::teInstrumentType type, 
                                  csc::UINT32 uiSigGroupCount, csc::UINT32 uiUserSigMapStart,
                                  csc::UINT32 uiChannelCount);

    //##ModelId=3EF8B325004C
    //##Documentation
    //## Adds Resource information into Resource Map.
    virtual void addResource(csc::ResID uiResID, csc::teInstrumentType type, csc::Slot uiSlot);

    //##ModelId=3EF8B3250074
    //##Documentation
    //## Adds Signal information into Resource Map.
    virtual void addSignal(csc::SignalID uiSignalID, CSC::DMD::CSCSignalType sigType, 
                   csc::Site uiSite, csc::ResID uiResID, csc::Channel uiChannel);

    //##Documentation
    //## Adds Signal Group information into Resource Map.
    //##ModelId=4068BE6D018A
   virtual void addSignalGroup(csc::SignalID uiSignalID,
                   csc::Site uiSite, csc::ResID uiResID, csc::Channel uiChannel);

    //##ModelId=3EF8B32500A6
    //##Documentation
    //## Returns Resource/Channel pairs for specified Signal/Site.
    //## Do not delete the returned object!
    virtual std::vector<CSCRM_ResChannelPair*>* getResChannel(csc::SignalID uiSignalID, csc::Site uiSite);

   //##ModelId=3F2570D8039B
    //##Documentation
    //## Returns Resources associated with a particular Signal for
    //## all or only Qualified sites.
    virtual void getResources(csc::SignalID uiSignalID, bool bQualifiedSitesOnly, 
                        std::vector<csc::ResID>& arrResources);

    //##ModelId=3EF8B32500CE
    //##Documentation
    //## Returns Signal ID for specified Resource/Channel/Site.
    //## Returns 0 if association is not found.
    //## Do not delete the returned vector!
    virtual std::vector<csc::SignalID>*    getSignals(csc::ResID uiResID, csc::Channel uiChannel, 
                        csc::Site uiSite);

    //##ModelId=3EF8B3250100
    //##Documentation
    //## Returns Channel for specified Resource/Signal/Site.
    //## Returns 0 if association is not found.
    //## Do not delete the returned vector!
    virtual std::vector<csc::Channel>*    getChannels(csc::ResID uiResID, csc::SignalID uiSignalID, 
                        csc::Site uiSite);

    //##ModelId=3EF8B3250132
    //##Documentation
    //## Returns collection of Signal/Channel pairs for specified Resource/Site.
    //## Can return 0 if association is not found.
    virtual CSCRM_SigChannelPairs* getSignalChannel(csc::ResID uiResID, csc::Site uiSite);

   //##ModelId=3F1C2B6A00FE
    //##Documentation
    //## Returns collection of Signal/Site pairs for specified Resource/Channel.
    virtual void getSignalSite(csc::ResID uiResID, csc::Channel uiChannel, 
                        std::vector<csc::SignalID>& arrSignals,
                        std::vector<csc::Site>& arrSites, bool bOnlyElementalSignals);

    //##ModelId=3EF8B3250150
    //##Documentation
    //## Returns Resource information for specified Resource ID.
    virtual CSCRM_ResourceInfo* getResourceInfoByID(csc::ResID uiResID);

   //##ModelId=3F12E11F02B4
    //##Documentation
    //## Returns Resource information for Resource at the specified index.
    virtual CSCRM_ResourceInfo* getResourceInfo(csc::UINT32 uiIndex);

    //##ModelId=3F006B6B001A
    //##Documentation
    //## Returns Resource information for specified Location.
    virtual CSCRM_ResourceInfo* getResourceInfoAtLoc(csc::Slot uiSlot);

    //##Documentation
    //## Returns list of resource IDs associated with the given site.
    //##ModelId=3F4CDC500274
   virtual void    getResourcesBySite(const csc::UINT32 uiSite, std::vector<csc::ResID>& listResources);

    //##ModelId=3EF8B3250164
    //##Documentation
    //## Returns number of Instrument Types.
    virtual csc::UINT32 getInstrumentTypeCount();

    //##ModelId=3EF8B325016E
    //##Documentation
    //## Returns Instrument type for specified Instrument Type constant.
    virtual CSCRM_InstrumentTypeInfo* getInstrumentTypeByType(csc::teInstrumentType type);

    //##ModelId=3EF8B3250178
    //##Documentation
    //## Returns Instrument Type by index.
    virtual CSCRM_InstrumentTypeInfo* getInstrumentTypeInfo(csc::UINT32 uiIndex);

    //##ModelId=3EF8B325018C
    //##Documentation
    //## Returns Instrument Type by SignalID.
    virtual csc::teInstrumentType getInstrumentTypeForSignal(csc::SignalID uiSignalID);

   //##ModelId=3F2570D900AD
    //##Documentation
    //## Returns Signal Group ID by SignalID.
    virtual csc::UINT32 getGroupIDBySignal(csc::SignalID uiSignalID);

    //##ModelId=3EF8B32501A0
    //##Documentation
    //## Returns collection of Signal/Channel pairs for specified Resource/Site.
    //## Can return 0 if association is not found.
    virtual CSCRM_SigChannelPairsImpl* getSignalChannelEx(csc::ResID uiResID, csc::Site uiSite);

    //##ModelId=3EF8B32501B4
    //##Documentation
    //## Returns Resource information for specified Resource ID.
    virtual CSCRM_ResourceInfoImpl* getResourceInfoByIDEx(csc::ResID uiResID);

   //##ModelId=3F12E1200099
    //##Documentation
    //## Returns Resource information for Resource at the specified index.
    virtual CSCRM_ResourceInfoImpl* getResourceInfoEx(csc::UINT32 uiIndex);

    //##ModelId=3F006B6B0093
    //##Documentation
    //## Returns Resource information for specified Location.
    virtual CSCRM_ResourceInfoImpl* getResourceInfoAtLocEx(csc::Slot uiSlot);

    //##ModelId=3F0362F703DC
    //##Documentation
    //## Returns Instrument type for specified Instrument Type constant.
    virtual CSCRM_InstrumentTypeInfoImpl* getInstrumentTypeByTypeEx(csc::teInstrumentType type);

    //##ModelId=3EF8B32501DC
    //##Documentation
    //## Returns Instrument Type by index.
    virtual CSCRM_InstrumentTypeInfoImpl* getInstrumentTypeInfoEx(csc::UINT32 uiIndex);

   //##ModelId=3F1C2B6A032F
    //##Documentation
    //## Returns wheather the signal element is a group.
    virtual bool isGroup(csc::SignalID uiSignalID);

    //##Documentation
    //## Returns number of instruments used in the job.
    //##ModelId=404E56F80054
    virtual csc::UINT32 getJobInstrumentTypeCount()
        { return m_setJobInstrTypes.size(); }

    //##Documentation
    //## Returns a set of instrument types used in the job.
    //##ModelId=404E56F80086
    void getJobInstrumentTypes(std::set<csc::teInstrumentType>& setInstrTypes) 
        { setInstrTypes = m_setJobInstrTypes; }

    //##Documentation
    //## Sets scan channel and scan chain number.
    virtual void addScanChannel(csc::ResID resID, csc::Channel channel, 
        csc::UINT32 uiSignal, bool scanIn, csc::UINT32& uiScanBusUsed);

    //##Documentation
    //## Sets scan channels and scan chain number.
    virtual void addScanChannels(csc::ResID resID, csc::Channel channelIn, csc::UINT32 uiSignalIn, 
        csc::Channel channelOut, csc::UINT32 uiSignalOut, csc::UINT32& uiScanBusUsed);

    //##Documentation
    //## Returns wheather scan chain for signal is found and returns scan chain number.
    virtual bool getScanChain(csc::UINT32 uiSignal, csc::UINT32& uiScanChain);

    //##Documentation
    //## Returns pointer to scan chains map
    virtual std::map<csc::UINT32, csc::UINT32>* getScanChains();

    //##Documentation
    //## Returns pointer to map of scan outs to scan chains map
    virtual std::map<csc::UINT32, csc::UINT32>* getScanOutChains();

    //##Documentation
    //## Returns pointer to map of scan ins and scan outs to scan chains
    virtual void getAllScanSignals(std::map<csc::UINT32, csc::UINT32>& mapScans);

    //##Documentation
    //## Returns number of scan chains.
    virtual csc::UINT32 getScanChainCount();

    //##Documentation
    //## Returns wheather channel is scan.
    virtual bool isScanChannel(csc::ResID resID, csc::Channel channel, bool scanIn);

    //##Documentation
    //## Sets scan mode.
    virtual void setScanMode(csc::UINT32 scanMode);

    //##Documentation
    //## Returns scan mode.
    virtual csc::UINT32 getScanMode();

    //##ModelId=3F006B6B0115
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
    //## clear the scan chain counter.
    virtual void clearScanCount(void) { m_uiScanChain = 0; }


  private:
    //##ModelId=3EF8B32403D0
    //##Documentation
    //## Constructor.
    CSCRM_ResMap();

    //##ModelId=3F0362F703BE
    //##Documentation
    //## Destructor.
    virtual ~CSCRM_ResMap();

   //##ModelId=3F4A836401B2
    //##Documentation
    //## The only instance of Resource Map.
    static CSCRM_ResMap    m_Instance;

   //##ModelId=3F4A836401E1
    //##Documentation
    //## Resource count.
    csc::UINT32             m_uiResourceCount;

   //##ModelId=3F4A8364020A
    //##Documentation
    //## Site count.
    csc::UINT32             m_uiSiteCount;

    //##ModelId=3F4A83640232
    //##Documentation
    //## Chassis count.
    csc::UINT32             m_uiChassisCount;

    //##ModelId=3F4A8364025A
    //##Documentation
    //## Slot count.
    csc::UINT32             m_uiSlotCount;

   //##ModelId=3F4A8364028B
    //##Documentation
    //## m_arrResources[BoardNo] = CSCResourceInfoImpl*.
    CSCRM_ResourceInfoImpl**        m_arrResources;

    //##ModelId=3EF8B3240393
    //##Documentation
    //## Map Instrument Type to CSCRM_InstrumentTypeInfoImpl.
    std::map<csc::teInstrumentType, CSCRM_InstrumentTypeInfoImpl*>  m_mapInstrumentTypes;

    //##ModelId=3F0362F702A6
    //##Documentation
    //## List of Instrument types.
    std::vector<CSCRM_InstrumentTypeInfoImpl*>  m_arrInstrumentTypes;

   //##ModelId=3F4A836402BD
    //##Documentation
    //## m_arrSiteResMap[Site, BoardNo] = CSCRM_SigChannelPairsImpl*.
    CSCRM_SigChannelPairsImpl**  m_arrSiteResMap;

    //##ModelId=3F4A836402E6
    //##Documentation
    //## m_arrLocations[Slot] = CSCResourceInfoImpl*.
    CSCRM_ResourceInfoImpl**   m_arrLocations;

   //##ModelId=3F12E11D0384
    //##Documentation
    //## m_arrQualifiedSites[Site] = 1 if site is qualified.
    char*   m_arrQualifiedSites;

   //##ModelId=3F171FEF012B
    //##Documentation
    //## m_listQualifiedSites - vector of qualified sites.
    std::vector<csc::Site>   m_listQualifiedSites;

    //##Documentation
    //## Set of instrument types used in the job.
    //##ModelId=404E56F70306
   std::set<csc::teInstrumentType> m_setJobInstrTypes;

    //##Documentation
    //## Scan mode.
    csc::UINT32 m_uiScanMode;

    //##Documentation
    //## Next scan chain number.
    csc::UINT32 m_uiScanChain;

    //##Documentation
    //## Map signal index to scan chain number.
    std::map<csc::UINT32, csc::UINT32> m_mapSigToScanChain;

    //##Documentation
    //## Map signal index to scan chain number for scan outs. Not used for 8 chain per board mode.
    std::map<csc::UINT32, csc::UINT32> m_mapSigOutToScanChain;

    //##Documentation
    //## Adds Signal Element information into Resource Map.
    //##ModelId=4068BE6D0307
   void addSignalElement(csc::SignalID uiSignalID, bool bGroup, CSC::DMD::CSCSignalType sigType, 
                          csc::Site uiSite, csc::ResID uiResID, csc::Channel uiChannel);
};

#endif    /*    CSCRM_RESMAP_H_HEADER_INCLUDED    */

