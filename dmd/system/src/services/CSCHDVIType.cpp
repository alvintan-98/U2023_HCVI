//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: HDVIType.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Salland Engineering
//
// Version: 1.0
// 
//
//-------------------------------------------------------------------

#include <sstream>
#include <iostream>
#include <fstream>
#include <wordexp.h>
#include <unistd.h>

#include "CSCHDVIType.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h" 
#include "idTranslations.h"
#include "cfg_profile.hxx"
#include "Source_Selection.hxx"

using namespace csc;
using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace LTXC;

//version stuff
#define __CSCHDVITYPEVERSION "$Rev: 948 $"

// Array of flags indicating whether particular site register was set
static csc::UINT32* m_siteRegSet;

int CSCHDVIType::m_resetAtEotStatus = true;

CSCHDVIType::CSCHDVIType( CSCRM_ResMapInterface* pRsMap )
{
    m_pRsMap = pRsMap;
	
    m_uiSigMapSectionDepth  = 0;
    m_uiSiteMapSectionDepth = 0;
    m_siteRegSet = 0;

    const std::string optionName("hdvi_reset_at_eot");
    std::vector <std::string> paths;
    // add the current directory path for EUT, HUT, or user program
    paths.push_back(".");
    // add the user path for $HOME/.ltx
    paths.push_back("$HOME/.ltx");
    // add the global path
    paths.push_back("/opt/ltx/site");
    const std::string file("/options.cfg");
    const std::string session("drivers");

    const std::string notFoundStr("not_found");
    for (std::vector<std::string>::const_iterator pathItr(paths.begin()); pathItr != paths.end(); ++pathItr) {
        const std::string path(*pathItr);
        const std::string fullFile(expanding_path(path.c_str()) + file);
        if (!fullFile.empty() && access( fullFile.c_str(), R_OK ) == 0) {
            CfgProfile cfg( fullFile.c_str() );
            if (cfg.SetSection(session.c_str())) {
                const std::string optionStr(cfg.GetStr(optionName.c_str(), notFoundStr.c_str()));
                // make sure the optionStr is either true, false, 1, or 0; otherwise, it is an invalid value.
                if (strcasecmp(optionStr.c_str(),"true")==0 || strcasecmp(optionStr.c_str(),"false")==0 || optionStr=="1" || optionStr=="0") {
                    m_resetAtEotStatus = cfg.GetBool(optionName.c_str());
                    break;
                }
            }
        } // if (!fullFile ..
    } // for (std::vector ...

    init ( );
}


CSCHDVIType::~CSCHDVIType()
{
    map<unsigned int,CSCHDVICardImpl*>::iterator itor = m_CardImplMap.begin ( );
    for( ; itor !=  m_CardImplMap.end( ) ; ++itor ) delete itor->second;
    m_CardImplMap.clear( );
    delete[] m_siteRegSet;
}

teInstrumentType CSCHDVIType::getInstrumentTypeId ( ) 
{
    return keInstrumentType_HDVI;
}

void CSCHDVIType::init ( ) 
{
    m_MsgDrv = CSCMessageDriverInterface::getInstance();
}

bool CSCHDVIType::enrollDriver(csc::UINT32 slot, Core::InstrumentInfo const *instInfo)
{
    string resName(""); 
    if (m_CardImplMap.find(slot) != m_CardImplMap.end() || !m_CardImplMap[slot]) {
	m_CardImplMap[slot] = new CSCHDVICardImpl(instInfo, slot, keInstrumentType_HDVI, resName);
    }

    return true;
}

void CSCHDVIType::initInstruments()
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	iter->second->init();
    }
}    

void CSCHDVIType::reset(const csc::SignalID sigID, CSCHDVI::resetOptions rop)
{
        TOALLRESOURCES("reset", reset(grpID, rop));       
}

bool CSCHDVIType::loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap)
{
    char *pArrSigMap;
    char *pArrSiteMap;
    csc::UINT32 width= 0;
    csc::UINT32 depth= 0;

    bool result = true;

    m_CardImplMap[slot]->init();
    
    // Mantis #12885: 
	// if the signal map is NULL we are not used, ignore it.
	// same applies to the sitemap and jobwide signal map
	
	// load Signal Map
    pSigSiteMap->getSignalMap(pArrSigMap,width, depth );
	if(NULL != pArrSigMap)
	{
		result = m_CardImplMap[slot]->loadSignalMap( pArrSigMap, width, depth);
		
		if(!result)
		{
			CSCErrorServicesInvalidLoadResMapException e("");
			e.setFormattedMessage(e.getFormat(), "HDVI Signal Map");
			THROW_FORMAT(e); 
		}
	}
	
	// load Site Map
	if(result) 
	{
		pSigSiteMap->getSiteMap(pArrSiteMap,width, depth );
		if(NULL != pArrSiteMap)
		{
			result = m_CardImplMap[slot]->loadSiteMap( pArrSiteMap, width, depth);
		}
		else
			result = false;
		
		if(!result)
		{
			CSCErrorServicesInvalidLoadResMapException e("");
			e.setFormattedMessage(e.getFormat(), "HDVI Site Map");
			THROW_FORMAT(e); 
		}
	}
    
    //  load Job Wide Signal Map
    if(result) 
    {
        width= 0; depth= 0;
        pSigSiteMap->getJobWideSignalMap(pArrSigMap, width, depth);
		if(NULL != pArrSigMap)
		{
			result = m_CardImplMap[slot]->loadJobWideSignalMap(pArrSigMap, width, depth);
		}
		else
			result = false;
			
		if(!result)
		{
			CSCErrorServicesInvalidLoadResMapException e("");
			e.setFormattedMessage(e.getFormat(), "HDVI JobWide Signal Map");
			THROW_FORMAT(e); 
		}
    }
    
    // update the ganging configuration
/*
    if(result) 
    {
        result = m_CardImplMap[slot]->initGangingConfig();
    }
    
    if(!result)
    {
        CSCErrorServicesInvalidLoadResMapException e("");
        e.setFormattedMessage(e.getFormat(), "HDVI Gang info");
        THROW_FORMAT(e); 
    }
*/    
    return result;
}

bool CSCHDVIType::updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap* pSigSiteMap)
{
    char *pArrSigMap;
    csc::UINT32 width= 0;
    csc::UINT32 depth= 0;

    bool result = true;

    // do i need this ???
    //m_CardImplMap[slot]->init();
    
    // load Signal Map
    pSigSiteMap->getSignalMap(pArrSigMap,width, depth );
    // add this later
    result = m_CardImplMap[slot]->updateHWPinGrp( pArrSigMap, width, depth, grpID);
    
    if(!result)
    {
        CSCErrorServicesInvalidLoadResMapException e("");
        e.setFormattedMessage(e.getFormat(), "HDVI Signal Map");
        THROW_FORMAT(e); 
    }
    
    if(!result)
    {
        CSCErrorServicesInvalidLoadResMapException e("");
        e.setFormattedMessage(e.getFormat(), "HDVI Site Map");
        THROW_FORMAT(e); 
    }
    
    //  load Job Wide Signal Map
    if(result) 
    {
        width= 0; depth= 0;
        pSigSiteMap->getJobWideSignalMap(pArrSigMap, width, depth);
        result = m_CardImplMap[slot]->loadJobWideSignalMap(pArrSigMap, width, depth);
    }
    
    if(!result)
    {
        CSCErrorServicesInvalidLoadResMapException e("");
        e.setFormattedMessage(e.getFormat(), "HDVI JobWide Signal Map");
        THROW_FORMAT(e); 
    }
    
    return result;
}

bool CSCHDVIType::runOutResource(csc::UINT32 slot)
{
    return m_CardImplMap[slot]->runOutResource();
}

bool CSCHDVIType::releaseSignalID(csc::UINT32 slot, csc::UINT32 grpID)
{
    return m_CardImplMap[slot]->releaseGroupID(grpID);
}

bool CSCHDVIType::hasGangGroupAllocation(csc::UINT32 slot, csc::UINT32 grpID)
{
    return m_CardImplMap[slot]->hasGangGroupAllocation(grpID);
}

#define JOBWIDE_SIGMAP_DEPTH    ( IC_SG_JOB_DEF_SIG_Num )
#define JOBWIDE_SIG_EVEN        ( IC_SG_JOB_EVEN            - IC_SG_JOB_DEF_SIG_Start )
#define JOBWIDE_SIG_ODD         ( IC_SG_JOB_ODD             - IC_SG_JOB_DEF_SIG_Start )
#define JOBWIDE_SIG_ALL         ( IC_SG_JOB_ALL             - IC_SG_JOB_DEF_SIG_Start )
#define JOBWIDE_SIG_ALLWOSHARED ( IC_SG_JOB_ALLWITHOUTSHARED- IC_SG_JOB_DEF_SIG_Start )
#define JOBWIDE_SIG_NOTUSED     ( IC_SG_JOB_NOTUSED         - IC_SG_JOB_DEF_SIG_Start )

bool CSCHDVIType::generateTables(csc::UINT32 sigGroupCount,
			      csc::UINT32 siteCount, 
			      csc::UINT32 channelCount,
			      CSCRM_SigSiteMap* pSigSiteMap)
{
    m_uiSigMapSectionDepth = sigGroupCount;
    m_uiSiteMapSectionDepth = HDVI_NUMBEROFLOGICCHANNELS;
    
    if (sigGroupCount > 8192)
        return false;
    
    if(pSigSiteMap)
    {
        pSigSiteMap->generateSigMap(sigGroupCount, HDVI_NUMBEROFLOGICCHANNELS);
        pSigSiteMap->generateSiteReg(m_uiSiteMapSectionDepth, 4);
        
        // site value defaults to 1023, meaning AnySite
        for(csc::UINT32 channel = 0; channel < m_uiSiteMapSectionDepth; ++channel)
            pSigSiteMap->setSiteRegVal(channel, HDVI_ANYSITE);

        pSigSiteMap->generateJobWideSigMap(JOBWIDE_SIGMAP_DEPTH, HDVI_NUMBEROFLOGICCHANNELS);
        
        // job not used defaults to all not used
        for(csc::UINT32 channel = 0; channel < HDVI_NUMBEROFLOGICCHANNELS; ++channel)
            pSigSiteMap->setJobWideSigMapBit(JOBWIDE_SIG_NOTUSED, channel);

        pSigSiteMap->generateChannelReg(HDVI_NUMBEROFLOGICCHANNELS, 4); 

        if (m_siteRegSet)
        {
            delete[] m_siteRegSet;
        }
        m_siteRegSet = new csc::UINT32[m_uiSiteMapSectionDepth];
        memset(m_siteRegSet, HDVI_ANYSITE, m_uiSiteMapSectionDepth * sizeof(csc::UINT32));

        return true;
    }
    return false;
}


bool CSCHDVIType::setTableInfo( csc::SignalID sigGroupID, 
			     csc::Site site,
			     csc::Channel channel,
			     CSCRM_SigSiteMap *pSigSiteMap, 
			     bool bGroup, 
			     CSCSignalType sigType )
{
    CSCRM_ServicesResMapInterfaceImpl* pSerResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    vector<csc::UINT32> channelstocheck;
    csc::UINT32 basechannel;
    channelstocheck.clear();
    
    if (pSigSiteMap) {
        if (channel == NIL_CHANNELID)
            return true; // map entry already initialized to no channel

        if(channel < HDVI_NUMBEROFCHANNELS)
        {
            channelstocheck.push_back( (channel/2) + HDVI_NUMBEROFCHANNELS );
            channelstocheck.push_back( (channel/4) + HDVI_NUMBEROFCHANNELS + 36);
            channelstocheck.push_back( (channel/8) + HDVI_NUMBEROFCHANNELS + 54);
            basechannel = channel;
        }
        else
        {
            if(channel < 108)       
            { 
                basechannel = (channel - HDVI_NUMBEROFCHANNELS ) * 2;
                channelstocheck.push_back(basechannel);
                channelstocheck.push_back(basechannel + 1);
                channelstocheck.push_back(basechannel / 4 + HDVI_NUMBEROFCHANNELS + 36 );
                channelstocheck.push_back(basechannel / 8 + HDVI_NUMBEROFCHANNELS + 54 );
            }
            else if(channel < 126)  
            { 
                basechannel = (channel - HDVI_NUMBEROFCHANNELS - 36 ) * 4;
                channelstocheck.push_back(basechannel);
                channelstocheck.push_back(basechannel + 1);
                channelstocheck.push_back(basechannel + 2);
                channelstocheck.push_back(basechannel + 3);
                channelstocheck.push_back(basechannel / 2 + HDVI_NUMBEROFCHANNELS );
                channelstocheck.push_back(basechannel / 2 + HDVI_NUMBEROFCHANNELS + 1);
                channelstocheck.push_back(basechannel / 8 + HDVI_NUMBEROFCHANNELS + 54);
            }
            else if(channel < 135)  
            {
                basechannel = (channel - HDVI_NUMBEROFCHANNELS - 54) * 8;
                channelstocheck.push_back(basechannel);
                channelstocheck.push_back(basechannel + 1);
                channelstocheck.push_back(basechannel + 2);
                channelstocheck.push_back(basechannel + 3);
                channelstocheck.push_back(basechannel + 4);
                channelstocheck.push_back(basechannel + 5);
                channelstocheck.push_back(basechannel + 6);
                channelstocheck.push_back(basechannel + 7);
                channelstocheck.push_back(basechannel / 2 + HDVI_NUMBEROFCHANNELS );
                channelstocheck.push_back(basechannel / 2 + HDVI_NUMBEROFCHANNELS + 1);
                channelstocheck.push_back(basechannel / 2 + HDVI_NUMBEROFCHANNELS + 2);
                channelstocheck.push_back(basechannel / 2 + HDVI_NUMBEROFCHANNELS + 3);
                channelstocheck.push_back(basechannel / 4 + HDVI_NUMBEROFCHANNELS + 36);
                channelstocheck.push_back(basechannel / 4 + HDVI_NUMBEROFCHANNELS + 36 + 1);
            }
            else
                return false;
        }

        pSigSiteMap->setSigMapBit(sigGroupID, channel);

        if (!bGroup)
        {
            // setup Job Wide Signal Map
            if (channel % 2)
            {
                pSigSiteMap->setJobWideSigMapBit(JOBWIDE_SIG_ODD, channel);
            }
            else
            {
                pSigSiteMap->setJobWideSigMapBit(JOBWIDE_SIG_EVEN, channel);
            }
            pSigSiteMap->setJobWideSigMapBit(JOBWIDE_SIG_ALL, channel);
            pSigSiteMap->setJobWideSigMapBit(JOBWIDE_SIG_ALLWOSHARED, channel);
            pSigSiteMap->unsetJobWideSigMapBit(JOBWIDE_SIG_NOTUSED, channel);

            // setup site map
            UINT32 uiOrigSite = pSigSiteMap->getSiteRegVal(channel);
            //  if site register is not set already, set it to site number,
            //  otherwise the channel is shared and channel independent
            
            //printf("Channel: %d\n", channel);
            //printf("Base Channel: %d\n", basechannel);
            
            vector<csc::UINT32>::iterator itchan = channelstocheck.begin();
            for(; itchan != channelstocheck.end(); ++itchan)
            {
                //printf("Checking channel: %d\n", *itchan);
                if((m_siteRegSet[*itchan] != (csc::UINT32)-1))
                {
                    //CSCException e("CSCHDVI error: Illegal channel assignment");
                    //throw(e);
                }
            }
            //printf("----\n");
            if(m_siteRegSet[channel] != (csc::UINT32)-1 &&
                (!pSerResMap->getApplicationMode() || (UINT32)site != uiOrigSite))
            {
                //  channel is shared, set 9-th bit if not already set
                if ((uiOrigSite & HDVI_NUMBEROFSITES) == 0) // 1024 or 0x400 sites
                {
                    pSigSiteMap->setSiteRegVal(channel, site | HDVI_NUMBEROFSITES);
                }
                // unset the bit if it is shared channel
                pSigSiteMap->unsetJobWideSigMapBit(JOBWIDE_SIG_ALLWOSHARED, channel);
            }
            else
            {
                pSigSiteMap->setSiteRegVal(channel, site);
                m_siteRegSet[channel] = sigGroupID;
            }
            
            //  13 lower bits signal number and 14'th bit to denote that channel is used in job
            pSigSiteMap->setChannelRegVal(channel, (sigGroupID & 0xFFF) | 0x1000);
        }
        //pSigSiteMap->setSiteMapBit(site, channel);
        return true;
    }
    return false;
}

bool CSCHDVIType::getQualifySite( int &siteCount, 
				csc::UINT32 *qualifiedSiteBits )
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    if(iter !=  m_CardImplMap.end( )) {
	if(!iter->second->getQualifySite(siteCount, qualifiedSiteBits))
            return false;
    }
    return true;
}


/*
 * This routine gets called to set the qualified sites. 
 * Since the hardware does not have any idea of sites it is
 * all done in software. What we do in this routine is clear
 * our notion of what channels are associated with the signal
 * groups the user is using. The table that maps signal group
 * to channels as a signal goup Id is used.
 */
bool CSCHDVIType::setQualifySite( int siteCount, 
			        csc::UINT32 *qualifiedSiteBits )
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	if(!iter->second->setQualifySite(siteCount, qualifiedSiteBits))
            return false;
    }
    return true;
}

bool CSCHDVIType::updateQualifySite( int siteCount, int wordOffset, int wordCount, 
			        csc::UINT32 *qualifiedSiteBits )
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	if(!iter->second->updateQualifySite(siteCount, wordOffset, wordCount, qualifiedSiteBits))
            return false;
    }
    return true;
}


/*
 * This routine is called at start of a test. It informs all the
 * hdvi cards it knows of it is start of test.
 */
void CSCHDVIType::sot() 
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	iter->second->sot(m_resetAtEotStatus);
    }
}

/*
 * This routine is called at end of a test. It informs all the
 * hdvi cards it knows of it is end of test
 */
void CSCHDVIType::eot()
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	iter->second->eot(m_resetAtEotStatus);
    }
}

/*
 * This routine is called when the user loads his test porgram.
 *  It informs all the hdvi cards it knows of that a test program is
 *  being laoded.
 */
void CSCHDVIType::loadInit() 
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	iter->second->loadInit();
    }
}

void CSCHDVIType::initSource()
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	iter->second->initSource();
    }
}

/*
 * This routine is called when the user unloads his test porgram.
 *  It informs all the hdvi cards it knows of that a test program is
 *  being unlaoded.
 */
void CSCHDVIType::unload() 
{
//    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
//    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
//	iter->second->unload();
//    }
}

// HDVI
void CSCHDVIType::enableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeEnabled)
{
    bool status = true;
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	status = iter->second->enableAlarm(toBeEnabled);
        if(status != true) { 
            throwHardwareError("enableAlarm");
        }
    }
}

void CSCHDVIType::disableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeDisabled)
{
    bool status = true;
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	status = iter->second->disableAlarm(toBeDisabled);
        if(status != true) { 
            throwHardwareError("disableAlarm");
        }
    }
}

void CSCHDVIType::getAlarmEnableStatus(CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    bool status = true;
    alarmCond = CSC::DMD::HDVI_NONE;
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	status = iter->second->getAlarmEnableStatus(alarmCond);
        if(status != true) { 
            throwHardwareError("getAlarmEnableStatus");
        }
    }
}

void CSCHDVIType::getRealtimeAlarm(bool& alarm)
{
    bool status = true;
    alarm = false;
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	status = iter->second->getRealtimeAlarm(alarm);
        if(status != true) { 
            throwHardwareError("getRealtimeAlarm");
        }
        if(alarm)
            return;
    }
}

void CSCHDVIType::getLatchedAlarm(bool& alarm)
{
    bool status = true;
    alarm = false;
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	status = iter->second->getLatchedAlarm(alarm);
        if(status != true) { 
            throwHardwareError("getLatchedAlarm");
        }
        if(alarm)
            return;
    }
}

void CSCHDVIType::resetAlarms()
{
    bool status = true;
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	status = iter->second->resetAlarms();
        if(status != true) { 
            throwHardwareError("resetAlarms");
        }
    }
}

//HDVI Signal
void CSCHDVIType::readReg(const Slot slot, const UINT32 address, UINT32& data)
{
    data = 0;
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.find(slot);
    if (iter != m_CardImplMap.end())
    {
        data = iter->second->readReg(address);
    }
}

void CSCHDVIType::writeReg(const Slot slot, const UINT32 address, const UINT32 data)
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.find(slot);
    if (iter != m_CardImplMap.end())
    {
        iter->second->writeReg(address, data);
    }
}

void CSCHDVIType::burstRead(const Slot slot, const csc::UINT32 address, csc::UINT32 nElements, csc::UINT32 *pData)
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.find(slot);
    if (iter != m_CardImplMap.end())
    {
        iter->second->burstRead(address, nElements, pData);
    }
}

void CSCHDVIType::burstWrite(const Slot slot, const csc::UINT32 address, csc::UINT32 nElements, csc::UINT32 *data)
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.find(slot);
    if (iter != m_CardImplMap.end())
    {
        iter->second->burstWrite(address, nElements, data);
    }
}

void CSCHDVIType::acquire(const csc::SignalID sigID)
{
    TOALLRESOURCES("acquire", acquire(grpID));
}

void CSCHDVIType::select(const csc::SignalID sigID)
{
    //cout << "selecting signal: " << hex << sigID << endl;
    //cout.flush();
    TOALLRESOURCES("select", select(grpID));
    //cout << "group selected: " << hex << grpID << endl;
    //cout.flush();
}

void CSCHDVIType::selectBrdGrp(const csc::Slot slot, const csc::UINT32 grpID)
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.find(slot);
    if (iter != m_CardImplMap.end())
    {
        iter->second->selectBrdGrp(grpID);
    }
}

void CSCHDVIType::selectChannel(const csc::Slot slot, const csc::UINT32 channel)
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.find(slot);
    if (iter != m_CardImplMap.end())
    {
        iter->second->selectChannel(channel);
    }
}

void CSCHDVIType::setGroupMode(const csc::UINT32 sigID, CSC::DMD::CSCHDVIMode mode)
{
    TOALLRESOURCES("setGroupMode", setGroupMode(grpID, mode));
}

void CSCHDVIType::getGroupMode(const csc::UINT32 sigID, CSC::DMD::CSCHDVIMode& mode)
{
    mode = CSC::DMD::HDVI_VIS;
    TOFIRSTRESOURCE("getGroupMode", getGroupMode(grpID, mode)); 
}

void CSCHDVIType::close(const csc::SignalID sigID, CSC::DMD::CSCHDVIVISConns connection)
{
    TOALLRESOURCES("close", close(grpID, connection));
}

void CSCHDVIType::open(const csc::SignalID sigID, CSC::DMD::CSCHDVIVISConns connection)
{
    TOALLRESOURCES("open", open(grpID, connection));
}

void CSCHDVIType::getConnectedStatus(const csc::SignalID sigID, CSC::DMD::CSCHDVIVISConns& stat)
{
    stat = VIS_CONNS_NONE;
    TOFIRSTRESOURCE("getConnectedStatus", getConnectedStatus(grpID, stat));
}

void CSCHDVIType::connectDutGnd(const csc::SignalID sigID, bool isConnect)
{
    TOALLRESOURCES("connectDutGnd", connectDutGnd(grpID, isConnect));
}

void CSCHDVIType::turnOn(const csc::SignalID sigID)
{
    TOALLRESOURCES("turnOn", setOnOffStatus(grpID, CSC::DMD::HDVI_ON));
}

void CSCHDVIType::turnOff(const csc::SignalID sigID)
{
    TOALLRESOURCES("turnOff", setOnOffStatus(grpID, CSC::DMD::HDVI_OFF));
}

void CSCHDVIType::getOnOffStatus(const csc::SignalID sigID, CSC::DMD::CSCHDVIOnOffStatus& rstatus)
{
    rstatus = HDVI_OFF;
    TOFIRSTRESOURCE("getOnOffStatus", getOnOffStatus(grpID, rstatus));
}

void CSCHDVIType::getGangFlag(const csc::SignalID sigID, bool & flag)
{
    TOFIRSTRESOURCE("getGangFlag", getGangFlag(grpID, flag));
}

void CSCHDVIType::setGangFlag(const csc::SignalID sigID, bool flag)
{
    TOALLRESOURCES("setGangFlag", setGangFlag(grpID, flag));
}

void CSCHDVIType::getDynamicGangingEnable(csc::SignalID sigID, bool & flag)
{
    TOFIRSTRESOURCE("getDynamicGangingEnable", getDynamicGangingEnable(grpID, flag));
}

void CSCHDVIType::setDynamicGangingEnable(csc::SignalID sigID, bool flag)
{
    TOALLRESOURCES("setDynamicGangingEnable", setDynamicGangingEnable(grpID, flag));
}

//HDVI Shared functions between VIS and PAS. Signal->select determines the behaviour of these functions
void CSCHDVIType::setLoopMode(const csc::SignalID sigID, const bool loopEnable)
{
    TOALLRESOURCES("setLoopMode", setLoopMode(grpID, loopEnable));
}

void CSCHDVIType::getLoopMode(const csc::SignalID sigID, bool& mode)
{
    mode = false;
    TOFIRSTRESOURCE("getLoopMode", getLoopMode(grpID, mode));
}

void CSCHDVIType::setVForce(const csc::SignalID sigID, const double range, const double value)
{
    TOALLRESOURCES("setVForce", setVForce(grpID, range, value));
}

void CSCHDVIType::getVForce(const csc::SignalID sigID, double& value)
{
    value = 0;
    TOFIRSTRESOURCE("getVForce", getVForce(grpID, value));
}

void CSCHDVIType::getForceVRange(const csc::SignalID sigID, double& vrange)
{
    vrange = VIS_VRANGE_7V;
    TOFIRSTRESOURCE("getForceVRange", getVRange(grpID, vrange));
}

void CSCHDVIType::setRunParameters(const csc::SignalID sigID,const string& waveformName)
{
    TOALLRESOURCES("setRunParameters", setRunParameters(grpID, waveformName));
}

void CSCHDVIType::setStartAddress(const csc::SignalID sigID, const csc::UINT32 startAddress)
{
    TOALLRESOURCES("setStartAddress", setStartAddress(grpID, startAddress));
}

void CSCHDVIType::getStartAddress(const csc::SignalID sigID, csc::UINT32 & address)
{
    address= 0;
    TOFIRSTRESOURCE("getStartAddress", getStartAddress(grpID, address));
}

void CSCHDVIType::setStopAddress(const csc::SignalID sigID, const csc::UINT32 stopAddress)
{
    TOALLRESOURCES("setStopAddress", setStopAddress(grpID, stopAddress));
}

void CSCHDVIType::getStopAddress(const csc::SignalID sigID, csc::UINT32 & address)
{
    address = 0;
    TOFIRSTRESOURCE("getStopAddress", getStopAddress(grpID, address));
}
     
void CSCHDVIType::isBusy(const csc::SignalID sigID, bool& isBusy)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    bool status = true;
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    isBusy = false;
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        status = m_CardImplMap[slot]->isBusy(grpID, isBusy);
        if(status != true) {
            throwHardwareError("isBusy");
        }
        if(isBusy == true)
            break;
    }
    resIDList.clear();
}

void CSCHDVIType::loadWaveform(const csc::SignalID sigID, const std::string& waveformName, const std::vector<double>& samples)
{
    TOALLRESOURCES("loadWaveform",loadWaveform(grpID, waveformName, samples));
}

void CSCHDVIType::loadWaveform(
    const csc::SignalID sigID,
    const std::string& waveformName,
    const CSC::DMD::CSCForceMode mode,
    const double & forceRange,
    const double & waveformRange,
    const std::vector<double>& samples)
{
    TOALLRESOURCES("loadWaveform",loadWaveform(grpID, waveformName, mode, forceRange, waveformRange, samples));
}

void CSCHDVIType::unloadWaveform(const csc::SignalID sigID, const std::string& waveformName)
{
    TOALLRESOURCES("unloadWaveform",unloadWaveform(grpID, waveformName));
}

void CSCHDVIType::unloadAllWaveforms(const csc::SignalID sigID)
{
    TOALLRESOURCES("unloadAllWaveforms",unloadAllWaveforms(grpID));
}

void CSCHDVIType::getLoadedWaveforms(const csc::SignalID sigID, std::vector<std::string>& waveformNames, 
                                    std::vector<csc::UINT32>& addresses, std::vector<csc::UINT32>& sizes)
{
    waveformNames.clear();
    addresses.clear();
    sizes.clear();    
    TOFIRSTRESOURCE("getLoadedWaveforms",getLoadedWaveforms(grpID, waveformNames, addresses, sizes));
}
    
void CSCHDVIType::trigger(const csc::SignalID sigID, const CSC::DMD::CSCHDVIRunDirection runDirection)
{
    TOALLRESOURCES("trigger",trigger(grpID, runDirection));
}

void CSCHDVIType::trigger(const csc::SignalID sigID)
{
    TOALLRESOURCES("trigger",trigger(grpID));
}
    
void CSCHDVIType::getAvailableVRanges(const csc::SignalID sigID, std::vector<double>& availableVRanges)
{
    availableVRanges.clear();
    TOFIRSTRESOURCE("getAvailableVRanges",getAvailableVRanges(grpID, availableVRanges));
}
 
//HDVI VIS
void CSCHDVIType::selectVISMode(const csc::SignalID sigID, const CSC::DMD::CSCHDVIVISMode mode)
{
    TOALLRESOURCES("selectVISMode", selectVISMode(grpID, mode));
}

void CSCHDVIType::selectVISMemoryMode(const csc::SignalID sigID, bool isForceCurrent, bool isGang)
{
    TOALLRESOURCES("selectVISMemoryMode", selectVISMemoryMode(grpID, isForceCurrent, isGang));
}

void CSCHDVIType::getSelectedVISMode(const csc::SignalID sigID, CSC::DMD::CSCHDVIVISMode& mode)
{
    mode = HDVI_VIS_REGISTER;
    TOFIRSTRESOURCE("getSelectedVISMode",getSelectedVISMode(grpID, mode));
}

void CSCHDVIType::setAccuracyMode(const csc::SignalID sigID, const CSC::DMD::CSCHDVIAccuracyMode mode)
{
    TOALLRESOURCES("setAccuracyMode", setAccuracyMode(grpID, mode));
}

void CSCHDVIType::getAccuracyMode(const csc::SignalID sigID, CSC::DMD::CSCHDVIAccuracyMode& mode)
{
    mode = HDVI_ACCURACY_HIGH;
    TOFIRSTRESOURCE("getAccuracyMode",getAccuracyMode(grpID, mode));
}

void CSCHDVIType::setForceMode(const csc::SignalID sigID, const CSC::DMD::CSCForceMode mode)
{
    TOALLRESOURCES("setForceMode",setForceMode(grpID, mode));
}

void CSCHDVIType::setForceMode(const csc::SignalID sigID, const CSC::DMD::CSCForceMode mode, 
                                const std::vector<std::string>& gangSlaveSignals)
{
    
}

void CSCHDVIType::getForceMode(const csc::SignalID sigID,CSC::DMD::CSCForceMode& mode)
{
    mode = VFIM;
    TOFIRSTRESOURCE("getForceMode",getForceMode(grpID, mode));
}

void CSCHDVIType::getGangedSignals(const csc::SignalID sigID, std::vector<std::string>& gangedSignals)
{
    
}
   
void CSCHDVIType::connectDiffMeasPair(const csc::SignalID sigID, const csc::SignalID pairedSigID)
{
    csc::UINT32 pairedGrpID = m_pRsMap->getGroupIDBySignal(pairedSigID);
    TOALLRESOURCES("connectDiffMeasPair",connectDiffMeasPair(grpID, pairedGrpID));
}

void CSCHDVIType::disconnectDiffMeasPair(const csc::SignalID sigID)
{
    TOALLRESOURCES("disconnectDiffMeasPair",disconnectDiffMeasPair(grpID));
}

void CSCHDVIType::getDiffMeasPair(const csc::SignalID sigID,csc::SignalID& pairedSigID)
{
    csc::UINT32 pairedGrpID;
    TOFIRSTRESOURCE("getDiffMeasPair",getDiffMeasPair(grpID, pairedGrpID));
    if(pairedGrpID != 0xFFFFFFFF)
    {
        //pairedSigID = createSignalID(keInstrumentType_HDVI, pairedGrpID);
        pairedSigID = (keInstrumentType_HDVI << 24) | (pairedGrpID & 0xFFFF);
    }
    else
        pairedSigID = 0xFFFFFFFF;
}
    
void CSCHDVIType::getAvailableIRanges(const csc::SignalID sigID, std::vector<double>& availableIRanges)
{
    availableIRanges.clear();
    TOFIRSTRESOURCE("getAvailableIRanges",getAvailableIRanges(grpID, availableIRanges));
}
    
void CSCHDVIType::setIForce(const csc::SignalID sigID, double range, double value)
{
    TOALLRESOURCES("setIForce",setIForce(grpID, range, value));
}

void CSCHDVIType::getIForce(const csc::SignalID sigID, double& value)
{
    value = 0;
    TOFIRSTRESOURCE("getIForce",getIForce(grpID, value));
}

void CSCHDVIType::getIRange(const csc::SignalID sigID, double& irange)
{
    irange = VIS_IRANGE_256mA;
    TOFIRSTRESOURCE("getIRange",getIRange(grpID, irange));
}

void CSCHDVIType::setVClampHi(const csc::SignalID sigID, const double voltage, const double range)
{
    TOALLRESOURCES("setVClampHi",setVClampHi(grpID, voltage, range));
}

void CSCHDVIType::setVClampLo(const csc::SignalID sigID, const double voltage, const double range)
{
    TOALLRESOURCES("setVClampLo",setVClampLo(grpID, voltage, range));
}

void CSCHDVIType::getVClampHi(const csc::SignalID sigID, double& value)
{
    value = DEFAULT_USR_VCLAMP_VALUE_HI;
    TOFIRSTRESOURCE("getVClampHi",getVClampHi(grpID, value));
}

void CSCHDVIType::getVClampLo(const csc::SignalID sigID, double& value)
{
    value = DEFAULT_USR_VCLAMP_VALUE_LO;
    TOFIRSTRESOURCE("getVClampLo",getVClampLo(grpID, value));
}

void CSCHDVIType::setIClampSrc(const csc::SignalID sigID, const double current, const double range)
{
    TOALLRESOURCES("setIClampSrc",setIClampSrc(grpID, current, range));
}

void CSCHDVIType::setIClampSink(const csc::SignalID sigID, const double current, const double range)
{
    TOALLRESOURCES("setIClampSink",setIClampSink(grpID, current, range));
}

void CSCHDVIType::getIClampSrc(const csc::SignalID sigID, double& value)
{
    value = DEFAULT_USR_ICLAMP_VALUE_SRC;
    TOFIRSTRESOURCE("getIClampSrc",getIClampSrc(grpID, value));
}

void CSCHDVIType::getIClampSink(const csc::SignalID sigID, double& value)
{
    value = DEFAULT_USR_ICLAMP_VALUE_SINK;
    TOFIRSTRESOURCE("getIClampSink",getIClampSink(grpID, value));
}

void CSCHDVIType::setCompensation(csc::SignalID sigID, CSC::DMD::CSCCompensationSetting compensation)
{
    TOALLRESOURCES("setCompensation",setCompensation(grpID, compensation));
}

void CSCHDVIType::getCompensation(csc::SignalID sigID, CSC::DMD::CSCCompensationSetting &compensation)
{
    compensation = COMP_NORMAL;
    TOFIRSTRESOURCE("getCompensation",getCompensation(grpID, compensation));
}
    
void CSCHDVIType::setVoltageSlewRate(const csc::SignalID sigID, CSC::DMD::CSCSlewRateSetting voltageSlewRate)
{
    TOALLRESOURCES("setVoltageSlewRate",setVoltageSlewRate(grpID, voltageSlewRate));
}

void CSCHDVIType::getVoltageSlewRate(const csc::SignalID sigID, CSC::DMD::CSCSlewRateSetting& voltageSlewRate)
{
    voltageSlewRate = SLEW_FAST;
    TOFIRSTRESOURCE("getVoltageSlewRate",getVoltageSlewRate(grpID, voltageSlewRate));
}
   
void CSCHDVIType::setVLimitHi(csc::SignalID sigID, double hiLimit, double vrange)
{
    TOALLRESOURCES("setVLimitHi",setVLimitHi(grpID, hiLimit, vrange));
}

double CSCHDVIType::getVLimitHi(csc::SignalID sigID)
{
    double limit = VIS_VRANGE_7V;
    TOFIRSTRESOURCE("getVLimitHi",getVLimitHi(grpID, limit));
    return limit;
}

void CSCHDVIType::setVLimitLo(csc::SignalID sigID, double loLimit, double vrange )
{
    TOALLRESOURCES("setVLimitLo",setVLimitLo(grpID, loLimit, vrange));
}

double CSCHDVIType::getVLimitLo(csc::SignalID sigID )
{
    double limit = -VIS_VRANGE_7V;
    TOFIRSTRESOURCE("getVLimitLo",getVLimitLo(grpID, limit));
    return limit;
}

void CSCHDVIType::setILimitHi(csc::SignalID sigID, double hiLimit, double irange)
{
    TOALLRESOURCES("setILimitHi",setILimitHi(grpID, hiLimit, irange));
}

double CSCHDVIType::getILimitHi(csc::SignalID sigID)
{
    double limit = 200e-3;
    TOFIRSTRESOURCE("getILimitHi",getILimitHi(grpID, limit));
    return limit;
}

void CSCHDVIType::setILimitLo(csc::SignalID sigID, double loLimit, double irange)
{
    TOALLRESOURCES("setILimitLo",setILimitLo(grpID, loLimit, irange));
}

double CSCHDVIType::getILimitLo(csc::SignalID sigID)
{
    double limit = -200e-3;
    TOFIRSTRESOURCE("getILimitLo",getILimitLo(grpID, limit));
    return limit;
}
    
void CSCHDVIType::enableAlarm(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond toBeEnabled)
{
    TOALLRESOURCES("enableAlarm",enableAlarm(grpID, toBeEnabled));
}

void CSCHDVIType::disableAlarm(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond toBeDisabled)
{
    TOALLRESOURCES("disableAlarm",disableAlarm(grpID, toBeDisabled));
}

void CSCHDVIType::getAlarmEnableStatus(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    alarmCond = HDVI_NONE;
    TOFIRSTRESOURCE("getAlarmEnableStatus",getAlarmEnableStatus(grpID, alarmCond));
}

void CSCHDVIType::getRealtimeAlarmStatus(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    alarmCond = HDVI_NONE;
    TOFIRSTRESOURCE("getRealtimeAlarmStatus",getRealtimeAlarmStatus(grpID, alarmCond));
}

void CSCHDVIType::getLatchedAlarmStatus(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    alarmCond = HDVI_NONE;
    TOFIRSTRESOURCE("getLatchedAlarmStatus",getLatchedAlarmStatus(grpID, alarmCond));
}

void CSCHDVIType::resetAlarm(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond toBeReset)
{
    TOALLRESOURCES("resetAlarm",resetAlarm(grpID, toBeReset));
}

void CSCHDVIType::setAlarmLimit(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond alarmType, const double limitValue)
{
    TOALLRESOURCES("setAlarmLimit",setAlarmLimit(grpID, alarmType, limitValue));
}

void CSCHDVIType::getAlarmLimit(const csc::SignalID sigID, CSC::DMD::CSCHDVIAlarmCond alarmType, double& limit)
{
    limit = 0;
    TOFIRSTRESOURCE("getAlarmLimit",getAlarmLimit(grpID, alarmType, limit));
}
    
void CSCHDVIType::measure(const csc::SignalID sigID, double& measuredValue)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    bool status = true;
    bool gotValue = false;
    double retResult;
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        status = m_CardImplMap[slot]->measure(grpID, retResult);
        // return the first value of the first resource
        if(!gotValue)
        {
            measuredValue = retResult;
            gotValue = true;
        }
        if(status != true) {
            throwHardwareError("measure");
        }
    }
    resIDList.clear();
}

void CSCHDVIType::startMeasure(const csc::SignalID sigID)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    bool status = true;
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        status = m_CardImplMap[slot]->startMeasure(grpID);
        if(status != true) {
            throwHardwareError("startMeasure");
        }
    }
    resIDList.clear();
}

void CSCHDVIType::startMeasure(const csc::SignalID sigID, unsigned int uCpuTrigDelay)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    bool status = true;
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        status = m_CardImplMap[slot]->startMeasure(grpID, uCpuTrigDelay);
        if(status != true) {
            throwHardwareError("startMeasure");
        }
    }
    resIDList.clear();
}

void CSCHDVIType::readMeasure(const csc::SignalID sigID, double& measuredValue)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    bool status = true;
    bool gotValue = false;
    double retResult;
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        status = m_CardImplMap[slot]->readMeasure(grpID, retResult);
        // return the first value of the first resource
        if(!gotValue)
        {
            measuredValue = retResult;
            gotValue = true;
        }
        if(status != true) {
            throwHardwareError("readMeasure");
        }
    }
    resIDList.clear();
}

void CSCHDVIType::clearMeasureMemory(const csc::SignalID sigID)
{
    TOALLRESOURCES("clearMeasureMemory", clearMeasureMemory(grpID));
}
    
void CSCHDVIType::getCapturedSampleCount(const csc::SignalID sigID, csc::UINT32 & count)
{
    TOFIRSTRESOURCE("getCapturedSampleCount",getCapturedSampleCount(grpID, count));
}

void CSCHDVIType::setSampleAverageCount(const csc::SignalID sigID, const csc::UINT32 numberOfSamples)
{
    TOALLRESOURCES("setSampleAverageCount",setSampleAverageCount(grpID, numberOfSamples));
}

void CSCHDVIType::getSampleAverageCount(const csc::SignalID sigID, csc::UINT32 & numberOfSamples)
{
    TOFIRSTRESOURCE("getSampleAverageCount",getSampleAverageCount(grpID, numberOfSamples));
}

void CSCHDVIType::getCapturedDataBySite(const csc::SignalID sigID, const csc::UINT32 siteNum, std::vector<double>& measuredvalues)
{
    if(!m_pRsMap->isQualifiedSite(siteNum))
	{
    	CSCErrorNotAQualifiedSiteException e;
		e.setFormattedMessage("Site is not an qualified site number (not active).");
        THROW_FORMAT(e);
    }

    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    vector<csc::ResID> resSiteIDList;
    bool status = true;
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    m_pRsMap->getResourcesBySite(siteNum, resSiteIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        for (unsigned int j = 0; j < resSiteIDList.size(); ++j) {
            if(resIDList[i] == resSiteIDList[j])
            {
                resID = resIDList[i];
                int slot = ::getSlot(resID);
                status = m_CardImplMap[slot]->getCapturedDataBySite(grpID, siteNum, measuredvalues);
                if(status != true) {
                    throwHardwareError("getCapturedDataBySite");
                }
                resIDList.clear();
                resSiteIDList.clear();
                return;
            }
        }
    }
    resIDList.clear();
    resSiteIDList.clear();
    throwHardwareError("getCapturedDataBySite"); //todo: give a proper exception, no resID matching that site for the given signal
}

void CSCHDVIType::selectPASMode(const csc::SignalID sigID, CSC::DMD::CSCHDVIPASMode mode)
{
    TOALLRESOURCES("select",selectPASMode(grpID, mode));
}

void CSCHDVIType::getSelectedPASMode(const csc::SignalID sigID, CSC::DMD::CSCHDVIPASMode& mode)
{
    mode = HDVI_PAS_REGISTER;
    TOFIRSTRESOURCE("getSelectStatus",getSelectedPASMode(grpID, mode)); 
}
    
void CSCHDVIType::setRunMode(const csc::SignalID sigID, CSC::DMD::CSCHDVIRunMode runMode)
{
    TOALLRESOURCES("setRunMode",setRunMode(grpID, runMode));
}

void CSCHDVIType::getRunMode(const csc::SignalID sigID, CSC::DMD::CSCHDVIRunMode& mode)
{
    mode = HDVI_SELF_CLOCKED;
    TOFIRSTRESOURCE("getRunMode",getRunMode(grpID, mode)); 
}

void CSCHDVIType::setClockFrequency(const csc::SignalID sigID, const double clockFrequency)
{
    TOALLRESOURCES("setClockFrequency",setClockFrequency(grpID, clockFrequency));
}

void CSCHDVIType::getClockFrequency(const csc::SignalID sigID, double& frequency)
{
    frequency = PAS_MAX_FREQUENCY;
    TOFIRSTRESOURCE("getClockFrequency",getClockFrequency(grpID, frequency));
}

void CSCHDVIType::setBaselineCalibration(const csc::SignalID sigID, signed int interval)
{
    TOALLRESOURCES("setBaselineCalibration",setBaselineCalibration(grpID, interval));
}

void CSCHDVIType::getBaselineCalibration(const csc::SignalID sigID, signed int& interval)
{
    interval = 0;
    TOFIRSTRESOURCE("getBaselineCalibration",getBaselineCalibration(grpID, interval));
}

void CSCHDVIType::connectCal(const csc::SignalID sigID, const CSCHDVI::calRelayOptions toBeConnected)
{
    csc::ResID  resID = 0; 
    vector<csc::ResID> resIDList; 
    m_pRsMap->getResources(sigID, true, resIDList); 
    for (unsigned int i = 0; i < resIDList.size(); ++i) { 
        resID = resIDList[i]; 
        int slot = ::getSlot(resID);
        m_CardImplMap[slot]->connectCal(toBeConnected); 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::disconnectCal(const csc::SignalID sigID, const CSCHDVI::calRelayOptions toBeDisconnected)
{
    csc::ResID  resID = 0; 
    vector<csc::ResID> resIDList; 
    m_pRsMap->getResources(sigID, true, resIDList); 
    for (unsigned int i = 0; i < resIDList.size(); ++i) { 
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        m_CardImplMap[slot]->disconnectCal(toBeDisconnected); 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::getCalConnectedStatus(const csc::SignalID sigID, CSCHDVI::calRelayOptions& isConnected)
{
    isConnected = CALRELAY_NONE;
    csc::ResID  resID = 0; 
    vector<csc::ResID> resIDList; 
    m_pRsMap->getResources(sigID, true, resIDList); 
    for (unsigned int i = 0; i < resIDList.size(); ++i) { 
        resID = resIDList[i]; 
        int slot = ::getSlot(resID);
        isConnected = m_CardImplMap[slot]->getCalConnectedStatus(); 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::connectCalLoad(const csc::SignalID sigID, const CSCHDVI::calLoadOptions toBeConnected)
{
    csc::ResID  resID = 0; 
    vector<csc::ResID> resIDList; 
    m_pRsMap->getResources(sigID, true, resIDList); 
    for (unsigned int i = 0; i < resIDList.size(); ++i) { 
        resID = resIDList[i]; 
        int slot = ::getSlot(resID);
        m_CardImplMap[slot]->connectCalLoad(toBeConnected); 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::disconnectCalLoad(const csc::SignalID sigID, const CSCHDVI::calLoadOptions toBeDisconnected)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        m_CardImplMap[slot]->disconnectCalLoad(toBeDisconnected);
    }
    resIDList.clear();
}

void CSCHDVIType::getCalLoadConnectedStatus(const csc::SignalID sigID, CSCHDVI::calLoadOptions& isConnected)
{
    isConnected = CALLOAD_NONE;
    csc::ResID  resID = 0; 
    vector<csc::ResID> resIDList; 
    m_pRsMap->getResources(sigID, true, resIDList); 
    for (unsigned int i = 0; i < resIDList.size(); ++i) { 
        resID = resIDList[i]; 
        int slot = ::getSlot(resID);
        isConnected = m_CardImplMap[slot]->getCalLoadConnectedStatus(); 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::doVM(const csc::SignalID sigID, csc::UINT32 avgcnt, double &rvalue)
{
    TOFIRSTRESOURCE("doVM",doVM(grpID, avgcnt, rvalue));
}
    
void CSCHDVIType::doIM(const csc::SignalID sigID, csc::UINT32 avgcnt, double irange, double &rvalue)
{
    rvalue = 0;
    csc::ResID  resID = 0; 
    vector<csc::ResID> resIDList; 
    bool status = true; 
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID); 
    m_pRsMap->getResources(sigID, true, resIDList); 
    if(resIDList.size() > 0) { 
        resID = resIDList[0]; 
        int slot = ::getSlot(resID);
        status = m_CardImplMap[slot]->doIM(grpID, avgcnt, irange, rvalue); 
        if(status != true) { 
            throwHardwareError("doIM"); 
        } 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::getRawADC(const csc::SignalID sigID, csc::UINT32 multiplier, bool useCalbus, csc::UINT32 avgcnt, double &rvalue)
{
    rvalue = 0;
    TOFIRSTRESOURCE("getRawADC",getRawADC(grpID, multiplier, useCalbus, false, avgcnt, rvalue));
}

void CSCHDVIType::getRawADCDiff(const csc::SignalID sigID, csc::UINT32 multiplier, csc::UINT32 avgcnt, double &rvalue)
{
    rvalue = 0;
    TOFIRSTRESOURCE("getRawADCDiff",getRawADC(grpID, multiplier, false, true, avgcnt, rvalue));
}

void CSCHDVIType::DumpGroupSelection(const csc::UINT32 slot)
{
    bool status = true;
    status = m_CardImplMap[slot]->DumpGroupSelection();
    if(status != true) {
        throwHardwareError("DumpGroupSelection");
    }
}

void CSCHDVIType::routeEvents(const csc::Slot slot, 
      const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
      const std::set<csc::UINT32>& setEventLines, 
      std::multimap<csc::UINT32, const CSCEvent*>& mapConnections)
{
    //printf("HDVI route events for slot %ld\n", slot);
    if (m_CardImplMap[slot]) {
        m_CardImplMap[slot]->routeEvents(mapEvents, setEventLines, mapConnections);
    }
}

void CSCHDVIType::clearRoutes(const csc::Slot slot)
{
    //printf("HDVI clear route events for slot %ld\n", slot);
    if (m_CardImplMap[slot]) {
        m_CardImplMap[slot]->clearRoutes();
    }
}


void CSCHDVIType::connectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
    if (!m_pRsMap->isQualifiedSite(site)) {
        CSCErrorNotAQualifiedSiteException e("CSCHDVIType::connectSyncEvent() - Not a valid qualified site.");
        e.setFormattedMessage(e.getFormat(), site);
        THROW_FORMAT(e); 
    }
    int boardIndex;
    csc::Channel channel;
    if (!getFirstSiteChanBySig(sigID, boardIndex, channel)) {
        CSCErrorServicesInvalidResInfoException e("CSCHDVIType::connectSyncEvent()");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    csc::ResID resID(0); 
    vector<csc::ResID> resIDList; 
    m_pRsMap->getResources(sigID, true, resIDList); 
    for (unsigned int i = 0; i < resIDList.size(); ++i) { 
        resID = resIDList[i]; 
        int slot = ::getSlot(resID);
        m_CardImplMap[slot]->connectSyncEvent(channel, eventType, syncLine); 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::disconnectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
    if (!m_pRsMap->isQualifiedSite(site)) {
        CSCErrorNotAQualifiedSiteException e("CSCHDVIType::disconnectSyncEvent() - Not a valid qualified site.");
        e.setFormattedMessage(e.getFormat(), site);
        THROW_FORMAT(e); 
    }
    int boardIndex;
    csc::Channel channel;
    if (!getFirstSiteChanBySig(sigID, boardIndex, channel)) {
        CSCErrorServicesInvalidResInfoException e("CSCHDVIType::disconnectSyncEvent()");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    csc::ResID resID(0); 
    vector<csc::ResID> resIDList; 
    m_pRsMap->getResources(sigID, true, resIDList); 
    for (unsigned int i = 0; i < resIDList.size(); ++i) { 
        resID = resIDList[i]; 
        int slot = ::getSlot(resID);
        m_CardImplMap[slot]->disconnectSyncEvent(channel, eventType, syncLine); 
    } 
    resIDList.clear(); 
}

void CSCHDVIType::disconnectAllSyncEvents()
{
    map<unsigned int,CSCHDVICardImpl*>::iterator iter = m_CardImplMap.begin();
    for( ; iter !=  m_CardImplMap.end( ) ; ++iter ) {
	iter->second->disconnectAllSyncEvents();
    }
}

csc::UINT32 CSCHDVIType::get_BIRevision(const csc::UINT32 slot)
{
    if (m_CardImplMap[slot]) {
        return m_CardImplMap[slot]->get_BIRevision();
    }
    return 0;
}

csc::UINT32 CSCHDVIType::get_ICRevision(const csc::UINT32 slot)
{
    if (m_CardImplMap[slot]) {
        return m_CardImplMap[slot]->get_ICRevision();
    }
    return 0;
}

csc::UINT32 CSCHDVIType::get_ICBuildDate(const csc::UINT32 slot)
{
    if (m_CardImplMap[slot]) {
        return m_CardImplMap[slot]->get_ICBuildDate();
    }
    return 0;
}

void CSCHDVIType::disableVISSelectProtection(const csc::SignalID sigID)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        int slot = ::getSlot(resID);
        m_CardImplMap[slot]->disableVISSelectProtection();
    }
    resIDList.clear();
}

bool CSCHDVIType::getResetAtEOT()
{
    return m_resetAtEotStatus;
}

bool CSCHDVIType::setResetAtEOT(bool flag)
{
    m_resetAtEotStatus = flag;
    return true;
}


// Return the HDVI card instance for the given slot.
// Warning:  if slot is not valid, the pointer returned will be null!
CSCHDVICardImpl* CSCHDVIType::getCardImpBySlot(unsigned int slot)
{
	std::map<unsigned int, CSCHDVICardImpl*>::iterator itr;
	
	itr = m_CardImplMap.find(slot);
	if (itr == m_CardImplMap.end())
	    return 0;
	
	return (*itr).second;
}

